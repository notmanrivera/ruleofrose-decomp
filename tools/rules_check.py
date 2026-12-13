#!/usr/bin/env python3
"""Readability rules for matched code: count the debts, refuse new ones.

    tools/.venv/bin/python tools/rules_check.py                      # all files, against the baseline
    tools/.venv/bin/python tools/rules_check.py unk/MnuDiary         # some files
    tools/.venv/bin/python tools/rules_check.py --list unk/MnuDiary  # and print each one
    tools/.venv/bin/python tools/rules_check.py --update [<file>...] # write the baseline

Two counts per file, both in matched code: outside `#ifdef NON_MATCHING`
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
   Declare the symbol under its own name with its real types
   (`extern "C" int func_001E7D7C(MnuStock *, int);`), once, ideally in the
   owning file's header: two declarations that disagree then fail to
   compile instead of hiding a wrong type. Library functions come from their
   headers (<sdk/string.h> for memset).

config/rules_check.tsv holds each file's counts when last updated (code
matched before the rules has many; 2026-11-23: 2,395 raw offsets in 74
files), paid down over time. A file with more of any than its baseline
fails (exit 1). tools/merge_worker.sh, tools/verify_change.py and
tools/cpp_perm_queue.py run it on the files they touch, so the counts only
go down; after paying some down, `--update <file>`.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src"
BASELINE = ROOT / "config/rules_check.tsv"
METRICS = ("raw offsets", "bad declarations")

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


# ---- counting ----------------------------------------------------------------

def scan(name):
    """(raw offsets, bad declarations) of src/<name>.cpp, each [(line, text)]."""
    return scan_text((SRC / f"{name}.cpp").read_text(encoding="utf8", errors="replace"))


def scan_text(text):
    offs, decl = [], []
    code = strip_comments(text).split("\n")
    for u in units(text):
        s = mask_strings(u.text)
        byteish = lambda n, ln=u.line, s=s: _byteish("\n".join(code[:ln - 1]) + "\n" + s, n)  # noqa: E731
        for a, b in offset_sites(s, byteish):
            offs.append((u.line_at(a), _snippet(u.text, a, b)))
        if u.text.startswith("#"):
            continue
        m = ALIAS.match(u.text)
        if m and m.group(1) != m.group(2):
            decl.append((u.line, u.text))
        elif VARIADIC.match(u.text) and not NOT_TYPE.search(u.text.split("(")[0]):
            decl.append((u.line, u.text))
    return offs, sorted(decl)


def accesses(name):
    return scan(name)[0]


def aliases(name):
    """Bad declarations: aliases and (...) prototypes."""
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


HOW = ("use typed members", "declare symbols once, under their own names, with real types")


def worse(name, base=None, counts=None):
    """What this file breaks beyond its baseline, as text ('' = fine)."""
    base = load_baseline() if base is None else base
    now = [len(x) for x in (counts or scan(name))]
    was = base.get(name, (0,) * len(METRICS))
    return "; ".join(f"{n} {what} (baseline {b}): {how}"
                     for n, b, what, how in zip(now, was, METRICS, HOW) if n > b)


def all_names():
    return sorted(p.relative_to(SRC).with_suffix("").as_posix() for p in SRC.rglob("*.cpp"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*", help="src/ paths without .cpp (default: all)")
    ap.add_argument("--update", action="store_true", help="write these counts as the baseline")
    ap.add_argument("--list", action="store_true", help="print each counted item")
    a = ap.parse_args()
    names = [f[4:] if f.startswith("src/") else f for f in a.files] or all_names()
    names = [n[:-4] if n.endswith(".cpp") else n for n in names]
    names = [n for n in names if (SRC / f"{n}.cpp").exists()]
    counts = {n: scan(n) for n in names}
    base = load_baseline()
    if a.update:
        base.update({n: tuple(len(x) for x in c) for n, c in counts.items()})
        lines = ["# file\t" + "\t".join(METRICS) + ", in matched code (tools/rules_check.py --update)"]
        lines += [f + "".join(f"\t{v}" for v in vals) for f, vals in sorted(base.items()) if any(vals)]
        BASELINE.write_text("\n".join(lines) + "\n", encoding="utf8", newline="\n")
        print("baseline: " + ", ".join(f"{sum(v[k] for v in base.values())} {m}" for k, m in enumerate(METRICS)))
        return
    bad = []
    for n, c in counts.items():
        if a.list:
            for tag, items in zip(("offset", "decl  "), c):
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
    print("rules check: " + ", ".join(f"{sum(len(c[k]) for c in counts.values())} {m}"
                                      for k, m in enumerate(METRICS))
          + f" in matched code, {len(names)} files" + (f"; {len(bad)} worse" if bad else ", none worse"))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
