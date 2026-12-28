#!/usr/bin/env python3
"""guest_pointers.py LINKED_ELF [OUTPUT]: the places in the PS2's data that hold
an address, for a port whose copy of that data lies elsewhere.

LINKED_ELF is the matching build linked again with its relocations kept:

    mips-linux-gnu-ld -EL --emit-relocs <the arguments of build.ninja's rule ld>

The linker knows each word that it filled with an address. Those that come from
our C++ are certain; in the parts still in assembly the disassembler chose, and
it can take a number for a name or a name for a number. Hence the doubts.

One line per place, `address kind`, no game data:
    data    points at data
    code    at a function (or, for a switch's table, into one)
    data?   the same as `data`, but its low half is zero: perhaps a number
    maybe   not a relocation, and equal to the address of a symbol: perhaps a pointer
"""
import sys

from elftools.elf.elffile import ELFFile

DATA, DATA_END, CODE, CODE_END = 0x00295F00, 0x00307FFC, 0x00100000, 0x00291230
R_MIPS_32 = 2


def pointers(elf):
    """{address: value} of the words in the initialised data that hold one."""
    out, odd = {}, []
    segments = [s for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]

    def word(at):
        for s in segments:
            if s["p_vaddr"] <= at < s["p_vaddr"] + s["p_filesz"]:
                k = at - s["p_vaddr"]
                return int.from_bytes(s.data()[k:k + 4], "little")
        return None

    for sec in elf.iter_sections():
        if sec["sh_type"] not in ("SHT_REL", "SHT_RELA"):
            continue
        for r in sec.iter_relocations():
            at = r["r_offset"]
            if not DATA <= at < DATA_END:
                continue
            if r["r_info_type"] == R_MIPS_32:
                out[at] = word(at)
            else:
                odd.append((at, r["r_info_type"]))
    return out, odd


def main():
    with open(sys.argv[1], "rb") as f:
        elf = ELFFile(f)
        found, odd = pointers(elf)
        symbols = {s["st_value"] for s in elf.get_section_by_name(".symtab").iter_symbols()}
        seg = next(s for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"
                   and s["p_vaddr"] <= DATA < s["p_vaddr"] + s["p_filesz"])
        data, base = seg.data(), seg["p_vaddr"]
    lines, other = [], []
    for at, to in sorted(found.items()):
        if to is None or not CODE <= to < 0x02000000:
            other.append((at, to))
            continue
        lines.append("%08X %s" % (at, "code" if to < CODE_END else "data" if to & 0xFFFF else "data?"))
    for at in range(DATA, DATA_END, 4):
        if at not in found:
            v = int.from_bytes(data[at - base:at - base + 4], "little")
            if v in symbols and CODE <= v < 0x00829000:
                lines.append("%08X maybe" % at)
    lines.sort()
    text = "# Made by port/tools/guest_pointers.py. Do not edit.\n" + "\n".join(lines) + "\n"
    if len(sys.argv) > 2:
        with open(sys.argv[2], "w", newline="\n") as f:
            f.write(text)
    kinds = [l.split()[1] for l in lines]
    print(", ".join("%d %s" % (kinds.count(k), k) for k in ("data", "code", "data?", "maybe"))
          + "; left out: %d with a value outside memory, %d of another kind" % (len(other), len(odd)))
    for at, to in other[:20]:
        print("  %08X holds %s" % (at, to if to is None else "%08X" % to))


if __name__ == "__main__":
    main()
