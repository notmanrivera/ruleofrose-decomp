#!/usr/bin/env python3
"""Read and check i3d animations (I3D_I3M; docs/formats/i3m.md).

    tools/.venv/Scripts/python.exe tools/i3m.py <pack.rpk>...            # check every I3M member, one line per pack
    tools/.venv/Scripts/python.exe tools/i3m.py <pack.rpk> --dump NAME   # tracks and keys of the members matching NAME

Each statement of the format note is an assertion here (Anim.__init__ and
Anim.pose). The engine side is src/mw/i3d.cpp: i3mRootUnpackMotion (offsets to
pointers), i3mNodeFindKeyframeAtTime (key search), i3dSampleKeyframeAtTime (blend weight) and
i3dDecodeSingleKeyframe (one key to translation / rotation / scale).
"""
import argparse
import math
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rpk  # noqa: E402

MAGIC = b"I3D_I3M\0"


class Anim:
    def __init__(self, d):
        assert d[:8] == MAGIC, "magic"
        (self.version, self.size, self.flags, self.stride, self.count, self.relative, self.length,
         nodes, self.floats_at, self.times_at, self.packed_at, zero) = struct.unpack_from("<IIHHHHfIIIII", d, 8)
        self.d = d
        assert self.version == 0x20001, "version (i3mRootCheckVersion)"
        assert self.relative == 1, "offsets still relative (i3mRootUnpackMotion sets it to 0)"
        assert self.size <= len(d), "size"
        assert zero == 0
        assert self.flags == 0x1F and self.stride == 4
        self.vec = [struct.unpack_from("<4f", d, 0x30 + 16 * i) for i in range(4)]
        assert nodes == 0x70, "tracks right after the 0x70-byte header"
        self.times = struct.unpack_from(f"<{(self.size - self.times_at) // 4}f", d, self.times_at)
        assert self.floats_at == self.packed_at <= self.times_at, "value table before the times"
        self.n_packed = (self.times_at - self.packed_at) // 8
        self.tracks = []
        for i in range(self.count):
            name, stride, keys, at = struct.unpack_from("<IHHI", d, nodes + 12 * i)
            assert stride == 4, "keys of 4 u16"
            nm = d[name:d.index(b"\0", name)].decode("latin-1")
            ks = [struct.unpack_from("<4H", d, at + 8 * k) for k in range(keys)]
            for k in ks:
                assert k[0] < len(self.times) and k[1] < len(self.times), "time indices"
                assert k[2] < self.n_packed and k[3] < self.n_packed, "value indices"
            t = [self.times[k[0]] for k in ks]
            assert t == sorted(t), "keys in time order (binary search)"
            self.tracks.append((nm, ks))
        if self.count:
            assert max(self.times[k[0]] for _, ks in self.tracks for k in ks) <= self.length + 1e-4, "length"

    def packed(self, i):
        return [v / 32768.0 for v in struct.unpack_from("<4h", self.d, self.packed_at + 8 * i)]

    def pose(self, key):
        """i3dDecodeSingleKeyframe with flags 0x1F: (translation, rotation quaternion, scale)."""
        s, c = self.vec[0], self.vec[1]                       # +0x30 scale, +0x40 centre
        t = [c[j] + v * s[j] for j, v in enumerate(self.packed(key[2]))]
        q = self.packed(key[3])
        return t[:3], q, (1.0, 1.0, 1.0)                     # flag 0x02: unit scale


def anims(path):
    for name, sub in rpk.walk(open(path, "rb").read()):
        if sub[:8] == MAGIC:
            yield name, sub


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("packs", nargs="+")
    ap.add_argument("--dump")
    a = ap.parse_args()
    bad = 0
    for p in a.packs:
        n = keys = 0
        worst = 0.0
        for name, d in anims(p):
            try:
                an = Anim(d)
            except AssertionError as e:
                print(f"{p}:{name}: FAIL {e}")
                bad += 1
                continue
            n += 1
            for _, ks in an.tracks:
                for k in ks:
                    keys += 1
                    q = an.pose(k)[1]
                    worst = max(worst, abs(math.sqrt(sum(x * x for x in q)) - 1))
            if a.dump and a.dump.lower() in name.lower():
                print(f"{name}: {an.count} tracks, length {an.length:g}, {len(an.times)} time values, "
                      f"{an.n_packed} packed vectors")
                for tn, ks in an.tracks:
                    for k in ks:
                        t, q, _ = an.pose(k)
                        print(f"  {tn:24} t={an.times[k[0]]:8.4f} pos=({t[0]:8.3f},{t[1]:8.3f},{t[2]:8.3f}) "
                              f"rot=({q[0]:+.3f},{q[1]:+.3f},{q[2]:+.3f},{q[3]:+.3f})")
        if n:
            print(f"{os.path.basename(p)}: {n} animations, {keys} keys, worst |quaternion| error {worst:.4f}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
