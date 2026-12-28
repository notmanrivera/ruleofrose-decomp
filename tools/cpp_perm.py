#!/usr/bin/env python3
"""Pilot: run cpp_permuter (CriminalRETeam, C++ aware, MIT) on one
NON_MATCHING attempt with ee-gcc 2.96, inside the ror-build container.

    tools/.venv/Scripts/python.exe tools/cpp_perm.py unk/SctLayer effWater3NewRipple --minutes 20
    ... --check-parse          only check that cpp_permuter parses the attempt

Needs build/cpp_permuter/cpp_permuter.bin (a static Linux build, see
notes/research/cpp-permuter-pilot.md). The attempt is spliced in place of
its INCLUDE_ASM in a copy of src/ under the container's /tmp; the target
object is the same file compiled as is (the function's INCLUDE_ASM: the
game's bytes); tools/cpp_perm_score.py scores. Results are copied to
build/cpp_perm/<function>/ (permuter_out/output-<score>-<n>/). A score of 0
is a lead, not a match: apply it and check with match.py.
"""
import argparse
import json
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import configure  # noqa: E402
import regalloc_triage  # noqa: E402


# Pass weights from R28 (notes/research/R28-smoke-yield.md): remove_stmt only
# finds false bests (an uninitialised local); the VC6-oriented passes cannot
# matter with gcc 2.96; the passes behind every hit so far get more turns.
WEIGHTS = {"remove_stmt": 0,
           **{p: 1 for p in ("inequalities", "locals_to_array", "named_op", "use_getter", "cast_operand")},
           **{p: 6 for p in ("move_stmt", "reorder_saves", "reuse_local", "split_local", "bool_return",
                             "inline_local", "sink_decl", "hoist_decl", "chain_assign")}}


def save_summary(out, name, fn, returncode=None):
    scores = [int(p.name.split("-")[1]) for p in (out / "permuter_out").glob("output-*-*")
              if p.name.split("-")[1].isdigit() and (p / "source.cpp").is_file()]
    (out / "summary.json").write_text(json.dumps(dict(file=name, function=fn, returncode=returncode,
                                                      best=min(scores, default=None), outputs=len(scores)), indent=2) + "\n",
                                    encoding="utf8")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name")
    ap.add_argument("function")
    ap.add_argument("--minutes", type=float, default=20)
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--check-parse", action="store_true")
    ap.add_argument("--extra", default="", help="more cpp_permuter options")
    ap.add_argument("--all-passes", action="store_true", help="cpp_permuter's default weights (no WEIGHTS)")
    ap.add_argument("--source", help="full source file to use as the starting attempt (handoff from a closer)")
    ap.add_argument("--fname", help="function name cpp_permuter must find (default: detect it)")
    a = ap.parse_args()
    text = (ROOT / "src" / f"{a.name}.cpp").read_text(encoding="utf8")
    m = None if a.source else next((m for m in regalloc_triage.NM.finditer(text) if m.group(2) == a.function), None)
    if not a.source and not m:
        sys.exit(f"{a.name}: no NON_MATCHING attempt of {a.function}")
    # the name cpp_permuter must find: Class::method or the free function's
    # name. The block may start with helper structs and declarations: take
    # the head of the last top-level definition (a line ending in ')' or
    # 'const', followed by '{' at column 0)
    if a.source:
        sp = Path(a.source)
        if not sp.is_absolute():
            sp = ROOT / a.source
        if not sp.exists():
            sp = Path("/work") / a.source
        blk = sp.read_text(encoding="utf8", errors="replace")
    else:
        blk = m.group(1)
    strip = lambda h: re.sub(r"\b(?:asm|__asm__|__attribute__|throw)\s*\((?:[^()]|\([^()]*\))*\)", "", h)
    names = []
    for d in re.finditer(r"(?m)^([^\s#/}][^;{}]*?)[ \t]*\{[ \t]*$", strip(blk)):
        hdr = d.group(1)
        if hdr.lstrip().startswith(("namespace", "struct", "class", "enum", "extern \"C\" {")):
            continue
        f = re.findall(r"([A-Za-z_~][\w:~]*)\s*\(", hdr)
        if f and f[0] not in ("if", "while", "for", "switch", "return", "sizeof"):
            names.append(f[0])
    short = a.function.split("__")[0] if "__" in a.function and not a.function.startswith("func_") else a.function
    fname = a.fname or next((n for n in reversed(names) if short in n), names[-1] if names else None)
    if not fname:
        sys.exit(f"{a.name} {a.function}: could not find the function's name in its attempt")
    out = ROOT / "build" / "cpp_perm" / a.function
    out.mkdir(parents=True, exist_ok=True)
    pilot = out / "attempt.cpp"
    pilot.write_text(blk if a.source else text[:m.start()] + m.group(1) + text[m.end():], encoding="utf8", newline="\n")
    compiler, flags = configure.toolchain(a.name)
    extra_def = " -DINCLUDE_ASM_WORDS" if compiler != configure.COMPILER else ""
    rel = f"{a.name}.cpp"
    # no cd: {obj} is relative to cpp_permuter's directory
    absflags = flags.replace("-I. ", "-I/tmp/cp/src ").replace("-I../include", "-I/tmp/cp/include").replace("-Wa,-I..", "-Wa,-I/tmp/cp")
    compile_cmd = f"ee-cc {compiler} {absflags}{extra_def} -I{{dir}} -c {{src}} -o {{obj}}"
    score_cmd = f"python3 /work/tools/cpp_perm_score.py {{obj}} /tmp/cp/target.o {a.function}"
    weights = [] if a.all_passes else [x for k, v in WEIGHTS.items() for x in ("--weight", f"{k}={v}")]
    perm = ["/work/build/cpp_permuter/cpp_permuter.bin", "-s", f"/tmp/cp/src/{rel}", "-f", fname,
            "-c", compile_cmd, "--score-cmd", score_cmd, "-j", str(a.jobs), "--keep-ties",
            *weights, *shlex.split(a.extra)]
    if a.check_parse:
        perm = ["/work/build/cpp_permuter/cpp_permuter.bin", "--check-parse", f"/tmp/cp/src/{rel}"]
    dest = f"/work/build/cpp_perm/{a.function}"
    script = f"""set -e
rm -rf /tmp/cp && mkdir -p /tmp/cp/asm/nonmatchings /tmp/cp/out
cp -r /work/src /work/include /tmp/cp/
mkdir -p /tmp/cp/asm/nonmatchings/{Path(a.name).parent.as_posix()}
cp -r /work/asm/nonmatchings/{a.name} /tmp/cp/asm/nonmatchings/{Path(a.name).parent.as_posix()}/
[ -d /work/asm/data ] && cp -r /work/asm/data /tmp/cp/asm/ || true
cd /tmp/cp/src && ee-cc {compiler} {flags}{extra_def} -c {rel} -o /tmp/cp/target.o
cp {dest}/attempt.cpp /tmp/cp/src/{rel}
cd /tmp/cp/src && ee-cc {compiler} {flags}{extra_def} -c {rel} -o /tmp/cp/base.o
echo "base: $(python3 /work/tools/cpp_perm_score.py /tmp/cp/base.o /tmp/cp/target.o {a.function})"
cd /tmp/cp/out
# Keep a copy on the host throughout the run, including when a queue is
# stopped before the timeout finishes. The compiler still works in /tmp.
sync_outputs() {{
    if [ -d /tmp/cp/out/permuter_out ]; then
        mkdir -p {dest}/permuter_out
        cp -r /tmp/cp/out/permuter_out/. {dest}/permuter_out/
    fi
}}
(while :; do sleep 5; sync_outputs || true; done) &
sync_pid=$!
finish() {{ kill "$sync_pid" 2>/dev/null || true; sync_outputs; }}
trap finish EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
rc=0; timeout {int(a.minutes * 60)} {' '.join(shlex.quote(x) for x in perm)} > {dest}/permuter.log 2>&1 || rc=$?
cat {dest}/permuter.log
echo "cpp_permuter exit $rc"
sync_outputs
"""
    (out / "run.sh").write_text(script, encoding="utf8", newline="\n")
    save_summary(out, a.name, a.function)
    run_sh = f"/work/build/cpp_perm/{a.function}/run.sh"
    if ROOT == Path("/work") and Path("/work/tools/cpp_perm.py").exists():
        r = subprocess.run(["sh", run_sh], cwd=ROOT)          # native container (no docker inside)
    elif os.environ.get("ROR_SMOKE_CONTAINER"):
        import match
        r = subprocess.run([match.docker(), "run", "--rm", "--name", os.environ["ROR_SMOKE_CONTAINER"],
                            *match.image_args(), "sh", run_sh], cwd=ROOT)
    else:
        r = subprocess.run(["sh", str(ROOT / "tools/dock"), "sh", run_sh], cwd=ROOT)
    save_summary(out, a.name, a.function, r.returncode)
    sys.exit(r.returncode)


if __name__ == "__main__":
    main()
