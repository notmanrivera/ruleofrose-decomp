#!/usr/bin/env python3
"""Configure the matching build. Runs inside the ror-build image:

    tools/dock python3 tools/configure.py            # everything
    tools/dock python3 tools/configure.py --no-split # only regenerate build.ninja
    tools/dock python3 tools/configure.py --new bed/bedpad
        # start decompiling a file: splat writes src/bed/bedpad.cpp with one
        # INCLUDE_ASM per function (asm/nonmatchings/bed/bedpad/*.s)

Steps:
  1. Extract the load image the build must reproduce (build/SLUS_214.48.rom,
     `objcopy -O binary` of the ELF) and check its SHA-1.
  2. Generate config/SLUS_214.48.yaml from the ELF's section table: .text,
     one subsegment per .gnu.linkonce section (inline methods and vtables,
     named after their mangled symbol), .vutext, data, rodata and bss.
  3. Run splat, which writes asm/ (git-ignored: it is game code), the
     linker script and include/.
  4. Write build.ninja: assemble, compile src/ with ee-gcc2.96 -Os, link,
     objcopy, and compare the result's SHA-1 against the original.

A file with src/<file>.cpp is built from it. While the .cpp still has
INCLUDE_ASM/INCLUDE_RODATA (a partial file), its .text and .rodata come from
the C++ object (splat migrates each function's .rodata into its .s) but its
.data and .bss stay in asm: the C++ refers to them as extern D_xxxxxxxx.
Asm that uses labels inside a chunk compiled from C++ gets them from
build/cpp_syms.ld (see write_cpp_syms).
"""
import argparse
import hashlib
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

import ninja_syntax
from elftools.elf.elffile import ELFFile
from splat.util.ps2 import ps2elfinfo

import split_files  # tools/ is on sys.path when this runs as a script

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / "disc/SLUS_214.48"
BASENAME = "SLUS_214.48"
ROM = ROOT / f"build/{BASENAME}.rom"
ROM_SHA1 = "fa157dc8763b2f376f6bb73a70b6a4c250181997"
CONFIG = ROOT / f"config/{BASENAME}.yaml"
SEG = "main"

COMPILER = "ee-gcc2.96"
# Run from src/; see CLAUDE.md. -Wa,-I.. lets INCLUDE_ASM find asm/nonmatchings/.
CFLAGS = "-Os -G0 -fno-exceptions -fno-strict-aliasing -x c++ -I. -I../include -Wa,-I.."
# Files built with another compiler or flags than the game's own code.
# mw/i3d (SCE Japan's i3d library): C, ee-gcc 3.2 -O2 ($t7/$t6 first, every
# function 8-aligned; checked 2026-11-30, notes/I3D.md).
FILE_TOOLCHAIN = {
    "mw/i3d": ("ee-gcc3.2-030926", "-O2 -G0 -x c -I. -I../include -Wa,-I.."),
}


# The SDK's libc and libm are newlib 1.10.0 (src/third_party/newlib/README.md),
# C at -O2. src/sdk/libc/exit.cpp and the like only #include the original file.
# The two _FLT_ macros are newlib's own options for the EE's FPU, which has no
# infinities, NaNs or denormals (sf_sin, sf_floor and ef_sqrt match only so).
# MISSING_SYSCALL_NAMES (also newlib's): _sbrk_r calls sbrk, not _sbrk, as the
# SDK's libkernl names it.
NEWLIB = "third_party/newlib"
NEWLIB_DIRS = ("sdk/libc/", "sdk/libm/")
NEWLIB_FLAGS = ("-O2 -g -G0 -fno-builtin -D_FLT_LARGEST_EXPONENT_IS_NORMAL -D_FLT_NO_DENORMALS -DMISSING_SYSCALL_NAMES -x c -I. -I../include "
                f"-I{NEWLIB}/gcc -I{NEWLIB}/libc/include -I{NEWLIB}/libm/common -Wa,-I..")


# Sony's EE SDK libraries: C, -O2 -G0, ee-gcc 2.9-991111-01-dtls13010
# (16-byte stack saves, short-loop nops, no -g). The evidence for each library
# is in notes/SDK_LIBS.md.
SCE_SDK_COMPILER = "ee-gcc2.9-991111-01-dtls13010"
SCE_SDK_DIRS = ("sdk/libvib", "sdk/libscf/", "sdk/libpad2", "sdk/libdma/", "sdk/libgraph/",
                "sdk/libcdvd/", "sdk/libmc/", "sdk/libdev/", "sdk/libipu/", "sdk/libdbc", "sdk/libmpeg/")
SCE_SDK_FLAGS = "-O2 -G0 -x c -I. -I../include -Wa,-I.."


# The RX library (sound, files, threads): C at -O2, by the game's own compiler
# (notes/RX.md, 2026-12-28).
RX_FLAGS = "-O2 -G0 -fno-strict-aliasing -x c -I. -I../include -Wa,-I.."


# Data: D_ and its address, or a name given to it (g_ and s_) in the hand-made list.
DATA_NAME = r"(?:D_[0-9A-F]{8}|[gs]_[A-Za-z]\w*)"
_named_data = {}


def data_address(name):
    """The address of a name DATA_NAME matches; None: a variable the list does not have."""
    if name.startswith("D_"):
        return int(name[2:], 16)
    if not _named_data:
        text = (ROOT / "config/symbol_addrs_manual.txt").read_text()
        _named_data.update((n, int(a, 16)) for n, a in re.findall(r"^([gs]_\w+) = (0x[0-9A-Fa-f]+);", text, re.M))
    return _named_data.get(name)


def toolchain(name):
    """(compiler id, flags) for a file as in config/splits.tsv."""
    if name.startswith(NEWLIB_DIRS):
        return COMPILER, NEWLIB_FLAGS
    if name.startswith(SCE_SDK_DIRS):
        return SCE_SDK_COMPILER, SCE_SDK_FLAGS
    if name.startswith("rx/"):
        return COMPILER, RX_FLAGS
    return FILE_TOOLCHAIN.get(name, (COMPILER, CFLAGS))


def compile_cmd(name, src, out, extra="", compiler=None):
    """Shell command, run from src/, that compiles src to the object out.
    A file of FILE_TOOLCHAIN (mw/i3d) is built by its own toolchain alone,
    compiler and assembler, as the game was: ee-gcc 3.2's assembler pads EE
    short loops with nops (the game's bytes have them; 2.96's assembler
    refuses those loops) and pads the end of .text to 8 (the game's nop after
    i3dChangeSoundThread). Its INCLUDE_ASM pieces are raw words
    (-DINCLUDE_ASM_WORDS, tools/asm_words.py), which that assembler cannot
    change: as instructions it padded them (12.5 KB, measured 2026-12-01).
    The words carry the game's final bytes, so the object differs from one
    built from instructions only where the latter has relocations.
    compiler: another ee-gcc 2.96 build for the game's own files (A/B
    checks: ee-gcc2.96-stock, -rejsym, -rejall, -force; see
    docker/eegcc296_heapfix.py); FILE_TOOLCHAIN files keep theirs."""
    comp, flags = toolchain(name)
    if comp == COMPILER:
        comp = compiler or comp
        return f"ee-cc {comp} {flags} {extra} -c {src} -o {out}"
    return f"ee-cc {comp} {flags} -DINCLUDE_ASM_WORDS {extra} -c {src} -o {out}"


def write_asm_words():
    """The .words.s of every non-default-toolchain file's asm pieces (asm_words.py)."""
    import asm_words
    nm = ROOT / "asm/nonmatchings"
    if not nm.is_dir():
        return
    for s in sorted(nm.glob("**/")):
        if s == nm:
            continue
        name = s.relative_to(nm).as_posix()
        if toolchain(name)[0] != COMPILER and any(
                p.suffix == ".s" and not p.name.endswith(".words.s") for p in s.iterdir()):
            asm_words.convert(name)


C_PREAMBLE = '#include "ror.h"\n#include "include_asm.h"'  # of a --new file
ASFLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
# Section alignment for assembled objects, like the original objects': code
# files may start at any word (ee-gcc 2.96 aligns .text to 4). A data chunk
# (.rodata/.data/.bss of one file) gets the largest power of two dividing its
# start address, up to 64, so it re-aligns correctly after a compiled
# object's unpadded end. Padding between two asm chunks already lives in the
# earlier chunk's bytes. .sbss is a single asm file at 0x308000; 8 matches
# the 8-byte type_info objects (__ti*) it holds, which C++ objects declare
# as COMMON with that alignment.
# The SDK's linker script starts .gcc_except_table at a multiple of 128
# (0x307F80, after .rodata ends at 0x307F70).
ASM_ALIGN = {".text": 4, ".rodata": 4, ".data": 4, ".bss": 4, ".sbss": 8, ".ctors": 4,
             ".dtors": 4, ".eh_frame": 4, ".gcc_except_table": 128}


def chunk_align(addr):
    return min(64, addr & -addr) if addr else 8


def sh(cmd):
    subprocess.run(cmd, check=True)


SYMBOL_LINE = re.compile(r"^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")


def duplicate_symbols(path=ROOT / "config/symbol_addrs_manual.txt"):
    """Error lines for config/symbol_addrs_manual.txt collisions: a name given
    two addresses, or an address given two names. A `merge=union` of two
    appended series can leave either (splat then resolves to whichever entry
    comes last); refuse it here before the build reads the list."""
    if not path.exists():
        return []
    by_name, by_addr = {}, {}
    for line in path.read_text(encoding="utf8", errors="replace").splitlines():
        m = SYMBOL_LINE.match(line)
        if not m:
            continue
        n, a = m.group(1), int(m.group(2), 16)
        by_name.setdefault(n, []).append(a)
        by_addr.setdefault(a, []).append(n)
    out = []
    for n, addrs in sorted(by_name.items()):
        if len(set(addrs)) > 1:
            out.append(f"{n}: addresses " + ", ".join(f"0x{a:X}" for a in addrs))
    for a, names in sorted(by_addr.items()):
        if len(set(names)) > 1:
            out.append(f"0x{a:X}: names " + ", ".join(sorted(set(names))))
    return out


def extract_rom():
    ROM.parent.mkdir(exist_ok=True)
    objcopy = shutil.which("mips-linux-gnu-objcopy")
    if objcopy:
        sh([objcopy, "-O", "binary", "--gap-fill=0x00", str(ELF), str(ROM)])
    else:
        write_rom_binary()  # host without binutils (Windows/macOS dev box)
    got = hashlib.sha1(ROM.read_bytes()).hexdigest()
    if got != ROM_SHA1:
        sys.exit(f"{ROM}: SHA-1 {got}, expected {ROM_SHA1}. Is disc/SLUS_214.48 the NTSC-U v1.00 ELF?")


def write_rom_binary():
    """What `objcopy -O binary --gap-fill=0x00` would write: every loadable
    section with contents (SHF_ALLOC, not NOBITS) at its address, zeroes in
    between; the trailing NOBITS .sbss/.bss are not part of the image."""
    secs = []
    with ELF.open("rb") as f:
        for s in ELFFile(f).iter_sections():
            if (s["sh_flags"] & 0x2) and s["sh_type"] != "SHT_NOBITS":
                secs.append((s["sh_addr"], s["sh_offset"], s["sh_size"]))
    base = min(a for a, _, _ in secs)
    image = bytearray(max(a + sz for a, _, sz in secs) - base)
    data = ELF.read_bytes()
    for addr, off, sz in secs:
        image[addr - base:addr - base + sz] = data[off:off + sz]
    ROM.write_bytes(image)


def subsegment_name(section):
    """Stable, filesystem- and ninja-safe name for one ELF section."""
    n = section.name
    for prefix, folder in ((".gnu.linkonce.t.", "inline"), (".gnu.linkonce.d.", "vtbl")):
        if n.startswith(prefix):
            return f"{folder}/{re.sub(r'[^A-Za-z0-9_]', '_', n[len(prefix):])}"
    return f"{SEG}/{n.lstrip('.')}"


def is_partial(src):
    """A .cpp whose .data/.bss stay in asm: it still includes asm, or it has a
    line "// asm .data/.bss: <reason>" (every function is C++, but part of
    those sections is not explained yet). A line "// C .data/.bss: <reason>"
    says that they are all in C although some functions are still asm."""
    text = src.read_text()
    if re.search(r"^// C \.data/\.bss: \S", text, re.M):
        return False
    return re.search(r"^\s*INCLUDE_(ASM|RODATA)\(|^// asm \.data/\.bss: \S", text, re.M) is not None


def write_config(info, new=()):
    lines = [
        "# Generated by tools/configure.py from the ELF's section table.",
        "# Do not edit by hand: change the generator instead.",
        "name: Rule of Rose (NTSC-U)",
        f"sha1: {ROM_SHA1}",
        "options:",
        f"  basename: {BASENAME}",
        f"  target_path: build/{BASENAME}.rom",
        f"  elf_path: build/{BASENAME}.elf",
        "  base_path: ..",
        "  platform: ps2",
        f"  compiler: {info.compiler}",
        f"  gp_value: 0x{info.gp:08X}",
        f"  ld_gp_expression: {SEG}_SBSS_START + 0x{info.gp - sbss_start(info):X}",
        "  asm_path: asm",
        "  src_path: src",
        "  build_path: build",
        f"  ld_script_path: build/{BASENAME}.ld",
        "  ld_dependencies: False",
        "  ld_wildcard_sections: True",
        "  ld_bss_contains_common: True",
        "  ld_align_section_vram_end: False  # else the image gains 4 bytes of tail padding",
        "  find_file_boundaries: False",
        "  generate_asm_macros_files: False  # include/ is ours (tools/configure.py)",
        "  make_full_disasm_for_code: True  # asm/<file>.s of decompiled files too, for split_files.py",
        f"  create_c_files: {bool(new)}  # only for --new files",
        f"  generated_c_preamble: {json.dumps(C_PREAMBLE)}",
        "  o_as_suffix: True",
        "  symbol_addrs_path:",
        "    - symbols/symbol_addrs.txt",
        "    - config/symbol_addrs_manual.txt",
        "  undefined_funcs_auto_path: build/undefined_funcs_auto.txt",
        "  undefined_syms_auto_path: build/undefined_syms_auto.txt",
        "  string_encoding: ASCII",
        "  data_string_encoding: ASCII",
        "  rodata_string_guesser_level: 2",
        "  data_string_guesser_level: 2",
        "  named_regs_for_c_funcs: False",
        "  section_order:",
    ]
    lines += [f"    - {s}" for s, ok in info.elf_section_names if ok]
    lines.append("  auto_link_sections:")
    lines += [f"    - {s}" for s, ok in info.elf_section_names if ok and s not in (".text", ".vutext")]
    lines.append("segments:")
    for seg in info.segs:
        lines += [
            f"  - name: {SEG}",
            "    type: code",
            f"    start: 0x{seg.start:06X}",
            f"    vram: 0x{seg.vram:08X}",
            f"    bss_size: 0x{bss_size(seg, info):X}",
            "    subalign: null  # natural alignment; asm objects get theirs from ASM_ALIGN",
            "    subsegments:",
        ]
        seen = set()
        splits = load_splits()
        columns = {".text": 0, ".rodata": 1, ".data": 2, ".bss": 3}
        for s in seg.sections:
            if s.name in columns and splits:
                col, typ = columns[s.name], s.splat_segment_type
                for row in splits:
                    if row[col] is None:
                        continue
                    src = ROOT / "src" / f"{row[4]}.cpp"
                    if row[4] in new or src.exists():
                        # decompiled: code and .rodata come from the C++ object,
                        # .data/.bss too once no asm is left in it
                        partial = row[4] in new or is_partial(src)
                        if s.name == ".text":
                            typ = "cpp"
                        elif partial and s.name in (".data", ".bss"):
                            typ = s.splat_segment_type
                        else:
                            typ = s.name
                    else:
                        typ = s.splat_segment_type
                    if s.is_nobits:
                        lines.append(f"      - {{ type: {typ}, vram: 0x{row[col]:08X}, name: {row[4]} }} "
                                     f"# {s.name}")
                    else:
                        lines.append(f"      - [0x{row[col] - seg.vram:06X}, {typ}, {row[4]}] "
                                     f"# {s.name} ({row[5]})")
                continue
            name = subsegment_name(s)
            while name in seen:
                name += "_"
            seen.add(name)
            if s.is_nobits:
                lines.append(f"      - {{ type: {s.splat_segment_type}, vram: 0x{s.vram:08X}, "
                             f"name: {name} }} # {s.name}")
            else:
                lines.append(f"      - [0x{s.start:06X}, {s.splat_segment_type}, {name}] # {s.name}")
    lines.append(f"  - [0x{info.size:X}]")
    CONFIG.parent.mkdir(exist_ok=True)
    CONFIG.write_text("\n".join(lines) + "\n")


def bss_size(seg, info):
    """Bytes from the end of the loaded image to the end of .bss.

    splat's own value sums the NOBITS section sizes and so misses the
    alignment gaps before .sbss and between .sbss and .bss (0x48 bytes here),
    which would leave the rebuilt .bss short."""
    end = max(s.vram + s.size for s in seg.sections if s.is_nobits)
    return end - (seg.vram + info.size)


def load_splits():
    """config/splits.tsv (tools/split_files.py):
    [(text, rodata, data, bss, name, confidence)], None where a file has no chunk."""
    path = ROOT / "config/splits.tsv"
    if not path.exists():
        return []
    rows = []
    for line in path.read_text().splitlines():
        if line.startswith(("#", "text\t")) or not line.strip():
            continue
        *addrs, name, conf = line.split("\t")
        rows.append((*(None if a == "-" else int(a, 16) for a in addrs), name, conf))
    return rows


def sbss_start(info):
    return next(s.vram for seg in info.segs for s in seg.sections if s.name == ".sbss")


def write_cpp_syms(asm):
    """build/cpp_syms.ld: absolute definitions for splat's address-named
    labels (D_xxxxxxxx) that asm uses inside chunks compiled from C++.

    A decompiled file's .rodata (and its .data/.bss once no asm is left)
    comes from its C++ object, where strings and constants only have local
    labels. Asm can still use them by name: the linkonce copies of the
    file's inline methods (asm/inline/; their strings live in the .rodata of
    the file that emitted them) and a partial file's INCLUDE_ASM functions.
    The build puts every byte where the game has it, so each label's own
    address is its definition."""
    compiled = []  # [lo, hi) of every chunk a C++ object provides
    rows = load_splits()
    for col, sec, (_, sec_end) in ((1, ".rodata", split_files.RODATA), (2, ".data", split_files.DATA),
                                   (3, ".bss", split_files.BSS)):
        starts = sorted((row[col], row[4]) for row in rows if row[col] is not None)
        for (start, name), end in zip(starts, [s for s, _ in starts[1:]] + [sec_end]):
            src = ROOT / "src" / f"{name}.cpp"
            if src.exists() and (sec == ".rodata" or not is_partial(src)):
                compiled.append((start, end))
    files = list(asm)
    for src in ROOT.glob("src/**/*.cpp"):
        for folder, name in re.findall(r'^\s*INCLUDE_(?:ASM|RODATA)\("([^"]+)",\s*([\w$]+)\)',
                                       src.read_text(), re.M):
            files.append(ROOT / folder / f"{name}.s")
    defined, used = set(), set()
    for p in files:
        if p.exists():
            text = p.read_text(errors="replace")
            defined |= set(re.findall(r"^\s*(?:glabel|dlabel|jlabel)\s+(\S+)", text, re.M))
            used |= set(re.findall(rf"\b{DATA_NAME}\b", text))
    # C++ can name them too: an extern of another compiled file's constant
    # (unk/EventTestTask's func_00216828 reads D_00301AF8, 8 bytes at the end
    # of debug/naga_debug's .rodata). A D_ name a C++ file defines itself is
    # left to that object.
    for src in ROOT.glob("src/**/*.cpp"):
        text = src.read_text(errors="replace")
        used |= set(re.findall(rf"^\s*extern\b[^;{{]*?\b({DATA_NAME})\b", text, re.M))
        defined |= set(re.findall(rf"^(?!\s*extern\b)[\w\s*:<>,]*?\b({DATA_NAME})\s*(?:\[[^\]]*\])?\s*=", text, re.M))
    lines = ["/* Generated by tools/configure.py (write_cpp_syms): labels asm uses inside",
             "   chunks compiled from C++. */"]
    for sym in sorted(used - defined):
        addr = data_address(sym)
        if addr is not None and any(lo <= addr < hi for lo, hi in compiled):
            lines.append(f"{sym} = 0x{addr:08X};")
    (ROOT / "build/cpp_syms.ld").write_text("\n".join(lines) + "\n")


def write_missing_rodata():
    """Write asm/nonmatchings/<file>/<sym>.s for each .rodata symbol of a
    decompiled file that splat left without one. splat migrates a symbol
    into the function that uses it, and writes none when that function is
    in another file: D_002FC418, game/gamstat's last 8 bytes, which game/
    gamtrg's code reads. The block is copied from the whole-file asm."""
    for src in sorted((ROOT / "src").glob("**/*.cpp")):
        name = src.relative_to(ROOT / "src").with_suffix("").as_posix()
        whole = ROOT / "asm" / f"{name}.s"
        folder = ROOT / "asm/nonmatchings" / name
        if not whole.exists() or not folder.is_dir():
            continue
        text = whole.read_text(errors="replace")
        have = {p.stem for p in folder.glob("*.s")}
        inside = " ".join(p.read_text(errors="replace") for p in folder.glob("*.s")
                          if not p.stem.startswith(("D_", "jtbl_", "g_", "s_")))  # functions
        section = None
        for m in re.finditer(r"^\.section (\S+)|^((?:\.align \d+\n)?)nonmatching (\w+)\n(.*?^enddlabel \3\n)",
                             text, re.M | re.S):
            if m.group(1):
                section = m.group(1).rstrip(",")
                continue
            sym = m.group(3)
            if section != ".rodata" or sym in have or f"dlabel {sym}\n" in inside:
                continue
            (folder / f"{sym}.s").write_text(f".section .rodata\n\n{m.group(2)}nonmatching {sym}\n{m.group(4)}")
            print(f"wrote asm/nonmatchings/{name}/{sym}.s (splat left it out)")


def align_manual():
    """config/rodata_align_manual.tsv: data symbols whose asm piece needs an
    .align that splat does not write (symbol, power of two, reason). In the
    all-asm build the bytes before it already pad to that boundary, so the
    .align changes nothing there; it matters once the data before it comes
    from compiled C++."""
    path = ROOT / "config/rodata_align_manual.tsv"
    if not path.exists():
        return
    n = 0
    for line in path.read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        sym, power = line.split("\t")[:2]
        for f in (ROOT / "asm/nonmatchings").glob(f"**/{sym}.s"):
            text = f.read_text(errors="replace")
            # A function's line has its size, and may follow a comment of splat's.
            new = re.sub(rf"^(?:\.align \d+\n)?((?:/\*.*\*/\n)?nonmatching {re.escape(sym)}(?:, 0x[0-9A-F]+)?\n)",
                         rf".align {power}\n\1", text, count=1, flags=re.M)
            if new != text:
                f.write_text(new)
                n += 1
    print(f"manual .align in {n} asm files")


def jlabel_starts():
    """A function reached only through a jump or pointer table starts with
    splat's `jlabel` (a plain label) yet ends with `endlabel` (`.end`), which
    the assembler inside ee-gcc 2.96 rejects without a matching `.ent`. Two
    such pieces exist, both in mw/i3d (func_00218E08 and one more, 2026-11-30);
    give them `glabel` like any other function start.

    The other way round, a function that holds a constant among its
    instructions (_copyRefImage of libmpeg) starts with `glabel` and ends with
    `enddlabel`: it gets `endlabel`, the `.end` that its `.ent` needs, and
    the size that splat writes after a function's name."""
    n = ends = 0
    for f in (ROOT / "asm/nonmatchings").glob("**/*.s"):
        text = f.read_text(errors="replace")
        if f"\nglabel {f.stem}\n" in text and f"\nenddlabel {f.stem}\n" in text:
            size = 4 * len(re.findall(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/", text, re.M))
            text = text.replace(f"\nenddlabel {f.stem}\n", f"\nendlabel {f.stem}\n")
            text = text.replace(f"nonmatching {f.stem}\n", f"nonmatching {f.stem}, 0x{size:X}\n", 1)
            f.write_text(text)
            ends += 1
        m = re.search(r"^nonmatching (\S+?),", text, re.M)
        if not m or f"\njlabel {m.group(1)}\n" not in text:
            continue
        first = re.search(r"^[a-z]+label (\S+)", text, re.M)
        if first and first.group(0) == f"jlabel {m.group(1)}":
            f.write_text(text.replace(f"\njlabel {m.group(1)}\n", f"\nglabel {m.group(1)}\n", 1))
            n += 1
    print(f"jlabel -> glabel at {n} function starts, enddlabel -> endlabel at {ends} ends")


def align_auto():
    """.align 3 for every INCLUDE_RODATA piece of a C++ file that the game
    has at a multiple of 8. ee-gcc 2.96 -Os puts every string literal, array
    and struct at a multiple of 8 (measured 2026-11-23), so such a piece's
    data was 8-aligned in the original. In the all-asm build the bytes before
    it already pad to that boundary, so this changes nothing there; once the
    data before it compiles from C++ (which emits no padding for the asm that
    follows) the piece no longer lands early. This is what
    config/rodata_align_manual.tsv did one symbol at a time (10 rows, 5 of
    them in five days). Pieces already aligned to 8 or more are left alone."""
    n = 0
    for src in sorted((ROOT / "src").glob("**/*.cpp")):
        text = src.read_text(errors="replace")
        for folder, sym in re.findall(rf'^\s*INCLUDE_RODATA\("([^"]+)",\s*({DATA_NAME})\)', text, re.M):
            if (data_address(sym) or 1) % 8:
                continue
            f = ROOT / folder / f"{sym}.s"
            if not f.exists():
                continue
            s = f.read_text(errors="replace")
            m = re.search(rf"^(?:\.align (\d+)\n)?nonmatching {re.escape(sym)}\n", s, re.M)
            if not m or (m.group(1) and int(m.group(1)) >= 3):
                continue
            new = s[:m.start()] + f".align 3\nnonmatching {sym}\n" + s[m.end():]
            f.write_text(new)
            n += 1
    print(f"automatic .align 3 in {n} rodata pieces")


def align_jump_tables():
    """ee-gcc 2.96 aligns every jump table to 16 (all 267 of the game's are
    at multiples of 16); splat writes them with .align 3. Once a function
    before one is C++, its own table can end on an 8-byte boundary and the
    asm table after it lands 8 bytes early. So the per-function asm of a
    decompiled file gets .align 4 for its tables, when the file's .rodata
    starts at a multiple of 16 as it must (a file with tables and another
    start has a wrong boundary: listed, and left as it is)."""
    starts = {row[4]: row[1] for row in load_splits() if row[1] is not None}
    n, wrong = 0, []
    for src in sorted((ROOT / "src").glob("**/*.cpp")):
        name = src.relative_to(ROOT / "src").with_suffix("").as_posix()
        folder = ROOT / "asm/nonmatchings" / name
        if not folder.is_dir():
            continue
        files = [f for f in folder.glob("*.s") if "nonmatching jtbl_" in f.read_text(errors="replace")]
        if not files:
            continue
        if starts.get(name, 0) % 16:
            wrong.append(name)
            continue
        for f in files:
            text = f.read_text(errors="replace")
            new = re.sub(r"^\.align 3\n(nonmatching jtbl_)", r".align 4\n\1", text, flags=re.M)
            if new != text:
                f.write_text(new)
                n += 1
    print(f"jump tables aligned to 16 in {n} asm files"
          + (f"; .rodata start not a multiple of 16 in {len(wrong)} files with tables: {' '.join(wrong)}" if wrong else ""))


def write_ninja():
    # Only the asm the linker script uses: a re-split leaves stale files behind.
    ld = (ROOT / f"build/{BASENAME}.ld").read_text()
    linked = set(re.findall(r"build/(asm/\S+?)\.o\(", ld))
    asm = sorted(p for p in ROOT.glob("asm/**/*.s")
                 if str(p.relative_to(ROOT).with_suffix("")) in linked)
    src = split_files.game_sources()  # src/port/ is PC-only: not built for PS2
    write_cpp_syms(asm)
    with open(ROOT / "build.ninja", "w") as f:
        n = ninja_syntax.Writer(f, width=120)
        n.comment("Generated by tools/configure.py. Run inside the ror-build image.")
        n.variable("asflags", ASFLAGS)
        n.variable("cflags", CFLAGS)
        def realign(overrides=None):
            al = dict(ASM_ALIGN, **(overrides or {}))
            return " ".join(f"--set-section-alignment {sec}={v}" for sec, v in al.items())
        n.variable("realign", realign())
        n.rule("as", "mips-linux-gnu-as $asflags -o $out $in && mips-linux-gnu-objcopy $realign $out",
               description="AS $in")
        chunk_start, lib_text = {}, {}
        for text, ro, da, bs, name, _ in load_splits():
            if name.startswith("sdk/"):  # -O2: .text aligned to 8, the hand-written .S to 4
                lib_text[f"asm/{name}.s"] = text
            for sec, addr in ((".rodata", ro), (".data", da), (".bss", bs)):
                if addr is not None:
                    chunk_start[f"asm/data/{name}{sec}.s"] = (sec, addr)
        # From src/, so __FILE__ is the original relative path ("bed/bedsubmode.cpp").
        # strip -N rewrites the symbol table: the old assembler emits an sh_info
        # modern ld rejects ("local symbol at index N (>= sh_info of N)").
        # fix_hi16.py puts back the lui the old assembler sometimes loses.
        n.rule("cc", "cd src && $compile"
                     " && cd .. && mips-linux-gnu-strip $out -N dummy-symbol-name"
                     " && python3 tools/fix_hi16.py $out",
               description="CC $in")
        n.rule("ld", f"mips-linux-gnu-ld -EL -T build/{BASENAME}.ld "
                     "-T build/undefined_funcs_auto.txt -T build/undefined_syms_auto.txt "
                     "-T build/cpp_syms.ld -T config/linker_extra.ld -Map build/$map -o $out",
               description="LD $out")
        n.rule("rom", "mips-linux-gnu-objcopy -O binary --gap-fill=0x00 $in $out",
               description="ROM $out")
        n.rule("check", f"echo '{ROM_SHA1}  $in' | sha1sum -c --quiet - && touch $out",
               description="CHECK $in")
        objs = []
        for p in asm:
            rel = p.relative_to(ROOT)
            o = f"build/{rel.with_suffix('.o')}"  # the splat linker script's naming
            chunk = chunk_start.get(str(rel))
            if chunk is None and str(rel) in lib_text:
                chunk = (".text", lib_text[str(rel)])
            n.build(o, "as", str(rel),
                    variables={"realign": realign({chunk[0]: chunk_align(chunk[1])})} if chunk else None)
            objs.append(o)
        for p in src:
            rel = p.relative_to(ROOT)
            o = f"build/{rel.with_suffix('.o')}"
            fname = str(rel.relative_to("src").with_suffix("")).replace("\\", "/")
            srcrel = str(p.relative_to(ROOT / "src")).replace("\\", "/")
            n.build(o, "cc", str(rel), variables={"compile": compile_cmd(fname, srcrel, f"../{o}")},
                    implicit=[str(h.relative_to(ROOT)) for h in (ROOT / "src").glob("**/*.h")] +
                             [str(h.relative_to(ROOT)) for h in (ROOT / "include").glob("*.[hi]*")] +
                             # the .s files its INCLUDE_ASM/INCLUDE_RODATA pull in
                             [str(s.relative_to(ROOT)).replace("$", "$$") for s in  # _$_6BedPad.s
                              (ROOT / "asm/nonmatchings" / rel.relative_to("src").with_suffix("")).glob("*.s")])
            objs.append(o)
        elf = f"build/{BASENAME}.elf"
        n.build(elf, "ld", objs, variables={"map": f"{BASENAME}.map"},
                implicit=[f"build/{BASENAME}.ld", "build/cpp_syms.ld", "config/linker_extra.ld"])
        n.build(f"build/{BASENAME}.built.rom", "rom", elf)
        n.build("build/ok", "check", f"build/{BASENAME}.built.rom")
        n.default("build/ok")
        write_objdiff(n, src)


def objdiff_category(name):
    return "sdk" if name.startswith("sdk/") else "middleware" if name.startswith(("mw/", "rx/")) else "game"


def write_objdiff(n, src):
    """objdiff.json and the `objdiff` ninja target, for tools/objdiff_report.sh
    (decomp.dev's progress report; the layout follows Mikompilation/Himuro's
    configure.py, MIT). Per file of config/splits.tsv: the target object is
    its whole-file asm (asm/<file>.s) assembled; the base object, for a file
    with src/<file>.cpp, is that file compiled with -DPERMUTER, which empties
    INCLUDE_ASM and INCLUDE_RODATA (include/include_asm.h): a function still
    in asm (or kept as a NON_MATCHING attempt) is then missing from the base
    object instead of counting as matched because its bytes are the game's."""
    have_src = {str(p.relative_to(ROOT / "src").with_suffix("")).replace("\\", "/"): p for p in src}
    units, outs = [], []
    for *_, name, _conf in load_splits():
        whole = ROOT / "asm" / f"{name}.s"
        if not whole.exists():
            continue
        target = f"build/objdiff/target/{name}.o"
        n.build(target, "as", f"asm/{name}.s".replace("$", "$$"))
        outs.append(target)
        unit = {"name": name, "target_path": target}
        if name in have_src:
            base = f"build/objdiff/base/{name}.o"
            srcrel = str(have_src[name].relative_to(ROOT / "src")).replace("\\", "/")
            n.build(base, "cc", f"src/{srcrel}",
                    variables={"compile": compile_cmd(name, srcrel, f"../{base}", "-DPERMUTER")},
                    implicit=[str(h.relative_to(ROOT)) for h in (ROOT / "src").glob("**/*.h")] +
                             [str(h.relative_to(ROOT)) for h in (ROOT / "include").glob("*.[hi]*")])
            outs.append(base)
            unit["base_path"] = base
        unit["metadata"] = {"progress_categories": [objdiff_category(name)]}
        units.append(unit)
    n.build("objdiff", "phony", outs)
    doc = {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        "custom_make": "ninja",
        "custom_args": [],
        "build_target": False,
        "build_base": False,
        "watch_patterns": ["*.cpp", "*.h", "*.s"],
        "units": units,
        "progress_categories": [{"id": "game", "name": "Game code"},
                                {"id": "middleware", "name": "Middleware (i3d, RX)"},
                                {"id": "sdk", "name": "Sony SDK"}],
    }
    (ROOT / "objdiff.json").write_text(json.dumps(doc, indent=2) + "\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-split", action="store_true")
    ap.add_argument("--new", action="append", default=[], metavar="FILE",
                    help="start decompiling FILE (e.g. bed/bedpad): write src/FILE.cpp with INCLUDE_ASM")
    a = ap.parse_args()
    dupes = duplicate_symbols()
    if dupes:
        sys.exit("config/symbol_addrs_manual.txt has duplicate addresses or names "
                 "(a union merge conflict?):\n" + "\n".join(dupes))
    if a.new and a.no_split:
        sys.exit("--new needs splat: drop --no-split")
    known = {row[4] for row in load_splits()}
    for name in a.new:
        if name not in known:
            sys.exit(f"--new {name}: not a file in config/splits.tsv")
        if (ROOT / "src" / f"{name}.cpp").exists():
            sys.exit(f"--new {name}: src/{name}.cpp already exists")
    if not a.no_split:
        extract_rom()
        info = ps2elfinfo.Ps2Elf.get_info(ELF, ELF.read_bytes())
        write_config(info, set(a.new))
        sh(["splat", "split", str(CONFIG)])
        write_missing_rodata()
        align_jump_tables()
        jlabel_starts()
        align_auto()
        align_manual()
        for name in a.new:
            # splat writes absolute paths; the assembler searches from the repo root
            src = ROOT / "src" / f"{name}.cpp"
            src.write_text(src.read_text().replace(f'"{ROOT}/', '"').rstrip("\n") + "\n")
            print(f"Wrote src/{name}.cpp")
    write_asm_words()      # also without a split: the pieces may be newer
    write_ninja()
    print("Configured. Build and verify with: tools/dock ninja")


if __name__ == "__main__":
    main()
