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


def pid_alive(owner):
    """Whether the process named in a lock's owner line still runs: True,
    False, or None when the line names none. merge_worker.sh writes a Git Bash
    pid; Python holders write their Windows pid and say "(windows)"."""
    m = re.search(r"\b(?:pid|process) (\d+)", owner or "")
    if not m:
        return None
    pid = int(m.group(1))
    if os.name == "nt" and ("(windows)" in owner or " process " in owner):
        import ctypes
        k = ctypes.windll.kernel32
        h = k.OpenProcess(0x1000, False, pid)          # PROCESS_QUERY_LIMITED_INFORMATION
        if not h:
            return False
        code = ctypes.c_ulong()
        k.GetExitCodeProcess(h, ctypes.byref(code))
        k.CloseHandle(h)
        return code.value == 259                       # STILL_ACTIVE
    if os.name == "nt":
        r = subprocess.run(["sh", "-c", f"ps -p {pid}"], capture_output=True)
        return r.returncode == 0
    try:
        os.kill(pid, 0)
        return True
    except ProcessLookupError:
        return False
    except PermissionError:
        return True


def acquire(lock, who, stopping=lambda: False, log=print):
    """Take build/workers/merge.lock (a directory, shared with merge_worker.sh).
    A holder whose process is gone is taken over; a live one is waited for,
    with a note every 30 min (never a silent wait). Returns False if stopping()."""
    lock.parent.mkdir(parents=True, exist_ok=True)
    waited = 0
    while True:
        if stopping():
            return False
        try:
            lock.mkdir()
            (lock / "owner").write_text(f"{who} pid {os.getpid()} since {time.strftime('%Y-%m-%d %H:%M:%S')} (windows)\n"
                                        if os.name == "nt" else
                                        f"{who} pid {os.getpid()} since {time.strftime('%Y-%m-%d %H:%M:%S')}\n",
                                        encoding="utf8")
            return True
        except FileExistsError:
            pass
        try:
            owner = (lock / "owner").read_text(encoding="utf8", errors="replace").strip()
        except OSError:
            owner = ""
        if owner and pid_alive(owner) is False:
            stale = lock.with_name(f"{lock.name}.stale.{os.getpid()}")
            try:
                lock.rename(stale)
            except OSError:
                continue
            moved = ""
            try:
                moved = (stale / "owner").read_text(encoding="utf8", errors="replace").strip()
            except OSError:
                pass
            if moved == owner:
                log(f"stale merge lock ({owner}): taken over")
                import shutil
                shutil.rmtree(stale, ignore_errors=True)
            else:                                      # another waiter took it meanwhile
                try:
                    stale.rename(lock)
                except OSError:
                    import shutil
                    shutil.rmtree(stale, ignore_errors=True)
            continue
        time.sleep(10)
        waited += 10
        if waited % 1800 == 0:
            log(f"still waiting for the merge lock ({waited // 60} min): {owner or '?'}")


def release(lock):
    (lock / "owner").unlink(missing_ok=True)
    try:
        lock.rmdir()
    except OSError:
        pass


def verify_sources(root, name, fn, files, who="permuter verification"):
    """Recheck a candidate in real source paths and restore them afterwards,
    under the merge lock: nothing else may write those files meanwhile."""
    lock = root / "build/workers/merge.lock"
    acquire(lock, who)
    saved = {rel: (root / rel).read_bytes() for rel in files}
    try:
        for rel, text in files.items():
            (root / rel).write_text(text, encoding="utf8", newline="\n")
        return object_ok(run(root, sys.executable, "tools/match.py", name, "--all"), fn)
    finally:
        for rel, data in saved.items():
            (root / rel).write_bytes(data)
        release(lock)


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
    def stopping():
        return os.environ.get("ROR_PERMUTERS_MANAGED") and (lock.parent / "PERMUTERS_OFF").exists()
    if not acquire(lock, finder, stopping):
        return "permuters stopped"
    saved = {}
    committed = built = False
    try:
        if stopping() or (lock.parent / "BUILD_FAILED").exists():
            return "permuters stopped or a previous build failed"
        status = run(root, "git", "status", "--porcelain", "--untracked-files=no")
        if status.returncode or status.stdout.strip():
            return "coordinator checkout is dirty"
        if run(root, "git", "apply", "--check", str(patch)).returncode:
            return "patch does not apply to coordinator checkout"
        extra = ["config/rules_check.tsv", "notes/HARD.md"]
        saved = {p: (root / p).read_bytes() for p in paths + extra if (root / p).exists()}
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
        # Debt the promoted draft already had (inside its #ifdef NON_MATCHING)
        # is inherited, as in merge_worker.sh; only lines the patch adds are refused.
        base = run(root, "git", "rev-parse", "HEAD").stdout.strip()
        if run(root, py, "tools/rules_check.py", "--merge-from", base, "--update", *files, *headers).returncode:
            return "rules_check.py failed"
        if run(root, py, "tools/host_check.py", *files).returncode:
            return "host_check.py failed"
        ok = root / "build/ok"
        ok.unlink(missing_ok=True)
        built = True
        if run(root, "sh", "tools/dock", "ninja").returncode or not ok.exists():
            return "full build failed"
        # notes/HARD.md lists the functions that resisted workers: a match
        # changes it (2026-12-20 review: it kept listing matched functions).
        run(root, py, "tools/hard.py")
        message = f"{name}: {fn}\n\nTechnique: {moves or 'saved attempt recheck'}\n\nFound by {finder}"
        changed = [p for p in extra if run(root, "git", "diff", "--quiet", "--", p).returncode]
        result = run(root, "git", "commit", "--only", "-m", message, "--", *paths, *changed)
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
            release(lock)
