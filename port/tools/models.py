#!/usr/bin/env python3
"""A room with rounder furniture for --improve models, from your own disc.

    python port/tools/models.py --iso RuleOfRose.iso --room au_vipwa --list
    python port/tools/models.py --iso RuleOfRose.iso --room au_vipwa --out models \\
        --blender BLENDER --round au_vipwa_isu [--round NAME:LEVEL ...]

A room is a map unit (docs/formats/mapunit.md); its model has one mesh for each
material (--list: their names and triangles). --round takes the ones to round
(refine.py, in Blender 4.0): LEVEL 1 makes about 4 triangles of each, 2 (the
default) about 16. "--round NAME:0" writes a mesh again as it was, a test of
roommodel.py. Writes OUT/ROOM.rpk, a copy of the whole room: it is the game's, do
not commit or publish it. Needs numpy and Pillow.
"""
import argparse
import os
import struct
import subprocess
import sys
import tempfile

import numpy as np

from roommodel import Model
from textures import find_file, members


def replace_member(d, index, data):
    """The RTPK pack with other data for a file. The next ones move by multiples of 64."""
    flags, head, n = struct.unpack_from("<3h", d, 0xA)
    assert flags & 2, "a pack without offsets"
    where = head + (4 * n if flags & 1 else 0)      # the offsets go after the sizes, if any
    offsets = list(struct.unpack_from(f"<{n}i", d, where))
    at = offsets[index]
    end = at + members(d)[index][2]
    after = min([o for o in offsets if o > at], default=None)
    grown = 0
    if after is not None:
        assert after >= end
        grown = -(-(at + len(data) - after) // 64) * 64
        out = d[:at] + data
        out += bytes(after + grown - len(out)) + d[after:]
    else:
        out = d[:at] + data + bytes(-(at + len(data)) % 64)
    out = bytearray(out)
    offsets = [o + grown if o > at else o for o in offsets]
    struct.pack_into("<i", out, 4, len(out))
    if flags & 1:
        struct.pack_into("<i", out, head + 4 * index, len(data))
    struct.pack_into(f"<{n}i", out, where, *offsets)
    return bytes(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso", required=True)
    ap.add_argument("--room", required=True)
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--round", action="append", default=[], metavar="NAME[:LEVEL]")
    ap.add_argument("--blender", default="blender")
    ap.add_argument("--out", default="models")
    a = ap.parse_args()
    with open(a.iso, "rb") as f:
        base, _ = find_file(f, "DATA/BG/MAPUNIT.BIN")
        f.seek(base)
        _, o, s = next(m for m in members(f.read(0x1800)) if m[0].split(".")[0] == a.room)
        f.seek(base + o)
        unit = f.read(s)
    _, o, s = members(unit)[0]
    pack = unit[o:o + s]
    _, o, s = members(pack)[1]
    model = Model(pack[o:o + s])
    names = [n.split("__", 1)[-1] for n in model.materials()]
    if a.list:
        for i, n in enumerate(names):
            print(f"{len(model.triangles(i)):6} {n}")
        return
    want = {}
    for r in a.round:
        n, _, level = r.partition(":")
        want[names.index(n)] = int(level or 2)
    new = {i: model.triangles(i) for i in want}
    with tempfile.TemporaryDirectory() as tmp:
        for level in sorted(set(want.values()) - {0}):
            mine = {str(i): new[i] for i in want if want[i] == level}
            src, dst = os.path.join(tmp, "in.npz"), os.path.join(tmp, f"out{level}.npz")
            np.savez(src, **mine)
            here = os.path.dirname(os.path.abspath(__file__))
            r = subprocess.run([a.blender, "-b", "-P", os.path.join(here, "refine.py"), "--", src, dst, str(level)],
                               capture_output=True, text=True, errors="replace")
            if not os.path.exists(dst):
                sys.exit("Blender failed:\n" + (r.stdout + r.stderr)[-3000:])
            with np.load(dst) as z:
                new.update({int(k): z[k] for k in z.files})
    for i, t in new.items():
        print(f"{names[i]}: {len(model.triangles(i))} -> {len(t)} triangles")
        model.replace(i, t)
    os.makedirs(a.out, exist_ok=True)
    out = replace_member(unit, 0, replace_member(pack, 1, model.done()))
    with open(os.path.join(a.out, a.room + ".rpk"), "wb") as f:
        f.write(out)
    print(f"{a.room}.rpk: {len(unit)} -> {len(out)} bytes")


if __name__ == "__main__":
    main()
