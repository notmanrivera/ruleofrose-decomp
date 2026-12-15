#!/usr/bin/env python3
"""Make ee-gcc 2.96's cc1plus independent of the host's heap addresses.

    python3 docker/eegcc296_heapfix.py /compilers/ps2

The bug (docs/EE_GCC_TECHNIQUES.md, "Host heap addresses"): in
mips_legitimate_address_p (config/mips/mips.c, gcc snapshot 2000-10-03), a
(plus reg CONSTANT) address is legal only if

    (!TARGET_64BIT || INTVAL (xplus1) > 0)

The R5900 is TARGET_64BIT, so INTVAL reads 8 bytes. A CONST_INT has them.
Every other rtx holds a 4-byte pointer in that field, which is 8 bytes wide
(on an i386 host an rtunion is 8 bytes: HOST_WIDE_INT is long long), so the
high half is whatever the GGC page held there before; rtx_alloc clears only
the header. When that stale word is negative the address is refused, combine
does not fold `sym+off($reg)`, and the function comes out different. It can
be an old pointer, negative on a 64-bit host where a 32-bit process gets
addresses near 0xF7000000, or the high word of an old negative CONST_INT,
on any host. Which stale word lands under which rtx follows the file's whole
allocation history, so a rename in a header changes unrelated functions
(task 16's "interning").

On the hosts SCE built the game on (heap below 0x80000000; fresh pages are
zero) that word was nearly always >= 0: the address was legal. Every matched
function agrees: refusing SYMBOL_REF/CONST/HIGH changes 157 of them,
refusing everything but CONST_INT 256, and none needs a refusal. The fix
makes the compiler decide "legal" on any host: for any xplus1 but CONST_INT
the address is legal; a CONST_INT still goes through the original test (its
8 bytes are real).

Writes, next to the stock tree:
  ee-gcc2.96         patched in place: always legal (the build's compiler)
  ee-gcc2.96-stock   untouched copy, for A/B checks
  ee-gcc2.96-rejsym  SYMBOL_REF/CONST/HIGH always refused (diagnostic only)
  ee-gcc2.96-rejall  everything but CONST_INT refused (diagnostic only)
  ee-gcc2.96-force   ee-gcc2.96 run under gdb with tools/la_force_gdb.py when
                     /work/build/la_force.txt exists: refuses the symbols it
                     names (diagnostic only, tools/la_force.py)

Each file is checked by SHA-256 before and after; a second run is a no-op.
"""
import hashlib
import shutil
import sys
from pathlib import Path

CC1 = "lib/gcc-lib/ee/2.96-ee-001003-1/cc1plus"
BASE = 0x08048000                       # vaddr of file offset 0 (first PT_LOAD)
SITE = 0x0821B842                       # mov 0x8(%ebx),%eax: the high half of INTVAL
CAVE = 0x08225D3C                       # build_mips16_function_stub: only for -mips16

STOCK_SHA = "560e6f276134d109e2b4c05ee9c72d4f9215ffc86d784eb4491a3dadf316bf9a"
ORIG = bytes.fromhex("8b4308" "85c0" "7f08" "7525" "837b0400" "741f")
# cmpl $CONST_INT,-4(%ebp) (code1); jne ok|reject; then the original test
# for a CONST_INT, which here is never 0 (SMALL_INT took those):
#   mov 8(%ebx),%eax; test; jns ok; jmp reject
ACCEPT = bytes.fromhex("837dfc3f" "7509" "8b4308" "85c0" "7902" "eb1f")
REJALL = bytes.fromhex("837dfc3f" "7528" "8b4308" "85c0" "7902" "eb1f")
# rejsym: jmp to a cave that refuses SYMBOL_REF (76), CONST (66), HIGH (143)
# and runs the original test for the others.
REJSYM_SITE = b"\xe9" + (CAVE - (SITE + 5)).to_bytes(4, "little", signed=True) + b"\x90" * 10
REJSYM_CAVE = bytes.fromhex(
    "8b45fc" "83f84c" "7420" "83f842" "741b" "3d8f000000" "7414"
    "8b4308" "85c0" "7f08" "750b" "837b0400" "7405"
    "e9ed5affff" "e9075bffff")

VARIANTS = {
    # name: (site bytes, cave bytes or None, sha256 of the result)
    "ee-gcc2.96": (ACCEPT, None, "11b95a17e5bbfd5988e47d44617acc7f4cd4e7bf0100c4bd51d4cdb7c83a17f1"),
    "ee-gcc2.96-rejall": (REJALL, None, "533c4ed5074991ba996b1b5feb7ae889e44c9bbafa8c85ddd4b4a1e022d046c2"),
    "ee-gcc2.96-rejsym": (REJSYM_SITE, REJSYM_CAVE, "e481a943f01b88cba4d2b51c1badaeb0d5111e41283abee2ef2a3a81dc97fb8a"),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def patched(stock, site, cave):
    """The stock cc1plus bytes with one variant applied."""
    d = bytearray(stock)
    at = SITE - BASE
    if bytes(d[at:at + len(ORIG)]) != ORIG:
        raise ValueError("unexpected bytes at mips_legitimate_address_p+0x276")
    d[at:at + len(site)] = site
    if cave:
        c = CAVE - BASE
        d[c:c + len(cave)] = cave
    return bytes(d)


FORCE_WRAPPER = """#!/bin/sh
# ee-gcc2.96-force (docker/eegcc296_heapfix.py): the build's cc1plus, run
# under gdb with tools/la_force_gdb.py while a spec file exists.
d=$(dirname "$0")
spec=${LA_FORCE_SPEC:-/work/build/la_force.txt}
if [ -s "$spec" ]; then
  LA_FORCE_SPEC=$spec exec gdb -q -batch -nx -x "${LA_FORCE_GDB:-/work/tools/la_force_gdb.py}" --args "$d/cc1plus.real" "$@" >/dev/null
fi
exec "$d/cc1plus.real" "$@"
"""


def main(root):
    root = Path(root)
    stock_dir = root / "ee-gcc2.96-stock"
    if not stock_dir.exists():
        shutil.copytree(root / "ee-gcc2.96", stock_dir, symlinks=True)
    stock = (stock_dir / CC1).read_bytes()
    if sha(stock) != STOCK_SHA:
        sys.exit(f"{stock_dir / CC1}: not the stock cc1plus (sha256 {sha(stock)})")
    for name, (site, cave, want) in VARIANTS.items():
        d = root / name
        if not d.exists():
            shutil.copytree(stock_dir, d, symlinks=True)
        out = patched(stock, site, cave)
        if sha(out) != want:
            sys.exit(f"{name}: patched cc1plus has sha256 {sha(out)}, expected {want}")
        (d / CC1).write_bytes(out)
        (d / CC1).chmod(0o755)
        print(f"{name}: {want[:16]}")
    force = root / "ee-gcc2.96-force"
    if not force.exists():
        shutil.copytree(stock_dir, force, symlinks=True)
    real = force / (CC1 + ".real")
    real.write_bytes(patched(stock, ACCEPT, None))
    real.chmod(0o755)
    (force / CC1).write_text(FORCE_WRAPPER)
    (force / CC1).chmod(0o755)
    print("ee-gcc2.96-force: wrapper")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "/compilers/ps2")
