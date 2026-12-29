#!/usr/bin/env python3
"""Inventory of functions that plain C/C++ cannot produce under our rules.

    tools/.venv/Scripts/python.exe tools/impossible.py            # write config/impossible.tsv + notes/IMPOSSIBLE.md
    tools/.venv/Scripts/python.exe tools/impossible.py --check mw/i3d i3dScaleVectorFour   # kind of one function

Scans every function still in asm (asm/nonmatchings/<file>/<func>.s) for
instructions neither ee-gcc 2.96 nor 3.2 emit from C, and which the rules
forbid writing as inline asm. Kinds:

  vu0     COP2 macro mode: lqc2/sqc2, qmtc2/qmfc2, ctc2/cfc2, vcallms, any
          v* vector op, bc2*. Written by hand (or through inline asm in the
          original); cannot match without an asm exception.
  system  COP0/kernel: mfc0/mtc0, ei/di, eret, syscall, sync, cache, bc0*,
          tlb*. Same.
  mmi     128-bit multimedia ops (p*, except pref and a 128-bit move
          `por d, s, $zero`), pipeline-1 ops (mult1, div1, mflo1...),
          qfsrv/mtsab. gcc emits only a few of them: suspect, not proven.
  fpacc   FPU accumulator and fused ops (mula.s, madda.s, madd.s, msub.s,
          rsqrt.s, min.s, max.s...). ee-gcc emits some of them with the
          right C: suspect, try first.

Only vu0 and system count as impossible: tools/backlog.py and the
permuter queues leave them out (backlog.py --impossible lists them). The
others are listed so a worker knows what to expect. Nothing here quotes
code: only names, sizes and mnemonics (derived data, fine for git).
"""
import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "asm/nonmatchings"
TSV = ROOT / "config/impossible.tsv"
MD = ROOT / "notes/IMPOSSIBLE.md"
INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+([a-z0-9.]+)\s*(.*)$", re.M)
IMPOSSIBLE = ("vu0", "system")
ORDER = ("vu0", "system", "mmi", "fpacc")
SYSTEM = {"mfc0", "mtc0", "ei", "di", "eret", "syscall", "sync", "sync.p", "sync.l", "cache",
          "bc0f", "bc0t", "bc0fl", "bc0tl", "tlbr", "tlbwi", "tlbwr", "tlbp"}  # not break: gcc traps division by zero with it
PIPE1 = {"mult1", "multu1", "div1", "divu1", "madd1", "maddu1", "mflo1", "mfhi1", "mtlo1", "mthi1",
         "qfsrv", "mtsab", "mtsah"}
FPACC = {"mula.s", "madda.s", "msuba.s", "adda.s", "suba.s", "madd.s", "msub.s", "rsqrt.s", "min.s",
         "max.s"}


def kind_of(op, args):
    if op in ("lqc2", "sqc2", "qmtc2", "qmfc2", "ctc2", "cfc2") or op.startswith(("qmtc2", "qmfc2", "ctc2", "cfc2",
                                                                                  "bc2", "vcallms")):
        return "vu0"
    if op.startswith("v"):                  # no base EE mnemonic starts with v
        return "vu0"
    if op in SYSTEM or op.startswith("tlb"):
        return "system"
    if op in PIPE1:
        return "mmi"
    if op.startswith("p") and op != "pref":
        if op == "por" and re.search(r",\s*\$(zero|0)\s*$", args):
            return None                     # a 128-bit register move: gcc makes it
        return "mmi"
    if op in FPACC:
        return "fpacc"
    return None


def scan(path, text=None):
    """(kinds {kind: set of mnemonics}, instruction count)."""
    text = path.read_text(encoding="utf8", errors="replace") if text is None else text
    kinds = defaultdict(set)
    n = 0
    for op, args in INSN.findall(text):
        n += 1
        k = kind_of(op, args)
        if k:
            kinds[k].add(op)
    return kinds, n


def split_names():
    """The file names of config/splits.tsv (column 5)."""
    out = set()
    for ln in (ROOT / "config/splits.tsv").read_text(encoding="utf8").splitlines():
        p = ln.split("\t")
        if len(p) >= 5 and not ln.startswith("#"):
            out.add(p[4])
    return out


def pending():
    """{(file, func)} still INCLUDE_ASM in a src/ file, and the set of
    files that have one (others are not started yet)."""
    inc = re.compile(r'INCLUDE_ASM\("asm/nonmatchings/([^"]+)",\s*([^)\s]+)\)')
    out, started = set(), set()
    for cpp in (ROOT / "src").rglob("*.cpp"):
        name = cpp.relative_to(ROOT / "src").with_suffix("").as_posix()
        started.add(name)
        for f, fn in inc.findall(cpp.read_text(encoding="utf8", errors="replace")):
            out.add((f, fn))
    return out, started


def inventory():
    """[(file, func, kind, mnemonics, insns, started)] for every function in
    asm/nonmatchings that is still asm and has a kind, worst kind first."""
    pend, started = pending()
    rows = []
    for s in sorted(ASM.rglob("*.s")):
        fn = s.stem
        name = s.parent.relative_to(ASM).as_posix()
        if name in started and (name, fn) not in pend:
            continue                        # already C
        if not re.match(r"(func_|[A-Za-z_])", fn) or fn.startswith(("D_", "g_", "s_")):
            continue
        kinds, n = scan(s)
        if not kinds or n == 0:
            continue
        k = next(k for k in ORDER if k in kinds)
        ops = sorted(set().union(*kinds.values()))
        rows.append((name, fn, k, ops, n, name in started))
    # files not started yet: their whole asm in asm/<file>.s, one glabel
    # ... endlabel per function
    for s in sorted((ROOT / "asm").rglob("*.s")):
        rel = s.relative_to(ROOT / "asm")
        if rel.parts[0] in ("nonmatchings", "data", "inline"):
            continue
        name = rel.with_suffix("").as_posix()
        if name in started or name not in split_names():   # a leftover of an older split
            continue
        text = s.read_text(encoding="utf8", errors="replace")
        for fn, body in re.findall(r"^glabel (\S+)\n(.*?)^endlabel \1$", text, re.S | re.M):
            kinds, n = scan(s, body)
            if kinds and n:
                k = next(k for k in ORDER if k in kinds)
                rows.append((name, fn, k, sorted(set().union(*kinds.values())), n, False))
    return rows


def load():
    """{(file, func): kind} from config/impossible.tsv (empty when absent)."""
    out = {}
    if TSV.exists():
        for ln in TSV.read_text(encoding="utf8").splitlines():
            p = ln.split("\t")
            if len(p) >= 3 and not ln.startswith("#"):
                out[(p[0], p[1])] = p[2]
    return out


def impossible_set():
    """{(file, func)} that no C can produce under the rules (vu0, system)."""
    return {k for k, v in load().items() if v in IMPOSSIBLE}


def write(rows):
    with open(TSV, "w", encoding="utf8", newline="\n") as f:
        f.write("# file\tfunction\tkind\tinstructions\tmnemonics  (tools/impossible.py; regenerate, do not edit)\n")
        for name, fn, k, ops, n, _ in sorted(rows, key=lambda r: (r[0], r[1])):
            f.write(f"{name}\t{fn}\t{k}\t{n}\t{','.join(ops)}\n")
    per = defaultdict(lambda: defaultdict(list))
    for r in rows:
        per[r[2]][r[0]].append(r)
    lines = ["# Functions plain C cannot produce", "",
             "Generated by `tools/impossible.py` from the functions still in asm; regenerate",
             "after a split or a batch of matches. Data: `config/impossible.tsv`.", "",
             "**vu0** and **system** functions use instructions that no gcc emits from C",
             "(VU0 macro mode, COP0/kernel). Policy (R34, 2026-12-01): they are",
             "**handwritten**: they stay `INCLUDE_ASM` in the matching build and never",
             "count as matched (`tools/progress.py` gives the percentages with and",
             "without them); no inline asm. At the port stage each gets a portable C",
             "version under the `#else` of `#ifdef TARGET_PS2`, checked by behaviour.",
             "`tools/backlog.py` and the permuter queues leave them out: do not spend",
             "worker tries on them.", "",
             "**mmi** and **fpacc** are suspects: ee-gcc emits some of these (128-bit",
             "moves, `madd.s` from `a * b + c` at -O2). Workers may try them, but",
             "expect them to be hard.", "",
             "| kind | functions | instructions | files started / all |", "|---|---:|---:|---:|"]
    for k in ORDER:
        rs = [r for f in per[k].values() for r in f]
        if rs:
            files = per[k]
            lines.append(f"| {k} | {len(rs)} | {sum(r[4] for r in rs):,} | "
                         f"{sum(1 for f in files.values() if f[0][5])} / {len(files)} |")
    for k in ORDER:
        if not per[k]:
            continue
        lines += ["", f"## {k}", ""]
        for name in sorted(per[k], key=lambda n: (not per[k][n][0][5], n)):
            rs = sorted(per[k][name], key=lambda r: r[1])
            tag = "" if rs[0][5] else " (file not started)"
            lines.append(f"- `{name}`{tag}, {len(rs)}: " + ", ".join(r[1] for r in rs))
    MD.write_text("\n".join(lines) + "\n", encoding="utf8", newline="\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", nargs=2, metavar=("FILE", "FUNC"))
    a = ap.parse_args()
    if a.check:
        s = ASM / a.check[0] / f"{a.check[1]}.s"
        if not s.exists():
            sys.exit(f"no {s.relative_to(ROOT).as_posix()}")
        kinds, n = scan(s)
        k = next((k for k in ORDER if k in kinds), None)
        print(f"{a.check[0]} {a.check[1]}: " + (f"{k} ({', '.join(sorted(set().union(*kinds.values())))})"
                                                  if k else "nothing unusual"))
        return
    rows = inventory()
    write(rows)
    c = defaultdict(int)
    for r in rows:
        c[r[2]] += 1
    print(", ".join(f"{k} {c[k]}" for k in ORDER) + f" -> {TSV.relative_to(ROOT).as_posix()}, "
          f"{MD.relative_to(ROOT).as_posix()}")


if __name__ == "__main__":
    main()
