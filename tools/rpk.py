#!/usr/bin/env python3
"""List or extract RTPK packs (docs/formats/rpk.md), nested packs included.

    tools/.venv/Scripts/python.exe tools/rpk.py <pack.rpk>              # list
    tools/.venv/Scripts/python.exe tools/rpk.py <pack.rpk> --out DIR    # extract (nested packs as folders)
    tools/.venv/Scripts/python.exe tools/rpk.py <pack.rpk> --find NAME  # print where a member is

Output goes where you say (keep it under build/: game data stays local).
"""
import argparse
import os
import struct


def members(d):
    magic, size, _, flags, align, n, name_size = struct.unpack_from("<4sihhhhi", d, 0)
    assert magic == b"RTPK", "not an RTPK pack"
    o = 0x20
    sizes = offs = None
    if flags & 1:
        sizes = struct.unpack_from(f"<{n}i", d, o)
        o += 4 * n
    if flags & 2:
        offs = struct.unpack_from(f"<{n}i", d, o)
        o += 4 * n
    bit = 0x10
    while flags & bit and bit < 0x4000:
        o += 2 * n
        bit <<= 1
    names = [f"{i:04d}" for i in range(n)]
    if flags & 0x8000:
        names = [x.decode("latin-1") for x in d[o:o + name_size].split(b"\0")[:n]]
        o += name_size
    if offs is None:            # consecutive files, each rounded up to align
        cur = (o + align - 1) // align * align
        offs = []
        for i in range(n):
            offs.append(cur)
            cur = (cur + sizes[i] + align - 1) // align * align
    if sizes is None:           # up to the next one
        ends = list(offs[1:]) + [size]
        sizes = [e - s for s, e in zip(offs, ends)]
    return [(names[i], offs[i], sizes[i]) for i in range(n)]


def walk(d, path=""):
    for name, off, size in members(d):
        sub = d[off:off + size]
        yield path + name, sub
        if sub[:4] == b"RTPK":
            yield from walk(sub, path + name + "/")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("pack")
    ap.add_argument("--out")
    ap.add_argument("--find")
    a = ap.parse_args()
    d = open(a.pack, "rb").read()
    for path, sub in walk(d):
        if a.find and a.find.lower() not in path.lower():
            continue
        print(f"{len(sub):>9,}  {sub[:4].hex()}  {path}")
        if a.out and sub[:4] != b"RTPK":
            dst = os.path.join(a.out, path)
            os.makedirs(os.path.dirname(dst) or a.out, exist_ok=True)
            open(dst, "wb").write(sub)


if __name__ == "__main__":
    main()
