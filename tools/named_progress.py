#!/usr/bin/env python3
"""A second progress figure: how much matched game code is readable by name.

    tools/.venv/bin/python tools/named_progress.py            # from report.json
    tools/.venv/bin/python tools/named_progress.py --files    # and per file

report.json (tools/objdiff_report.sh) says which functions match; their
names say whether anyone knows what they are. Three kinds: placeholders
(func_XXXXXXXX, FUN_XXXXXXXX), vtable-slot placeholders (vfunc_NN, see
CLAUDE.md "provenance") and real names (mangled or not; original, donor or
inferred). Game code only (not mw/, the SDK or the RX library), by bytes
and by count, so it reads next to the 54 % of tools/progress.py.
"""
import argparse
import json
import re
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PLACEHOLDER = re.compile(r"^(?:func|FUN)_[0-9A-Fa-f]{8}$")


def kind(name):
    return "func_" if PLACEHOLDER.match(name) else "vfunc" if "vfunc_" in name else "named"


def game(unit):
    """Game units are the src/ .cpp files outside mw/ (objdiff unit names are their paths)."""
    parts = unit.split("/")
    return (ROOT / "src" / ("/".join(parts[-2:]) + ".cpp")).exists() and parts[-2] != "mw"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--files", action="store_true")
    a = ap.parse_args()
    rep = json.loads((ROOT / "report.json").read_text())
    n, b, per = Counter(), Counter(), defaultdict(Counter)
    for u in rep["units"]:
        if not game(u["name"]):
            continue
        for f in u.get("functions", []):
            if f.get("fuzzy_match_percent", 0) != 100:
                continue
            k, size = kind(f["name"]), int(f["size"])
            n[k] += 1
            b[k] += size
            per[u["name"]][k] += size
    tb, tn = sum(b.values()), sum(n.values())
    for k in ("named", "vfunc", "func_"):
        print(f"{k:6} {n[k]:5} functions {100 * n[k] / tn:5.1f} %  {b[k]:8,} bytes {100 * b[k] / tb:5.1f} %")
    print(f"matched game code: {tn} functions, {tb:,} bytes; with a real name: {100 * b['named'] / tb:.2f} % of its bytes")
    if a.files:
        for u, c in sorted(per.items(), key=lambda x: x[1]["named"] / max(1, sum(x[1].values()))):
            print(f"  {u}: {100 * c['named'] / max(1, sum(c.values())):5.1f} % named of {sum(c.values()):,} bytes")


if __name__ == "__main__":
    main()
