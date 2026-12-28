#!/usr/bin/env python3
"""Context card: everything around one function, on one page, so a worker
does not have to search the asm by hand.

    tools/.venv/Scripts/python.exe tools/ctxcard.py func_001C7E40          # prints; also build/ctx/<fn>.md
    tools/.venv/Scripts/python.exe tools/ctxcard.py func_001C7E40 gamLoadAreaFromPack
    tools/.venv/Scripts/python.exe tools/ctxcard.py --top 20 [--file game/gamman]
                                    # the most-called functions still in asm, a card each

A card has: the file and address range; the function's state in src/ (C,
NON_MATCHING or asm); who calls it (callers, with their own state) and what
it calls (calls and tail jumps, in order); the data it addresses (%hi/%lo
symbols), with the text of every string among them (assert expressions and
messages name fields and arguments); float constants it builds with lui;
and its named neighbours in the file. Everything comes from the whole-file
asm (asm/<file>.s), indexed once and cached in build/ctx/index.json by the
files' mtimes. Idea from RosePan's ctxcard.py (wagrenier/RosePan, no
licence: only the idea is used, the code is ours).
"""
import argparse
import json
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CACHE = ROOT / "build/ctx/index.json"

INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
START = re.compile(r"^\s*(?:glabel|alabel|jlabel)\s+(\S+)")
DLABEL = re.compile(r"^\s*dlabel\s+(\S+)")
ASCIZ = re.compile(r'\.asciz\s+"((?:[^"\\]|\\.)*)"')
SYMREF = re.compile(r"%(?:hi|lo|gp_rel)\(([A-Za-z_$][\w.$]*)\)")
LUI_F = re.compile(r"lui\s+\$at,\s*\((0x[0-9A-Fa-f]+) >> 16\)")


def whole_files():
    """asm/<file>.s for every file of config/splits.tsv (not nonmatchings/)."""
    out = []
    for p in sorted((ROOT / "asm").rglob("*.s")):
        rel = p.relative_to(ROOT / "asm").as_posix()
        if rel.startswith(("nonmatchings/", "data/")):
            continue
        out.append(p)
    return out


def index_file(path):
    """Functions (name -> addr, end, calls, tails, refs, floats) and strings
    (data label -> list of strings) of one whole-file asm."""
    funcs, strings = {}, {}
    cur = None
    dcur = None
    for line in path.read_text(errors="replace").splitlines():
        m = START.match(line)
        if m and not line.lstrip().startswith("jlabel .L"):
            if m.group(1).startswith(".L"):
                continue
            cur = {"name": m.group(1), "addr": None, "end": None, "calls": [], "tails": [],
                   "refs": [], "floats": []}
            funcs[cur["name"]] = cur
            dcur = None
            continue
        m = DLABEL.match(line)
        if m:
            dcur = m.group(1)
            cur = None
            continue
        m = INSN.match(line)
        if m and cur is not None:
            addr = int(m.group(1), 16)
            if cur["addr"] is None:
                cur["addr"] = addr
            cur["end"] = addr + 4
            op, args = m.group(2), m.group(3)
            if op == "jal":
                cur["calls"].append(args.split()[0])
            elif op == "j" and not args.startswith(".L"):
                cur["tails"].append(args.split()[0])
            for s in SYMREF.findall(args):
                if s not in cur["refs"]:
                    cur["refs"].append(s)
            f = LUI_F.search(f"{op} {args}")
            if f:
                v = struct.unpack("<f", struct.pack("<I", int(f.group(1), 16) << 16 & 0xFFFFFFFF))[0]
                cur["floats"].append(v)
            continue
        if dcur is not None:
            for s in ASCIZ.findall(line):
                strings.setdefault(dcur, []).append(s)
    return {k: v for k, v in funcs.items() if v["addr"] is not None}, strings


def load_index():
    files = whole_files()
    mt = {p.relative_to(ROOT).as_posix(): p.stat().st_mtime for p in files}
    try:
        cache = json.loads(CACHE.read_text())
    except (OSError, ValueError):
        cache = {"files": {}}
    changed = False
    for p in files:
        rel = p.relative_to(ROOT).as_posix()
        ent = cache["files"].get(rel)
        if ent and ent["mtime"] == mt[rel]:
            continue
        funcs, strings = index_file(p)
        cache["files"][rel] = {"mtime": mt[rel], "funcs": funcs, "strings": strings}
        changed = True
    for rel in list(cache["files"]):
        if rel not in mt:
            del cache["files"][rel]
            changed = True
    if changed:
        CACHE.parent.mkdir(parents=True, exist_ok=True)
        CACHE.write_text(json.dumps(cache))
    return cache


def src_state():
    """name -> 'C' | 'NON_MATCHING' | 'asm' for every function of a started file."""
    state = {}
    for src in (ROOT / "src").rglob("*.cpp"):
        text = src.read_text(errors="replace")
        nm = set()
        for blk in re.finditer(r"#ifdef NON_MATCHING(.*?)#else(.*?)#endif", text, re.S):
            for n in re.findall(r"INCLUDE_ASM\([^,]+,\s*([\w$.]+)\)", blk.group(2)):
                nm.add(n)
        for n in re.findall(r"INCLUDE_ASM\([^,]+,\s*([\w$.]+)\)", text):
            state[n] = "NON_MATCHING" if n in nm else "asm"
    return state


def inferred_names():
    """address -> (name, confidence, description) from symbols/inferred_names.tsv
    (not original names: R33's proposals from the native port's tables)."""
    out = {}
    p = ROOT / "symbols/inferred_names.tsv"
    if p.exists():
        for ln in p.read_text(encoding="utf-8").splitlines():
            parts = ln.split("	")
            if ln.startswith("#") or len(parts) < 4 or not parts[0].startswith("0x"):
                continue
            out[int(parts[0], 16)] = (parts[1], parts[2], parts[3])
    return out


INFERRED = None


def card(name, idx, state, callers, where):
    global INFERRED
    if INFERRED is None:
        INFERRED = inferred_names()
    rel = where.get(name)
    if rel is None:
        return f"# {name}\n\nnot found in the whole-file asm\n"
    f = idx["files"][rel]["funcs"][name]
    file = rel[len("asm/"):-2]
    st = state.get(name, "C")
    lines = [f"# {name}", "",
             f"- file: `{file}` (asm/{file}.s), 0x{f['addr']:08X}..0x{f['end']:08X} "
             f"({(f['end'] - f['addr']) // 4} instructions)",
             f"- state: {st}"]
    inf = INFERRED.get(f["addr"])
    if inf:
        lines.append(f"- inferred name (not original, {inf[1]} confidence, R33): {inf[0]}: {inf[2]}")
    lines.append("")
    cs = callers.get(name, [])
    lines.append(f"## Callers ({len(cs)})")
    for c in cs[:25]:
        lines.append(f"- {c} ({state.get(c, 'C')}, {where.get(c, '?')[len('asm/'):-2]})")
    if len(cs) > 25:
        lines.append(f"- ... {len(cs) - 25} more")
    lines += ["", "## Calls, in order"]
    seen = []
    for c in f["calls"]:
        if c not in seen:
            seen.append(c)
    for c in seen:
        lines.append(f"- {c} ({state.get(c, 'C' if c in where else 'library/other')})")
    for t in f["tails"]:
        lines.append(f"- tail jump: {t}")
    if not seen and not f["tails"]:
        lines.append("- (leaf)")
    allstr = {}
    for frel in idx["files"].values():
        allstr.update(frel["strings"])
    lines += ["", "## Data it addresses"]
    for r in f["refs"]:
        s = allstr.get(r)
        if s:
            lines.append(f"- {r}: " + " | ".join(f'"{x}"' for x in s[:4]))
        else:
            lines.append(f"- {r}")
    if not f["refs"]:
        lines.append("- (none)")
    if f["floats"]:
        lines += ["", "## Float constants (lui)", "- " + ", ".join(f"{v:g}" for v in f["floats"])]
    neigh = sorted(idx["files"][rel]["funcs"].values(), key=lambda g: g["addr"])
    i = next(k for k, g in enumerate(neigh) if g["name"] == name)
    lines += ["", "## Neighbours in the file"]
    for g in neigh[max(0, i - 3):i + 4]:
        mark = "->" if g["name"] == name else "  "
        lines.append(f"- {mark} 0x{g['addr']:08X} {g['name']} ({state.get(g['name'], 'C')})")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("names", nargs="*")
    ap.add_argument("--top", type=int, help="the N most-called functions still in asm")
    ap.add_argument("--file", help="with --top: only this file's functions")
    a = ap.parse_args()
    idx = load_index()
    where, callers = {}, defaultdict(list)
    for rel, ent in idx["files"].items():
        for n in ent["funcs"]:
            where[n] = rel
    for rel, ent in idx["files"].items():
        for n, f in ent["funcs"].items():
            for c in set(f["calls"]) | set(f["tails"]):
                callers[c].append(n)
    state = src_state()
    names = list(a.names)
    if a.top:
        pool = [n for n, s in state.items() if s == "asm" and n in where
                and (not a.file or where[n] == f"asm/{a.file}.s")]
        names += sorted(pool, key=lambda n: -len(callers.get(n, [])))[:a.top]
    if not names:
        ap.error("give function names or --top N")
    out = ROOT / "build/ctx"
    out.mkdir(parents=True, exist_ok=True)
    for n in names:
        text = card(n, idx, state, callers, where)
        (out / f"{n}.md").write_text(text, encoding="utf-8")
        sys.stdout.write(text + "\n")


if __name__ == "__main__":
    main()
