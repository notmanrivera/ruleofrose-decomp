#!/usr/bin/env python3
"""How hard is a pending function? A small model trained on our own outcomes.

    tools/.venv/Scripts/python.exe tools/router.py            # train, check, score pending -> build/router.tsv
    tools/.venv/Scripts/python.exe tools/router.py --show 20  # the 20 easiest pending functions

Outcomes (labels): a function some worker committed and that is in C now
counts as a success; one still in asm with a NON_MATCHING commit or a skip
(build/workers/skipped.txt) as a failure. Features from its asm
(asm/<file>.s): size, branches, backward branches (loops), calls, float
ops, a jump table, C++ method or not, mw/i3d or not (not twins or
neighbors: those indexes cover pending functions only and leak the label).
Model: logistic regression in plain Python (no numpy), checked on a held-out
fifth (AUC). Pending functions get p(success) and a tier: easy (free models:
OpenCode), medium (Codex), hard (strong models, or Sektor first when close).
tools/backlog.py --tier easy|medium|hard reads build/router.tsv.
"""
import argparse
import math
import random
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import backlog  # noqa: E402
import neighbors  # noqa: E402
import twins  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build/router.tsv"
INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"^\s*(\.L[0-9A-Fa-f_]+|\w+):")
FUNC = re.compile(r"^\s*(?:nonmatching|glabel)\s+([^\s,]+)")
FLOAT = re.compile(r"\.s$|^(mtc1|mfc1|lwc1|swc1|cvt|c\.)")
NAMES = ["bias", "log_size", "branch_rate", "loops", "call_rate", "float_rate", "jump_table",
         "method", "i3d"]


def asm_features(name):
    """{function: [features but twin/near]} from asm/<name>.s."""
    path = ROOT / "asm" / f"{name}.s"
    if not path.exists():
        return {}
    out, fn, ops, labels = {}, None, [], {}

    def close():
        if fn and ops:
            n = len(ops)
            br = sum(1 for o, _ in ops if o.startswith("b") and o not in ("break",))
            back = 0
            for i, (o, a) in enumerate(ops):
                if o.startswith("b") and o != "break":
                    t = re.search(r"(\.L[0-9A-Fa-f_]+)\s*$", a)
                    if t and labels.get(t.group(1), 1 << 30) <= i:
                        back += 1
            calls = sum(1 for o, _ in ops if o in ("jal", "jalr"))
            flt = sum(1 for o, _ in ops if FLOAT.search(o))
            jt = any(o == "jr" and "$31" not in a and "ra" not in a for o, a in ops)
            out[fn] = [math.log(n), br / n, min(back, 5), calls / n, flt / n, float(jt)]

    for line in path.read_text(errors="replace").splitlines():
        m = FUNC.match(line)
        if m:
            close()
            fn = m.group(1) if not m.group(1).startswith(("D_", "jtbl_", "g_", "s_")) else None
            ops, labels = [], {}
            continue
        if fn is None:
            continue
        lm = LABEL.match(line)
        if lm and not INSN.match(line):
            labels[lm.group(1)] = len(ops)
        im = INSN.match(line)
        if im:
            ops.append((im.group(1), im.group(2)))
    close()
    return out


def outcomes():
    """{(file, fn): 1 success / 0 failure}, for functions a worker tried."""
    log = subprocess.run(["git", "log", "--format=%s"], cwd=ROOT, capture_output=True, text=True,
                         encoding="utf-8", errors="replace").stdout
    tried_ok, tried_nm = set(), set()
    for s in log.splitlines():
        m = re.match(r"^([\w/]+): (\S+)( \(NON_MATCHING\))?$", s)
        if m:
            (tried_nm if m.group(3) else tried_ok).add((m.group(1), m.group(2)))
    skipped = set(backlog.skipped_by())
    pend = set()
    for cpp in (ROOT / "src").rglob("*.cpp"):
        name = cpp.relative_to(ROOT / "src").with_suffix("").as_posix()
        pend |= {(name, f) for f, _ in backlog.pending(cpp)}
    lab = {}
    for k in tried_ok | tried_nm | skipped:
        if k in pend:
            lab[k] = 0
        elif k in tried_ok:
            lab[k] = 1
    return lab, pend


def features(name, fn, base, idx_matched, idx_pending, near):
    f = base.get(name, {}).get(fn)
    if f is None:
        return None
    shape = idx_pending.get((name, fn))
    twin = 1.0 if shape is not None and shape in idx_matched else 0.0
    nb = near.get(f"{name} {fn}") or []
    nscore = nb[0][0] if nb else 0.0
    method = 1.0 if re.search(r"__vfunc_\d+$|__\d+[A-Za-z_]", fn) else 0.0
    # twin and near are known only for pending functions (twins.py and
    # neighbors.py index those): as features they leaked the label (a
    # matched function always had 0) and gave a false AUC of 0.92; they
    # stay out of the model and only break ties in the scoring
    return [1.0] + f + [method, 1.0 if name.startswith("mw/") else 0.0]


def sigmoid(z):
    return 1 / (1 + math.exp(-max(-30, min(30, z))))


def train(X, y, epochs=400, lr=0.3, l2=1e-3):
    w = [0.0] * len(X[0])
    for _ in range(epochs):
        g = [0.0] * len(w)
        for xi, yi in zip(X, y):
            e = sigmoid(sum(a * b for a, b in zip(w, xi))) - yi
            for j, v in enumerate(xi):
                g[j] += e * v
        w = [wj - lr * (gj / len(X) + l2 * wj) for wj, gj in zip(w, g)]
    return w


def auc(p, y):
    pos = [a for a, b in zip(p, y) if b]
    neg = [a for a, b in zip(p, y) if not b]
    if not pos or not neg:
        return float("nan")
    wins = sum((a > b) + 0.5 * (a == b) for a in pos for b in neg)
    return wins / (len(pos) * len(neg))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--show", type=int, default=0)
    a = ap.parse_args()
    lab, pend = outcomes()
    files = sorted({k[0] for k in lab} | {k[0] for k in pend})
    base = {n: asm_features(n) for n in files}
    idx_matched, idx_pending = twins.index()
    near = neighbors.load()
    rows = [(k, features(*k, base, idx_matched, idx_pending, near)) for k in lab]
    rows = [(k, x) for k, x in rows if x]
    # standardize all but the bias
    cols = list(zip(*[x for _, x in rows]))
    mu = [0.0] + [sum(c) / len(c) for c in cols[1:]]
    sd = [1.0] + [(sum((v - m) ** 2 for v in c) / len(c)) ** 0.5 or 1.0 for c, m in zip(cols[1:], mu[1:])]
    norm = lambda x: [x[0]] + [(v - m) / s for v, m, s in zip(x[1:], mu[1:], sd[1:])]  # noqa: E731
    random.seed(7)
    random.shuffle(rows)
    cut = len(rows) // 5
    test, trainset = rows[:cut], rows[cut:]
    w = train([norm(x) for _, x in trainset], [lab[k] for k, _ in trainset])
    pt = [sigmoid(sum(a * b for a, b in zip(w, norm(x)))) for _, x in test]
    print(f"{len(rows)} tried functions ({sum(lab[k] for k, _ in rows)} matched); "
          f"held-out AUC {auc(pt, [lab[k] for k, _ in test]):.2f} (0.5 = chance, 1 = perfect)")
    print("weights (standardized): " + ", ".join(f"{n} {v:+.2f}" for n, v in zip(NAMES, w)))
    w = train([norm(x) for _, x in rows], [lab[k] for k, _ in rows])        # all data for scoring
    scored = []
    for k in sorted(pend):
        x = features(*k, base, idx_matched, idx_pending, near)
        if x:
            p = sigmoid(sum(a * b for a, b in zip(w, norm(x))))
            tier = "easy" if p >= 0.7 else "hard" if p < 0.35 else "medium"
            scored.append((p, k, tier))
    scored.sort(reverse=True)
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with open(OUT, "w", encoding="utf8", newline="\n") as f:
        f.write("# file\tfunction\tp_success\ttier  (tools/router.py)\n")
        for p, (name, fn), tier in scored:
            f.write(f"{name}\t{fn}\t{p:.3f}\t{tier}\n")
    tiers = {t: sum(1 for *_, tt in scored if tt == t) for t in ("easy", "medium", "hard")}
    print(f"{len(scored)} pending scored -> {OUT.relative_to(ROOT).as_posix()}: "
          + ", ".join(f"{t} {n}" for t, n in tiers.items()))
    for p, (name, fn), tier in scored[:a.show]:
        print(f"  {p:.2f} {tier:6} {name} {fn}")


if __name__ == "__main__":
    main()
