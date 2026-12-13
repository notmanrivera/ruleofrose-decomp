#!/usr/bin/env python3
"""Check a change the way a merge does, in one command: every .cpp the
change touches, and every .cpp that includes (directly or through other
headers) a header it touches, must still match; host_check must not get
worse. A full build is not run (the coordinator's merge does one).

    tools/.venv/Scripts/python.exe tools/verify_change.py            # changes since pr-merge, committed or not
    tools/.venv/Scripts/python.exe tools/verify_change.py --base HEAD   # only what is not committed yet
    tools/.venv/Scripts/python.exe tools/verify_change.py src/unk/Eff0.h src/unk/EffFire1.cpp

Prints one line per file and a last line "OK: N files match, host check
not worse" or "FAILED: ...", and exits 0 or 1.
"""
import argparse
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

os.environ.setdefault("ROR_QUIET_HI16", "1")
ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src"
sys.path.insert(0, str(ROOT / "tools"))


def git(*args):
    r = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
    return r.stdout.splitlines() if r.returncode == 0 else []


def changed(base):
    """src/ and include/ paths changed on this branch since it left base
    (committed or not: base...HEAD, so what base gained meanwhile does not
    count) and untracked ones. include/ matters as much as src/: ror.h,
    target.h and sdk/*.h reach almost every file."""
    dirs = ("src", "include")
    out = set(git("diff", "--name-only", f"{base}...HEAD", "--", *dirs)) if base != "HEAD" else set()
    out |= set(git("diff", "--name-only", "--", *dirs))
    out |= set(git("ls-files", "--others", "--exclude-standard", "--", *dirs))
    return {p for p in out if p.endswith((".cpp", ".h")) and (ROOT / p).exists()}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("paths", nargs="*", help="files to check as changed (default: from git)")
    ap.add_argument("--base", default="pr-merge", help="compare with this commit (default pr-merge)")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    import match
    import host_check
    import includers_check
    paths = {Path(p).as_posix() for p in a.paths} if a.paths else changed(a.base)
    paths = {p if p.endswith(".cpp") and p.startswith("src/") else
             includers_check.repo_path(p) if p.endswith(".h") else "src/" + p for p in paths}
    if not paths:
        print("OK: nothing changed under src/ or include/")
        return
    users = includers_check.includers(sorted(p for p in paths if p.endswith(".h")))
    names = sorted({p[4:-4] for p in paths if p.endswith(".cpp")} | set(users))
    if not names:
        print(f"OK: {', '.join(sorted(paths))}: no .cpp includes them")
        return
    print(f"{len(paths)} changed: {', '.join(sorted(paths))}")
    print(f"{len(names)} files to check" + (f" ({len(names) - len([p for p in paths if p.endswith('.cpp')])} through headers)"
                                            if any(p.endswith('.h') for p in paths) else ""))
    if not match.server_up():
        match.server("start")

    def one(name, sync=False):
        # the server's copy of headers and asm is brought up to date once,
        # by the first compile alone: several syncing at once race
        try:
            ok, rep = match.compare(name, sync=sync)
            return name, ok, rep[-1] if rep else "", [l for l in rep if "differ" in l or "size" in l][:4]
        except match.CompileError as e:
            err = next((l for l in str(e).splitlines() if re.search(r":\d+: (?!warning)", l)), str(e)[-200:])
            return name, False, "does not compile: " + err.strip()[:200], []

    bad = []
    first = one(names[0], sync=True)
    with ThreadPoolExecutor(a.jobs) as pool:
        for name, ok, last, why in [first] + list(pool.map(one, names[1:])):
            print(f"  {'ok ' if ok else 'BAD'} {name}: {last}")
            if not ok:
                bad.append(name)
                for w in why:
                    print(f"        {w.strip()}")
    worse = []
    try:
        res = host_check.check(names)
        base = host_check.load_baseline()
        for f, r in res.items():
            b = base.get(f, {t: 0 for t in host_check.COMPILERS})
            if host_check.worse(r, b):
                worse.append(f)
                print(f"  WORSE host check {f}: " + "; ".join(r[t][0] for t in host_check.COMPILERS if r[t])[:200])
    except SystemExit as e:
        print(f"  host check could not run: {e}")
        worse.append("(host check)")
    import rules_check
    base_rc = rules_check.load_baseline()
    for f in names:
        w = rules_check.worse(f, base_rc)
        if w:
            worse.append(f + " (rules)")
            print(f"  WORSE rules check {f}: {w}")
    # a changed definition or header prototype can make another file's declaration disagree
    for f in rules_check.neighbours(names, sorted(p for p in paths if p.endswith(".h"))):
        w = rules_check.worse(f, base_rc)
        if w:
            worse.append(f + " (rules, through the changed files)")
            print(f"  WORSE rules check {f} (through the changed files): {w}")
    if bad or worse:
        print(f"FAILED: {len(bad)} not matching ({', '.join(bad)})" + (f"; host/rules check worse: {', '.join(worse)}" if worse else ""))
        sys.exit(1)
    print(f"OK: {len(names)} files match, host and rules checks not worse (the coordinator runs the full build at merge)")


if __name__ == "__main__":
    main()
