#!/usr/bin/env python3
"""Put the current figures into README.md, before a push.

    tools/.venv/Scripts/python.exe tools/docs_sync.py          # rewrite the rows
    tools/.venv/Scripts/python.exe tools/docs_sync.py --check  # exit 1 if they are stale

The "| Decompiled |" row (bytes, %, files, host-check-clean files) from
tools/progress.py and config/host_check.tsv, and the "| Readability debt |"
row from tools/rules_check.py. README once said 23.68 % for days after
27.97 % was reached, and 45.10 % at 47.15 %.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PY = sys.executable


def run(*args):
    return subprocess.run([PY, *args], cwd=ROOT, capture_output=True, text=True, encoding="utf-8").stdout


def main():
    prog = next(ln for ln in run("tools/progress.py").splitlines() if ln.startswith("game"))
    m = re.search(r"(\d+) / (\d+)\s+([\d,]+) / ([\d,]+)\s+([\d.]+)%", prog)
    files, total_files, done, total, pct = m.groups()
    rows = [ln.split("\t") for ln in (ROOT / "config/host_check.tsv").read_text().splitlines()
            if ln and not ln.startswith("#")]
    clean = sum(1 for r in rows if len(r) >= 3 and r[1] == "0" and r[2] == "0")
    rc = run("tools/rules_check.py").strip().splitlines()[-1]
    r = re.search(r"(\d+) raw offsets, (\d+) bad declarations, (\d+) permuter leftovers", rc)
    offsets, aliases, leftovers = (f"{int(x):,}" for x in r.groups())
    readme = ROOT / "README.md"
    text = readme.read_text(encoding="utf-8")
    new = re.sub(r"^\| Decompiled \| [\d,]+ of [\d,]+ bytes of game code \([\d.]+%\), byte for byte, in \d+ of \d+ game files",
                 f"| Decompiled | {done} of {total} bytes of game code ({pct}%), byte for byte, in {files} of {total_files} game files",
                 text, count=1, flags=re.M)
    new = re.sub(r"(the rest of their functions still asm\); )\d+( of them also pass)", rf"\g<1>{clean}\2", new, count=1)
    new = re.sub(r"matched code still has [\d,]+ raw-offset field accesses, [\d,]+ bad declarations"
                 r" and [\d,]+ permuter leftovers",
                 f"matched code still has {offsets} raw-offset field accesses, {aliases} bad declarations"
                 f" and {leftovers} permuter leftovers", new, count=1)
    if new == text:
        print(f"README up to date ({pct} %)")
        return 0
    if "--check" in sys.argv:
        print(f"README is stale: {pct} % now")
        return 1
    readme.write_text(new, encoding="utf-8", newline="\n")
    print(f"README: {pct} %, {clean} host-check-clean files, debt {offsets} / {aliases} / {leftovers}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
