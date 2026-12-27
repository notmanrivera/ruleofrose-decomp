"""Rounds what the PS2 had to draw with few triangles. Runs inside Blender:

    blender -b -P port/tools/refine.py -- IN.npz OUT.npz [LEVEL] [ANGLE]

IN has arrays n x 3 x 11 (position, normal, colour, u, v: see roommodel.py), OUT
the same names with more triangles. The curved surface goes through the original
points; edges that the original draws sharp stay sharp. Nothing is added to the
shape, the picture on it or the light.
"""
import math
import sys

import bpy
import numpy as np


def weld(p, eps=0.02):
    """Numbers for equal places, and the places."""
    _, first, number = np.unique(np.round(p / eps), axis=0, return_index=True, return_inverse=True)
    return number.reshape(-1), p[first]


def build(t, angle):
    number, places = weld(t[..., :3].reshape(-1, 3))
    faces = number.reshape(-1, 3)
    seen, keep = set(), []
    for i, f in enumerate(faces.tolist()):
        key = tuple(sorted(f))
        if len(set(f)) == 3 and key not in seen:
            seen.add(key)
            keep.append(i)
    t, faces = t[keep], faces[keep]
    me = bpy.data.meshes.new("part")
    me.from_pydata(places.tolist(), [], faces.tolist())
    order = np.empty(len(me.loops), np.int32)
    me.loops.foreach_get("vertex_index", order)
    assert (order == faces.reshape(-1)).all()
    uv = me.uv_layers.new(name="uv")
    uv.data.foreach_set("uv", t[..., 9:11].astype("f").ravel())
    colour = me.color_attributes.new("light", "FLOAT_COLOR", "CORNER")
    rgba = np.ones((len(order), 4), "f")
    rgba[:, :3] = t[..., 6:9].reshape(-1, 3)
    colour.data.foreach_set("color", rgba.ravel())

    # Sharp: the two sides have their own normals, or fold more than ANGLE.
    normals = t[..., 3:6]
    flat = np.cross(t[:, 1, :3] - t[:, 0, :3], t[:, 2, :3] - t[:, 0, :3])
    flat /= np.maximum(np.linalg.norm(flat, axis=1, keepdims=True), 1e-9)
    sides = {}
    for i, f in enumerate(faces.tolist()):
        for a in range(3):
            b = (a + 1) % 3
            sides.setdefault(tuple(sorted((f[a], f[b]))), []).append((i, {f[a]: a, f[b]: b}))
    crease = me.attributes.new("crease_edge", "FLOAT", "EDGE")
    for e in me.edges:
        s = sides[tuple(sorted(e.vertices))]
        sharp = len(s) != 2
        if len(s) == 2:
            (i, x), (j, y) = s
            split = min(normals[i, x[v]] @ normals[j, y[v]] for v in e.vertices) < 0.9
            sharp = split and flat[i] @ flat[j] < math.cos(math.radians(angle))
            sharp = sharp or flat[i] @ flat[j] < math.cos(math.radians(100))
        if sharp:                   # an open edge too: what it touches does not move
            e.use_edge_sharp = len(s) == 2
            crease.data[e.index].value = 1.0
    # A corner of an open edge stays a corner.
    open_edges = {}
    for (a, b), s in sides.items():
        if len(s) == 1:
            open_edges.setdefault(a, []).append(b)
            open_edges.setdefault(b, []).append(a)
    corner = me.attributes.new("crease_vert", "FLOAT", "POINT")
    for v, ends in open_edges.items():
        d = [places[e] - places[v] for e in ends]
        d = [x / max(np.linalg.norm(x), 1e-9) for x in d]
        if len(d) != 2 or d[0] @ d[1] > -math.cos(math.radians(50)):
            corner.data[v].value = 1.0
    return me, places


class Parts:
    """Light and picture of the original surface at the place closest to a point.
    The curve slides along the surface, the picture must not."""

    def __init__(self, me):
        n = len(me.polygons)
        me.attributes.new("source", "INT", "FACE").data.foreach_set("value", np.arange(n))
        co = np.array([v.co for v in me.vertices])
        uv = np.array([x.uv for x in me.uv_layers["uv"].data])
        light = np.array([x.color[:3] for x in me.color_attributes["light"].data])
        value = np.concatenate([light, uv], 1)
        self.tris, sides = [], {}
        for f in me.polygons:
            v, l = list(f.vertices), list(f.loop_indices)
            self.tris.append([(co[[v[0], v[k], v[k + 1]]], value[[l[0], l[k], l[k + 1]]]) for k in range(1, len(v) - 1)])
            for k in range(len(v)):
                j = (k + 1) % len(v)
                sides.setdefault(tuple(sorted((v[k], v[j]))), []).append((f.index, {v[k]: l[k], v[j]: l[j]}))
        next_to = [set() for _ in range(n)]
        for s in sides.values():
            if len(s) == 2:
                (i, x), (j, y) = s
                if all(np.abs(value[x[v]] - value[y[v]]).max() < 0.02 for v in x):
                    next_to[i].add(j)
                    next_to[j].add(i)
        self.near = []                  # each face with those two steps away
        for i in range(n):
            one = {i} | next_to[i]
            self.near.append(sorted(one.union(*(next_to[j] for j in one))))

    def there(self, p, source):
        out = np.empty((len(p), 3, 5))
        for f in np.unique(source):
            mine = source == f
            q = p[mine].reshape(-1, 3)
            best, value = np.full(len(q), np.inf), np.zeros((len(q), 5))
            for g in self.near[f]:
                for corners, values in self.tris[g]:
                    w = closest(q, corners)
                    d = ((w @ corners - q) ** 2).sum(1)
                    d = d + (0 if g == f else 1e-6)
                    better = d < best
                    best[better], value[better] = d[better], (w @ values)[better]
            out[mine] = value.reshape(-1, 3, 5)
        return out


def closest(q, c):
    """Weights of a triangle's corners at its point closest to each q."""
    a, ab, ac = c[0], c[1] - c[0], c[2] - c[0]
    m = np.array([[ab @ ab, ab @ ac], [ab @ ac, ac @ ac]])
    w = np.zeros((len(q), 3))
    if np.linalg.det(m) > 1e-12:
        r = np.linalg.solve(m, np.stack([(q - a) @ ab, (q - a) @ ac])).T
        w[:, 1:], w[:, 0] = r, 1 - r.sum(1)
    outside = (w < 0).any(1) | (w.sum(1) < 0.5)
    best = np.full(len(q), np.inf)
    for i, j in ((0, 1), (1, 2), (2, 0)):
        side = c[j] - c[i]
        s = np.clip((q - c[i]) @ side / max(side @ side, 1e-12), 0, 1)
        d = ((c[i] + s[:, None] * side - q) ** 2).sum(1)
        better = outside & (d < best)
        best[better] = d[better]
        w[better] = 0
        w[better, i], w[better, j] = 1 - s[better], s[better]
    return w


def refine(t, level, angle):
    me, places = build(t, angle)
    ob = bpy.data.objects.new("part", me)
    bpy.context.scene.collection.objects.link(ob)
    bpy.context.view_layer.objects.active = ob
    ob.select_set(True)
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.mesh.tris_convert_to_quads(face_threshold=math.radians(35), shape_threshold=math.radians(60),
                                       uvs=True, vcols=False, sharp=True)
    bpy.ops.object.mode_set(mode="OBJECT")
    parts = Parts(me)
    m = ob.modifiers.new("curve", "SUBSURF")
    m.levels = m.render_levels = level
    m.uv_smooth = "NONE"
    m.boundary_smooth = "ALL"
    m.use_limit_surface = True
    m.quality = 4

    def now():
        bpy.context.view_layer.update()
        return ob.evaluated_get(bpy.context.evaluated_depsgraph_get())

    # Moves the control points until the curved surface passes through the originals.
    p = places.astype(np.float64).copy()
    reach = np.linalg.norm(places.max(0) - places.min(0)) * 0.03
    for _ in range(12):
        got = np.empty(len(now().data.vertices) * 3, "f")
        ob.evaluated_get(bpy.context.evaluated_depsgraph_get()).data.vertices.foreach_get("co", got)
        miss = places - got.reshape(-1, 3)[:len(places)]
        p += miss * 0.7
        off = p - places
        far = np.linalg.norm(off, axis=1, keepdims=True)
        p = places + off * np.minimum(1, reach / np.maximum(far, 1e-9))
        me.vertices.foreach_set("co", p.astype("f").ravel())
        me.update()
    print("refine: off by at most %.3f, %.3f on average" % (np.abs(miss).max(), np.abs(miss).mean()))

    e = now().to_mesh()
    e.use_auto_smooth = True
    e.auto_smooth_angle = math.pi
    for f in e.polygons:
        f.use_smooth = True
    e.calc_normals_split()
    e.calc_loop_triangles()
    loops = np.empty(len(e.loop_triangles) * 3, np.int32)
    e.loop_triangles.foreach_get("loops", loops)

    def get(data, what, n, count):
        a = np.empty(count * n, "f")
        data.foreach_get(what, a)
        return a.reshape(-1, n)
    count = len(e.loops)
    at = np.empty(count, np.int32)
    e.loops.foreach_get("vertex_index", at)
    co = get(e.vertices, "co", 3, len(e.vertices))[at]
    no = get(e.loops, "normal", 3, count)
    source = np.empty(len(e.polygons), np.int32)
    e.attributes["source"].data.foreach_get("value", source)
    face = np.empty(len(e.loop_triangles), np.int32)
    e.loop_triangles.foreach_get("polygon_index", face)
    co, no = co[loops].reshape(-1, 3, 3), no[loops].reshape(-1, 3, 3)
    return np.concatenate([co, no, parts.there(co, source[face])], 2)


def main():
    a = sys.argv[sys.argv.index("--") + 1:]
    level, angle = int(a[2]) if len(a) > 2 else 2, float(a[3]) if len(a) > 3 else 40
    bpy.ops.wm.read_factory_settings(use_empty=True)
    inp = np.load(a[0])
    out = {k: refine(inp[k], level, angle) for k in inp.files}
    for k in out:
        print("refine: %s, %d triangles from %d" % (k, len(out[k]), len(inp[k])))
    np.savez(a[1], **out)


main()
