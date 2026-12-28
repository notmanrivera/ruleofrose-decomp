#!/usr/bin/env python3
"""A copy of a C source whose decimal float constants are cut as ee-gcc 2.96 cuts them.

  cut_constants.py in.c out.c
  cut_constants.py --table in.c...    constant, the bits it gets, those of the nearest float

The PS2's compiler cuts a constant's bits towards zero (docs/DECOMPILING.md, "Float
constants are cut off"); every compiler of today takes the nearest float. The copy has
each one as the hexadecimal float with the cut bits, which any compiler takes exactly.
"""
import re
import struct
import sys
from fractions import Fraction

# A comment or a string (kept), a word or a number that is not a decimal float (kept), or one.
TOKEN = re.compile(r'''/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'
    |(?P<float>(?<![\w.])(?:\d+\.\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?|\d+[eE][+-]?\d+)[fF]?(?![\w.]))
    |\.?\w+''', re.S | re.X)


def cut(text):
    """The largest float that is not above the decimal constant, as (mantissa, exponent)."""
    value = Fraction(text.rstrip("fF"))
    if not value:
        return 0, 0
    exponent = 0
    while value >= 1 << 24:
        value /= 2
        exponent += 1
    while value < 1 << 23:
        value *= 2
        exponent -= 1
    if not -149 <= exponent <= 104:
        sys.exit(f"cut_constants.py: {text} is no normal float")
    return int(value), exponent


def bits(number):
    mantissa, exponent = number
    return mantissa and (exponent + 150) << 23 | mantissa & 0x7FFFFF


def main():
    if sys.argv[1] == "--table":
        for path in sys.argv[2:]:
            for m in TOKEN.finditer(open(path, encoding="latin-1").read()):
                if m["float"]:
                    near = struct.unpack("<I", struct.pack("<f", float(m["float"].rstrip("fF"))))[0]
                    print(f"{path.split('/')[-1]:16} {m['float']:18} {bits(cut(m['float'])):08X} {near:08X}")
        return
    text = open(sys.argv[1], encoding="latin-1").read()
    text = TOKEN.sub(lambda m: "0x%Xp%df" % cut(m["float"]) if m["float"] else m[0], text)
    with open(sys.argv[2], "w", encoding="latin-1", newline="\n") as f:
        f.write(f'#line 1 "{sys.argv[1]}"\n{text}')


main()
