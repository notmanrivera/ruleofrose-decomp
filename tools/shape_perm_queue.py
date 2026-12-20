#!/usr/bin/env python3
"""Run Triborg (tools/shape_perm.py) over the near misses, one after
another, and keep what it finds for review (nothing is committed: a winner
can change a header, which other files see).

    tools/new_worktree.sh triborg           # its own worktree: shape_perm.py
    cd ../ror-wt-triborg                     # writes a header there while it compiles
    ../<main>/tools/.venv/Scripts/python.exe tools/shape_perm_queue.py --list --max-off 12
    ../<main>/tools/.venv/Scripts/python.exe tools/shape_perm_queue.py --max-off 12 --minutes 8

The queue is tools/permute_queue.py's (NON_MATCHING attempts, closest
first, measured by the triage where it has run). For each function it runs
tools/work.py (the scratch version, and the status the search must agree
with), then shape_perm.py, and on a MATCH applies the patch to the worktree,
runs tools/match.py on the file (the whole object, other functions
included) and puts the tree back. Results:

    build/shape_perm/results.tsv           one line per function
    build/shape_perm/<file>/<fn>.patch      the best version found (MATCH or closer)
    build/shape_perm/<file>/<fn>.log        shape_perm.py's output

Send back build/shape_perm/ (zip it): results.tsv says which patches match
and whether the whole object still did.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import permute_queue as pq  # noqa: E402
import work  # noqa: E402
import permuter_merge as pm  # noqa: E402
import permuter_runs  # noqa: E402
import backlog  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "shape_perm"
COLS = ["file", "function", "start_workpy", "start", "end", "compiles", "minutes", "file_after_patch", "moves", "version"]


def version():
    """Hash of the move set and prior: a results.tsv row is only final for
    the same version; closers (0 < end < start) are requeued."""
    h = hashlib.sha1()
    for f in ("shape_perm.py", "shapes.py", "permute.py"):
        try:
            h.update((ROOT / "tools" / f).read_bytes())
        except OSError:
            pass
    return h.hexdigest()[:10]


VERSION = version()


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)


def done():
    """Rows already settled: same move/prior version and matched or not closer.
    A closer or a row from an older version is run again."""
    p = OUT / "results.tsv"
    if not p.exists():
        return set()
    lines = p.read_text(encoding="utf8").splitlines()
    if not lines:
        return set()
    header = lines[0].split("\t")
    out = set()
    for ln in lines[1:]:
        if not ln.strip():
            continue
        w = dict(zip(header, ln.split("\t")))
        key = (w.get("file", ""), w.get("function", ""))
        if w.get("version") != VERSION:
            continue
        try:
            start, end = int(w.get("start", "")), int(w.get("end", ""))
        except ValueError:
            out.add(key)
            continue
        if end == 0 or end >= start:
            out.add(key)
    return out


def record(row):
    p = OUT / "results.tsv"
    OUT.mkdir(parents=True, exist_ok=True)
    row = dict(row)
    row.setdefault("version", VERSION)
    new = not p.exists()
    with p.open("a", encoding="utf8", newline="\n") as f:
        if new:
            f.write("\t".join(COLS) + "\n")
        f.write("\t".join(str(row.get(c, "")) for c in COLS) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    # 2026-12-20 review: the bench found nothing new between 200 and 400
    # compiles, and the campaign closed drafts 13-23 edits off. A short triage
    # pass with a stale stop, then a long pass only for the ones it moved.
    ap.add_argument("--minutes", type=float, default=2.5, help="per function, first pass")
    ap.add_argument("--second-minutes", type=float, default=8,
                    help="second pass, only for functions the first pass got closer (0: none)")
    ap.add_argument("--max-off", type=int, default=25, help="only attempts this close")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--only", help="files (or file prefixes), comma-separated")
    ap.add_argument("--budget", type=int, default=0, help="compiles per function (0: shape_perm default)")
    ap.add_argument("--stop-stale", type=int, default=140,
                    help="stop after this many compiles without improvement (0: off); 11 of the 12 past exacts came within 133 compiles")
    ap.add_argument("--list", action="store_true", help="only list the queue")
    ap.add_argument("--merge", action="store_true", help="merge verified winners in the coordinator checkout")
    a = ap.parse_args()
    main_dir = pq.main_checkout()
    if main_dir == ROOT and not a.list:
        sys.exit("run it in its own worktree (tools/new_worktree.sh triborg): it writes headers while it compiles")
    only = tuple(a.only.split(",")) if a.only else None
    queue = [q for q in pq.near_misses(a.max_off, pq.held_files(main_dir))
             if (not only or q[1].startswith(only)) and (q[1], q[2]) not in done()]
    # Bytes, not closeness, are the goal: big functions a few edits off first.
    def worth(q):
        off, name, fn = q[0], q[1], q[2]
        return -(backlog.insns(name, fn) or 1) / ((off if off is not None else 12) + 1)
    queue.sort(key=worth)
    for off, name, fn, status in queue:
        print(f"{off if off is not None else '?':>4} off  {name} {fn}  ({status})")
    if a.list:
        return
    py = sys.executable
    # A queue killed mid-search (stopped, restarted) leaves the header or
    # source it was splicing; this worktree is the queue's own, so put it
    # back instead of refusing every function (2026-12-20: a stop left
    # src/game/gamsnd.h edited and the restarted queue exited).
    left = git("status", "--porcelain", "--untracked-files=no", "--", "src", "include").stdout.strip()
    if left:
        print(f"restoring what an interrupted search left: {left}", flush=True)
        git("checkout", "--", "src", "include")
    subprocess.run([py, "tools/match.py", "--server", "start"], cwd=ROOT, check=True)
    closer = []
    for off, name, fn, status in queue:
        res = run_one(a, py, main_dir, name, fn, status, a.minutes)
        if res == "stop":
            return
        if res and 0 < res["score"] < res["start"]:
            closer.append((name, fn, status))
        if res == "stop":
            return
    if a.second_minutes:
        for name, fn, status in closer:
            if run_one(a, py, main_dir, name, fn, status + "; second pass", a.second_minutes, stale=0) == "stop":
                return


def run_one(a, py, main_dir, name, fn, status, minutes, stale=None):
    """One shape_perm run on one function; its row goes to results.tsv and
    the telemetry. Returns shape_perm's result, None, or "stop"."""
    stale = a.stop_stale if stale is None else stale
    if True:
        if os.environ.get("ROR_PERMUTERS_MANAGED") and (main_dir / "build/workers/PERMUTERS_OFF").exists():
            return "stop"
        if git("status", "--porcelain", "--untracked-files=no", "--", "src", "include").stdout.strip():
            sys.exit("src/ or include/ has changes: put them away first (the search writes headers there)")
        print(f"\n== {name} {fn}: {status}", flush=True)
        r = subprocess.run([py, "tools/work.py", name, fn], cwd=ROOT, capture_output=True, text=True)
        st = re.search(rf"^  0x[0-9A-F]+ {re.escape(fn)}\s+0x[0-9a-f]+\s+(.*)$", r.stdout, re.M)
        row = {"file": name, "function": fn, "start_workpy": work.score(st.group(1).strip()) if st else "no-compile"}
        if not st:
            print("  does not compile as it is; next")
            record(row)
            return None
        d = OUT / name
        d.mkdir(parents=True, exist_ok=True)
        js = d / f"{fn}.json"
        js.unlink(missing_ok=True)
        extra = []
        if a.budget: extra += ["--budget", str(a.budget)]
        if stale: extra += ["--stop-stale", str(stale)]
        with open(d / f"{fn}.log", "w", encoding="utf8") as log:
            subprocess.run([py, "tools/shape_perm.py", name, fn, "--minutes", str(minutes),
                            "--jobs", str(a.jobs), "--json", str(js),
                            "--move-stats", str(OUT / "move-stats.jsonl"), *extra], cwd=ROOT, stdout=log, stderr=subprocess.STDOUT)
        try:
            res = json.loads(js.read_text(encoding="utf8").splitlines()[-1])
        except (OSError, IndexError, ValueError):
            row["start"] = "error (see the log)"
            record(row)
            return None
        row.update(start=res["start"], end=res["score"], compiles=res["compiles"],
                   minutes=round(res["seconds"] / 60, 1), moves=" + ".join(res["moves"]))
        patch = d / f"{fn}.shape.patch"
        if patch.exists() and (res["score"] == 0 or res["score"] < res["start"]):
            shutil.copy(patch, d / f"{fn}.patch")
        if res["score"] == 0:
            ap_ = git("apply", str(patch))
            if ap_.returncode:
                row["file_after_patch"] = "patch does not apply"
            else:
                try:
                    m = subprocess.run([py, "tools/match.py", name, "--all"], cwd=ROOT, capture_output=True, text=True)
                    text = m.stdout + m.stderr
                    (d / f"{fn}.match.txt").write_text(text, encoding="utf8")
                    row["file_after_patch"] = "object matches" if pm.object_ok(m, fn) else "object verification failed"
                    touched_h = [p for p in pm.patch_paths(patch) if p.endswith(".h")]
                    if touched_h and row["file_after_patch"] == "object matches":
                        inc = subprocess.run([py, "tools/includers_check.py", *touched_h], cwd=ROOT, capture_output=True, text=True)
                        row["file_after_patch"] += "; includers ok" if inc.returncode == 0 else "; INCLUDERS FAIL"
                finally:
                    git("apply", "-R", str(patch)).check_returncode()
                if a.merge and row["file_after_patch"] in ("object matches", "object matches; includers ok"):
                    row["file_after_patch"] += "; " + pm.merge(main_dir, patch, name, fn, row["moves"])
        record(row)
        verdict = row.get("file_after_patch", "")
        permuter_runs.log(main_dir, "Triborg", name, fn, version=VERSION, start=res["start"], end=res["score"],
                          compiles=res["compiles"], seconds=round(res["seconds"]), exact=int(res["score"] == 0),
                          verdict=("merged" if verdict.endswith("; merged") else
                                   "object verification failed" if "verification failed" in verdict else
                                   verdict if res["score"] == 0 else ""),
                          note=f"{minutes} min, stale {stale}")
        print(f"  {row}", flush=True)
        return res


if __name__ == "__main__":
    main()
