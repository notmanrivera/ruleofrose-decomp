#!/usr/bin/env python3
"""vtable_check.py rorpc SLUS_214.48: classes whose vtable on the PC does not
call what the game's calls.

A class that src/ declares without one of its virtual functions compiles and
matches on the PS2, where the vtable is still the original's; on a PC the
compiler writes the vtable, and the call goes to the base class. This
compares each vtable the PC compiler emitted with the one of the same class
in the user's ELF, slot by slot. Exit 1 if any slot disagrees."""
import bisect
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")


class Elf32:
    def __init__(self, path):
        with open(path, "rb") as f:
            self.d = f.read()
        phoff, = struct.unpack_from("<I", self.d, 28)
        size, n = struct.unpack_from("<HH", self.d, 42)
        self.segs = []
        for i in range(n):
            t, off, va, _, fsz = struct.unpack_from("<5I", self.d, phoff + i * size)
            if t == 1:
                self.segs.append((va, off, fsz))

    def word(self, a):
        for va, off, n in self.segs:
            if va <= a and a + 4 <= va + n:
                return struct.unpack_from("<I", self.d, off + a - va)[0]
        return None


def gcc2_method(n):
    """(class, method) of a GCC 2 name such as render__7MagLifeP3Foo."""
    m = re.match(r"(\w+?)__(?:Q\d)?(\d+)(\w+)", n)
    return (m.group(3)[:int(m.group(2))], m.group(1)) if m else None


def main():
    pc, ps2 = Elf32(sys.argv[1]), Elf32(sys.argv[2])
    names = {}
    for f in ("symbols/symbol_addrs.txt", "config/symbol_addrs_manual.txt"):
        with open(os.path.join(ROOT, f), encoding="utf-8") as fh:
            for ln in fh:
                m = re.match(r"([^\s=/]+)\s*=\s*0x([0-9A-Fa-f]+);", ln)
                if m:
                    names.setdefault(int(m.group(2), 16), []).append(m.group(1))
    host, raw_at, sizes = {}, {}, {}
    out = subprocess.run(["nm", "-S", sys.argv[1]], stdout=subprocess.PIPE, text=True).stdout
    for ln in out.splitlines():
        p = ln.split()
        if len(p) >= 3:
            host.setdefault(p[-1], int(p[0], 16))
            if p[-2] in "tTwW":
                raw_at.setdefault(int(p[0], 16), []).append(p[-1])
            if len(p) == 4:
                sizes[p[-1]] = int(p[1], 16)
    dem = dict(zip(raw_at, subprocess.run(["c++filt"], input="\n".join(v[0] for v in raw_at.values()),
                                          stdout=subprocess.PIPE, text=True).stdout.splitlines()))
    # PS2 address -> PC functions, from the table guest_code_install uses.
    at, ps2_of = host["ror_guest_functions"], {}
    count = pc.word(host["ror_guest_function_count"])
    for i in range(count):
        ps2_of.setdefault(pc.word(at + 8 * i + 4), set()).add(pc.word(at + 8 * i))
    starts = sorted(names)
    bad = classes = 0
    for addr, syms in sorted(names.items()):
        cls = next((s[4:] for s in syms if s.startswith("_vt$")), None)
        if not cls:
            continue
        m = re.match(r"Q(\d)(.*)", cls)
        ztv = host.get("_ZTV" + (f"N{m.group(2)}E" if m else cls))
        if not ztv or ("_ZTV" + (f"N{m.group(2)}E" if m else cls)) not in sizes:
            continue
        n = sizes["_ZTV" + (f"N{m.group(2)}E" if m else cls)] // 4 - 2
        classes += 1
        i = slot = 0
        while i < n:
            theirs = ps2.word(addr + 8 + 8 * slot + 4)
            mine = pc.word(ztv + 8 + 4 * i)
            slot += 1
            their_names = names.get(theirs, ["%08X" % (theirs or 0)])
            if any(x.startswith("_$_") for x in their_names):
                i += 2
                continue
            i += 1
            if theirs in ps2_of.get(mine, ()):
                continue
            mine_name = dem.get(mine, "%08X" % (mine or 0))
            mine_method = tuple(mine_name.split("(")[0].split("::")[-2:])
            if any(gcc2_method(x) == mine_method for x in their_names):
                continue
            bad += 1
            print(f"{cls} slot {slot - 1}: the game calls {their_names[0]} ({theirs or 0:08X}), the PC {mine_name}")
    print(f"vtable_check: {classes} classes, {bad} slots that disagree")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())
