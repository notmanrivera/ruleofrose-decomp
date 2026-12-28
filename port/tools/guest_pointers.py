#!/usr/bin/env python3
"""guest_pointers.py LINKED_ELF [OUTPUT]: the places in the PS2's data that hold
an address, for a port whose copy of that data lies elsewhere.

LINKED_ELF is the matching build linked again with its relocations kept:

    mips-linux-gnu-ld -EL --emit-relocs <the arguments of build.ninja's rule ld>

The linker knows each word that it filled with an address, so nothing is
guessed from a value: a number that only looks like an address is not here,
unless the disassembly had already taken it for a name.

One line per place, `address kind`, no game data: `data` points at data, `code`
at a function (or, for a switch's table, into one).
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
        found, odd = pointers(ELFFile(f))
    lines, other = [], []
    for at, to in sorted(found.items()):
        if to is None or not CODE <= to < 0x02000000:
            other.append((at, to))
            continue
        lines.append("%08X %s" % (at, "code" if to < CODE_END else "data"))
    text = "# Made by port/tools/guest_pointers.py. Do not edit.\n" + "\n".join(lines) + "\n"
    if len(sys.argv) > 2:
        with open(sys.argv[2], "w", newline="\n") as f:
            f.write(text)
    print("%d pointers: %d to code, %d to data; %d with a value outside memory; %d of another kind"
          % (len(lines), sum(l.endswith("code") for l in lines), sum(l.endswith("data") for l in lines), len(other), len(odd)))
    for at, to in other[:20]:
        print("  %08X holds %s" % (at, to if to is None else "%08X" % to))


if __name__ == "__main__":
    main()
