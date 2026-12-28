#!/usr/bin/env python3
"""The PS Vita package's icon, from the program's own (port/res/rorpc.ico).

    vita_icon.py OUT.png

The Vita installs a package only if its icon is a PNG of 128 x 128 with a
palette, as in vitasdk's samples. No library is needed: the picture's colours
are cut into boxes, each at the middle of its longest side, until there are 256.
"""
import os
import struct
import sys
import zlib

SIDE = 128
ICO = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "res", "rorpc.ico")


def read_icon(path):
    """The rows of the icon's 128 x 128 picture, as (r, g, b)."""
    with open(path, "rb") as f:
        data = f.read()
    count = struct.unpack_from("<H", data, 4)[0]
    for i in range(count):
        side, _, _, _, _, bits, _, at = struct.unpack_from("<BBBBHHII", data, 6 + 16 * i)
        if side == SIDE and bits == 32 and data[at:at + 4] == b"\x28\0\0\0":
            break
    else:
        sys.exit(f"{path}: no {SIDE} x {SIDE} picture of 32 bits")
    pixels = data[at + 40:at + 40 + 4 * SIDE * SIDE]
    rows = []
    for y in reversed(range(SIDE)):         # a bitmap starts at the bottom
        row = []
        for x in range(SIDE):
            b, g, r, a = pixels[4 * (y * SIDE + x):4 * (y * SIDE + x) + 4]
            row.append((r * a // 255, g * a // 255, b * a // 255))
        rows.append(row)
    return rows


def palette_of(colours, size):
    """Up to `size` colours that stand for all, and which one each gets."""
    def side(box):
        spans = [max(c[k] for c in box) - min(c[k] for c in box) for k in range(3)]
        return max(spans), spans.index(max(spans))

    boxes = [sorted(colours)]
    while len(boxes) < size:
        boxes.sort(key=side)
        span, k = side(boxes[-1])
        if not span:
            break
        box = sorted(boxes.pop(), key=lambda c: (c[k], c))
        boxes += [box[:len(box) // 2], box[len(box) // 2:]]
    palette = [tuple(sum(c[k] for c in box) // len(box) for k in range(3)) for box in boxes]
    return palette, {c: i for i, box in enumerate(boxes) for c in box}


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    rows = read_icon(ICO)
    palette, index = palette_of({c for row in rows for c in row}, 256)
    palette += [(0, 0, 0)] * (256 - len(palette))

    def chunk(name, data):
        return struct.pack(">I", len(data)) + name + data + struct.pack(">I", zlib.crc32(name + data))

    raw = b"".join(b"\0" + bytes(index[c] for c in row) for row in rows)
    with open(sys.argv[1], "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", SIDE, SIDE, 8, 3, 0, 0, 0))
                + chunk(b"PLTE", b"".join(bytes(c) for c in palette)) + chunk(b"IDAT", zlib.compress(raw, 9))
                + chunk(b"IEND", b""))


if __name__ == "__main__":
    main()
