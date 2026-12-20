#!/usr/bin/env python3
"""Run tools/cpp_perm.py (cpp_permuter) over the NON_MATCHING attempts,
closest first, and merge what it matches. Runs in the main checkout:
the search compiles in the container's /tmp; src/ is written only to
apply a match, under build/workers/merge.lock, with a full build.

    tools/.venv/Scripts/python.exe tools/cpp_perm_queue.py --minutes 10 --max-off 40 \\
        --skip build/workers/codex-owns.txt --avoid unk/001B64C4,unk/00166AD0

A score of 0 is applied (the function's NON_MATCHING block replaced by the
permuted text), checked with match.py (whole object), then the full build
must give build/ok; otherwise everything is put back. Functions already
tried (build/cpp_perm/<function>/permuter_out exists) are skipped unless
--retry. Log: build/workers/cpp-perm.log.
"""
import argparse
import difflib
import os
import re
import subprocess
import sys
import time
from pathlib import Path

os.environ.setdefault("ROR_QUIET_HI16", "1")
ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match  # noqa: E402
import regalloc_triage  # noqa: E402
import permuter_runs  # noqa: E402
import permuter_merge as pm  # noqa: E402

LOG = ROOT / "build" / "workers" / "cpp-perm.log"


def log(msg):
    line = f"{time.strftime('%H:%M')} {msg}"
    print(line, flush=True)
    if not os.environ.get("ROR_PERMUTERS_MANAGED"):
        LOG.parent.mkdir(parents=True, exist_ok=True)
        with open(LOG, "a", encoding="utf8") as f:
            f.write(line + "\n")


def raw_offsets(name, fn):
    """True when the function's NON_MATCHING attempt still reads fields by
    offset (M2C_FIELD or a (char *) cast plus a constant)."""
    try:
        text = (ROOT / "src" / f"{name}.cpp").read_text(encoding="utf8")
    except OSError:
        return False
    blocks = [b for b in re.findall(r"#ifdef NON_MATCHING\n(.*?)#else", text, re.S) if fn in b]
    body = blocks[0] if blocks else ""
    return "M2C_FIELD" in body or bool(re.search(r"\(char \*\)\s*\w+\s*\+\s*0x", body))


def candidates(a):
    skip = set()
    for p in a.skip:
        try:
            skip |= set(re.findall(r"func_[0-9A-F]{8}|\w+__\w+", Path(p).read_text(encoding="utf8")))
        except OSError:
            pass
    avoid = [x for x in a.avoid.split(",") if x]
    out = []
    for l in (ROOT / "build" / "regalloc_triage.tsv").read_text(encoding="utf8").splitlines()[1:]:
        w = l.split("\t")
        if len(w) < 4 or w[2] in ("broken", "fn_match"):
            continue
        name, fn = w[0], w[1]
        e = re.search(r"(\d+) edits", w[3])
        if not e or int(e.group(1)) > a.max_off or fn in skip or any(name.startswith(x) for x in avoid):
            continue
        # Permute only register/schedule plateaus: an attempt of another size
        # or calling/loading the wrong things needs source work first (types,
        # inlines, control flow), which no permutation finds.
        if not a.loose and ("(size 0x" in w[3] or "reloc" in w[3]):
            continue
        # Which kinds Smoke closes (R28, notes/research/R28-smoke-yield.md):
        # every hit was an "order" or an "other" source-shape near miss.
        # "regs" never moved (0 of 7: regalloc.py / PS2_REG work instead),
        # "other" at 3 edits or fewer never moved (0 of 6), and code still
        # written with raw offsets is refused by rules_check.py anyway.
        edits = int(e.group(1))
        if not a.loose and (w[2] == "regs" or (w[2] == "order" and edits > 30)
                            or (w[2] == "other" and not 5 <= edits <= 30)):
            continue
        if not a.loose and raw_offsets(name, fn):
            continue
        if not a.retry and outputs(fn):
            continue
        if a.oracle_same and (name, fn) not in oracle_same():
            continue
        out.append((int(e.group(1)), name, fn))
    return sorted(out)


def oracle_same():
    """(file, function) pairs tools/oracle.py found to behave like the game's
    code (build/oracle.tsv 'same'): logic right, only codegen left."""
    try:
        rows = (ROOT / "build" / "oracle.tsv").read_text(encoding="utf8").splitlines()
    except OSError:
        return set()
    return {tuple(r.split("\t")[:2]) for r in rows if r.split("\t")[2:3] == ["same"]}


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)


def outputs(fn, pattern="output-*-*"):
    return sorted(p for p in (ROOT / "build/cpp_perm" / fn / "permuter_out").glob(pattern)
                  if (p / "source.cpp").is_file() and p.name.split("-")[1].isdigit())


LAST_VERDICT = {}


def apply_match(name, fn, outs=None):
    """Apply a matching output (score 0, or outs: outputs match.py already
    found to match although cpp_permuter scored them 1-3)."""
    outs = outs or outputs(fn, "output-0-*")
    if not outs:
        return False
    src = ROOT / "src" / f"{name}.cpp"
    text = src.read_text(encoding="utf8")
    m = next((m for m in regalloc_triage.NM.finditer(text) if m.group(2) == fn), None)
    if not m:
        log(f"  {fn}: its NON_MATCHING block is gone (matched meanwhile?)")
        return False
    pre, suf = text[:m.start()], text[m.end():]
    rel = f"src/{name}.cpp"
    for out in outs:
        cand = (out / "source.cpp").read_text(encoding="utf8")
        if cand == text or not (cand.startswith(pre) and cand.endswith(suf)):
            log(f"  {fn}: {out.name} is unchanged or was made from an older file, skipped")
            continue
        patch = out / "winner.patch"
        patch.write_text("".join(difflib.unified_diff(text.splitlines(True), cand.splitlines(True),
                                                      f"a/{rel}", f"b/{rel}")), encoding="utf8", newline="\n")
        result = pm.merge(ROOT, patch, name, fn, out.name, "Smoke (tools/cpp_perm.py)")
        LAST_VERDICT[fn] = result
        if result == "merged":
            log(f"  {fn}: MATCH merged ({git('log', '--oneline', '-1').stdout.strip()})")
            return True
        log(f"  {fn}: {out.name}: {result}")
    return False


LEADS = ROOT / "build" / "cpp_perm" / "leads.tsv"


def measure_near(name, fn, edits_now):
    """cpp_permuter's score is not match.py's edit count (it compares only the
    function's .text words, relocations without addends, no .rodata). Measure
    its closest outputs (score 1-3) with match.py; one that is really closer
    than the attempt in src/ becomes a lead in build/cpp_perm/leads.tsv
    (function, file, edits now -> edits, output dir) for a worker to start
    from. Nothing in src/ changes."""
    outs = sorted(outputs(fn, "output-[123]-*"),
                  key=lambda p: int(p.name.split("-")[1]))[:12]
    best = None
    for out in outs:
        try:
            ok, rep = match.compare(name, source=str(out / "source.cpp"))
        except Exception as e:             # a candidate that does not compile
            continue
        if ok:
            log(f"  {fn}: {out.name} (score {out.name.split('-')[1]}) is a candidate for real-source verification")
            return out, 0
        line = next((ln for ln in rep if fn in ln), "")
        m = re.search(r"(\d+) edits", line)
        e = int(m.group(1)) if m else (0 if line.rstrip().endswith("MATCH") else None)
        if e is not None and (best is None or e < best[1]):
            best = (out, e)
    if best:
        log(f"  {fn}: closest output {best[0].name} measures {best[1]} edits by match.py (attempt: {edits_now})")
        if best[1] < edits_now:
            new = not LEADS.exists()
            with open(LEADS, "a", encoding="utf8") as f:
                if new:
                    f.write("time\tfile\tfunction\tedits_attempt\tedits_lead\toutput\n")
                f.write(f"{time.strftime('%F %H:%M')}\t{name}\t{fn}\t{edits_now}\t{best[1]}\t"
                        f"{best[0].relative_to(ROOT).as_posix()}\n")
    return best


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--minutes", type=float, default=3,
                    help="per function (R28: every hit came within 2.5 minutes)")
    ap.add_argument("--jobs", type=int, default=5)
    ap.add_argument("--max-off", type=int, default=40, help="skip attempts further than this many edits")
    ap.add_argument("--skip", action="append", default=[], help="file listing functions others own")
    ap.add_argument("--avoid", default="", help="comma list of file prefixes to leave alone")
    ap.add_argument("--retry", action="store_true", help="also functions already tried")
    ap.add_argument("--loose", action="store_true",
                    help="also attempts of another size or with wrong relocations, register-only ones, "
                         "'other' ones under 5 or over 30 edits, and raw-offset code (default: R28's filter)")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--oracle-same", action="store_true",
                    help="only attempts tools/oracle.py says behave like the game (build/oracle.tsv)")
    a = ap.parse_args()
    if not match.server_up():
        match.server("start")
    todo = candidates(a)
    if a.limit:
        todo = todo[:a.limit]
    log(f"== cpp_permuter queue: {len(todo)} functions, {a.minutes} min each")
    found = 0
    for i, (e, name, fn) in enumerate(todo, 1):
        if os.environ.get("ROR_PERMUTERS_MANAGED") and (LOG.parent / "PERMUTERS_OFF").exists():
            break
        text = (ROOT / "src" / f"{name}.cpp").read_text(encoding="utf8")
        if not any(m.group(2) == fn for m in regalloc_triage.NM.finditer(text)):
            continue
        log(f"[{i}/{len(todo)}] {name} {fn} ({e} edits)")
        t0 = time.time()
        r = subprocess.run([sys.executable, str(ROOT / "tools/cpp_perm.py"), name, fn, "--minutes", str(a.minutes),
                            "--jobs", str(a.jobs)], cwd=ROOT, capture_output=True, text=True)
        out = r.stdout + r.stderr
        base = re.search(r"^base: score (\d+)", out, re.M)
        best = sorted(int(p.name.split("-")[1]) for p in outputs(fn))
        err = re.search(r"^error: .*", out, re.M)
        log(f"  base {base.group(1) if base else '?'}, best {best[0] if best else 'none'}" + (f"; {err.group(0)[:100]}" if err else ""))
        near = None
        if best and best[0] == 0 and apply_match(name, fn):
            found += 1
        elif best and best[0] <= 3:
            near = measure_near(name, fn, e)
            # match.py's verdict wins over cpp_permuter's score (which ignores
            # relocation addends and .rodata): a full MATCH is applied too
            if near and near[1] == 0 and apply_match(name, fn, [near[0]]):
                found += 1
        # A score-0 output the real source refutes is a false positive.
        permuter_runs.log(ROOT, "Smoke", name, fn, start=e, end=(near[1] if near else best[0] if best else ""),
                          seconds=round(time.time() - t0), exact=int(bool(best) and best[0] == 0),
                          verdict=LAST_VERDICT.pop(fn, "") if best and best[0] == 0 or near and near[1] == 0 else "",
                          note=f"{a.minutes} min")
    log(f"== queue done: {found} merged")


if __name__ == "__main__":
    main()
