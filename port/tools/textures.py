#!/usr/bin/env python3
"""The textures of a room, from your own disc, by the names --improve textures wants.

    python port/tools/textures.py --iso RuleOfRose.iso --list
    python port/tools/textures.py --iso RuleOfRose.iso --room au_vipwa --out DIR
    python port/tools/textures.py --iso RuleOfRose.iso --all-rooms --group FIX --group DOOR --out DIR

A room is a map unit of DATA/BG/MAPUNIT.BIN (docs/formats/mapunit.md). Writes
DIR/NAME.png as --dump-textures does (alpha: 128 is solid) and DIR/names.tsv
with what the disc calls each. --group takes one of DATA/CH/CHARA.RPK's: FIX, DOOR
and ITEM are furniture, doors and things; the rest, people and animals. They are the game's: do not commit or publish them.
Needs numpy and Pillow.
"""
import argparse
import multiprocessing
import os
import struct
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../tools"))
from rpk import members  # noqa: E402


def find_file(f, path):
    """(offset, size) of a file of an ISO 9660 image."""
    f.seek(16 * 2048)
    at, size = struct.unpack_from("<I4xI", f.read(2048), 156 + 2)
    for part in path.upper().split("/"):
        f.seek(at * 2048)
        d = f.read(size)
        o = 0
        while o < len(d):
            n = d[o]
            if n == 0:
                o = (o // 2048 + 1) * 2048
                continue
            if d[o + 33:o + 33 + d[o + 32]].decode("latin-1").split(";")[0].upper() == part:
                at, size = struct.unpack_from("<I4xI", d, o + 2)
                break
            o += n
        else:
            raise SystemExit(f"{path}: not in the disc")
    return at * 2048, size


def colours(raw, kind):
    """RGBA of 16, 24 or 32-bit colours, as the GS reads them with TEXA 0/0x80."""
    if kind == 3:
        return np.frombuffer(raw, np.uint8).reshape(-1, 4).copy()
    if kind == 2:
        c = np.frombuffer(raw, np.uint8).reshape(-1, 3)
        return np.concatenate([c, np.full((len(c), 1), 128, np.uint8)], 1)
    v = np.frombuffer(raw, "<u2").astype(np.uint32)
    return np.stack([(v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3, (v >> 15) * 128], 1).astype(np.uint8)


def tim2(d):
    """The first picture of a TIM2 file, as height x width x RGBA."""
    assert d[:4] == b"TIM2", "not TIM2"
    o = 128 if d[5] else 16
    _, clut_size, image_size, head, ncol, _, _, clut_type, kind, w, h = struct.unpack_from("<IIIHHBBBBHH", d, o)
    image = d[o + head:o + head + image_size]
    if kind <= 3:
        return colours(image[:w * h * (kind + 1)], kind).reshape(h, w, 4)
    index = np.frombuffer(image, np.uint8)
    if kind == 4:
        index = np.stack([index & 15, index >> 4], 1).reshape(-1)
    at = o + head + image_size
    bits = clut_type & 63
    c = colours(d[at:at + ncol * (bits + 1)], bits)
    if not clut_type & 0x80 and ncol >= 32:                 # CSM1: rows of 8 trade places
        n = np.arange(ncol)
        c = c[(n & ~0x18) | (n & 8) << 1 | (n & 16) >> 1]
    return c[index[:w * h]].reshape(h, w, 4)


def name_of(rgba):
    """new_name() of port/src/host/newtex.cpp."""
    h, w = rgba.shape[:2]
    if (rgba[..., 3] == rgba[0, 0, 3]).all():
        rgba = rgba.copy()
        rgba[..., 3] = 128
    m = (1 << 64) - 1
    v = 0xCBF29CE484222325 ^ (w << 32 | h)
    for p in np.ascontiguousarray(rgba).view("<u4").reshape(-1).tolist():
        v = ((v ^ p) * 0x100000001B3) & m
        v ^= v >> 29
    return "%016x" % v


def pictures(d, where):
    """(where, name, file) of every TIM2 in a pack, and in the packs inside it."""
    for n, o, s in members(d):
        x = d[o:o + s]
        if x[:4] == b"TIM2":
            yield where, n, x
        elif x[:4] == d[:4]:
            yield from pictures(x, where + "/" + n.split(".")[0])


def write(job):
    """Writes the pictures of a pack; the lines of names.tsv."""
    iso, at, size, where, out = job
    with open(iso, "rb") as f:
        f.seek(at)
        d = f.read(size)
    lines = []
    for where, n, x in pictures(d, where):
        rgba = tim2(x)
        name = name_of(rgba)
        path = os.path.join(out, name + ".png")
        if not os.path.exists(path):
            part = f"{path}.{os.getpid()}"
            Image.fromarray(rgba, "RGBA").save(part, "PNG")
            try:
                os.replace(part, path)
            except PermissionError:             # another process is writing the same one
                os.remove(part)
        lines.append(f"{name}\t{where}\t{n}\t{rgba.shape[1]}x{rgba.shape[0]}\n")
    return lines


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso", required=True)
    ap.add_argument("--list", action="store_true", help="the rooms' names")
    ap.add_argument("--room", action="append", default=[])
    ap.add_argument("--all-rooms", action="store_true")
    ap.add_argument("--group", action="append", default=[])
    ap.add_argument("--out")
    a = ap.parse_args()
    with open(a.iso, "rb") as f:
        base, _ = find_file(f, "DATA/BG/MAPUNIT.BIN")
        f.seek(base)
        units = {n.split(".")[0]: (o, s) for n, o, s in members(f.read(0x1800))}
        if a.list or not (a.room or a.all_rooms or a.group):
            print("\n".join(units))
            return
        jobs = [(a.iso, base + units[r][0], units[r][1], r, a.out) for r in (units if a.all_rooms else a.room)]
        base, _ = find_file(f, "DATA/CH/CHARA.RPK")
        f.seek(base)
        for group, o, _ in members(f.read(0x800)):
            if group in a.group:
                f.seek(base + o)
                jobs += [(a.iso, base + o + at, size, f"{group}/{n}", a.out) for n, at, size in members(f.read(0x4000))]
    os.makedirs(a.out, exist_ok=True)
    with open(os.path.join(a.out, "names.tsv"), "w", encoding="utf-8") as t, multiprocessing.Pool(max(1, os.cpu_count() // 2)) as pool:
        for lines in pool.imap(write, jobs):
            t.writelines(lines)


if __name__ == "__main__":
    main()
