#!/usr/bin/env python3
"""vu_dis.py SLUS_214.48 OUTPUT: the listing of i3d's VU1 program, from the user's ELF.

The output is the game's code: never commit it. Addresses are of micro memory,
in pairs of instructions, as VIF's MSCAL and the branches count them.
"""
import struct
import sys

BC = "xyzw"
FMAC = {0x28: "ADD", 0x2C: "SUB", 0x2A: "MUL", 0x29: "MADD", 0x2D: "MSUB", 0x2B: "MAX", 0x2F: "MINI"}
FMAC_IQ = {0x20: "ADDq", 0x21: "MADDq", 0x22: "ADDi", 0x23: "MADDi", 0x24: "SUBq", 0x25: "MSUBq", 0x26: "SUBi",
           0x27: "MSUBi", 0x1C: "MULq", 0x1D: "MAXi", 0x1E: "MULi", 0x1F: "MINIi", 0x2E: "OPMSUB"}
FMAC_BC = ["ADD", "SUB", "MADD", "MSUB", "MAX", "MINI", "MUL"]
ACC_BC = {0: "ADDA", 1: "SUBA", 2: "MADDA", 3: "MSUBA", 6: "MULA"}
CONV = {4: ("ITOF0", "ITOF4", "ITOF12", "ITOF15"), 5: ("FTOI0", "FTOI4", "FTOI12", "FTOI15")}
ACC = {0x20: "ADDAq", 0x21: "MADDAq", 0x22: "ADDAi", 0x23: "MADDAi", 0x24: "SUBAq", 0x25: "MSUBAq", 0x26: "SUBAi",
       0x27: "MSUBAi", 0x28: "ADDA", 0x29: "MADDA", 0x2C: "SUBA", 0x2D: "MSUBA", 0x2A: "MULA", 0x1C: "MULAq",
       0x1E: "MULAi"}


def fields(w):
    d = "".join(c for c, b in zip("xyzw", (24, 23, 22, 21)) if w >> b & 1)
    return d, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31


def upper(w):
    d, t, s, r = fields(w)
    op = w & 0x3F
    fl = "".join(c for c, b in zip("IEMDT", (31, 30, 29, 28, 27)) if w >> b & 1)
    fl = " [%s]" % fl if fl else ""
    if op < 0x1C:
        return "%s%s.%s vf%02d, vf%02d, vf%02d%s" % (FMAC_BC[op >> 2], BC[op & 3], d, r, s, t, BC[op & 3]) + fl
    if op in FMAC:
        return "%s.%s vf%02d, vf%02d, vf%02d" % (FMAC[op], d, r, s, t) + fl
    if op in FMAC_IQ:
        n = FMAC_IQ[op]
        return ("%s.%s vf%02d, vf%02d, " % (n, d, r, s) + ("vf%02d" % t if n == "OPMSUB" else n[-1].upper())) + fl
    if op >= 0x3C:
        x = (w >> 4 & 0x7C) | (w & 3)
        k, b = x >> 2, x & 3
        if k in ACC_BC:
            return "%s%s.%s ACC, vf%02d, vf%02d%s" % (ACC_BC[k], BC[b], d, s, t, BC[b]) + fl
        if k in CONV:
            return "%s.%s vf%02d, vf%02d" % (CONV[k][b], d, t, s) + fl
        if x == 0x1D:
            return "ABS.%s vf%02d, vf%02d" % (d, t, s) + fl
        if x == 0x1F:
            return "CLIP vf%02d, vf%02dw" % (s, t) + fl
        if x == 0x2E:
            return "OPMULA ACC, vf%02d, vf%02d" % (s, t) + fl
        if x == 0x2F:
            return "nop" + fl
        if x in ACC:
            n = ACC[x]
            return "%s.%s ACC, vf%02d, %s" % (n, d, s, n[-1].upper() if n[-1] in "iq" else "vf%02d" % t) + fl
    return "?%08X" % w


def lower(w, at):
    d, t, s, r = fields(w)
    op = w >> 25
    i11 = (w & 0x7FF) - ((w & 0x400) << 1)
    i15 = (w >> 10 & 0x7800) | (w & 0x7FF)
    to = "%03X" % ((at + 1 + i11) & 0x7FF)
    v, b, a = "vi%02d" % (t & 15), "vi%02d" % (s & 15), "vi%02d" % (r & 15)
    if op == 0x00: return "LQ.%s vf%02d, %d(%s)" % (d, t, i11, b)
    if op == 0x01: return "SQ.%s vf%02d, %d(%s)" % (d, s, i11, v)
    if op == 0x04: return "ILW.%s %s, %d(%s)" % (d, v, i11, b)
    if op == 0x05: return "ISW.%s %s, %d(%s)" % (d, v, i11, b)
    if op in (8, 9): return "%s %s, %s, %d" % (("IADDIU", "ISUBIU")[op & 1], v, b, i15)
    if op in (0x10, 0x11, 0x12, 0x13): return "%s vi01, %06X" % (("FCEQ", "FCSET", "FCAND", "FCOR")[op & 3], w & 0xFFFFFF)
    if op in (0x14, 0x15, 0x16, 0x17):
        return "%s %s, %03X" % (("FSEQ", "FSSET", "FSAND", "FSOR")[op & 3], v, (w >> 10 & 0x800) | (w & 0x7FF))
    if op in (0x18, 0x1A, 0x1B): return "%s %s, %s" % ({0x18: "FMEQ", 0x1A: "FMAND", 0x1B: "FMOR"}[op], v, b)
    if op == 0x1C: return "FCGET %s" % v
    if op == 0x20: return "B %s" % to
    if op == 0x21: return "BAL %s, %s" % (v, to)
    if op == 0x24: return "JR %s" % b
    if op == 0x25: return "JALR %s, %s" % (v, b)
    if op in (0x28, 0x29): return "%s %s, %s, %s" % (("IBEQ", "IBNE")[op & 1], v, b, to)
    if op in (0x2C, 0x2D, 0x2E, 0x2F): return "%s %s, %s" % (("IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ")[op & 3], b, to)
    if op == 0x40:
        f = w & 0x3F
        if f in (0x30, 0x31, 0x34, 0x35):
            return "%s %s, %s, %s" % ({0x30: "IADD", 0x31: "ISUB", 0x34: "IAND", 0x35: "IOR"}[f], a, b, v)
        if f == 0x32: return "IADDI %s, %s, %d" % (v, b, (r & 15) - (r & 16))
        x = (w >> 4 & 0x7C) | (w & 3)
        fs, ft = BC[w >> 21 & 3], BC[w >> 23 & 3]
        if x == 0x30: return "nop" if not d or (t == 0) else "MOVE.%s vf%02d, vf%02d" % (d, t, s)
        if x == 0x31: return "MR32.%s vf%02d, vf%02d" % (d, t, s)
        if x == 0x34: return "LQI.%s vf%02d, (%s++)" % (d, t, b)
        if x == 0x35: return "SQI.%s vf%02d, (%s++)" % (d, s, v)
        if x == 0x36: return "LQD.%s vf%02d, (--%s)" % (d, t, b)
        if x == 0x37: return "SQD.%s vf%02d, (--%s)" % (d, s, v)
        if x == 0x38: return "DIV Q, vf%02d%s, vf%02d%s" % (s, fs, t, ft)
        if x == 0x39: return "SQRT Q, vf%02d%s" % (t, ft)
        if x == 0x3A: return "RSQRT Q, vf%02d%s, vf%02d%s" % (s, fs, t, ft)
        if x == 0x3B: return "WAITQ"
        if x == 0x3C: return "MTIR %s, vf%02d%s" % (v, s, fs)
        if x == 0x3D: return "MFIR.%s vf%02d, %s" % (d, t, b)
        if x == 0x3E: return "ILWR.%s %s, (%s)" % (d, v, b)
        if x == 0x3F: return "ISWR.%s %s, (%s)" % (d, v, b)
        if x in (0x40, 0x41, 0x42, 0x43): return "%s vf%02d%s" % (("RNEXT", "RGET", "RINIT", "RXOR")[x & 3], s, fs)
        if x == 0x64: return "MFP.%s vf%02d, P" % (d, t)
        if x == 0x68: return "XTOP %s" % v
        if x == 0x69: return "XITOP %s" % v
        if x == 0x6C: return "XGKICK %s" % b
        if x == 0x7B: return "WAITP"
        e = {0x70: "ESADD", 0x71: "ERSADD", 0x72: "ELENG", 0x73: "ERLENG", 0x74: "EATANxy", 0x75: "EATANxz",
             0x76: "ESUM", 0x78: "ESQRT", 0x79: "ERSQRT", 0x7A: "ERCPR", 0x7C: "ESIN", 0x7D: "EATAN", 0x7E: "EEXP"}
        if x in e: return "%s P, vf%02d%s" % (e[x], s, fs if x >= 0x78 else "")
    return "?%08X" % w


def programs(d):
    """(file place, micro address, pairs) of each MPG in the ELF that holds a program."""
    o = 0
    while o < len(d) - 8:
        w, = struct.unpack_from("<I", d, o)
        n = (w >> 16) & 255 or 256
        if (w >> 24) & 0x7F == 0x4A and (w & 0xFFFF) <= 0x7FF and o + 4 + n * 8 <= len(d) and n >= 8:
            up = struct.unpack_from("<%dI" % (2 * n), d, o + 4)[1::2]
            if sum((u >> 25) & 3 == 0 for u in up) >= 0.98 * n and sum(u & 0x7FF == 0x2FF for u in up) >= n * 0.05:
                yield o + 4, w & 0xFFFF, n
                o += 4 + n * 8
                continue
        o += 4


def main():
    d = open(sys.argv[1], "rb").read()
    mem, vu1 = {}, True
    for o, at, n in programs(d):
        if at == 0 and mem:         # the first of VU0's
            break
        for i in range(n):
            mem[at + i] = struct.unpack_from("<II", d, o + 8 * i)
    text, wanted = {}, set()
    for at, (lo, up) in sorted(mem.items()):
        u = upper(up)
        l = "I = %g" % struct.unpack("<f", struct.pack("<I", lo))[0] if up >> 31 else lower(lo, at)
        text[at] = (u, l)
        if l[0] in "BI" and l.split()[0] in ("B", "BAL", "IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ"):
            wanted.add(int(l.split()[-1], 16))
    with open(sys.argv[2], "w", newline="\n") as f:
        last = -1
        for at, (u, l) in text.items():
            if at != last + 1:
                f.write("\n")
            last = at
            f.write("%s%03X  %-34s %s\n" % ("L" if at in wanted else " ", at, u, l))
    print("%d pairs, %d targets of branches, %d unknown" % (len(text), len(wanted), sum("?" in a + b for a, b in text.values())))


if __name__ == "__main__":
    main()
