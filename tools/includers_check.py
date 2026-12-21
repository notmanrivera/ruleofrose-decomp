#!/usr/bin/env python3
"""Before a commit: every file including a header you changed must still match.

    tools/.venv/Scripts/python.exe tools/includers_check.py          # headers changed vs the main branch
    tools/.venv/Scripts/python.exe tools/includers_check.py src/mag/magscene.h ...

The merge (tools/merge_worker.sh) checks every .cpp that includes a touched
header, directly or through other headers, and refuses the batch when one
no longer matches. On 2026-12-01 a worker's change to mag/magscene.h broke
unk/DisplayMessage and the whole batch came back: this runs the same check
in the worker's worktree before it commits (tools/work.py --done runs it
when a header changed). Exit status 1 when a file does not match.

    tools/.venv/bin/python tools/includers_check.py --list include/sdk/string.h   # only print the includers

The include graph here is the one tools/verify_change.py, tools/merge_worker.sh
and tools/verify_head.sh use: "..." and <...> includes, resolved like the
compiler does (next to the including file, then src/, then include/), so
`#include <sdk/string.h>` and `#include "sndman.h"` inside snd/ count too.
"""
import contextlib
import io
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True).stdout


def changed_headers():
    """src/ and include/ headers changed in the working tree or in commits
    not yet on the main checkout's branch."""
    main = git("rev-parse", "--path-format=absolute", "--git-common-dir").strip()
    base_branch = subprocess.run(["git", "-C", str(Path(main).parent), "branch", "--show-current"],
                                 capture_output=True, text=True).stdout.strip() or "HEAD"
    base = git("merge-base", "HEAD", base_branch).strip() or "HEAD"
    names = set(git("diff", "--name-only", base).split()) | set(git("diff", "--name-only").split())
    return sorted(n for n in names if re.match(r"^(src|include)/.*\.h$", n))


def repo_path(h):
    """src/... or include/... for a header named with or without its top directory."""
    if h.startswith(("src/", "include/")):
        return h
    return next((f"{d}/{h}" for d in ("src", "include") if (ROOT / d / h).is_file()), f"src/{h}")


def resolve(name, where):
    """The repo path an #include of name in file where refers to (None: a system header)."""
    for cand in (where.parent / name, ROOT / "src" / name, ROOT / "include" / name):
        if cand.is_file():
            return cand.resolve().relative_to(ROOT.resolve()).as_posix()
    return None


def includers(headers):
    """.cpp files under src/ (names without src/ and .cpp) including any of the
    headers, directly or through other headers."""
    graph = {}
    for p in [p for d in ("src", "include") for p in (ROOT / d).rglob("*") if p.suffix in (".h", ".cpp")]:
        rel = p.relative_to(ROOT).as_posix()
        for name in INCLUDE.findall(p.read_text(encoding="utf8", errors="replace")):
            target = resolve(name, p)
            if target:
                graph.setdefault(target, set()).add(rel)
    seen, todo, users = set(), [repo_path(h) for h in headers], set()
    while todo:
        for f in graph.get(todo.pop(), ()):
            if f not in seen:
                seen.add(f)
                (users.add(f[4:-4]) if f.endswith(".cpp") else todo.append(f))
    return sorted(users)


def verdict(name, compare=None):
    """(whether the file matches, the report's last line) from tools/match.py's
    compare(), the same result match.py exits on. Never a scrape of its output:
    fix_hi16 prints its notes to stderr after the report when it repairs a
    lui, and the last line of stdout+stderr is then a note, not the verdict."""
    import match
    compare = match.compare if compare is None else compare
    try:
        with contextlib.redirect_stderr(io.StringIO()):
            ok, lines = compare(name)
    except match.CompileError as e:
        msg = [ln for ln in str(e).strip().splitlines() if ln.strip()]
        return False, f"compile error: {msg[-1] if msg else type(e).__name__}"
    return ok, (lines[-1] if lines else "?")


def main():
    args = sys.argv[1:]
    if args[:1] == ["--list"]:
        print("\n".join(includers(args[1:])))
        return 0
    headers = args or changed_headers()
    if not headers:
        print("no header changed")
        return 0
    users = includers(headers)
    print(f"{len(headers)} header(s) changed: {', '.join(headers)}; {len(users)} file(s) include them")
    bad = []
    for name in users:
        ok, detail = verdict(name)
        print(f"  {name}: {'OK' if ok else 'MISMATCH: ' + detail[:100]}")
        if not ok:
            bad.append(name)
    if bad:
        print(f"NOT READY: {len(bad)} file(s) no longer match: {', '.join(bad)} (the merge would refuse the batch)")
        return 1
    print("all match")
    return 0


if __name__ == "__main__":
    sys.exit(main())
