#!/usr/bin/env python3
"""Inline assembly statements in the compiled code, not in the diff's text.

    tools/.venv/bin/python tools/inline_asm_check.py unk/SctLayer game/gamman
    tools/.venv/bin/python tools/inline_asm_check.py            # every src/ file
    tools/.venv/bin/python tools/inline_asm_check.py --update   # write the baseline

A function written as asm() inside C++ matches byte for byte and is no
decompilation (CLAUDE.md: no inline asm to force a match). merge_worker.sh's
text filter missed __asm__ __volatile__, an asm on the line after `if (a)`,
one split over two lines or hidden in a #define (2026-12-11 review). The
compiler marks every asm statement it emits with #APP / #NO_APP in its -S
output, whatever the spelling; register or symbol pins (asm("$6"),
asm("D_...")) emit none. This compiles each file with -S in the ror-build
image and counts those blocks between a function's .ent and .end (INCLUDE_ASM
is file-scope asm, #APP too but outside any function); no file may have more than
config/inline_asm.tsv says (today: the assert handler's nop loops, faithful to
the game). Exit 1 when one does.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import configure  # noqa: E402
import match  # noqa: E402

BASELINE = ROOT / "config/inline_asm.tsv"
APP = re.compile(r"^\s*#APP\s*$")
NO_APP = re.compile(r"^\s*#NO_APP\s*$")
FUNC_START = re.compile(r"^\s*\.ent\s")
FUNC_END = re.compile(r"^\s*\.end\s")


def files_all():
    return sorted(p.relative_to(ROOT / "src").with_suffix("").as_posix() for p in (ROOT / "src").rglob("*.cpp"))


def count(names):
    """{file: number of #APP blocks in its -S output}; a compile error exits."""
    script = ["set -u", "cd /work/src"]
    for n in names:
        cmd = configure.compile_cmd(n, n + ".cpp", "-", "")
        cmd = cmd.replace(" -c ", " -S ")
        script.append(f"echo '@@@ {n}'; {cmd} 2>/dev/null || echo '@@@FAIL {n}'")
    r = subprocess.run([match.docker(), "run", "--rm", *match.image_args(), "sh", "-c", "\n".join(script)],
                       capture_output=True, text=True, errors="replace")
    out, failed = parse(r.stdout, names)
    if failed:
        sys.exit("could not compile with -S: " + ", ".join(failed))
    return out


def parse(text, names):
    """({file: #APP blocks inside functions}, [files that failed]) from the
    '@@@ <file>' separated -S outputs."""
    out, cur, failed, inside, block = {n: 0 for n in names}, None, [], False, None
    for line in text.splitlines():
        if line.startswith("@@@FAIL "):
            failed.append(line[8:])
        elif line.startswith("@@@ "):
            cur, inside, block = line[4:], False, None
        elif block is not None:
            # an empty block is a compiler barrier (asm volatile("" ::: "memory"),
            # asm("" : "+r"(x))): it emits no instruction and stays allowed
            if NO_APP.match(line):
                out[cur] += bool(block)
                block = None
            elif line.strip() and not line.strip().startswith("#"):
                block = True
        elif FUNC_START.match(line):
            inside = True
        elif FUNC_END.match(line):
            inside = False
        # only inside a function: INCLUDE_ASM and INCLUDE_RODATA are
        # file-scope asm, which the compiler wraps in #APP too
        elif cur and inside and APP.match(line):
            block = False
    return out, failed


def load():
    base = {}
    if BASELINE.exists():
        for l in BASELINE.read_text(encoding="utf8").splitlines():
            if l and not l.startswith("#"):
                f, n = l.split("\t")[:2]
                base[f] = int(n)
    return base


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*")
    ap.add_argument("--update", action="store_true", help="write the counts as the baseline")
    a = ap.parse_args()
    names = [f.removeprefix("src/").removesuffix(".cpp") for f in a.files] or files_all()
    res = count(names)
    base = load()
    if a.update:
        base = {**base, **res} if a.files else res
        BASELINE.write_text("# file\tinline asm statements (#APP blocks; tools/inline_asm_check.py --update)\n"
                            + "".join(f"{f}\t{n}\n" for f, n in sorted(base.items()) if n), encoding="utf8", newline="\n")
        print(f"baseline: {sum(1 for n in base.values() if n)} files with inline asm")
        return
    worse = [f for f, n in res.items() if n > base.get(f, 0)]
    for f in worse:
        print(f"WORSE {f}: {res[f]} inline asm statements (baseline {base.get(f, 0)}): write it in C++")
    print(f"inline asm check: {len(res)} files, {len(worse)} worse")
    sys.exit(1 if worse else 0)


if __name__ == "__main__":
    main()
