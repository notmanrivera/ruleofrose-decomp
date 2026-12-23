#!/usr/bin/env python3
"""Inventory of Sony SDK usage from the generated disassembly.

    tools/.venv/Scripts/python.exe tools/sdk_usage.py         # TSV (calls + per-library summary)
    tools/.venv/Scripts/python.exe tools/sdk_usage.py --md    # Markdown tables

The SDK is every row of config/splits.tsv whose file starts with `sdk/`.
Reads calls (`jal`, tail-call `j` to another function) and taken addresses
(`%hi`/`%lo` pairs and `.word` function pointers) across the active
disassembly, reusing tools/configure.py, tools/split_files.py,
tools/ctxcard.py, and tools/backlog.py.
"""
import argparse
import re
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import configure  # noqa: E402
import ctxcard  # noqa: E402
import split_files  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent

GLABEL = re.compile(r"^glabel\s+(\S+)")
ENDLABEL = re.compile(r"^endlabel\s+(\S+)")
SUBLABEL = re.compile(r"^\s*(?:alabel|jlabel)\s+(\S+)")
SYMREF_EXACT = re.compile(r"%(hi|lo|gp_rel)\(([A-Za-z_.$][\w.$]*)\)")
WORDREF = re.compile(r"^\s*(?:/\*.*?\*/\s*)?\.word\s+([A-Za-z_.$][\w.$]*)\b")

# libgcc's own C++ RTTI / exception .gnu.linkonce sections (at 0x2953B0+) and
# .eh_frame unwind metadata belong to libgcc rather than game code.
LIBGCC_RUNTIME_RE = re.compile(
    r"(?:^|[^A-Za-z])(?:"
    r"9type_info|16__user_type_info|14__si_type_info|17__class_type_info|"
    r"19__pointer_type_info|16__attr_type_info|19__builtin_type_info|"
    r"16__func_type_info|16__ptmf_type_info|16__ptmd_type_info|"
    r"17__array_type_info|9exception|13bad_exception|8bad_cast|10bad_typeid"
    r")(?:$|[^A-Za-z0-9_])"
)


def is_libgcc_runtime(rel):
    return bool(LIBGCC_RUNTIME_RE.search(rel))


def load_splits(root):
    if root == configure.ROOT:
        return configure.load_splits()
    path = root / "config/splits.tsv"
    if not path.exists():
        return []
    rows = []
    for line in path.read_text(encoding="utf8").splitlines():
        if line.startswith(("#", "text\t")) or not line.strip():
            continue
        *addrs, name, conf = line.split("\t")
        rows.append((*(None if a == "-" else int(a, 16) for a in addrs), name, conf))
    return rows


def active_asm_files(root, split_names):
    """Active .s files (matching build/SLUS_214.48.ld when present, else asm/**/*.s
    excluding nonmatchings/ and stale whole-file splits)."""
    if root == split_files.ROOT and (root / "build/SLUS_214.48.ld").exists():
        return split_files.linked_asm()
    asm_dir = root / "asm"
    out = []
    for p in sorted(asm_dir.rglob("*.s")):
        rel = p.relative_to(asm_dir)
        if rel.parts[0] == "nonmatchings":
            continue
        if rel.parts[0] not in ("data", "inline"):
            name = rel.with_suffix("").as_posix()
            if split_names and name not in split_names:
                continue
        out.append(p)
    return out


def parse_sdk_functions(asm_dir, sdk_splits):
    """Return ({fn: (split_name, lib, bytes)}, {alabel: enclosing_fn})."""
    sdk_funcs = {}
    sdk_alabels = {}
    for name in sorted(sdk_splits):
        lib = name.split("/")[1]
        path = asm_dir / f"{name}.s"
        if not path.exists():
            continue
        text = path.read_text(encoding="utf8", errors="replace")
        sizes = {fn: int(sz, 16) for fn, sz in re.findall(
            r"^\s*(?:nonmatching|glabel)\s+(\S+),\s*(0x[0-9A-Fa-f]+)", text, re.M)}
        cur = None
        insns = 0
        for line in text.splitlines():
            mg = GLABEL.match(line)
            if mg:
                if cur is not None and cur not in sdk_funcs:
                    sdk_funcs[cur] = (name, lib, sizes.get(cur, 4 * insns))
                fn = mg.group(1)
                if not fn.startswith(".L"):
                    cur = fn
                    insns = 0
                else:
                    cur = None
                continue
            me = ENDLABEL.match(line)
            if me and cur is not None:
                sdk_funcs[cur] = (name, lib, sizes.get(cur, 4 * insns))
                cur = None
                continue
            ms = SUBLABEL.match(line)
            if ms and cur is not None:
                lbl = ms.group(1)
                if not lbl.startswith(".L"):
                    sdk_alabels[lbl] = cur
                continue
            if cur is not None and ctxcard.INSN.match(line):
                insns += 1
        if cur is not None and cur not in sdk_funcs:
            sdk_funcs[cur] = (name, lib, sizes.get(cur, 4 * insns))
    return sdk_funcs, sdk_alabels


def analyze(root=ROOT):
    """Analyze SDK usage under `root` and return (direct_rows, summary_rows)."""
    splits = load_splits(root)
    split_names = {r[4] for r in splits}
    sdk_splits = {n for n in split_names if n.startswith("sdk/")}
    asm_dir = root / "asm"
    sdk_funcs, sdk_alabels = parse_sdk_functions(asm_dir, sdk_splits)

    def resolve_sdk(sym):
        if sym in sdk_funcs:
            return sym
        return sdk_alabels.get(sym)

    asm_files = active_asm_files(root, split_names)

    # First pass over SDK data files: map dlabel -> SDK functions referenced by .word,
    # so indirect tables in data/sdk/ connect callers of the table to its targets.
    dlabel_words = defaultdict(set)
    for path in asm_files:
        rel = path.relative_to(asm_dir).with_suffix("").as_posix()
        if not (rel.startswith("data/sdk/") or (rel.startswith("data/vtbl/") and is_libgcc_runtime(rel))):
            continue
        cur_d = None
        for line in path.read_text(encoding="utf8", errors="replace").splitlines():
            md = ctxcard.DLABEL.match(line)
            if md:
                cur_d = md.group(1)
                continue
            mw = WORDREF.match(line)
            if mw and cur_d:
                tgt = resolve_sdk(mw.group(1))
                if tgt:
                    dlabel_words[cur_d].add(tgt)

    direct_sites = defaultdict(Counter)  # sdk_fn -> Counter(caller_file)
    sdk_edges = defaultdict(set)         # sdk_fn -> {sdk_fn}

    for path in asm_files:
        rel = path.relative_to(asm_dir).with_suffix("").as_posix()
        if rel == "data/main/eh_frame.data":
            continue
        is_sdk = (
            rel.startswith("sdk/")
            or rel.startswith("data/sdk/")
            or (rel.startswith("inline/") and is_libgcc_runtime(rel))
            or (rel.startswith("data/vtbl/") and is_libgcc_runtime(rel))
        )
        cur = None
        pending_hi = set()
        for line in path.read_text(encoding="utf8", errors="replace").splitlines():
            mg = GLABEL.match(line)
            if mg:
                fn = mg.group(1)
                cur = None if fn.startswith(".L") else fn
                pending_hi = set()
                continue
            if ENDLABEL.match(line):
                cur = None
                pending_hi = set()
                continue
            m = ctxcard.INSN.match(line)
            if m and cur is not None:
                op, args = m.group(2), m.group(3)
                if op in ("jal", "j"):
                    tgt_raw = args.split(",")[0].split()[0]
                    if not tgt_raw.startswith(".L"):
                        tgt = resolve_sdk(tgt_raw)
                        if tgt and tgt != cur:
                            if is_sdk:
                                sdk_edges[cur].add(tgt)
                            else:
                                direct_sites[tgt][rel] += 1
                for kind, sym in SYMREF_EXACT.findall(args):
                    tgt = resolve_sdk(sym)
                    if tgt and tgt != cur:
                        if kind == "hi":
                            pending_hi.add(tgt)
                            if is_sdk:
                                sdk_edges[cur].add(tgt)
                            else:
                                direct_sites[tgt][rel] += 1
                        elif kind == "lo" and tgt in pending_hi:
                            pending_hi.discard(tgt)
                        else:
                            if is_sdk:
                                sdk_edges[cur].add(tgt)
                            else:
                                direct_sites[tgt][rel] += 1
                    if is_sdk and sym in dlabel_words:
                        for w_tgt in dlabel_words[sym]:
                            if w_tgt != cur:
                                sdk_edges[cur].add(w_tgt)
                continue
            mw = WORDREF.match(line)
            if mw and not is_sdk:
                tgt = resolve_sdk(mw.group(1))
                if tgt and tgt != cur:
                    direct_sites[tgt][rel] += 1

    direct = set(direct_sites)
    reachable = set(direct)
    queue = deque(direct)
    while queue:
        u = queue.popleft()
        for v in sdk_edges.get(u, ()):
            if v not in reachable:
                reachable.add(v)
                queue.append(v)

    direct_rows = []
    for fn, counts in direct_sites.items():
        _, lib, _ = sdk_funcs[fn]
        files = [f for f, _ in sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))]
        direct_rows.append((lib, fn, sum(counts.values()), files))
    direct_rows.sort(key=lambda r: (r[0], -r[2], r[1]))

    libs = sorted({lib for _, lib, _ in sdk_funcs.values()})
    summary_rows = []
    for lib in libs:
        fns = {fn for fn, (_, l, _) in sdk_funcs.items() if l == lib}
        d_fns = fns & direct
        sd_fns = (fns & reachable) - d_fns
        nb_fns = fns - reachable
        summary_rows.append({
            "library": lib,
            "functions": len(fns),
            "direct": len(d_fns),
            "sdk_only": len(sd_fns),
            "nobody": len(nb_fns),
            "bytes": sum(sdk_funcs[x][2] for x in fns),
            "direct_bytes": sum(sdk_funcs[x][2] for x in d_fns),
            "sdk_only_bytes": sum(sdk_funcs[x][2] for x in sd_fns),
            "nobody_bytes": sum(sdk_funcs[x][2] for x in nb_fns),
        })
    return direct_rows, summary_rows


def format_callers(files):
    if len(files) <= 5:
        return ", ".join(files)
    return f"{', '.join(files[:5])}, ... ({len(files)})"


def format_tsv(direct_rows, summary_rows):
    lines = [
        "# Direct SDK calls from game, mw/i3d, and rx/",
        "library\tfunction\tcall_sites\tcalling_files",
    ]
    for lib, fn, sites, files in direct_rows:
        lines.append(f"{lib}\t{fn}\t{sites}\t{format_callers(files)}")
    lines += [
        "",
        "# Per-library SDK summary",
        "library\tfunctions\tdirect\tsdk_only\tnobody\tbytes\tdirect_bytes\tsdk_only_bytes\tnobody_bytes",
    ]
    totals = {k: 0 for k in (
        "functions", "direct", "sdk_only", "nobody",
        "bytes", "direct_bytes", "sdk_only_bytes", "nobody_bytes",
    )}
    for r in summary_rows:
        for k in totals:
            totals[k] += r[k]
        lines.append(
            f"{r['library']}\t{r['functions']}\t{r['direct']}\t{r['sdk_only']}\t{r['nobody']}\t"
            f"{r['bytes']}\t{r['direct_bytes']}\t{r['sdk_only_bytes']}\t{r['nobody_bytes']}"
        )
    if summary_rows:
        lines.append(
            f"total\t{totals['functions']}\t{totals['direct']}\t{totals['sdk_only']}\t{totals['nobody']}\t"
            f"{totals['bytes']}\t{totals['direct_bytes']}\t{totals['sdk_only_bytes']}\t{totals['nobody_bytes']}"
        )
    return "\n".join(lines) + "\n"


def format_markdown(direct_rows, summary_rows):
    lines = [
        "## Per-library summary",
        "",
        "| library | functions | direct | sdk_only | nobody | bytes | direct bytes | sdk_only bytes | nobody bytes |",
        "|---|---:|---:|---:|---:|---:|---:|---:|---:|",
    ]
    totals = {k: 0 for k in (
        "functions", "direct", "sdk_only", "nobody",
        "bytes", "direct_bytes", "sdk_only_bytes", "nobody_bytes",
    )}
    for r in summary_rows:
        for k in totals:
            totals[k] += r[k]
        lines.append(
            f"| {r['library']} | {r['functions']:,} | {r['direct']:,} | {r['sdk_only']:,} | {r['nobody']:,} | "
            f"{r['bytes']:,} | {r['direct_bytes']:,} | {r['sdk_only_bytes']:,} | {r['nobody_bytes']:,} |"
        )
    if summary_rows:
        lines.append(
            f"| **total** | **{totals['functions']:,}** | **{totals['direct']:,}** | **{totals['sdk_only']:,}** | "
            f"**{totals['nobody']:,}** | **{totals['bytes']:,}** | **{totals['direct_bytes']:,}** | "
            f"**{totals['sdk_only_bytes']:,}** | **{totals['nobody_bytes']:,}** |"
        )
    lines += [
        "",
        "## Direct SDK calls",
        "",
        "| library | function | call sites | calling files |",
        "|---|---|---:|---|",
    ]
    for lib, fn, sites, files in direct_rows:
        lines.append(f"| {lib} | `{fn}` | {sites:,} | {format_callers(files)} |")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--md", action="store_true", help="print Markdown tables instead of TSV")
    args = ap.parse_args()
    direct_rows, summary_rows = analyze()
    sys.stdout.write(format_markdown(direct_rows, summary_rows) if args.md else format_tsv(direct_rows, summary_rows))


if __name__ == "__main__":
    main()
