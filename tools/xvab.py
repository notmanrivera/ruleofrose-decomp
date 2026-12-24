#!/usr/bin/env python3
"""Read and check XVAB sound banks (DATA/SND/XV/*.SE, docs/formats/xvab.md).

    tools/.venv/Scripts/python.exe tools/xvab.py <bank.se>...          # check, one line per bank
    tools/.venv/Scripts/python.exe tools/xvab.py <bank.se> --dump      # every table
    tools/.venv/Scripts/python.exe tools/xvab.py <bank.se> --wav DIR   # each sample as a .wav (SPU2-ADPCM decoded)

Every claim in the format note is an assertion here: a bank that breaks one
fails the check, so the note is only as true as this passes on the disc.
"""
import argparse
import os
import struct
import sys
import wave

CHUNKS = ["HEAD", "TGIF", "TGPG", "TGSP", "SEIF", "SEGP", "SERQ", "SESQ", "VELT", "PANT", "LFOT"]
SPU_RATE = 48000
# SESQ event lengths, opcode included (every sequence on the US disc parses)
EVENT_LEN = {0x04: 7, 0x44: 7, 0x45: 3}


class Bank:
    def __init__(self, data):
        self.d = data
        magic, self.version, zero, self.header_size = struct.unpack_from("<4sHHI", data, 0)
        assert magic == b"XVAB", "magic"
        assert zero == 0
        self.chunks = {}
        o = 12
        while o < self.header_size:
            tag, size = struct.unpack_from("<4sI", data, o)
            self.chunks[tag.decode("ascii")] = (o + 8, size)
            o += 8 + size
        assert o == self.header_size, f"chunks end at {o:#x}, header says {self.header_size:#x}"
        assert list(self.chunks) == CHUNKS, f"chunk order {list(self.chunks)}"
        h, n = self.chunks["HEAD"]
        assert n == 0x1C
        self.head = struct.unpack_from("<7I", data, h)
        # HEAD: unknown (0x100 on every bank), body size, then the data offsets
        # of TGIF, SEIF, VELT, PANT, LFOT
        assert self.head[2] == self.chunks["TGIF"][0]
        assert self.head[3] == self.chunks["SEIF"][0]
        assert self.head[4] == self.chunks["VELT"][0]
        assert self.head[5] == self.chunks["PANT"][0]
        assert self.head[6] == self.chunks["LFOT"][0]
        self.body = data[(self.header_size + 15) & ~15:]
        assert self.head[1] == len(self.body), "body size"
        self._tones()
        self._effects()

    def table(self, name):
        """A chunk that is a u32 count then count u32 absolute offsets."""
        o, size = self.chunks[name]
        count = struct.unpack_from("<I", self.d, o)[0]
        assert size == 4 + 4 * count, f"{name} size"
        return list(struct.unpack_from(f"<{count}I", self.d, o + 4))

    def _tones(self):
        """TGIF: offsets of the tone groups (in TGPG); a group: u8 1, u8 0x20,
        u16 count, u32 offset of its first 36-byte tone (in TGSP)."""
        self.groups = []
        tgsp, tgsp_size = self.chunks["TGSP"]
        for g in self.table("TGIF"):
            one, x20, count, first = struct.unpack_from("<BBHI", self.d, g)
            assert tgsp <= first and first + 36 * count <= tgsp + tgsp_size
            tones = []
            for i in range(count):
                r = self.d[first + 36 * i:first + 36 * i + 36]
                t = dict(lo=r[4], hi=r[5], root=r[6], fine=r[7], left=r[10], right=r[11],
                         pitch=struct.unpack_from("<H", r, 12)[0], adsr1=struct.unpack_from("<H", r, 16)[0],
                         adsr2=struct.unpack_from("<H", r, 18)[0], sample=struct.unpack_from("<I", r, 20)[0],
                         raw=r.hex())
                assert t["lo"] <= t["hi"], "key range"
                assert t["sample"] < len(self.body), "sample offset"
                assert t["sample"] % 16 == 0, "samples start on an ADPCM frame"
                tones.append(t)
            self.groups.append(dict(flags=(one, x20), tones=tones))
        assert sum(len(g["tones"]) for g in self.groups) * 36 == tgsp_size, "TGSP holds exactly the tones"

    def _effects(self):
        """SEIF -> SEGP (one table of request offsets per effect group) ->
        SERQ (8 bytes: u8 left, u8 right volume, u16 0, u32 sequence offset) ->
        SESQ (events: an opcode and its arguments, 0x00 at the end)."""
        sesq, sesq_size = self.chunks["SESQ"]
        self.effects = []
        for segp in self.table("SEIF"):
            count = struct.unpack_from("<I", self.d, segp)[0]
            reqs = struct.unpack_from(f"<{count}I", self.d, segp + 4)
            effs = []
            for r in reqs:
                left, right, zero, seq = struct.unpack_from("<BBHI", self.d, r)
                assert sesq <= seq < sesq + sesq_size, "sequence offset"
                events = []
                o = seq
                while True:      # opcode + arguments, 0x00 ends the sequence
                    op = self.d[o]
                    if op == 0:
                        break
                    assert op in EVENT_LEN, f"unknown sequence opcode {op:#x} at {o:#x}"
                    events.append(self.d[o:o + EVENT_LEN[op]].hex())
                    o += EVENT_LEN[op]
                    assert o < sesq + sesq_size, "sequence runs off SESQ"
                effs.append(dict(left=left, right=right, seq=seq, events=events))
            self.effects.append(effs)

    def sample_end(self, start):
        """End of the SPU2-ADPCM sample at start: the frame with flag bit 0 (end)."""
        o = start
        while o + 16 <= len(self.body):
            if self.body[o + 1] & 1 and o > start:
                return o + 16
            o += 16
        return len(self.body)


def adpcm_decode(block):
    coef = [(0, 0), (60, 0), (115, -52), (98, -55), (122, -60)]
    s1 = s2 = 0
    out = []
    for f in range(0, len(block) - 15, 16):
        pred, shift = block[f] >> 4, block[f] & 15
        c1, c2 = coef[pred] if pred < 5 else (0, 0)
        for b in block[f + 2:f + 16]:
            for nib in (b & 15, b >> 4):
                v = (nib - 16 if nib > 7 else nib) << 12
                v = (v >> shift) + ((s1 * c1 + s2 * c2) >> 6)
                v = max(-32768, min(32767, v))
                s2, s1 = s1, v
                out.append(v)
    return struct.pack(f"<{len(out)}h", *out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("banks", nargs="+")
    ap.add_argument("--dump", action="store_true")
    ap.add_argument("--wav")
    a = ap.parse_args()
    bad = 0
    for p in a.banks:
        try:
            b = Bank(open(p, "rb").read())
        except AssertionError as e:
            print(f"{p}: FAIL {e}")
            bad += 1
            continue
        tones = sum(len(g["tones"]) for g in b.groups)
        effs = sum(len(e) for e in b.effects)
        print(f"{os.path.basename(p)}: version {b.version:#x}, {len(b.groups)} tone groups / {tones} tones, "
              f"{len(b.effects)} effect group(s) / {effs} effects, body {len(b.body):,} B")
        if a.dump:
            for i, g in enumerate(b.groups):
                for t in g["tones"]:
                    print(f"  group {i} keys {t['lo']}-{t['hi']} root {t['root']} left {t['left']} right {t['right']} "
                          f"pitch {t['pitch']:#x} ({SPU_RATE * t['pitch'] // 4096} Hz) adsr {t['adsr1']:#06x}/{t['adsr2']:#06x} "
                          f"sample {t['sample']:#x}")
            for i, e in enumerate(b.effects):
                for j, x in enumerate(e):
                    print(f"  effect {i}.{j} left {x['left']} right {x['right']} events {' | '.join(x['events'])}")
        if a.wav:
            os.makedirs(a.wav, exist_ok=True)
            seen = set()
            for g in b.groups:
                for t in g["tones"]:
                    if t["sample"] in seen:
                        continue
                    seen.add(t["sample"])
                    pcm = adpcm_decode(b.body[t["sample"]:b.sample_end(t["sample"])])
                    name = os.path.join(a.wav, f"{os.path.basename(p)}_{t['sample']:06x}.wav")
                    with wave.open(name, "wb") as w:
                        w.setnchannels(1)
                        w.setsampwidth(2)
                        w.setframerate(SPU_RATE * t["pitch"] // 4096)
                        w.writeframes(pcm)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
