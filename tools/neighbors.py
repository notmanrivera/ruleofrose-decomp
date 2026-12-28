#!/usr/bin/env python3
"""Near twins: the matched functions most like a pending one, as a hint.

    tools/.venv/Scripts/python.exe tools/neighbors.py unk/HfmMain cmdExec   # its 3 nearest
    tools/.venv/Scripts/python.exe tools/neighbors.py --stats                     # coverage
    tools/.venv/Scripts/python.exe tools/neighbors.py --build                     # rebuild the cache

tools/twins.py finds a matched function with the same instruction sequence:
the technique that closed the most functions (149 in 14 days, 2026-12-06).
This finds the ones that are only alike: each function's shape (twins.py's
mnemonic sequence) as a bag of mnemonic pairs and triples, compared by
cosine, times a size ratio (a 20- and a 200-instruction function are not
alike however their pairs look), plus a little for the same file or class.
Only functions of the same toolchain are compared (mw/i3d's C on ee-gcc 3.2
with mw/i3d; the game's C++ with the game). tools/work.py puts the nearest
ones' C++ in the scratch file when there is no exact twin; the score also
feeds tools/router.py. Cache: build/neighbors.json (rebuilt when the twins
index changes).
"""
import argparse
import collections
import json
import math
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import configure  # noqa: E402
import twins  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CACHE = ROOT / "build/neighbors.json"
MIN_SCORE = 0.80          # below it a "neighbor" is noise in the scratch file


def group(name):
    return configure.toolchain(name)[0]


def vec(shape):
    ops = shape.split()
    c = collections.Counter()
    for n in (2, 3):
        for i in range(len(ops) - n + 1):
            c[" ".join(ops[i:i + n])] += 1
    norm = math.sqrt(sum(v * v for v in c.values())) or 1.0
    return {k: v / norm for k, v in c.items()}, len(ops)


def cls(fn):
    m = re.match(r"^([A-Za-z_]\w*?)__vfunc_\d+$", fn) or re.match(r"^\w+?__\d+([A-Za-z_]\w*)", fn)
    return m.group(1) if m else None


def score(a, b, same_file, same_cls):
    (va, na), (vb, nb) = a, b
    if len(va) > len(vb):
        va, vb = vb, va
    cos = sum(v * vb.get(k, 0.0) for k, v in va.items())
    size = min(na, nb) / max(na, nb)
    return cos * (0.6 + 0.4 * size) + (0.03 if same_file else 0) + (0.03 if same_cls else 0)


def build():
    matched, pending = twins.index()
    done = [(f, fn, shape) for shape, lst in matched.items() for f, fn in lst]
    by_group = collections.defaultdict(list)
    for f, fn, shape in done:
        if len(shape.split()) >= twins.MIN_INSNS:
            by_group[group(f)].append((f, fn, vec(shape)))
    out = {}
    for (f, fn), shape in pending.items():
        if len(shape.split()) < twins.MIN_INSNS or shape in matched:
            continue                                   # tiny, or an exact twin already
        v = vec(shape)
        c = cls(fn)
        best = []
        for g, gn, gv in by_group[group(f)]:
            s = score(v, gv, g == f, c is not None and cls(gn) == c)
            if s >= 0.5:
                best.append((round(s, 3), g, gn))
        best.sort(reverse=True)
        out[f"{f} {fn}"] = best[:3]
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    key = twins.CACHE.stat().st_mtime_ns if twins.CACHE.exists() else 0
    CACHE.write_text(json.dumps({"key": key, "near": out}))
    return out


def load():
    try:
        data = json.loads(CACHE.read_text())
        key = twins.CACHE.stat().st_mtime_ns if twins.CACHE.exists() else 0
        if data.get("key") == key:
            return data["near"]
    except (OSError, ValueError):
        pass
    return build()


def nearest(name, fn, k=3, min_score=MIN_SCORE):
    return [tuple(x) for x in load().get(f"{name} {fn}", []) if x[0] >= min_score][:k]


def hint(name, fn, k=2, max_lines=40):
    """The scratch file's comment: the nearest matched functions' C++, each
    cut to max_lines, or "" (tools/work.py)."""
    out = []
    for s, g, gn in nearest(name, fn, k):
        src = twins.source_of(g, gn)
        if not src:
            continue
        lines = src.split("\n")
        if len(lines) > max_lines:
            lines = lines[:max_lines] + [f"    ... ({len(lines) - max_lines} more lines in src/{g}.cpp)"]
        out.append(f"//\n// Alike (score {s:.2f}, tools/neighbors.py): {g} {gn}, already matched:\n"
                   + "".join(f"// {ln}\n" for ln in lines))
    return "".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name", nargs="?")
    ap.add_argument("function", nargs="?")
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--stats", action="store_true")
    a = ap.parse_args()
    near = build() if a.build else load()
    if a.stats or not a.name:
        tops = [v[0][0] for v in near.values() if v]
        bands = collections.Counter("≥0.90" if t >= .9 else "0.80-0.90" if t >= .8 else "0.65-0.80" if t >= .65
                                    else "<0.65" for t in tops)
        print(f"{len(near)} pending functions without an exact twin; nearest matched one:")
        for b in ("≥0.90", "0.80-0.90", "0.65-0.80", "<0.65"):
            print(f"  {b:10} {bands[b]:5}")
        print(f"  none       {sum(1 for v in near.values() if not v):5}")
        return
    for s, g, gn in near.get(f"{a.name} {a.function}", []):
        print(f"{s:.3f}  {g} {gn}")


if __name__ == "__main__":
    main()
