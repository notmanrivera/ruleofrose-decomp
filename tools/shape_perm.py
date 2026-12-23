#!/usr/bin/env python3
"""Triborg, the shape-guided permuter: tries, in ranked order, the source
changes that the shapes catalog (docs/shapes-catalog.md, tools/shapes.py)
names for the differences a near miss shows, and combines them (a
best-first search over chains of a few changes).

    # against the game (match.py's compile server; asm/ from splat and the ELF):
    tools/.venv/Scripts/python.exe tools/match.py --server start
    tools/.venv/Scripts/python.exe tools/shape_perm.py game/gamman func_001CD044 --minutes 10

    # no game data: the target is our own compile of a reference tree
    # (tools/shape_perm_bench.py uses this to replay matches from history)
    tools/.venv/Scripts/python.exe tools/shape_perm.py game/gamman func_001CD044 \\
        --backend local --root /tmp/before --target-root /tmp/after

How it differs from tools/permute.py (Cyrax), tools/perm_official.py
(Sektor) and tools/cpp_perm.py (Smoke), after notes/research/R23-permuters.md:

- Moves are not limited to the function's body. A declaration of any
  callee, in the .cpp or in any header the file includes, can get or lose
  `throw()`/ASM_NOTHROW, change its return type (void/int/long long/narrow)
  or one parameter's type; a callee's one-statement inline body can replace
  the call. Header edits compile in a private copy of the tree, at the
  header's own path, so __FILE__ and the include order stay the build's.
- Each step compiles the current best and reads the difference with
  tools/shapes.py; every move family has an affinity for each shape, so the
  moves the symptoms point at are compiled first. With `-g` (same code,
  checked each time) the differing instructions map to source lines, and
  moves that touch those lines come first.
- Best-first search: a variant's priority is its parent's edits plus one
  per change already made, minus the bonus its move gets from the shapes
  and the line map. Neutral and slightly worse variants are kept too (many
  fixes are two changes that only help together); results are deduped by
  the compiled function, not by the source text.
- Body moves beyond Cyrax's: a free function taking `T *self` as a member
  of a struct derived from T (constructor or method, with the function's
  asm label), a stored constant from a pinned register, every callee whose
  result goes unused declared void at once, goto-shaped loops, ternary and
  if forms, zero tests, bool locals, tail calls, global pointer caching.
- __LINE__ stays put: a move that adds or removes lines puts `#line`
  directives back before each ASSERT and after the function.

Only an exact match is trusted. In the game backend it is then confirmed
with match.py's own compare (bytes and relocations); the winner is written
to build/shape_perm/<file>/<function>.shape.cpp with the header edits as a patch
(build/shape_perm/<file>/<function>.shape.patch), and nothing in src/ changes.
"""
import argparse
import collections
import concurrent.futures
import difflib
import hashlib
import heapq
import itertools
import json
import math
import os
import posixpath
import random
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from dataclasses import dataclass, field
from pathlib import Path

os.environ.setdefault("ROR_QUIET_HI16", "1")
TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import shapes  # noqa: E402

ROOT = TOOLS.parent
CFLAGS = "-Os -G0 -fno-exceptions -fno-strict-aliasing -x c++ -I. -I../include"
COMPILER = "ee-gcc2.96"
BEGIN, END = "/*@sp{*/", "/*}@sp*/"


# ===================================================================== asm

def fn_block(s_text, fn):
    """The lines of one function in ee-gcc -S output, .ent to .end."""
    lines = s_text.split("\n")
    try:
        a = next(i for i, ln in enumerate(lines) if re.match(rf"\s*\.ent\s+{re.escape(fn)}\s*$", ln))
    except StopIteration:
        return None
    b = next((i for i in range(a, len(lines)) if re.match(rf"\s*\.end\s+{re.escape(fn)}\s*$", lines[i])), len(lines))
    return lines[a:b + 1]


def _data_labels(s_text):
    """{label: content} for the data labels of a -S file ($LCn constants,
    jump tables), so that references compare by what they hold, not by the
    number gcc gave them."""
    out, cur, buf = {}, None, []
    for ln in s_text.split("\n"):
        m = re.match(r"^(\$L\w+):\s*$", ln)
        if m:
            if cur:
                out[cur] = buf
            cur, buf = m.group(1), []
            continue
        s = ln.strip()
        if cur is None:
            continue
        if s.startswith((".ascii", ".word", ".half", ".byte", ".float", ".double", ".space", ".dword", ".gpword", ".asciz")):
            buf.append(" ".join(s.split()))
        elif s and not s.startswith((".align", ".set")):
            out[cur] = buf
            cur, buf = None, []
    if cur:
        out[cur] = buf
    return out


INSN_SKIP = re.compile(r"^\s*(\.|\$LM\d+:|\$LBB\d+:|\$LBE\d+:|$|#)")


def normalize(s_text, fn):
    """Normalized instructions of fn ([str]) and its raw text for shapes.py,
    or (None, None) if the function is not in the output."""
    blk = fn_block(s_text, fn)
    if blk is None:
        return None, None
    data = _data_labels(s_text)
    insns, labels, raw = [], {}, []
    for ln in blk[1:]:
        code = ln.split("#", 1)[0].rstrip()
        m = re.match(r"^(\$L\w+):\s*(.*)$", code.strip())
        if m:
            if not re.match(r"\$L(M|BB|BE)\d", m.group(1)):
                labels[m.group(1)] = len(insns)
                raw.append(m.group(1) + ":")
            code = m.group(2)
            if not code:
                continue
        if not code.strip() or code.strip().startswith(".") or re.match(r"^\s*\w+:\s*$", code):
            continue
        t = " ".join(code.split())
        insns.append(t)
        raw.append("\t" + t)
    out = []
    for i, t in enumerate(insns):
        def lab(mm):
            name = mm.group(0)
            if name in labels:
                return f"@{labels[name] - i:+d}"
            if name in data:
                # a jump table: its entries are labels of this function
                ent = [re.sub(r"\$L\w+", lambda x: f"@{labels.get(x.group(0), '?')}", e) for e in data[name]]
                return "{" + hashlib.sha1("|".join(ent).encode()).hexdigest()[:10] + "}"
            return name
        out.append(re.sub(r"\$L\w+", lab, t))
    return out, "\n".join(raw)


def line_map(s_text, fn):
    """[source line] per instruction of fn in a -g -S output (stabs N_SLINE
    68), or None. Lines of included files are not told apart (N_SOL): the
    caller keeps only lines inside the function."""
    blk = fn_block(s_text, fn)
    if blk is None:
        return None
    cur, out = None, []
    for ln in blk[1:]:
        m = re.match(r"^\s*\.stabn\s+68,0,(\d+),", ln)
        if m:
            cur = int(m.group(1))
            continue
        code = ln.split("#", 1)[0].strip()
        code = re.sub(r"^\$L\w+:\s*", "", code)
        if not code or code.startswith(".") or re.match(r"^\w+:$", code):
            continue
        out.append(cur)
    return out


def edits(a, b):
    """match.py's aligned edits between two instruction lists."""
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


def score_of(target, ours):
    """(edits, positional differences): 0 only for identical functions."""
    if ours is None:
        return None
    e = edits(target, ours)
    pos = sum(1 for x, y in zip(target, ours) if x != y) + abs(len(target) - len(ours))
    return (e, pos)


# ================================================================ compiling

class LocalCompiler:
    """Compile in private copies of src/ and include/ (one per job). On a
    host without ee-cc, keep the copies on a persistent container's native
    filesystem, syncing only changed files before each compile."""

    def __init__(self, root, jobs, compiler=None, cflags=None):
        self.root = Path(root)
        self.tmp = Path(tempfile.mkdtemp(prefix="shape_perm."))
        self.slots = []
        self.free = collections.deque()
        self.lock = threading.Lock()
        self.cv = threading.Condition(self.lock)
        self.compiler, self.cflags = compiler, cflags
        for i in range(jobs):
            d = self.tmp / f"s{i}"
            for sub in ("src", "include"):
                shutil.copytree(self.root / sub, d / sub, symlinks=True)
            self.slots.append(d)
            self.free.append(d)
        self.compiles = 0
        self.container = None
        self.remote_changes = {}
        if not shutil.which("ee-cc"):
            import match
            self.docker = match.docker()
            try:
                r = subprocess.run([self.docker, "run", "-d", "--rm", "--platform", "linux/amd64",
                                    "-v", f"{match.volume_path(self.tmp)}:/bench:ro", "ror-build",
                                    "sleep", "infinity"], capture_output=True, text=True, check=True)
                self.container = r.stdout.strip()
                subprocess.run([self.docker, "exec", self.container, "sh", "-c",
                                "mkdir -p /tmp/bench && cp -r /bench/. /tmp/bench/"],
                               capture_output=True, text=True, check=True)
            except BaseException:
                self.close()
                raise

    def read(self, rel):
        return (self.root / rel).read_text(encoding="utf8", errors="replace")

    def exists(self, rel):
        return (self.root / rel).exists()

    def _take(self):
        with self.cv:
            while not self.free:
                self.cv.wait()
            return self.free.popleft()

    def _give(self, d):
        with self.cv:
            self.free.append(d)
            self.cv.notify()

    def remote_compile(self, d, cmd, files):
        remote = f"/tmp/bench/{d.name}"
        changes = set(files) | self.remote_changes.get(d, set())
        self.remote_changes[d] = set(files)
        script = []
        for rel in sorted(changes):
            dst = shlex.quote(f"{remote}/{rel}")
            if (d / rel).exists():
                script.append(f"cp {shlex.quote(f'/bench/{d.name}/{rel}')} {dst}")
            else:
                script.append(f"rm -f {dst}")
        script += [f"cd {remote}/src", shlex.join(cmd[:-1] + [f"{remote}/out.s"]), f"cat {remote}/out.s"]
        return subprocess.run([self.docker, "exec", self.container, "sh", "-c", " && ".join(script)],
                              capture_output=True, text=True, errors="replace")

    def compile(self, name, files, g=False):
        """-S text of src/<name>.cpp with files ({rel: text}) in place of the
        tree's, or (None, compiler output)."""
        d = self._take()
        saved = {}
        try:
            for rel, text in files.items():
                p = d / rel
                saved[rel] = p.read_bytes() if p.exists() else None
                p.write_text(text, encoding="utf8", newline="\n")
            out = d / f"out{os.getpid()}.s"
            compiler, cflags = self.compiler, self.cflags
            if compiler is None or cflags is None:
                try:
                    import configure
                    c0, f0 = configure.toolchain(name)
                    compiler = compiler or c0
                    cflags = cflags or f0
                except Exception:
                    compiler = compiler or COMPILER
                    cflags = cflags or CFLAGS
            cmd = ["ee-cc", compiler, *cflags.split(), *(["-g"] if g else []),
                   "-S", f"{name}.cpp", "-o", str(out)]
            r = (self.remote_compile(d, cmd, files) if self.container else
                 subprocess.run(cmd, cwd=d / "src", capture_output=True, text=True, errors="replace"))
            with self.lock:
                self.compiles += 1
            if self.container:
                return (None if r.returncode else r.stdout), r.stderr
            if r.returncode or not out.exists():
                return None, r.stderr
            s = out.read_text(errors="replace")
            out.unlink()
            return s, r.stderr
        finally:
            for rel, b in saved.items():
                p = d / rel
                if b is None:
                    p.unlink(missing_ok=True)
                else:
                    p.write_bytes(b)
            self._give(d)

    def close(self):
        if self.container:
            subprocess.run([self.docker, "rm", "-f", self.container], capture_output=True)
            self.container = None
        shutil.rmtree(self.tmp, ignore_errors=True)


# ============================================================ source state

@dataclass
class State:
    files: dict                      # rel path -> text (only the changed ones, and the main file)
    main: str                        # rel path of the main file (src/<name>.cpp)
    moves: tuple = ()                # descriptions, in order
    families: tuple = ()

    def split(self):
        """(pre, function text, post) of the main file."""
        t = self.files[self.main]
        a = t.index(BEGIN) + len(BEGIN)
        b = t.index(END)
        return t[:a], t[a:b], t[b:]

    def fn_lines(self):
        return self.split()[1].split("\n")

    def key(self):
        h = hashlib.sha1()
        for k in sorted(self.files):
            h.update(k.encode() + b"\0" + self.files[k].encode() + b"\0")
        return h.hexdigest()

    def child(self, files, desc, fam):
        nf = dict(self.files)
        nf.update(files)
        return State(nf, self.main, self.moves + (desc,), self.families + (fam,))


class Ctx:
    """What the moves need to know about the function and its file. The
    state keeps the function without #line lines; render() puts them back,
    so every ASSERT keeps its __LINE__ whatever a move does to the lines
    around it."""

    def __init__(self, comp, name, fn, start, target_regs=()):
        self.comp, self.name, self.fn = comp, name, fn
        self.main = f"src/{name}.cpp"
        text = start.files[self.main]
        eff = effective_lines(text)
        pre, func, post = start.split()
        first = pre.count("\n")                           # index of the signature's line
        flines = func.split("\n")
        # (stripped text, __LINE__) of each ASSERT line, to give a moved or
        # rewritten ASSERT line its own number back
        self.asserts = [(ln.strip(), eff[first + i]) for i, ln in enumerate(flines)
                        if ASSERTY.search(ln) and not ln.lstrip().startswith("#")]
        last = first + len(flines) - 1
        self.after_line = eff[last + 1] if last + 1 < len(eff) else None
        self.headers = include_closure(comp, self.main, text)
        self.target_regs = list(target_regs)
        self.inlines = {}

    def text(self, st, rel):
        return st.files[rel] if rel in st.files else self.comp.read(rel)

    def clean(self, st):
        """st with the #line lines taken out of the function."""
        pre, func, post = st.split()
        lines = strip_line_directives(func.split("\n"))
        files = dict(st.files)
        files[self.main] = pre + "\n".join(lines) + post
        return State(files, st.main, st.moves, st.families)


ASSERTY = re.compile(r"\b(ASSERT\w*|__LINE__)\b")


def render(ctx, st, mark_lines=None):
    """{rel: text} to compile for st: the main file with markers out and,
    where a line moved, a #line before an ASSERT line (its own original
    number: by text, else the next unused one in order) and after the
    function. mark_lines: a function applied to the main file's text first
    (Cyrax's //@nothrow marks)."""
    pre, func, post = st.split()
    cur = effective_lines(pre)[-1]                 # __LINE__ of the signature's line
    lines, k, used = [], 0, set()
    for ln in func.split("\n"):
        if ASSERTY.search(ln) and not ln.lstrip().startswith("#") and ctx.asserts:
            n = next((j for j, (t, _) in enumerate(ctx.asserts) if j not in used and t == ln.strip()), None)
            if n is None:
                n = next((j for j in range(k, len(ctx.asserts)) if j not in used), None)
            if n is not None:
                used.add(n)
                k = n + 1
                if ctx.asserts[n][1] != cur:
                    lines.append(f"#line {ctx.asserts[n][1]}")
                    cur = ctx.asserts[n][1]
        lines.append(ln)
        cur += 1
    first, nl, rest = post.partition("\n")
    if nl and ctx.after_line is not None and ctx.after_line != cur:
        post = first + nl + f"#line {ctx.after_line}\n" + rest
    text = (pre + "\n".join(lines) + post).replace(BEGIN, "").replace(END, "")
    if mark_lines:
        text = mark_lines(text)
    files = {rel: t for rel, t in st.files.items() if rel != ctx.main}
    files[ctx.main] = text
    return files


def effective_lines(text):
    """__LINE__ of each physical line of a file (#line directives applied)."""
    out, cur = [], 1
    for ln in text.split("\n"):
        out.append(cur)
        m = re.match(r"^\s*#\s*line\s+(\d+)", ln)
        cur = int(m.group(1)) if m else cur + 1
    return out


def strip_line_directives(lines):
    return [ln for ln in lines if not re.match(r"^#line \d+$", ln)]


def include_closure(comp, main, text):
    """Headers (rel paths) the main file includes, transitively, that exist
    in src/ or include/ (quote includes from the including file's folder
    first, then src/ and include/; angle includes from include/)."""
    seen, order = set(), []

    def resolve(frm, inc, quote):
        cands = []
        if quote:
            cands.append(posixpath.normpath(posixpath.join(posixpath.dirname(frm), inc)))
        cands += [posixpath.normpath(posixpath.join("src", inc)), posixpath.normpath(posixpath.join("include", inc))]
        for c in cands:
            if comp.exists(c):
                return c
        return None

    def walk(rel, t):
        for m in re.finditer(r'^\s*#\s*include\s+([<"])([^">]+)[">]', t, re.M):
            r = resolve(rel, m.group(2), m.group(1) == '"')
            if r and r not in seen:
                seen.add(r)
                order.append(r)
                walk(r, comp.read(r))

    walk(main, text)
    return order


# ============================================================ the function

def include_line(name, fn):
    return f'INCLUDE_ASM("asm/nonmatchings/{name}", {fn});'


def nm_block(text, name, fn):
    """tools/work.py's '#ifdef NON_MATCHING ... #else INCLUDE_ASM #endif'."""
    return re.search(r"(?:^// NON_MATCHING[^\n]*\n)?^#ifdef NON_MATCHING\n((?:(?!^#ifdef NON_MATCHING).)*?)^#else\n"
                     + re.escape(include_line(name, fn)) + r"\n#endif\n", text, re.S | re.M)


def def_patterns(fn):
    """Regexes that find fn's definition line: its own name or asm label, or
    Class::method for an old-ABI mangled name (meth__<len>Class...) or a
    Class__vfunc_NN placeholder."""
    pats = [rf"\b{re.escape(fn)}\b"]
    m = re.match(r"^(\w*?)__(\d+)([A-Za-z_]\w*)", fn)
    if m:
        cls = m.group(3)[:int(m.group(2))]
        meth = m.group(1) or cls                        # __<len>Class...: a constructor
        pats.append(rf"\b{re.escape(cls)}\s*::\s*~?{re.escape(meth)}\s*\(")
    m = re.match(r"^([A-Za-z_]\w*?)__(vfunc_\w+)$", fn)
    if m:
        pats.append(rf"\b{re.escape(m.group(1))}\s*::\s*{re.escape(m.group(2))}\s*\(")
    return [re.compile(p) for p in pats]


def find_definition(lines, fn):
    """(first, last) line indexes of fn's definition in lines, or None."""
    pats = def_patterns(fn)
    for i in range(len(lines) - 1, -1, -1):
        ln = lines[i]
        if ln.startswith((" ", "\t", "#", "//")) or not any(p.search(ln) for p in pats):
            continue
        # a definition: its '{' comes before any ';' at top level
        j, seen = i, ""
        while j < len(lines) and len(seen) < 2000:
            seen += lines[j] + "\n"
            code = re.sub(r'"[^"]*"', "", seen.split("//")[0] if "\n" not in seen.rstrip("\n") else seen)
            if "{" in code:
                break
            if ";" in code:
                j = -1
                break
            j += 1
        if j < 0 or j >= len(lines):
            continue
        # the closing brace: depth back to 0
        depth, k = 0, i
        while k < len(lines):
            depth += lines[k].count("{") - lines[k].count("}")
            if depth == 0 and "{" in "".join(lines[i:k + 1]):
                return i, k
            k += 1
    return None


def mark(text, first, last):
    """text with BEGIN before line first and END after line last."""
    lines = text.split("\n")
    lines[first] = BEGIN + lines[first]
    lines[last] = lines[last] + END
    return "\n".join(lines)


def splice_attempt(text, name, fn, attempt=None):
    """The main file with the function's NON_MATCHING attempt (or attempt:
    the text of a work.py scratch function) in place of its INCLUDE_ASM,
    compiled as the build would, and the function marked. None if there is
    no attempt."""
    blk = nm_block(text, name, fn)
    if attempt is None:
        if not blk:
            return None
        attempt = blk.group(1)
    attempt = attempt.rstrip("\n") + "\n"
    if blk:
        at = blk.start()
        text = text[:at] + attempt + text[blk.end():]
    elif include_line(name, fn) in text:
        at = text.index(include_line(name, fn))
        text = text.replace(include_line(name, fn) + "\n", attempt, 1)
    else:
        return None
    lines = text.split("\n")
    a0 = text[:at].count("\n")
    n = attempt.count("\n")
    span = find_definition(lines[a0:a0 + n], fn)
    if not span:
        return None
    return mark(text, a0 + span[0], a0 + span[1])


def mark_defined(text, fn):
    """The main file with an existing definition of fn marked (a matched
    function), or None."""
    lines = text.split("\n")
    span = find_definition(lines, fn)
    return mark(text, *span) if span else None


# =================================================================== moves
#
# A move is (family, description, {rel: new text}). Body moves rewrite the
# function's lines; declaration moves rewrite a callee's prototype wherever
# it is declared (the .cpp above the function, any header it includes).

import permute as cyrax  # noqa: E402  (its body rewrites are reused as they are)

CALL = re.compile(r"(?<![\w.>:])([A-Za-z_]\w*)\s*\(")
MCALL = re.compile(r"(?:->|\.|::)\s*([A-Za-z_]\w*)\s*\(")
NOT_CALLEES = {"if", "while", "for", "switch", "return", "sizeof", "ASSERT", "ASSERT_S", "PS2_REG", "asm",
               "__asm__", "__builtin_expect", "__typeof__", "goto", "do", "else", "int", "char", "short",
               "long", "float", "double", "unsigned", "signed", "void", "case"}
PARAMS = r"\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)"
INTS = ["int", "unsigned int", "short", "unsigned short", "char", "unsigned char", "signed char"]
TYPE_ALIASES = {"s32": "int", "u32": "unsigned int", "u_int": "unsigned int", "unsigned": "unsigned int",
                "signed int": "int", "s16": "short", "u16": "unsigned short", "u_short": "unsigned short",
                "s8": "signed char", "u8": "unsigned char", "u_char": "unsigned char"}


def canon(t):
    t = " ".join(t.split())
    return TYPE_ALIASES.get(t, t)


def ret_alternatives(t):
    c = canon(t)
    if c == "void":
        return ["int"]
    if c in INTS:
        return [x for x in ["void", "int", "unsigned int", "long long", "short", "unsigned short",
                            "signed char", "unsigned char"] if x != c]
    if c in ("long", "long long", "unsigned long", "u_long", "u_long64", "long64"):
        return ["int", "unsigned int"]
    if c == "bool":
        return ["int", "unsigned char"]
    return []


def param_alternatives(t):
    c = canon(t)
    if c in INTS:
        return [x for x in ["int", "unsigned int", "short", "unsigned short", "signed char", "unsigned char"] if x != c]
    return []


def callees(lines):
    """(free functions, methods) called in the function's body."""
    body = "\n".join(lines[1:])
    free = {m.group(1) for m in CALL.finditer(body)} - NOT_CALLEES
    meth = {m.group(1) for m in MCALL.finditer(body)}
    return free - meth, meth


def proto_line(callee):
    return re.compile(rf"^(?P<pre>[^;{{}}#/\n]*?\b{re.escape(callee)}\s*(?P<params>{PARAMS})(?:\s*const)?)"
                      rf"(?P<spec>\s*(?:ASM_NOTHROW|throw\s*\(\s*\)))?(?P<post>[^;{{}}\n]*;)\s*(?://.*)?$")


class Decls:
    """Where each callee is declared: [(rel, line index)], over the main
    file above the function and every header it includes."""

    def __init__(self, ctx, st):
        self.ctx, self.st = ctx, st
        self.cache = {}

    def texts(self):
        pre = self.st.split()[0]
        yield self.ctx.main, pre.split("\n")
        for h in self.ctx.headers:
            yield h, self.ctx.text(self.st, h).split("\n")

    def sites(self, callee):
        if callee in self.cache:
            return self.cache[callee]
        pat = proto_line(callee)
        out = []
        for rel, lines in self.texts():
            if callee not in "\n".join(lines):
                continue
            for i, ln in enumerate(lines):
                if callee in ln and pat.match(ln) and not ln.lstrip().startswith(("return", "if", "//", "#")) \
                        and "=" not in pat.match(ln).group("pre").replace("==", ""):
                    out.append((rel, i))
        self.cache[callee] = out
        return out


def _apply_sites(ctx, st, sites, edit):
    """{rel: text} with edit(line) applied at every site (main: only above
    the function), or None if any site does not change."""
    by = collections.defaultdict(list)
    for rel, i in sites:
        by[rel].append(i)
    out = {}
    for rel, idx in by.items():
        if rel == ctx.main:
            pre, func, post = st.split()
            lines = pre.split("\n")
        else:
            lines = ctx.text(st, rel).split("\n")
        for i in idx:
            new = edit(lines[i])
            if new is None or new == lines[i]:
                return None
            lines[i] = new
        out[rel] = ("\n".join(lines) + func + post) if rel == ctx.main else "\n".join(lines)
    return out


def flip_nothrow(callee):
    pat = proto_line(callee)

    def edit(ln):
        m = pat.match(ln)
        if not m:
            return None
        if m.group("spec"):
            return ln[:m.start("spec")] + ln[m.end("spec"):]
        post = m.group("post")
        a = re.search(r"\s*(?:__asm__|asm)\s*\(|\s*=\s*0\s*;", post)
        ins = m.end("pre") + (a.start() if a else 0)
        return ln[:ins] + " throw()" + ln[ins:]
    return edit


RET = re.compile(r"^(?P<lead>\s*(?:(?:extern\s+\"C\"|extern|static|virtual|inline)\s+)*)"
                 r"(?P<type>(?:(?:const|unsigned|signed)\s+)*(?:void|int|short|char|long\s+long|long|float|bool|"
                 r"s32|u32|u_int|s16|u16|u_short|s8|u8|u_char|u_long|long64|u_long64|unsigned|signed))\s+(?P<rest>\**\s*$)")


def set_ret(callee, new):
    pat = proto_line(callee)

    def edit(ln):
        m = pat.match(ln)
        if not m:
            return None
        head = m.group("pre")
        k = head.rfind(callee, 0, len(head) - len(m.group("params")))
        r = RET.match(head[:k])
        if not r or r.group("rest").strip():          # a pointer return: leave it
            return None
        return r.group("lead") + new + " " + ln[k:]
    return edit


def ret_type(ln, callee):
    m = proto_line(callee).match(ln)
    if not m:
        return None
    head = m.group("pre")
    k = head.rfind(callee, 0, len(head) - len(m.group("params")))
    r = RET.match(head[:k])
    return r.group("type") if r and not r.group("rest").strip() else None


def split_params(p):
    inner = p[1:-1]
    out, depth, cur = [], 0, ""
    for ch in inner:
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return out


PARAM = re.compile(r"^(\s*)((?:(?:const|unsigned|signed)\s+)*(?:int|short|char|s32|u32|u_int|s16|u16|u_short|s8|u8|u_char|unsigned|signed))(\s+[A-Za-z_]\w*)?(\s*)$")


def set_param(callee, k, new):
    pat = proto_line(callee)

    def edit(ln):
        m = pat.match(ln)
        if not m:
            return None
        ps = split_params(m.group("params"))
        if k >= len(ps):
            return None
        pm = PARAM.match(ps[k])
        if not pm:
            return None
        ps[k] = pm.group(1) + new + (pm.group(3) or "") + pm.group(4)
        return ln[:m.start("params")] + "(" + ",".join(ps) + ")" + ln[m.end("params"):]
    return edit


def is_c_linkage(ln):
    return 'extern "C"' in ln or re.search(r'\basm\s*\(\s*"', ln) is not None


def decl_moves(ctx, st, decls):
    lines = st.fn_lines()
    free, meth = callees(lines)
    out = []
    out += unused_results(ctx, st, decls)
    for callee in sorted(free | meth):
        sites = decls.sites(callee)
        if not sites:
            continue
        f = _apply_sites(ctx, st, sites, flip_nothrow(callee))
        if f:
            first = decls.texts
            has = proto_line(callee).match(_site_line(ctx, st, sites[0])).group("spec")
            out.append(("nothrow", f"{'drop' if has else 'add'} throw() on {callee}", f, callee))
        line0 = _site_line(ctx, st, sites[0])
        rt = ret_type(line0, callee)
        if rt:
            for alt in ret_alternatives(rt):
                f = _apply_sites(ctx, st, sites, set_ret(callee, alt))
                if f:
                    out.append(("rettype", f"{callee} returns {alt} (was {rt})", f, callee))
        if all(is_c_linkage(_site_line(ctx, st, s)) for s in sites):
            m = proto_line(callee).match(line0)
            for k, p in enumerate(split_params(m.group("params"))):
                pm = PARAM.match(p)
                if not pm:
                    continue
                for alt in param_alternatives(pm.group(2)):
                    f = _apply_sites(ctx, st, sites, set_param(callee, k, alt))
                    if f:
                        out.append(("paramtype", f"{callee} parameter {k + 1} as {alt}", f, callee))
    return out


def unused_results(ctx, st, decls):
    """One move: every callee whose result the function never uses gets a
    void return type at once (an m2c draft declares them all int; the
    calls' result registers then shape the schedule)."""
    lines = st.fn_lines()
    body = "\n".join(lines[1:])
    picks = []
    for callee in sorted(callees(lines)[0] | callees(lines)[1]):
        uses = list(re.finditer(rf"(?<![\w])({re.escape(callee)})\s*\(", body))
        if not uses:
            continue
        used = False
        for m in uses:
            before = body[:m.start()].rstrip()
            before = re.sub(r"(->|\.|::)\s*$", "", before)
            before = re.sub(r"[\w\]\)>]+$", "", before).rstrip() if body[:m.start()].rstrip().endswith(("->", ".", "::")) else before
            if not before.endswith((";", "{", "}", ":", "else")) and not re.search(r"\)\s*$", before):
                used = True
                break
        if used:
            continue
        sites = decls.sites(callee)
        if not sites:
            continue
        rt = ret_type(_site_line(ctx, st, sites[0]), callee)
        if rt and canon(rt) != "void":
            picks.append((callee, sites))
    if len(picks) < 2:
        return []
    files = {}
    tmp = st
    for callee, sites in picks:
        f = _apply_sites(ctx, tmp, sites, set_ret(callee, "void"))
        if not f:
            return []
        tmp = tmp.child(f, "", "")
        files.update(f)
    return [("rettype", "void on " + ", ".join(c for c, _ in picks) + " (results unused)",
             {rel: tmp.files[rel] for rel in files}, picks[0][0])]


def _site_line(ctx, st, site):
    rel, i = site
    if rel == ctx.main:
        return st.split()[0].split("\n")[i]
    return ctx.text(st, rel).split("\n")[i]


# ---- body moves the other permuters lack (R23 section 2, the catalog)

def block_end(text, open_brace):
    return cyrax.block_end(text, open_brace)


def goto_loops(lines):
    """'while (c) {B}' / 'for (i; c; s) {B}' -> the test at the bottom,
    entered by a jump: 'i; goto perm_t; do { B s; perm_t:; } while (c);'."""
    text, out = "\n".join(lines), []
    for m in re.finditer(r"^(\s*)(?:for \(([^;\n]*); ([^;\n]+); ([^)\n]*)\)|while \(([^\n]+)\)) \{\n", text, re.M):
        end = block_end(text, m.end() - 2)
        if end is None or "continue" in text[m.end():end] or "perm_t" in text:
            continue
        ind, init, cond, step, wcond = m.groups()
        cond = cond or wcond
        blk = text[m.end():end].rstrip()
        head = f"{ind}{init};\n" if init and init.strip() else ""
        tail = (f"\n{ind}    {step};" if step and step.strip() else "") + f"\n{ind}perm_t:;"
        new = (text[:m.start()] + head + f"{ind}goto perm_t;\n{ind}do {{\n" + blk + tail + "\n"
               + f"{ind}}} while ({cond});" + text[end + 1:])
        out.append(new.split("\n"))
    return out


TERN = re.compile(r"^(\s*)([^=;?]*[^=!<>+\-*/%&|^\s])\s*=\s*([^;?]+?)\s*\?\s*([^;:]+?)\s*:\s*([^;]+);\s*$")


def ternaries(lines):
    """'x = c ? a : b;' <-> 'if (c) x = a; else x = b;' (movn/movz against a
    branch), and 'if (c) x = a;' -> 'x = (c) ? (a) : x;'."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        m = TERN.match(ln)
        if m and not cyrax.CONTROL.match(ln) and m.group(3).count("(") == m.group(3).count(")"):
            ind, x, c, a, b = m.groups()
            if re.match(r"^\s*[A-Za-z_][\w\s\*]*\s[A-Za-z_]\w*$", x):          # T x = c ? a : b;
                decl = x
                x = x.split()[-1].lstrip("*")
                new = lines[:i] + [f"{ind}{decl};", f"{ind}if ({c}) {x} = {a};", f"{ind}else {x} = {b};"] + lines[i + 1:]
            else:
                new = lines[:i] + [f"{ind}if ({c}) {x} = {a};", f"{ind}else {x} = {b};"] + lines[i + 1:]
            out.append(new)
        m = re.match(r"^(\s*)if \((.*)\) ([^;={}]+?) = ([^;]+);\s*$", ln)
        if m and i + 1 < len(lines):
            n = re.match(rf"^{re.escape(m.group(1))}else {re.escape(m.group(3))} = ([^;]+);\s*$", lines[i + 1])
            if n:
                out.append(lines[:i] + [f"{m.group(1)}{m.group(3)} = ({m.group(2)}) ? ({m.group(4)}) : ({n.group(1)});"]
                           + lines[i + 2:])
            elif not lines[i + 1].lstrip().startswith("else"):
                out.append(lines[:i] + [f"{m.group(1)}{m.group(3)} = ({m.group(2)}) ? ({m.group(4)}) : {m.group(3)};"]
                           + lines[i + 1:])
        r = re.match(r"^(\s*)return \(?(.+?)\)? \? (.+?) : ([A-Za-z_]\w*);\s*$", ln)
        if r and r.group(2).count("(") == r.group(2).count(")"):
            ind, c, a, x = r.groups()
            out.append(lines[:i] + [f"{ind}if ({c}) {x} = {a};", f"{ind}return {x};"] + lines[i + 1:])
            out.append(lines[:i] + [f"{ind}if ({c}) return {a};", f"{ind}return {x};"] + lines[i + 1:])
        # the braced form: if (c) {\n x = a;\n } else {\n x = b;\n }
        m = re.match(r"^(\s*)if \((.*)\) \{\s*$", ln)
        if m and i + 4 < len(lines):
            a = re.match(r"^\s*([^;={}]+?) = ([^;]+);\s*$", lines[i + 1])
            if a and re.match(r"^\s*\} else \{\s*$", lines[i + 2]):
                b = re.match(rf"^\s*{re.escape(a.group(1))} = ([^;]+);\s*$", lines[i + 3])
                if b and re.match(r"^\s*\}\s*$", lines[i + 4]):
                    out.append(lines[:i] + [f"{m.group(1)}{a.group(1)} = ({m.group(2)}) ? ({a.group(2)}) : ({b.group(1)});"]
                               + lines[i + 5:])
    return out


def zero_tests(lines):
    """'if (x)' <-> 'if (x != 0)', 'if (!x)' <-> 'if (x == 0)' (a boolean
    made with sltu/xori, or branched on directly)."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        m = re.match(r"^(\s*(?:\}\s*else\s+)?(?:if|while) \()(.*)(\).*)$", ln)
        if not m:
            continue
        c = m.group(2)
        if re.fullmatch(r"[A-Za-z_][\w\->.\[\]]*", c):
            out.append(lines[:i] + [m.group(1) + f"{c} != 0" + m.group(3)] + lines[i + 1:])
        elif re.fullmatch(r"![A-Za-z_][\w\->.\[\]]*", c):
            out.append(lines[:i] + [m.group(1) + f"{c[1:]} == 0" + m.group(3)] + lines[i + 1:])
        else:
            z = re.fullmatch(r"(.+?) (!=|==) 0", c)
            if z and z.group(1).count("(") == z.group(1).count(")"):
                v = z.group(1)
                out.append(lines[:i] + [m.group(1) + (v if z.group(2) == "!=" else f"!({v})") + m.group(3)] + lines[i + 1:])
    return out


def bool_locals(lines):
    """A condition through a local: 'if (c) {' -> 'int perm_c = c; if (perm_c) {' (bool and negated bool too),
    and 'return a OP b;' <-> 'if (a OP b) return 1; return 0;'."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        m = re.match(r"^(\s*)if \((.*)\)(\s*\{?\s*)$", ln)
        if m and "perm_c" not in ln and m.group(2).count("(") == m.group(2).count(")"):
            out.append(lines[:i] + [f"{m.group(1)}int perm_c{i} = {m.group(2)};", f"{m.group(1)}if (perm_c{i}){m.group(3)}"]
                       + lines[i + 1:])
            # A bool test flips the predicted side of the branch, and with it who fills the delay slot
            # (func_0018E05C, func_00216AD0: beqz + fall-through insn <-> beql + target insn).
            c = m.group(2)
            for decl, test in ((f"bool perm_c{i} = ({c}) != 0;", f"perm_c{i}"), (f"bool perm_c{i} = !({c});", f"!perm_c{i}")):
                out.append(lines[:i] + [m.group(1) + decl, f"{m.group(1)}if ({test}){m.group(3)}"] + lines[i + 1:])
        r = re.match(r"^(\s*)return (.+ (?:==|!=|<|>|<=|>=) [^;]+);\s*$", ln)
        if r and "?" not in r.group(2):
            out.append(lines[:i] + [f"{r.group(1)}if ({r.group(2)}) return 1;", f"{r.group(1)}return 0;"] + lines[i + 1:])
        r = re.match(r"^(\s*)if \((.+)\) return 1;\s*$", ln)
        if r and i + 1 < len(lines) and re.match(rf"^{re.escape(r.group(1))}return 0;\s*$", lines[i + 1]):
            out.append(lines[:i] + [f"{r.group(1)}return ({r.group(2)}) != 0;"] + lines[i + 2:])
            out.append(lines[:i] + [f"{r.group(1)}return {r.group(2)};"] + lines[i + 2:])
    return out


def tail_calls(lines):
    """'f(a); return;' and a void function's last 'f(a);' -> 'return f(a);',
    'r = f(a); return r;' -> 'return f(a);', and back."""
    out = []
    idx = list(cyrax.body(lines))
    for k, i in enumerate(idx):
        ln = lines[i]
        m = re.match(r"^(\s*)([A-Za-z_][\w\->.:]*\s*\(.*\));\s*$", ln)
        if m and not cyrax.CONTROL.match(ln) and "=" not in m.group(2).split("(")[0]:
            nxt = lines[i + 1] if i + 1 < len(lines) else ""
            if re.match(r"^\s*return;\s*$", nxt):
                out.append(lines[:i] + [f"{m.group(1)}return {m.group(2)};"] + lines[i + 2:])
            elif i == idx[-1] and lines[0].lstrip().startswith(("void", 'extern "C" void')):
                out.append(lines[:i] + [f"{m.group(1)}return {m.group(2)};"] + lines[i + 1:])
        m = re.match(r"^(\s*)([A-Za-z_]\w*) = ([A-Za-z_][\w\->.:]*\s*\(.*\));\s*$", ln)
        if m and i + 1 < len(lines) and re.match(rf"^\s*return {re.escape(m.group(2))};\s*$", lines[i + 1]):
            out.append(lines[:i] + [f"{m.group(1)}return {m.group(3)};"] + lines[i + 2:])
        m = re.match(r"^(\s*)return ([A-Za-z_][\w\->.:]*\s*\(.*\));\s*$", ln)
        if m and lines[0].lstrip().startswith(("void", 'extern "C" void')):
            out.append(lines[:i] + [f"{m.group(1)}{m.group(2)};", f"{m.group(1)}return;"] + lines[i + 1:])
    return out


def _uses(text, v):
    return len(re.findall(rf"(?<![\w.>]){re.escape(v)}\b", text))


SIDE = re.compile(r"\(|\+\+|--|(?<![=!<>])=(?!=)")


def uncse(lines):
    """A local set once and read twice or more, from an expression without
    calls or stores: each read gets the expression back (the game re-reads
    a member instead of keeping it)."""
    out = []
    text = "\n".join(lines)
    for i in cyrax.body(lines):
        m = re.match(r"^(\s*)(?:((?:const\s+)?[A-Za-z_][\w\s]*?\**)\s+)?([A-Za-z_]\w*) = ([^;]+);\s*$", lines[i])
        if not m or cyrax.CONTROL.match(lines[i]) or SIDE.search(m.group(4)):
            continue
        v, e = m.group(3), m.group(4).strip()
        if e.startswith(("{", '"')) or v in ("perm_c", "perm_t"):
            continue
        rest = "\n".join(lines[i + 1:])
        if _uses(rest, v) < 2 or _uses("\n".join(lines[:i]), v) > (1 if m.group(2) is None else 0):
            continue
        if re.search(rf"(?<![\w.>]){re.escape(v)}\s*(?:[-+*/%&|^]?=(?!=)|\+\+|--)|&{re.escape(v)}\b", rest):
            continue                     # set again or address taken
        new = lines[:i] + [re.sub(rf"(?<![\w.>]){re.escape(v)}\b", f"({e})", ln) for ln in lines[i + 1:]]
        if m.group(2):
            new = new[:i] + [f"{m.group(1)}{m.group(2)} {v};"] + new[i:]   # keep the declaration
        out.append(new)
    return out


def global_ptrs(lines):
    """A global named twice or more through one pointer local (%hi/%lo
    materialised once): 'T *perm_g = &D; ... (*perm_g)'."""
    out = []
    body = "\n".join(lines[1:])
    for g, n in collections.Counter(re.findall(r"(?<![\w.>&])(D_[0-9A-F]{8}|g_\w+|s_\w+)\b(?!\s*\()", body)).items():
        if n < 2:
            continue
        start = next(i for i in cyrax.body(lines))
        ind = re.match(r"\s*", lines[start]).group(0) or "    "
        new = lines[:start] + [f"{ind}__typeof__({g}) *perm_g = &{g};"] + \
            [re.sub(rf"(?<![\w.>&]){g}\b", "(*perm_g)", ln) for ln in lines[start:]]
        out.append(new)
    return out


def init_moves(lines):
    """'T x = e;' -> 'T x;' and 'x = e;' just before x's next use; and a
    bare 'T x;' merged into x's first assignment at the same depth."""
    out = []
    idx = list(cyrax.body(lines))
    for i in idx:
        m = cyrax.LOCAL.match(lines[i])
        if not m or cyrax.CONTROL.match(lines[i]):
            continue
        ind, typ, var, init = m.group(1), m.group(2).strip(), m.group(3), m.group(4)
        if init:
            # first later line that uses var
            j = next((k for k in idx if k > i and _uses(lines[k], var)), None)
            for at in sorted({i + 1, j} - {None}):
                if at <= i:
                    continue
                aind = re.match(r"\s*", lines[at]).group(0) if at < len(lines) else ind
                if len(aind) < len(ind):
                    continue
                new = lines[:i] + [f"{ind}{typ} {var};"] + lines[i + 1:at] + [f"{aind}{var}{init};"] + lines[at:]
                out.append(new)
        else:
            j = next((k for k in idx if k > i and _uses(lines[k], var)), None)
            if j is None:
                continue
            a = re.match(rf"^({re.escape(ind)}){re.escape(var)} = ([^;]+);\s*$", lines[j])
            if a and not any(_uses(lines[k], var) for k in range(i + 1, j)):
                out.append(lines[:i] + lines[i + 1:j] + [f"{ind}{typ} {var} = {a.group(2)};"] + lines[j + 1:])
    return out


LOCAL_DECL = re.compile(r"^(\s+)((?:(?:const|register)\s+)*)((?:unsigned|signed)\s+(?:int|short|char)|unsigned|int|short|char|"
                        r"s32|u32|u_int|s16|u16|u_short|s8|u8|u_char)(\s+[A-Za-z_]\w*\s*(?:PS2_REG\(\"[^\"]*\"\))?\s*(?:=\s*[^;]+)?;\s*)$")


def local_types(lines):
    """One integer local of another width or signedness (masks, sign
    extensions, slt/sltu)."""
    out = []
    for i in cyrax.body(lines):
        m = LOCAL_DECL.match(lines[i])
        if not m:
            continue
        for alt in param_alternatives(m.group(3)):
            out.append(lines[:i] + [m.group(1) + m.group(2) + alt + m.group(4)] + lines[i + 1:])
    return out


def own_params(lines):
    """One integer parameter of the function itself of another width or
    signedness (only for C linkage: a C++ name would change)."""
    out = []
    sig = lines[0]
    if not is_c_linkage(sig) and "extern \"C\"" not in sig:
        return out
    m = re.search(PARAMS, sig)
    if not m:
        return out
    ps = split_params(m.group(0))
    for k, p in enumerate(ps):
        pm = PARAM.match(p)
        if not pm or not pm.group(3):
            continue
        for alt in param_alternatives(pm.group(2)):
            q = list(ps)
            q[k] = pm.group(1) + alt + pm.group(3) + pm.group(4)
            out.append([sig[:m.start()] + "(" + ",".join(q) + ")" + sig[m.end():]] + lines[1:])
    return out


def unconst(lines):
    """'const float x = ...' -> 'float x = ...' and 'const T *' locals as
    plain (a non-const float local changes where the literal is loaded)."""
    out = []
    for i in cyrax.body(lines):
        if re.match(r"^\s+const\s+\w", lines[i]) and "=" in lines[i]:
            out.append(lines[:i] + [re.sub(r"\bconst\s+", "", lines[i], count=1)] + lines[i + 1:])
    return out


def case_swaps(lines):
    """Two neighbouring case groups of a switch that end in break/return
    trade places (case order decides the compare tree)."""
    out = []
    groups = []           # (indent, start, end) of case groups
    cur = None
    for i in cyrax.body(lines):
        m = re.match(r"^(\s*)(case\b|default\s*:)", lines[i])
        if m:
            if cur and (cur[0] != m.group(1) or not cur[3]):
                if cur[0] == m.group(1) and not cur[3]:
                    cur[2] = i - 1          # falls into this label: same group
                    continue
                cur = None
            if cur is None or cur[0] == m.group(1):
                if cur:
                    groups.append(tuple(cur[:3]))
                cur = [m.group(1), i, i, False]
            continue
        if cur:
            if re.match(r"^\s*(break|return\b[^;]*|goto \w+);\s*$", lines[i]) and \
                    len(re.match(r"\s*", lines[i]).group(0)) > len(cur[0]):
                cur[2], cur[3] = i, True
                groups.append(tuple(cur[:3]))
                cur = [cur[0], i + 1, i + 1, False]
                cur = None
            elif re.match(r"^\s*\}", lines[i]) and len(re.match(r"\s*", lines[i]).group(0)) < len(cur[0]):
                cur = None
    for (ia, a0, a1), (ib, b0, b1) in zip(groups, groups[1:]):
        if ia == ib and b0 == a1 + 1:
            out.append(lines[:a0] + lines[b0:b1 + 1] + lines[a0:a1 + 1] + lines[b1 + 1:])
    return out


MEMBER_SIG = re.compile(r'^extern\s+"C"\s+void\s+([A-Za-z_]\w*)\s*\(\s*(?:struct\s+|class\s+)?([A-Za-z_]\w*)\s*\*\s*'
                        r'([A-Za-z_]\w*)\s*((?:,[^()]*)?)\)\s*$')


def member_fns(lines):
    """'extern "C" void f(T *self, ...)' as a member function of a struct
    derived from T, with f's name as its asm label: a constructor (when the
    body stores a vtable) and a plain method. g++ orders a constructor's
    stores, saves and `this` differently (R23: the TskAttach, EffWater3,
    EffReload1 and EffLight3 constructors were matched so)."""
    if not lines:
        return []
    m = MEMBER_SIG.match(lines[0])
    if not m or not lines[1:] or lines[1].strip() != "{":
        return []
    fn, typ, me, rest = m.groups()
    params = rest.lstrip(",").strip()
    body = []
    for ln in lines[1:]:
        ln = re.sub(rf"\b{me}\s*->\s*", "", ln)
        body.append(re.sub(rf"\b{me}\b", "this", ln))
    helper = f"perm_M_{fn}"
    out = []
    decl = f'extern "C" void {fn}({typ} *);'
    joined = "\n".join(lines)
    kinds = ["method"]
    if re.search(r"vt|vtbl|_vt\$", joined):
        kinds.insert(0, "ctor")
    for kind in kinds:
        if kind == "ctor":
            head = [decl, f"struct {helper} : {typ} {{", f'    {helper}({params}) asm("{fn}");', "};",
                    f"{helper}::{helper}({params})"]
        else:
            head = [decl, f"struct {helper} : {typ} {{", f'    void m({params}) asm("{fn}");', "};",
                    f"void {helper}::m({params})"]
        out.append(head + body)
    return out


CONST_STORE = re.compile(r"^(\s*)([^=;]*[^=!<>+\-*/%&|^\s])\s*=\s*(-?(?:0x[0-9A-Fa-f]+|\d+))\s*;\s*$")


def const_pins(lines):
    """A constant stored from a register the game chose: 'x = -1;' ->
    'register int perm_kN PS2_REG("$3") = -1; x = perm_kN;' (and the same
    local for every later store of that constant), for each temporary the
    target uses. Pinning a local was Cyrax's; a literal it cannot pin."""
    out = []
    regs = [r for r in cyrax.REGS if re.fullmatch(r"\$([2-9]|1[0-5]|2[45])", r)]
    if not regs:
        return out
    done = set()
    for i in cyrax.body(lines):
        m = CONST_STORE.match(lines[i])
        if not m or cyrax.CONTROL.match(lines[i]) or m.group(3) in ("0",) or m.group(3) in done:
            continue
        done.add(m.group(3))
        k = m.group(3)
        var = f"perm_k{i}"
        for r in regs:
            new = list(lines)
            for j in range(i, len(lines) - 1):
                n = CONST_STORE.match(new[j])
                if n and n.group(3) == k and not cyrax.CONTROL.match(new[j]):
                    new[j] = f"{n.group(1)}{n.group(2)} = {var};"
            new.insert(i, f'{m.group(1)}register int {var} PS2_REG("{r}") = {k};')
            out.append(new)
    return out


FLIT = re.compile(r"(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?f)(?![\w.])")


def float_const_pins(lines):
    """A float literal through a local, plain or pinned to a float register
    the target uses: '... * 1.5f ...' -> 'register float perm_fN
    PS2_REG("$f3") = 1.5f; ... * perm_fN ...' (from that line on)."""
    out = []
    regs = [None] + [r for r in cyrax.REGS if r.startswith("$f")]
    seen = set()
    for i in cyrax.body(lines):
        ln = lines[i]
        if ln.lstrip().startswith(("#", "//")) or "PS2_REG" in ln or re.match(r"^\s*(case|default)\b", ln):
            continue
        for lit in FLIT.findall(ln):
            if lit in seen:
                continue
            seen.add(lit)
            var = f"perm_f{i}"
            ind = re.match(r"\s*", ln).group(0)
            for r in regs:
                decl = f"{ind}float {var} = {lit};" if r is None else f'{ind}register float {var} PS2_REG("{r}") = {lit};'
                new = lines[:i] + [decl] + [re.sub(rf"(?<![\w.]){re.escape(lit)}(?![\w.])", var, x)
                                            for x in lines[i:]]
                out.append(new)
    return out



# ---- cheap new moves (doc permutadores-que-hacer 2026-12-17, batches 3.1/3.3/3.4)

STORE_LINE = re.compile(r"^(\s*)([^;={}#/]+(?:\[[^\]]*\])?(?:(?:->|\.)\w+)*)\s*=\s*([^;]+);\s*$")


def rotate_stores(lines):
    """A run of 3-8 consecutive plain assignments of one indent rotated left
    or right by one (constant-store runs the scheduler rotates)."""
    out = []
    runs, cur = [], []
    for i in cyrax.body(lines):
        ln = lines[i]
        m = STORE_LINE.match(ln)
        if m and not cyrax.CONTROL.match(ln) and not cyrax.DECL.match(ln) and "{" not in ln and "}" not in ln:
            ind = m.group(1)
            if cur and ind != cur[-1][0]:
                if len(cur) >= 3: runs.append([x[1] for x in cur])
                cur = []
            cur.append((ind, i))
        else:
            if len(cur) >= 3: runs.append([x[1] for x in cur])
            cur = []
    if len(cur) >= 3: runs.append([x[1] for x in cur])
    for run in runs:
        groups = [[run[0]]]
        for i in run[1:]:
            if i == groups[-1][-1] + 1: groups[-1].append(i)
            else: groups.append([i])
        for g in groups:
            if len(g) < 3: continue
            for k in range(3, min(len(g), 8) + 1):
                for st in range(0, len(g) - k + 1):
                    seg = g[st:st+k]
                    vals = [lines[i] for i in seg]
                    for rot in (vals[1:] + vals[:1], vals[-1:] + vals[:-1]):
                        new = list(lines)
                        for i, v in zip(seg, rot): new[i] = v
                        out.append(new)
    return out


def move_stmts(lines):
    """A simple statement moved 2-4 lines up or down in the same block (the
    long store reorders Cyrax's adjacent swap cannot reach)."""
    out = []
    idx = list(cyrax.body(lines))
    for i in idx:
        ln = lines[i]
        if not cyrax.SIMPLE.match(ln) or cyrax.CONTROL.match(ln) or cyrax.DECL.match(ln):
            continue
        ind = re.match(r"\s*", ln).group(0)
        for d in (-4, 4, -3, 3, -2, 2):
            j = i + d
            if j not in idx: continue
            lo, hi = min(i, j), max(i, j)
            if any(re.match(r"^\s*\}", lines[k]) or lines[k].lstrip().startswith("#")
                   or (re.match(r"^\s*[A-Za-z_]\w*:\s*$", lines[k])) for k in range(lo, hi)):
                continue
            if not re.match(rf"^{re.escape(ind)}\S", lines[j]):
                continue
            new = list(lines)
            if d > 0:
                seg = new[i+1:j+1]
                new[i:j+1] = seg + [ln]
            else:
                seg = new[j:i]
                new[j:i+1] = [ln] + seg
            out.append(new)
    return out


NUM = r"(0x[0-9A-Fa-f]+|\d+)"
RVAR = r"([A-Za-z_]\w*(?:(?:->|\.)\w+|\[[^\[\]]+\])*)"


def _iv(s):
    try: return int(s, 0)
    except ValueError: return None


def range_fold_split(lines):
    """'x >= C && x < D' <-> '(unsigned)(x - C) < (D - C)' (sltiu range fold)."""
    out = []
    pats = [
        re.compile(rf"{RVAR}\s*>=\s*{NUM}\s*&&\s*\1\s*<\s*{NUM}"),
        re.compile(rf"{RVAR}\s*<\s*{NUM}\s*&&\s*\1\s*>=\s*{NUM}"),
        re.compile(rf"{RVAR}\s*>\s*{NUM}\s*&&\s*\1\s*<=\s*{NUM}"),
    ]
    rev = re.compile(rf"\(?\s*\(\s*(?:unsigned|u32|u_int|unsigned\s+int)\s*\)\s*\(\s*{RVAR}\s*-\s*{NUM}\s*\)\s*<\s*{NUM}\s*\)?")
    for i in cyrax.body(lines):
        ln = lines[i]
        for k, pat in enumerate(pats):
            for m in pat.finditer(ln):
                x = m.group(1)
                if k == 0:
                    c, dd = _iv(m.group(2)), _iv(m.group(3))
                elif k == 1:
                    dd, c = _iv(m.group(2)), _iv(m.group(3))
                    # pattern x < D && x >= C has groups x,D,C but backref numbering:
                else:
                    c0, d0 = _iv(m.group(2)), _iv(m.group(3))
                    c, dd = (None if c0 is None or d0 is None else c0 + 1), d0
                if c is None or dd is None or dd <= c:
                    continue
                repl = f"((unsigned)({x} - {c}) < {dd - c})"
                new = list(lines); new[i] = ln[:m.start()] + repl + ln[m.end():]
                out.append(new)
        # fix the x < D && x >= C case separately (its two numbers are D and C)
        pat1 = re.compile(rf"{RVAR}\s*<\s*{NUM}\s*&&\s*\1\s*>=\s*{NUM}")
        for m in pat1.finditer(ln):
            x, d_s, c_s = m.group(1), m.group(2), m.group(3)
            d0, c = _iv(d_s), _iv(c_s)
            if d0 is None or c is None or d0 <= c: continue
            repl = f"((unsigned)({x} - {c}) < {d0 - c})"
            new = list(lines); new[i] = ln[:m.start()] + repl + ln[m.end():]
            out.append(new)
        for m in rev.finditer(ln):
            x, c_s, n_s = m.group(1), m.group(2), m.group(3)
            c, n = _iv(c_s), _iv(n_s)
            if c is None or n is None or n <= 0: continue
            repl = f"({x} >= {c} && {x} < {c + n})"
            new = list(lines); new[i] = ln[:m.start()] + repl + ln[m.end():]
            out.append(new)
    return out


def and_or_swap(lines):
    """'A && B' -> 'A & B', 'A || B' -> 'A | B' and back in conditions: both
    sides evaluated (load unconditional in the game) or short-circuit."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        if ln.lstrip().startswith(("//", "/*")) or preprocish(ln):
            continue
        for op, alt in (("&&", "&"), ("||", "|")):
            if op in ln:
                new = list(lines); new[i] = ln.replace(op, alt, 1)
                out.append(new)
        m = re.match(r"^(\s*(?:\}\s*else\s+)?(?:if|while|for)\s*\()(.*)(\).*)$", ln)
        if m:
            cond = m.group(2)
            for op, alt in ((" & ", " && "), (" | ", " || ")):
                if op in cond and alt.strip() not in cond:
                    new = list(lines)
                    new[i] = m.group(1) + cond.replace(op, alt, 1) + m.group(3)
                    out.append(new)
    return out


DIVPOW = re.compile(r"\b([A-Za-z_]\w*(?:(?:->|\.)\w+|\[[^\[\]]+\])*)\s*/\s*(2|4|8|16|32|64|128|256)\b")


def div_pow2_signed(lines):
    """'x / 2^k' -> '((x + (((unsigned int)(x)) >> 31)) >> k)' for a signed
    integer local (the sra/shift sign pattern)."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        for m in DIVPOW.finditer(ln):
            x, k = m.group(1), int(m.group(2))
            sh = k.bit_length() - 1
            repl = f"(({x} + (((unsigned int)({x})) >> 31)) >> {sh})"
            new = list(lines); new[i] = ln[:m.start()] + repl + ln[m.end():]
            out.append(new)
    return out


def preprocish(ln):
    return ln.lstrip().startswith("#")



def do_while_zero(lines):
    """Wrap the body in 'do { ... } while (0);' or unwrap a single one
    (the do/while(0) macro shape)."""
    idx = list(cyrax.body(lines))
    if not idx:
        return []
    start, end = idx[0], idx[-1] + 1
    body = lines[start:end]
    if not body:
        return []
    ind = re.match(r"\s*", body[0]).group(0) or "    "
    out = []
    if body[0].strip() == "do {" and re.match(r"^\s*\}\s*while\s*\(\s*0\s*\)\s*;\s*$", body[-1]):
        out.append(lines[:start] + body[1:-1] + lines[end:])
    wrapped = [f"{ind}do {{"] + [("    " + l if l.strip() else l) for l in body] + [f"{ind}}} while (0);"]
    out.append(lines[:start] + wrapped + lines[end:])
    return out



def name_constants(lines):
    """Name an integer literal used twice or more in the body
    ('const int perm_kN = LIT;'), replacing its occurrences."""
    out = []
    idx = list(cyrax.body(lines))
    if not idx: return []
    body = "\n".join(lines[i] for i in idx if not lines[i].lstrip().startswith(("#", "//", "/*")) and '"' not in lines[i])
    lits = collections.Counter(re.findall(r"(?<![\w.])(?:0x[0-9A-Fa-f]+|[2-9]|[1-9]\d+)(?![\w.])", body))
    ind = re.match(r"\s*", lines[idx[0]]).group(0) or "    "
    for n, (lit, cnt) in enumerate(lits.items()):
        if cnt < 2: continue
        var = f"perm_k{n}"
        new = list(lines)
        new.insert(idx[0], f"{ind}const int {var} = {lit};")
        for i in range(idx[0] + 1, len(new)):
            ln = new[i]
            if ln.lstrip().startswith(("#", "//", "/*")) or '"' in ln: continue
            new[i] = re.sub(rf"(?<![\w.]){re.escape(lit)}(?![\w.])", var, ln)
        out.append(new)
    return out


DECL_SCALAR = re.compile(r"^(\s*)((?:(?:unsigned|signed|const)\s+)*)(int|short|char|long|float|double)\s+([A-Za-z_]\w*)\s*(=\s*[^;]+)?;\s*$")


def reuse_local(lines):
    """Carry a second scalar local's uses into an earlier local of the same
    type and drop its declaration (reusing one local for two live ranges)."""
    out = []
    idx = list(cyrax.body(lines))
    decls = []
    for i in idx:
        m = DECL_SCALAR.match(lines[i])
        if m and not cyrax.CONTROL.match(lines[i]):
            decls.append((i, m.group(1), m.group(2), m.group(3), m.group(4), m.group(5) or ""))
    for a in range(len(decls)):
        for b in range(a + 1, min(a + 6, len(decls))):
            i1, ind1, q1, t1, v1, init1 = decls[a]
            i2, ind2, q2, t2, v2, init2 = decls[b]
            if q1 != q2 or t1 != t2 or v1 == v2:
                continue
            new = list(lines)
            for k in range(i2 + 1, len(new)):
                if new[k].lstrip().startswith(("#", "//", "/*")):
                    continue
                new[k] = re.sub(rf"(?<![\w.>]){re.escape(v2)}\b", v1, new[k])
            if init2:
                new[i2] = f"{ind2}{v1} = {init2.lstrip('= ')};"
            else:
                new.pop(i2)
            out.append(new)
    return out


SCOPE_DECL = re.compile(r"^(\s+)(?!(?:return|goto|if|else|for|while|do|switch|case|default)\b)"
                        r"((?:(?:const|unsigned|signed|register|struct|class)\s+)*[A-Za-z_]\w*(?:\s*[*&]+)?)"
                        r"\s+([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*(?:=[^;{}]+)?;\s*$")


def block_scope(lines):
    """Wrap a local declaration and the lines through its last use in a
    nested { } block, shortening the live ranges inside it (regalloc)."""
    out = []
    for i in cyrax.body(lines):
        m = SCOPE_DECL.match(lines[i])
        if not m:
            continue
        ind, var = m.group(1), m.group(3)
        last = None
        for k in range(i + 1, len(lines) - 1):
            if re.search(rf"\b{re.escape(var)}\b", lines[k]):
                last = k
        if last is None:
            continue
        new = lines[:i] + [f"{ind}{{"] + lines[i:last + 1] + [f"{ind}}}"] + lines[last + 1:]
        out.append(new)
    return out


def nested_and_ifs(lines):
    """'if (A && B) { ... }' -> two nested ifs (the game keeps the branches
    nested instead of one fused test)."""
    out = []
    text = "\n".join(lines)
    for m in re.finditer(r"^(\s*)if \(([^;\n]*?)\s*&&\s*([^;\n]*?)\) \{\n", text, re.M):
        open_pos = m.end() - 2
        end = block_end(text, open_pos)
        if end is None:
            continue
        ind, a, b = m.group(1), m.group(2), m.group(3)
        body = text[m.end():end]
        new = (text[:m.start()] + f"{ind}if ({a}) {{\n{ind}    if ({b}) {{\n" + body
               + f"{ind}    }}\n{ind}}}" + text[end + 1:])
        out.append(new.split("\n"))
    return out



DECL_KEY = re.compile(r"^\s*(?:(?:const|unsigned|signed|register|volatile|static)\s+)*(?:int|short|char|long|float|double|void|bool|u8|u16|u32|s8|s16|s32)\b")


def permute_stores3(lines):
    """All permutations of a run of 3-4 independent plain assignments in
    the same block (the 3-store cycle that closed func_001A17FC by hand)."""
    out = []
    idx = list(cyrax.body(lines))
    runs, cur = [], []
    for i in idx:
        ln = lines[i]
        m = STORE_LINE.match(ln)
        ok = (m and not cyrax.CONTROL.match(ln) and not cyrax.DECL.match(ln)
              and not DECL_KEY.match(ln) and "{" not in ln and "}" not in ln)
        if ok:
            ind = m.group(1)
            if cur and ind != cur[-1][0]:
                if len(cur) >= 3: runs.append([x[1] for x in cur])
                cur = []
            cur.append((ind, i))
        else:
            if len(cur) >= 3: runs.append([x[1] for x in cur])
            cur = []
    if len(cur) >= 3: runs.append([x[1] for x in cur])
    for run in runs:
        groups = [[run[0]]]
        for i in run[1:]:
            if i == groups[-1][-1] + 1: groups[-1].append(i)
            else: groups.append([i])
        for g in groups:
            if len(g) < 3: continue
            for k in (3, 4):
                if len(g) < k: continue
                for st in range(0, len(g) - k + 1):
                    seg = g[st:st + k]
                    vals = [lines[i] for i in seg]
                    # all permutations that differ from the original
                    for perm in itertools.permutations(range(k)):
                        if perm == tuple(range(k)): continue
                        # pairwise independence (or all share only arg0 object)
                        if any(not cyrax.independent(vals[perm[a]].strip(), vals[perm[b]].strip())
                               for a in range(k) for b in range(a + 1, k)):
                            continue
                        new = list(lines)
                        for i, a in zip(seg, perm): new[i] = vals[a]
                        out.append(new)
    return out



def branch_likely_toggle(lines):
    """Shape changes that flip bnel/beql against plain branches:
    - 'if (c) { goto L; } ... L: return X;' -> 'if (c) return X;'
    - condition truthiness: if (x != 0) <-> if (x), if (!x) <-> if (x == 0)."""
    out = []
    text = "\n".join(lines)
    for m in re.finditer(r"(?ms)^(\s*)if \(([^\n]+)\) \{\n\s*goto (\w+);\n\1\}\n", text):
        lbl = m.group(3)
        pat = re.compile(rf"(?m)^{re.escape(lbl)}:\n\s*return ([^;]+);\n")
        tail = pat.search(text, m.end())
        if tail and len(re.findall(rf"\bgoto\s+{re.escape(lbl)}\b", text)) == 1:
            new = (text[:m.start()] + f"{m.group(1)}if ({m.group(2)}) return {tail.group(1)};\n"
                   + text[m.end():tail.start()] + text[tail.end():])
            out.append(new.split("\n"))
    for m in re.finditer(r"(?m)^(\s*)if \(([^\n]+)\) goto (\w+);\n", text):
        lbl = m.group(3)
        pat = re.compile(rf"(?m)^{re.escape(lbl)}:\n\s*return ([^;]+);\n")
        tail = pat.search(text, m.end())
        if tail and len(re.findall(rf"\bgoto\s+{re.escape(lbl)}\b", text)) == 1:
            new = (text[:m.start()] + f"{m.group(1)}if ({m.group(2)}) return {tail.group(1)};\n"
                   + text[m.end():tail.start()] + text[tail.end():])
            out.append(new.split("\n"))
    for i in cyrax.body(lines):
        ln = lines[i]
        m = re.match(r"^(\s*(?:\}\s*else\s+)?(?:if|while)\s*\()(.*)(\).*)$", ln)
        if not m or m.group(2).count("(") != m.group(2).count(")"):
            continue
        c = m.group(2).strip()
        alts = []
        if re.search(r"!=\s*0\s*$", c):
            alts.append(re.sub(r"\s*!=\s*0\s*$", "", c))
        elif re.search(r"==\s*0\s*$", c):
            alts.append("!(" + re.sub(r"\s*==\s*0\s*$", "", c) + ")")
        if c.startswith("!") and re.fullmatch(r"![A-Za-z_][\w\->.\[\]]*", c):
            alts.append(c[1:] + " == 0")
        for a in alts:
            out.append(lines[:i] + [m.group(1) + a + m.group(3)] + lines[i + 1:])
    return out


def top_level_ops(s, op):
    """Slices of s split at each top-level `op` (parentheses respected)."""
    out, depth = [], 0
    for i in range(len(s) - 1):
        c = s[i]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and s[i:i + 2] == op:
            out.append((s[:i].strip(), s[i + 2:].strip()))
    return out


JUMP_GUARD = re.compile(r"^(\s*)if \((.+)\)\s+((?:return|goto|break|continue)\b[^;{}]*;)\s*$")


def branch_likely_shapes(lines):
    """Branch-likely cues from the bnel history: a bool local for an if
    condition, and split or merged short-circuit guards around a jump
    statement (if (a || b) return; splits into two guards; two guards with
    the same return merge into ||; && splits into nested ifs)."""
    out = []
    text = "\n".join(lines)
    # A bool local instead of the condition directly.
    for i in cyrax.body(lines):
        ln = lines[i]
        if ln.lstrip().startswith(("else", "//", "/*", "#")):
            continue
        m = re.match(r"^(\s*)if \((.+)\)(\s*(?:\{|[^;{}]*;)\s*)$", ln)
        if not m:
            continue
        ind, cond, rest = m.groups()
        if cond.count("(") != cond.count(")") or any(c in cond for c in ";{}"):
            continue
        n = 0
        while re.search(rf"\bperm_b{n}\b", text):
            n += 1
        new = list(lines)
        new[i:i + 1] = [f"{ind}bool perm_b{n} = ({cond});", f"{ind}if (perm_b{n}){rest}"]
        out.append(new)
    # Split if (a || b) <jump> into one guard per condition; && into nested.
    for i in cyrax.body(lines):
        m = JUMP_GUARD.match(lines[i])
        if not m:
            continue
        ind, cond, stmt = m.groups()
        for left, right in top_level_ops(cond, "||"):
            out.append(lines[:i] + [f"{ind}if ({left}) {stmt}", f"{ind}if ({right}) {stmt}"] + lines[i + 1:])
        for left, right in top_level_ops(cond, "&&"):
            out.append(lines[:i] + [f"{ind}if ({left}) {{", f"{ind}    if ({right}) {stmt}", f"{ind}}}"] + lines[i + 1:])
    # Merge two adjacent guards with the same jump statement into ||.
    for i in cyrax.body(lines):
        if i + 1 >= len(lines):
            continue
        a, b = JUMP_GUARD.match(lines[i]), JUMP_GUARD.match(lines[i + 1])
        if not a or not b or a.group(1) != b.group(1) or a.group(3) != b.group(3):
            continue
        ind, ca, stmt = a.groups()
        out.append(lines[:i] + [f"{ind}if ({ca} || {b.group(2)}) {stmt}"] + lines[i + 2:])
    return out


IDX_ACCESS = re.compile(r"(?<![\w.])([A-Za-z_]\w*(?:(?:->|\.)\w+)*)\s*\[([^\[\]]+)\]")


def break_cse_index(lines):
    """Rewrite an array subscript a[i] as *(a + (i)) (or with an unsigned
    cast on the index) so the compiler rematerialises the index instead of
    copying a CSE register (the sll vs daddu case of func_002107AC)."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        if cyrax.CONTROL.match(ln) or ln.lstrip().startswith(("//", "/*")):
            continue
        for m in list(IDX_ACCESS.finditer(ln))[:2]:
            base, idx = m.group(1), m.group(2)
            for repl in (f"*({base} + ({idx}))", f"*({base} + (unsigned int)({idx}))"):
                out.append(lines[:i] + [ln[:m.start()] + repl + ln[m.end():]] + lines[i + 1:])
    return out


MEMBER_IDX = re.compile(r"(&?)([A-Za-z_]\w*(?:(?:->|\.)\w+)*)->(\w+)\[([^\[\]]+)\]")
GLOBAL_IDX = re.compile(r"\b([A-Za-z_]\w*)\[([^\[\]]+)\]\.(\w+)\b")


def addr_forms(lines):
    """The address forms of a member-array access or a global array's member:
    the order ee-gcc builds base + offsetof(member) + index*sizeof(T). For
    X->m[i] / &X->m[i]: (&X->m[0])[i], *(X->m + (i)), X->m + (i) and
    (&X->m[0]) + (i); for a global array D[i].f: (&D[0] + (i))->f and
    (&D[i])->f."""
    out = []
    for i in cyrax.body(lines):
        ln = lines[i]
        if cyrax.DECL.match(ln) or ln.lstrip().startswith(("#", "//", "/*")):
            continue
        for m in MEMBER_IDX.finditer(ln):
            amp, base, member, idx = m.groups()
            if amp:
                repls = (f"{base}->{member} + ({idx})", f"(&{base}->{member}[0]) + ({idx})")
            else:
                repls = (f"(&{base}->{member}[0])[{idx}]", f"*({base}->{member} + ({idx}))")
            for repl in repls:
                out.append(lines[:i] + [ln[:m.start()] + repl + ln[m.end():]] + lines[i + 1:])
        for m in GLOBAL_IDX.finditer(ln):
            base, idx, member = m.groups()
            for repl in (f"(&{base}[0] + ({idx}))->{member}", f"(&{base}[{idx}])->{member}"):
                out.append(lines[:i] + [ln[:m.start()] + repl + ln[m.end():]] + lines[i + 1:])
    return out


WIDEN_TYPES = ("unsigned long", "long", "long long", "u_long")


def widen_temp(lines):
    """One copied local widened to a 64-bit type: ee-gcc 2.96 moves a long
    with 'daddu x,y,zero', which the game's 4-8-byte-larger functions keep in
    a branch delay slot (snd/sndman func_0017FA90)."""
    out = []
    for i in cyrax.body(lines):
        m = LOCAL_DECL.match(lines[i])
        if not m:
            continue
        cur = canon(m.group(3))
        for alt in WIDEN_TYPES:
            if alt == cur:
                continue
            out.append(lines[:i] + [m.group(1) + m.group(2) + alt + m.group(4)] + lines[i + 1:])
    return out


BODY = [  # (family, generator) for moves inside the function
    ("order", cyrax.swaps), ("order", cyrax.decl_swaps), ("order", init_moves),
    ("order", rotate_stores), ("order", move_stmts), ("order", permute_stores3), ("loop", do_while_zero),
    ("expr", name_constants), ("temp", reuse_local), ("temp", block_scope), ("cf", nested_and_ifs),
    ("expr", and_or_swap), ("signed", range_fold_split), ("signed", div_pow2_signed),
    ("cf", branch_likely_toggle), ("cf", branch_likely_shapes), ("expr", break_cse_index),
    ("expr", addr_forms),
    ("expr", cyrax.commutes), ("expr", cyrax.wide_commutes), ("expr", cyrax.term_swaps),
    ("expr", cyrax.compares), ("expr", cyrax.ands), ("expr", cyrax.subscripts),
    ("signed", cyrax.signedness), ("signed", local_types), ("signed", own_params), ("signed", cyrax.retypes),
    ("signed", cyrax.unsigned_switches), ("signed", widen_temp),
    ("temp", cyrax.temps), ("temp", cyrax.inlines), ("temp", cyrax.extracts), ("temp", cyrax.assign_temps),
    ("temp", cyrax.split_adds), ("temp", uncse), ("hi16", global_ptrs),
    ("cf", cyrax.invert_ifs), ("cf", cyrax.early_returns), ("cf", cyrax.shared_returns), ("cf", cyrax.expects),
    ("cf", bool_locals), ("cf", tail_calls),
    ("loop", cyrax.loops), ("loop", cyrax.do_whiles), ("loop", goto_loops),
    ("movn", ternaries), ("movn", zero_tests),
    ("switch", case_swaps),
    ("inline", cyrax.inline_calls),
    ("float", cyrax.chain_assigns), ("float", unconst),
    ("pin", cyrax.pins), ("pin", const_pins), ("float", float_const_pins),
    ("member", member_fns),
]

# How strongly each shape (tools/shapes.py) points at each move family: the
# catalog's "Fix" lines and R23's dataset, by hand. 0 where unrelated.
AFFINITY = {
    "S-store-order": {"order": 3, "temp": 1, "cf": 0.5, "member": 1.5, "expr": 1.5},
    "S-read-order": {"order": 2, "temp": 2, "expr": 1, "inline": 1},
    "S-regs": {"temp": 2, "order": 1.5, "pin": 2, "rettype": 1.5, "expr": 1, "signed": 0.5, "nothrow": 0.5, "member": 1},
    "S-addu-order": {"expr": 3, "temp": 1.5, "order": 0.5},
    "S-likely": {"nothrow": 3, "cf": 2.5, "movn": 1, "loop": 0.5},
    "S-slot": {"nothrow": 3, "order": 1.5, "cf": 1.5, "rettype": 0.5},
    "S-movn": {"movn": 3, "cf": 1.5, "signed": 1},
    "S-compare": {"movn": 2, "cf": 2, "signed": 1},
    "S-width": {"signed": 3, "rettype": 2, "paramtype": 2},
    "S-signed": {"signed": 3, "expr": 1, "paramtype": 1.5, "rettype": 1},
    "S-tailcall": {"cf": 2.5, "rettype": 3},
    "S-switch": {"switch": 3, "signed": 1.5, "cf": 1},
    "S-loop": {"loop": 3, "cf": 1, "temp": 0.5},
    "S-blocks": {"cf": 3, "loop": 1, "movn": 1, "nothrow": 1, "switch": 0.5},
    "S-inline": {"inline": 3, "temp": 0.5},
    "S-hi16": {"hi16": 3, "temp": 1.5},
    "S-frame": {"temp": 2, "order": 1, "rettype": 1, "nothrow": 1, "pin": 0.5, "member": 1.5},
    "S-float": {"float": 3, "temp": 1, "order": 1},
    "S-copy": {"rettype": 1, "temp": 1, "signed": 0.5},
    "S-args": {"paramtype": 3, "order": 1, "rettype": 0.5, "expr": 0.5},
    "S-imm": {"signed": 1, "expr": 0.5},
    "W-call": {"rettype": 0.5},
    "W-nothrow": {"nothrow": 3},
    "W-size": {},
    "W-foreign": {},
}
NEW_MOVES = {"rotate_stores", "move_stmts", "permute_stores3", "do_while_zero", "range_fold_split",
             "and_or_swap", "div_pow2_signed", "name_constants", "reuse_local", "block_scope", "nested_and_ifs",
             "branch_likely_toggle", "branch_likely_shapes", "break_cse_index", "addr_forms", "widen_temp"}
# Held-out @50 ablation (2026-12-18, 59 pairs): base 13/59. Only these two
# pay without losing exactas: do_while_zero +1 (80fe83fe8d), reuse_local +1
# (e7adf0fff3). move_stmts loses 2, rotate_stores/permute_stores3 lose 1;
# the rest tie. The others stay available via --only-moves for experiments.
# 2026-12-20: with those two active the base is 15/59 (312 compiles to exact);
# block_scope keeps 15/59 and cuts it to 290, with no pair gained or lost.
# addr_forms and widen_temp (2026-12-21) are not measured yet: --only-moves.
ACTIVE_NEW = {"do_while_zero", "reuse_local", "block_scope"}
FAMILIES = sorted({f for f, _ in BODY} | {"nothrow", "rettype", "paramtype"})


# ============================================================== evaluating

@dataclass
class Result:
    score: tuple                     # (edits, positional); (0, 0) is a match
    key: str                         # hash of the compiled function
    game: list = None                # shapes.Insn lists for the analysis
    ours: list = None
    hot: list = None                 # indexes (ours) of instructions in differences


def form(ins):
    """An instruction as diff_indexes compares it: its parsed operands and,
    for a call or jump, its target (not the raw text, whose relocation note
    only our side of match.py's report has)."""
    return repr(ins.full() + ((ins.sym,) if ins.mn in ("jal", "j") and ins.sym else ()))


def diff_indexes(a, b):
    """Indexes into b of the instructions inside a's and b's differences
    (an instruction missing from b marks its neighbours)."""
    out = set()
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        if j2 > j1:
            out.update(range(j1, j2))
        else:
            out.update(x for x in (j1 - 1, j1) if 0 <= x < len(b))
    return sorted(out)


class LocalTarget:
    """Score against our own compile of a reference tree (no game data)."""

    def __init__(self, comp, name, fn, target_s):
        self.comp, self.name, self.fn = comp, name, fn
        self.norm, self.raw = normalize(target_s, fn)
        if self.norm is None:
            raise SystemExit(f"{fn} is not in the target's output")
        self.game_insns = shapes.parse_listing(self.raw)

    def evaluate(self, files):
        s, err = self.comp.compile(self.name, files)
        if s is None:
            return None
        norm, raw = normalize(s, self.fn)
        if norm is None:
            return None
        return Result(score_of(self.norm, norm), hashlib.sha1("\n".join(norm).encode()).hexdigest(),
                      self.game_insns, raw, diff_indexes(self.norm, norm))

    def lines_of(self, files):
        """__LINE__ per instruction of the function (a -g compile), or None
        if -g changed the code."""
        s, _ = self.comp.compile(self.name, files, g=True)
        if s is None:
            return None
        return line_map(s, self.fn)

    def analyse(self, res):
        if isinstance(res.ours, str):
            res.ours = shapes.parse_listing(res.ours)
        try:
            return shapes.analyse(res.game, res.ours)[0]
        except Exception:                       # the analysis is only a hint
            return []


class GameTarget:
    """Score against the game with match.py (the compile server, the ROM):
    the same status, edits and relocations that work.py and Cyrax use."""

    def __init__(self, name, fn, jobs):
        import match
        import work
        self.match, self.work = match, work
        self.name, self.fn = name, fn
        self.slots = collections.deque(range(jobs))
        self.cv = threading.Condition()
        self.rw = threading.Condition()         # a header change is written into the tree itself:
        self.readers, self.writing, self.dirty = 0, False, True   # it compiles alone
        self.stamp = 0.0
        self.compiles = 0
        self.dir = work.WORK / name
        self.dir.mkdir(parents=True, exist_ok=True)

    def read(self, rel):
        return (self.match.ROOT / rel).read_text(encoding="utf8", errors="replace")

    def exists(self, rel):
        return (self.match.ROOT / rel).exists()

    def _report(self, files):
        """match.py's --diff report for files, or None if it does not
        compile. A variant of the main file compiles as build/work/<file>/
        <fn>.spN.cpp (several at once); one that changes a header has the
        tree to itself: the header is written in place, compiled with the
        server's copy synced, and put back (with a newer time, so the next
        sync takes the original back into the server's copy too)."""
        main = f"src/{self.name}.cpp"
        others = {rel: t for rel, t in files.items() if rel != main and self.read(rel) != t}
        with self.cv:
            while not self.slots:
                self.cv.wait()
            slot = self.slots.popleft()
        path = self.dir / f"{self.fn}.sp{slot}.cpp"
        try:
            path.write_text(files[main], encoding="utf8", newline="\n")
            if not others:
                with self.rw:
                    while self.writing:
                        self.rw.wait()
                    alone = self.dirty            # the server's copy needs a sync first: alone
                    if not alone:
                        self.readers += 1
                if not alone:
                    try:
                        return self.match.compare(self.name, path, diff=True, sync=False)[1]
                    finally:
                        with self.rw:
                            self.readers -= 1
                            self.rw.notify_all()
            with self.rw:
                while self.writing or self.readers:
                    self.rw.wait()
                self.writing = True
            saved = {rel: (self.match.ROOT / rel).read_bytes() for rel in others}
            try:
                for rel, t in others.items():
                    (self.match.ROOT / rel).write_text(t, encoding="utf8", newline="\n")
                    self._touch(rel)
                return self.match.compare(self.name, path, diff=True, sync=True)[1]
            finally:
                for rel, b in saved.items():
                    (self.match.ROOT / rel).write_bytes(b)
                    self._touch(rel)
                with self.rw:
                    self.writing = False
                    self.dirty = bool(others)
                    self.rw.notify_all()
        except self.match.CompileError:
            return None
        finally:
            self.compiles += 1
            path.unlink(missing_ok=True)
            with self.cv:
                self.slots.append(slot)
                self.cv.notify()

    def _touch(self, rel):
        """A time later than any this run gave a file: cp -au (the server's
        sync) copies a file only when it is newer than its copy."""
        self.stamp = max(time.time(), self.stamp) + 2
        os.utime(self.match.ROOT / rel, (self.stamp, self.stamp))

    def status(self, report):
        for line in report or ():
            g = re.match(r"^  0x[0-9A-F]+ (\S+)\s+0x[0-9a-f]+\s+(.*)$", line)
            if g and g.group(1) == self.fn:
                return g.group(2).strip()
        return None

    def evaluate(self, files):
        report = self._report(files)
        st = self.status(report)
        if st is None:
            return None
        n = self.work.score(st)
        if n == 0:
            return Result((0, 0), "match")
        game, ours = self.listings(report)
        # what was compiled, as text: the status and our column (the relocation
        # labels included), so two variants with the same code count once
        key = hashlib.sha1("\n".join([st] + [i.raw for i in ours]).encode()).hexdigest()
        pos = (sum(1 for x, y in zip(game, ours) if form(x) != form(y))
               + abs(len(game) - len(ours)))
        return Result((n, pos), key, game, ours, diff_indexes([form(i) for i in game], [form(i) for i in ours]))

    def rows(self, report):
        """The function's part of match.py's --diff report: its status line,
        notes and rows. match.py shows max(ours, game) rows, and past the
        game's size its game column is the next function's code: those cells
        are blanked here."""
        out, on, game_rows, row = [], False, None, 0
        for line in report or ():
            for ln in str(line).split("\n"):
                if ln.startswith("  0x") or ln.startswith("  .") or not ln.startswith("  "):
                    on = re.match(rf"^  0x[0-9A-F]+ {re.escape(self.fn)}\s", ln) is not None
                    if on:
                        out.append(ln)
                        sz = re.search(r"\(size 0x([0-9A-F]+), game 0x([0-9A-F]+)\)", ln)
                        game_rows = int(sz.group(2), 16) // 4 if sz else None
                        row = 0
                    continue
                if not on:
                    continue
                m = shapes.ROW.match(ln)
                if m:
                    if game_rows is not None and row >= game_rows:
                        ln = f"    {m.group(1)} {'':38} | {m.group(3)}"
                    row += 1
                out.append(ln)
        return out

    def listings(self, report):
        """(game, ours) as shapes.Insn lists from the report's rows. Our calls
        carry match.py's relocation label (a name), the game's the address
        rabbitizer prints: ours become addresses too (the link map's), or
        every call would read as a wrong one (W-call) and as a difference."""
        got = shapes.parse_matchpy("\n".join(self.rows(report))).get(self.fn)
        if not got:
            return [], []
        game, ours = got[0], got[1]
        syms = self.symbols()
        for i in ours:
            if i.sym and not i.sym.startswith("0x") and i.sym in syms:
                i.sym = "0x%08X" % syms[i.sym]
        return game, ours

    def symbols(self):
        if getattr(self, "_syms", None) is None:
            try:
                self._syms = self.match.link_symbols()[0]
            except Exception:                   # no link map yet: names stay names
                self._syms = {}
        return self._syms

    line_maps = False                           # no -g line map through the server (yet)

    def lines_of(self, files):
        return None

    def analyse(self, res):
        try:
            return shapes.analyse(res.game, res.ours)[0] if res.game else []
        except Exception:
            return []


# ================================================================= search

# Reweighted from the 402-function sweep traces (2026-12-17): swaps/order
# (77 improvement events, max -175), pins (12, 1 exact), cf (invert_ifs/
# shared_returns), inline_calls (1 exact) paid; temp-heavy families crowded
# the budget, so temp/expr come down a little.
PRIOR = {"order": 0.8, "expr": 0.45, "temp": 0.45, "signed": 0.5, "cf": 0.65, "nothrow": 0.6, "rettype": 0.4,
         "paramtype": 0.3, "loop": 0.35, "movn": 0.4, "switch": 0.3, "inline": 0.45, "hi16": 0.3, "float": 0.3,
         "pin": 0.75, "member": 0.5}

# P(improve | shape, family), smoothed (m=5). LEARNED's shape-relative
# weights come from the 53 dev pairs' move-stats at budget 50 (1,940 rows /
# 1,754 compiled, 2026-12-20); FAMILY_P and each shape row are re-scaled to
# the live queue's move-stats (34,689 rows / 31,242 compiled, 2026-12-20,
# 211 improvements; that telemetry has no shape fields, so only the family
# rate is fitted from it and the old shape likelihood ratio is kept).
LEARNED = {
    'S-addu-order': {'order': 0.00111, 'expr': 0.00047, 'temp': 0.00687, 'loop': 0.00668, 'pin': 0.00147, 'member': 0.00015},
    'S-args': {'order': 0.00781, 'expr': 0.02461, 'temp': 0.01667, 'signed': 0.00036, 'cf': 0.04389, 'nothrow': 0.00598, 'rettype': 0.0006, 'paramtype': 0.00594, 'loop': 0.00288, 'pin': 0.03474},
    'S-assert': {'order': 0.00245, 'expr': 0.00105, 'temp': 0.00167, 'signed': 0.00106, 'cf': 0.00564, 'nothrow': 0.00118, 'rettype': 0.00104, 'pin': 0.00245},
    'S-blocks': {'order': 0.00268, 'expr': 0.00188, 'signed': 0.00133, 'cf': 0.07502, 'loop': 0.00096},
    'S-compare': {'order': 0.00398, 'temp': 0.00252, 'signed': 0.001, 'cf': 0.00339, 'pin': 0.00367},
    'S-copy': {'expr': 0.00099, 'temp': 0.00045, 'loop': 0.00747, 'member': 0.00011},
    'S-frame': {'order': 0.02847, 'expr': 0.00094, 'temp': 0.00653, 'signed': 0.00133, 'cf': 0.02915, 'nothrow': 0.00091, 'rettype': 0.00094, 'paramtype': 0.00271, 'loop': 0.00847, 'pin': 0.00122, 'member': 0.00013},
    'S-imm': {'order': 0.00145, 'expr': 0.00105, 'temp': 0.00111, 'signed': 0.00077, 'cf': 0.0328, 'nothrow': 0.00118, 'rettype': 0.00104, 'pin': 0.00122},
    'S-inline': {'signed': 0.001, 'cf': 0.00942, 'paramtype': 0.00474},
    'S-likely': {'order': 0.00119, 'expr': 0.00068, 'temp': 0.00048, 'signed': 0.00106, 'cf': 0.00991, 'nothrow': 0.00682, 'rettype': 0.00076, 'paramtype': 0.00197, 'loop': 0.00508, 'pin': 0.00551, 'member': 0.00015},
    'S-loop': {'order': 0.00214, 'expr': 0.00141, 'temp': 0.00167, 'signed': 0.0011, 'cf': 0.00313, 'nothrow': 0.00761, 'rettype': 0.00143, 'paramtype': 0.00271, 'loop': 0.0009, 'pin': 0.00551},
    'S-read-order': {'order': 0.00819, 'expr': 0.00695, 'temp': 0.0033, 'signed': 0.00036, 'cf': 0.01726, 'nothrow': 0.00239, 'rettype': 0.00815, 'paramtype': 0.00657, 'loop': 0.00397, 'movn': 0.00158, 'float': 0.00483, 'pin': 0.0263, 'member': 0.00008},
    'S-regs': {'order': 0.01286, 'expr': 0.00021, 'temp': 0.00542, 'signed': 0.00622, 'cf': 0.02976, 'nothrow': 0.00288, 'rettype': 0.00259, 'paramtype': 0.00594, 'loop': 0.00396, 'movn': 0.00084, 'float': 0.00543, 'pin': 0.01566, 'member': 0.0007},
    'S-store-order': {'order': 0.00608, 'expr': 0.00078, 'temp': 0.00349, 'signed': 0.00061, 'cf': 0.02915, 'nothrow': 0.00698, 'paramtype': 0.00959, 'loop': 0.00774, 'float': 0.00483, 'pin': 0.00122, 'member': 0.00007},
    'S-tailcall': {'signed': 0.001, 'cf': 0.00942, 'paramtype': 0.00474},
    'S-width': {'order': 0.02437, 'expr': 0.00157, 'temp': 0.00063, 'signed': 0.00068, 'cf': 0.06564, 'rettype': 0.00094, 'loop': 0.00432, 'pin': 0.07108},
    'W-call': {'order': 0.00199, 'expr': 0.00099, 'temp': 0.00037, 'loop': 0.00668, 'float': 0.00664, 'pin': 0.00428, 'member': 0.00011},
    'W-nothrow': {'expr': 0.0023, 'cf': 0.00942},
}
FAMILY_P = {
    'order': 0.00639, 'expr': 0.00371, 'temp': 0.00401, 'signed': 0.00399, 'cf': 0.01695,
    'nothrow': 0.0033, 'rettype': 0.00228, 'paramtype': 0.00434, 'loop': 0.00306, 'movn': 0.00252,
    'switch': 0.00042, 'inline': 0.00041, 'hi16': 0.00024, 'float': 0.01207, 'pin': 0.01101,
    'member': 0.00034,
}


@dataclass
class Move:
    family: str
    desc: str
    touched: frozenset              # function line indexes it changes (of its parent)
    lines: list = None              # body move: the new function lines
    files: dict = None              # declaration move: {rel: text}
    callee: str = None


def touched_lines(old, new):
    out = set()
    sm = difflib.SequenceMatcher(None, old, new, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != "equal":
            out.update(range(max(0, i1 - 1), min(len(old), max(i2, i1 + 1) + 1)))
    return frozenset(out)


def with_cyrax_globals(ctx, fn):
    """Run fn() with Cyrax's module globals set for this function: the
    registers worth pinning (from the target) and the header inlines."""
    saved = (list(cyrax.REGS), dict(cyrax.INLINE))
    cyrax.REGS[:] = ctx.target_regs
    cyrax.INLINE.clear()
    cyrax.INLINE.update(ctx.inlines)
    try:
        return fn()
    finally:
        cyrax.REGS[:] = saved[0]
        cyrax.INLINE.clear()
        cyrax.INLINE.update(saved[1])


def all_moves(ctx, st, families=None, decls=True, only=None, disable=None):
    """Every move from st: body rewrites (Cyrax's and ours) and declaration
    changes, deduped by result. only/disable select body move generators by
    name (for per-move held-out ablations)."""
    lines = st.fn_lines()
    out, seen = [], {"\n".join(lines)}

    def body():
        for fam, gen in BODY:
            if families and fam not in families:
                continue
            if only is not None and gen.__name__ not in only:
                continue
            if disable and gen.__name__ in disable:
                continue
            if gen.__name__ in NEW_MOVES and gen.__name__ not in ACTIVE_NEW:
                if not only or gen.__name__ not in only:
                    continue
            try:
                cands = gen(lines)
            except Exception:
                continue
            for new in cands:
                t = "\n".join(new)
                if t in seen:
                    continue
                seen.add(t)
                out.append(Move(fam, gen.__name__, touched_lines(lines, new), lines=new))

    with_cyrax_globals(ctx, body)
    if decls:
        for fam, desc, files, callee in decl_moves(ctx, st, Decls(ctx, st)):
            if families and fam not in families:
                continue
            call_lines = frozenset(i for i, ln in enumerate(lines) if re.search(rf"\b{re.escape(callee)}\s*\(", ln))
            out.append(Move(fam, desc, call_lines, files=files, callee=callee))
    return out


def apply(st, mv):
    if mv.lines is not None:
        pre, _, post = st.split()
        return st.child({st.main: pre + "\n".join(mv.lines) + post}, mv.desc, mv.family)
    return st.child(mv.files, mv.desc, mv.family)


REGNUM = {"v0": 2, "v1": 3, "a0": 4, "a1": 5, "a2": 6, "a3": 7, **{f"t{i}": 8 + i for i in range(8)},
          "t8": 24, "t9": 25, **{f"s{i}": 16 + i for i in range(8)}, "s8": 30, "fp": 30}


def target_regs(raw):
    """Registers a target listing uses that are worth pinning a local to
    (permute.game_regs on a -S or match.py listing)."""
    s = raw if isinstance(raw, str) else "\n".join(str(i) for i in raw)
    s = re.sub(r"\$(v[01]|a[0-3]|t[0-9]|s[0-8]|fp)\b", lambda m: f"${REGNUM[m.group(1)]}", s)
    gp = {int(n) for n in re.findall(r"\$(1[6-9]|2[0-3])\b", s)} | {16 + int(n) for n in re.findall(r"\$s([0-7])\b", s)}
    fp = sorted({int(n) for n in re.findall(r"\$f(\d+)\b", s) if 20 <= int(n) <= 30})
    temps = collections.Counter(int(n) for n in re.findall(r"\$(\d+)\b", s) if 2 <= int(n) <= 15 or int(n) in (24, 25))
    top = [n for n, _ in temps.most_common(6)]
    ftemps = collections.Counter(int(n) for n in re.findall(r"\$f(\d+)\b", s) if int(n) < 20)
    ftop = sorted(n for n, _ in ftemps.most_common(4))
    return ([f"${n}" for n in sorted(gp)] + [f"${n}" for n in sorted(top)] + [f"$f{n}" for n in fp]
            + [f"$f{n}" for n in ftop])


def header_inlines(comp, name):
    """permute.header_inlines against comp's tree."""
    import match
    saved = match.ROOT
    match.ROOT = comp.root if hasattr(comp, "root") else match.ROOT
    try:
        return cyrax.header_inlines(name)
    except Exception:
        return {}
    finally:
        match.ROOT = saved


def move_stat(name, fn, mv, parent_score, r, parent, depth, compiles):
    """One JSONL row per evaluated move for fitting the family/ shape ranker."""
    shapes = [f.sid for f in parent.get("found", [])]
    return {
        "name": name, "fn": fn, "family": mv.family, "move": mv.desc,
        "parent": parent_score, "score": r.score[0] if r is not None else None,
        "delta": (r.score[0] - parent_score) if r is not None else None,
        "improved": bool(r is not None and r.score[0] < parent_score),
        "compiled": r is not None,
        "exact": bool(r is not None and r.score[0] == 0),
        "shape": shapes[0] if shapes else "", "shapes": shapes,
        "depth": depth, "compiles": compiles,
    }


class Search:
    """Best-first over states: a state's moves are queued with the state's
    edits, minus the move's bonus (how much the shapes of its difference
    point at the move's family, and whether it touches a source line the
    differing instructions come from), plus a cost per move made since the
    last improvement. Moves that keep the score (or lose a little) are
    expanded too, up to `slack` moves deep: a fix of two changes that only
    help together is found that way."""

    def __init__(self, ctx, target, *, budget=600, minutes=None, jobs=4, guide=True, locality=True,
                 decls=True, slack=2, worse=3, root_share=4, log=None, stats=None, stop_stale=None,
                 only_moves=None, disable_moves=None, staged=True, ranker=None):
        self.ctx, self.target = ctx, target
        self.stats_path = stats if stats is not None else os.environ.get("ROR_MOVE_STATS")
        self.ranker = (ranker or os.environ.get("ROR_RANKER") or "affinity").lower()
        self.stop_stale = stop_stale
        self.since_gain = 0
        self.only_moves = only_moves
        self.disable_moves = disable_moves
        self.staged = staged
        self.budget, self.minutes, self.jobs = budget, minutes, jobs
        self.guide, self.locality, self.decls = guide, locality, decls
        self.slack, self.worse = slack, worse
        self.log = log or (lambda *a: None)
        self.seen_asm = set()
        self.seen_src = set()
        self.compiles = 0
        self.heap = []
        self.counter = 0
        self.best = None
        self.trace = []
        self.reserve = []
        # every root_share-th compile is a single move on the start, in
        # priority order: an early gain must not hide the start's other moves
        # (greedy lock-in; Cyrax's restarts found two such fixes)
        self.root_share = root_share
        self.root_heap = []
        self.picks = 0

    def weights(self, res):
        w = dict(PRIOR)
        if not self.guide or res is None or res.game is None:
            return w, []
        found = self.target.analyse(res)
        if self.ranker == "learned" and found:
            acc = {}
            for f in found:
                row = LEARNED.get(f.sid, {})
                wt = min(f.score, 4.0) / 3.0
                for fam, p in FAMILY_P.items():
                    acc[fam] = acc.get(fam, 0.0) + wt * row.get(fam, p)
            if acc:
                top = max(acc.values()) or 1.0
                return {k: v / top for k, v in acc.items()}, found
        for f in found:
            for fam, a in AFFINITY.get(f.sid, {}).items():
                w[fam] = w.get(fam, 0) + min(f.score, 4.0) * a / 3.0
        top = max(w.values())
        return {k: v / top for k, v in w.items()}, found

    def hot_lines(self, st, res):
        """Function line indexes whose code differs, from a -g compile."""
        if not (self.guide and self.locality) or not res or not res.hot:
            return frozenset()
        if not getattr(self.target, "line_maps", True):
            return frozenset()
        files = render(self.ctx, st)
        lm = self.target.lines_of(files)
        self.compiles += 1
        if not lm:
            return frozenset()
        eff_lines = set(lm[i] for i in res.hot if i < len(lm) and lm[i] is not None)
        # __LINE__ of each function line, as rendered
        text = files[self.ctx.main]
        eff = effective_lines(text)
        pre = st.split()[0]
        first = pre.count("\n")
        # rendered function lines (with #line) back to state lines
        rendered = text.split("\n")
        idx, out = 0, set()
        for k, ln in enumerate(st.fn_lines()):
            # walk the rendered text to the line with this text
            while first + idx < len(rendered) and rendered[first + idx].replace(BEGIN, "").replace(END, "") != ln.replace(BEGIN, "").replace(END, ""):
                idx += 1
            if first + idx >= len(rendered):
                break
            if eff[first + idx] in eff_lines:
                out.add(k)
            idx += 1
        return frozenset(out)

    def ranked_moves(self, st, res, depth, hot):
        """[(priority, bonus, move)] for st, best first, and the shapes found."""
        w, found = self.weights(res)
        moves = all_moves(self.ctx, st, decls=self.decls, only=self.only_moves, disable=self.disable_moves)
        per_family = collections.Counter()
        scored = []
        for mv in moves:
            bonus = 2.0 * w.get(mv.family, 0.3)
            if hot and mv.touched & hot:
                bonus += 1.0
            if self.staged and mv.desc in NEW_MOVES:
                bonus -= 0.6                 # base moves first; new moves only with spare budget
            scored.append((bonus, mv))
        scored.sort(key=lambda x: -x[0])
        out = []
        for bonus, mv in scored:
            per_family[mv.family] += 1
            prio = res.score[0] + 1.0 * depth - bonus + 0.08 * per_family[mv.family]
            out.append((prio, bonus, mv))
        return out, found

    def push_moves(self, node):
        st, res, depth = node["st"], node["res"], node["depth"]
        scored, found = self.ranked_moves(st, res, depth, node.get("hot", frozenset()))
        node["found"] = found
        for prio, _, mv in scored:
            self.counter += 1
            heapq.heappush(self.heap, (prio, self.counter, node["id"], mv))
            if node["id"] == 0 and self.root_share:
                heapq.heappush(self.root_heap, (prio, self.counter, 0, mv))

    def run(self, start):
        t0 = time.time()
        deadline = t0 + self.minutes * 60 if self.minutes else None
        st = self.ctx.clean(start)
        res = self.target.evaluate(render(self.ctx, st))
        self.compiles += 1
        if res is None:
            raise SystemExit("the starting version does not compile")
        self.seen_asm.add(res.key)
        self.seen_src.add(st.key())
        nodes = {}
        root = {"id": 0, "st": st, "res": res, "depth": 0}
        root["hot"] = self.hot_lines(st, res) if res.score[0] else frozenset()
        nodes[0] = root
        self.best = root
        self.start_score = res.score
        self.log(f"start: {res.score[0]} edits")
        if res.score[0] == 0:
            return self.finish(t0)
        self.push_moves(root)
        pool = concurrent.futures.ThreadPoolExecutor(self.jobs)
        stats_f = None
        if self.stats_path:
            Path(self.stats_path).parent.mkdir(parents=True, exist_ok=True)
            stats_f = open(self.stats_path, "a", encoding="utf8")
        try:
            while (self.heap or self.root_heap) and self.compiles < self.budget and self.best["res"].score[0] > 0:
                if deadline and time.time() > deadline:
                    break
                batch = []
                while (self.heap or self.root_heap) and len(batch) < self.jobs:
                    self.picks += 1
                    use_root = self.root_heap and (not self.heap or (self.root_share and self.best["id"] != 0
                                                                     and self.picks % self.root_share == 0))
                    prio, _, pid, mv = heapq.heappop(self.root_heap if use_root else self.heap)
                    child = apply(nodes[pid]["st"], mv)
                    k = child.key()
                    if k in self.seen_src:
                        continue
                    self.seen_src.add(k)
                    batch.append((pid, mv, child))
                if not batch:
                    break
                results = list(pool.map(lambda b: self.target.evaluate(render(self.ctx, b[2])), batch))
                self.compiles += len(batch)
                self.since_gain += len(batch)
                for (pid, mv, child), r in zip(batch, results):
                    parent = nodes[pid]
                    if stats_f is not None:
                        parent_score = parent["res"].score[0]
                        try:
                            stats_f.write(json.dumps(move_stat(
                                self.ctx.name, self.ctx.fn, mv, parent_score, r, parent,
                                len(child.moves), self.compiles)) + "\n")
                        except Exception:
                            pass
                    if r is None or r.key in self.seen_asm:
                        continue
                    self.seen_asm.add(r.key)
                    d = r.score[0] - parent["res"].score[0]
                    improved = r.score < self.best["res"].score
                    node = {"id": len(nodes), "st": child, "res": r,
                            "depth": 0 if d < 0 else parent["depth"] + 1, "parent": pid}
                    nodes[node["id"]] = node
                    if improved:
                        self.best = node
                        self.since_gain = 0
                        self.trace.append((self.compiles, round(time.time() - t0, 1), r.score[0], child.moves))
                        self.log(f"{self.compiles:5} compiles  {r.score[0]} edits  via {' + '.join(child.moves)}")
                        if r.score[0] == 0:
                            break
                        node["hot"] = self.hot_lines(child, r)
                    else:
                        node["hot"] = parent.get("hot", frozenset()) if mv.lines is None else \
                            frozenset(i for i in parent.get("hot", ()) if i < len(child.fn_lines()))
                    if (d <= 0 and node["depth"] <= self.slack or 0 < d <= self.worse and node["depth"] <= 1) \
                            and len(child.moves) <= 6:
                        self.push_moves(node)
                    else:
                        self.reserve.append(node)
                if not self.heap and self.reserve:
                    # nothing queued: open the closest nodes left aside
                    self.reserve.sort(key=lambda n: (n["res"].score[0], n["depth"]))
                    for n in self.reserve[:4]:
                        self.push_moves(n)
                    del self.reserve[:4]
                # keep the queue bounded
                if len(self.heap) > 200000:
                    self.heap = heapq.nsmallest(100000, self.heap)
                    heapq.heapify(self.heap)
                if self.stop_stale and self.since_gain >= self.stop_stale:
                    break
        finally:
            pool.shutdown(wait=False, cancel_futures=True)
            if stats_f is not None:
                stats_f.close()
        return self.finish(t0)

    def finish(self, t0):
        b = self.best
        return {"score": b["res"].score[0], "start": self.start_score[0], "compiles": self.compiles,
                "seconds": round(time.time() - t0, 1), "moves": list(b["st"].moves),
                "families": list(b["st"].families), "trace": self.trace, "state": b["st"]}


class AnnealSearch(Search):
    """Simulated annealing over Triborg states: each step proposes moves from
    the current state (weighted by the same shapes/line priorities as the
    greedy search) and accepts a worse one with exp(-delta/T), T cooling from
    temp[0] to temp[1] over the compile budget; keeps the best state seen."""

    def __init__(self, ctx, target, *, temp=(1.0, 0.05), seed=0, **kw):
        super().__init__(ctx, target, **kw)
        self.temp = temp
        self.random = random.Random(seed)

    def run(self, start):
        t0 = time.time()
        deadline = t0 + self.minutes * 60 if self.minutes else None
        st = self.ctx.clean(start)
        res = self.target.evaluate(render(self.ctx, st))
        self.compiles += 1
        if res is None:
            raise SystemExit("the starting version does not compile")
        self.seen_asm.add(res.key)
        self.seen_src.add(st.key())
        root = {"id": 0, "st": st, "res": res, "depth": 0}
        root["hot"] = self.hot_lines(st, res) if res.score[0] else frozenset()
        self.best = root
        self.start_score = res.score
        self.log(f"start: {res.score[0]} edits")
        if res.score[0] == 0:
            return self.finish(t0)
        cur, nodes = root, {0: root}
        stats_f = None
        if self.stats_path:
            Path(self.stats_path).parent.mkdir(parents=True, exist_ok=True)
            stats_f = open(self.stats_path, "a", encoding="utf8")
        pool = concurrent.futures.ThreadPoolExecutor(self.jobs)
        try:
            while self.compiles < self.budget and self.best["res"].score[0] > 0:
                if deadline and time.time() > deadline:
                    break
                frac = min(1.0, max(0.0, self.compiles / max(1, self.budget)))
                hi, lo = self.temp
                T = hi * ((lo / hi) ** frac) if hi > 0 else lo
                scored, found = self.ranked_moves(cur["st"], cur["res"], cur["depth"], cur.get("hot", frozenset()))
                cur["found"] = found
                if not scored:
                    break
                base = scored[0][0]
                sel = max(T, 0.05)
                weights = [math.exp(-(p - base) / sel) for p, _, _ in scored]
                keys = [math.log(max(self.random.random(), 1e-12)) / max(w, 1e-12)
                        for w in weights]
                order = sorted(range(len(scored)), key=lambda i: -keys[i])
                batch = []
                for i in order:
                    mv = scored[i][2]
                    child = apply(cur["st"], mv)
                    k = child.key()
                    if k in self.seen_src:
                        continue
                    self.seen_src.add(k)
                    batch.append((mv, child))
                    if len(batch) >= self.jobs:
                        break
                if not batch:
                    break
                results = list(pool.map(lambda b: self.target.evaluate(render(self.ctx, b[1])), batch))
                self.compiles += len(batch)
                self.since_gain += len(batch)
                fresh = []
                for (mv, child), r in zip(batch, results):
                    if stats_f is not None:
                        try:
                            stats_f.write(json.dumps(move_stat(
                                self.ctx.name, self.ctx.fn, mv, cur["res"].score[0], r, cur,
                                len(child.moves), self.compiles)) + "\n")
                        except Exception:
                            pass
                    if r is None or r.key in self.seen_asm:
                        continue
                    self.seen_asm.add(r.key)
                    fresh.append((mv, child, r))
                if not fresh:
                    if self.stop_stale and self.since_gain >= self.stop_stale:
                        break
                    continue
                mv, child, r = min(fresh, key=lambda x: x[2].score)
                d = r.score[0] - cur["res"].score[0]
                accept = d <= 0 or (T > 1e-9 and self.random.random() < math.exp(-d / T))
                if accept:
                    improved = r.score < self.best["res"].score
                    node = {"id": len(nodes), "st": child, "res": r,
                            "depth": 0 if d < 0 else cur["depth"] + 1, "parent": cur["id"]}
                    nodes[node["id"]] = node
                    if improved:
                        self.best = node
                        self.since_gain = 0
                        self.trace.append((self.compiles, round(time.time() - t0, 1), r.score[0], child.moves))
                        self.log(f"{self.compiles:5} compiles  {r.score[0]} edits  via {' + '.join(child.moves)}")
                        if r.score[0] == 0:
                            break
                        node["hot"] = self.hot_lines(child, r)
                    else:
                        node["hot"] = cur.get("hot", frozenset()) if mv.lines is None else \
                            frozenset(i for i in cur.get("hot", ()) if i < len(child.fn_lines()))
                    cur = node
                if self.stop_stale and self.since_gain >= self.stop_stale:
                    break
        finally:
            pool.shutdown(wait=False, cancel_futures=True)
            if stats_f is not None:
                stats_f.close()
        return self.finish(t0)


class CyraxSearch:
    """tools/permute.py's policy in this harness (for the comparison): every
    single rewrite of the start in random order, then random chains of 1-3
    rewrites from the current version, kept when not worse, back to the best
    after 300 tries without a gain. Its throw() marks toggle prototypes in
    the .cpp only, as Cyrax does. Same compiles, same scoring."""

    def __init__(self, ctx, target, *, budget=600, minutes=None, jobs=4, seed=0, log=None):
        self.ctx, self.target = ctx, target
        self.budget, self.minutes, self.jobs = budget, minutes, jobs
        self.rng = __import__("random").Random(seed)
        self.log = log or (lambda *a: None)
        self.trace = []

    def run(self, start):
        t0 = time.time()
        deadline = t0 + self.minutes * 60 if self.minutes else None
        st = self.ctx.clean(start)
        pre, func, post = st.split()
        text = pre.replace(BEGIN, "")
        protos = set(re.findall(rf"^[A-Za-z_][^;{{}}\n]*?\b([A-Za-z_]\w*)\s*{PARAMS}[^;{{}}\n]*;", text, re.M))
        defined = set(re.findall(rf"^[A-Za-z_][^;{{}}\n]*?\b([A-Za-z_]\w*)\s*{PARAMS}\s*(?:const\s*)?\n?\{{", text, re.M))
        toggle = protos - defined - {self.ctx.fn}
        seen = set()
        compiles = 0

        def fresh(lines):
            h = hashlib.sha1("\n".join(lines).encode()).digest()
            if h in seen:
                return False
            seen.add(h)
            return True

        def evaluate(lines):
            s2 = State({st.main: pre + "\n".join(lines) + post}, st.main)
            return self.target.evaluate(render(self.ctx, s2, mark_lines=cyrax.toggled))

        saved = set(cyrax.TOGGLE)
        cyrax.TOGGLE.clear()
        cyrax.TOGGLE.update(toggle)
        try:
            base = func.split("\n")
            fresh(base)
            r = evaluate(base)
            compiles += 1
            if r is None:
                raise SystemExit("the starting version does not compile")
            start_score = r.score[0]
            best, best_score = base, r.score[0]
            cur, cur_score = base, best_score
            if best_score == 0:
                return self._done(start_score, best_score, compiles, t0, [])
            queue = with_cyrax_globals(self.ctx, lambda: [(c, (m.__name__,)) for m in cyrax.MUTATIONS
                                                         for c in m(base) if fresh(c)])
            self.rng.shuffle(queue)
            since = 0

            def next_variant():
                if queue:
                    return queue.pop()
                for _ in range(50):
                    lines, names = list(cur), []
                    for _ in range(self.rng.choice((1, 1, 2, 3))):
                        mut = self.rng.choice(cyrax.MUTATIONS)
                        cands = with_cyrax_globals(self.ctx, lambda: mut(lines))
                        if cands:
                            lines = self.rng.choice(cands)
                            names.append(mut.__name__)
                    if names and fresh(lines):
                        return lines, tuple(names)
                return None

            moves = []
            with concurrent.futures.ThreadPoolExecutor(self.jobs) as pool:
                while compiles < self.budget and best_score > 0:
                    if deadline and time.time() > deadline:
                        break
                    batch = [v for v in (next_variant() for _ in range(self.jobs)) if v is not None]
                    if not batch:
                        break
                    results = list(pool.map(lambda b: evaluate(b[0]), batch))
                    compiles += len(batch)
                    since += len(batch)
                    for (lines, names), res in zip(batch, results):
                        if res is None:
                            continue
                        s = res.score[0]
                        if s <= cur_score:
                            cur, cur_score = lines, s
                        if s < best_score:
                            best, best_score, since = lines, s, 0
                            moves = list(names)
                            self.trace.append((compiles, round(time.time() - t0, 1), s, tuple(names)))
                            self.log(f"{compiles:5} compiles  {s} edits  via {'+'.join(names)}")
                    if since >= 300:
                        cur, cur_score, since = best, best_score, 0
            return self._done(start_score, best_score, compiles, t0, moves)
        finally:
            cyrax.TOGGLE.clear()
            cyrax.TOGGLE.update(saved)

    def _done(self, start, score, compiles, t0, moves):
        return {"score": score, "start": start, "compiles": compiles, "seconds": round(time.time() - t0, 1),
                "moves": moves, "trace": self.trace}


def patch_text(ctx, start, st):
    """A unified diff from the start to st: the function (with its #line
    lines put back) and every declaration or header that changed."""
    out = []
    a_files = render(ctx, ctx.clean(start))
    b_files = render(ctx, st)
    for rel in sorted(set(b_files)):
        a = a_files.get(rel, ctx.comp.read(rel))
        b = b_files[rel]
        if a != b:
            out += difflib.unified_diff(a.splitlines(True), b.splitlines(True), f"a/{rel}", f"b/{rel}")
    return "".join(out)


def expression_type(expr, declarations):
    """Infer types only where the expression or existing declarations say
    what they are. Ambiguous member names and overloads are left alone."""
    simple_type = r"(?:const\s+)?(?:(?:unsigned|signed)\s+)?(?:long\s+long|[A-Za-z_]\w*)(?:\s*\*+)?"
    expr = expr.strip()
    if re.fullmatch(r"-?(?:0x[\da-fA-F]+|\d+)", expr):
        return "int"
    if re.fullmatch(r"-?\d+\.\d+f", expr):
        return "float"
    if re.search(r"==|!=|<=|>=|&&|\|\|", expr):
        return "bool"
    member = re.fullmatch(r"\w+(?:->|\.)(\w+)", expr)
    call = re.fullmatch(r"(\w+)\s*\(.*\)", expr)
    name = member.group(1) if member else call.group(1) if call else expr
    if re.fullmatch(r"\w+", name):
        suffix = r"\s*\(" if call else r"\s*(?=[=,;)])"
        types = {m.group(1).strip() for m in re.finditer(r"\b(" + simple_type + r")(?:\s+|(?<=\*))" + re.escape(name) + suffix, declarations)
                 if m.group(1) not in ("return", "goto", "else", "case", "sizeof")}
        return next(iter(types)) if len(types) == 1 else None
    arithmetic = re.fullmatch(r"(\w+)\s*([+*/%&|^\-])\s*(\w+)", expr)
    if arithmetic:
        left, op, right = arithmetic.groups()
        a, b = expression_type(left, declarations), expression_type(right, declarations)
        if a in ("int", "short", "unsigned short", "char", "unsigned char", "signed char", "bool") and b in ("int", "short", "unsigned short", "char", "unsigned char", "signed char", "bool"):
            return "int"
        if a == b and a in ("unsigned int", "float", "double", "long", "long long"):
            return a
        if op in ("+", "-") and a and a.endswith("*") and b == "int":
            return a
    return None


def cleanup_winner(text, original, verify, headers=()):
    """Try removing search scaffolding from a winning source. Keep each
    change only if the compiler still gives the winning score. Existing
    source lines and intentional assertion line numbers are preserved."""
    import ctext
    from regalloc_triage import NM
    # Keep unrelated guarded drafts byte-for-byte, but treat the promoted
    # draft's scaffolding as new code even if it existed under its guard.
    hidden = {}
    def hide(m):
        key = f"// @shape_cleanup_guard_{len(hidden)}@\n"
        hidden[key] = m.group()
        return key
    text = NM.sub(hide, text)
    original = NM.sub("", original)

    def restore(value):
        for key, block in hidden.items():
            value = value.replace(key, block)
        return value

    def attempt(candidate):
        nonlocal text
        if candidate != text and verify(restore(candidate)):
            text = candidate

    # Only declarations and directives introduced by the splice/search.
    old_lines = set(original.splitlines())
    alias = re.compile(r'^\s*extern\b.*?\b(\w+)\s*(?:\([^;]*\))?\s*asm\("(\w+)"\)\s*;\s*$')
    for line in text.splitlines():
        if line in old_lines:
            continue
        if re.fullmatch(r"\s*#line \d+\s*", line) or re.match(r"\s*#define M2C_FIELD\b", line):
            attempt(text.replace(line + "\n", "", 1))
        m = alias.match(line)
        if m and m.group(1) != m.group(2):
            candidate = text.replace(line + "\n", "", 1)
            # If a real declaration already exists, use it. Otherwise the
            # compiler will reject the change and the rules gate flags it.
            attempt(ctext.code_sub(rf"\b{re.escape(m.group(1))}\b", m.group(2), candidate))
            if line in text and "(...)" not in line:
                decl = re.sub(r'\s*asm\("\w+"\)', '', line)
                attempt(ctext.code_sub(rf"\b{re.escape(m.group(1))}\b", m.group(2), text.replace(line, decl, 1)))

    # Resolve simple typeof expressions from a declared operand, literal or
    # comparison. Complex types remain for a human if the type is unknown.
    declarations = "\n".join((text, *headers))
    for m in list(re.finditer(r"__typeof__\(((?:[^()]|\([^()]*\))+)\)\s*(\*?\s*perm_\w+)", text)):
        expr = m.group(1).strip()
        if m.group(0) in original:
            continue
        typ = expression_type(expr, declarations)
        if typ:
            attempt(text.replace(m.group(0), typ + " " + m.group(2), 1))

    names = {"ret": "done", "t": "test", "g": "globalPtr", "c": "condition",
             "k": "constant", "f": "factor", "e": "argument", "a": "value"}
    for var in sorted(set(re.findall(r"\bperm_\w+\b", text))):
        if re.search(rf"\b{var}\b", original):
            continue
        m = re.fullmatch(r"perm_([a-z]+)(\d*)", var)
        if not m or m.group(1) not in names:
            continue
        name = names[m.group(1)] + m.group(2)
        if m.group(1) == "t" and m.group(2):
            name = "value" + m.group(2)
        while re.search(rf"\b{name}\b", text):
            name += "_"
        attempt(ctext.code_sub(rf"\b{var}\b", name, text))
    return restore(text)


# =================================================================== main

def game_starts(target, name, fn):
    """[(main file marked, where it came from)]: work.py's best and scratch
    versions of the function (assembled as work.py does) and the
    NON_MATCHING attempt in src/, the ones that exist."""
    work = target.work
    out = []
    best = work.BEST / name / f"{fn}.cpp"
    scratch = work.WORK / name / f"{fn}.cpp"
    valid = True
    try:
        valid = work.cache_valid(name, fn)
    except Exception:
        valid = True
    for path, skip in ((best, True), (scratch, False)):
        if not valid or not path.exists():
            continue
        tmp = work.WORK / name / f"{fn}.sp_start.cpp"
        text = path.read_text(encoding="utf8")
        tmp.write_text(text.split("\n", 1)[1] if skip else text, encoding="utf8", newline="\n")
        try:
            marked = mark_defined(work.assemble(name, fn, tmp), fn)
        except SystemExit:
            marked = None
        finally:
            tmp.unlink(missing_ok=True)
        if marked:
            out.append((marked, str(path.relative_to(work.ROOT))))
    marked = splice_attempt(target.read(f"src/{name}.cpp"), name, fn)
    if marked:
        out.append((marked, f"src/{name}.cpp (NON_MATCHING attempt)"))
    return out


def pick_start(target, cands, name, fn, regs, log):
    """The candidate closest to the game, compiled (work.py's best file can be
    older than the attempt in src/, or no longer compile), or (None, None)."""
    if len(cands) <= 1:
        return cands[0] if cands else (None, None)
    main_rel = f"src/{name}.cpp"
    best = None
    for marked, origin in cands:
        st = State({main_rel: marked}, main_rel)
        c = Ctx(target, name, fn, st, regs)
        res = target.evaluate(render(c, c.clean(st)))
        log(f"  start candidate {origin}: {'does not compile' if res is None else f'{res.score[0]} edits'}")
        if res is not None and (best is None or res.score < best[0]):
            best = (res.score, marked, origin)
    return (best[1], best[2]) if best else cands[0]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name")
    ap.add_argument("function")
    ap.add_argument("--minutes", type=float, default=10)
    ap.add_argument("--budget", type=int, default=100000, help="compiles at most")
    ap.add_argument("--jobs", type=int, default=4, help="compiles at once")
    ap.add_argument("--backend", choices=["game", "local"], default="game")
    ap.add_argument("--root", help="local: the tree to search in (src/, include/)")
    ap.add_argument("--target-root", help="local: the tree whose build of the function is the target")
    ap.add_argument("--no-guide", action="store_true", help="no shapes or line guidance (moves by family prior)")
    ap.add_argument("--no-decls", action="store_true", help="no declaration or header moves")
    ap.add_argument("--json", help="append a one-line summary here")
    ap.add_argument("--move-stats", help="append one JSONL line per evaluated move here")
    ap.add_argument("--stop-stale", type=int, default=None, help="stop after this many compiles without a new best")
    ap.add_argument("--only-moves", help="comma list of body move generators to allow (held-out ablation)")
    ap.add_argument("--disable-moves", help="comma list of body move generators to skip")
    ap.add_argument("--no-staged", dest="staged", action="store_false", default=True,
                    help="do not deprioritise the new move batch behind the base moves")
    ap.add_argument("--anneal", action="store_true",
                    help="simulated annealing search (accept worse moves with a cooling temperature) instead of greedy best-first")
    ap.add_argument("--anneal-temp", default="1.0,0.05",
                    help="annealing start,end temperature in edits (default 1.0,0.05)")
    ap.add_argument("--seed", type=int, default=0, help="annealing random seed")
    ap.add_argument("--ranker", choices=("affinity", "learned"),
                    help="family ordering: hand AFFINITY or learned move-stats table (default: env ROR_RANKER or affinity)")
    a = ap.parse_args()
    name = a.name.removeprefix("src/").removesuffix(".cpp")
    fn = a.function
    log = lambda m: print(m, flush=True)               # noqa: E731
    comp = None
    if a.backend == "local":
        if not (a.root and a.target_root):
            sys.exit("--backend local needs --root and --target-root")
        comp = LocalCompiler(a.root, a.jobs)
        tcomp = LocalCompiler(a.target_root, 1)
        try:
            s, err = tcomp.compile(name, {})
        finally:
            tcomp.close()
        if s is None:
            sys.exit(f"the target tree does not compile:\n{err[-2000:]}")
        target = LocalTarget(comp, name, fn, s)
        main_rel = f"src/{name}.cpp"
        text = comp.read(main_rel)
        marked = splice_attempt(text, name, fn) or mark_defined(text, fn)
        origin = main_rel
        regs = target_regs(target.raw)
        out_dir = Path(a.root) / "build" / "shape_perm" / name
    else:
        import match
        if not match.server_up():
            sys.exit("start the compile server first: tools/match.py --server start")
        target = GameTarget(name, fn, a.jobs)
        target.root = match.ROOT
        comp = None
        asm = target.match.ROOT / "asm" / "nonmatchings" / name / f"{fn}.s"
        regs = target_regs(asm.read_text(errors="replace")) if asm.exists() else []
        marked, origin = pick_start(target, game_starts(target, name, fn), name, fn, regs, log)
        out_dir = ROOT / "build" / "shape_perm" / name
    if not marked:
        sys.exit(f"no attempt of {fn} to start from (tools/work.py {name} {fn} makes one)")
    main_rel = f"src/{name}.cpp"
    start = State({main_rel: marked}, main_rel)
    tree = comp if comp is not None else target
    ctx = Ctx(tree, name, fn, start, regs)
    ctx.inlines = header_inlines(tree, name)
    log(f"{name} {fn}: from {origin}; {len(ctx.headers)} headers in reach")
    only = {x for x in a.only_moves.split(",") if x} if a.only_moves else None
    disable = {x for x in a.disable_moves.split(",") if x} if a.disable_moves else None
    common = dict(budget=a.budget, minutes=a.minutes, jobs=a.jobs,
                  guide=not a.no_guide, decls=not a.no_decls, log=log,
                  stats=a.move_stats or os.environ.get("ROR_MOVE_STATS"),
                  stop_stale=a.stop_stale, only_moves=only, disable_moves=disable, staged=a.staged,
                  ranker=a.ranker)
    if a.anneal:
        temp = tuple(float(x) for x in a.anneal_temp.split(","))
        srch = AnnealSearch(ctx, target, temp=temp, seed=a.seed, **common)
    else:
        srch = Search(ctx, target, **common)
    try:
        r = srch.run(start)
        st = r.pop("state")
        files = render(ctx, st)
        if r["score"] == 0:
            def verify(candidate):
                changed = {**files, main_rel: candidate}
                if a.backend == "game":
                    report = target._report(changed)
                    return (target.status(report) == "MATCH" and
                            any(line.startswith(("OK: object matches", "OK: whole object matches")) for line in report)) if report else False
                result = target.evaluate(changed)
                return result is not None and result.score[0] == 0
            header_texts = [files[h] if h in files else tree.read(h) for h in ctx.headers]
            files[main_rel] = cleanup_winner(files[main_rel], tree.read(main_rel), verify, header_texts)
    finally:
        if comp is not None:
            comp.close()
    out_dir.mkdir(parents=True, exist_ok=True)
    (out_dir / f"{fn}.shape.cpp").write_text(files[main_rel], encoding="utf8", newline="\n")
    # the patch is against the tree as it is: src/<name>.cpp (with its
    # INCLUDE_ASM or attempt) and the headers
    patch = []
    for rel in sorted(files):
        old = tree.read(rel)
        if old != files[rel]:
            patch += difflib.unified_diff(old.splitlines(True), files[rel].splitlines(True), f"a/{rel}", f"b/{rel}")
    (out_dir / f"{fn}.shape.patch").write_text("".join(patch), encoding="utf8", newline="\n")
    r.update(name=name, fn=fn, origin=origin, trace=[list(t[:3]) + [list(t[3])] for t in r["trace"]])
    (out_dir / f"{fn}.summary.json").write_text(json.dumps(r, indent=2) + "\n", encoding="utf8")
    if a.json:
        with open(a.json, "a", encoding="utf8") as f:
            f.write(json.dumps(r) + "\n")
    where = (out_dir / f"{fn}.shape.patch")
    print(f"{r['compiles']} compiles in {r['seconds'] / 60:.1f} min: {r['start']} -> {r['score']} edits"
          + (f" via {' + '.join(r['moves'])}" if r["moves"] else ""))
    if r["score"] == 0:
        if a.backend == "game":
            import permuter_merge as pm
            if pm.verify_sources(ROOT, name, fn, files):
                print(f"MATCH: {where} (verified in src; header includers still need checking)")
            else:
                print(f"score-zero candidate: {where} (real-source object verification failed)")
        else:
            print(f"reference score zero: {where}")
    elif r["score"] < r["start"]:
        print(f"closer: {where}")


if __name__ == "__main__":
    main()
