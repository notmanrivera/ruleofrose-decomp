#!/usr/bin/env python3
"""The linker script of the Windows build: ld's own, with the PS2's RAM first.

The program is linked at 0x00100000 and its first section, `.guest`, takes
the PS2's RAM, so Windows gives the game those addresses before it places
anything of its own there (the thread blocks are at 0x00200000 otherwise).

    pe_script.py <ld> <output>
"""
import re
import subprocess
import sys


def main():
    ld, out = sys.argv[1:]
    text = subprocess.run([ld, "--verbose"], check=True, capture_output=True, text=True).stdout
    script = re.split(r"^=+$", text, flags=re.M)[1]
    script, n = re.subn(
        r"^  \.text +__image_base__ \+ \(.*\) :", "  .guest __image_base__ + __section_alignment__ : { *(.guest) }\n"
        "  .text BLOCK(__section_alignment__) :", script, flags=re.M)
    if n != 1:
        sys.exit("pe_script.py: ld's script does not start as expected")
    with open(out, "w") as f:
        f.write(script)


if __name__ == "__main__":
    main()
