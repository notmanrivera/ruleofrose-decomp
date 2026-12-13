#!/usr/bin/env python3
"""Boot-test NON_MATCHING drafts in the real game (phase 3, step S2).

    tools/dock python3 tools/nm_overlay.py game/gamman:func_001C1B48 [file:sym ...]
    tools/dock python3 tools/nm_overlay.py --none        # the harness alone

Builds build/nm/run/SLUS_214.48: the matching ELF, unchanged, plus a "cave"
after .bss holding each draft, and the draft's original function entry
replaced by `j <draft>; nop`. Every caller (same file, vtables, function
pointers) then runs the draft. The heap base in crt0 moves past the cave
(SetupHeap(_end, ...) at 0x1001D0). Boot it with PCSX2:

    pcsx2-qt -elf build/nm/run/SLUS_214.48 -- <your Rule of Rose.iso>

How a draft is built: its file is compiled with -DNON_MATCHING
-ffunction-sections, every global it defines is made weak and the draft
renamed __nm_<sym>, then linked with --just-symbols=<game ELF>: calls to
other functions and data bind to the game's copies; only the draft, the
file's static functions and its .rodata/.data/.bss land in the cave.
A draft that reads a function-local static gets its own copy (flagged).
No game data is written anywhere but build/.

Proof that a draft runs: build again with --poison (a break at its first
instruction). If that copy hangs where the plain one goes on, the game
reached the draft. First result (2026-12-12): game/gamman func_001C1B48
(56 of 271 instructions differ) runs at boot and the game reaches the
intro movie.

Beyond the title screen (tools/nm_pad.py, tools/nm_state.py):

    tools/dock python3 tools/nm_overlay.py --none --pad --reserve 0x80000
    tools/dock python3 tools/nm_overlay.py --pad first_room.txt --reserve 0x80000 game/gamman:func_001C1B48

--pad puts a pad hook in front of the cave (a page for its code, one for
its state and script, a ring for recordings) and points BedPad::update's
one `jal scePad2Read` at it: scripted input, recording, and a freeze at a
given pad read, with no gamepad. --reserve makes the cave a fixed size, so
_end and the heap are the same in every build: a savestate made with the
harness alone takes any draft build (nm_state.py patch). Both write
<out>.json, the layout the runner reads.
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import configure  # noqa: E402
import nm_pad  # noqa: E402
import nm_state  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402

# NM_GAME: a frozen copy (nm_boot.py sets it), so a build running meanwhile
# cannot change the ELF under it (2026-12-13: half-written reads skipped 201 drafts)
GAME = ROOT / os.environ.get("NM_GAME", "build/SLUS_214.48.elf")
OUT = ROOT / "build/nm"
BSS_END = 0x00828E94          # _end of the matching build
# Every reference to _end but crt0's BSS clear moves past the cave, or the
# heap and the game's memory manager overwrite it (found 2026-12-12: a
# correct draft crashed until 0x105BF4 and 0x2DE164 moved too).
END_HI_LO = [(0x001001D0, 0x001001D8, 4),   # crt0: SetupHeap(_end, ...), $a0
             (0x00105BF4, 0x00105BF8, 1)]   # unk/001056E8, $at
END_WORDS = [0x002DE164]                    # libkernl glue: .word _end
DUMMY = 0x04000000            # unused sections go here and are not loaded


def sh(cmd, cwd=ROOT):
    r = subprocess.run(cmd, shell=True, cwd=cwd, capture_output=True, text=True)
    if r.returncode:
        sys.exit(f"failed: {cmd}\n{r.stdout}{r.stderr}")
    return r.stdout


def game_symbols():
    with open(GAME, "rb") as f:
        e = ELFFile(f)
        return {s.name: (s["st_value"], s["st_size"]) for s in e.get_section_by_name(".symtab").iter_symbols()
                if s.name and s["st_info"]["type"] in ("STT_FUNC", "STT_NOTYPE")}


# ee-gcc 2.96's assembler (GNU as 2.10-ee) writes a call to, or the address
# of, a global that the same object defines relative to that symbol's
# section: `jal func_X` becomes R_MIPS_26 against .text.func_X (an
# INCLUDE_ASM piece: against .text), `%hi(D_X)` against .data. The name is
# gone before --just-symbols can bind it to the game, so the draft called
# the object's own copy, which only .nm_dummy holds (0x04000000, never
# loaded: a TLB miss), or used the cave's copy of a variable. A weak symbol
# keeps its name in the relocation, so every global of the object, the
# labels of its INCLUDE_ASM pieces included, is declared weak in the
# compiler's output before it is assembled; objcopy --weaken then changes
# nothing, and every name binds to the game's copy. Found 2026-12-13: each
# of the 15 breaks-boot drafts of notes/BOOT_TEST.md called a function of
# its own file this way (main: func_002043DC, its first call). ee-gcc 3.2's
# assembler (mw/i3d) keeps the names already; the weak lines are harmless.
GLOBL = re.compile(r"^\s*\.globl\s+([\w$.]+)", re.M)
INCLUDE = re.compile(r'^\s*\.include\s+"([^"]+)"', re.M)
ASM_LABEL = re.compile(r"^\s*(?:glabel|alabel|ehlabel|dlabel)\s+([\w$.]+)\s*(,\s*\w+)?\s*$", re.M)


def weaken_globals(text, read_include):
    """Compiler output `text` with a `.weak` line for each global it defines,
    its own (`.globl`) and those of the files it .includes (glabel, alabel,
    ehlabel, dlabel with the default global visibility). read_include(path)
    gives an included file's text, or None."""
    names = GLOBL.findall(text)
    for path in INCLUDE.findall(text):
        inc = read_include(path)
        if inc:
            names += [m.group(1) for m in ASM_LABEL.finditer(inc)
                      if not m.group(2) or m.group(2).lstrip(", \t") == "global"]
    return text + "".join(f"\t.weak\t{n}\n" for n in dict.fromkeys(names))


def read_include(path):
    p = ROOT / path
    return p.read_text(encoding="utf8", errors="replace") if p.is_file() else None


def build_object(name, syms, game=()):
    """build/nm/obj/<name>.w.o: the file with drafts on, globals weak, each
    draft renamed __nm_<sym>; and the sections the cave must hold. `game`:
    the game's symbol names (a function the file defines that the game lacks,
    a new helper or an inline the game never emits out of line, must be in
    the cave: its weak copy would otherwise land in the unloaded dummy)."""
    obj = OUT / "obj" / (name.replace("/", "_") + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    asm = obj.with_suffix(".s")
    # -S after the -c of compile_cmd: the driver stops at the assembly text
    cmd = configure.compile_cmd(name, name + ".cpp", str(asm), "-DNON_MATCHING -ffunction-sections -S")
    sh(cmd, cwd=ROOT / "src")
    asm.write_text(weaken_globals(asm.read_text(encoding="utf8", errors="replace"), read_include), encoding="utf8")
    comp, flags = configure.toolchain(name)
    sh(f"ee-cc {comp} {flags} -x assembler -c {asm} -o {obj}", cwd=ROOT / "src")
    sh(f"mips-linux-gnu-strip {obj} -N dummy-symbol-name && python3 tools/fix_hi16.py {obj}")
    with open(obj, "rb") as f:
        e = ELFFile(f)
        names = [s.name for s in e.iter_sections()]
        st = e.get_section_by_name(".symtab")
        local_funcs = {s.name for s in st.iter_symbols()
                       if s["st_info"]["type"] == "STT_FUNC" and s["st_info"]["bind"] == "STB_LOCAL"}
        defined = {s.name for s in st.iter_symbols() if s["st_shndx"] != "SHN_UNDEF"}
        new_funcs = [e.get_section(s["st_shndx"]).name for s in st.iter_symbols()
                     if s["st_info"]["type"] == "STT_FUNC" and s["st_info"]["bind"] != "STB_LOCAL"
                     and isinstance(s["st_shndx"], int) and s.name not in game and s.name not in syms]
    keep = []
    for s in syms:
        if s not in defined:
            sys.exit(f"{name}: {s} is not defined with -DNON_MATCHING (no draft of that name?)")
        if ".text." + s not in names:
            sys.exit(f"{name}: no section .text.{s} (compiler ignored -ffunction-sections?)")
        keep.append(".text." + s)
    keep += [".text." + f for f in local_funcs if ".text." + f in names]
    keep += cave_sections(new_funcs, keep)
    wobj = obj.with_suffix(".w.o")
    ren = " ".join(f"--redefine-sym {s}=__nm_{s}" for s in syms)
    sh(f"mips-linux-gnu-objcopy {ren} --weaken {obj} {wobj}")
    data = [n for n in names if n.startswith((".data", ".bss", ".sdata", ".sbss")) ]
    return wobj, keep, data


def cave_sections(new_funcs, keep):
    """The sections of the functions the game lacks (new_funcs: their
    section names), once each and not already kept. Only a function's own
    section (-ffunction-sections or a linkonce one) can move to the cave: a
    shared .text would carry the whole file's code with it."""
    out = []
    for n in new_funcs:
        if n.startswith((".text.", ".gnu.linkonce.t.")) and n not in keep and n not in out:
            out.append(n)
        elif not n.startswith((".text.", ".gnu.linkonce.t.")):
            sys.exit(f"a function the game lacks is in {n}, not in a section of its own")
    return out


def unloaded_calls(syms, game):
    """Global functions of the cave link the game lacks and the cave does
    not hold: a call to one jumps into the unloaded dummy. ({name: (address,
    type, bind)}; a local left in the dummy is one no kept code calls.)"""
    return sorted(n for n, (a, t, b) in syms.items()
                  if t == "STT_FUNC" and b != "STB_LOCAL" and a >= DUMMY and n not in game)


def link(objs, cave, game=()):
    """Link the cave at `cave`; return (bytes, end, {sym: address})."""
    lines = ["SECTIONS {", f"  . = 0x{cave:08X};", "  .nm_text : {"]
    for o, keep, _ in objs:
        lines += [f"    {o.name}({k})" for k in keep]
    lines += ["  }",
              # linkonce copies by kind too: an orphan section would land
              # after __nm_end, outside the loaded cave and on the heap
              "  .nm_rodata ALIGN(16) : { *(.rodata*) *(.gnu.linkonce.r.*) }",
              "  .nm_data ALIGN(16) : { *(.data*) *(.sdata*) *(.gnu.linkonce.d.*) *(.gnu.linkonce.s.*) }",
              "  .nm_bss ALIGN(16) : { *(.bss*) *(.sbss*) *(COMMON) *(.gnu.linkonce.b.*) *(.gnu.linkonce.sb.*) }",
              "  __nm_end = ALIGN(16);",
              f"  .nm_dummy 0x{DUMMY:08X} : {{ *(.text*) *(.gnu.linkonce.t.*) *(.ctors*) *(.dtors*)"
              " *(.gcc_except_table*) *(.eh_frame*) }",
              "  /DISCARD/ : { *(.reginfo) *(.mdebug*) *(.comment) *(.note*) *(.pdr) *(.gnu.attributes) *(.MIPS.*) }",
              "}"]
    ld = OUT / "nm.ld"
    ld.write_text("\n".join(lines) + "\n")
    elf = OUT / "cave.elf"
    # The script names each object as it is given here: ld matches a script's
    # file name against the command line's by text, and an object named
    # differently there (an absolute path) is loaded a second time, with its
    # own .rodata/.data in the cave and a second copy of every function.
    files = " ".join(o.name for o, _, _ in objs)
    sh(f"cd {OUT / 'obj'} && mips-linux-gnu-ld -EL -T {ld} --just-symbols={GAME} -o {elf} {files}")
    with open(elf, "rb") as f:
        e = ELFFile(f)
        tab = {s.name: (s["st_value"], s["st_info"]["type"], s["st_info"]["bind"])
               for s in e.get_section_by_name(".symtab").iter_symbols() if s.name}
        syms = {n: a for n, (a, _, _) in tab.items()}
        lost = unloaded_calls(tab, game)
        if lost:
            sys.exit("not in the game nor in the cave: " + ", ".join(lost))
        end = syms["__nm_end"]
        blob = bytearray(end - cave)
        for sec in e.iter_sections():
            a = sec["sh_addr"]
            if cave <= a < end and sec["sh_type"] == "SHT_PROGBITS":
                d = sec.data()
                blob[a - cave:a - cave + len(d)] = d
    return bytes(blob), end, syms


def hi_lo(v):
    return ((v + 0x8000) >> 16) & 0xFFFF, v & 0xFFFF


def write_elf(patches, cave, blob, path):
    """The game's PT_LOAD segments with `patches` ({addr: word}) applied,
    plus one segment for the cave; no section headers."""
    with open(GAME, "rb") as f:
        e = ELFFile(f)
        entry, eflags = e["e_entry"], e["e_flags"]
        segs = [(p["p_vaddr"], bytearray(p.data()), p["p_memsz"], p["p_flags"])
                for p in e.iter_segments() if p["p_type"] == "PT_LOAD"]
    for addr, word in patches.items():
        for va, data, _, _ in segs:
            if va <= addr < va + len(data):
                struct.pack_into("<I", data, addr - va, word)
                break
        else:
            sys.exit(f"patch address {addr:08X} not in a loaded segment")
    if blob:
        segs.append((cave, bytearray(blob), len(blob), 7))
    n = len(segs)
    off = 52 + 32 * n
    hdr = bytearray()
    body = bytearray()
    for va, data, memsz, flags in segs:
        pad = (-(off + len(body))) % 16
        body += b"\0" * pad
        hdr += struct.pack("<8I", 1, off + len(body), va, va, len(data), memsz, flags, 16)
        body += data
    ident = b"\x7fELF\x01\x01\x01" + b"\0" * 9
    eh = ident + struct.pack("<HHIIIIIHHHHHH", 2, 8, 1, entry, 52, 0, eflags, 52, 32, n, 40, 0, 0)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(eh + hdr + body)


def pad_call_site():
    """The one `jal scePad2Read` in BedPad::update (pad reads go through it)."""
    lo, hi = nm_pad.BEDPAD_UPDATE
    want = nm_pad.call_word(nm_pad.SCE_PAD2_READ)
    hits = [a for a in range(lo, hi, 4) if read_word(a) == want]
    if len(hits) != 1:
        sys.exit(f"expected one jal scePad2Read in BedPad::update, found {len(hits)}")
    return hits[0]


def read_word(addr):
    with open(GAME, "rb") as f:
        for p in ELFFile(f).iter_segments():
            if p["p_type"] == "PT_LOAD" and p["p_vaddr"] <= addr < p["p_vaddr"] + p["p_filesz"]:
                return struct.unpack_from("<I", p.data(), addr - p["p_vaddr"])[0]
    sys.exit(f"{addr:08X} not loaded")


def parse_drafts(items):
    """{file: [symbol]} from file:symbol items, positional or --list: both
    may name the file as src/<file>.cpp."""
    byfile = {}
    for d in items:
        f, s = d.split(":", 1)
        byfile.setdefault(f.removeprefix("src/").removesuffix(".cpp"), []).append(s)
    return byfile


def unpatchable(sym, gsyms):
    """Why the entry of `sym` cannot take the two-word jump, or None. An
    alternate entry (alabel: size 0) or a function shorter than 8 bytes
    would have the jump written over the code after it."""
    if sym not in gsyms:
        return "not in the game's symbol table"
    if gsyms[sym][1] < 8:
        return f"is {gsyms[sym][1]} bytes in the game (an alternate entry?): the jump needs 8"
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("drafts", nargs="*", help="file:symbol, e.g. game/gamman:func_001C1B48")
    ap.add_argument("--none", action="store_true", help="no draft: only rewrite the ELF (harness test)")
    ap.add_argument("--poison", action="store_true",
                    help="put a break at the first draft's first instruction: if the game then hangs, the draft runs")
    ap.add_argument("--list", help="file with file:symbol drafts, whitespace separated")
    ap.add_argument("--skip-bad", action="store_true", help="skip files that do not compile instead of stopping")
    ap.add_argument("--pad", nargs="?", const="", metavar="SCRIPT",
                    help="install the pad hook (tools/nm_pad.py); with a script, replay it")
    ap.add_argument("--record", metavar="SYNC", nargs="?", const="@area",
                    help="with --pad: record reads, each with the word at SYNC (default @area)")
    ap.add_argument("--freeze-at", type=lambda x: int(x, 0), default=0,
                    help="with --pad: spin at this pad read until released over PINE")
    ap.add_argument("--reserve", type=lambda x: int(x, 0), default=0,
                    help="fixed cave size in bytes: _end, and so the heap, the same in every build")
    ap.add_argument("-o", default=str(OUT / "run/SLUS_214.48"))
    a = ap.parse_args()
    if (a.record or a.freeze_at) and a.pad is None:
        ap.error("--record and --freeze-at need --pad")
    if a.record and a.pad:
        ap.error("--record replaces the script: give --pad alone")
    if not a.drafts and not a.none and not a.list:
        ap.error("give file:symbol drafts, or --none")
    if not GAME.exists():
        sys.exit("build/SLUS_214.48.elf missing: run the matching build first")
    gsyms = game_symbols()
    if gsyms.get("_end", (BSS_END,))[0] != BSS_END:
        sys.exit(f"the game's _end is {gsyms['_end'][0]:08X}, not BSS_END {BSS_END:08X}: "
                 "update BSS_END and check END_HI_LO / END_WORDS")
    byfile = parse_drafts(a.drafts + (Path(a.list).read_text().split() if a.list else []))
    cave = (BSS_END + 15) & ~15
    patches, blob, end, layout = {}, b"", cave, {}
    base = cave                       # where the loaded cave image starts
    harness = b""
    rows = []
    if a.pad is not None:
        base = (cave + 0xFFF) & ~0xFFF
        steps = nm_pad.parse_script(open(a.pad).read()) if a.pad else []
        sync = 0
        if a.record:
            sync = nm_pad.NAMED[a.record] if a.record.startswith("@") else int(a.record, 16)
        mode = nm_pad.MODE_RECORD if a.record else (nm_pad.MODE_REPLAY if steps else nm_pad.MODE_PASS)
        harness = nm_pad.harness(base, steps, mode, a.freeze_at, sync)
        if gsyms.get("scePad2Read", (nm_pad.SCE_PAD2_READ,))[0] != nm_pad.SCE_PAD2_READ:
            sys.exit("scePad2Read is not where tools/nm_pad.py expects it")
        site = pad_call_site()
        patches[site] = nm_pad.call_word(base)
        layout.update(harness=base, state=base + nm_pad.H_STATE, ring=base + nm_pad.H_RING,
                      ring_cap=nm_pad.RING_CAP, pad_call=site, mode=mode, freeze_at=a.freeze_at,
                      sync=sync, steps=len(steps))
        print(f"pad hook {base:08X} (call at {site:08X}), {len(steps)} script steps, mode {mode}")
    drafts_at = base + len(harness)
    end = drafts_at
    csyms = {}
    if byfile:
        objs = []
        for f, ss in list(byfile.items()):
            ss = [s for s in ss if not (why := unpatchable(s, gsyms)) or print(f"SKIP {f}:{s} {why}")]
            try:
                objs.append(build_object(f, ss, gsyms))
                byfile[f] = ss
            except SystemExit as e:
                if not a.skip_bad:
                    raise
                print(f"SKIP {f}: {str(e).splitlines()[0][:200]}")
                del byfile[f]
        blob, end, csyms = link(objs, drafts_at, gsyms)
        # one counting stub per draft: the original entry jumps to it, it
        # adds 1 to the draft's counter word and jumps on to the draft
        drafts = [(f, s) for f, ss in byfile.items() for s in ss]
        stubs = (end + 15) & ~15
        counters = stubs + 24 * len(drafts)
        end = (counters + 4 * len(drafts) + 15) & ~15
        blob = bytearray(blob) + bytes(end - drafts_at - len(blob))
        for i, (f, s) in enumerate(drafts):
            orig, size = gsyms[s]
            tgt, st, cnt = csyms["__nm_" + s], stubs + 24 * i, counters + 4 * i
            chi, clo = hi_lo(cnt)
            code = [0x3C010000 | chi, 0x8C390000 | clo, 0x27390001, 0xAC390000 | clo,
                    0x08000000 | ((tgt >> 2) & 0x03FFFFFF), 0]
            struct.pack_into("<6I", blob, st - drafts_at, *code)
            patches[orig] = 0x08000000 | ((st >> 2) & 0x03FFFFFF)
            patches[orig + 4] = 0
            rows.append(f"{f}\t{s}\t{orig:08X}\t{tgt:08X}\t{cnt:08X}")
            layout.setdefault("drafts", {})[f"{f}:{s}"] = {"game": orig, "size": size, "draft": tgt, "counter": cnt}
            print(f"{f}:{s}  game {orig:08X} (0x{size:X} B) -> draft {tgt:08X}, counter {cnt:08X}")
        blob = bytes(blob)
        for o, _, data in objs:
            if data:
                print(f"  note: {o.name} has {', '.join(data)}: a draft using a local static gets its own copy")
    if a.poison and blob:
        first = csyms["__nm_" + next(s for ss in byfile.values() for s in ss)]
        blob = bytearray(blob)
        struct.pack_into("<I", blob, first - drafts_at, 0x0000000D)
        blob = bytes(blob)
    blob = harness + blob
    if a.reserve:
        if end > cave + a.reserve:
            sys.exit(f"cave needs {end - cave:#x} bytes, --reserve is {a.reserve:#x}")
        end = (cave + a.reserve + 15) & ~15
    hi, lo = hi_lo(end)
    ohi, olo = hi_lo(BSS_END)
    for la, aa, r in END_HI_LO:
        lui_op, addiu_op = 0x3C000000 | (r << 16), 0x24000000 | (r << 21) | (r << 16)
        if read_word(la) != lui_op | ohi or read_word(aa) != addiu_op | olo:
            sys.exit(f"_end reference not where expected at {la:08X}")
        patches[la], patches[aa] = lui_op | hi, addiu_op | lo
    for w in END_WORDS:
        if read_word(w) != BSS_END:
            sys.exit(f"_end word not where expected at {w:08X}")
        patches[w] = end
    write_elf(patches, base, blob, Path(a.o))
    Path(a.o + ".drafts.tsv").write_text("".join(r + chr(10) for r in rows))
    crc = nm_state.elf_crc(Path(a.o).read_bytes())
    layout.update(cave=cave, base=base, drafts_at=drafts_at, end=end, reserve=a.reserve, crc=crc)
    Path(a.o + ".json").write_text(json.dumps(layout, indent=1, sort_keys=True) + "\n")
    print(f"cave {cave:08X}..{end:08X} ({len(blob)} B loaded from {base:08X}), heap from {end:08X}; "
          f"wrote {a.o} (CRC {crc:08X}) and {a.o}.json")


if __name__ == "__main__":
    main()
