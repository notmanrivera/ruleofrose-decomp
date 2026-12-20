"""Permuter telemetry: one row per function a queue worked on.

Queues (Triborg shape_perm_queue, Smoke cpp_perm_queue, Cyrax permute_queue)
append to build/permuter_runs.tsv of the coordinator checkout (git-ignored,
so a run never dirties the tree permuter_merge needs clean). Before a push
the coordinator publishes it:

    tools/.venv/Scripts/python.exe tools/permuter_runs.py --publish

which copies the rows to notes/permuter_runs.tsv (versioned) and rewrites
notes/permuter_runs_summary.tsv: per date and tool, functions, compiles,
hours, exact, landed, false positives (a reported match the real source
refuted). The 2026-12-20 review: without a denominator no rate can be
judged, Smoke's false positives included.
"""
import argparse
import csv
import time
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COLS = ["date", "tool", "version", "file", "function", "start", "end", "compiles", "seconds",
        "exact", "landed", "false_positive", "note"]
SUMMARY = ["date", "tool", "functions", "compiles", "hours", "exact", "landed", "false_positive"]


def verdict_flags(verdict):
    """(landed, false_positive) from permuter_merge.merge()'s verdict for a
    candidate its queue reported as a match ('' when none was reported)."""
    if not verdict:
        return 0, 0
    if verdict == "merged":
        return 1, 0
    return 0, int("verification failed" in verdict or verdict.startswith("object"))


def log(main_dir, tool, file, function, **row):
    p = Path(main_dir) / "build" / "permuter_runs.tsv"
    p.parent.mkdir(parents=True, exist_ok=True)
    row = {"date": time.strftime("%Y-%m-%d %H:%M"), "tool": tool, "file": file, "function": function, **row}
    if "verdict" in row:
        landed, fp = verdict_flags(row.pop("verdict"))
        row.setdefault("landed", landed)
        row.setdefault("false_positive", fp)
    new = not p.exists()
    with p.open("a", encoding="utf8", newline="\n") as f:
        if new:
            f.write("\t".join(COLS) + "\n")
        f.write("\t".join(str(row.get(c, "")).replace("\t", " ").replace("\n", " ") for c in COLS) + "\n")


def read(p):
    if not p.exists():
        return []
    with p.open(encoding="utf8", newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def num(v):
    try:
        return float(v)
    except (TypeError, ValueError):
        return 0.0


def summary(rows):
    acc = defaultdict(lambda: dict.fromkeys(SUMMARY[2:], 0.0))
    for r in rows:
        s = acc[(r["date"][:10], r["tool"])]
        s["functions"] += 1
        s["compiles"] += num(r.get("compiles"))
        s["hours"] += num(r.get("seconds")) / 3600
        for k in ("exact", "landed", "false_positive"):
            s[k] += num(r.get(k))
    out = []
    for (date, tool), s in sorted(acc.items()):
        out.append({"date": date, "tool": tool, **{k: (f"{v:.2f}" if k == "hours" else str(int(v))) for k, v in s.items()}})
    return out


def write(p, cols, rows):
    with p.open("w", encoding="utf8", newline="\n") as f:
        w = csv.DictWriter(f, cols, delimiter="\t", lineterminator="\n", extrasaction="ignore")
        w.writeheader()
        w.writerows(rows)


def publish(root=ROOT):
    """Append new build/ rows to notes/permuter_runs.tsv (deduplicated) and
    rewrite the summary. Returns the number of rows added."""
    root = Path(root)
    src, dst = root / "build/permuter_runs.tsv", root / "notes/permuter_runs.tsv"
    old = read(dst)
    seen = {tuple(r.get(c, "") for c in COLS) for r in old}
    new = [r for r in read(src) if tuple(r.get(c, "") for c in COLS) not in seen]
    rows = old + new
    if rows:
        write(dst, COLS, rows)
        write(root / "notes/permuter_runs_summary.tsv", SUMMARY, summary(rows))
    return len(new)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--publish", action="store_true", help="copy build/ rows into notes/ and rewrite the summary")
    a = ap.parse_args()
    if a.publish:
        print(f"{publish()} new rows")
    for s in summary(read(ROOT / "notes/permuter_runs.tsv") + ([] if a.publish else read(ROOT / "build/permuter_runs.tsv"))):
        print("\t".join(s[c] for c in SUMMARY))


if __name__ == "__main__":
    main()
