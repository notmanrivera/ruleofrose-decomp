#!/usr/bin/env python3
"""Replay matches from history to measure a permuter (Triborg, Cyrax or
Smoke on the same starts and budget), with no game data.

    tools/.venv/Scripts/python.exe tools/shape_perm_bench.py list > pairs.tsv
    tools/.venv/Scripts/python.exe tools/shape_perm_bench.py prepare pairs.tsv --out build/sp_bench
    tools/.venv/Scripts/python.exe tools/shape_perm_bench.py run build/sp_bench --policy shape --budget 600

A pair is a commit '<file>: <function>' whose parent had the function as a
NON_MATCHING attempt and which matched it. Every matched function compiles
to the game's bytes, so the commit's own build of the function is the
target, and the parent's attempt (spliced in place of its INCLUDE_ASM,
built as the build does) is where the search starts: the search can only
use the parent's tree, so it has to find the commit's fix itself (in the
function, its declarations or the headers). Nothing of the game is read.
"""
import argparse
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import shape_perm as sp  # noqa: E402

ROOT = sp.ROOT
SUB = re.compile(r"^([0-9a-f]{40}) ((?:[a-z0-9_]+/)?[A-Za-z0-9_]+): (?:match )?([A-Za-z_][A-Za-z0-9_]*)$")


def git(*a, repo=ROOT):
    return subprocess.run(["git", "-C", str(repo), *a], capture_output=True, text=True, errors="replace").stdout


def list_pairs(repo):
    for ln in git("log", "--format=%H %s", "--no-merges", repo=repo).splitlines():
        m = SUB.match(ln)
        if not m:
            continue
        c, name, fn = m.groups()
        before = git("show", f"{c}^:src/{name}.cpp", repo=repo)
        if not before or not sp.nm_block(before, name, fn):
            continue
        after = git("show", f"{c}:src/{name}.cpp", repo=repo)
        if not after or sp.include_line(name, fn) in after:
            continue
        stat = git("diff", "--numstat", f"{c}^", c, "--", "src", "include", repo=repo)
        other = [l.split("\t")[2] for l in stat.splitlines()
                 if l.strip() and l.split("\t")[2] != f"src/{name}.cpp" and l.endswith((".cpp", ".h"))]
        yield c[:10], name, fn, ",".join(other)


def export(repo, rev, dest):
    dest.mkdir(parents=True, exist_ok=True)
    tar = subprocess.run(["git", "-C", str(repo), "archive", rev, "src", "include"], capture_output=True, check=True).stdout
    subprocess.run(["tar", "x", "-C", dest.as_posix()], input=tar, check=True)


def prepare(repo, row, out):
    c, name, fn = row[:3]
    d = out / c
    if (d / "pair.json").exists():
        return json.loads((d / "pair.json").read_text())
    if d.exists():
        shutil.rmtree(d)
    export(repo, f"{c}^", d / "before")
    export(repo, c, d / "after")
    info = {"commit": c, "name": name, "fn": fn, "other": row[3] if len(row) > 3 else ""}
    main = f"src/{name}.cpp"
    btext = (d / "before" / main).read_text(encoding="utf8", errors="replace")
    start = sp.splice_attempt(btext, name, fn)
    atext = (d / "after" / main).read_text(encoding="utf8", errors="replace")
    info["start_ok"] = start is not None
    if start is None:
        info["why"] = "attempt not found"
    else:
        (d / "start.cpp").write_text(start, encoding="utf8", newline="\n")
        comp_a = sp.LocalCompiler(d / "after", 1)
        try:
            s, err = comp_a.compile(name, {})
        finally:
            comp_a.close()
        tgt = sp.normalize(s, fn)[0] if s else None
        if tgt is None:
            info["why"] = "after does not compile or lacks fn" + (f": {err[-300:]}" if not s else "")
        else:
            (d / "target.json").write_text(json.dumps(tgt))
            comp_b = sp.LocalCompiler(d / "before", 1)
            try:
                s2, err2 = comp_b.compile(name, {main: start.replace(sp.BEGIN, "").replace(sp.END, "")})
            finally:
                comp_b.close()
            ours = sp.normalize(s2, fn)[0] if s2 else None
            if ours is None:
                info["why"] = "start does not compile" + (f": {err2[-300:]}" if not s2 else "")
            else:
                info["start_score"] = sp.score_of(tgt, ours)
                info["target_len"] = len(tgt)
    (d / "pair.json").write_text(json.dumps(info, indent=1))
    return info


def setup(d, jobs):
    """(ctx, target, start state, compilers) for one prepared pair."""
    info = json.loads((d / "pair.json").read_text())
    name, fn = info["name"], info["fn"]
    comp_a = sp.LocalCompiler(d / "after", 1)
    try:
        s, _ = comp_a.compile(name, {})
    finally:
        comp_a.close()
    comp = sp.LocalCompiler(d / "before", jobs)
    target = sp.LocalTarget(comp, name, fn, s)
    main_rel = f"src/{name}.cpp"
    start = sp.State({main_rel: (d / "start.cpp").read_text(encoding="utf8")}, main_rel)
    ctx = sp.Ctx(comp, name, fn, start, sp.target_regs(target.raw))
    ctx.inlines = sp.header_inlines(comp, name)
    return info, ctx, target, start, comp


SMOKE_BIN = Path(os.environ.get("CPP_PERMUTER", ROOT / "build/cpp_permuter/cpp_permuter.bin"))


def fn_name(head):
    """The name cpp_permuter's -f wants from a definition's first line, as
    tools/cpp_perm.py takes it: Class::method or the free function."""
    h = re.sub(r"\b(?:asm|__asm__|__attribute__|throw)\s*\((?:[^()]|\([^()]*\))*\)", "", head)
    f = [n for n in re.findall(r"([A-Za-z_~][\w:~]*)\s*\(", h) if n not in ("if", "while", "for", "switch")]
    return f[0] if f else None


def run_smoke(d, info, ctx, target, start, comp, budget, jobs, seed):
    """Smoke (cpp_permuter with tools/cpp_perm.py's pass weights) on the
    same start, budget and target; its best output is scored like the
    others. Unlike tools/cpp_perm.py, it compiles from src/ (cd, relative
    path) so __FILE__ is the build's."""
    import cpp_perm
    name, fn = info["name"], info["fn"]
    rel = f"src/{name}.cpp"
    t0 = time.time()
    tmp = Path(tempfile.mkdtemp(prefix="smoke."))
    try:
        for sub in ("src", "include"):
            shutil.copytree(d / "before" / sub, tmp / "tree" / sub, symlinks=True)
        text = sp.render(ctx, start)[rel]
        (tmp / "tree" / rel).write_text(text, encoding="utf8")
        (tmp / "out").mkdir()
        cc = tmp / "cc.sh"
        cc.write_text("#!/bin/sh\nobj=$(realpath -m \"$2\")\ncd \"$1/src\" && exec ee-cc "
                      f"{sp.COMPILER} {sp.CFLAGS} -Wa,-I.. -c {name}.cpp -o \"$obj\"\n")
        for sub in ("src", "include"):
            shutil.copytree(d / "after" / sub, tmp / "after" / sub, symlinks=True)
        # no game asm here: every INCLUDE_ASM the assembler asks for is an
        # empty file (only the permuted function is scored)
        for tree in ("after", "tree"):
            for _ in range(5):
                r = subprocess.run(f"cd {shlex.quote(str(tmp / tree / 'src'))} && ee-cc {sp.COMPILER} {sp.CFLAGS} -Wa,-I.. "
                                   f"-c {name}.cpp -o {tmp / (tree + '.o')}", shell=True, capture_output=True, text=True)
                missing = re.findall(r"Can't open (\S+\.s) for reading", r.stderr)
                if not r.returncode or not missing:
                    break
                for m in missing:
                    (tmp / tree / m).parent.mkdir(parents=True, exist_ok=True)
                    (tmp / tree / m).write_text("")
            if r.returncode:
                raise SystemExit(f"{tree} does not compile: {r.stderr[-300:]}")
        shutil.copy(tmp / "after.o", tmp / "target.o")
        head = start.fn_lines()[0]
        fname = fn_name(head)
        score_cmd = f"{sys.executable} {ROOT / 'tools/cpp_perm_score.py'} {{obj}} {tmp / 'target.o'} {fn}"
        weights = [x for k, v in cpp_perm.WEIGHTS.items() for x in ("--weight", f"{k}={v}")]
        cmd = [str(SMOKE_BIN), "-s", str(tmp / "tree" / rel), "-f", fname, "--mirror-root", str(tmp / "tree"),
               "-c", f"sh {cc} {{root}} {{obj}}", "--score-cmd", score_cmd, "-j", str(jobs), "--keep-ties",
               "-n", str(budget), "--seed", str(seed), *weights]
        r = subprocess.run(cmd, cwd=tmp / "out", capture_output=True, text=True, timeout=3600)
        log = r.stdout + r.stderr
        best, best_src = None, None
        for o in (tmp / "out" / "permuter_out").glob("output-*"):
            src = o / "source.cpp"
            if not src.exists():
                continue
            res = target.evaluate({rel: src.read_text(encoding="utf8", errors="replace")})
            if res and (best is None or res.score < best):
                best, best_src = res.score, o.name
        base = target.evaluate({rel: text})
        start_score = base.score[0] if base else None
        end = best[0] if best is not None and best[0] < (start_score or 1 << 30) else start_score
        m = re.findall(r"(\d+) (?:compiles|candidates|iterations)", log)
        return {"score": end, "start": start_score, "compiles": int(m[-1]) if m else budget,
                "seconds": round(time.time() - t0, 1), "moves": [best_src] if best_src and end == 0 else [],
                "families": [], "trace": [], "fname": fname, "rc": r.returncode, "log": log[-600:]}
    finally:
        if not os.environ.get("SMOKE_KEEP"):
            shutil.rmtree(tmp, ignore_errors=True)


def run_one(d, policy, budget, jobs, seed):
    if policy == "smoke" and not shutil.which("ee-cc"):
        # The Linux-only Smoke binary and its compiler run in the image;
        # git history/export stays on the host (linked worktree gitdirs are
        # not available inside the image).
        import match
        command = ("import json,sys; from pathlib import Path; "
                   "sys.path.insert(0, '/work/tools'); import shape_perm_bench as b; "
                   "print(json.dumps(b.run_one(Path('/pair'), 'smoke', *map(int, sys.argv[1:]))))")
        r = subprocess.run([match.docker(), "run", "--rm", "--platform", "linux/amd64",
                            "-v", f"{match.volume_path(ROOT)}:/work:ro",
                            "-v", f"{match.volume_path(d.resolve())}:/pair:ro", "-w", "/work", "ror-build",
                            "python3", "-c", command, str(budget), str(jobs), str(seed)],
                           capture_output=True, text=True, check=True)
        return json.loads(r.stdout.splitlines()[-1])
    info, ctx, target, start, comp = setup(d, jobs)
    try:
        if policy == "smoke":
            r = run_smoke(d, info, ctx, target, start, comp, budget, jobs, seed)
        elif policy == "cyrax":
            r = sp.CyraxSearch(ctx, target, budget=budget, jobs=jobs, seed=seed).run(start)
        elif policy == "anneal":
            env = os.environ.get("ROR_ANNEAL_TEMP", "1.0,0.05")
            r = sp.AnnealSearch(ctx, target, budget=budget, jobs=jobs, seed=seed,
                                temp=tuple(float(x) for x in env.split(","))).run(start)
            st = r.pop("state")
            if r["score"] == 0:
                r["patch"] = sp.patch_text(ctx, start, st)
        else:
            opts = {"shape": {}, "noguide": {"guide": False}, "nolocal": {"locality": False},
                    "nodecl": {"decls": False}}[policy]
            opts = dict(opts)
            if os.environ.get("ROR_ONLY_MOVES"):
                opts["only_moves"] = {x for x in os.environ["ROR_ONLY_MOVES"].split(",") if x}
            if os.environ.get("ROR_DISABLE_MOVES"):
                opts["disable_moves"] = {x for x in os.environ["ROR_DISABLE_MOVES"].split(",") if x}
            if os.environ.get("ROR_NO_STAGED"):
                opts["staged"] = False
            r = sp.Search(ctx, target, budget=budget, jobs=jobs, **opts).run(start)
            st = r.pop("state")
            if r["score"] == 0:
                r["patch"] = sp.patch_text(ctx, start, st)
    finally:
        comp.close()
    r.update(commit=info["commit"], name=info["name"], fn=info["fn"], policy=policy, other=info.get("other", ""))
    r["trace"] = [list(t[:3]) + [list(t[3])] for t in r["trace"]]
    return r


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("list")
    p = sub.add_parser("prepare")
    p.add_argument("pairs")
    p.add_argument("--out", default=str(ROOT / "build/sp_bench"))
    p = sub.add_parser("run")
    p.add_argument("bench")
    p.add_argument("--policy", action="append", choices=["shape", "cyrax", "smoke", "noguide", "nolocal", "nodecl", "anneal"])
    p.add_argument("--budget", type=int, default=400)
    p.add_argument("--jobs", type=int, default=4)
    p.add_argument("--seed", type=int, default=0)
    p.add_argument("--max-start", type=int, default=12, help="pairs whose start is at most this many edits off")
    p.add_argument("--only", help="commits, comma-separated")
    p.add_argument("--out", required=True, help="results, one JSON line per pair and policy (appended)")
    a = ap.parse_args()
    if a.cmd == "list":
        for row in list_pairs(ROOT):
            print("\t".join(row))
    elif a.cmd == "prepare":
        out = Path(a.out)
        for ln in Path(a.pairs).read_text().splitlines():
            row = ln.split("\t")
            t0 = time.time()
            info = prepare(ROOT, row, out)
            print(f"{row[0]} {row[1]} {row[2]}: {info.get('start_score', info.get('why'))} ({time.time() - t0:.1f}s)",
                  flush=True)
    elif a.cmd == "run":
        out = Path(a.out)
        done = set()
        if out.exists():
            for ln in out.read_text().splitlines():
                r = json.loads(ln)
                done.add((r["commit"], r["policy"]))
        only = set(a.only.split(",")) if a.only else None
        for d in sorted(Path(a.bench).iterdir()):
            pj = d / "pair.json"
            if not pj.exists():
                continue
            info = json.loads(pj.read_text())
            sc = info.get("start_score")
            if not sc or not (0 < sc[0] <= a.max_start) or (only and info["commit"] not in only):
                continue
            for pol in a.policy or ["shape", "cyrax"]:
                if (info["commit"], pol) in done:
                    continue
                r = run_one(d, pol, a.budget, a.jobs, a.seed)
                with out.open("a") as f:
                    f.write(json.dumps(r) + "\n")
                print(f"{info['commit']} {info['fn']:32} {pol:8} {r['start']:3} -> {r['score']:3}  "
                      f"{r['compiles']:4} compiles {r['seconds']:6.1f}s  {' + '.join(r['moves'])[:90]}", flush=True)


if __name__ == "__main__":
    main()
