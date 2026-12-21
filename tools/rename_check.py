#!/usr/bin/env python3
"""Check a rename-only series without a full build per commit.

    tools/.venv/bin/python tools/rename_check.py BASE..HEAD

A rename changes symbol names in the symbol lists (symbols/symbol_addrs.txt,
config/symbol_addrs_manual.txt) but not the code bytes. Build the base tree's
.s once, apply the address-keyed rename map (the name each address had at
BASE vs HEAD) to it, and compare with each commit's .s: any difference beyond
the renames means a rename also changed code (for example g++ emitting a
linkonce copy of an inline constructor), caught before a full build. Exits
non-zero on the first difference.

The comparison is a small pure core (parse_symbols, rename_map, apply_renames,
same_after_rename); the unit test drives it with fake symbol lists and .s
text, no compiler.
"""
import argparse
import difflib
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import configure  # noqa: E402
import match  # noqa: E402

SYM_LINE = re.compile(r"^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
SYMBOL_FILES = ("symbols/symbol_addrs.txt", "config/symbol_addrs_manual.txt")


def parse_symbols(text):
    """{name: address} of a symbol list (last wins, as splat)."""
    out = {}
    for line in text.splitlines():
        m = SYM_LINE.match(line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def rename_map(base, head):
    """({old_name: new_name}, [error lines]) keyed by address: for every
    address present in both lists whose name changed. An address with two
    names on either side is a collision (what `merge=union` can leave), an
    error, not a rename."""
    base_names, head_names = {}, {}
    for n, a in base.items():
        base_names.setdefault(a, []).append(n)
    for n, a in head.items():
        head_names.setdefault(a, []).append(n)
    renames, errors = {}, []
    for a in sorted(base_names.keys() | head_names.keys()):
        old = sorted(set(base_names.get(a, [])))
        new = sorted(set(head_names.get(a, [])))
        if len(old) > 1 or len(new) > 1:
            errors.append(f"0x{a:X}: " + ", ".join(old) + " -> " + ", ".join(new))
        elif old and new and old[0] != new[0]:
            renames[old[0]] = new[0]
    return renames, errors


def apply_renames(s_text, renames):
    """The .s text with each old symbol name replaced by its new name,
    whole-name (func_XXX does not touch func_XXX1)."""
    out = s_text
    for old, new in sorted(renames.items(), key=lambda kv: -len(kv[0])):
        out = re.sub(r"(?<![\w.$])" + re.escape(old) + r"(?![\w.$])", new, out)
    return out


def same_after_rename(base_s, head_s, renames):
    """(bool, [diff lines]) whether renaming base_s by renames yields head_s."""
    renamed = apply_renames(base_s, renames)
    if renamed == head_s:
        return True, []
    return False, list(difflib.unified_diff(renamed.splitlines(), head_s.splitlines(),
                                            "renamed-base", "head", lineterm=""))


def files_all():
    return sorted(p.relative_to(ROOT / "src").with_suffix("").as_posix()
                  for p in (ROOT / "src").rglob("*.cpp"))


def git_show(rev, path):
    r = subprocess.run(["git", "show", f"{rev}:{path}"], cwd=ROOT, capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else ""


def compile_tree_s(src_root):
    """{name: -S text} of every src/<name>.cpp under src_root, compiled as the
    build does (one docker run, like tools/inline_asm_check.py)."""
    names = sorted(p.relative_to(src_root / "src").with_suffix("").as_posix()
                   for p in (src_root / "src").rglob("*.cpp"))
    script = ["set -u", "cd /work/src"]
    for n in names:
        cmd = configure.compile_cmd(n, n + ".cpp", "-", "")
        script.append(f"echo '@@@ {n}'; {cmd.replace(' -c ', ' -S ')} 2>/dev/null || echo '@@@FAIL {n}'")
    r = subprocess.run([match.docker(), "run", "--rm", *match.image_args(), "sh", "-c", "\n".join(script)],
                       capture_output=True, text=True, errors="replace")
    out, cur, failed = {}, None, []
    for line in r.stdout.splitlines():
        if line.startswith("@@@FAIL "):
            failed.append(line[8:])
        elif line.startswith("@@@ "):
            cur = line[4:]
            out[cur] = []
        elif cur is not None:
            out[cur].append(line)
    if failed:
        sys.exit("could not compile with -S: " + ", ".join(failed))
    return {k: "\n".join(v) for k, v in out.items()}


def tree_at(rev):
    """A temp dir holding src/ and include/ of rev (git archive); caller
    removes it. The compile server image needs the tree under a dir that
    still lets __FILE__ keep its relative path."""
    d = Path(tempfile.mkdtemp(prefix="rename_check."))
    for sub in ("src", "include"):
        r = subprocess.run(["git", "archive", rev, sub], cwd=ROOT, capture_output=True, check=True).stdout
        subprocess.run(["tar", "x", "-C", str(d)], input=r, check=True)
    return d


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("range", help="git range BASE..HEAD")
    ap.add_argument("--no-build", action="store_true",
                    help="do not compile; just print the rename map and any collision")
    a = ap.parse_args()
    m = re.fullmatch(r"([^.]+)\.\.(.+)", a.range)
    if not m:
        sys.exit("range must be BASE..HEAD")
    base, head = m.group(1), m.group(2)
    base_syms, head_syms = {}, {}
    for rel in SYMBOL_FILES:
        base_syms.update(parse_symbols(git_show(base, rel)))
        head_syms.update(parse_symbols(git_show(head, rel)))
    renames, errors = rename_map(base_syms, head_syms)
    for e in errors:
        print("rename map collision: " + e)
    if errors:
        sys.exit(1)
    if not renames:
        print("no renames between the two revisions")
        return
    print(f"{len(renames)} renames:")
    for old, new in sorted(renames.items()):
        print(f"  {old} -> {new}")
    if a.no_build:
        return
    # Build the base tree's .s once, then each commit's, and compare each
    # against the base with the cumulative rename map applied.
    base_dir = tree_at(base)
    try:
        base_s = compile_tree_s(base_dir)
    finally:
        shutil.rmtree(base_dir, ignore_errors=True)
    commits = subprocess.run(["git", "rev-list", f"{base}..{head}"], cwd=ROOT,
                             capture_output=True, text=True, check=True).stdout.split()
    bad = 0
    for rev in commits:
        rev_syms = {}
        for rel in SYMBOL_FILES:
            rev_syms.update(parse_symbols(git_show(rev, rel)))
        rmap, errs = rename_map(base_syms, rev_syms)
        d = tree_at(rev)
        try:
            rev_s = compile_tree_s(d)
        finally:
            shutil.rmtree(d, ignore_errors=True)
        for name in sorted(base_s.keys() | rev_s.keys()):
            ok, diff = same_after_rename(base_s.get(name, ""), rev_s.get(name, ""), rmap)
            if not ok:
                bad += 1
                print(f"{rev[:10]} {name}: renamed base differs from the commit's .s")
                print("\n".join(diff[:12]))
        if errs:
            for e in errs:
                print(f"{rev[:10]}: " + e)
            bad += 1
    print(f"rename check: {len(commits)} commit(s), {bad} difference(s)")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
