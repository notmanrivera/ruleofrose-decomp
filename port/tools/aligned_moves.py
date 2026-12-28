#!/usr/bin/env python3
"""Instructions of the game's x86 objects that need a multiple of 16.

    port/tools/aligned_moves.py BUILD_DIR [--objdump OBJDUMP]

The game copies 16 bytes to and from places that the PC does not align (the EE's
`lq` ignores the low bits of an address), and Windows and callbacks may come in
with any stack. So with ROR_GAME_SSE its code must have no movaps, movdqa or
arithmetic with 16 bytes of memory, other than constants, which the compiler
aligns itself. Prints those there are; exit code 1 if any.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

# Those that take 16 bytes and may start anywhere, or take fewer.
FREE = re.compile(r"v?(mov(u|l|h|s|d$|q$|dqu)|lddqu|cvt|u?comis|pinsr|pextr|insertps|extractps"
                  r"|(add|sub|mul|div|sqrt|min|max|round|rcp|rsqrt|cmp\w*)s[sd]$)")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("build")
    ap.add_argument("--objdump", default="objdump")
    a = ap.parse_args()
    objects = [p for p in Path(a.build, "CMakeFiles/ror_game.dir").rglob("*") if p.suffix in (".o", ".obj")]
    if not objects:
        sys.exit(f"{a.build}: no objects of ror_game")
    bad = sse = 0
    for p in sorted(objects):
        out = subprocess.run([a.objdump, "-d", "-C", "--no-show-raw-insn", str(p)], check=True,
                             capture_output=True, text=True).stdout
        fn = "?"
        for line in out.splitlines():
            m = re.match(r"[0-9a-f]+ <(.*)>:$", line)
            if m:
                fn = m[1]
                continue
            code = line.split("\t", 1)[1].split(None, 1) if "\t" in line else []
            if len(code) < 2 or "%xmm" not in code[1]:
                continue
            sse += 1
            if "(" in code[1] and not FREE.match(code[0]):
                bad += 1
                print(f"{p.name}: {fn}: {' '.join(code)}")
    print(f"{len(objects)} objects, {sse} instructions with SSE registers, {bad} that need a multiple of 16")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
