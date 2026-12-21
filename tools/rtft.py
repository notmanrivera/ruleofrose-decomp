#!/usr/bin/env python3
"""Read and check RTFT bitmap fonts (fnt16US.bin, fnt20US.bin; docs/formats/rtft.md).

    tools/.venv/Scripts/python.exe tools/rtft.py <font.bin>...              # check
    tools/.venv/Scripts/python.exe tools/rtft.py <font.bin> --show "Rose"   # draw glyphs as text
    tools/.venv/Scripts/python.exe tools/rtft.py <font.bin> --png out.png   # the whole sheet
    (fonts come out of DATA/MNURPK/*.RPK: tools/rpk.py <pack> --find fnt --out DIR)

The full-width (Shift-JIS) block's code ranges are not in the font but in the
executable (D_002B8DE8, read by func_001C0534); --elf reads them from it.
"""
import argparse
import struct
import sys

SJIS_TABLE = 0x002B8DE8


class Font:
    def __init__(self, d, sjis_ranges=None, skew=0):
        self.d = d
        self.skew = skew  # fnt20US.bin's bitmaps read right one byte later (docs/formats/rtft.md)
        (magic, self.size, self.flags, count, self.cell_w, self.cell_h, self.bpp,
         code, unk18, metric, bmp) = struct.unpack_from("<4sIIHBBB3xiiii", d, 0)
        assert magic == b"RTFT", "magic"
        assert self.size == len(d), "size field = file size"
        assert unk18 == 0
        top = self.flags >> 24
        self.count_all = count
        # FntCanvas init (func_001BEBEC): the full-width block is not in the code table
        self.count = count - (0x1130 if top & 2 else 0) - (0xDE0 if top & 4 else 0)
        base = 4                                       # table offsets count from +4
        self.code = base + code if code else None
        self.metric = base + metric if metric else None
        self.bmp = base + bmp if bmp else None
        bits = self.cell_w * self.bpp
        self.row = (bits >> 3) + (1 if bits & 7 else 0)
        self.glyph = self.row * self.cell_h
        codes = struct.unpack_from(f"<{self.count}H", d, self.code)
        assert list(codes) == sorted(codes), "code table sorted (bsearch)"
        self.codes = codes
        assert self.code + 2 * self.count <= self.bmp, "code table before the bitmaps"
        assert self.bmp + self.glyph * count <= (self.metric or len(d)), "bitmaps fit"
        if self.metric:
            assert self.metric + 2 * count <= len(d), "metrics fit"
        self.ranges = sjis_ranges

    def index(self, ch):
        """Glyph index of a character code, as func_001BFFCC finds it."""
        if self.flags & 0x06000000 and ch > 0x813F and self.ranges:
            total = 0
            for start, num in self.ranges:
                if start <= ch < start + num:
                    i = self.count + total + ch - start
                    return i if i < self.count_all else -1   # beyond the font's blocks
                total += num
            return -1
        try:
            return self.codes.index(ch)
        except ValueError:
            return -1

    def bitmap(self, i):
        o = self.bmp + self.skew + i * self.glyph
        g = self.d[o:o + self.glyph]
        rows = []
        for y in range(self.cell_h):
            r = g[y * self.row:(y + 1) * self.row]
            bits = "".join(f"{b:08b}" for b in r) if self.bpp == 1 else "".join(
                f"{b & 15:x}{b >> 4:x}" for b in r)
            rows.append(bits[:self.cell_w])
        return rows

    def width(self, i):
        return self.d[self.metric + 2 * i + 1] if self.metric and i >= 0 else self.cell_w


def elf_ranges(path):
    from elftools.elf.elffile import ELFFile
    e = ELFFile(open(path, "rb"))
    for seg in e.iter_segments():
        lo, n = seg["p_vaddr"], seg["p_filesz"]
        if lo <= SJIS_TABLE < lo + n:
            data = seg.data()[SJIS_TABLE - lo:]
            out, i = [], 1      # 8-byte entries (start, ?, count, ?); entry 0 skipped, a 0 start ends it
            while True:
                start, _, num, _ = struct.unpack_from("<4H", data, 8 * i)
                if start == 0:
                    return out
                out.append((start, num))
                i += 1
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("fonts", nargs="+")
    ap.add_argument("--elf", default="disc/SLUS_214.48")
    ap.add_argument("--show")
    ap.add_argument("--png")
    ap.add_argument("--skew", type=int, default=0, help="bitmap start offset (1 for fnt20US.bin)")
    a = ap.parse_args()
    try:
        ranges = elf_ranges(a.elf)
    except OSError:
        ranges = None
    bad = 0
    for p in a.fonts:
        try:
            f = Font(open(p, "rb").read(), ranges, a.skew)
        except AssertionError as e:
            print(f"{p}: FAIL {e}")
            bad += 1
            continue
        full = f.count_all - f.count
        extra = ""
        if ranges:
            extra = f"; executable's Shift-JIS ranges: {len(ranges)}, {sum(n for _, n in ranges):#x} glyphs"
        print(f"{p}: {f.cell_w}x{f.cell_h} {f.bpp} bpp, {f.count_all} glyphs ({f.count} by code table "
              f"{f.codes[0]:#x}..{f.codes[-1]:#x}, {full:#x} full-width), flags {f.flags:#010x}, "
              f"metrics {'yes' if f.metric else 'no'}{extra}")
        if a.show:
            for ch in a.show:
                raw = ch.encode("cp932")                # the game's text is Shift-JIS
                i = f.index(raw[0] if len(raw) == 1 else raw[0] << 8 | raw[1])
                print(f"'{ch}' glyph {i} width {f.width(i)}")
                if i >= 0:
                    for r in f.bitmap(i):
                        print("   " + r.replace("0", ".").replace("1", "#"))
        if a.png:
            import zlib
            cols = 64
            rows_n = (f.count_all + cols - 1) // cols
            W, H = cols * f.cell_w, rows_n * f.cell_h
            img = bytearray(W * H)
            for i in range(f.count_all):
                for y, r in enumerate(f.bitmap(i)):
                    for x, c in enumerate(r):
                        if c not in "0.":
                            img[(i // cols * f.cell_h + y) * W + i % cols * f.cell_w + x] = 255
            raw = b"".join(b"\0" + bytes(img[y * W:(y + 1) * W]) for y in range(H))

            def chunk(t, b):
                return struct.pack(">I", len(b)) + t + b + struct.pack(">I", zlib.crc32(t + b))
            open(a.png, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", W, H, 8, 0, 0, 0, 0))
                                    + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
