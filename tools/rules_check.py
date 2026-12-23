#!/usr/bin/env python3
"""Readability rules for matched code: count the debts, refuse new ones.

    tools/.venv/bin/python tools/rules_check.py                      # all files, against the baseline
    tools/.venv/bin/python tools/rules_check.py unk/MnuDiary         # some files
    tools/.venv/bin/python tools/rules_check.py --list unk/MnuDiary  # and print each one
    tools/.venv/bin/python tools/rules_check.py --update [<file>...] # write the baseline

Three counts per file, all in matched code: outside `#ifdef NON_MATCHING`
blocks (attempts may still break them; fixing that is part of retrying).
Comments are removed and each statement is read as one line (up to its `;`,
`{` or `}`; a brace initializer whole), so a cast split over two lines is
still seen. Preprocessor lines count too (`#define M2C_FIELD(...)` in
matched code is a raw offset). Matches inside STATIC_ASSERT/static_assert
are checks, not accesses, and never count.

1. Raw offsets (CLAUDE.md, "typed members"): matched code reads and writes
   fields by name (`obj->m_radius`), never by a fixed offset
   (`M2C_FIELD(obj, float *, 0x58)`, `*(float *)((char *)obj + 0x58)`). An
   unknown field gets a member named by its offset (`int m_unk58;`) in the
   class's header. Counted: each M2C_FIELD(...) use, each cast of a
   byte-pointer sum (`(char *)x + 0x58`), each dereference of a cast
   pointer sum with a hex offset (`*(int *)(p + 0x30)`, p a byte pointer
   or an int holding an address), and each address-as-integer plus a hex
   offset (`(int)self + 0x29520`). Hex only: `(int)(p + 1)` is pointer
   arithmetic, not a field. Added 2026-12 (external review): 117 of these
   were not counted. Added 2026-12-13 (second review, section 6.2):
   - a cast subscripted by a constant other than 0: `((int *)sub)[1]`
     (`[0]` is `*(int *)sub`, a pun, not an offset);
   - a byte-pointer cast of a call result plus a constant:
     `(char *)func_001D2BA8() + 0x120`;
   - a byte-pointer cast plus a stride product: `(char *)base + idx * 0x4D0`;
   - m2c's double-paren dereference: `*((int *) (p + 0xC))`;
   - a dereference of a cast pointer sum with a decimal offset:
     `*(int *)(arg0 + 4)`;
   - offsetof arithmetic: `base + offsetof(MagSystem, m_scene)`;
   - a blob sliced by a difference: `&x->m_unk2BE60[0x2E5B0 - 0x2BE60]`;
   - an unk/pad member taken as another type: `(MagFaderView *)&x->m_unk41850`
     (not `(void *)`, which only passes the address on);
   - a member used as an array of pointers: `((EmyOut **)x->m_unk48)[i]`;
   - the known layout constants, anywhere but a constant table (a brace
     initializer) or an assert: 0x4D0 (sizeof(DogActor)), 0x2920
     (MagScene::m_actor), 0x12540 (MagSystem::m_scene), 0x42BB0
     (MagScene::m_s2dMes) and 0x520 (sizeof(MagUnk29890)). Their PC values
     differ (0x4E0, ..., 0x124A0, ..., 0x530), so each literal is a bug in
     the port, also as `int off = 0x12540;` or in a local layout view
     (`char pad00[0x2920];`).
   Matches that overlap count once: one site, one debt.
2. Bad declarations (CLAUDE.md, "one declaration per symbol"):
   - an alias: an `extern` giving a game symbol another name, `extern "C"
     int Xiii_func_001E7D7C(int, int) asm("func_001E7D7C");` or `extern int
     D_x_v2 asm("D_007812C0");`;
   - a `(...)` prototype: `extern "C" int func_001F184C(...);` hides the
     real parameters, and a call through it is undefined behaviour on a PC
     (floats are promoted to double). Real variadic functions name a first
     parameter (`int printf(const char *, ...)`) and do not count;
   - a conflicting declaration: a func_/D_/mangled symbol whose
     declarations, here and in the other files of src/ and include/,
     disagree on its type. The type that counts as right is its definition
     in matched code; without one, its declaration in a header (when the
     headers agree). Each declaration in a .cpp with another type counts;
     with nothing to go by, every declaration of the symbol does.
     Parameter names, `struct`/`class` keywords, `[N]` vs `[]` and
     `throw()` are ignored, and so are `static` symbols (each file's own);
     aliases and `(...)` prototypes are counted above.
   Declare the symbol under its own name with its real types
   (`extern "C" int func_001E7D7C(MnuStock *, int);`), once, ideally in the
   owning file's header: two declarations that disagree then fail to
   compile instead of hiding a wrong type. Library functions come from their
   headers (<sdk/string.h> for memset).
3. Permuter leftovers (docs/DECOMPILING.md, "fake matches"): `new_var`,
   `new_var2`, `perm_*` and `__typeof__` are names decomp-permuter writes;
   matched code keeps them only until someone gives the variable its real
   name and type. Each use counts.

A conflicting declaration depends on other files: a new definition or
header prototype can make another file's old declaration count. So
`rules_check.py <file>...` also checks every file that declares a symbol
the given ones declare or define ("through" lines), and says which
declaration or definition disagrees.

config/rules_check.tsv holds each file's counts when last updated (code
matched before the rules has many; 2026-11-23: 2,395 raw offsets in 74
files), paid down over time. A file with more of any than its baseline
fails (exit 1). tools/merge_worker.sh, tools/verify_change.py and
tools/cpp_perm_queue.py run it on the files they touch, so the counts only
go down; after paying some down, `--update <file>`.
"""
import argparse
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src"
INCLUDE = ROOT / "include"
BASELINE = ROOT / "config/rules_check.tsv"
METRICS = ("raw offsets", "bad declarations", "permuter leftovers")

HEX = r"0x[0-9A-Fa-f]+"
NUM = r"(?:0x[0-9A-Fa-f]+|\d+)"
NONZERO = r"(?:0x0*[1-9A-Fa-f][0-9A-Fa-f]*|0*[1-9]\d*)"
BYTE_PTR = r"\(\s*(?:unsigned\s+)?(?:char|u8|s8|unsigned char)\s*\*\s*\)"
OFFSET = [
    re.compile(r"\bM2C_FIELD\("),
    re.compile(BYTE_PTR + r"\s*\(?\s*[\w.\->\[\]]+\s*\)?\s*\+\s*" + NUM + r"\b"),
    re.compile(r"\*\s*\(\s*(?:const\s+)?\w+(?:\s+\w+)?\s*\*+\s*\)\s*\(\s*[\w.\->]+\s*\+\s*" + HEX + r"\s*\)"),
    re.compile(r"\(\s*(?:unsigned\s+)?(?:int|u32|s32|u_int|long)\s*\)\s*\(?\s*[\w.\->]+\s*\)?\s*\+\s*" + HEX),
    # 2026-12-13 (second review, section 6.2)
    re.compile(r"\(\(\s*[\w\s]+\*+\s*\)\s*[^()]*?\)\s*\[\s*" + NONZERO + r"\s*\]"),
    re.compile(BYTE_PTR + r"\s*\w+\s*\([^()]*\)\s*\+\s*" + NUM + r"\b"),
    re.compile(BYTE_PTR + r"\s*[\w&.\->\[\]]+\s*\+\s*[^;]*?\*\s*" + HEX),
    re.compile(r"\*\s*\(\s*\(\s*[\w\s]+\*\s*\)\s*\(\s*\w+\s*\+\s*" + NUM + r"\s*\)\s*\)"),
    re.compile(r"[+-]\s*offsetof\s*\(|\boffsetof\s*\([^()]*\)\s*[+-]"),
    re.compile(r"&\s*(?:[\w.]|->)+->m_(?:unk|pad)\w*\s*\[\s*" + HEX + r"\s*-\s*" + HEX + r"\s*\]"),
    re.compile(r"\(\s*(?!void\b)\w+\s*\*\s*\)\s*&\s*(?:[\w.]|->)+?(?:->|\.)m_(?:unk|pad)\w*"),
    re.compile(r"\(\(\s*\w+\s*\*\*\s*\)\s*(?:[\w.]|->)+?(?:->|\.)m_\w+\s*\)\s*\["),
]
# a decimal offset counts only when the base is declared as an integer or a byte pointer:
# *(int *)(mat + 8) with float mat[16] is an element, not a field
DEC_DEREF = re.compile(r"\*\s*\(\s*(?:const\s+)?\w+(?:\s+\w+)?\s*\*+\s*\)\s*\(\s*(\w+)\s*\+\s*\d+\s*\)")
INT_TYPES = {"int", "u32", "s32", "u_int", "long", "unsigned", "uintptr_t", "intptr_t"}
BYTE_TYPES = {"char", "u8", "s8"}
# Offsets and sizes the PC build lays out differently (notes/research/duet-2026-12/report.md, section 5)
STRIDE = re.compile(r"\b0x(?:0*4D0|0*2920|0*12540|0*42BB0|0*520)\b", re.I)
ASSERT = re.compile(r"\b(?:STATIC_ASSERT|static_assert)\s*\(")
ALIAS = re.compile(r'^\s*extern\b[^;]*?\b(\w+)\s*(?:\([^;]*\))?\s*(?:\[[^\]]*\])?\s*asm\("([^"]+)"\)\s*;')
VARIADIC = re.compile(r'^(?:[\w\s*&,"]|::)*?\b\w+\s*\(\s*\.\.\.\s*\)\s*(?:const\s*)?(?:throw\s*\(\s*\)\s*)?'
                      r'(?:asm\s*\(\s*"[^"]*"\s*\)\s*)?;')
NOT_TYPE = re.compile(r"\b(?:return|else|case|goto|delete|new|throw|sizeof|do|if|while|for|switch|typedef|using|"
                      r"operator|friend|template|default)\b")
PERMUTER = re.compile(r"\b(?:new_var\d*|perm_\w+|__typeof__)\b")
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
LONG_UNIT = 60           # lines; a statement this long is cut (an initializer may run to 1,000)


# ---- the matched view ------------------------------------------------------

COMMENT = re.compile(r'//[^\n]*|/\*.*?(?:\*/|\Z)|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def strip_comments(text):
    """The text with // and /* */ comments blanked (newlines kept), strings untouched."""
    return COMMENT.sub(lambda m: m.group(0) if m.group(0)[0] in "\"'" else re.sub(r"[^\n]", " ", m.group(0)), text)


def mask_strings(s):
    """Same length, string and char literals blanked (no offset hides in "0x10 + p")."""
    return STRING.sub(lambda m: m.group(0)[0] + " " * (len(m.group(0)) - 2) + m.group(0)[-1], s)


class Unit:
    """One statement, declaration or preprocessor line of matched code, joined onto one line."""
    __slots__ = ("line", "text", "starts")

    def __init__(self, line, text, starts):
        self.line, self.text, self.starts = line, text, starts

    def line_at(self, pos):
        n = self.line
        for start, ln in self.starts:
            if start > pos:
                break
            n = ln
        return n


def units(text):
    """The matched code of a .cpp/.h text as Units: NON_MATCHING blocks dropped, comments removed,
    each statement joined up to its `;`, `{` or `}` at bracket depth 0 (a brace initializer whole),
    each preprocessor line (with its continuations) alone."""
    lines = strip_comments(text).split("\n")
    out, pend = [], []
    state = {"paren": 0, "init": 0, "last": ""}

    def flush():
        if pend:
            starts, pos, parts = [], 0, []
            for ln, s in pend:
                starts.append((pos, ln))
                parts.append(s)
                pos += len(s) + 1
            out.append(Unit(pend[0][0], " ".join(parts), starts))
            pend.clear()
        state.update(paren=0, init=0, last="")

    depth = 0           # inside #ifdef NON_MATCHING (nested #if counted)
    i = 0
    while i < len(lines):
        n, s = i + 1, lines[i].strip()
        i += 1
        if depth:
            if s.startswith("#if"):
                depth += 1
            elif s.startswith("#endif"):
                depth -= 1
            elif s.startswith("#else") and depth == 1:
                depth = 0
            continue
        if s.startswith("#ifdef NON_MATCHING") or s.startswith("#if defined(NON_MATCHING)"):
            flush()
            depth = 1
            continue
        if s.startswith("#"):
            flush()
            while s.endswith("\\") and i < len(lines):
                s = s[:-1].rstrip() + " " + lines[i].strip()
                i += 1
            out.append(Unit(n, s, [(0, n)]))
            continue
        if not s:
            continue
        pend.append((n, s))
        bare = mask_strings(s)
        for ch in bare:
            if ch in "([":
                state["paren"] += 1
            elif ch in ")]":
                state["paren"] -= 1
            elif ch == "{" and (state["init"] or state["last"] == "="):
                state["init"] += 1
            elif ch == "}" and state["init"]:
                state["init"] -= 1
            if not ch.isspace():
                state["last"] = ch
        if (state["paren"] <= 0 and not state["init"] and bare[-1] in ";{}") \
                or len(pend) > (LONG_UNIT * 16 if state["init"] else LONG_UNIT):
            flush()
    flush()
    return out


def _closing(s, i):
    """Index of the bracket closing the one at s[i], or -1."""
    pairs = {"(": ")", "[": "]", "{": "}"}
    stack = []
    for j in range(i, len(s)):
        if s[j] in pairs:
            stack.append(pairs[s[j]])
        elif stack and s[j] == stack[-1]:
            stack.pop()
            if not stack:
                return j
    return -1


def _assert_spans(s):
    spans = []
    for m in ASSERT.finditer(s):
        j = _closing(s, m.end() - 1)
        spans.append((m.start(), len(s) if j < 0 else j + 1))
    return spans


def _in_table(s, pos):
    """True when pos sits in a brace initializer (a table of constants, not code)."""
    stack, last = [], ""
    for ch in s[:pos]:
        if ch == "{":
            stack.append("init" if last == "=" or (stack and stack[-1] == "init" and last in ",{") else "block")
        elif ch == "}" and stack:
            stack.pop()
        elif ch in "([":
            stack.append(ch)
        elif ch in ")]" and stack and stack[-1] in "([":
            stack.pop()
        if not ch.isspace():
            last = ch
    return bool(stack) and stack[-1] == "init"


def offset_sites(s, byteish=None):
    """[(start, end)] raw-offset sites in one masked unit; overlapping matches merged.
    byteish(name): whether a variable is an address held as an integer or a byte pointer."""
    asserts = _assert_spans(s)
    spans = [(m.start(), m.end()) for p in OFFSET for m in p.finditer(s)]
    spans += [(m.start(), m.end()) for m in DEC_DEREF.finditer(s) if byteish and byteish(m.group(1))]
    spans += [(m.start(), m.end()) for m in STRIDE.finditer(s) if not _in_table(s, m.start())]
    spans = sorted(sp for sp in spans if not any(a <= sp[0] < b for a, b in asserts))
    merged = []
    for a, b in spans:
        if merged and a < merged[-1][1]:
            merged[-1] = (merged[-1][0], max(b, merged[-1][1]))
        else:
            merged.append((a, b))
    return merged


def declared_type(code, name):
    """(base type, pointer) of the last declaration of `name` in `code` (comments stripped), or None."""
    last = None
    for m in re.finditer(r"(?:^|[(,;{])\s*(?:const\s+|register\s+|volatile\s+)*((?:unsigned\s+|signed\s+)?\w+)"
                         r"(?:\s+const)?\s*(\**)\s*\b" + re.escape(name) + r"\s*(?=[,;)=\[])", code, re.M):
        if m.group(1) not in ("return", "else", "case", "goto", "delete", "sizeof"):
            last = m
    if not last:
        return None
    return last.group(1).split()[-1] if last.group(1).split()[-1] != "unsigned" else "unsigned", last.group(2)


def _byteish(code, name):
    t = declared_type(code, name)
    return bool(t) and ((t[0] in INT_TYPES and not t[1]) or (t[0] in BYTE_TYPES and t[1] == "*"))


def _snippet(text, a, b):
    return text[max(0, a - 40):b + 40].strip()


# ---- declarations ------------------------------------------------------------

SYMBOL = re.compile(r"\b(?:func_[0-9A-Fa-f]{8}\w*|D_[0-9A-Fa-f]{8}\w*|[A-Za-z]\w*?__\d+[A-Za-z_]\w*"
                    r"|__\d+[A-Za-z_]\w*)\b")
DECL_PREFIX = re.compile(r'^(?:[\w\s*&,"]|::)*$')
SPECIFIERS = re.compile(r'"C"|\b(?:extern|static|inline|virtual|register)\b')
FUNC_TAIL = re.compile(r'\s*(?:const\s*)?(?:throw\s*\(\s*\)\s*)?(?:asm\s*\(\s*"([^"]*)"\s*\)\s*)?'
                       r'(?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*)?([;{=])')
DATA_TAIL = re.compile(r'\s*((?:\[[^\]]*\]\s*)*)(?:asm\s*\(\s*"([^"]*)"\s*\)\s*)?'
                       r'(?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*)?(?:;|=|$)')
TYPE_WORDS = {"const", "volatile", "unsigned", "signed", "int", "char", "short", "long", "float", "double",
              "void", "bool", "struct", "class", "union", "enum"}


class Decl:
    """One declaration or definition of a game symbol: where, its key (name and linkage) and type."""
    __slots__ = ("file", "line", "key", "name", "type", "alias", "definition", "text")

    def where(self):
        return f"{self.file}:{self.line}"


def _split_top(s):
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "([<":
            depth += 1
        elif ch in ")]>":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur))
    return out


def norm_type(t):
    """A spelling of a type that ignores what the compiler ignores."""
    t = re.sub(r"\b(?:struct|class|union|enum)\b", " ", SPECIFIERS.sub(" ", t))
    t = re.sub(r"\s*([*&\[\](),])\s*", r"\1", t)
    t = re.sub(r"\s+", " ", t).strip()
    t = re.sub(r"\bunsigned(?! (?:int|char|short|long)\b)", "unsigned int", t)
    t = re.sub(r"\bsigned(?! (?:int|char|short|long)\b)", "int", t)
    t = re.sub(r"\bsigned (int|short|long)\b", r"\1", t)
    return re.sub(r"\b(short|long) int\b", r"\1", t)


def _norm_param(p):
    p = p.split("=")[0].strip()          # default argument
    if p in ("", "void"):
        return ""
    p = re.sub(r"\(\s*([*&]+)\s*\w+\s*\)", r"(\1)", p)      # void (*cb)(int) -> void (*)(int)
    m = re.match(r"^(.*?)\b(\w+)\s*((?:\[[^\]]*\]\s*)*)$", p)
    if m:
        head, last, dims = m.groups()
        words = re.findall(r"\w+", head)
        if last not in TYPE_WORDS and words and not set(words) <= {"struct", "class", "union", "enum",
                                                                   "const", "volatile"}:
            p = head + ("*" if dims else "") + "".join(re.findall(r"\[[^\]]*\]", dims)[1:])
    return norm_type(p)


def parse_decls(u, scope):
    """The game-symbol declarations in one unit (file, extern "C" or block scope)."""
    s = re.sub(r'^extern\s+"C"\s*\{\s*', "", u)
    m = SYMBOL.search(s)
    if not m:
        return []
    pre = s[:m.start()]
    if not DECL_PREFIX.match(pre) or NOT_TYPE.search(pre):
        return []
    base = SPECIFIERS.sub(" ", pre)
    if not re.search(r"\w", base):
        return []                           # a call or an assignment
    if re.search(r"\bstatic\b", pre):
        return []                           # the file's own symbol, not the game's
    extern = re.search(r"\bextern\b", pre) is not None
    rest = s[m.end():]
    out = []
    if rest.lstrip().startswith("("):
        i = rest.index("(")
        j = _closing(rest, i)
        t = FUNC_TAIL.match(rest, j + 1) if j > 0 else None
        if not t or t.group(2) == "=":
            return []
        params = [p for p in (_norm_param(p) for p in _split_top(rest[i + 1:j])) if p]
        if params == ["..."]:
            return []                           # counted as a (...) prototype
        d = Decl()
        d.name, d.alias, d.definition = m.group(0), t.group(1), t.group(2) == "{"
        if scope == "block" and d.definition:
            return []
        d.type = norm_type(base) + "(" + ",".join(params) + ")"
        c_linkage = 'extern "C"' in pre or scope == "externC"
        d.key = d.name if c_linkage else f"{d.name} C++({','.join(params)})"
        return [d]
    while re.search(r"\{[^{}]*\}", rest):     # an initializer's names are not declarators
        rest = re.sub(r"\{[^{}]*\}", "0", rest)
    declarators = [(m.group(0), _split_top(rest)[0])]
    for x in _split_top(rest)[1:]:
        dm = re.match(r"\s*[*&\s]*(\w+)(.*)$", x)
        if not dm:
            break
        declarators.append(dm.groups())
    for name, tail in declarators:
        t = DATA_TAIL.match(tail)
        if not t or not SYMBOL.fullmatch(name):
            continue
        if scope == "block" and not extern:
            continue                            # a local
        dims = re.findall(r"\[[^\]]*\]", t.group(1))
        if dims:
            dims[0] = "[]"                      # extern T x[] and T x[N] agree
        d = Decl()
        d.name = d.key = name
        d.alias, d.definition = t.group(2), not extern
        d.type = norm_type(base) + "".join(dims)
        out.append(d)
    return out


def declarations(text, fname):
    """[Decl] of game symbols in a file's matched code, outside class bodies."""
    stack, out = [], []
    for u in units(text):
        if u.text.startswith("#"):
            continue
        scope = stack[-1] if stack else "file"
        s = u.text
        if re.match(r'^extern\s+"C"\s*\{', s):
            scope = "externC"
        if scope in ("file", "externC", "ns", "block"):
            for d in parse_decls(s, scope):
                if d.alias and d.alias != d.name:
                    continue                    # counted as an alias
                d.file, d.line, d.text = fname, u.line, s
                out.append(d)
        seg = ""
        for ch in mask_strings(s):
            if ch == "{":
                if re.search(r"\b(?:class|struct|union)\b[^;=()]*$", seg):
                    kind = "class"
                elif re.search(r"\benum\b", seg):
                    kind = "enum"
                elif re.search(r"\bnamespace\b", seg):
                    kind = "ns"
                elif re.search(r"=\s*$", seg) or (stack and stack[-1] == "init"):
                    kind = "init"
                elif re.search(r'\bextern\s*"\s*"\s*$', seg):
                    kind = "externC"
                else:
                    kind = "block"
                stack.append(kind)
                seg = ""
            elif ch == "}":
                if stack:
                    stack.pop()
                seg = ""
            elif ch == ";":
                seg = ""
            else:
                seg += ch
    return out


_CACHE = {}     # path -> (mtime_ns, size, [Decl])


def _file_decls(path):
    st = path.stat()
    hit = _CACHE.get(path)
    if hit and hit[:2] == (st.st_mtime_ns, st.st_size):
        return hit[2]
    ds = declarations(path.read_text(encoding="utf8", errors="replace"), path.relative_to(ROOT).as_posix())
    _CACHE[path] = (st.st_mtime_ns, st.st_size, ds)
    return ds


def tree_files():
    third = SRC / "third_party"      # newlib, as published: not ours to type
    return sorted(SRC.rglob("*.cpp")) + sorted(p for p in [*SRC.rglob("*.h"), *INCLUDE.rglob("*.h")] if third not in p.parents)


_TREE = [None, None]     # (signature, {key: [Decl]})


def tree_decls(skip=None):
    """{key: [Decl]} of src/ and include/, without the file `skip` (a ROOT-relative path)."""
    files = tree_files()
    sig = tuple((p, p.stat().st_mtime_ns, p.stat().st_size) for p in files)
    if _TREE[0] != sig:
        by = defaultdict(list)
        for p in files:
            for d in _file_decls(p):
                by[d.key].append(d)
        _TREE[:] = [sig, by]
    if skip is None:
        return _TREE[1]
    return _Without(_TREE[1], skip)


class _Without(dict):
    """A view of a declaration index without one file's declarations."""
    def __init__(self, by, skip):
        super().__init__()
        self.by, self.skip = by, skip

    def get(self, key, default=None):
        ds = [d for d in self.by.get(key, ()) if d.file != self.skip]
        return ds or default


def conflicts(own, others):
    """[(Decl, reason)] of `own` declarations whose type disagrees with the symbol's other declarations."""
    out = []
    for d in own:
        if d.definition or not d.file.endswith(".cpp"):
            continue
        same = [d] + [o for o in own if o.key == d.key and o is not d] + others.get(d.key, [])
        if len({o.type for o in same}) < 2:
            continue
        defs = [o for o in same if o.definition and o.file.endswith(".cpp")]
        hdrs = [o for o in same if o.file.endswith(".h")]
        right = None
        if len({o.type for o in defs}) == 1:
            right, why = defs[0], "its definition"
        elif not defs and len({o.type for o in hdrs}) == 1:
            right, why = hdrs[0], "its header"
        if right is not None:
            if d.type != right.type:
                out.append((d, f"{d.name}: {d.type} here, {right.type} in {why} {right.where()}"))
        else:
            other = next(o for o in same if o.type != d.type)
            out.append((d, f"{d.name}: {d.type} here, {other.type} in {other.where()}"))
    return out


# ---- counting ----------------------------------------------------------------

def scan(name):
    """(raw offsets, bad declarations, permuter leftovers) of src/<name>.cpp, each [(line, text)]."""
    rel = f"src/{name}.cpp"
    text = (SRC / f"{name}.cpp").read_text(encoding="utf8", errors="replace")
    return _scan(text, rel, tree_decls(skip=rel), _file_decls(SRC / f"{name}.cpp"))


def scan_text(text, others=None):
    """scan() of a text. others: {path: text} of the other files the cross-file rule compares with
    (default: none; scan() uses src/ and include/)."""
    by = defaultdict(list)
    for path, t in (others or {}).items():
        for d in declarations(t, path):
            by[d.key].append(d)
    return _scan(text, "text.cpp", by)


def _scan(text, rel, others, own=None):
    offs, decl, perm = [], [], []
    code = strip_comments(text).split("\n")
    for u in units(text):
        s = mask_strings(u.text)
        byteish = lambda n, ln=u.line, s=s: _byteish("\n".join(code[:ln - 1]) + "\n" + s, n)  # noqa: E731
        for a, b in offset_sites(s, byteish):
            offs.append((u.line_at(a), _snippet(u.text, a, b)))
        perm += [(u.line_at(m.start()), _snippet(u.text, m.start(), m.end())) for m in PERMUTER.finditer(s)]
        if u.text.startswith("#"):
            continue
        m = ALIAS.match(u.text)
        if m and m.group(1) != m.group(2):
            decl.append((u.line, u.text))
        elif VARIADIC.match(u.text) and not NOT_TYPE.search(u.text.split("(")[0]):
            decl.append((u.line, u.text))
    own = declarations(text, rel) if own is None else own
    decl += [(d.line, why) for d, why in conflicts(own, others)]
    return offs, sorted(decl), perm


def accesses(name):
    return scan(name)[0]


def aliases(name):
    """Bad declarations: aliases, (...) prototypes and conflicting declarations."""
    return scan(name)[1]


def load_baseline():
    """{file: (count of each of METRICS)}; a missing column reads 0"""
    base = {}
    if BASELINE.exists():
        for l in BASELINE.read_text(encoding="utf8").splitlines():
            if l and not l.startswith("#"):
                w = l.split("\t")
                base[w[0]] = tuple(int(w[k]) if len(w) > k and w[k].strip() else 0
                                   for k in range(1, len(METRICS) + 1))
    return base


HOW = ("use typed members", "declare symbols once, under their own names, with real types",
       "give permuter variables real names")


def worse(name, base=None, counts=None):
    """What this file breaks beyond its baseline, as text ('' = fine)."""
    base = load_baseline() if base is None else base
    now = [len(x) for x in (counts or scan(name))]
    was = base.get(name, (0,) * len(METRICS))
    return "; ".join(f"{n} {what} (baseline {b}): {how}"
                     for n, b, what, how in zip(now, was, METRICS, HOW) if n > b)


def all_names():
    return sorted(p.relative_to(SRC).with_suffix("").as_posix() for p in SRC.rglob("*.cpp"))


def neighbours(names, headers=()):
    """Other src/ files whose declaration count depends on these files: they declare a symbol
    that one of these .cpp names (src/ paths without .cpp) or headers declares or defines."""
    paths = [SRC / f"{n}.cpp" for n in names] + [ROOT / h for h in headers]
    keys = {d.key for p in paths if p.exists() for d in _file_decls(p)}
    out = set()
    for p in SRC.rglob("*.cpp"):
        n = p.relative_to(SRC).with_suffix("").as_posix()
        if n not in names and any(d.key in keys and not d.definition for d in _file_decls(p)):
            out.add(n)
    return sorted(out)


def existing_lines(before, after):
    """Lines belonging to statements already present in the old file,
    including the drafts that were hidden by a NON_MATCHING guard. Match
    whole statements (including continuation lines) and consume each old
    occurrence once, so a newly added duplicate cannot borrow its credit."""
    visible = re.sub(r"^\s*#(?:ifdef\s+NON_MATCHING|if\s+defined\(NON_MATCHING\))\s*$", "#if 1", before, flags=re.M)
    available = Counter(u.text for u in units(visible))
    unchanged = set()
    for unit in units(after):
        if available[unit.text]:
            available[unit.text] -= 1
            unchanged.update(line for _, line in unit.starts)
    return unchanged


def merge_violations(before, after, counts):
    present = existing_lines(before, after)
    return [(metric, line, desc) for metric, items in zip(METRICS, counts)
            for line, desc in items if line not in present]


def check_merge(revision, names, headers, base, update=False):
    """Use the pre-merge tree as the authority for inherited debt."""
    names = sorted(set(names) | set(neighbours(names, headers)))
    bad = []
    updated = dict(base)
    for name in names:
        path = f"src/{name}.cpp"
        old = subprocess.run(["git", "show", f"{revision}:{path}"], cwd=ROOT, capture_output=True,
                             text=True, encoding="utf8", errors="replace")
        if old.returncode and not subprocess.run(["git", "cat-file", "-e", revision], cwd=ROOT).returncode:
            before = ""  # new file
        elif old.returncode:
            raise RuntimeError(f"cannot read pre-merge revision {revision}")
        else:
            before = old.stdout
        counts = scan(name)
        new = merge_violations(before, (ROOT / path).read_text(encoding="utf8"), counts)
        for metric, line, desc in new:
            bad.append(name)
            print(f"WORSE {name}:{line}: added {metric}: {desc}")
        current = tuple(len(c) for c in counts)
        for metric, now, was in zip(METRICS, current, base.get(name, (0,) * len(METRICS))):
            if now > was and not new:
                print(f"newly visible {name}: {now - was} {metric} (existing code)")
        updated[name] = current
    print(f"rules check: {len(names)} files; " + (f"{len(set(bad))} worse" if bad else "none worse"))
    if update and not bad:
        write_baseline(updated)
    return not bad


def write_baseline(base):
    lines = ["# file\t" + "\t".join(METRICS) + ", in matched code (tools/rules_check.py --update)"]
    lines += [f + "".join(f"\t{v}" for v in vals) for f, vals in sorted(base.items()) if any(vals)]
    BASELINE.write_text("\n".join(lines) + "\n", encoding="utf8", newline="\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*", help="src/ paths without .cpp (default: all); a header (src/ or "
                    "include/ path) only adds the files that declare its symbols")
    ap.add_argument("--update", action="store_true", help="write these counts as the baseline")
    ap.add_argument("--list", action="store_true", help="print each counted item")
    ap.add_argument("--merge-from", help="pre-merge revision; accept inherited lines, reject added debt")
    a = ap.parse_args()
    names = [f[4:] if f.startswith("src/") else f for f in a.files] or all_names()
    names = [n[:-4] if n.endswith(".cpp") else n for n in names]
    headers = [f for f in a.files if f.endswith(".h") and (ROOT / f).exists()]
    names = [n for n in names if (SRC / f"{n}.cpp").exists()]
    base = load_baseline()
    if a.merge_from:
        sys.exit(0 if check_merge(a.merge_from, names, headers, base, a.update) else 1)
    counts = {n: scan(n) for n in names}
    if a.update:
        base.update({n: tuple(len(x) for x in c) for n, c in counts.items()})
        write_baseline(base)
        print("baseline: " + ", ".join(f"{sum(v[k] for v in base.values())} {m}" for k, m in enumerate(METRICS)))
        return
    bad = []
    for n, c in counts.items():
        if a.list:
            for tag, items in zip(("offset", "decl  ", "perm  "), c):
                for ln, s in items:
                    print(f"  {tag} src/{n}.cpp:{ln}: {s[:140]}")
        w = worse(n, base, c)
        b = base.get(n, (0,) * len(METRICS))
        if w:
            bad.append(n)
            print(f"WORSE {n}: {w}")
        elif any(len(x) < v for x, v in zip(c, b)):
            print(f"better {n}: " + ", ".join(f"{len(x)} {m}" for x, m in zip(c, METRICS))
                  + f" (baseline {', '.join(map(str, b))}); run --update {n}")
    if a.files:
        # a definition or declaration here can make another file's declaration disagree
        for n in neighbours(names, headers):
            c = scan(n)
            w = worse(n, base, c)
            if w:
                bad.append(n)
                given = [f"src/{g}.cpp" for g in names] + headers
                print(f"WORSE {n} (through {', '.join(given) if len(given) < 4 else 'these files'}): {w}")
                for ln, s in c[1]:
                    if any(f"{g}:" in s for g in given):
                        print(f"  decl   src/{n}.cpp:{ln}: {s[:160]}")
    print("rules check: " + ", ".join(f"{sum(len(c[k]) for c in counts.values())} {m}"
                                      for k, m in enumerate(METRICS))
          + f" in matched code, {len(names)} files" + (f"; {len(bad)} worse" if bad else ", none worse"))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
