#!/usr/bin/env python3
"""Run decomp-permuter (github.com/simonlindholm/decomp-permuter, cloned to
build/decomp-permuter, not in git) on NON_MATCHING attempts, inside the
ror-build image: the real ee-gcc 2.96, mips objdump and fix_hi16.

    (in a worker's worktree, not the main checkout)
    tools/.venv/Scripts/python.exe tools/perm_official.py unk/MnuPBook mnuBaseCancelRequest --minutes 10
    tools/.venv/Scripts/python.exe tools/perm_official.py --queue --minutes 10 --max-off 12   # all, closest first
    tools/.venv/Scripts/python.exe tools/perm_official.py --list                              # what would run

A file built as plain C (configure.FILE_TOOLCHAIN, today mw/i3d with
ee-gcc 3.2 -O2) skips the C++ handling: its compile script compiles the C
file with that file's own compiler and flags, as the build does (to
assembly, then the game's 2.96 assembler), and a match goes back as C.

decomp-permuter parses C only. Our attempts are C with C++ around them, so
for each one a plain C file is made: the attempt (its NON_MATCHING block,
`extern "C"` dropped; asm("label") declarations and PS2_REG are GNU C) and
the file's top-level declarations before it, preprocessed, keeping each one
that the permuter's parser accepts after those already kept. The compile
script wraps that file in extern "C" { } and compiles it as C++ with the
build's flags, so the names and the code are what the build makes. The
target is the function's asm compiled through INCLUDE_ASM, as the build does.

A variant with score 0 is only a candidate: its function goes into
tools/work.py's scratch file and is checked there (function and whole
object); only then work.py --done and a commit "<file>: <fn> (permuter)".
Progress: build/workers/perm-official.log (tools/orca/bars.py).
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import configure  # noqa: E402
import permute_queue  # noqa: E402
import work  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
PERM = ROOT / "build/decomp-permuter"
WORK = ROOT / "build/perm_off"
LOG = ROOT / "build/work/.permuted_official"
sys.path.insert(0, str(PERM))

CXX_ONLY = re.compile(r"\bclass\b|::|\btemplate\b|\bvirtual\b|\boperator\b|\bpublic:|\bprivate:|\bprotected:|"
                      r"\bnamespace\b|\bextern \"C\+\+\"|\bnew\b|\bdelete\b|&\s*\w+\s*[,)]|\binline\b")


def dock(cmd, timeout=None):
    # every compile here is on the container's own filesystem: no ee-cc mirror
    r = subprocess.run(["sh", str(ROOT / "tools/dock"), "sh", "-c", "export EE_CC_MIRROR=0; " + cmd], cwd=ROOT,
                       capture_output=True, text=True, timeout=timeout)
    return r.returncode, r.stdout + r.stderr


def top_items(text):
    """Top-level items of a C++ file: (kind, text) with kind "pp" for a
    preprocessor line, "func" for a function definition, "decl" otherwise.
    NON_MATCHING blocks and other #if blocks are taken whole as "pp"."""
    items, i, n = [], 0, len(text)
    while i < n:
        if text[i] in " \t\n":
            i += 1
            continue
        if text.startswith("//", i):
            i = text.find("\n", i) + 1 or n
            continue
        if text.startswith("/*", i):
            i = text.find("*/", i) + 2
            continue
        if text[i] == "#":
            if re.match(r"#\s*if", text[i:i + 8]):
                depth, j = 0, i
                while j < n:
                    line_end = text.find("\n", j)
                    line_end = n if line_end < 0 else line_end
                    s = text[j:line_end].strip()
                    if s.startswith("#if"):
                        depth += 1
                    elif s.startswith("#endif"):
                        depth -= 1
                        if depth == 0:
                            j = line_end
                            break
                    j = line_end + 1
                items.append(("ppblock", text[i:j]))
                i = j
                continue
            j = i
            while True:
                e = text.find("\n", j)
                e = n if e < 0 else e
                if text[e - 1:e] != "\\":
                    break
                j = e + 1
            items.append(("pp", text[i:e]))
            i = e
            continue
        # a declaration or definition: up to ';' at depth 0, or a '}' closing
        # a function body (a '{' after a ')')
        depth, j, start = 0, i, i
        kind = "decl"
        while j < n:
            c = text[j]
            if c == '"' or c == "'":
                q = c
                j += 1
                while j < n and text[j] != q:
                    j += 2 if text[j] == "\\" else 1
            elif text.startswith("//", j):
                j = text.find("\n", j)
                continue
            elif c == "{":
                if depth == 0 and re.search(r"\)\s*(?:const\s*)?(?:asm\([^)]*\)\s*)?$", text[start:j]):
                    kind = "func"
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0 and kind == "func":
                    j += 1
                    break
            elif c == ";" and depth == 0:
                j += 1
                break
            j += 1
        items.append((kind, text[start:j]))
        i = j
    return items


def plain_c(s):
    # C++'s f(...) is not C: (int, ...) here, and compile.sh writes it back
    s = s.replace("(...)", "(int, ...)")
    s = re.sub(r'\bextern\s+"C"\s*', "extern ", s)
    s = re.sub(r"\bextern\s+extern\b", "extern", s)
    s = re.sub(r"\bbool\b", "int", s)
    s = re.sub(r"\btrue\b", "1", s)
    s = re.sub(r"\bfalse\b", "0", s)
    return s


LIBC = [("sinf", "extern float sinf(float);"), ("cosf", "extern float cosf(float);"),
        ("sqrtf", "extern float sqrtf(float);"), ("fabsf", "extern float fabsf(float);"),
        ("atan2f", "extern float atan2f(float, float);"), ("atanf", "extern float atanf(float);"),
        ("strcpy", "extern char *strcpy(char *, const char *);"),
        ("strcmp", "extern int strcmp(const char *, const char *);"),
        ("strlen", "extern unsigned int strlen(const char *);"),
        ("memcmp", "extern int memcmp(const void *, const void *, size_t);"), ("rand", "extern int rand(void);")]


def raw_source(name, fn):
    """The C text before preprocessing: macros, the file's declarations up
    to the attempt, and the attempt; None when there is none."""
    text = (ROOT / "src" / f"{name}.cpp").read_text(encoding="utf8", errors="replace")
    m = work.nm_block(text, name, fn)
    if not m:
        return None
    before = text[:m.start()]
    # include/target.h is plain C (ALIGNED, PS2_REG, u_long128, ...); of
    # ror.h only its C part: ASSERT with the file's own name for __FILE__,
    # and ASM_NOTHROW as a mark that compile.sh turns back into throw()
    out = [f'#line 1 "{name}.cpp"',
           '#define ROR_H',          # its C part is below; its C++ part must not come in through a header
           '#include "target.h"',
           '#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))',
           'typedef unsigned int size_t;',
           # C++ wants them declared (g++ expands them as builtins all the same)
           'extern void *memcpy(void *, const void *, size_t);',
           'extern void *memset(void *, int, size_t);',
           'extern void ror_assert(const char *file, int line, const char *expr);',
           # the C library calls attempts make (R35: undeclared sinf, cosf,
           # strcpy), each only when the file does not declare it itself
           *[d for n, d in LIBC if not re.search(rf"\b{n}\s*\(", before)],
           '#ifndef ASSERT_FILE',
           '#define ASSERT_FILE __FILE__',
           '#endif',
           '#define ASSERT(e) ((e) ? (void)0 : ror_assert(ASSERT_FILE, __LINE__, #e))',
           '#define ASSERT_S(e, str) ((e) ? (void)0 : ror_assert(ASSERT_FILE, __LINE__, str))',
           '#define ASM_NOTHROW __attribute__((ror_nothrow))']
    PRELUDE = len(out)
    for kind, it in top_items(before):
        if kind == "pp":
            if re.match(r"#\s*define\s", it) and "M2C_FIELD" not in it and "PS2_REG" not in it:
                out.append(it)
            # the file's own headers (src/**.h): their types are what the
            # attempt uses; keep_parsable turns their classes into C structs
            inc = re.match(r'#\s*include\s+"([^"]+)"', it)
            if inc and inc.group(1) not in ("include_asm.h", "ror.h", "target.h") \
                    and ((ROOT / "src" / inc.group(1)).exists() or (ROOT / "src" / Path(name).parent / inc.group(1)).exists()):
                out.append(it)
        elif kind == "decl":
            # everything but what is never C; the rest is kept when the
            # parser accepts it (keep_parsable), not guessed from its words
            if "INCLUDE_ASM" not in it and "INCLUDE_RODATA" not in it \
                    and not it.lstrip().startswith(("using", "static_assert", "STATIC_ASSERT", "template")):
                out.append(plain_c(it))
    out.append(plain_c(m.group(1)))
    # C++ lets a struct's tag stand alone as a type name, C does not: a
    # typedef of each tag defined here (valid in both; the code is the same)
    body = "\n".join(out)
    tags = sorted(set(re.findall(r"\b(struct|union)\s+(?:(?:__attribute__\s*\(\(.*?\)\)|ALIGNED\(\d+\))\s*)?([A-Za-z_]\w*)\s*\{", body)))
    typedefs = [f"typedef {kind} {tag} {tag};" for kind, tag in tags]
    return "\n".join(out[:PRELUDE] + typedefs + out[PRELUDE:]) + "\n"


def parses(text):
    from perm_pycparser import c_parser
    try:
        c_parser.CParser().parse(text)
        return True
    except Exception:
        return False


def parse_error_line(text):
    """The 1-based line where pycparser stops on text, or None."""
    from perm_pycparser import c_parser
    try:
        c_parser.CParser().parse(text)
        return None
    except Exception as e:
        m = re.search(r":(\d+):\d+:", str(e))
        return int(m.group(1)) if m else None


IGNORED = []    # statements of the target that pycparser cannot read (keep_parsable)


def ignore_unparsable(prefix, func, tries=8):
    """The target function with the statements pycparser refuses replaced by
    an empty statement, as long as that makes it parse (R35: 37 near misses
    were refused for some C++ in one line: a reference, a method call); the
    statements go to IGNORED, and prepare() wraps them in PERM_IGNORE so
    the permuter leaves them as they are and randomizes the rest. None when
    it cannot be made to parse (a line that is not a whole statement)."""
    base = prefix.count("\n") + (1 if prefix else 0)
    lines = func.split("\n")
    found = []
    for _ in range(tries):
        trial = "\n".join(lines)
        if parses(prefix + ("\n" if prefix else "") + trial):
            IGNORED[:] = found
            return trial
        n = parse_error_line(prefix + ("\n" if prefix else "") + trial)
        if n is None:
            return None
        k = n - 1 - base
        if not 0 < k < len(lines) - 1:
            return None
        stmt = lines[k].strip()
        # only a whole statement on its own line: balanced, ends in ';', no block
        if not stmt.endswith(";") or "{" in stmt or "}" in stmt or stmt.count("(") != stmt.count(")") \
                or stmt.startswith(("if", "for", "while", "switch", "return;", "case", "default")):
            return None
        found.append(stmt)
        lines[k] = lines[k][:len(lines[k]) - len(lines[k].lstrip())] + ";"
    return None


def restore_ignored(base, fn):
    """keep_parsable left an empty statement where each IGNORED one was (so
    pycparser could read the rest); put them back, in order, in the target."""
    if not IGNORED:
        return base
    m = re.search(rf"^[^\n;{{}}]*\b{re.escape(fn)}\s*\([^;{{]*\)\s*\{{", base, re.M)
    if not m:
        return base
    head, tail = base[:m.start()], base[m.start():]
    lines = tail.split("\n")
    todo = list(IGNORED)
    for k, ln in enumerate(lines):
        if todo and ln.strip() == ";":
            lines[k] = ln[:len(ln) - len(ln.lstrip())] + todo.pop(0)
    return head + "\n".join(lines)


def wrap_ignored(base, fn):
    """prepare(): the IGNORED statements back in, as PERM_IGNORE(...), and the
    target function in PERM_RANDOMIZE(...) (with a PERM macro in it the
    permuter only randomizes inside PERM_RANDOMIZE)."""
    if not IGNORED:
        return base
    m = re.search(rf"^[^\n;{{}}]*\b{re.escape(fn)}\s*\([^;{{]*\)\s*\{{", base, re.M)
    if not m:
        return base
    depth, i = 0, base.index("{", m.end() - 1)
    while i < len(base):
        depth += {"{": 1, "}": -1}.get(base[i], 0)
        if depth == 0:
            break
        i += 1
    func = base[m.start():i + 1]
    for stmt in IGNORED:
        func = func.replace(stmt, f"PERM_IGNORE({stmt})", 1)
    if not func.startswith("PERM_RANDOMIZE("):
        func = f"PERM_RANDOMIZE({func})"
    return base[:m.start()] + func + base[i + 1:]


def members(body):
    """A class body's top-level members: the text of each declaration up to
    its ';', and each inline function as one item (body included)."""
    out, depth, start, i = [], 0, 0, 0
    while i < len(body):
        c = body[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and re.search(r"\)\s*(?:const\s*)?(?::[^{;]*)?\{", body[start:i + 1], re.S) \
                    and not re.match(r"\s*(?:struct|class|union|enum)\b[^({;]*\{", body[start:i + 1]):
                out.append(body[start:i + 1])         # an inline method or constructor (not a nested type)
                start = i + 1
        elif c == ";" and depth == 0:
            out.append(body[start:i + 1])
            start = i + 1
        i += 1
    return [m.strip() for m in out if m.strip() and m.strip() != ";"]


FIELD = re.compile(r"^(?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_][\w\s\*]*?"
                   r"[\s\*]([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?;$", re.S)


# __attribute__((...)) with one level of inner parentheses: aligned(16)
# (a lazy ".*?\)\)" stopped at "(16))" and left a ")" behind, which made
# every class with an aligned member opaque)
ATTR = re.compile(r"\s*__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)")


def c_struct(item, structs, sizes=None):
    """A C++ class/struct definition as a C struct with the same layout, as
    g++ 2.96 lays it out: the bases' fields first (flattened, so code using
    an inherited field still finds it by name), then its own data members,
    then a vtable pointer at the end of the first class in the line that
    declares a virtual function. Methods, access labels, static members
    and nested types go. Unchanged when it is not a class definition; None
    when it cannot be expressed (then the parser decides)."""
    m = re.match(r"\s*(class|struct)\s+((?:__attribute__\s*\(\(.*?\)\)\s*)*)([A-Za-z_]\w*)\s*(?::\s*([^{]+?))?\s*\{(.*)\}\s*"
                 r"((?:__attribute__\s*\(\(.*?\)\)\s*)*);\s*$", item, re.S)
    fwd = re.match(r"\s*(class|struct)\s+([A-Za-z_]\w*)\s*;\s*$", item)
    if fwd:
        return f"typedef struct {fwd.group(2)} {fwd.group(2)};"
    if not m:
        return item
    _, pre_attrs, name, bases, body, attrs = m.groups()
    # aligned(16) and such keep the layout: before or after the body, at the end
    attrs = " ".join(a.strip() for a in (pre_attrs, attrs) if a and a.strip())
    attrs = (" " + attrs) if attrs else ""
    sizes = sizes if sizes is not None else {}
    fields, vptr = [], False
    for b in (bases or "").split(","):
        b = re.sub(r"\b(public|private|protected|virtual)\b", "", b).strip()
        if not b:
            continue
        BASES.setdefault(name, []).append(b)
        if b not in structs:
            return opaque(name, structs, sizes)   # a base we could not lay out
        bf, bv = structs[b]
        fields += bf
        vptr = vptr or bv
    body = re.sub(r"\b(public|private|protected)\s*:", "", body)
    # nested types go to file scope under the class's name (two classes may
    # both have a Node): Outer_Node, and Outer::Node elsewhere is renamed too
    for nested in set(re.findall(r"(?:struct|class|union)\s+([A-Za-z_]\w*)\s*\{", body)):
        if not nested.startswith(name + "_"):
            body = re.sub(rf"\b{nested}\b", f"{name}_{nested}", body)
            NESTED[f"{name}::{nested}"] = f"{name}_{nested}"
    own_virtual = False
    hoisted = []
    for mem in members(body):
        if re.search(r"\bvirtual\b", mem):
            own_virtual = True
        # a pointer to member function: g++ 2.96 stores {short delta, short
        # index, pfn}, 8 bytes
        pm = re.match(r"^[^;()]*\(\s*[A-Za-z_]\w*\s*::\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\([^;]*\)\s*;$", mem, re.S)
        if pm:
            fields.append(f"struct {{ short delta; short index; void *pfn; }} {pm.group(1)};")
            continue
        # a nested struct/union with a declarator is a member as it is
        if re.match(r"(?:struct|union)\b[^;{]*\{.*\}\s*[A-Za-z_]\w*(?:\s*\[[^\]]*\])*\s*;$", mem, re.S):
            fields.append(re.sub(r"\b(public|private|protected)\s*:", "", mem))
            continue
        # a nested type alone: hoisted to file scope (C has no nested scope)
        if re.match(r"(?:struct|class)\s+(?:__attribute__\s*\(\(.*?\)\)\s*)*[A-Za-z_]\w*\s*(?::[^{]*)?\{.*\}\s*"
                    r"(?:__attribute__\s*\(\(.*?\)\)\s*)*;$", mem, re.S):
            h = c_struct(mem, structs, sizes)
            if h:
                hoisted.append(h)
            continue
        if re.match(r"enum\b[^;]*\{.*\}\s*;$", mem, re.S):
            hoisted.append(mem)
            continue
        # (an __attribute__((aligned(16))) member is a field, not a method: its
        # parentheses do not count; dropping those shifted every later field)
        noattr = ATTR.sub("", mem)
        if (re.search(r"\(", noattr) and not re.search(r"\(\s*\*", noattr)) or mem.endswith("}") \
                or re.match(r"(static|typedef|friend|using|enum|struct|union|class)\b", mem):
            mi = method_info(name, mem)       # a method: kept apart, as a C function if called
            if mi:
                METHODS.setdefault(name, {})[mi[0]] = mi[1]
            continue                          # methods, ctors, statics, other nested types
        mem = re.sub(r"\bmutable\s+", "", mem)
        if "<" in mem and TEMPLATES:
            mem = template_uses(mem, structs, sizes)
        # 'float x, y, z;' / 'Node *prev, *next;': one field per declarator
        if "," in mem and "(" not in mem and "{" not in mem:
            parts = [p.strip() for p in mem.rstrip(";").split(",")]
            g = re.match(r"^(.*?)([\s\*]*[A-Za-z_]\w*(?:\s*\[[^\]]*\])*)$", parts[0], re.S)
            if g and g.group(1).strip():
                typ = g.group(1).strip()
                for d in [g.group(2).strip()] + parts[1:]:
                    fields.append(f"{typ} {d};")
                continue
        bare = ATTR.sub("", mem)   # aligned(64) and such stay in the field
        if FIELD.match(bare) or re.search(r"\(\s*\*\s*\w+\s*\)", mem):
            fields.append(mem)
        else:
            return opaque(name, structs, sizes)
    if own_virtual and not vptr:
        fields.append(f"void *_vptr_{name};")
        vptr = True
    structs[name] = (fields, vptr)
    return ("\n".join(hoisted + [""]) if hoisted else "") + \
        f"typedef struct {name} {name};\nstruct {name} {{\n    " + "\n    ".join(fields or ["char _empty;"]) + f"\n}}{attrs};"


# ---- Non-virtual method calls as plain C calls. A method gets the object as
# its first argument in $a0 either way, so 'p->m(x)' and 'C__m((C *)(p), x)'
# compile to the same code: the inline methods of the headers become static
# inline C functions with an explicit this_, the others extern declarations
# with the game's mangled name. Virtual calls (through the vtable) stay out.

METHODS, BASES = {}, {}    # class -> {method: info}, class -> [bases]; per keep_parsable call
HELPERS = {}               # "C__m" -> "m" for the helpers made (apply_output turns calls back)
NESTED = {}                # "Outer::Inner" -> "Outer_Inner" for the hoisted nested types

METHOD_DEF = re.compile(r"^(?P<head>[^{;]*?)\b(?P<m>[A-Za-z_]\w*)\s*\((?P<params>[^(){};]*)\)\s*(?P<const>const)?\s*"
                        r"(?:asm\s*\(\s*\"(?P<label>[^\"]+)\"\s*\))?\s*(?:\{(?P<body>.*)\}|;)$", re.S)


def method_info(cls, mem):
    """(name, dict) for a non-virtual, non-static method member, or None."""
    m = METHOD_DEF.match(mem.strip())
    if not m or m.group("m") in (cls, "operator") or "~" in m.group("head"):
        return None
    head = m.group("head").strip()
    if re.search(r"\b(virtual|static|friend|operator|template)\b", head) or not head:
        return None
    params = m.group("params").strip()
    if "&" in params or "=" in params or "..." in params:
        return None                        # references, defaults, varargs: not as C
    ret = re.sub(r"\binline\b", "", head).strip()
    return m.group("m"), {"cls": cls, "ret": ret, "params": "" if params == "void" else params,
                          "body": m.group("body"), "label": m.group("label"), "const": bool(m.group("const"))}


def link_name(cls, name, info):
    """The symbol a call to cls::name links to: its asm label, the game's
    mangled name from the symbols, or g++ 2.96's mangling of it."""
    return info["label"] or mangled(cls, name) or mangle(cls, name, info["params"], info["const"])


def field_names(fields):
    out = set()
    for f in fields:
        g = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?;\s*$", f)
        if g:
            out.add(g.group(1))
    return out


def operand_before(code, end):
    """Start index of the expression that ends at code[end] (the receiver
    before '->' or '.'): names, member chains, [index] and (calls/parens)."""
    i = end
    while True:
        while i > 0 and code[i - 1] in " \t":
            i -= 1
        if i > 0 and code[i - 1] in ")]":
            close = code[i - 1]
            opn = "(" if close == ")" else "["
            depth, j = 0, i - 1
            while j >= 0:
                depth += {close: 1, opn: -1}.get(code[j], 0)
                if depth == 0:
                    break
                j -= 1
            i = j
            continue
        j = i
        while j > 0 and (code[j - 1].isalnum() or code[j - 1] == "_"):
            j -= 1
        if j == i:
            return i
        i = j
        k = i
        while k > 0 and code[k - 1] in " \t":
            k -= 1
        if code[k - 2:k] == "->":
            i = k - 2
        elif k > 0 and code[k - 1] == "." and not code[k - 2:k - 1].isdigit():
            i = k - 1
        else:
            return i


def resolve(name, methods, bases, receiver_cls=None):
    """The class whose method 'name' a call means: the receiver's class or
    the nearest base defining it; else the only class defining it."""
    def up(c):
        seen = []
        while c and c not in seen:
            seen.append(c)
            if name in methods.get(c, {}):
                return c
            c = (bases.get(c) or [None])[0]
        return None
    owner = up(receiver_cls) if receiver_cls else None
    if not receiver_cls:
        owners = [c for c, ms in methods.items() if name in ms]
        owner = owners[0] if len(owners) == 1 else None
    # only a method a C function can stand for: inline body, asm label or a
    # known mangled name (else the call stays and the parser decides)
    if owner:
        info = methods[owner][name]
        if info["body"] is None and not link_name(owner, name, info):
            return None
    return owner


def receiver_class(operand, code, structs):
    """The class of a plain-name receiver from its declaration in code."""
    if not re.fullmatch(r"[A-Za-z_]\w*", operand.strip()):
        return None
    m = re.search(rf"\b([A-Za-z_]\w*)\s*\*?\s*(?:const\s*)?\b{re.escape(operand.strip())}\b\s*(?:=|;|\[|,|\))", code)
    return m.group(1) if m and m.group(1) in structs else None


def rewrite_calls(code, methods, bases, structs, used, this_cls=None, fields=()):
    """code with every resolvable non-virtual method call made a C call;
    the helpers it needs are added to used."""
    names = {n for ms in methods.values() for n in ms}
    out, pos = [], 0
    # group 3: an unqualified call, only inside a method's body
    pat = re.compile(r"(->|\.)\s*([A-Za-z_]\w*)\s*\(|" + (r"(?<![\w.>])([A-Za-z_]\w*)\s*\(" if this_cls else r"(?!)(x)"))
    for m in pat.finditer(code):
        name = m.group(2) or m.group(3)
        if name not in names or m.start() < pos:
            continue
        if m.group(3):                         # an unqualified call inside a method body
            if name in fields:
                continue
            cls = resolve(name, methods, bases, this_cls)
            if not cls:
                continue
            out.append(code[pos:m.start()] + f"{cls}__{name}(({cls} *)this_")
            used.add((cls, name))
            pos = m.end()
            out.append("" if re.match(r"\s*\)", code[pos:]) else ", ")
            continue
        start = operand_before(code, m.start())
        if start < pos:
            continue
        operand = code[start:m.start()].strip()
        if not operand:
            continue
        cls = resolve(name, methods, bases, receiver_class(operand, code, structs))
        if not cls:
            continue
        arg = f"({cls} *)({operand})" if m.group(1) == "->" else f"({cls} *)&({operand})"
        out.append(code[pos:start] + f"{cls}__{name}({arg}")
        used.add((cls, name))
        pos = m.end()
        out.append("" if re.match(r"\s*\)", code[pos:]) else ", ")
    out.append(code[pos:])
    return "".join(out)


BUILTIN = {"void": "v", "char": "c", "signed char": "Sc", "unsigned char": "Uc", "short": "s",
           "unsigned short": "Us", "int": "i", "unsigned int": "Ui", "unsigned": "Ui", "long": "l",
           "unsigned long": "Ul", "long long": "x", "unsigned long long": "Ux", "float": "f",
           "double": "d", "bool": "b", "u_int": "Ui", "u_char": "Uc", "u_short": "Us", "u_long": "Ul"}


TYPE_WORDS = {"void", "char", "short", "int", "long", "float", "double", "bool", "unsigned", "signed", "const"}


def mangle_type(t):
    """g++ 2.x code of one parameter type ('const char *p' -> 'PCc'), or None."""
    toks = re.sub(r"\b(struct|class|register)\b", " ", t).replace("*", " * ").split()
    if len(toks) >= 2 and re.fullmatch(r"[A-Za-z_]\w*", toks[-1]) and toks[-1] not in TYPE_WORDS:
        toks.pop()                         # the parameter's name
    code = ""
    while toks and toks[-1] == "*":
        toks.pop()
        code += "P"
    if toks and toks[0] == "const":
        toks = toks[1:]
        code += "C"
    t = " ".join(toks)
    base = BUILTIN.get(t)
    if base is None:
        if not re.fullmatch(r"[A-Za-z_]\w*", t):
            return None
        base = ("" if code else "G") + f"{len(t)}{t}"   # a class by value is G<len><name>
    return code + base


def mangle(cls, name, params, const):
    """cls::name's g++ 2.96 mangled name for simple signatures, or None
    (the back-references g++ writes for a repeated class type are not made)."""
    codes, seen = [], []
    for p in [p for p in params.split(",") if p.strip()]:
        c = mangle_type(p)
        if c is None:
            return None
        core = c.lstrip("PCG")
        if core[:1].isdigit():
            if core in seen:
                return None
            seen.append(core)
        codes.append(c)
    return f"{name}__{'C' if const else ''}{len(cls)}{cls}{''.join(codes) or 'v'}"


SYMBOLS = None


def mangled(cls, name):
    """The game's mangled name for cls::name (symbols/ghidra_symbols.tsv),
    when there is exactly one."""
    global SYMBOLS
    if SYMBOLS is None:
        SYMBOLS = {}
        try:
            for ln in (ROOT / "symbols/ghidra_symbols.tsv").read_text(encoding="utf8").splitlines()[1:]:
                w = ln.split("\t")
                if len(w) >= 7 and w[2] and w[6]:
                    SYMBOLS.setdefault((w[2], w[3]), []).append(w[6])
        except OSError:
            pass
    got = SYMBOLS.get((cls, name), [])
    return got[0] if len(got) == 1 else None


def helper(cls, name, info, methods, bases, structs, used):
    """The C function standing for cls::name, or None."""
    params = f"{cls} *this_" + (f", {info['params']}" if info["params"] else "")
    if info["body"] is None:
        label = link_name(cls, name, info)
        return f'extern {info["ret"]} {cls}__{name}({params}) asm("{label}");' if label else None
    fields = field_names(structs.get(cls, ([], False))[0])
    own = {p.split()[-1].lstrip("*") for p in info["params"].split(",") if p.strip()}
    body = re.sub(r"\bthis\s*->", "this_->", info["body"])
    body = re.sub(r"(?<![\w.>])\*\s*this\b", "(*this_)", body)
    body = re.sub(rf"(?<![\w.>])\b({'|'.join(map(re.escape, sorted(fields - own))) or '(?!)'})\b(?!\s*\()",
                  r"this_->\1", body)
    body = rewrite_calls(body, methods, bases, structs, used, this_cls=cls, fields=fields)
    return f"static inline {info['ret']} {cls}__{name}({params}) {{{body}}}"


def method_calls_back(code, helpers):
    """The C calls of the helpers turned back into C++ method calls:
    'C__m((C *)(p), x)' -> '(p)->m(x)', 'C__m((C *)&(o))' -> '(o).m()'."""
    for cname, m in helpers.items():
        cls = cname[:-len(m) - 2]
        while True:
            k = code.find(cname + "(")
            if k < 0:
                break
            i, depth, args, start = k + len(cname) + 1, 1, [], k + len(cname) + 1
            while i < len(code) and depth:
                c = code[i]
                depth += {"(": 1, ")": -1}.get(c, 0)
                if (c == "," and depth == 1) or depth == 0:
                    args.append(code[start:i].strip())
                    start = i + 1
                i += 1
            first, rest = args[0], [a for a in args[1:] if a]
            g = re.fullmatch(rf"\(\s*{re.escape(cls)}\s*\*\s*\)\s*(&?)\s*\((.*)\)", first, re.S)
            if g:
                call = f"({g.group(2)}){'.' if g.group(1) else '->'}{m}({', '.join(rest)})"
            else:
                call = f"(({cls} *)({first}))->{m}({', '.join(rest)})"
            code = code[:k] + call + code[i:]
    return code


# ---- Class templates (game/gamlist.h's GamList<T>, GamPool<T, N>): each use
# as a member type becomes a concrete struct (GamPool_int_8), its nested types
# renamed after it (GamList_int_Node), the parameters put in as text.
TEMPLATES = {}             # name -> (params, bases, body); per keep_parsable call
INSTANCES = []             # struct texts made, emitted before the struct that used them


def template_def(item):
    m = re.match(r"\s*template\s*<([^>]*)>\s*(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::\s*([^{]+?))?\s*\{(.*)\}\s*;\s*$",
                 item, re.S)
    if not m:
        return False
    params = [p.split()[-1] for p in m.group(1).split(",") if p.strip()]
    TEMPLATES[m.group(2)] = (params, m.group(3) or "", m.group(4))
    return True


def instance(tname, args, structs, sizes):
    """The concrete struct name for tname<args> (made on first use), or None."""
    if tname not in TEMPLATES:
        return None
    params, bases, body = TEMPLATES[tname]
    args = [a.strip() for a in args]
    if len(args) != len(params):
        return None
    name = tname + "_" + "_".join(re.sub(r"\W+", "", a) for a in args)
    if name in structs:
        return name
    def subst(text):
        for p, a in zip(params, args):
            text = re.sub(rf"\b{re.escape(p)}\b", a, text)
        return re.sub(r"\btypename\s+", "", text)
    body, bases = subst(body), subst(bases)
    # its nested types get its name
    for nested in re.findall(r"(?:struct|class)\s+([A-Za-z_]\w*)\s*\{", body):
        body = re.sub(rf"\b{nested}\b", f"{name}_{nested}", body)
    # X<args> in its bases and members: instances too
    body = template_uses(body, structs, sizes)
    bases = template_uses(bases, structs, sizes)
    text = c_struct(f"class {name}{' : ' + bases if bases.strip() else ''} {{{body}}};", structs, sizes)
    if text is None:
        return None
    INSTANCES.append(text)
    return name


def template_uses(text, structs, sizes):
    """Each X<args> (and X<args>::Nested) in text as its instance's name."""
    def one(m):
        inst = instance(m.group(1), m.group(2).split(","), structs, sizes)
        if not inst:
            return m.group(0)
        return inst + (f"_{m.group(3)}" if m.group(3) else "")
    return re.sub(r"\b([A-Za-z_]\w*)\s*<([^<>;{}]*)>(?:\s*::\s*([A-Za-z_]\w*))?", one, text)


def opaque(name, structs, sizes):
    """A class we cannot lay out field by field, as bytes of its known size
    (STATIC_ASSERT(sizeof(X) == N) in the headers): code reaching into it
    is lost, but structs holding it and pointers to it keep their layout.
    None when its size is unknown."""
    if name not in sizes:
        return None
    structs[name] = ([f"char _opaque[{sizes[name]:#x}];"], False)
    return f"typedef struct {name} {name};\nstruct {name} {{\n    char _opaque[{sizes[name]:#x}];\n}};"


def class_sizes(text):
    """{class: size} from the STATIC_ASSERT(sizeof(X) == N) lines (and the
    typedef'd negative-array form they expand to)."""
    out = {}
    for m in re.finditer(r"sizeof\s*\(\s*([A-Za-z_]\w*)\s*\)\s*==\s*(0x[0-9A-Fa-f]+|\d+)", text):
        out[m.group(1)] = int(m.group(2), 0)
    return out


def unwrap_extern_c(text):
    """'extern "C" { ... }' blocks (SDK headers) without their braces: C has
    none, and top_items would take a whole block for one declaration."""
    while True:
        m = re.search(r'extern\s+"C"\s*\{', text)
        if not m:
            return text
        depth, i = 0, m.end() - 1
        while i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            if depth == 0:
                break
            i += 1
        text = text[:m.start()] + text[m.end():i] + text[i + 1:]


_OFFSETS = None


def member_offsets():
    """{class: [(member, offset)]} from the headers' `// +0x..` comments (and
    m_unkXXXX names), in declaration order: the raw headers, since the
    preprocessed text has no comments."""
    global _OFFSETS
    if _OFFSETS is not None:
        return _OFFSETS
    _OFFSETS = {}
    for d in ("src", "include"):
        for h in (ROOT / d).rglob("*.h"):
            text = h.read_text(encoding="utf8", errors="replace")
            for m in re.finditer(r"^(?:class|struct)\s+(?:__attribute__\s*\(\(.*?\)\)\s*)?([A-Za-z_]\w*)[^;{]*\{", text, re.M):
                depth, i = 1, m.end()
                while i < len(text) and depth:
                    depth += {"{": 1, "}": -1}.get(text[i], 0)
                    i += 1
                rows = []
                for ln in text[m.end():i].split("\n"):
                    g = re.match(r"^\s*[^/(){};]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*"
                                 r"(?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*)?;\s*//\s*\+0x([0-9A-Fa-f]+)", ln)
                    if not g:
                        g = re.match(r"^\s*[^/(){};]*?\b(m_(?:unk|pad)([0-9A-Fa-f]+))\s*(?:\[[^\]]*\]\s*)*;", ln)
                        if g:
                            rows.append((g.group(1), int(g.group(2), 16)))
                        continue
                    rows.append((g.group(1), int(g.group(2), 16)))
                if rows:
                    _OFFSETS.setdefault(m.group(1), rows)
    return _OFFSETS


def fill_incomplete(text, known=None):
    """A by-value member whose struct has no definition here (a class the
    converter could not lay out) made the whole containing struct fail to
    compile, and everything using it (R35: m_model, m_scene, m_actor;
    "undefined type struct MagScene"). Such a member becomes bytes of exactly
    its slot: from its own offset to the next member's, both from the
    headers' offset comments. Unknown offsets leave it as it was."""
    offs = member_offsets()
    defined = set(re.findall(r"\bstruct\s+([A-Za-z_]\w*)\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?\{", text))
    defined |= set(known or ())     # the structs converted elsewhere (keep_parsable's items)
    basic = {"char", "short", "int", "long", "float", "double", "unsigned", "signed", "void", "u8", "s8", "u16",
             "s16", "u32", "s32", "u64", "s64", "f32", "size_t", "u_long128", "u_int", "u_char", "u_short", "u_long"}
    member = re.compile(r"^([ \t]+)(?:struct\s+)?([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*((?:\[[^\]]*\]\s*)*);", re.M)
    typedefs = dict(re.findall(r"\btypedef\s+(?:struct|union)\s+(\w+)\s+(\w+)\s*;", text))
    other = set(re.findall(r"\btypedef\s+(?!struct|union)[^;]*?\b([A-Za-z_]\w*)\s*;", text))

    def body(m):
        name, inner = m.group(1), m.group(2)
        rows = offs.get(name, [])
        for base in BASES.get(name, []):
            rows = rows + offs.get(base, [])
        where = {n: o for n, o in rows}

        def one(mm):
            typ, field = mm.group(2), mm.group(3)
            tag = {v: k for k, v in typedefs.items()}.get(typ, typ)
            if typ in basic or typ in other or tag in defined or "*" in mm.group(0):
                return mm.group(0)
            if field not in where:
                return mm.group(0)
            o = where[field]
            later = sorted(v for v in where.values() if v > o)
            if not later:
                return mm.group(0)
            return f"{mm.group(1)}unsigned char {field}[{later[0] - o:#x}];"   # (no comment: pycparser has none)
        return f"struct {name} {{" + member.sub(one, inner) + "\n};"
    return re.sub(r"\bstruct\s+([A-Za-z_]\w*)\s*\{(.*?)\n\}\s*;", body, text, flags=re.S)


def keep_parsable(pre, fn):
    """The preprocessed text with each top-level item kept only when the
    parser accepts it after the ones already kept; the function must stay.
    C++ class definitions (from the file's headers) become C structs first."""
    pre = unwrap_extern_c(pre)
    items = [it for kind, it in top_items(pre) if kind != "pp"]
    structs = {}
    sizes = class_sizes(pre)
    METHODS.clear()
    BASES.clear()
    HELPERS.clear()
    TEMPLATES.clear()
    NESTED.clear()
    conv = []
    for it in items:
        if re.match(r"\s*template\b", it):
            template_def(it)
            continue
        for q, flat in NESTED.items():
            if q.split("::")[0] in it:
                it = re.sub(rf"\b{q.replace('::', r'\s*::\s*')}\b", flat, it)
        del INSTANCES[:]
        c = c_struct(it, structs, sizes) if re.match(r"\s*(class|struct)\b", it) else it
        conv.extend(INSTANCES)                 # template instances it needed, before it
        if c is not None:
            conv.append(c)
    # a by-value member of a class that could not be converted: bytes of its
    # exact slot, before the parser filter (else the parser drops the whole
    # container: MagScene held DogActor m_actor[8])
    ok_names = set(structs)
    conv = [fill_incomplete(it, ok_names) if re.match(r"\s*(?:typedef\s+)?struct\s+\w+\s*\{", it)
            or "\nstruct " in it else it for it in conv]
    # a base class pointer parameter of a declared function as void *: the
    # flattened structs lost their C++ bases, so g++ would refuse a derived
    # pointer for it (same code: a pointer is a pointer)
    based = {b for bs in BASES.values() for b in bs}
    if based:
        bre = re.compile(rf"\b(?:struct\s+)?(?:{'|'.join(map(re.escape, sorted(based)))})\s*\*(?!\s*\*)")
        for k, it in enumerate(conv):
            if re.search(r"\)\s*(?:asm\s*\([^)]*\)\s*)?;\s*$", it) and "{" not in it and "(" in it:
                head, sep, rest = it.partition("(")
                conv[k] = head + sep + bre.sub("void *", rest)
    # method calls in the file's functions as C calls, and the C functions
    # standing for the methods called (recursively), just before the target
    used, done, helpers = set(), set(), []
    for k, it in enumerate(conv):
        if re.search(r"\)\s*\{", it) and not re.match(r"\s*(typedef|struct|union|enum)\b", it):
            conv[k] = rewrite_calls(it, METHODS, BASES, structs, used)
    while used - done:
        cls, name = sorted(used - done)[0]
        done.add((cls, name))
        h = helper(cls, name, METHODS[cls][name], METHODS, BASES, structs, used)
        if h:
            helpers.append(h)
            HELPERS[f"{cls}__{name}"] = name
    t = next((k for k, it in enumerate(conv) if re.search(rf"\b{re.escape(fn)}\s*\([^;{{]*\)\s*\{{", it)), None)
    if t is not None and helpers:
        conv[t:t] = list(reversed(helpers))    # a helper's own helpers were added after it
    items = conv
    kept, kept_structs = [], set()
    IGNORED.clear()
    # size checks of the C++ layouts (STATIC_ASSERT's negative-array
    # typedefs): the flattened C structs may differ in tail padding, and a
    # check is no code; every result is verified byte for byte by work.py
    items = [it for it in items if not re.match(r"\s*typedef\s+char\s+\w+\s*\[[^;]*sizeof", it)]
    for it in items:
        is_target = re.search(rf"\b{re.escape(fn)}\s*\([^;{{]*\)\s*\{{", it) is not None
        trial = "\n".join(kept + [it])
        if parses(trial):
            kept.append(it)
        elif is_target:
            fixed = ignore_unparsable("\n".join(kept), it)
            if fixed is None:
                return None
            kept.append(fixed)
            it = fixed
        elif "struct " in it and "{" in it:
            # a struct the parser refuses for a by-value member whose type
            # did not make it (MagScene's MagLifeBwn m_bwn): that member as
            # bytes of its slot, and try once more
            filled = fill_incomplete(it, kept_structs)
            if filled != it and parses("\n".join(kept + [filled])):
                kept.append(filled)
                it = filled
        if kept and kept[-1] is it:
            kept_structs |= set(re.findall(r"\bstruct\s+([A-Za-z_]\w*)\s*\{", it))
    text = "\n".join(kept) + "\n"
    return text if re.search(rf"\b{re.escape(fn)}\s*\(", text) else None


COMPILE = """#!/bin/sh
# decomp-permuter's compiler: $1 input.c -o $3 output.o. The C file goes in
# extern "C" { } and is compiled as C++ with the build's flags.
set -e
out=$(cd "$(dirname "$3")" && pwd)/$(basename "$3")
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
{ printf 'extern "C" {\\n'; sed 's/(int, \\.\\.\\.)/(...)/g; s/__attribute__((ror_nothrow))/throw()/g' "$1"; printf '\\n}\\n'; } > "$d/x.cpp"
cd "$d"
# -fpermissive: the flattened structs lost their C++ bases, so a derived
# pointer passed for a base one is only a warning (no effect on the code)
ee-cc @COMPILER@ @CFLAGS@ -fpermissive -c x.cpp -o out.o 2>"$d/err" || { cat "$d/err" >&2; exit 1; }
python3 /work/tools/fix_hi16.py out.o >/dev/null
cp out.o "$out"
"""


COMPILE_C = """#!/bin/sh
# decomp-permuter's compiler for a plain C file: $1 input.c -o $3 output.o,
# with the file's own compiler and flags (configure.compile_cmd).
set -e
out=$(cd "$(dirname "$3")" && pwd)/$(basename "$3")
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
sed 's/__attribute__((ror_nothrow))//g' "$1" > "$d/x.c"
cd "$d"
{ @CMD@ ; } 2>"$d/err" || { cat "$d/err" >&2; exit 1; }
cp out.o "$out"
"""


# Pass weights (2026-12-01). Zero: passes whose results the merge refuses
# (tools/rules_check.py, docs/WORKER_CHEATSHEET.md "no fake matches": x + 0,
# x ^ 0, masks, dummy commas or locals, self-assignments) or that find false
# bests by deleting real code (R28: Smoke's remove_stmt). Raised: the
# passes behind what closed functions by hand (tools/techniques.py over
# 2051 commits: statement order 43, inline helper 41, width/type 27,
# branch/condition 22, locals/temps 19, addu operand order).
WEIGHTS = {
    **{k: 0 for k in ("perm_xor_zero", "perm_mult_zero", "perm_add_mask", "perm_dummy_comma_expr",
                      "perm_add_self_assignment", "perm_empty_stmt", "perm_pad_var_decl", "perm_remove_ast",
                      "perm_remove_var", "perm_duplicate_assignment", "perm_add_sub", "perm_sameline",
                      "perm_alias_array")},
    "perm_reorder_stmts": 40, "perm_reorder_decls": 20, "perm_temp_for_expr": 100, "perm_split_assignment": 20,
    "perm_refer_to_var": 15, "perm_randomize_internal_type": 20, "perm_randomize_external_type": 10,
    "perm_randomize_function_type": 10, "perm_cast_simple": 15, "perm_condition": 20, "perm_reverse_cond": 10,
    "perm_inequalities": 10, "perm_commutative": 15, "perm_inline": 15, "perm_chain_assignment": 10,
    "perm_compound_assignment": 10, "perm_var_cond_block": 5, "perm_ins_block": 5,
}
# What a score-0 variant must not contain (the merge refuses it anyway).
FAKE = re.compile(r"\bvolatile\b|[+\-|^]\s*0\b(?!\.|x)|\*\s*1\b(?!\.)|&\s*-1\b")
LEADS = permute_queue.main_checkout() / "build/workers/sektor-leads.tsv"   # the main checkout: bars and hard.py read it


GPRS = [f"${n}" for n in range(2, 26)]            # v0-v1, a0-a3, t0-t7, s0-s7, t8-t9
FPRS = [f"$f{n}" for n in range(0, 32)]


def pin_perms(base, fn):
    """Register pins (PS2_REG, expanded to asm("$N")) in the target function
    become choices: the same register, none, or another of its class
    (PERM_GENERAL), with the usual random passes around them
    (PERM_RANDOMIZE). Moving or dropping a pin closed several "regs" near
    misses by hand (R23); decomp-permuter has no pass for it. Unchanged
    when the function has no pin."""
    m = re.search(rf"^[^\n;{{}}]*\b{re.escape(fn)}\s*\([^;{{]*\)\s*\{{", base, re.M)
    if not m:
        return base
    depth, i = 0, base.index("{", m.end() - 1)
    while i < len(base):
        depth += {"{": 1, "}": -1}.get(base[i], 0)
        if depth == 0:
            break
        i += 1
    func = base[m.start():i + 1]
    pins = re.compile(r'\b(?:__asm__|asm)\s*\(\s*"(\$f?\d+|\$[a-z]\w*)"\s*\)')
    if not pins.search(func):
        return base

    def choices(g):
        reg = g.group(1)
        pool = FPRS if reg.startswith("$f") else GPRS
        alts = [reg, ""] + [r for r in pool if r != reg]
        return "PERM_GENERAL(" + ", ".join(f'asm("{r}")' if r else "" for r in alts) + ")"
    return base[:m.start()] + "PERM_RANDOMIZE(" + pins.sub(choices, func) + ")" + base[i + 1:]


def weights_toml():
    return "\n[weight_overrides]\n" + "".join(f"{k} = {v}\n" for k, v in WEIGHTS.items())


def is_c(name):
    """True for a file the build compiles as plain C (its own toolchain)."""
    comp, flags = configure.toolchain(name)
    return comp != configure.COMPILER and "-x c " in flags + " "


def prepare(name, fn):
    """build/perm_off/<file>/<fn>/ ready for the permuter, or a reason."""
    d = WORK / name / fn
    if d.exists():
        shutil.rmtree(d)
    d.mkdir(parents=True)
    raw = raw_source(name, fn)
    if raw is None:
        return None, "no NON_MATCHING attempt"
    (d / "raw.c").write_text(raw, encoding="utf8", newline="\n")
    (d / "target.cpp").write_text(f'#include "include_asm.h"\nINCLUDE_ASM("asm/nonmatchings/{name}", {fn});\n',
                                  encoding="utf8", newline="\n")
    if is_c(name):
        # the include paths are moot: base.c is preprocessed already
        cmd = configure.compile_cmd(name, "x.c", "out.o").replace(" -I. -I../include -Wa,-I..", "", 1)
        (d / "compile.sh").write_text(COMPILE_C.replace("@CMD@", cmd), encoding="utf8", newline="\n")
    else:
        cflags = configure.CFLAGS.replace("-I. -I../include -Wa,-I..", "")
        (d / "compile.sh").write_text(COMPILE.replace("@COMPILER@", configure.COMPILER).replace("@CFLAGS@", cflags),
                                      encoding="utf8", newline="\n")
    (d / "settings.toml").write_text(f'func_name = "{fn}"\ncompiler_type = "gcc"\n' + weights_toml(),
                                     encoding="utf8", newline="\n")
    rel = d.relative_to(ROOT).as_posix()
    # preprocess (C, line markers off) and build the target in src/, as the build
    # (in the container's own filesystem: the old compiler trips on the
    # Windows mount, "Value too large for defined data type")
    code, out = dock(f"set -e; T=/tmp/t; rm -rf $T; mkdir -p $T/src $T/asm/nonmatchings/{name}; "
                     f"cp -r /work/include $T/; cp -r /work/asm/nonmatchings/{name}/. $T/asm/nonmatchings/{name}/; "
                     f"(cd /work/src && find . -name '*.h' | tar cf - -T -) | (cd $T/src && tar xf -); "
                     f"cp /work/{rel}/raw.c /work/{rel}/target.cpp $T/; "
                     f"cd $T && ee-cc {configure.COMPILER} -E -P -x c -Iinclude -Isrc -Isrc/{Path(name).parent.as_posix()} "
                     f"raw.c -o pre.c; "
                     f"cd $T/src && ee-cc {configure.COMPILER} {configure.CFLAGS} -c ../target.cpp -o ../target.o; "
                     f"python3 /work/tools/fix_hi16.py $T/target.o >/dev/null; "
                     f"cp $T/pre.c $T/target.o /work/{rel}/")
    if code or not (d / "pre.c").exists() or not (d / "target.o").exists():
        return None, "preprocess/target failed: " + out[-300:]
    base = keep_parsable((d / "pre.c").read_text(encoding="utf8", errors="replace"), fn)
    if base is None:
        return None, "the parser rejects the function"
    base = restore_ignored(fill_incomplete(base), fn)   # the statements as written, for the compile
    (d / "base.c").write_text(base, encoding="utf8", newline="\n")
    (d / "helpers.tsv").write_text("".join(f"{c}\t{m}\n" for c, m in sorted(HELPERS.items())),
                                   encoding="utf8", newline="\n")
    code, out = dock(f"cd /work/{rel} && sh compile.sh base.c -o base.o && echo COMPILED")
    if "COMPILED" not in out:
        return None, f"base.c does not compile as {'C' if is_c(name) else 'C++'}: " + out[-300:]
    # the compile above used the IGNORED statements as written; the
    # permuter's copy has them in PERM_IGNORE
    pinned = pin_perms(wrap_ignored(base, fn), fn)
    if pinned != base:              # after the compile check: the macros are the permuter's
        (d / "base.c").write_text(pinned, encoding="utf8", newline="\n")
    return d, None


def run(name, fn, minutes, jobs):
    """(status, best) after a permuter run; status "MATCH" when work.py agrees."""
    d, why = prepare(name, fn)
    if d is None:
        (WORK / name / fn / "summary.json").write_text(json.dumps(dict(file=name, function=fn, result="skipped", reason=why)) + "\n",
                                                       encoding="utf8")
        return "skipped", why
    rel = d.relative_to(ROOT).as_posix()
    # run in the container's own filesystem (the Windows mount is slow and
    # trips the old compiler), copy results back
    secs = int(minutes * 60)
    # the image has no cpp: the permuter's calls go to ee-gcc's preprocessor
    cpp = f"mkdir -p /tmp/bin && printf '#!/bin/sh\\nexec ee-cc {configure.COMPILER} -E -x c \"$@\"\\n' > /tmp/bin/cpp && chmod +x /tmp/bin/cpp && "
    code, out = dock(cpp + f"export PATH=/tmp/bin:$PATH EE_CC_MIRROR=0 && "
                     f"rm -rf /tmp/p && cp -r /work/{rel} /tmp/p && cd /tmp/p && chmod +x compile.sh && "
                     f"timeout {secs} env PYTHONPATH=/work/build/decomp-permuter/pylib python3 /work/build/decomp-permuter/permuter.py . -j {jobs} --stop-on-zero "
                     f"--best-only >/tmp/p/permuter.log 2>&1; "
                     f"rm -rf /work/{rel}/out && mkdir -p /work/{rel}/out && "
                     f"cp -r /tmp/p/output-* /work/{rel}/out/ 2>/dev/null; cp /tmp/p/permuter.log /work/{rel}/", timeout=secs + 600)
    log = (d / "permuter.log").read_text(errors="replace") if (d / "permuter.log").exists() else ""
    base = re.search(r"base score = (\d+)", log)
    scores = [int(s) for s in re.findall(r"(?:new best|found a better score)[^\d]*(\d+)", log)]
    outs = sorted((d / "out").glob("output-*"), key=lambda p: int(p.name.split("-")[1]) if p.name.split("-")[1].isdigit() else 1 << 30)
    best = f"base {base.group(1) if base else '?'}" + (f", best {min(scores)}" if scores else "")
    zero = [p for p in outs if p.name.startswith("output-0-")]
    def report(status, detail):
        (d / "summary.json").write_text(json.dumps(dict(file=name, function=fn, result=status, detail=detail,
                                                       outputs=[p.name for p in outs]), indent=2) + "\n", encoding="utf8")
        return status, detail
    if not zero:
        # the best variant is a lead for a human or a model (R28: Codex's hand
        # match of appendNames was Smoke's best output); tools/hard.py shows it
        if scores and base and min(scores) < int(base.group(1)) and outs:
            with open(LEADS, "a", encoding="utf8", newline="\n") as f:
                f.write(f"{time.strftime('%Y-%m-%d %H:%M')}\t{name}\t{fn}\t{base.group(1)}\t{min(scores)}\t"
                        f"{outs[0].relative_to(ROOT).as_posix()}/source.c\n")
        return report("no match", best)
    status, why = apply_output(name, fn, zero[0], best)
    return report(status, best + (f" ({why})" if why else ""))


def apply_output(name, fn, out_dir, note=""):
    """A score-0 variant (out_dir/source.c) into work.py's scratch file:
    the attempt's own declarations (its NON_MATCHING block's extern lines)
    and the permuter's function, as extern "C"; checked by work.py, then
    --done and a commit. ("MATCH", None) or ("no match", why)."""
    src = (out_dir / "source.c").read_text(encoding="utf8", errors="replace")
    body = next((it for kind, it in top_items(src) if kind == "func"
                 and re.search(rf"\b{re.escape(fn)}\s*\(", it.split("{", 1)[0])), "")
    fake = FAKE.search(re.sub(r"0x[0-9A-Fa-f]+|\d+\.\d*f?", "N", body.split("{", 1)[-1]))
    if fake:
        return "no match", f"score 0, but a fake match ({fake.group(0).strip()!r}): the merge refuses it"
    func = next((it for kind, it in top_items(src) if kind == "func"
                 and re.search(rf"\b{re.escape(fn)}\s*\(", it.split("{", 1)[0])), None)
    if not func:
        return "no match", "score 0, but its function was not found"
    func = re.sub(r"^\s*(?:extern\s+)+", "", func.strip())
    hp = out_dir.parent.parent / "helpers.tsv"
    if hp.exists():
        func = method_calls_back(func, dict(ln.split("\t") for ln in hp.read_text(encoding="utf8").splitlines() if ln))
    # register variables come back with PS2_REG expanded: put the macro back,
    # or the PC compilers of tools/host_check.py refuse "$f0" and the merge stops
    func = re.sub(r'\b(register[^;=]*\b[A-Za-z_]\w*)\s+(?:__asm__|asm)\("(\$[a-z0-9]+)"\)', r'\1 PS2_REG("\2")', func)
    block = work.nm_block((ROOT / "src" / f"{name}.cpp").read_text(encoding="utf8"), name, fn)
    # everything the attempt's block holds but its function: declarations,
    # structs, inline helpers (bSetYaw in unk/00166AD0), as they were
    decls = [it for kind, it in top_items(block.group(1) if block else "")
             if not (kind == "func" and re.search(rf"\b{re.escape(fn)}\s*\(", it.split("{", 1)[0]))]
    # the permuter also mutates declarations (a callee's return type, say):
    # a prototype the attempt's block has, changed in the variant, comes in
    # changed (as C++ again: extern "C", (...), ASM_NOTHROW)
    def proto_name(d):
        g = re.search(r"\b([A-Za-z_]\w*)\s*\([^;{]*\)\s*(?:__attribute__\s*\(\([^)]*\)\)\s*)?(?:asm\s*\(\"[^\"]*\"\)\s*)?;\s*$", d.strip())
        return g.group(1) if g and "{" not in d else None
    changed = {proto_name(it): it for kind, it in top_items(src) if kind == "decl" and proto_name(it)}
    for k, d in enumerate(decls):
        n = proto_name(d)
        if n and n in changed:
            v = changed[n].strip().replace("(int, ...)", "(...)").replace("__attribute__((ror_nothrow))", "ASM_NOTHROW")
            if re.sub(r"\s+", " ", plain_c(d).strip()) != re.sub(r"\s+", " ", changed[n].strip()):
                if re.match(r'\s*extern\s+"C"', d) and not v.startswith('extern "C"'):
                    v = re.sub(r"^\s*(?:extern\s+)?", 'extern "C" ', v, count=1)
                decls[k] = v
    # one declared elsewhere in the file: changed there, in this worktree's
    # src/ (work.py checks the whole object, so a caller it breaks shows)
    srcp = ROOT / "src" / f"{name}.cpp"
    stext = srcp.read_text(encoding="utf8")
    inblock = {proto_name(d) for d in decls}
    for n, v in changed.items():
        if n in inblock or n == fn:
            continue
        m = re.search(rf"^(extern\s+\"C\"\s+)?([^\n;{{}}#]*\b{re.escape(n)}\s*\([^;{{}}]*\)[^;{{}}\n]*;)[ \t]*$", stext, re.M)
        if not m:
            continue
        new = v.strip().replace("(int, ...)", "(...)").replace("__attribute__((ror_nothrow))", "ASM_NOTHROW")
        new = re.sub(r"^\s*extern\s+", "", new)
        if re.sub(r"\s+", " ", plain_c(m.group(2))) != re.sub(r"\s+", " ", plain_c(new)):
            stext = stext[:m.start()] + (m.group(1) or "") + ("" if m.group(1) or new.startswith("extern") else "extern ") + new + stext[m.end():]
    srcp.write_text(stext, encoding="utf8", newline="\n")
    scratch = work.WORK / name / f"{fn}.cpp"
    subprocess.run([sys.executable, "tools/work.py", name, fn], cwd=ROOT, capture_output=True, text=True)
    head = scratch.read_text(encoding="utf8").split(work.FUNC, 1)[0]
    # work.py may have put some of them in the scratch file's declarations
    # already (a struct twice is an error): only the ones it lacks
    flat = re.sub(r"\s+", " ", head.split(work.DECL, 1)[-1])   # the declarations, not the comments
    decls = [d for d in decls if re.sub(r"\s+", " ", d.strip()) not in flat]
    link = "" if is_c(name) else "extern \"C\" "
    scratch.write_text(head + work.FUNC + "\n" + "\n".join(decls) + "\n" + link + func + "\n",
                       encoding="utf8", newline="\n")
    r = subprocess.run([sys.executable, "tools/work.py", name, fn], cwd=ROOT, capture_output=True, text=True)
    st = re.search(rf"^  0x[0-9A-F]+ {re.escape(fn)}\s+0x[0-9a-f]+\s+(.*)$", r.stdout, re.M)
    if not st or st.group(1).strip() != "MATCH":
        err = re.search(r"^\S+\.cpp:\d+: .*$", r.stdout + r.stderr, re.M)
        return "no match", "score 0, but work.py says " + (st.group(1).strip() if st else
                                                          "it does not compile: " + (err.group(0)[:120] if err else "?"))
    dn = subprocess.run([sys.executable, "tools/work.py", name, fn, "--done"], cwd=ROOT, capture_output=True, text=True)
    if dn.returncode:
        return "no match", "score-zero candidate, but work.py --done refused it"
    # a Technique line like the workers' (tools/techniques.py learns from them):
    # what the permuter changed, from the diff of the function it wrote
    tech = f"Technique: decomp-permuter (Sektor){', ' + note if note else ''}; weighted passes, PS2_REG pins, PERM_IGNORE"
    subprocess.run(["git", "commit", "-q", "-m", f"{name}: {fn} (permuter)", "-m", tech, "--", f"src/{name}.cpp"], cwd=ROOT)
    return "MATCH", None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name", nargs="?")
    ap.add_argument("function", nargs="?")
    ap.add_argument("--minutes", type=float, default=4, help="per function (R28: every hit came within 2.5)")
    ap.add_argument("--jobs", type=int, default=14)
    ap.add_argument("--queue", action="store_true", help="every attempt within --max-off, closest first")
    ap.add_argument("--max-off", type=int, default=12)
    ap.add_argument("--only", default="", help="only files under these prefixes, comma-separated (e.g. mw/)")
    ap.add_argument("--avoid", default="", help="skip files under these prefixes (another worker's), comma-separated")
    ap.add_argument("--skip", help="file of '<file> <function>' lines to leave out (another worker's)")
    ap.add_argument("--oracle-same", action="store_true",
                    help="only attempts tools/oracle.py found to behave like the game's code "
                         "(build/oracle.tsv 'same'): their logic is right, only the codegen is left")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--merge", action="store_true", help="merge each MATCH right away (tools/merge_worker.sh)")
    ap.add_argument("--prepare", action="store_true", help="only make the directory (to look at base.c)")
    ap.add_argument("--apply", action="store_true", help="take an earlier run's score-0 variant again")
    a = ap.parse_args()
    if not PERM.exists():
        sys.exit("git clone https://github.com/simonlindholm/decomp-permuter build/decomp-permuter")
    if a.name and a.function:
        jobs = [(0, a.name, a.function, "")]
    else:
        done = set()
        if LOG.exists():
            done = {tuple(ln.split()[:2]) for ln in LOG.read_text().splitlines() if len(ln.split()) >= 3
                    and float(ln.split()[2]) >= a.minutes}
        avoid = tuple(p for p in a.avoid.split(",") if p)
        only = tuple(p for p in a.only.split(",") if p) or ("",)
        skip = set()
        if a.skip:                     # "<file> <function>" lines another worker has
            skip = {tuple(ln.split()[:2]) for ln in Path(a.skip).read_text().splitlines() if ln.strip()}
        jobs = [q for q in permute_queue.near_misses(a.max_off, set()) if (q[1], q[2]) not in done
                and not q[1].startswith(avoid or ("\0",)) and q[1].startswith(only) and (q[1], q[2]) not in skip]
        if a.oracle_same:
            ot = ROOT / "build/oracle.tsv"
            same = {tuple(ln.split("\t")[:2]) for ln in ot.read_text(encoding="utf8").splitlines()
                    if not ln.startswith("#") and ln.split("\t")[2:3] == ["same"]} if ot.exists() else set()
            jobs = [q for q in jobs if (q[1], q[2]) in same]
    if a.list:
        for off, name, fn, st in jobs:
            print(f"{off:4} off  {name} {fn}  ({st})")
        return
    if a.prepare:
        d, why = prepare(a.name, a.function)
        print(d or why)
        return
    if a.apply:
        zero = sorted((WORK / a.name / a.function / "out").glob("output-0-*"))
        print(apply_output(a.name, a.function, zero[0]) if zero else "no score-0 output")
        return
    # work.py must compile through this worktree's server: without it the old
    # compiler reads the Windows mount and dies ("init_c_lex")
    subprocess.run([sys.executable, "tools/match.py", "--server", "start"], cwd=ROOT, capture_output=True)
    print(f"queue: {len(jobs)}", flush=True)
    for k, (off, name, fn, st) in enumerate(jobs, 1):
        t0 = time.time()
        print(f"[{k}/{len(jobs)}] {name} {fn}: start ({st})", flush=True)
        status, best = run(name, fn, a.minutes, a.jobs)
        print(f"[{k}/{len(jobs)}] {name} {fn}: {status}, {best} ({(time.time() - t0) / 60:.1f} min)", flush=True)
        if status == "MATCH" and a.merge:
            main_dir = permute_queue.main_checkout()
            worker = ROOT.name.removeprefix("ror-wt-")
            m = subprocess.run(["sh", str(main_dir / "tools/merge_worker.sh"), worker, "--defer"],
                               cwd=main_dir, capture_output=True, text=True)
            print("  " + (m.stdout + m.stderr).strip().replace("\n", "\n  "), flush=True)
        if status != "skipped":
            LOG.parent.mkdir(parents=True, exist_ok=True)
            with open(LOG, "a") as log:
                log.write(f"{name} {fn} {a.minutes}\n")


if __name__ == "__main__":
    main()
