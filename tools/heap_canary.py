#!/usr/bin/env python3
"""Check that ee-gcc 2.96's output does not move with unrelated header text.

    tools/dock python3 tools/heap_canary.py            # the canary files
    tools/dock python3 tools/heap_canary.py --all      # every game file

The stock compiler decided some reg+symbol addresses from stale heap words,
so adding an identifier to a header could change functions in files that
never use it (docs/EE_GCC_TECHNIQUES.md, "Host heap addresses"). The image's
compiler is patched against that (docker/eegcc296_heapfix.py). This compiles
each file to asm as the build does (both modes: with and without
-DNON_MATCHING), then again with a header of unused extern declarations
forced in first (-include), and fails if any function's asm differs.

Pads and outputs live under /tmp/heap_canary, never on the bind mount: the
32-bit cc1plus cannot stat files on a Windows drive ("Value too large for
defined data type"), and docker/ee-cc's mirror (EE_CC_MIRROR=1, set by
tools/dock on Windows) only copies src/, include/ and matching/. The path
is fixed because the compiler interns it: another path is another canary.

The default pads and files are ones that changed matched or NON_MATCHING
code with the stock compiler (task 24): `--compiler ee-gcc2.96-stock` must
fail, and does, which shows the check can see the bug. Exit 0: no change.
Exit 1: functions changed (listed). Exit 2: a compile failed, so the check
did not run (never read that as "no change"). Runs in the ror-build image
(ee-cc).
"""
import argparse
import os
import random
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path, PurePosixPath

sys.path.insert(0, str(Path(__file__).resolve().parent))
import configure  # noqa: E402

ROOT = configure.ROOT
OUT = PurePosixPath("/tmp/heap_canary")        # container path, even on the Windows host
# Files whose functions moved with a pad or a rename under the stock compiler
FILES = ["unk/TskMtnMove", "unk/001693A4", "unk/001A6830", "game/gamman", "system/sysnowloading",
         "unk/MnuDiary", "mcd/mcdman", "mnu/mnuSelectLanguage", "utl/utlgame", "unk/TskMsgMan"]
PADS = [2, 12, 16]                       # seeds of pad(): each changed code with the stock compiler


def pad(seed):
    """1-30 `extern int z...;` lines, the same for a seed on every host."""
    r = random.Random(seed)
    chars = "abcdefghijklmnopqrstuvwxyz_0123456789"
    return "".join("extern int z%s;\n" % "".join(r.choice(chars) for _ in range(r.randint(2, 24)))
                   for _ in range(r.randint(1, 30)))


def game_files():
    names = sorted(p.relative_to(ROOT / "src").with_suffix("").as_posix()
                   for p in (ROOT / "src").rglob("*.cpp"))
    return [n for n in names if not n.startswith("port/") and configure.toolchain(n)[0] == configure.COMPILER]


def functions(asm):
    """{function: its lines} of one .s (.ent ... .end)."""
    out, cur = {}, None
    for ln in asm.splitlines():
        m = re.match(r"\s*\.ent\s+(\S+)", ln)
        if m:
            cur = m.group(1)
            out[cur] = []
        elif cur is not None:
            out[cur].append(ln)
            if re.match(r"\s*\.end\s+", ln):
                cur = None
    return out


def compile_s(name, out, extra, compiler):
    cmd = configure.compile_cmd(name, f"{name}.cpp", str(out), extra, compiler)
    cmd = cmd.replace(f" -c {name}.cpp ", f" -S {name}.cpp ")
    r = subprocess.run(cmd, shell=True, cwd=ROOT / "src", capture_output=True, text=True)
    return r.returncode == 0 and out.exists(), r.stdout + r.stderr


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="files as in config/splits.tsv (default: the canary list)")
    ap.add_argument("--all", action="store_true", help="every game file compiled by ee-gcc 2.96")
    ap.add_argument("--pads", type=int, nargs="*", default=PADS, help="seeds of the pad headers")
    ap.add_argument("--compiler", help="another ee-gcc 2.96 id, e.g. ee-gcc2.96-stock (to see it fail)")
    ap.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4)
    a = ap.parse_args()
    files = game_files() if a.all else [f.removeprefix("src/").removesuffix(".cpp") for f in a.files] or FILES

    out_dir = Path(OUT)  # main runs inside the Linux image
    shutil.rmtree(out_dir, ignore_errors=True)
    out_dir.mkdir(parents=True)
    pads = {}
    for s in a.pads:
        pads[s] = out_dir / f"pad_{s}.h"
        pads[s].write_text(pad(s))
    jobs = []
    for f in files:
        for mode, flag in (("norm", ""), ("nm", "-DNON_MATCHING")):
            for s in [None, *a.pads]:
                extra = flag + (f" -include {pads[s]}" if s is not None else "")
                tag = "base" if s is None else f"p{s:03d}"   # same length: the -o path is interned too
                jobs.append((f, mode, tag, out_dir / mode / tag / f"{f.replace('/', '__')}.s", extra))
    for *_, out, _ in jobs:
        out.parent.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda j: compile_s(j[0], j[3], j[4], a.compiler), jobs))

    failed, changed = [], []
    asm = {}
    for (f, mode, tag, out, _), (ok, err) in zip(jobs, res):
        if not ok:
            failed.append(f"{f} {mode} {tag}: {err.strip().splitlines()[-1] if err.strip() else 'no output'}")
        else:
            asm[f, mode, tag] = functions(out.read_text())
    for f in files:
        for mode in ("norm", "nm"):
            base = asm.get((f, mode, "base"))
            if base is None:
                continue
            for s in a.pads:
                other = asm.get((f, mode, f"p{s:03d}"))
                if other is None:
                    continue
                diff = sorted(k for k in base.keys() | other.keys() if base.get(k) != other.get(k))
                changed += [f"{f} {mode} pad {s}: {fn}" for fn in diff]
    for ln in failed:
        print(f"compile failed: {ln}")
    for ln in changed:
        print(f"changed: {ln}")
    if not failed and not any(asm.values()):
        failed.append("no function in any output (is this the ror-build image?)")
    text, code = summary(len(files), len(a.pads), len(changed), len(failed), len(jobs))
    print(text)
    if code == 0:
        shutil.rmtree(OUT, ignore_errors=True)
    sys.exit(code)


def summary(n_files, n_pads, n_changed, n_failed, n_jobs):
    """(last line, exit status). A failed compile means the comparison did
    not happen for that file, so it is never reported as "no change"."""
    head = f"{n_files} files x 2 modes x {n_pads} pads"
    if n_failed:
        return (f"{head}: CHECK NOT RUN for {n_failed} of {n_jobs} compiles (they failed); "
                f"{n_changed} functions changed among the rest", 2)
    if n_changed:
        return f"{head}: {n_changed} functions changed (FAIL)", 1
    return f"{head}: 0 functions changed (OK)", 0


if __name__ == "__main__":
    main()
