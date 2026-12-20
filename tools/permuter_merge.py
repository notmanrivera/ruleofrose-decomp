"""Transactional promotion of permuter patches in the coordinator checkout."""
import os
import re
import subprocess
import sys
import time
from pathlib import Path


def run(root, *args):
    return subprocess.run(args, cwd=root, capture_output=True, text=True, errors="replace")


def object_ok(result, fn):
    return (result.returncode == 0 and any(line.startswith(("OK: object matches", "OK: whole object matches"))
                                         for line in result.stdout.splitlines())
            and bool(re.search(rf"^  0x[0-9A-F]+ {re.escape(fn)}\s+0x[0-9a-f]+\s+MATCH\s*$", result.stdout, re.M)))


def verify_sources(root, name, fn, files):
    """Recheck a candidate in real source paths and restore them afterwards."""
    saved = {rel: (root / rel).read_bytes() for rel in files}
    try:
        for rel, text in files.items():
            (root / rel).write_text(text, encoding="utf8", newline="\n")
        return object_ok(run(root, sys.executable, "tools/match.py", name, "--all"), fn)
    finally:
        for rel, data in saved.items():
            (root / rel).write_bytes(data)


def patch_paths(patch):
    text = patch.read_text(encoding="utf8")
    paths = re.findall(r"^\+\+\+ b/([^\n]+)$", text, re.M)
    before = re.findall(r"^--- a/([^\n]+)$", text, re.M)
    if (not paths or before != paths or re.search(r"^(?:---|\+\+\+) /dev/null$", text, re.M)
            or any(not re.fullmatch(r"(?:src|include)/[\w./-]+\.(?:cpp|h)", p)
                   or ".." in Path(p).parts for p in paths)):
        raise ValueError("patch contains unsupported paths")
    return sorted(set(paths))


def merge(root, patch, name, fn, moves, finder="Triborg (tools/shape_perm.py)"):
    """Apply under the same lock as merge_worker.sh. All verification runs
    against real source in root; any failure restores the affected files.
    A stale patch or dirty coordinator checkout is left for review."""
    root, patch = Path(root), Path(patch).resolve()
    try:
        paths = patch_paths(patch)
    except ValueError as e:
        return str(e)
    main = f"src/{name}.cpp"
    if main not in paths:
        return "patch lacks target source"
    lock = root / "build/workers/merge.lock"
    lock.parent.mkdir(parents=True, exist_ok=True)
    def stopping():
        return os.environ.get("ROR_PERMUTERS_MANAGED") and (lock.parent / "PERMUTERS_OFF").exists()
    while True:
        if stopping():
            return "permuters stopped"
        try:
            lock.mkdir()
            break
        except FileExistsError:
            time.sleep(10)
    saved = {}
    committed = built = False
    try:
        (lock / "owner").write_text(f"{finder} process {os.getpid()}\n", encoding="utf8")
        if stopping() or (lock.parent / "BUILD_FAILED").exists():
            return "permuters stopped or a previous build failed"
        status = run(root, "git", "status", "--porcelain", "--untracked-files=no")
        if status.returncode or status.stdout.strip():
            return "coordinator checkout is dirty"
        if run(root, "git", "apply", "--check", str(patch)).returncode:
            return "patch does not apply to coordinator checkout"
        saved = {p: (root / p).read_bytes() for p in paths}
        if run(root, "git", "apply", str(patch)).returncode:
            return "patch application failed"
        py = sys.executable
        if run(root, py, "tools/match.py", "--server", "start").returncode:
            return "compile server failed"
        result = run(root, py, "tools/match.py", name, "--all")
        if not object_ok(result, fn):
            return "object verification failed"
        headers = [p for p in paths if p.endswith(".h")]
        files = [p[4:-4] for p in paths if p.endswith(".cpp")]
        if headers:
            users = run(root, py, "tools/includers_check.py", "--list", *headers)
            if users.returncode:
                return "include graph failed"
            files = sorted(set(files + users.stdout.split()))
        for other in files:
            if other != name and run(root, py, "tools/match.py", other).returncode:
                return f"object verification failed for {other}"
        for script, args in (("rules_check.py", files + headers), ("host_check.py", files)):
            if run(root, py, f"tools/{script}", *args).returncode:
                return f"{script} failed"
        ok = root / "build/ok"
        ok.unlink(missing_ok=True)
        built = True
        if run(root, "sh", "tools/dock", "ninja").returncode or not ok.exists():
            return "full build failed"
        message = f"{name}: {fn}\n\nTechnique: {moves or 'saved attempt recheck'}\n\nFound by {finder}"
        result = run(root, "git", "commit", "--only", "-m", message, "--", *paths)
        if result.returncode:
            return "commit failed"
        committed = True
        return "merged"
    finally:
        try:
            if not committed:
                for p, data in saved.items():
                    (root / p).write_bytes(data)
                if built:
                    (root / "build/ok").unlink(missing_ok=True)
                    if run(root, "sh", "tools/dock", "ninja").returncode or not (root / "build/ok").exists():
                        (lock.parent / "BUILD_FAILED").write_text("Permuter rollback build failed\n", encoding="utf8")
        finally:
            (lock / "owner").unlink(missing_ok=True)
            lock.rmdir()
