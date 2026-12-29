#!/usr/bin/env python3
"""A character of the game with its own mesh of the films, for --improve models.

    python port/tools/characters.py --iso RuleOfRose.iso --out models

Jennifer has 3000 triangles while you play and 10000 in the scenes the engine
plays (`mdpc`). Both are the disc's, on the same skeleton at rest. This puts the
second mesh and its textures on the first's skeleton, so that its animations, the
skirt, the weapons and the shadow stay as they are. The bones that only the scenes
have (fingers, lids, lips) follow the closest one that both have.
Writes OUT/chara_PC_pc.rpk. With --round it rounds others instead (BWN/bwn is the
dog), as their normals draw them, and writes OUT/chara_GROUP_NAME.rpk; so too the
loose things (ITEM, FIX, INST), which are rigid. They are the game's: do not commit or
publish them.
"""
import argparse
import functools
import multiprocessing
import os
import re
import struct

import numpy as np

from models import replace_member
from roommodel import B, Model
from textures import find_file, members, tim2

# Fingers: the scenes' have three bones each (b_fg_l11...: 0 is the thumb, 2 is two
# fingers), the game's one for the four, b_fg_l. Its thumb goes with the hand.
FINGER = re.compile("(b_fg_([lr]))([123])([123])")


class Character(Model):
    def __init__(self, data):
        super().__init__(data)
        d, r = self.d, self.node(B)[0]
        self.info = r
        at = struct.unpack_from("<5I", d, r + 16)
        self.textures, n = struct.unpack_from("<2H", d, r + 0x2C)
        self.texture_names = r + at[2]
        ids = struct.unpack_from(f"<{n}H", d, r + at[3])
        names = struct.unpack_from(f"<{n}I", d, r + at[4])
        self.bones = {i: self.text(r + o) for i, o in zip(ids, names)}
        local = np.frombuffer(d, "<f4", 16 * n, r + at[0]).reshape(n, 4, 4).astype(np.float64)
        self.meshes = self.kids(self.kids(B)[2])
        self.parent, self.holder = {}, {}       # of each bone; mesh number: the bone that carries it
        for i, o in enumerate(self.kids(self.kids(B)[3])):
            self.parent[i], = struct.unpack_from("<h", d, self.node(o)[0])
            for x in self.kids(self.kids(o)[1]):
                self.holder[struct.unpack_from("<H", d, self.node(x)[0] + 4)[0]] = i

        # From the mesh to each bone at rest. The meshes' axes are not the root's: the
        # palettes, which have the same matrices, tell the turn.
        way = []
        for i in range(n):
            way.append(local[i] @ way[self.parent[i]] if self.parent[i] >= 0 else local[i])
        # Jennifer's soft meshes have all the same axes; Brown's, each its own.
        self.rests = {}
        for i, m in enumerate(self.meshes):
            if self.kids(self.kids(m)[0]):
                bones, rest = self.palette(i)
                first = next(iter(self.rests.values()), None)
                if first is not None and np.abs(first[bones] - rest).max() < 0.1:
                    self.rests[i] = first
                    continue
                turn = rest[0] @ way[bones[0]]
                self.rests[i] = np.array([turn @ np.linalg.inv(w) for w in way])
                self.posed = np.abs(self.rests[i][bones] - rest).max() < 0.1
                if not self.posed:              # some are not at rest in their file: the palette says
                    self.rests[i][bones] = rest
        self.rest = next(iter(self.rests.values()))

    def palette(self, mesh):
        """The bones of a soft mesh, and the matrix from the mesh to each at rest."""
        soft = self.kids(self.meshes[mesh])[0]
        p = self.node(soft)[0]
        rest, _, at, n = struct.unpack_from("<3IH", self.d, p)
        number = {name: i for i, name in self.bones.items()}
        bones = [number[self.text(p + o).removeprefix("nodel_")] for o in struct.unpack_from(f"<{n}I", self.d, p + at)]
        return bones, np.frombuffer(self.d, "<f4", 16 * n, p + rest).reshape(n, 4, 4).astype(np.float64)

    def parts(self):
        """(mesh, palette or None, the 0x4D node) of all."""
        for i, mesh in enumerate(self.meshes):
            soft, hard = self.kids(mesh)
            for lod in [x for k in self.kids(hard)[1:] for x in self.kids(k)]:
                for sub in self.kids(self.kids(lod)[0]):
                    yield i, None, sub
            if self.kids(soft):
                bones = self.palette(i)[0]
                for part in self.kids(self.kids(soft)[0]):
                    p = self.node(part)[0]
                    at, n = struct.unpack_from("<IB", self.d, p)
                    for sub in self.kids(self.kids(part)[0]):
                        yield i, [bones[k] for k in struct.unpack_from(f"<{n}H", self.d, p + at)], sub

    def material(self, sub):
        return self.d[self.node(sub)[0] + 12]

    def soup(self, number, only=None):
        """{material: n x 3 x (11 + number)}: every triangle in the mesh's space at
        rest, with a weight for each of the skeleton's bones. only: of one mesh."""
        out = {}
        for mesh, bones, sub in self.parts():
            if only not in (None, mesh):
                continue
            rest = self.rests.get(mesh, self.rest)
            for b in self.kids(self.kids(sub)[0]):
                k = self.kids(b)
                pos, nrm = self.array(self.kids(k[4])[0]), self.array(self.kids(k[2])[0])
                w = np.zeros((len(pos), number))
                pulls = self.kids(k[5])
                if pulls:
                    for x in pulls:
                        p = self.node(x)[0]
                        at, bone, n = struct.unpack_from("<IHH", self.d, p)
                        v = np.frombuffer(self.d, "<u4", 2 * n, p + at).reshape(n, 2)[:-2]
                        w[v[:, 0] // 16, bones[bone]] += v[:, 1].copy().view("<f4")
                else:
                    one = bones[0] if bones else self.holder[mesh]
                    w[:, one] = 1
                    to = np.linalg.inv(rest[one])
                    pos = np.concatenate([pos[:, :3] @ to[:3, :3] + to[3, :3], pos[:, 3:]], 1)
                    nrm = np.concatenate([nrm[:, :3] @ to[:3, :3], nrm[:, 3:]], 1)
                full = np.concatenate([pos[:, :3], nrm[:, :3], w], 1)
                for s in self.kids(self.kids(self.kids(k[0])[0])[0]):
                    p = self.node(s)[0]
                    at, _, n = struct.unpack_from("<IBB", self.d, p)
                    v = np.frombuffer(self.d, np.uint8, n * 4, p + at).reshape(n, 4)
                    c, t = (self.array(self.kids(x)[0]) for x in self.kids(s))
                    row = np.concatenate([full[v[:, 0], :6], c[:, :3], t[:, :2], full[v[:, 0], 6:]], 1)
                    for i in range(2, n):
                        if not v[i, 1]:
                            out.setdefault(self.material(sub), []).append(
                                row[[i - 2, i - 1, i] if v[i, 3] else [i - 1, i - 2, i]])
        return {m: np.array(t) for m, t in out.items()}

    def texture_of(self, material):
        """Where the material says its texture's name, and the name."""
        for o in self._walk(self.kids(self.kids(B)[0])[material]):
            if self.node(o)[1] & 0x7F == 0x26:
                p = self.node(o)[0]
                at, = struct.unpack_from("<I", self.d, p + 0x18)
                return p, self.text(p + at) if at else ""

    def name_textures(self, names):
        """The model's textures, by material, and its list of them (sorted)."""
        where = {n: self._add(n.encode() + b"\0", 4) for n in set(names.values())}
        for m, n in names.items():
            p, _ = self.texture_of(m)
            struct.pack_into("<I", self.d, p + 0x18, where[n] - p)
        order = sorted(where)
        assert len(order) <= self.textures
        order += [order[-1]] * (self.textures - len(order))
        for i, n in enumerate(order):
            struct.pack_into("<I", self.d, self.texture_names + 4 * i, where[n] - self.info)

    def wear(self, mesh, parts, alone=True):
        """Draws a soft mesh with these triangles only; alone: the other meshes, with nothing."""
        soft = self.kids(self.meshes[mesh])[0]
        group = self.kids(soft)[0]
        whole = max(self.kids(group), key=lambda o: self.d[self.node(o)[0] + 4])
        subs = self.kids(self.kids(whole)[0])
        self.unnamed = struct.unpack_from("<I", self.d, group + 12)[0]
        lost = {struct.unpack_from("<I", self.d, o)[0] for o in self._walk(group) if not self.d[o + 7] & 0x80}
        old = bytes(self.d[subs[0]:subs[0] + 16])
        data = self.node(subs[0])[0]
        new = []
        for m in sorted(parts):
            raw = bytearray(self.d[data:data + 0x28])
            raw[12] = m
            at = self._add(bytes(raw))
            kids = b"".join(bytes(self.d[k:k + 16]) for k in self.kids(subs[0]))
            new.append(struct.pack("<4I", at - B, 0x4D << 24 | 3, self._add(kids) - B, struct.unpack("<4I", old)[3]))
        first = self._add(b"".join(new))
        for i, m in enumerate(sorted(parts)):
            self.fill(first + 16 * i, parts[m])
        inner = self._node(2, 0, [bytes(self.d[first + 16 * i:first + 16 * i + 16]) for i in range(len(new))])
        part = bytearray(self.d[whole:whole + 16])
        struct.pack_into("<I", part, 8, self._add(inner) - B)
        self.d[group:group + 16] = self._node(2, 0, [bytes(part)])
        # What the parts that are gone owned.
        self._pass_on(lost)
        # The other meshes keep one triangle without area.
        for i, _, sub in list(self.parts()):
            if alone and i != mesh:
                t = np.zeros((1, 3, 11))
                t[:, :, 5] = 1
                t[0, :, 9] = 0, 1, 2
                t[0, :, 0] = 0, 0.001, 0.002
                self.fill(sub, t)
        self._room_for_packets()


def colours(c, pictures):
    """Points all over the model (6 on each triangle), their colour with the light
    baked in, the area each stands for, and their material."""
    draw = {n.split(".")[0]: tim2(pictures[o:o + s]).astype(np.float64) for n, o, s in members(pictures)}
    points, looks, areas, of = [], [], [], []
    for m, t in c.soup(len(c.rest)).items():
        x = draw[c.texture_of(m)[1]]
        share = np.random.default_rng(1).dirichlet([1, 1, 1], (len(t), 6))
        p = np.einsum("nkc,ncf->nkf", share, t[..., :11]).reshape(-1, 11)
        h, w = x.shape[:2]
        q = x[(p[:, 10] % 1 * h).astype(int) % h, (p[:, 9] % 1 * w).astype(int) % w]
        area = np.linalg.norm(np.cross(t[:, 1, :3] - t[:, 0, :3], t[:, 2, :3] - t[:, 0, :3]), axis=1)
        points.append(p[:, :3])
        looks.append((q[:, :3] * p[:, 6:9]).mean(1))
        areas.append(np.repeat(area, 6) * (q[:, 3] > 64))       # not what is cut out
        of.append(np.full(len(p), m))
    return [np.concatenate(x) for x in (points, looks, areas, of)]


# The white shirt shows only at the neck and wrists, where the closest of the other
# mesh may be the grey coat, the lining or a corner without light: what is compared
# is how light the white cloth of each gets.
WHITE = {"mdpc8": ("pc6", 90)}          # the other's, from this height up (below, the boots)


def tones(play, film):
    """{material of film: how much lighter play is there}. The two sets of textures
    are not equally light, and the rooms' light is made for the first."""
    at, look, area, kind = colours(*play)
    at, look, kind = at[area > 0].astype(np.float32), look[area > 0], kind[area > 0]
    p, mine, area, of = colours(*film)
    near, far = np.zeros(len(p), int), np.zeros(len(p))
    for i in range(0, len(p), 500):
        d = ((p[i:i + 500, None].astype(np.float32) - at) ** 2).sum(2)
        near[i:i + 500], far[i:i + 500] = d.argmin(1), d.min(1)
    area = area * (far < 9)
    out = {}
    for m in np.unique(of):
        if film[0].texture_of(m)[1] in WHITE:
            name, height = WHITE[film[0].texture_of(m)[1]]
            other = next(k for k in np.unique(kind) if play[0].texture_of(k)[1] == name)
            cloth = look[(kind == other) & (at[:, 2] > height)]
            out[m] = float(np.percentile(cloth, 80) / np.percentile(mine[of == m], 80))
            continue
        w = area * (of == m)
        out[m] = float(np.clip((look[near] * w).sum() / max((mine * w).sum(), 1e-9), 0.6, 1.4)) if w.any() else 1.0
    return out


def red(t):
    return (t[..., 6] > 0.99) & (t[..., 7:9].max(-1) < 0.01)


def unmark(t):
    """Pure red is how the artists' program marked the corners whose light it could not
    work out, and some were left in: they take the closest good corner's."""
    flat = t.reshape(-1, t.shape[2])
    bad = red(flat)
    good = flat[~bad]
    for i in np.flatnonzero(bad) if len(good) else []:
        near = ((good[:, :3] - flat[i, :3]) ** 2).sum(1) + ((good[:, 3:6] - flat[i, 3:6]) ** 2).sum(1)
        flat[i, 6:9] = good[near.argmin(), 6:9]


# The scenes' face is neutral at rest; the one she plays with is worried: the inner
# ends of the brows up, the outer ones down. Degrees for the bones that move them.
WORRY = {"b_bl_l1": 4.5, "b_bl_r1": 4.5, "b_bl_l2": -10, "b_bl_l03": -10}


def turn_at(point, axis, angle):
    """Turns row vectors around an axis through a point."""
    x, y, z = axis
    k = np.array([[0, z, -y], [-z, 0, x], [y, -x, 0]])
    m = np.eye(4)
    m[:3, :3] += np.sin(angle) * k + (1 - np.cos(angle)) * k @ k
    m[3, :3] = point - point @ m[:3, :3]
    return m


def curl(play, film, side, soup, base):
    """{bone of film's hand: how it moves} to close it as the game's, which is half
    closed at rest: how the hand turns (a little) and the three joints of each finger
    that leave the two closest. base: how the forearm's end moves."""
    mine, other = ({n: i for i, n in c.bones.items()} for c in (play, film))
    fingers = {(int(n[-2]), int(n[-1])): i for n, i in other.items() if n.startswith("b_fg_" + side)}
    hand = other[f"Bip01 {side.upper()} Hand"]
    point = {k: np.linalg.inv(film.rest[i])[3, :3] for k, i in fingers.items()}
    wrist = np.linalg.inv(film.rest[hand])[3, :3]
    axis = point[3, 1] - point[1, 1]
    axis /= np.linalg.norm(axis)
    thumb = np.cross(point[0, 3] - point[0, 1], axis)
    thumb /= np.linalg.norm(thumb)

    def pose(x):
        """x: the hand's three turns, two for the thumb, three for each finger."""
        whole = np.eye(4)
        for a, u in zip(x, np.eye(3)):
            whole = whole @ turn_at(wrist, u, a)
        out = {hand: whole}
        m = turn_at(point[0, 1], axis, x[3]) @ turn_at(point[0, 1], thumb, x[4]) @ whole
        for j in (1, 2, 3):
            out[fingers[0, j]] = m
        for f in (1, 2, 3):
            m = whole
            for j in (1, 2, 3):
                m = turn_at(point[f, j], axis, x[2 + 3 * f + j - 1]) @ m
                out[fingers[f, j]] = m
        return out
    all_of = np.array([hand, *fingers.values()])
    t = np.concatenate([x.reshape(-1, x.shape[2]) for x in soup.values()])
    t = np.unique(t[(t[:, 11 + all_of].sum(1) > 0.99)][:, [0, 1, 2, *(11 + all_of)]].round(4), axis=0)
    game = 11 + np.array([mine["b_fg_" + side], mine[f"Bip01 {side.upper()} Hand"]])
    want = np.concatenate([x[(x[:, :, game].sum(2) > 0.99).all(1)] for x in play.soup(len(play.rest)).values()])
    share = np.random.default_rng(1).dirichlet([1, 1, 1], (len(want), 5))
    want = np.einsum("nkc,ncf->nkf", share, want[..., :3]).reshape(-1, 3)
    back = np.linalg.inv(base)
    want = want @ back[:3, :3] + back[3, :3]
    rest = np.concatenate([t[:, :3], np.ones((len(t), 1))], 1)

    def put(x):
        moved = pose(x)
        return np.einsum("nb,nc,bcd->nd", t[:, 3:], rest, np.array([moved[i] for i in all_of]))[:, :3]

    def pairs(p):
        d = (p ** 2).sum(1)[:, None] + (want ** 2).sum(1) - 2 * p @ want.T
        return d.argmin(1), d.argmin(0), np.sqrt(np.maximum(d.min(1), 0)).mean() + np.sqrt(np.maximum(d.min(0), 0)).mean()
    start = pairs(put(np.zeros(14)))[2]
    # Closest points and least squares, from several degrees of closed.
    stiff = np.sqrt(len(t)) * np.array([2] * 3 + [1.5] * 2 + [0.5] * 9)
    best = None
    for closed in np.radians((-60, -40, -20, 20, 40, 60)):
        x = np.array([0] * 5 + [closed] * 9, float)
        for _ in range(25):
            p = put(x)
            i, j, _ = pairs(p)
            miss = np.concatenate([(want[i] - p).ravel(), (want - p[j]).ravel()])
            slope = np.array([(put(x + 1e-4 * u) - p) / 1e-4 for u in np.eye(14)])
            slope = np.concatenate([slope.reshape(14, -1), slope[:, j].reshape(14, -1)], 1)
            pull = np.array([0] * 5 + [x[5:].mean()] * 9) - x
            step = np.linalg.solve(slope @ slope.T + np.diag(stiff ** 2), slope @ miss + stiff ** 2 * pull)
            x = x + np.clip(step, -0.3, 0.3)
        far = pairs(put(x))[2]
        if best is None or far < best[0]:
            best = far, x
    print(f"hand {side}: {start:.2f} -> {best[0]:.2f} away; turns", np.degrees(best[1]).round().astype(int).tolist())
    return {i: m @ base for i, m in pose(best[1]).items()}


def transplant(play, film, tone):
    """The model `play` with the mesh of `film`."""
    mine = {n: i for i, n in play.bones.items()}
    soft = next(i for i, m in enumerate(play.meshes) if play.kids(play.kids(m)[0]))
    palette, _ = play.palette(soft)
    follows, moves = {}, {}
    for i, n in film.bones.items():
        a = i
        while a >= 0 and mine.get(film.bones[a]) not in palette:
            a = film.parent[a]
        if a < 0:
            continue                    # the root's: no mesh follows them
        finger = FINGER.fullmatch(n)
        follows[i] = palette.index(mine[finger[1] if finger else film.bones[a]])
        # A bone whose axes are others in the two (the chin's) moves with the one above.
        while True:
            moves[i] = film.rest[a] @ np.linalg.inv(play.rest[mine[film.bones[a]]])
            if np.trace(moves[i][:3, :3]) > 2:
                break
            a = film.parent[a]
    soup = film.soup(len(film.rest))
    for side in "lr":
        hand = next(i for i, n in film.bones.items() if n == f"Bip01 {side.upper()} Hand")
        moves.update(curl(play, film, side, soup, moves[hand]))
    for i, n in film.bones.items():
        if n in WORRY:
            at = np.linalg.inv(film.rest[i])[3, :3]
            moves[i] = turn_at(at, (1, 0, 0), -np.radians(WORRY[n])) @ moves[i]
    parts = {}
    for m, t in soup.items():
        unmark(t)
        flat = t.reshape(-1, t.shape[2])
        out = np.zeros((len(flat), 11 + len(palette)))
        out[:, 6:11] = flat[:, 6:11]
        out[:, 6:9] = np.minimum(out[:, 6:9] * tone[m], 1)
        for i in np.flatnonzero(flat[:, 11:].any(0)):
            w = flat[:, 11 + i, None]
            out[:, :3] += w * (flat[:, :3] @ moves[i][:3, :3] + moves[i][3, :3])
            out[:, 3:6] += w * (flat[:, 3:6] @ moves[i][:3, :3])
            out[:, 11 + follows[i]] += w[:, 0]
        out[:, 3:6] /= np.maximum(np.linalg.norm(out[:, 3:6], axis=1, keepdims=True), 1e-9)
        out[:, 11:] /= out[:, 11:].sum(1, keepdims=True)
        parts[m] = out.reshape(len(t), 3, -1)
    together(parts, np.concatenate([soup[m][..., :3].reshape(-1, 3) for m in parts]))
    play.wear(soft, parts)
    play.name_textures({m: film.texture_of(m)[1] for m in range(len(film.materials()))})
    no_eyes(play)


def no_eyes(model):
    """The game blinks by moving the picture of the first material named "...eye..."
    (DogActor::setEyeFrame). The films' mesh has lids instead, and wears another thing
    with that material: her shoes, which changed at each blink. No material has that name."""
    for k in model.kids(model.kids(B)[0]):
        at = model.node(k)[4]
        name = model.text(at).encode()
        model.d[at:at + len(name)] = name.replace(b"eye", b"eyd")       # as long, and in the same order


def together(parts, where):
    """What touches at rest (where) stays together: the same point and weights on both sides."""
    _, group = np.unique((where / 0.02).round(), axis=0, return_inverse=True)
    group = group.reshape(-1)
    every = np.concatenate([x.reshape(-1, x.shape[2]) for x in parts.values()])
    keep = [0, 1, 2, *range(11, every.shape[1])]
    mean = np.zeros((group.max() + 1, len(keep)))
    np.add.at(mean, group, every[:, keep])
    every[:, keep] = (mean / np.bincount(group)[:, None])[group]
    first = 0
    for m, x in parts.items():
        parts[m] = every[first:first + 3 * len(x)].reshape(x.shape)
        first += 3 * len(x)


def pierced(t, at, out):
    """Which triangles would come through another surface (no corner in common) that
    lies close, over or under them, when their sides go out by `out` (n x 3 x 3)."""
    normal = np.cross(t[:, 1, :3] - t[:, 0, :3], t[:, 2, :3] - t[:, 0, :3])
    normal /= np.maximum(np.linalg.norm(normal, axis=1, keepdims=True), 1e-9)
    goes = np.einsum("nkc,nc->nk", out, normal)
    top, bottom = goes.max(1), goes.min(1)
    share = np.array([(a, b, 6 - a - b) for a in range(7) for b in range(7 - a)]) / 6
    points = np.einsum("kc,ncf->nkf", share, t[..., :3])
    owner, points = np.repeat(np.arange(len(t)), len(share)), points.reshape(-1, 3)
    order = np.argsort(points[:, 2])
    owner, points = owner[order], points[order]
    bad = np.zeros(len(t), bool)
    for i in np.flatnonzero((top > 0.01) | (bottom < -0.01)):
        room = max(top[i], -bottom[i]) * 1.3 + 0.15
        low, high = t[i, :, :3].min(0) - room, t[i, :, :3].max(0) + room
        a, b = np.searchsorted(points[:, 2], (low[2], high[2]))
        p = points[a:b]
        k = np.flatnonzero((p[:, 0] > low[0]) & (p[:, 0] < high[0]) & (p[:, 1] > low[1]) & (p[:, 1] < high[1]))
        p, k = p[k] - t[i, 0, :3], owner[a:b][k]
        high = p @ normal[i]
        near = ((high > 1e-3) & (high < top[i] * 1.3 + 0.15) & (top[i] > 0.01)) | \
            ((high < -1e-3) & (high > bottom[i] * 1.3 - 0.15) & (bottom[i] < -0.01))
        if not near.any():
            continue
        p, k = p[near], k[near]
        u, v = t[i, 1, :3] - t[i, 0, :3], t[i, 2, :3] - t[i, 0, :3]
        (x, y), *_ = np.linalg.lstsq(np.stack([u, v], 1), p.T, rcond=None)
        inside = (x > -0.05) & (y > -0.05) & (x + y < 1.05)
        bad[i] = (inside & ~np.isin(at[k], at[i]).any(1)).any()
    return bad


FOLD = np.cos(np.radians(62))       # up to here two faces are one curve (a tube of six sides), more is an edge


def lie(t, at, sides):
    """Normals for the corners of a thing with edges, n x 3 x 3: of the faces that go on
    from this one around the point without an edge, the large ones counting more. The
    game's own say that a brick is a ball: its corners are lit as if they were round."""
    cross = np.cross(t[:, 1, :3] - t[:, 0, :3], t[:, 2, :3] - t[:, 0, :3])
    unit = cross / np.maximum(np.linalg.norm(cross, axis=1, keepdims=True), 1e-9)
    goes_on = {}                                                # (point, face): the faces past its sides there
    for (u, v), two in sides.items():
        if len(two) != 2 or u == v:
            continue
        (i, a), (j, b) = two
        drawn = min(t[i, k, 3:6] @ t[j, m, 3:6] for k in (a, (a + 1) % 3) for m in (b, (b + 1) % 3) if at[i, k] == at[j, m])
        if unit[i] @ unit[j] > FOLD and drawn > 0.9:
            for p in (u, v):
                goes_on.setdefault((p, i), []).append(j)
                goes_on.setdefault((p, j), []).append(i)
    out = np.zeros((len(t), 3, 3))
    for i, f in enumerate(at.tolist()):
        for k, p in enumerate(f):
            seen, left = {i}, [i]
            while left:
                for j in goes_on.get((p, left.pop()), ()):
                    if j not in seen:
                        seen.add(j)
                        left.append(j)
            out[i, k] = cross[sorted(seen)].sum(0)
    return out / np.maximum(np.linalg.norm(out, axis=2, keepdims=True), 1e-9)


def curved(t, least, edges=False):
    """Up to four triangles for each, on the curve that the normals already draw: every
    point stays, and the middle of a side goes out as an arc between its two ends would.
    A side that is open or drawn sharp, next to other clothes or whose middle would go
    out less than `least` stays whole: its triangles are few where no one would see more. Nothing else is
    touched, so no bump can appear that the light did not show. edges: for things, where
    the light is not enough (see lie()); an edge goes out only as its two faces curve."""
    flat = t.reshape(-1, t.shape[2])
    _, at = np.unique((flat[:, :3] / 0.02).round(), axis=0, return_inverse=True)
    at = at.reshape(-1, 3)
    normal = np.zeros((at.max() + 1, 3))
    np.add.at(normal, at.reshape(-1), flat[:, 3:6])
    normal /= np.maximum(np.linalg.norm(normal, axis=1, keepdims=True), 1e-9)
    sides = {}
    for i, f in enumerate(at.tolist()):
        for a in range(3):
            sides.setdefault(tuple(sorted((f[a], f[(a + 1) % 3]))), []).append((i, a))
    middle = (t + np.roll(t, -1, 1)) / 2                        # of the sides 01, 12, 20
    bulge = np.zeros(middle.shape[:2] + (3,))
    own = lie(t, at, sides) if edges else None
    for (u, v), two in sides.items():
        if edges:
            if len(two) != 2 or u == v:
                continue
            out = []
            for i, a in two:
                b = (a + 1) % 3
                half = (t[i, b, :3] - t[i, a, :3]) / 2
                out.append(-((half @ own[i, a]) * own[i, a] - (half @ own[i, b]) * own[i, b]) / 4)
            one = np.abs(out[0] - out[1]).max() < 1e-6          # the same curve on both sides
            for i, a in two:
                bulge[i, a] = out[0] if one else out[0] + out[1]
            continue
        n = np.array([t[i, k, 3:6] for i, a in two for k in ((a, (a + 1) % 3) if at[i, a] == u else ((a + 1) % 3, a))])
        if len(two) < 2 or u == v or (np.einsum("ij,ij->i", n, normal[[u, v] * len(two)]) < 0.9).any():
            continue
        i, a = two[0]
        p, q = t[i, a, :3], t[i, (a + 1) % 3, :3]
        if at[i, a] != u:
            p, q = q, p
        half = (q - p) / 2
        out = -((half @ normal[u]) * normal[u] - (half @ normal[v]) * normal[v]) / 4
        for i, a in two:
            bulge[i, a] = out
    # One that would come through is flat, and so are its neighbours at its sides.
    flat_sides = {tuple(sorted((at[i, a], at[i, (a + 1) % 3]))) for i in np.flatnonzero(pierced(t, at, bulge)) for a in range(3)}
    for side in flat_sides:
        for i, a in sides[side]:
            bulge[i, a] = 0
    middle[..., :3] += bulge
    long = np.linalg.norm(middle[..., 3:6], axis=2, keepdims=True)
    middle[..., 3:6] /= np.maximum(long, 1e-9)
    # Both triangles at a side have the same bulge there, so both split it or neither.
    split = np.linalg.norm(bulge, axis=2) > least
    new = []
    for i in range(3):                                          # each with the corner i first
        a, b, c = t[:, i], t[:, (i + 1) % 3], t[:, (i + 2) % 3]
        x, y, z = middle[:, i], middle[:, (i + 1) % 3], middle[:, (i + 2) % 3]
        sx, sy, sz = split[:, i], split[:, (i + 1) % 3], split[:, (i + 2) % 3]
        one, two = sx & ~sy & ~sz, sx & ~sy & sz
        new += [np.stack(k, 1)[one] for k in ((a, x, c), (x, b, c))]
        new += [np.stack(k, 1)[two] for k in ((a, x, z), (x, b, c), (x, c, z))]
        if i == 0:
            new += [np.stack(k, 1)[split.all(1)] for k in ((a, x, z), (x, b, y), (z, y, c), (x, y, z))]
            new.append(t[~split.any(1)])
    return np.concatenate(new)


THINGS = "ITEM", "FIX", "INST", "DOOR"
FINE = 7500             # a model with more triangles, as most made for the scenes, is not given any


def round_off(c, times, least, edges=False):
    """The model with its soft meshes rounded, but the very small: no other shape,
    picture or bones. How many triangles, before and after."""
    soups = {i: c.soup(len(c.rest), i) for i in c.rests}
    soups = {i: x for i, x in soups.items() if sum(map(len, x.values())) > 100}
    if sum(len(x) for soup in soups.values() for x in soup.values()) > FINE:
        times = 0
        if not any(red(x).any() for soup in soups.values() for x in soup.values()):
            return 0, 0
    return np.sum([round_mesh(c, i, x, times, least, edges) for i, x in soups.items()], 0) if soups else (0, 0)


def round_mesh(c, mesh, soup, times, least, edges=False):
    palette, _ = c.palette(mesh)
    for x in soup.values():
        unmark(x)
    # All at once, so that no seam opens between the materials.
    t = np.concatenate([np.concatenate([x[..., :11], np.full((len(x), 3, 1), m), x[..., [11 + i for i in palette]]], 2)
                        for m, x in soup.items()])
    for _ in range(times):
        t = curved(t, least, edges)
    of = t[:, 0, 11].round().astype(int)
    parts = {m: np.delete(t[of == m], 11, 2) for m in soup}
    together(parts, np.concatenate([x[..., :3].reshape(-1, 3) for x in parts.values()]))
    for m, x in parts.items():
        x[..., 11:] /= x[..., 11:].sum(2, keepdims=True)
    c.wear(mesh, parts, False)
    return sum(map(len, soup.values())), sum(map(len, parts.values()))


def round_thing(model, times, least):
    """The same for a rigid thing (a bottle, a key): each mesh, in its own space, with
    all its materials at once. `least` goes down with the size: these are seen close."""
    before = after = 0
    for mesh in model.kids(model.kids(B)[2]):
        for lod in [x for k in model.kids(model.kids(mesh)[1])[1:] for x in model.kids(k)]:
            subs = model.kids(model.kids(lod)[0])
            soup = {o: model.triangles_of(o) for o in subs}
            soup = {o: x for o, x in soup.items() if len(x)}
            if not soup:
                continue
            t = np.concatenate([np.concatenate([x, np.full((len(x), 3, 1), i)], 2) for i, x in enumerate(soup.values())])
            before += len(t)
            points = t[..., :3].reshape(-1, 3)
            size = np.linalg.norm(points.max(0) - points.min(0))
            old = len(t)
            if old <= FINE:
                for _ in range(times):
                    t = curved(t, min(least, size / 500), True)
            grown = np.abs([t[..., :3].max((0, 1)) - points.max(0), t[..., :3].min((0, 1)) - points.min(0)]).max()
            if grown > 0.03 * size:             # a sheet of paper, bent at its sides
                return 0, 0
            after += len(t)
            if len(t) == old:
                continue
            of = t[:, 0, 11].round().astype(int)
            for i, o in enumerate(soup):
                if (of == i).sum() != len(soup[o]):
                    model.fill(o, t[of == i, :, :11])
    return (before, after) if after > before else (0, 0)


def size_of(model):
    """From corner to corner, of its largest mesh."""
    size = 0
    for mesh in model.kids(model.kids(B)[2]):
        p = [model.array(model.kids(model.kids(b)[4])[0])[:, :3] for b in model._walk(mesh) if model.node(b)[1] & 0x7F == 0x56]
        if p:
            p = np.concatenate(p)
            size = max(size, np.linalg.norm(p.max(0) - p.min(0)))
    return size


def character(f, base, kind, who):
    f.seek(base)
    _, o, _ = next(m for m in members(f.read(0x800)) if m[0] == kind)
    f.seek(base + o)
    _, at, size = next(m for m in members(f.read(0x2000)) if m[0] == who)
    f.seek(base + o + at)
    return f.read(size)


def rounded(job):
    """Writes a character of the pack, rounded; what to tell."""
    iso, at, size, group, who, out, times, least, within = job
    with open(iso, "rb") as f:
        f.seek(at)
        pack = f.read(size)
    try:
        _, o, s = members(pack)[0]
        mdl = pack[o:o + s]
        _, o, s = members(mdl)[1]
        assert mdl[o:o + 7] == b"I3D_BIN"
    except (AssertionError, IndexError, struct.error):
        return f"{group}/{who}: not a model"
    try:
        try:
            model = Character(mdl[o:o + s])
            off = functools.partial(round_off, edges=group in THINGS)
        except StopIteration:                       # no soft mesh
            model, off = Model(mdl[o:o + s]), round_thing
        if within and size_of(model) > within:
            return f"{group}/{who}: too large"
        before, after = off(model, times, least)
    except (AssertionError, IndexError, ValueError, struct.error) as e:
        return f"{group}/{who}: left as it is ({type(e).__name__}: {e})"
    if not after:
        return f"{group}/{who}: nothing to do"
    new = replace_member(pack, 0, replace_member(mdl, 1, model.done()))
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, f"chara_{group}_{who}.rpk"), "wb") as f:
        f.write(new)
    return f"{group}/{who}: {before} -> {after} triangles, {len(pack)} -> {len(new)} bytes"


def save(where, name, old, new):
    os.makedirs(where, exist_ok=True)
    with open(os.path.join(where, name), "wb") as f:
        f.write(new)
    print(f"{name}: {len(old)} -> {len(new)} bytes")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso", required=True)
    ap.add_argument("--out", default="models")
    ap.add_argument("--round", action="append", default=[], metavar="GROUP[/NAME]",
                    help="these rounded, and not Jennifer: BWN/bwn, ENEMY...")
    ap.add_argument("--times", type=int, default=1, help="--round: up to four times the triangles, each")
    ap.add_argument("--least", type=float, default=0.1,
                    help="--round: sides that would move less than this (centimetres) stay as they are")
    ap.add_argument("--within", type=float, metavar="CM", help="--round: only what is not larger than this")
    a = ap.parse_args()
    if a.round:
        jobs = []
        with open(a.iso, "rb") as f:
            base, _ = find_file(f, "DATA/CH/CHARA.RPK")
            f.seek(base)
            for group, o, _ in members(f.read(0x800)):
                f.seek(base + o)
                jobs += [(a.iso, base + o + at, size, group, who, a.out, a.times, a.least, a.within) for who, at, size in members(f.read(0x4000))
                         if group in a.round or f"{group}/{who}" in a.round]
        with multiprocessing.Pool(max(1, os.cpu_count() // 3)) as pool:
            for i, told in enumerate(pool.imap(rounded, jobs), 1):
                print(f"{i}/{len(jobs)} {told}", flush=True)
        return
    with open(a.iso, "rb") as f:
        base, _ = find_file(f, "DATA/CH/CHARA.RPK")
        pc, md = character(f, base, "PC", "pc"), character(f, base, "ACTION", "mdpc")

    def model(pack):
        _, o, s = members(pack)[0]
        mdl = pack[o:o + s]
        return mdl, [mdl[o:o + s] for _, o, s in members(mdl)]
    mdl, files = model(pc)
    _, film = model(md)
    play, other = Character(files[1]), Character(film[1])
    tone = tones((play, files[0]), (other, film[0]))
    print("tone:", ", ".join(f"{other.texture_of(m)[1]} {x:.2f}" for m, x in sorted(tone.items())))
    transplant(play, other, tone)
    mdl = replace_member(replace_member(mdl, 1, play.done()), 0, film[0])
    out = replace_member(pc, 0, mdl)
    save(a.out, "chara_PC_pc.rpk", pc, out)


if __name__ == "__main__":
    main()
