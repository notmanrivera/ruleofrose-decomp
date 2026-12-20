#!/usr/bin/env python3
"""Recheck the saved NON_MATCHING drafts without changing their code.

One compile per file for discovery. --apply promotes candidates only after
the normal build of the real source file passes match.py. Results are saved
after each file; --retry invalidates the discovery cache.
"""
import argparse
import difflib
import csv
import hashlib
import re
import subprocess
from pathlib import Path

import match
import permuter_merge as pm
from regalloc_triage import NM

ROOT = match.ROOT
COLS = ("file", "function", "fingerprint", "status", "result")
ROW = re.compile(r"^  0x[0-9A-F]+ (\S+)\s+0x[0-9a-f]+\s+(.*)$")


def promote(text, symbols):
    return NM.sub(lambda m: m.group(1) if m.group(2) in symbols else m.group(), text)


def fingerprint():
    # Headers and the compiler/matching configuration can change a draft
    # without changing its source. Hash them once for the entire sweep.
    h = hashlib.sha256()
    for folder, pattern in (("src", "*.h"), ("include", "*"), ("config", "*"),
                            ("docker", "*"), ("symbols", "*")):
        for p in sorted((ROOT / folder).rglob(pattern)):
            if p.is_file():
                h.update(p.relative_to(ROOT).as_posix().encode() + b"\0" + p.read_bytes())
    for rel in ("tools/match.py", "tools/configure.py", "tools/fix_hi16.py", "tools/nm_recheck.py"):
        h.update((ROOT / rel).read_bytes())
    for rel in ("build/SLUS_214.48.rom", "build/SLUS_214.48.map"):
        p = ROOT / rel
        if p.exists():
            h.update(str(p.stat().st_mtime_ns).encode())
    # A compiler rebuild may change the image without a source revision.
    image = subprocess.run([match.docker(), "inspect", "-f", "{{.Image}}", match.SERVER], capture_output=True)
    if image.returncode:
        image = subprocess.run([match.docker(), "image", "inspect", "-f", "{{.Id}}", "ror-build"], capture_output=True)
    h.update(image.stdout)
    return h.digest()


def check_file(name, src, stamp, cached, apply=False):
    original = src.read_bytes()
    text = src.read_text(encoding="utf8")
    symbols = {m.group(2) for m in NM.finditer(text)}
    key = hashlib.sha256(stamp + original).hexdigest()
    rows = {r["function"]: dict(r) for r in cached if r["fingerprint"] == key and r["status"] != "compile error"}
    if not symbols <= rows.keys():
        trial = ROOT / "build/nm_recheck" / f"{name}.cpp"
        trial.parent.mkdir(parents=True, exist_ok=True)
        trial.write_text(promote(text, symbols), encoding="utf8", newline="\n")
        try:
            _, report = match.compare(name, source=trial)
            statuses = {m.group(1): m.group(2) for line in report if (m := ROW.match(line))}
            original = match.original_functions(name)
            if original is not None and len(original) != len(statuses):
                # An extra helper changes match.py's positional mapping. Do
                # not let that hide a matching draft later in the object.
                statuses = dict.fromkeys(symbols, "bulk inconclusive")
        except match.CompileError as e:
            print(f"{name}: bulk compile failed: {str(e)[:200]}")
            statuses = dict.fromkeys(symbols, "compile error")
        finally:
            trial.unlink(missing_ok=True)
        rows = {fn: dict(file=name, function=fn, fingerprint=key,
                         status=statuses.get(fn, "missing"), result="candidate" if statuses.get(fn) == "MATCH" else "")
                for fn in symbols}
    # A bulk compile can move data or other functions. Prove each
    # promotion independently with every remaining draft guarded. Only
    # candidates (or drafts in a failed bulk compile) cost a second compile.
    trial = ROOT / "build/nm_recheck" / f"{name}.cpp"
    for fn in sorted(symbols):
        row = rows[fn]
        if row["status"] not in ("MATCH", "compile error", "bulk inconclusive") or (not apply and row["result"] == "object matches"):
            continue
        accepted = False
        before = src.read_text(encoding="utf8")
        after = promote(before, {fn})
        try:
            # Always proven on a private copy: src/ is written only by
            # permuter_merge (lock, whole object, rules/host check, full
            # build, commit, rollback), like every other permuter route.
            trial.parent.mkdir(parents=True, exist_ok=True)
            trial.write_text(after, encoding="utf8", newline="\n")
            ok, report = match.compare(name, source=trial)
            row["status"] = next((m.group(2) for line in report if (m := ROW.match(line)) and m.group(1) == fn), "missing")
            accepted = ok and row["status"] == "MATCH"
            row["result"] = "object matches" if accepted else "object verification failed"
        except match.CompileError:
            row["status"] = "compile error"
            row["result"] = "object compile failed"
        finally:
            trial.unlink(missing_ok=True)
        if apply and accepted:
            rel = f"src/{name}.cpp"
            patch = ROOT / "build/nm_recheck" / f"{name.replace('/', '_')}.{fn}.patch"
            patch.write_text("".join(difflib.unified_diff(before.splitlines(True), after.splitlines(True),
                                                          f"a/{rel}", f"b/{rel}")), encoding="utf8", newline="\n")
            verdict = pm.merge(ROOT, patch, name, fn, "saved attempt recheck", "nm_recheck (tools/nm_recheck.py)")
            row["result"] = "promoted" if verdict == "merged" else f"not promoted: {verdict}"
    return [rows[fn] for fn in sorted(symbols)]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("files", nargs="*", help="file names or directory prefixes")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--retry", action="store_true")
    a = ap.parse_args()
    out = ROOT / "build/nm_recheck.tsv"
    out.parent.mkdir(parents=True, exist_ok=True)
    rows = []
    if out.exists() and not a.retry:
        with out.open(encoding="utf8", newline="") as f:
            rows = list(csv.DictReader(f, delimiter="\t"))
    if not match.server_up():
        match.server("start")
    stamp = fingerprint()
    for src in sorted((ROOT / "src").rglob("*.cpp")):
        name = src.relative_to(ROOT / "src").with_suffix("").as_posix()
        if a.files and not any(name == f or name.startswith(f.rstrip("/") + "/") for f in a.files):
            continue
        if not NM.search(src.read_text(encoding="utf8")):
            continue
        current = check_file(name, src, stamp, [r for r in rows if r["file"] == name], a.apply)
        # Keep already-promoted results when later runs revisit the file's
        # remaining guarded attempts.
        functions = {r["function"] for r in current}
        rows = [r for r in rows if r["file"] != name or
                (r["result"] == "promoted" and r["function"] not in functions)] + current
        tmp = out.with_suffix(".tmp")
        with tmp.open("w", encoding="utf8", newline="") as f:
            writer = csv.DictWriter(f, COLS, delimiter="\t", lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)
        tmp.replace(out)
        for r in current:
            if r["status"] == "MATCH":
                print(f"{name} {r['function']}: {r['result']}", flush=True)


if __name__ == "__main__":
    main()
