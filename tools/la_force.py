#!/usr/bin/env python3
"""Force ee-gcc 2.96 to refuse chosen reg+symbol addresses in one function,
to see whether a near miss is the "hoisted %hi" case.

ee-gcc 2.96 decides whether `sym+off($reg)` is a legal address by reading
8 bytes of a 4-byte pointer field (docs/EE_GCC_TECHNIQUES.md, "Host heap
addresses"). The image's compiler always accepts; the original compiler
nearly always did too, but a stale negative word could make it refuse one
address, and then the address is built with lui/addiu/addu instead of
folded into the load (often hoisted into an $sN). This tool reruns that
decision per function and per symbol, on the ee-gcc2.96-force compiler
that docker/eegcc296_heapfix.py installs (cc1plus run under gdb with
tools/la_force_gdb.py; slow, a few seconds per file).

  la_force.py list FILE FUNC [--nm]     the addresses FUNC asks about
  la_force.py try  FILE FUNC [--nm]     refuse each one in turn, and all of
                                        them, and print FUNC's match row
  la_force.py try  FILE FUNC KEY...     refuse just these keys together

A key is a symbol name, SYM+N for sym+offset, or const / label / high. A
result that turns FUNC's row into MATCH says the original compiler refused
that address there: say so in the source (a comment naming this tool) and
leave the function NON_MATCHING, since our compiler cannot reproduce it.
Diagnostic only: it never changes the build.
"""
import argparse
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

ROOT = match.ROOT
SPEC = ROOT / "build/la_force.txt"
LOG = ROOT / "build/la_force.txt.log"
COMPILER = "ee-gcc2.96-force"


def run(name, spec, nm):
    """(match ok, report lines, decision log lines) with SPEC holding spec."""
    SPEC.parent.mkdir(parents=True, exist_ok=True)
    SPEC.write_text(spec)
    LOG.unlink(missing_ok=True)
    try:
        ok, lines = match.compare(name, extra="-DNON_MATCHING" if nm else "", compiler=COMPILER)
    finally:
        SPEC.unlink(missing_ok=True)
    log = LOG.read_text().splitlines() if LOG.exists() else []
    LOG.unlink(missing_ok=True)
    return ok, lines, log


def row(lines, func):
    pat = re.compile(rf"^  0x[0-9A-F]+ {re.escape(func)}\s")
    return next((ln.strip() for ln in lines if pat.match(ln)), f"{func}: no row (not in this file?)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("list", "try"))
    ap.add_argument("name", help="file as in config/splits.tsv, e.g. unk/001693A4")
    ap.add_argument("func", help="function name as the object has it (mangled for methods)")
    ap.add_argument("keys", nargs="*", help="try: refuse only these keys, together")
    ap.add_argument("--nm", action="store_true", help="compile with -DNON_MATCHING (the attempt)")
    a = ap.parse_args()
    name = a.name.removeprefix("src/").removesuffix(".cpp")

    _, lines, log = run(name, f"list {a.func}\n", a.nm)
    keys = Counter(ln.split()[1] for ln in log if ln.split()[0] == a.func)
    base = row(lines, a.func)
    if a.cmd == "list" or not keys:
        print(f"{a.func}: {base}")
        for k, n in keys.most_common():
            print(f"  {k}  ({n} checks)")
        if not keys:
            print("  no reg+symbol address is checked in this function: not this case")
        return
    print(f"as built:           {base}")
    trials = [a.keys] if a.keys else [[k] for k in keys] + [["*"]]
    for t in trials:
        spec = "".join(f"reject {a.func} {k}\n" for k in t)
        _, lines, _ = run(name, spec, a.nm)
        print(f"refuse {' '.join(t):12}  {row(lines, a.func)}")


if __name__ == "__main__":
    main()
