#!/usr/bin/env python3
"""Write a worker brief from the templates in docs/briefs/.

    tools/.venv/Scripts/python.exe tools/orca/make_brief.py near --worker codex --n 3 \\
        [--kinds regs,order,likely] [--max-edits 8] [--avoid unk/TskMsgMan,...] [--reset]
    tools/.venv/Scripts/python.exe tools/orca/make_brief.py header --worker fable --id G12 \\
        --file unk/TskMsgMan --what "is the message task family" [--header src/unk/TskMsgMan.h] [--reset]

near: the closest NON_MATCHING attempts still linked from asm, from
build/regalloc_triage.tsv (kinds regs/order/likely/fn_match first, then the
rest by edits), leaving out files another worker holds (its .env FILE or a
'now' task) and the --avoid ones, and preferring attempts nobody was sent
yet (the saved briefs in build/workers/ are searched for the name).
header: the debt and attempt counts of the file, read from
config/rules_check.tsv and src/<file>.cpp.

Prints the brief (one line, ready for tools/orca/send_brief.sh) and writes
it to build/workers/<worker>-brief-<kind>-<time>.txt.
"""
import argparse
import glob
import os
import re
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ST = os.path.join(ROOT, "build", "workers")


def held_files(me):
    held = set()
    for path in glob.glob(os.path.join(ST, "*.env")):
        name = os.path.basename(path)[:-4]
        if name == me:
            continue
        env = open(path, encoding="utf-8", errors="replace").read()
        # A loop's --avoid list holds the files reserved for header tasks
        # (G8-G12...): they count even when that worker is paused.
        m = re.search(r"^AVOID='([^']*)'", env, re.M)
        if m:
            held.update(x for x in m.group(1).split(",") if x and x != "mag/")
        if re.search(r"^STATUS='paused'", env, re.M):
            continue
        m = re.search(r"^FILE='([\w/]+)", env, re.M)
        if m:
            held.add(m.group(1))
        tasks = os.path.join(ST, f"{name}-tasks.tsv")
        if os.path.exists(tasks):
            for ln in open(tasks, encoding="utf-8", errors="replace"):
                p = ln.split("\t")
                if len(p) > 2 and p[1] in ("now", "todo"):   # a todo task is a reservation
                    held.update(re.findall(r"\b(?:unk|mag|game|mnu|msg|mcd|snd|spr|task|dog|bed|utl|emy|sys\w*|seq\w*|debug)/\w+", p[2]))
    return held


def tried_count(func):
    n = 0
    for path in glob.glob(os.path.join(ST, "*brief*")):
        try:
            if func in open(path, encoding="utf-8", errors="replace").read():
                n += 1
        except OSError:
            pass
    return n


def still_nm(file, func):
    try:
        text = open(os.path.join(ROOT, "src", file + ".cpp"), encoding="utf-8", errors="replace").read()
    except OSError:
        return False
    return bool(re.search(rf"INCLUDE_ASM\([^)]*\b{re.escape(func)}\)", text)) and "NON_MATCHING" in text


def near(a):
    rows = []
    for ln in open(os.path.join(ROOT, "build", "regalloc_triage.tsv"), encoding="utf-8").read().splitlines()[1:]:
        p = ln.split("\t")
        if len(p) < 4:
            continue
        file, func, kind, status = p[0], p[1], p[2], p[3]
        m = re.search(r"(\d+) edits", status)
        edits = int(m.group(1)) if m else 999
        rows.append((file, func, kind, edits, status))
    if a.oracle_same:
        # tools/oracle.py found these behave like the game's code: only the
        # codegen is left (a strong model's short quota, 2026-12-07)
        same = set()
        try:
            for ln in open(os.path.join(ROOT, "build", "oracle.tsv"), encoding="utf-8"):
                q = ln.rstrip("\n").split("\t")
                if len(q) > 2 and q[2] == "same":
                    same.add((q[0], q[1]))
        except OSError:
            pass
        rows = [r for r in rows if (r[0], r[1]) in same]
    kinds = a.kinds.split(",")
    held = held_files(a.worker) | set(x for x in a.avoid.split(",") if x)
    pick = []
    for file, func, kind, edits, status in sorted(rows, key=lambda r: (r[2] not in kinds, r[3])):
        if edits > a.max_edits or any(file.startswith(h) for h in held) or not still_nm(file, func):
            continue
        pick.append((tried_count(func), edits, file, func, kind, status))
    pick.sort(key=lambda r: (r[0] > 2, r[1]))          # untried (or tried twice at most) first
    pick = pick[:a.n]
    if not pick:
        sys.exit("no near miss fits")
    items = "; ".join(f"{i + 1}. {f} {fn} ({k}: {e} edits{', tried ' + str(t) + 'x before' if t else ''})"
                      for i, (t, e, f, fn, k, _) in enumerate(pick))
    return fill("near-misses.txt", a, N=str(len(pick)), CHECKS=str(a.checks), LIST=items)


def header(a):
    off = ali = "?"
    for ln in open(os.path.join(ROOT, "config", "rules_check.tsv"), encoding="utf-8"):
        p = ln.rstrip("\n").split("\t")
        if p[0] == a.file:
            off, ali = p[1], p[2]
    src = open(os.path.join(ROOT, "src", a.file + ".cpp"), encoding="utf-8", errors="replace").read()
    nm = len(re.findall(r"^#ifdef NON_MATCHING", src, re.M))
    asm = len(re.findall(r"^INCLUDE_ASM\(", src, re.M)) - nm
    hdr = a.header or f"src/{a.file}.h"
    return fill("header-task.txt", a, ID=a.id, FILE=a.file, WHAT=a.what, OFFSETS=off, ALIASES=ali,
                HEADER=hdr, NM=str(nm), ASM=str(max(asm, 0)))


def fill(template, a, **kv):
    text = open(os.path.join(ROOT, "docs", "briefs", template), encoding="utf-8").read().strip()
    kv.update(NAME=a.worker, RESET=", just reset to the current main state" if a.reset else
              ", as it is (do not reset; commit on top)")
    for k, v in kv.items():
        text = text.replace("{" + k + "}", v)
    left = re.findall(r"\{[A-Z]+\}", text)
    if left:
        sys.exit(f"unfilled: {left}")
    return text


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("kind", choices=["near", "header"])
    ap.add_argument("--worker", required=True)
    ap.add_argument("--n", type=int, default=3)
    ap.add_argument("--checks", type=int, default=8)
    ap.add_argument("--kinds", default="regs,order,likely,fn_match")
    ap.add_argument("--max-edits", type=int, default=10)
    ap.add_argument("--oracle-same", action="store_true",
                    help="near: only attempts tools/oracle.py says behave like the game (build/oracle.tsv)")
    ap.add_argument("--avoid", default="")
    ap.add_argument("--reset", action="store_true")
    ap.add_argument("--id")
    ap.add_argument("--file")
    ap.add_argument("--what", default="")
    ap.add_argument("--header")
    a = ap.parse_args()
    text = near(a) if a.kind == "near" else header(a)
    out = os.path.join(ST, f"{a.worker}-brief-{a.kind}-{time.strftime('%m%d-%H%M')}.txt")
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write(text + "\n")
    print(text)
    print(f"\n(saved {os.path.relpath(out, ROOT)})", file=sys.stderr)


if __name__ == "__main__":
    main()
