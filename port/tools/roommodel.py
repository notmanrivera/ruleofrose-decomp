"""The model of a room (I3D_BIN, member 1 of a map unit's .mdl): its triangles, and
the same model with other triangles for some of its materials.

A tree of 16-byte nodes: data, type << 24 | count, children, name; offsets from
0x10. The combined mesh (0x2D) has a sub-mesh (0x4D) for each material, made of
batches (0x56) that fit in VU1: up to 80 positions and normals, and strips (0x47)
of up to 20 corners. A corner is a vertex number, two flags (0x80: draws no
triangle; 0x80: turns the other way), a colour (the room's baked light) and u, v.
Some materials (lamps, Nicholas) are drawn twice: their batches have a second list
of the same strips, with the same u, v and one colour for all.

A character's meshes can be soft (0x46): each part (0x4C) has a palette of the
mesh's bones, and each batch, for every bone, a list (0x31) of vertices (their
number x 16) and weights that ends with two empty entries. The points are in the
mesh's space at rest; in a part with one bone, in that bone's.
"""
import struct

import numpy as np

B = 0x10


class Model:
    def __init__(self, data):
        self.d = bytearray(data)
        assert self.d[:7] == b"I3D_BIN"
        self.spare = None

    def node(self, o):
        a, tn, c, e = struct.unpack_from("<4I", self.d, o)
        return (a + B if a else 0), tn >> 24, tn & 0xFFFFFF, c + B, e + B

    def kids(self, o):
        _, _, n, c, _ = self.node(o)
        return [c + 16 * i for i in range(n)]

    def text(self, o):
        return self.d[o:self.d.index(0, o)].decode("latin-1")

    def materials(self):
        return [self.text(self.node(k)[4]) for k in self.kids(self.kids(B)[0])]

    def submesh(self, material):
        mesh = self.kids(self.kids(B)[2])[0]
        lod = self.kids(self.kids(mesh)[1])[1]
        return self.kids(self.kids(self.kids(lod)[0])[0])[material]

    def array(self, o):
        """The values of a 0x33 node: what its VIF codes unpack, count x fields."""
        d = self.d
        p = self.node(o)[0]
        at, qwords, count, codes = struct.unpack_from("<IHHI", d, p)
        q, end = p + at, p + at + qwords * 16
        if not codes:                                       # plain vectors of 4
            return np.frombuffer(d, "<f4", count * 4, q).reshape(count, 4)
        out = np.zeros((count, 4), np.float32)
        row, col, mask, given, written = np.zeros(4, np.float32), 1.0, 0, 1, 1
        while q < end:
            code, = struct.unpack_from("<I", d, q)
            q += 4
            cmd = code >> 24
            if cmd & 0x60 == 0x60:
                fields, n, to = (cmd >> 2 & 3) + 1, code >> 16 & 255, code & 0x3FF
                assert cmd & 3 == 0, "not 32-bit"
                v = np.zeros((n, 4), np.float32)
                if given:                                   # else nothing but filling
                    v[:, :fields] = np.frombuffer(d, "<f4", n * fields, q).reshape(n, fields)
                    q += n * fields * 4
                if cmd & 0x10:
                    for i in range(n):
                        m = mask >> 8 * min(i % max(written, 1) if written > given else 0, 3)
                        for f in range(4):
                            how = m >> 2 * f & 3
                            v[i, f] = (v[i, f], row[f], col, 0)[how]
                out[to:to + n] = v[:max(0, count - to)]
            elif cmd == 0x01:
                given, written = code & 255, code >> 8 & 255
            elif cmd == 0x20:
                mask, = struct.unpack_from("<I", d, q)
                q += 4
            elif cmd == 0x30:
                row = np.frombuffer(d, "<f4", 4, q).copy()
                q += 16
            else:
                assert cmd == 0, hex(code)
        return out

    def batches(self, material):
        """(positions, normals, [(corners, colours, uvs)]) of each batch."""
        yield from self.batches_of(self.submesh(material))

    def batches_of(self, sub):
        """The same for any 0x4D node."""
        for b in self.kids(self.kids(sub)[0]):
            k = self.kids(b)
            strips = []
            for s in self.kids(self.kids(self.kids(k[0])[0])[0]):
                p = self.node(s)[0]
                at, _, n = struct.unpack_from("<IBB", self.d, p)
                corners = np.frombuffer(self.d, np.uint8, n * 4, p + at).reshape(n, 4)
                c, t = (self.array(self.kids(x)[0]) for x in self.kids(s))
                strips.append((corners, c, t))
            yield self.array(self.kids(k[4])[0]), self.array(self.kids(k[2])[0]), strips

    def triangles(self, material):
        """n x 3 corners x (position 3, normal 3, colour 3, uv 2), counterclockwise."""
        return self.triangles_of(self.submesh(material))

    def triangles_of(self, sub):
        """The same for any 0x4D node."""
        out = []
        for pos, nrm, strips in self.batches_of(sub):
            for v, c, t in strips:
                full = np.concatenate([pos[v[:, 0], :3], nrm[v[:, 0], :3], c[:, :3], t[:, :2]], 1)
                for i in range(2, len(v)):
                    if not v[i, 1]:
                        k = [i - 2, i - 1, i] if v[i, 3] else [i - 1, i - 2, i]
                        out.append(full[k])
        return np.array(out)

    # ---- writing ----

    def _add(self, raw, align=16):
        self.d += bytes(-len(self.d) % align)
        at = len(self.d)
        self.d += raw
        return at

    def _node(self, kind, data=0, kids=()):
        """The 16 bytes of a node; its children are written now, in one run."""
        at = self._add(b"".join(kids)) - B if kids else 0
        return struct.pack("<4I", data - B if data else 0, kind << 24 | len(kids), at, self.unnamed)

    def _vectors(self, v, mask):
        """An array of count x fields floats: the 0x33 node."""
        v = np.asarray(v, "<f4")
        n, fields = v.shape
        body = struct.pack("<3I", 0x20000000, mask, (0x70 | fields - 1 << 2) << 24 | n << 16 | 0x8000) + v.tobytes()
        body += bytes(-len(body) % 16)
        at = self._add(struct.pack("<IHHI", 16, len(body) // 16, n, 1) + bytes(4) + body)
        return self._node(0x33, at, [self._node(2)])

    def _plain(self, v, w):
        """The same without VIF codes, x y z w: the game itself moves the points of a soft mesh."""
        body = np.concatenate([v, np.full((len(v), 1), w)], 1).astype("<f4").tobytes()
        return self._node(0x33, self._add(struct.pack("<IHHI", 16, len(v), len(v), 0) + bytes(4) + body), [self._node(2)])

    def _box(self, p):
        """The 0x37 node's box around the points: three half sides and the middle."""
        lo, hi = p.min(0), p.max(0)
        m = np.zeros((4, 4), "<f4")
        m[:3, :3] = np.diag((hi - lo) / 2 + 0.01)
        m[3] = [*(lo + hi) / 2, 1]
        return self._node(0x37, self._add(m.tobytes()))

    def replace(self, material, t):
        """Draws the triangles t (see triangles()) with a material, in place of its own."""
        self.fill(self.submesh(material), t)

    def fill(self, sub, t):
        """The same for any 0x4D node. Columns 11... of t: the weight of each bone."""
        if self.spare is None:
            need, have, _ = self._packets()
            self.spare = max(0, have - need)
        group, _, box = self.kids(sub)
        old = self.kids(group)[0]
        self.unnamed = struct.unpack_from("<I", self.d, group + 12)[0]
        layers = []                                         # the 0x30 node's data, and the colour if not its corners'
        for k in self.kids(self.kids(old)[0]):
            strip = self.kids(self.kids(k)[0])[0]
            colour = self.array(self.kids(self.kids(strip)[0])[0])[0, :3] if layers else None
            layers.append((struct.unpack_from("<I", self.d, k)[0], colour))
        nodes = []
        for number, turn, vertices, corners in pack(t):
            kinds = []
            for share, colour in layers:
                strips = []
                for ids, draws, turns, c in zip(number, turn[0], turn[1], corners):
                    n = len(ids)
                    raw = np.zeros((n, 4), np.uint8)
                    raw[:, 0], raw[:, 1], raw[:, 3] = ids, np.where(draws, 0, 128), np.where(turns, 128, 0)
                    at = self._add(struct.pack("<IBB", 16, (n + 3) // 4, n) + bytes(10) + raw.tobytes() + bytes(-4 * n % 16))
                    light = c[:, :3] if colour is None else np.tile(colour, (n, 1))
                    strips.append(self._node(0x47, at, [self._node(3, 0, [self._vectors(light, 0x80808080)]),
                                                        self._node(3, 0, [self._vectors(c[:, 3:5], 0x60606060)])]))
                kinds.append(struct.pack("<4I", share, 0xB0 << 24 | 1, self._add(self._node(2, 0, strips)) - B, self.unnamed))
            pulls = []
            for bone in np.flatnonzero((vertices[:, 6:] > 0).any(0)):
                v = np.flatnonzero(vertices[:, 6 + bone] > 0)
                raw = np.zeros((len(v) + 2, 2), "<u4")
                raw[:-2, 0], raw[:-2, 1] = v * 16, vertices[v, 6 + bone].astype("<f4").view("<u4")
                pulls.append(self._node(0x31, self._add(struct.pack("<IHH", 8, bone, len(raw)) + raw.tobytes())))
            arrays = [self._plain(vertices[:, 3:6], 0), self._plain(vertices[:, :3], 1)] if pulls else \
                [self._vectors(vertices[:, 3:6], 0x40404040), self._vectors(vertices[:, :3], 0x80808080)]
            head = self._add(struct.pack("<IIBB", 12, 0, len(layers), len(vertices)) + bytes(6))
            nodes.append(self._node(0x56, head, [
                self._node(2, 0, kinds), self._node(3),
                self._node(3, 0, [arrays[0]]), self._box(vertices[:, :3]),
                self._node(3, 0, [arrays[1]]), self._node(2, 0, pulls)]))
        lost = {struct.unpack_from("<I", self.d, o)[0] for o in [*self._walk(group), box] if not self.d[o + 7] & 0x80}
        new = self._node(2, 0, nodes), self._box(t[..., :3].reshape(-1, 3))
        self.d[group:group + 16], self.d[box:box + 16] = new
        self._pass_on(lost)
        self._room_for_packets()

    def _pass_on(self, lost):
        """Nodes with 0x80 in their type use another's data, which only its owner
        prepares: what a mesh that is gone owned goes to the next who uses it, unless
        it still has an owner. With two, the game would prepare it twice and hang."""
        lost = lost - {struct.unpack_from("<I", self.d, o)[0] for o in self._walk(B) if not self.d[o + 7] & 0x80}
        for o in self._walk(B):
            data, = struct.unpack_from("<I", self.d, o)
            if data in lost and self.d[o + 7] & 0x80:
                self.d[o + 7] &= 0x7F
                lost.remove(data)

    def _walk(self, o):
        yield o
        for k in self.kids(o):
            yield from self._walk(k)

    def _packets(self):
        """Quadwords of the DMA packet that draws it all, as we count them and as
        the model has them (a few characters more: kept), and where it says so."""
        kinds = [self.node(o)[1] & 0x7F for o in self._walk(self.kids(B)[2])]
        batches, strips, layers = kinds.count(0x56), kinds.count(0x47), kinds.count(0x30)
        p = self.node(self.kids(B)[6])[0]
        return 3 * batches + layers + 8 * strips, struct.unpack_from("<2I", self.d, p)[1], p

    def _room_for_packets(self):
        """The space where the game writes that packet."""
        need, have, p = self._packets()
        need += self.spare
        if need > have:
            at = self._add(bytes(16 * need), 64)
            struct.pack_into("<2I", self.d, p, at - p, need)

    def done(self):
        owners = {o: struct.unpack_from("<I", self.d, o)[0] for o in self._walk(B) if not self.d[o + 7] & 0x80}
        data = [x for x in owners.values() if x]
        assert len(data) == len(set(data)), "data with two owners"
        return bytes(self.d) + bytes(-len(self.d) % 16)


def pack(t, most=80, longest=20, bones=16):
    """Batches and strips for n x 3 x (11 + bones) triangles: (vertex numbers of each
    strip, (draws, turns), vertices and their weights, corners' colour and uv)."""
    flat = np.round(t.reshape(-1, t.shape[2]).astype(np.float64), 5)
    _, first, corner = np.unique(flat, axis=0, return_index=True, return_inverse=True)
    corner = corner.reshape(-1, 3)
    full = t.reshape(-1, t.shape[2])[first]
    points = np.concatenate([full[:, :6], full[:, 11:]], 1)
    _, vfirst, vertex = np.unique(np.round(points.astype(np.float64), 4), axis=0, return_index=True, return_inverse=True)
    vertex = vertex.reshape(-1)
    pulled = [frozenset(np.flatnonzero(x > 0).tolist()) for x in full[:, 11:]]
    corner = corner[[len(set(c)) == 3 for c in corner.tolist()]].tolist()
    edges = {}
    for i, c in enumerate(corner):
        for a in range(3):
            edges.setdefault((c[a], c[(a + 1) % 3]), []).append(i)
    near = {}
    for i, c in enumerate(corner):
        for v in c:
            near.setdefault(int(vertex[v]), []).append(i)
    left = set(range(len(corner)))

    def onward(a, b, turned, pool):
        """A triangle in the pool on the edge a-b, and its third corner."""
        for i in edges.get((a, b) if turned else (b, a), ()):
            if i in pool:
                return i, next(v for v in corner[i] if v != a and v != b)
        return None

    def longest_strip(i, pool):
        best = None
        for r in range(3):
            c = corner[i][r:] + corner[i][:r]
            for way in (c, [c[1], c[0], c[2]]):
                run, used = list(way), {i}
                turns = way is c
                while len(run) < longest:
                    # after a turning triangle comes one the other way round
                    turns_next = not turns
                    n = onward(run[-2], run[-1], turns_next, pool - used if len(used) < 3 else pool)
                    if n is None or n[0] in used:
                        break
                    used.add(n[0])
                    run.append(n[1])
                    turns = turns_next
                if best is None or len(used) > len(best[1]):
                    best = run, used, way is c
        return best

    order = sorted(left)
    start = 0
    while left:
        while order[start] not in left:
            start += 1
        have, pool, border, held = set(), set(), [order[start]], frozenset()
        while True:                                         # grows a patch of up to `most` vertices
            pick, cost = None, 4
            for i in dict.fromkeys(border):
                if i in left and i not in pool:
                    c = len({int(vertex[v]) for v in corner[i]} - have)
                    if c < cost:
                        pick, cost = i, c
                        if c == 0:
                            break
            if pick is None:                                # nothing touches it: any other
                pick = next((i for i in order[start:] if i in left and i not in pool), None)
                if pick is None:
                    break
                cost = len({int(vertex[v]) for v in corner[pick]} - have)
            more = held.union(*(pulled[v] for v in corner[pick]))
            if len(have) + cost > most or len(more) > bones:
                break
            held = more
            pool.add(pick)
            have |= {int(vertex[v]) for v in corner[pick]}
            border = [i for i in border if i in left and i not in pool]
            border += [i for v in corner[pick] for i in near[int(vertex[v])] if i in left and i not in pool]
        left -= pool
        numbers = {v: k for k, v in enumerate(sorted(have))}
        runs = []
        while pool:
            run, used, turns = longest_strip(min(pool), pool)
            pool -= used
            runs.append((run, turns))
        runs.sort(key=lambda r: -len(r[0]))
        strips = []                                         # several runs in one strip, as they fit
        for run, turns in runs:
            home = next((s for s in strips if len(s) + len(run) <= longest), None)
            if home is None:
                home = []
                strips.append(home)
            for k, v in enumerate(run):
                home.append((v, k >= 2, turns if k % 2 == 0 else not turns))
        yield ([[numbers[int(vertex[v])] for v, _, _ in s] for s in strips],
               ([[d for _, d, _ in s] for s in strips], [[w for _, _, w in s] for s in strips]),
               points[vfirst[sorted(have)]],
               [full[[v for v, _, _ in s]][:, 6:11] for s in strips])
