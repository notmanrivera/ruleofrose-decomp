#!/usr/bin/env python3
"""A treemap of the decompilation: every function a cell, every file a block.

    tools/.venv/bin/python tools/progress_map.py             # build/progress_map.html
    tools/.venv/bin/python tools/progress_map.py --out FILE

Needs a finished matching build: names, addresses and sizes come from the
symbol table of build/SLUS_214.48.elf, file limits from config/splits.tsv.
What is still asm comes from the INCLUDE_ASM lines of src/ (the same reading
as tools/progress.py), so the byte totals agree with it. The page holds only
derived symbol data (names, sizes, states), no game code.

States: match (compiles to the game's bytes), draft (asm, with a NON_MATCHING
attempt), asm, hand (hand-written VU0/COP0 code no C produces, R34).
"""
import argparse
import json
import re
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import backlog  # noqa: E402
import configure  # noqa: E402
from progress import TEXT_END, asm_funcs  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / "build/SLUS_214.48.elf"
ADDR = re.compile(r"^glabel .*?/\* [0-9A-F]+ ([0-9A-F]{8}) ", re.M | re.S)   # after any .rodata
SIZE = re.compile(r"^nonmatching \S+, (0x[0-9A-Fa-f]+)", re.M)
MATCH, DRAFT, ASM, HAND = range(4)


def group_of(name):
    return ("sdk" if name.startswith("sdk/") else
            "middleware" if name.startswith(("mw/", "rx/")) else "game")


def elf_functions():
    """{address: name} of the linked game's functions (.text only)."""
    from elftools.elf.elffile import ELFFile
    out = {}
    with ELF.open("rb") as f:
        for s in ELFFile(f).get_section_by_name(".symtab").iter_symbols():
            if s["st_info"]["type"] == "STT_FUNC" and s["st_value"] < TEXT_END:
                old = out.get(s["st_value"])
                if old is None or old.startswith("func_"):
                    out[s["st_value"]] = s.name
    return out


def handwritten():
    out = set()
    for line in (ROOT / "config/impossible.tsv").read_text(encoding="utf8").splitlines():
        p = line.split("\t")
        if len(p) >= 4 and not line.startswith("#") and p[2] in ("vu0", "system"):
            out.add((p[0], p[1]))
    return out


def pending_cells(name, src, hand):
    """{address: (size, state, name)} of src's functions still from asm."""
    drafts = {f for f, attempt in backlog.pending(src) if attempt}
    out = {}
    for func in asm_funcs(src.read_text(encoding="utf8", errors="replace")):
        s = ROOT / "asm/nonmatchings" / name / f"{func}.s"
        if not s.exists():
            sys.exit(f"{s.relative_to(ROOT)} missing: run tools/dock python3 tools/configure.py")
        text = s.read_text(encoding="utf8")
        state = HAND if (name, func) in hand else DRAFT if func in drafts else ASM
        out[int(ADDR.search(text).group(1), 16)] = (int(SIZE.search(text).group(1), 16), state, func)
    return out


def cells(start, end, funcs, pending, base):
    """One file's [name, size, state] cells. The sizes cover start..end
    exactly: padding goes to the function before it, except after a pending
    one, whose size is its own (as tools/progress.py counts it)."""
    marks = sorted({a for a in funcs if start <= a < end} | set(pending) | {start})
    out, i = [], 0
    while i < len(marks):
        a = marks[i]
        if a in pending:
            size, state, name = pending[a]
            stop = a + size
            out.append([name, size, state])
            while i < len(marks) and marks[i] < stop:
                i += 1
            nxt = marks[i] if i < len(marks) else end
            if nxt > stop:                      # alignment after it: already ours
                out.append(["(padding)", nxt - stop, base])
        else:
            nxt = marks[i + 1] if i + 1 < len(marks) else end
            out.append([funcs.get(a, f"func_{a:08X}"), nxt - a, base])
            i += 1
    return out


def collect():
    rows, funcs, hand = configure.load_splits(), elf_functions(), handwritten()
    files = []
    for i, row in enumerate(rows):
        start, name = row[0], row[4]
        end = rows[i + 1][0] if i + 1 < len(rows) else TEXT_END
        src = ROOT / "src" / f"{name}.cpp"
        started = src.exists()
        pend = pending_cells(name, src, hand) if started else {}
        body = cells(start, end, funcs, pend, MATCH if started else ASM)
        assert sum(c[1] for c in body) == end - start, name
        files.append({"n": name, "g": group_of(name), "f": body})
    return files


def commit():
    r = subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip()


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", default=str(ROOT / "build/progress_map.html"))
    args = ap.parse_args()
    if not ELF.exists():
        sys.exit("build/SLUS_214.48.elf missing: run the matching build first (tools/dock ninja)")
    data = {"files": collect(), "commit": commit(), "date": time.strftime("%Y-%m-%d %H:%M")}
    page = (ROOT / "tools/progress_map.html").read_text(encoding="utf8")
    blob = json.dumps(data, separators=(",", ":")).replace("</", "<\\/")
    Path(args.out).write_text(page.replace("/*DATA*/null", blob, 1), encoding="utf8")
    for g in ("game", "middleware", "sdk"):
        fs = [c for f in data["files"] if f["g"] == g for c in f["f"]]
        done, total = sum(c[1] for c in fs if c[2] == MATCH), sum(c[1] for c in fs)
        print(f"{g:12} {done:9,} / {total:<9,} {100 * done / total:6.2f}%")
    print(args.out)


if __name__ == "__main__":
    main()
