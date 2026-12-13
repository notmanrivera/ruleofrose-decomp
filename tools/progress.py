#!/usr/bin/env python3
"""Decompilation progress: which files are C++ and how much code they cover.

    tools/.venv/bin/python tools/progress.py

A file counts once src/<file>.cpp exists; the matching build (tools/dock
ninja) is what proves it matches. Sizes are .text bytes from
config/splits.tsv, minus the functions a partial file still pulls in with
INCLUDE_ASM (their size is on the `nonmatching` line of their .s). The SDK
region is reported apart because the port replaces those libraries instead
of decompiling them.

The line after the table counts the NON_MATCHING attempts: functions still
linked from asm whose C++ is written but not yet byte-identical (not counted
in the percentages).
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import backlog  # noqa: E402
import configure  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
TEXT_END = 0x00280E88


def asm_funcs(text):
    """The functions a src file still pulls in with INCLUDE_ASM. Indented
    ones too: configure.py and merge_worker.sh read `^\\s*INCLUDE_ASM(`, and
    a function counted as C here while it is still asm would inflate the
    percentages (tools/inline_asm_check.py checks the compiled includes
    against this list)."""
    return re.findall(r"^[ \t]*INCLUDE_ASM\(\s*\"[^\"]*\"\s*,\s*([^\s)]+)\s*\)", text, re.M)


def asm_bytes(name, src):
    """.text bytes of src still coming from INCLUDE_ASM."""
    total = 0
    for func in asm_funcs(src.read_text()):
        s = ROOT / "asm/nonmatchings" / name / f"{func}.s"
        if not s.exists():
            sys.exit(f"{s.relative_to(ROOT)} missing: run tools/dock python3 tools/configure.py")
        total += int(re.search(r"^nonmatching \S+, (0x[0-9A-Fa-f]+)", s.read_text(), re.M).group(1), 16)
    return total


def main():
    rows = configure.load_splits()
    groups = {"game": [0, 0, 0, 0], "middleware": [0, 0, 0, 0], "sdk": [0, 0, 0, 0]}
    done = []
    nm_count = nm_bytes = 0
    for i, row in enumerate(rows):
        start, name = row[0], row[4]
        end = rows[i + 1][0] if i + 1 < len(rows) else TEXT_END
        group = "sdk" if name.startswith("sdk/") else "middleware" if name.startswith(("mw/", "rx/")) else "game"
        g = groups[group]
        g[0] += 1
        g[2] += end - start
        src = ROOT / "src" / f"{name}.cpp"
        if src.exists():
            size = end - start - asm_bytes(name, src)
            g[1] += 1
            g[3] += size
            done.append((name, size, end - start))
            for func, nm in backlog.pending(src):
                if nm:
                    n = backlog.insns(name, func)
                    nm_count += 1
                    nm_bytes += 4 * n if n else 0
    print(f"{'':12} {'files':>12} {'.text bytes':>24}")
    for group, (files, files_done, size, size_done) in groups.items():
        pct = 100 * size_done / size if size else 0
        print(f"{group:12} {files_done:5} / {files:<5} {size_done:9,} / {size:<9,} {pct:6.2f}%")
    print(f"almost: {nm_count} NON_MATCHING attempts ({nm_bytes:,} B) still linked from asm")
    # Hand-written code (R34, adopted 2026-12-01): VU0 macro and COP0 functions
    # no C produces (tools/impossible.py, config/impossible.tsv). They stay
    # INCLUDE_ASM and never count as matched; the port gets portable C for
    # them under #else of TARGET_PS2. The percentages above stay raw (the
    # project's history); this line gives each group without them.
    try:
        hw = {g: 0 for g in groups}
        for ln in (ROOT / "config/impossible.tsv").read_text(encoding="utf8").splitlines():
            p = ln.split("\t")
            if len(p) >= 4 and not ln.startswith("#") and p[2] in ("vu0", "system"):
                g = "sdk" if p[0].startswith("sdk/") else "middleware" if p[0].startswith(("mw/", "rx/")) else "game"
                hw[g] += 4 * int(p[3])
        print("handwritten (VU0/COP0, never matched): " + ", ".join(
            f"{g} {hw[g]:,} B -> {100 * groups[g][3] / (groups[g][2] - hw[g]):.2f}% of the rest"
            for g in groups if hw[g] and groups[g][2] > hw[g]))
    except (OSError, ValueError) as e:
        print(f"handwritten: not measured ({e})")
    try:
        import rules_check
        offs = alis = perm = 0
        for n in rules_check.all_names():
            o, a, p = rules_check.scan(n)
            offs, alis, perm = offs + len(o), alis + len(a), perm + len(p)
        print(f"rules debt: {offs:,} raw offsets, {alis:,} bad declarations, {perm:,} permuter leftovers"
              " in matched code (tools/rules_check.py)")
    except Exception as e:  # never let the debt line break the progress report
        print(f"rules debt: not measured ({e})")
    print("\ndecompiled:", ", ".join(f"{n} ({s:,} B)" if s == t else f"{n} ({s:,} of {t:,} B)"
                                     for n, s, t in done) or "none")


if __name__ == "__main__":
    main()
