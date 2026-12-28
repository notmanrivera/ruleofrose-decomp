#!/usr/bin/env python3
"""Where a file can NOT be cut in two: g++ 2.96's nothrow test.

    tools/.venv/bin/python tools/tu_nothrow.py mag/maglifebwnctrl     # one file
    tools/.venv/bin/python tools/tu_nothrow.py --all --out build/tu_nothrow.tsv
    tools/.venv/bin/python tools/tu_nothrow.py --direct --root DIR --all   # ee-cc on the PATH

A call compiles differently when g++ knows the callee cannot throw (even
under -fno-exceptions): the block does not end at the call, so reorg fills
delay slots and picks branch-likely differently. g++ 2.96 knows it for a
callee declared throw() and for one DEFINED EARLIER IN THE SAME TRANSLATION
UNIT, whatever its body (checked 2026-12-15: a callee whose body calls an
unknown function still counts as nothrow; only the definition's position
matters). That is why some matched code needs a throw() on a callee from
another file (ASM_NOTHROW, maglifepcbtl's bwnCtrlNeedsTurn before task 23).

The test: for each top-level function body F of a file, a copy of the file is
compiled with F's definition moved to the end (a prototype stays in its
place), and every other function is compared with the normal compile,
relocated fields masked. A function G that changes calls F and relied on F
being defined before it: in matched code that is how the game was compiled,
so F and G were in one unit, or the original declared F throw() (some
callees in far files and libraries need that too, so a throw() in a header
is possible). Either way no cut can go between F and G in the current file.
No change says nothing.

Needs the toolchain, nothing from the game: compiles go through
tools/match.py's compile_file (docker, as the build), or with --direct
through ee-cc on the PATH. --root points at another tree whose src/ compiles
(tools/tu_bounds.py --stub DIR makes one without asm/: DIR). Writes
temporary copies under build/tu_nothrow/ (or DIR/src with --direct) and
removes them. Addresses come from build/SLUS_214.48.map when there is one.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))


def bodies(text):
    """Top-level function bodies: [(header start, '{' offset, '}' offset, header text)].

    A small C++ scanner: skips comments, strings, character literals and
    preprocessor lines; `extern "C" {` and `namespace x {` are transparent;
    any other block at the top level (class, struct, enum, initializer) is
    skipped whole. A block is a function body when its header ends with ')'
    or with ') const' / ') throw()' / a constructor's initializer list."""
    out = []
    i, n, depth, start = 0, len(text), 0, 0
    transparent = []          # depths of extern "C" / namespace blocks
    body_depth = None
    in_body = False
    while i < n:
        c = text[i]
        if c == "/" and text.startswith("//", i):
            i = text.find("\n", i)
            i = n if i < 0 else i
            continue
        if c == "/" and text.startswith("/*", i):
            i = text.find("*/", i + 2)
            i = n if i < 0 else i + 2
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "#" and (i == 0 or text[text.rfind("\n", 0, i) + 1:i].strip() == ""):
            while True:                                     # preprocessor line(s)
                j = text.find("\n", i)
                if j < 0:
                    i = n
                    break
                if text[j - 1] != "\\":
                    i = j + 1
                    break
                i = j + 1
            start = i
            continue
        if c == "{":
            if body_depth is None and depth == len(transparent):
                head = text[start:i].strip()
                if re.search(r'extern\s+"C"\s*$', head) or re.match(r"namespace\b", head.split("\n")[-1].strip()):
                    transparent.append(depth + 1)
                    start = i + 1
                elif re.search(r"\)\s*(const\s*)?(throw\s*\(\s*\)\s*)?$", head) or \
                        re.search(r"\)\s*:\s*[\w:]+\s*\(.*\)\s*$", head, re.S):
                    lead = len(text[start:i]) - len(text[start:i].lstrip())
                    out.append([start + lead, i, None, head])
                    body_depth = depth + 1
                    in_body = True
                else:
                    body_depth = depth + 1                  # class/struct/enum/initializer: skip
            depth += 1
        elif c == "}":
            depth -= 1
            if transparent and depth < transparent[-1]:
                transparent.pop()
            if body_depth is not None and depth < body_depth:
                body_depth = None
                if in_body:
                    out[-1][2] = i
                    in_body = False
            if body_depth is None:
                start = i + 1
        elif c == ";" and body_depth is None and depth == len(transparent):
            start = i + 1
        i += 1
    return out


def probe_candidates(text):
    """Bodies worth probing: not inline/template (those are expanded, so the
    probe would change their callers for the wrong reason)."""
    return [b for b in bodies(text) if b[2] is not None
            and not re.search(r"\b(inline|template)\b", b[3]) and "operator" not in b[3]]


def moved_late(text, body):
    """The source with one function defined at the very end instead of in
    place (a prototype stays in place for a free function), so g++ no longer
    knows the function's body when it compiles the functions after it: what
    a file boundary right after it would do. Line numbers of everything
    else are kept (the body is replaced by as many newlines)."""
    start, open_, close, head = body
    defn = text[start:close + 1]
    keep = "" if "::" in head.split("(")[0] else head + ";"
    gap = keep + "\n" * (defn.count("\n") - keep.count("\n"))
    return text[:start] + gap + text[close + 1:] + "\n#line 1 \"tu_nothrow_moved\"\n" + defn + "\n"


def compile_cmd(name, src, out):
    """configure.py's compile command (its CFLAGS when configure.py cannot
    be imported, e.g. without ninja_syntax)."""
    try:
        import configure
        return configure.compile_cmd(name, src, out)
    except ImportError:
        text = (ROOT / "tools/configure.py").read_text()
        comp = re.search(r'^COMPILER = "([^"]+)"', text, re.M).group(1)
        flags = re.search(r'^CFLAGS = "([^"]+)"', text, re.M).group(1)
        return f"ee-cc {comp} {flags} -c {src} -o {out}"


class Compiler:
    def __init__(self, direct, root):
        self.direct, self.root = direct, Path(root)

    def __call__(self, name, source_text, tag):
        """Object path for src/<name>.cpp replaced by source_text."""
        work = self.root / "build" / "tu_nothrow"
        work.mkdir(parents=True, exist_ok=True)
        if self.direct:
            src = self.root / "src" / (name + f".tu_nothrow_{tag}.cpp")
            src.write_text(source_text, encoding="utf8", newline="\n")
            out = work / f"{name.replace('/', '_')}.{tag}.o"
            try:
                cmd = compile_cmd(name, os.path.relpath(src, self.root / "src"), str(out))
                r = subprocess.run(cmd, shell=True, cwd=self.root / "src", capture_output=True, text=True)
            finally:
                src.unlink()
            if r.returncode:
                raise RuntimeError(r.stderr[-600:])
            return out
        import match
        fd, path = tempfile.mkstemp(suffix=".cpp", prefix=f"{name.replace('/', '_')}_{tag}_",
                                    dir=work)
        with os.fdopen(fd, "w", encoding="utf8", newline="\n") as f:
            f.write(source_text)
        try:
            out, _ = match.compile_file(name, source=path, sync=False)
        finally:
            os.unlink(path)
        return out


def functions(obj):
    """{symbol: (masked code, relocation kinds and targets)} for an object."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    out, order = {}, []
    with open(obj, "rb") as fh:
        e = ELFFile(fh)
        ti = e.get_section_index(".text")
        text = bytearray(e.get_section(ti).data())
        st = e.get_section_by_name(".symtab")
        rels = []
        for s in e.iter_sections():
            if isinstance(s, RelocationSection) and s["sh_info"] == ti:
                for r in s.iter_relocations():
                    sym = st.get_symbol(r["r_info_sym"])
                    rels.append((r["r_offset"], r["r_info_type"], sym.name))
        for o, t, _ in rels:
            mask = {2: 0, 4: ~0x3FFFFFF, 5: ~0xFFFF, 6: ~0xFFFF}.get(t, ~0)
            w = int.from_bytes(text[o:o + 4], "little") & mask & 0xFFFFFFFF
            text[o:o + 4] = w.to_bytes(4, "little")
        for s in st.iter_symbols():
            if s["st_info"]["type"] == "STT_FUNC" and s["st_shndx"] == ti and s["st_size"]:
                a, n = s["st_value"], s["st_size"]
                sig = tuple(sorted((o - a, t, nm) for o, t, nm in rels if a <= o < a + n))
                out[s.name] = (bytes(text[a:a + n]), sig)
                order.append((a, s.name))
    return out, [nm for _, nm in sorted(order)]


def probe_file(name, compile_, jobs):
    """[(callee, caller)] pairs: caller is defined after callee in the
    object and changes when callee may throw."""
    src = (compile_.root / "src" / f"{name}.cpp").read_text(encoding="utf8", errors="replace")
    base, order = functions(compile_(name, src, "base"))
    pos = {nm: k for k, nm in enumerate(order)}
    cands = probe_candidates(src)

    def one(k):
        try:
            obj = compile_(name, moved_late(src, cands[k]), f"p{k}")
        except RuntimeError:
            return None, []
        new, new_order = functions(obj)
        obj.unlink(missing_ok=True)
        # The moved function is the one now last that was not last before.
        probed = new_order[-1] if new_order and new_order[-1] != order[-1] else None
        if probed is None or probed not in pos:
            return None, []
        changed = [nm for nm, (b, sig) in new.items()
                   if nm != probed and nm in base and
                   (b != base[nm][0] or [x[:2] for x in sig] != [x[:2] for x in base[nm][1]])]
        return probed, changed

    with ThreadPoolExecutor(jobs) as ex:
        res = list(ex.map(one, range(len(cands))))
    pairs, skipped = [], 0
    for callee, changed in res:
        if callee is None:
            skipped += 1
            continue
        for caller in changed:
            pairs.append((callee, caller, pos.get(callee, -1) < pos.get(caller, -1)))
    return pairs, len(cands), skipped


def addresses():
    """symbol -> address from the build's map (empty if there is none)."""
    try:
        import split_files
        return split_files.load_map()
    except (OSError, SystemExit):
        return {}


def addr_of(sym, names):
    if sym in names:
        return names[sym]
    m = re.search(r"([0-9A-F]{8})", sym)
    return int(m.group(1), 16) if m else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="file names as in config/splits.tsv (mag/maglifebwnctrl)")
    ap.add_argument("--all", action="store_true", help="every game .cpp under src/ (not port/, mw/)")
    ap.add_argument("--direct", action="store_true", help="compile with ee-cc on the PATH, not docker")
    ap.add_argument("--root", default=str(ROOT), help="tree to compile (default: this repo)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 4)
    ap.add_argument("--out", help="write the pairs as TSV here")
    a = ap.parse_args()
    root = Path(a.root)
    files = a.files
    if a.all:
        files = sorted(p.relative_to(root / "src").with_suffix("").as_posix()
                       for p in (root / "src").glob("**/*.cpp")
                       if p.relative_to(root / "src").parts[0] not in ("port", "mw")
                       and ".tu_nothrow_" not in p.name)
    if not files:
        ap.error("name a file or use --all")
    comp = Compiler(a.direct, root)
    names = addresses()
    rows, total, skipped = [], 0, 0
    for name in files:
        try:
            pairs, n, s = probe_file(name, comp, a.jobs)
        except RuntimeError as e:
            print(f"{name}: does not compile: {str(e)[-200:]}", file=sys.stderr)
            continue
        total += n
        skipped += s
        for callee, caller, forward in pairs:
            rows.append((name, callee, caller, forward))
        print(f"{name}: {n} bodies probed, {s} skipped, {len(pairs)} nothrow dependencies", file=sys.stderr)
    out = open(a.out, "w") if a.out else sys.stdout
    out.write("file\tcallee\tcallee_addr\tcaller\tcaller_addr\tmeaning\n")
    for name, callee, caller, forward in rows:
        ca, cr = addr_of(callee, names), addr_of(caller, names)
        meaning = ("no file boundary in (callee, caller]" if forward else
                   "caller before callee: unexpected, check by hand")
        out.write(f"{name}\t{callee}\t{'' if ca is None else f'{ca:08X}'}\t{caller}\t"
                  f"{'' if cr is None else f'{cr:08X}'}\t{meaning}\n")
    print(f"{len(files)} files, {total} bodies probed, {skipped} skipped, {len(rows)} dependencies",
          file=sys.stderr)


if __name__ == "__main__":
    main()
