#!/usr/bin/env python3
"""Compile one source file and compare it with the original, section by section.

    tools/.venv/bin/python tools/match.py bed/bedsubmode          # summary
    tools/.venv/bin/python tools/match.py bed/bedsubmode --diff   # side-by-side for mismatches

The file's original ranges come from config/splits.tsv. The Nth function in
the object is compared with the game's Nth function, at its real address
(from splat's asm/<file>.s), so one function of the wrong size does not
shift the others. Exit status 0 = the whole object matches.

Relocations (jump targets, %hi/%lo halves, 32-bit pointers in data) are
filled in the way the linker would, with the addresses the symbols have in
the game: imported names from the last link map (build/SLUS_214.48.map, or
the symbol lists for a name added since), the object's own functions at the
game's addresses, and its .rodata/.data/.bss at the file's starts. So a call
to the wrong function, or two symbol loads swapped, do not match; each wrong
reference is listed ("reloc at +0x10: _end (0x00828E94), game 0x00081000").

Partial files (still with INCLUDE_ASM) are fine: their asm functions are
listed as "asm" (splat's `nonmatching` macro leaves a <name>.NON_MATCHING
symbol) and their .data/.bss stay in asm, so the object must have none.

Compiles inside the ror-build image from src/, so __FILE__ is the original
relative path (e.g. "bed/bedsubmode.cpp") that the game's asserts contain.
"""
import argparse
import bisect
import difflib
import functools
import os
import re
import shutil
import subprocess
import sys
import time
from dataclasses import dataclass
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

sys.path.insert(0, str(Path(__file__).resolve().parent))
import configure  # noqa: E402  (flags and split table)
import fix_hi16  # noqa: E402  (the build's lui repair)

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x00100000
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6
# The bits of the word each relocation type fills in.
FIELD = {R_MIPS_32: 0xFFFFFFFF, R_MIPS_26: 0x03FFFFFF, R_MIPS_HI16: 0xFFFF, R_MIPS_LO16: 0xFFFF}
LINK_MAP = ROOT / "build/SLUS_214.48.map"
# The map of the last link that ended well: a build that is running or failed
# leaves LINK_MAP empty or half written.
GOOD_MAP = ROOT / "build/match/link.map"
# The compile server (see server()) mounts one checkout, so each git worktree
# gets its own: "ror-match" for the main checkout (.git is a directory),
# "ror-match-<worktree dir>" for a linked worktree (.git is a file).
# ROR_MATCH_SERVER overrides the name.
SERVER = os.environ.get("ROR_MATCH_SERVER") or (
    "ror-match" if (ROOT / ".git").is_dir()
    else "ror-match-" + (re.sub(r"[^a-zA-Z0-9_.-]", "-", ROOT.name).strip("-.") or "wt"))
# Bring the mirror up to date with the host: headers, and one file's asm.
# cp -au never deletes: a header removed or renamed on the host stayed in the
# mirror and match.py compiled where the real build failed (2026-12-11
# review), so files gone from the host are removed too. Search tools can
# temporarily advance a header's timestamp; copy older host files back as
# well so a later git apply cannot leave a stale variant in the mirror.
SYNC = """  cp -au /work/src/. $B/src/
  cp -au /work/include/. $B/include/
  (cd $B && find src include -type f | while IFS= read -r f; do
    if [ ! -e "/work/$f" ]; then rm -f "$f"
    elif [ "$f" -nt "/work/$f" ]; then cp -a "/work/$f" "$f"
    fi
  done)
  if [ -d /work/asm/nonmatchings/NAME ]; then
    mkdir -p $B/asm/nonmatchings/NAME
    cp -au /work/asm/nonmatchings/NAME/. $B/asm/nonmatchings/NAME/
  fi"""
MIRROR = "/tmp/ee-cc-mirror"    # docker/ee-cc's copy of the tree
# What the next link takes its names from, for names added since the last one.
SYMBOL_LISTS = ("symbols/symbol_addrs.txt", "config/symbol_addrs_manual.txt",
                "build/undefined_funcs_auto.txt", "build/undefined_syms_auto.txt")


def docker():
    for c in ("docker", str(Path.home() / ".docker/bin/docker"),
              r"C:\Program Files\Docker\Docker\resources\bin\docker.exe"):
        if shutil.which(c):
            return shutil.which(c)
    sys.exit("docker not found")


def volume_path(path):
    """Host path for `docker run -v`: docker.exe on Windows takes C:/..."""
    return str(path).replace("\\", "/")


class CompileError(Exception):
    """The compiler's output. .crash: the compiler itself died ("Internal
    error: Segmentation fault"), not the code: ee-gcc 2.96 does on some
    sources (docs/DECOMPILING.md, "Compiler crashes")."""

    @property
    def crash(self):
        return "Internal error" in str(self) or "internal compiler error" in str(self)


def image_args():
    mirror = ["-e", "EE_CC_MIRROR=1"] if sys.platform == "win32" else []
    return ["--platform", "linux/amd64", *mirror, "-v", f"{volume_path(ROOT)}:/work",
            "-w", "/work", "ror-build"]


def server_up():
    r = subprocess.run([docker(), "inspect", "-f", "{{.State.Running}}", SERVER],
                       capture_output=True, text=True)
    return r.stdout.strip() == "true"


def server(action):
    """start / stop / status of the compile server: a container that stays
    up, so a compile is a `docker exec` instead of a `docker run`. On Windows
    that saves the minute ee-cc takes to mirror the tree on every run (see
    docker/ee-cc); the mirror is made once here and kept current per compile."""
    d = docker()
    if action == "stop":
        subprocess.run([d, "rm", "-f", SERVER], capture_output=True)
    elif action == "start" and not server_up():
        subprocess.run([d, "rm", "-f", SERVER], capture_output=True)
        r = subprocess.run([d, "run", "-d", "--name", SERVER, *image_args(), "sleep", "infinity"],
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout + r.stderr)
        # Any ee-cc call from under /work makes the mirror when it is wanted.
        subprocess.run([d, "exec", "-w", "/work/src", SERVER, "ee-cc", configure.COMPILER, "--version"],
                       capture_output=True)
    print(f"{SERVER}: {'up' if server_up() else 'down'}")


def compile_file(name, source=None, extra="", sync=True, dumps=None, compiler=None):
    """build/match/<name>.o from src/<name>.cpp, or build/match/<name>.<stem>.o
    from another source (so variants of one file can compile at once).
    With the server, sync=False skips bringing its copy of the headers and of
    the file's asm up to date (for many compiles in a row). Returns the
    object's path and the compiler's warnings. dumps: a directory under the
    repo that receives cc1's dump files (<file>.cpp.* from -d flags in extra).
    compiler: another ee-gcc 2.96 id (configure.compile_cmd)."""
    src_path = (ROOT / "src" / f"{name}.cpp" if source is None else Path(source).resolve())
    tag = "" if source is None else "." + re.sub(r"\W", "_", src_path.stem)
    out = ROOT / f"build/match/{name}{tag}.o"
    out.parent.mkdir(parents=True, exist_ok=True)
    rel, out_rel = src_path.relative_to(ROOT).as_posix(), out.relative_to(ROOT).as_posix()
    if server_up():
        # The source is compiled in a tree of its own that is all symbolic
        # links to the real one except for the file itself, under its real
        # relative path: same command line and same __FILE__ (in headers
        # too) as the build, whatever the file is called on the host.
        parts = name.split("/")
        sync = SYNC.replace("NAME", name) if sync else ""
        v = f"/tmp/ror-match/{os.getpid()}_{time.time_ns()}"
        cmd = f"""set -e
B=/work
if [ -e {MIRROR}/.ready ]; then
  B={MIRROR}
{sync}
fi
trap 'rm -rf {v}' EXIT
mkdir -p {v}/src
for d in include asm matching; do [ -e $B/$d ] && ln -s $B/$d {v}/$d; done
cur=
for part in {" ".join(parts[:-1])} {parts[-1]}.cpp; do
  for e in $B/src/$cur*; do
    [ -e "$e" ] && [ "${{e##*/}}" != "$part" ] && ln -s "$e" {v}/src/$cur
  done
  case $part in *.cpp) ;; *) mkdir {v}/src/$cur$part; cur=$cur$part/ ;; esac
done
cp /work/{rel} {v}/src/{name}.cpp
cd {v}/src
{configure.compile_cmd(name, name + '.cpp', v + '/out.o', extra, compiler)}
cp {v}/out.o /work/{out_rel}
{f'mkdir -p /work/{dumps}; for f in {parts[-1]}.cpp.*; do [ -e "$f" ] && cp "$f" /work/{dumps}/; done' if dumps else ''}
"""
        r = subprocess.run([docker(), "exec", SERVER, "sh", "-c", cmd], capture_output=True, text=True)
    else:
        src = f"{name}.cpp" if source is None else f"../{rel}"
        cmd = f"cd src && {configure.compile_cmd(name, src, '../' + out_rel, extra, compiler)}"
        if dumps:
            base = Path(src).name
            cmd += f"; s=$?; mkdir -p ../{dumps}; for f in {base}.*; do [ \"$f\" != {base} ] && mv \"$f\" ../{dumps}/; done; exit $s"
        r = subprocess.run([docker(), "run", "--rm", *image_args(), "sh", "-c", cmd],
                           capture_output=True, text=True)
    if r.returncode:
        raise CompileError(r.stdout + r.stderr)
    fix_hi16.fix(str(out))          # as the build does (tools/fix_hi16.py)
    return out, r.stderr.strip()


def ranges(name):
    """Original [start, end) of each section for this file, from splits.tsv."""
    rows = configure.load_splits()
    cols = {".text": 0, ".rodata": 1, ".data": 2, ".bss": 3}
    out = {}
    for sec, col in cols.items():
        starts = [r[col] for r in rows if r[col] is not None]
        mine = next((r[col] for r in rows if r[4] == name), None)
        if mine is not None:
            later = [s for s in starts if s > mine]
            out[sec] = (mine, min(later) if later else None)
    return out


def word(buf, o):
    return int.from_bytes(buf[o:o + 4], "little")


def sext(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


def plus(n):
    return f"+0x{n:X}" if n > 0 else f"-0x{-n:X}" if n < 0 else ""


def pair(hi, lo):
    """The address a %hi/%lo pair of instructions builds."""
    return (((hi & 0xFFFF) << 16) + sext(lo, 16)) & 0xFFFFFFFF


def stamp(path):
    return path.stat().st_mtime_ns if path.exists() else 0


def link_symbols():
    """({name: address}, name_of) for the names an object imports: the last
    link map, or the symbol lists for a name added since."""
    ok = ROOT / "build/ok"
    return _link_symbols(tuple(stamp(ROOT / p) for p in SYMBOL_LISTS), stamp(LINK_MAP), stamp(ok))


@functools.lru_cache(maxsize=2)
def _link_symbols(*stamps):
    syms = {}
    for path in SYMBOL_LISTS:
        if (ROOT / path).exists():
            for m in re.finditer(r"^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;",
                                 (ROOT / path).read_text(), re.M):
                syms[m.group(1)] = int(m.group(2), 16)
    ok = ROOT / "build/ok"
    map_path = LINK_MAP
    if (LINK_MAP.exists() and LINK_MAP.stat().st_size and ok.exists()
            and ok.stat().st_mtime >= LINK_MAP.stat().st_mtime):
        if not GOOD_MAP.exists() or GOOD_MAP.stat().st_mtime < LINK_MAP.stat().st_mtime:
            GOOD_MAP.parent.mkdir(parents=True, exist_ok=True)
            tmp = GOOD_MAP.with_name(f"link.{os.getpid()}.tmp")
            shutil.copyfile(LINK_MAP, tmp)
            os.replace(tmp, GOOD_MAP)
    elif GOOD_MAP.exists():
        map_path = GOOD_MAP
    if map_path.exists():
        # "0x00105650  utlIsTcc__FPCc", and linker script assignments
        # "0x00080000  _stack_size = 0x80000"
        for m in re.finditer(r"^[ \t]+0x([0-9a-f]{8,16})[ \t]+([A-Za-z_.$][\w.$]*)[ \t]*(?:=|$)",
                             map_path.read_text(errors="replace"), re.M):
            syms[m.group(2)] = int(m.group(1), 16)
    else:
        print(f"({LINK_MAP.relative_to(ROOT)} missing, run tools/dock ninja: "
              "only names in the symbol lists resolve)")
    syms.pop(".", None)  # the location counter
    return syms, namer(syms)


@functools.lru_cache(maxsize=1)
def rom_bytes(stamp_):
    return (ROOT / "build/SLUS_214.48.rom").read_bytes()


def namer(syms):
    """name_of(address): the symbol there, or the nearest one below plus the
    offset; "" outside the game's memory."""
    best = {}
    for n, a in syms.items():
        if n.endswith(".NON_MATCHING") or n.startswith("main_") or n in ("_gp", "__romPos"):
            continue  # linker script bookkeeping
        auto = re.match(r"(func|D|jtbl)_[0-9A-F]+$|\.L", n) is not None
        if a not in best or (best[a][0] and not auto):
            best[a] = (auto, n)
    addrs = sorted(best)

    def name_of(v):
        i = bisect.bisect_right(addrs, v) - 1
        if i < 0 or not BASE <= v < 0x02000000:
            return ""
        return best[addrs[i]][1] + plus(v - addrs[i])
    return name_of


@dataclass
class Reloc:
    type: int
    sym: int              # symbol index: a %hi and its %lo share it
    label: str            # symbol+addend, for messages
    word: int = None      # the word as the linker writes it; None if unknown (see note)
    checked: bool = True  # False: into a section of the wrong size (see note)
    note: str = ""


def link(elf, sec_name, raw, place, syms, text_name, moved):
    """{offset: Reloc} for a section of the object, each relocated word
    filled in as the linker does it. place(section, offset) is the game
    address of a byte of the object (None if it has none); imported names
    come from syms; references into the object's sections in `moved` are
    not checked. The addends are in the words (REL): a %hi completes its
    addend with the next %lo of the same symbol in the table, which the
    assembler may have taken from another function (same symbol and addend)."""
    symtab = elf.get_section_by_name(".symtab")
    out = {}
    for rel in (elf.get_section_by_name(f".rel{sec_name}"), elf.get_section_by_name(f".rela{sec_name}")):
        if not isinstance(rel, RelocationSection):
            continue
        rels = list(rel.iter_relocations())
        lo_addend = {}  # index of a %lo -> the whole addend of the %hi it completes
        for i, r in enumerate(rels):
            o, t, si = r["r_offset"], r["r_info_type"], r["r_info_sym"]
            if t == 0:  # R_MIPS_NONE
                continue
            sym, w = symtab.get_symbol(si), word(raw, o)
            if rel.is_RELA():
                a = r["r_addend"]
            elif t == R_MIPS_26:
                a = (w & 0x3FFFFFF) << 2
                if sym["st_info"]["bind"] != "STB_LOCAL":
                    a = sext(a, 28)
            elif t == R_MIPS_HI16:
                a = (w & 0xFFFF) << 16
                j = next((j for j in range(i + 1, len(rels)) if rels[j]["r_info_type"] == R_MIPS_LO16
                          and rels[j]["r_info_sym"] == si), None)
                if j is not None:
                    a += sext(word(raw, rels[j]["r_offset"]), 16)
                    lo_addend.setdefault(j, a)
            elif t == R_MIPS_LO16:
                a = lo_addend.get(i, sext(w, 16))
            else:
                a = sext(w, 32)
            shndx = sym["st_shndx"]
            sec = elf.get_section(shndx).name if isinstance(shndx, int) and shndx else None
            if sec:  # defined in this object
                v = place(sec, sym["st_value"] + a)
            elif shndx == "SHN_ABS" or si == 0:
                v = sym["st_value"] + a
            else:
                v = None
            if v is None and sym.name in syms:
                v = syms[sym.name] + a
            label = (sym.name + plus(a) if sym.name else text_name(a) if sec == ".text"
                     else (sec or "*ABS*") + plus(a))
            rr = out[o] = Reloc(t, si, label)
            if t not in FIELD:
                rr.note = f"relocation type {t}, which match.py does not handle"
            elif v is None:
                rr.note = (f"the object's {sec}, which has no place in the game" if sec
                           else "not in the link map or the symbol lists")
            else:
                if sec in moved:
                    rr.checked = False
                    rr.note = f"not checked: {sec} has another size"
                if t == R_MIPS_26:
                    rr.word = (w & ~0x3FFFFFF) | ((v >> 2) & 0x3FFFFFF)
                elif t == R_MIPS_HI16:
                    rr.word = (w & ~0xFFFF) | (((v + 0x8000) >> 16) & 0xFFFF)
                elif t == R_MIPS_LO16:
                    rr.word = (w & ~0xFFFF) | (v & 0xFFFF)
                else:
                    rr.word = v & 0xFFFFFFFF
    return out


def check(raw, relocs, offsets, game):
    """The offsets whose word, as linked, differs from the game's: outside
    the relocated field (the instruction), and inside it or not linkable."""
    bad, rbad = set(), set()
    for o in offsets:
        r = relocs.get(o)
        mine = word(raw, o) if r is None or r.word is None else r.word
        diff = mine ^ game(o)
        field = FIELD.get(r.type, 0xFFFFFFFF) if r else 0
        if diff & ~field:
            bad.add(o)
        if r and r.checked and (r.word is None or diff & field):
            rbad.add(o)
    return bad, rbad


def reloc_lines(relocs, offsets, raw, game, pc, rbad, name_of, base):
    """One line per wrong reference among the relocations at offsets. A %hi
    and the %lo based on its register (the next ones after it) are one."""
    refs, his = {}, []
    for o in sorted(o for o in offsets if o in relocs):
        r = relocs[o]
        if r.type == R_MIPS_LO16:
            rs = (word(raw, o) >> 21) & 31
            h = next((h for h in reversed(his)
                      if relocs[h].sym == r.sym and (word(raw, h) >> 16) & 31 == rs), None)
            if h is not None:
                refs[h].append(o)
                continue
        elif r.type == R_MIPS_HI16:
            his.append(o)
        refs[o] = [o]
    lines = []
    for o, parts in refs.items():
        if rbad.isdisjoint(parts):
            continue
        r, g = relocs[o], game(o)
        if r.word is None:
            what = f"{r.label}: {r.note}"
        elif r.type in (R_MIPS_HI16, R_MIPS_LO16) and len(parts) == 1:  # half of a pair
            half = "hi" if r.type == R_MIPS_HI16 else "lo"
            what = f"%{half}({r.label}) 0x{r.word & 0xFFFF:04X}, game 0x{g & 0xFFFF:04X}"
        else:
            if r.type == R_MIPS_HI16:  # the address the pair builds, with the %lo that differs
                lo = next((p for p in parts[1:] if p in rbad), parts[1])
                ours, theirs = pair(r.word, relocs[lo].word), pair(g, game(lo))
            elif r.type == R_MIPS_26:
                top = (pc(o) + 4) & 0xF0000000
                ours, theirs = top | ((r.word & 0x3FFFFFF) << 2), top | ((g & 0x3FFFFFF) << 2)
            else:
                ours, theirs = r.word, g
            n = name_of(theirs)
            what = f"{r.label} (0x{ours:08X}), game 0x{theirs:08X}" + (f" ({n})" if n else "")
        lines.append(f"reloc at +0x{o - base:X}: {what}")
    return lines


def functions(elf):
    """[(offset, size, name, from_asm)] of the object's .text."""
    text_idx = elf.get_section_index(".text")
    syms = [s for s in elf.get_section_by_name(".symtab").iter_symbols() if s["st_shndx"] == text_idx]
    asm = {s.name.removesuffix(".NON_MATCHING") for s in syms if s.name.endswith(".NON_MATCHING")}
    fns = [(s["st_value"], s["st_size"], s.name, s.name in asm) for s in syms
           if s["st_info"]["type"] == "STT_FUNC" and not s.name.endswith(".NON_MATCHING")]
    return sorted(fns)


def original_functions(name):
    """[(address, size)] of the file's functions in the game, from splat's
    whole-file disassembly (kept for decompiled files too), or None."""
    path = ROOT / "asm" / f"{name}.s"
    if not path.exists():
        return None
    out, size = [], None
    for line in path.read_text(errors="replace").splitlines():
        m = re.match(r"nonmatching (\S+), (0x[0-9A-Fa-f]+)", line)
        if m:
            size = int(m.group(2), 16)
            continue
        m = re.match(r"\s+/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/", line)
        if m and size is not None:
            out.append((int(m.group(1), 16), size))
            size = None
    return out


def block_diff(theirs, ours, game_pc0, ours_pc0, limit=8):
    """Basic blocks of the game's function against ours, for a function whose
    size or instructions differ: which block is missing, extra or longer
    (system review B1: 'size differs' is 117 of 254 near misses, and an
    instruction-by-instruction diff hides the missing `if` in the noise).
    A block ends after a branch or jump and its delay slot; blocks compare
    by their instruction names only (registers and offsets apart)."""
    def blocks(insns, pc0):
        out, cur = [], []
        ends_after = None
        for i, text in enumerate(insns):
            cur.append(text)
            name = text.split()[0] if text.split() else ""
            if ends_after is not None and i == ends_after:
                out.append((pc0 + 4 * (i + 1 - len(cur)), cur))
                cur, ends_after = [], None
            elif name in ("j", "jr", "jalr") or (name.startswith("b") and name not in ("break",)):
                ends_after = i + 1             # the delay slot goes with it
        if cur:
            out.append((pc0 + 4 * (len(insns) - len(cur)), cur))
        return out

    g, o = blocks(theirs, game_pc0), blocks(ours, ours_pc0)
    sig = lambda b: tuple(t.split()[0] for t in b[1] if t.split())
    sm = difflib.SequenceMatcher(None, [sig(b) for b in g], [sig(b) for b in o], autojunk=False)
    lines = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        gn = sum(len(b[1]) for b in g[i1:i2])
        on = sum(len(b[1]) for b in o[j1:j2])
        where = f"game 0x{g[i1][0]:08X}" if i1 < i2 else (f"before game 0x{g[i1][0]:08X}" if i1 < len(g) else "at the end")
        first = (g[i1][1][0] if i1 < i2 else o[j1][1][0]).strip()
        if tag == "delete":
            lines.append(f"blocks: {where}: {i2 - i1} block(s), {gn} insns of the game missing in ours (starts '{first}')")
        elif tag == "insert":
            lines.append(f"blocks: {where}: ours has {j2 - j1} extra block(s), {on} insns (starts '{first}')")
        else:
            lines.append(f"blocks: {where}: {i2 - i1} game block(s) {gn} insns vs ours {j2 - j1} block(s) {on} insns"
                         f" ({on - gn:+d}; starts '{first}')")
    if len(lines) > limit:
        lines = lines[:limit] + [f"blocks: ... and {len(lines) - limit} more differing block runs"]
    return [f"    {ln}" for ln in lines]


def disasm(word, pc):
    import rabbitizer
    return rabbitizer.Instruction(word, vram=pc, category=rabbitizer.InstrCategory.R5900).disassemble()


def link_fill(size, start, end, rest):
    """The next object starts at a multiple of up to 64 (newlib's .text at -O2
    is aligned to 8, libkernl's to 64), so this one can end short of it: the
    linker fills the gap with zeros. True if `rest`, the game's bytes from the
    object's end to `end`, are only that; build/ok decides."""
    gap = end - start - size
    return 0 < gap < min(64, end & -end) and not any(rest)


def compare(name, source=None, extra="", diff=False, sync=True, compiler=None):
    """(whether the whole object matches, the report's lines) for one file.
    Raises CompileError with the compiler's output. Safe to call from
    several threads."""
    report = []
    emit = report.append
    rom = rom_bytes(stamp(ROOT / "build/SLUS_214.48.rom"))
    obj, warnings = compile_file(name, source, extra, sync, compiler=compiler)
    if warnings:
        emit(warnings)
    rng = ranges(name)
    partial = configure.is_partial(Path(source) if source else ROOT / "src" / f"{name}.cpp")
    if partial:
        # .data/.bss stay in asm until the file has no INCLUDE_ASM left
        rng = {k: v for k, v in rng.items() if k not in (".data", ".bss")}
    syms, name_of = link_symbols()
    ok = True
    n_asm = 0
    with open(obj, "rb") as f:
        elf = ELFFile(f)

        # The object's .rodata/.data next to the game's bytes, and whether
        # each data section has the game's size. In one that does not, all
        # that follows the wrong piece moves, so references into it are not
        # checked (its own line below shows the difference).
        chunks, moved = {}, set()
        for sec_name in (".rodata", ".data"):
            if sec_name in rng:
                sec = elf.get_section_by_name(sec_name)
                mine = sec.data() if sec else b""
                lo, hi = rng[sec_name]
                want = rom[lo - BASE:(hi or lo + len(mine)) - BASE]
                # Zeros after the object's end are the padding that aligns the
                # next chunk (to the largest power of two dividing its start,
                # up to 16: a file with jump tables is 16-aligned); with no bytes at all
                # there is nothing to pad.
                pad_ok = True
                if hi is not None:
                    align = min(16, hi & -hi)   # up to 16: the next object may hold jump tables
                    pad_ok = (lo + len(mine) + align - 1) & -align == hi
                size_ok = (len(mine) <= len(want) and not any(want[len(mine):])
                           and pad_ok and (len(mine) > 0 or not want))
                chunks[sec_name] = (mine, want, size_ok)
                if not size_ok:
                    moved.add(sec_name)
        bss = elf.get_section_by_name(".bss")
        bss_size = bss["sh_size"] if bss is not None else 0
        if ".bss" in rng:
            lo, hi = rng[".bss"]
            bss_ok = hi is not None and (0 <= (hi - lo) - bss_size < 16 or link_fill(bss_size, lo, hi, b""))
            if not bss_ok:
                moved.add(".bss")

        # .text, function by function
        text = elf.get_section_by_name(".text")
        data = text.data() if text else b""
        start = rng[".text"][0]
        emit(f"{name}  (.text at 0x{start:08X})")
        fns = functions(elf)
        # Compare the Nth function with the game's Nth (at its real address),
        # so one function of the wrong size does not shift all the others.
        orig = original_functions(name)
        known = orig is not None and len(orig) == len(fns)
        if not known:
            orig = [(start + off, None) for off, _, _, _ in fns]
        spans = [(off, size, addr, fname) for (off, size, fname, _), (addr, _) in zip(fns, orig)]

        def place(sec, off):
            """Game address of the object's byte sec+off: code in the game's
            function of the same index, data at the file's section starts."""
            if sec == ".text":
                return next((addr + off - o for o, n, addr, _ in spans if o <= off < o + n), start + off)
            return rng[sec][0] + off if sec in rng else None

        def text_name(off):
            return next((fname + plus(off - o) for o, n, _, fname in spans if o <= off < o + n),
                        ".text" + plus(off))

        relocs = link(elf, ".text", data, place, syms, text_name, moved)
        for (off, size, fname, from_asm), (addr, osize) in zip(fns, orig):
            n_asm += from_asm
            delta = addr - off  # object offset -> game address

            def game(o):
                return word(rom, o + delta - BASE)

            offsets = range(off, off + size, 4)
            bad, rbad = check(data, relocs, offsets, game)
            lines = reloc_lines(relocs, offsets, data, game, lambda o: o + delta, rbad, name_of, off)
            status = [f"{len(bad)}/{size // 4} differ"] if bad else []
            if lines:
                status.append(f"{len(lines)} relocs differ" if len(lines) > 1 else "1 reloc differs")
            status = ", ".join(status) or ("asm" if from_asm else "MATCH")
            size_ok = osize is None or osize == size
            if not size_ok:
                status += f" (size 0x{size:X}, game 0x{osize:X})"
            if bad or rbad or not size_ok:
                # Word N against word N says little once one instruction is
                # missing or extra: also count the edits that turn the game's
                # instructions into ours, aligned (what tools/work.py and
                # tools/permute.py score by).
                gsize = osize or size
                theirs = [disasm(game(o), o + delta) for o in range(off, off + gsize, 4)]
                ours = [disasm(relocs[o].word if o in relocs and relocs[o].word is not None else word(data, o),
                               o + delta) for o in range(off, off + size, 4)]
                sm = difflib.SequenceMatcher(None, theirs, ours, autojunk=False)
                edits = sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")
                status += f", {edits} edits"
            ok &= not bad and not rbad and size_ok
            emit(f"  0x{addr:08X} {fname:40} {size:#6x}  {status}")
            if diff and (bad or not size_ok) and (not size_ok or edits > 4):
                for line in block_diff(theirs, ours, off + delta, off + delta):
                    emit(line)
            # Wrong references are worth reading when the code matches;
            # otherwise --diff shows them with everything else.
            if lines and (diff or not bad):
                for line in lines:
                    emit(f"      {line}")
            if (bad or rbad or not size_ok) and diff:
                for o in range(off, off + max(size, osize or 0), 4):
                    pc = o + delta
                    r = relocs.get(o) if o < off + size else None
                    mine = (None if o >= off + size else r.word if r and r.word is not None
                            else word(data, o))
                    mark = "*" if o in bad or o in rbad or mine is None else " "
                    note = f"  # {r.label}" + (f" ({r.note})" if r.note else "") if r else ""
                    emit(f"    {mark} {disasm(game(o), pc):38} | "
                          f"{disasm(mine, pc) if mine is not None else ''}{note}")
        # What no function covers (alignment padding between functions, a
        # function's tail after its symbol's size) must be the game's bytes
        # too, and every function must sit at its game offset: a whole-object
        # match is the linked image of this file. (When the game's function
        # list is unknown, spans use our own offsets: nothing to check.)
        covered = set()
        for off, size, _, _ in fns:
            covered.update(range(off, off + size))
        if known and any(addr - start != off for off, _, addr, _ in spans):
            ok = False
            emit("  .text: functions not at the game's offsets (a function's size or padding differs)")
        gaps = [o for o in range(len(data)) if o not in covered
                and start + o - BASE < len(rom) and data[o] != rom[start + o - BASE]]
        if gaps:
            ok = False
            emit(f"  .text: {len(gaps)} bytes outside functions differ (first at 0x{start + gaps[0]:08X})")
        end = rng[".text"][1]
        filled = end is not None and link_fill(len(data), start, end, rom[start + len(data) - BASE:end - BASE])
        if end is not None and len(data) != end - start and not filled:
            ok = False
            emit(f"  .text size 0x{len(data):X}, original file spans 0x{end - start:X}")

        # .rodata / .data: words, relocations linked; .bss: size
        unchecked = ", references to it not checked"
        for sec_name in (".rodata", ".data"):
            if sec_name not in rng:
                sec = elf.get_section_by_name(sec_name)
                if sec is not None and sec.data_size:
                    ok = False
                    emit(f"  {sec_name}: object has 0x{sec.data_size:X} bytes, "
                          f"{'still in asm (partial file)' if partial else 'original file has none'}")
                continue
            mine, want, size_ok = chunks[sec_name]
            lo = rng[sec_name][0]
            relocs = link(elf, sec_name, mine, place, syms, text_name, moved)
            n = min(len(mine), len(want))
            offsets = range(0, n & ~3, 4)
            bad, rbad = check(mine, relocs, offsets, lambda o: word(want, o))
            lines = reloc_lines(relocs, offsets, mine, lambda o: word(want, o), lambda o: lo + o,
                                rbad, name_of, 0)
            # A last piece of 1-3 bytes (a short string's end) is no whole
            # word: compare it byte by byte (it holds no relocation).
            tail = [o for o in range(n & ~3, n) if mine[o] != want[o]]
            ok &= not bad and not rbad and not tail and size_ok
            status = [f"{len(bad)} words differ"] if bad else []
            if tail:
                status.append(f"{len(tail)} tail bytes differ")
            if lines:
                status.append(f"{len(lines)} relocs differ" if len(lines) > 1 else "1 reloc differs")
            status = ", ".join(status) or ("MATCH" if size_ok else "0 words differ")
            if status == "MATCH" and len(mine) != len(want):
                # size_ok accepted it: the rest is the linker's alignment padding.
                status += f" (0x{abs(len(want) - len(mine)):X} bytes of padding apart; build/ok decides)"
            emit(f"  {sec_name}: 0x{len(mine):X} bytes vs 0x{len(want):X}, {status}"
                  f"{unchecked if sec_name in moved else ''}")
            if lines and (diff or not bad):
                for line in lines:
                    emit(f"      {line}")
        if bss_size and ".bss" not in rng:
            ok = False
            emit(f"  .bss: object has 0x{bss_size:X} bytes, "
                  f"{'still in asm (partial file)' if partial else 'original file has none'}")
        elif ".bss" in rng:
            lo, hi = rng[".bss"]
            emit(f"  .bss: 0x{bss_size:X} bytes vs 0x{(hi or lo) - lo:X}{unchecked if not bss_ok else ''}")
            ok &= bss_ok

    if not ok:
        emit("NOT MATCHING")
    elif n_asm:
        emit(f"OK: object matches ({n_asm} functions still INCLUDE_ASM)")
    elif partial:
        emit("OK: object matches (INCLUDE_RODATA and .data/.bss still asm)")
    else:
        emit("OK: whole object matches")
    return ok, report



def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("name", nargs="?", help="file name as in config/splits.tsv, e.g. bed/bedsubmode")
    ap.add_argument("--diff", action="store_true", help="show mismatching functions side by side")
    ap.add_argument("--src", help="compile this file (anywhere in the repo, e.g. under build/) "
                    "instead of src/<name>.cpp (variant testing)")
    ap.add_argument("--extra", default="", help="extra compiler flags (flag experiments)")
    ap.add_argument("--compiler", help="another ee-gcc 2.96 build for the game's files: ee-gcc2.96-stock, "
                    "-rejsym, -rejall (docs/EE_GCC_TECHNIQUES.md, \"Host heap addresses\")")
    ap.add_argument("--all", action="store_true",
                    help="every function's row (default: only those that do not match, and the result; R36)")
    ap.add_argument("--server", choices=("start", "stop", "status"),
                    help="compile server: about a second per compile instead of a minute on Windows")
    a = ap.parse_args()
    if a.server:
        return server(a.server)
    if not a.name:
        ap.error("name is required")
    name = a.name.removeprefix("src/").removesuffix(".cpp")

    try:
        ok, lines = compare(name, a.src, a.extra, a.diff, compiler=a.compiler)
    except CompileError as e:
        if e.crash:
            sys.exit(str(e) + "\nCOMPILER CRASH: ee-gcc died on this source; the code may be fine. "
                     "See docs/DECOMPILING.md, \"Compiler crashes\".")
        sys.exit(str(e))
    if not (a.all or a.diff):
        # a worker reads this after every edit: the matching rows of a big file
        # (mw/i3d: ~1,100) are thousands of tokens that say nothing (R36)
        fn_row = re.compile(r"^  0x[0-9A-F]+ \S+\s+0x[0-9a-f]+\s+(.*)$")
        kept = [ln for ln in lines if not (fn_row.match(ln) and re.search(r"(MATCH|asm)$", ln.rstrip()))]
        hidden = len(lines) - len(kept)
        if hidden and len(kept) > 1:
            kept.insert(len(kept) - 1, f"  ({hidden} matching or asm rows not shown; --all shows them)")
        lines = kept
    print("\n".join(lines))
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
