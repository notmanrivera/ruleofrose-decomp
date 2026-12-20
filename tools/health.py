#!/usr/bin/env python3
"""Health of the tools per file: catches a tool that silently stopped working.

    tools/.venv/Scripts/python.exe tools/health.py            # report (cached data only, seconds)
    tools/.venv/Scripts/python.exe tools/health.py --refresh  # regenerate m2c drafts first (minutes)
    tools/.venv/Scripts/python.exe tools/health.py --json     # build/workers/health.json only

On 2026-12-01 three tools had been broken for days without anyone seeing it:
m2c gave no draft for any mw/i3d function (one VU0 instruction failed the
whole file), ee-gcc 2.96's assembler refused every 3.2 short loop, and the
class converter made every class with an aligned member opaque. Each shows
as a number that drops to zero, so this prints those numbers per started
file and flags the bad ones:

- m2c: functions still in asm with a draft (build/auto/m2c/<file>.sig.c);
- typed context: tools/m2c_ctx.py's context valid (build/auto/ctx);
- auto_m2c: of its candidates in the last run, the share that compiled
  (build/auto/log.jsonl; "compile" means the candidate did not build);
- Sektor: near misses tools/perm_official.py could prepare
  (build/research/R35/prepare.tsv, the last sweep);
- assembler: assembler errors in auto_m2c's last run for the file.

Flags: no draft for a file with functions left; a typed context m2c rejects;
auto_m2c candidates failing to build more than half the time; no Sektor
preparation in a file with three or more near misses; any assembler error.
The panel (tools/orca/status.py) shows the flags; tick.py's nightly pass runs
--refresh.
"""
import argparse
import collections
import json
import re
import time
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import auto_m2c as auto  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build/workers/health.json"
INC = re.compile(r'^INCLUDE_ASM\("asm/nonmatchings/([^"]+)",\s*(\w+)\);', re.M)


def started():
    out = {}
    for cpp in sorted((ROOT / "src").rglob("*.cpp")):
        name = cpp.relative_to(ROOT / "src").with_suffix("").as_posix()
        fns = [fn for f, fn in INC.findall(cpp.read_text(encoding="utf8", errors="replace")) if f == name]
        out[name] = fns
    return out


def impossible():
    s = set()
    p = ROOT / "config/impossible.tsv"
    if p.exists():
        for ln in p.read_text(encoding="utf8").splitlines():
            q = ln.split("\t")
            if len(q) >= 3 and q[2] in ("vu0", "system"):
                s.add((q[0], q[1]))
    return s


STALE_DAYS = 7


def last_auto_runs():
    """{file: Counter(status)} from each file's last auto_m2c run, and
    {file: assembler error count}."""
    log = ROOT / "build/auto/log.jsonl"
    rows = collections.defaultdict(list)
    # Old runs describe code that changed since: a warning from them sends
    # people after problems that may be gone (2026-12-20: 3-week-old rows).
    if log.exists() and time.time() - log.stat().st_mtime < STALE_DAYS * 86400:
        for ln in log.read_text(encoding="utf8", errors="replace").splitlines():
            try:
                r = json.loads(ln)
            except ValueError:
                continue
            rows[r.get("file")].append(r)
    stats, asm_errors = {}, {}
    for f, rs in rows.items():
        tail = rs[-400:]          # about the last run
        stats[f] = collections.Counter(r.get("status") for r in tail)
        asm_errors[f] = sum(1 for r in tail if "Error:" in r.get("detail", "") and ".s:" in r.get("detail", ""))
    return stats, asm_errors


def sektor():
    """Sektor (decomp-permuter) is retired: its preparation failures are
    no longer worth a warning, unless run again recently."""
    p = ROOT / "build/research/R35/prepare.tsv"
    if not p.exists() or time.time() - p.stat().st_mtime > STALE_DAYS * 86400:
        return {}
    per = collections.defaultdict(lambda: [0, 0])
    if p.exists():
        for ln in p.read_text(encoding="utf8", errors="replace").splitlines():
            q = ln.split("\t")
            if len(q) >= 4:
                per[q[0]][1] += 1
                per[q[0]][0] += q[3] == "ok"
    return per


def check(refresh=False):
    files = started()
    never = impossible()
    autos, asm_err = last_auto_runs()
    sek = sektor()
    report = []
    for name, fns in files.items():
        todo = [f for f in fns if (name, f) not in never]
        if refresh and todo:
            try:
                auto.m2c(name, "sig", auto.EE_FLAGS, auto.CONTEXT if auto.CONTEXT.exists() else None)
            except Exception:
                pass
        drafts = None
        d = auto.WORK / "m2c" / f"{auto.flat(name)}.sig.c"
        if d.exists() and todo:
            text = d.read_text(encoding="utf8", errors="replace")
            have = {re.match(r"^.*?\b(\w+)\(", h).group(1) for h, _ in auto.FUNC_RE.findall(text)}
            drafts = sum(1 for f in todo if f in have)
        ctx = "ok" if (ROOT / "build/auto/ctx" / f"{auto.flat(name)}.c").exists() else \
            "rejected" if (ROOT / "build/auto/ctx" / f"{auto.flat(name)}.bad").exists() else None
        a = autos.get(name)
        tried = sum(a[k] for k in ("match", "differs", "compile", "object")) if a else 0
        built = (1 - a["compile"] / tried) if tried else None
        s = sek.get(name)
        flags = []
        if todo and drafts == 0:
            flags.append("m2c: no draft")
        if ctx == "rejected":
            flags.append("typed context rejected")
        if built is not None and tried >= 10 and built < 0.5:
            flags.append(f"auto_m2c: {100 * (1 - built):.0f}% of candidates do not build")
        if s and s[1] >= 3 and s[0] == 0:
            flags.append(f"Sektor: 0 of {s[1]} prepared")
        if asm_err.get(name):
            flags.append(f"assembler errors: {asm_err[name]}")
        report.append({"file": name, "todo": len(todo), "drafts": drafts, "typed_ctx": ctx,
                       "auto_built": None if built is None else round(built, 2), "auto_tried": tried,
                       "sektor": s, "flags": flags})
    return report


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--refresh", action="store_true")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()
    rep = check(a.refresh)
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(json.dumps(rep, indent=1), encoding="utf8")
    if a.json:
        return
    bad = [r for r in rep if r["flags"]]
    with_todo = [r for r in rep if r["todo"]]
    drafted = [r for r in with_todo if r["drafts"] is not None]
    print(f"{len(rep)} started files, {len(with_todo)} with functions left; "
          f"m2c drafts known for {len(drafted)}: "
          f"{sum(r['drafts'] for r in drafted)} of {sum(r['todo'] for r in drafted)} functions")
    print(f"{len(bad)} files flagged:")
    for r in sorted(bad, key=lambda r: -r["todo"]):
        print(f"  {r['file']:28} {r['todo']:4} left  " + "; ".join(r["flags"]))


if __name__ == "__main__":
    main()
