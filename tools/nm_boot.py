#!/usr/bin/env python3
"""Boot-test NON_MATCHING drafts in PCSX2 in batches, unattended (phase 3).

    tools/.venv/Scripts/python.exe tools/nm_boot.py                 # every draft
    tools/.venv/Scripts/python.exe tools/nm_boot.py game/gamman unk/MnuDiary
    tools/.venv/Scripts/python.exe tools/nm_boot.py --iso "E:/.../Rule of Rose.iso"

Each batch is built by tools/nm_overlay.py (drafts in a cave, a counting
stub in front of each) and booted with pcsx2-qt -nogui. A batch passes when
the intro movie starts and ends ("FMV started" / "FMV ended" in PCSX2's log)
with no EE crash in the log (TLB miss, unrecognized op); then every draft's
counter is read over PINE (PCSX2 setting EnablePINE, slot 28011): a draft
with count 0 never ran, so the pass says nothing about it. A failing batch
is split in two until the drafts that break the boot are found alone.

Results: build/nm/boot.tsv (file, symbol, result, calls) where result is
ran-ok (called, boot fine), not-run, breaks-boot (failed alone, twice),
flaky (failed alone once, booted the second time), or skip (did not build).
A "?" after ran-ok or not-run: its batch failed as a whole though every
part of it booted (two drafts that break together, or a flake). On a
failed boot, calls is the counter read before PCSX2 is killed (0: the draft
never ran).
Only the boot to the title screen is covered; drafts further in the game
need a savestate run (later). Kills every pcsx2-qt process it starts or finds.
"""
import argparse
import os
import re
import socket
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PCSX2 = os.environ.get("PCSX2", r"C:\Program Files\PCSX2\pcsx2-qt.exe")
ISO = os.environ.get("ROR_ISO", "disc/Rule of Rose.iso")
OUT = ROOT / "build/nm/boot"
CRASH = re.compile(r"TLB Miss|Unrecognized op|Unrecognized FPU")
DIRECTIVE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)$", re.M)
ASM = re.compile(r'INCLUDE_ASM\("[^"]+",\s*([\w$.]+)\s*\)')


def draft_blocks(text):
    """[(draft, fallback)]: of each #ifdef NON_MATCHING block, the text up to
    its own #else and the text after it. Conditionals nested inside (an
    #ifdef TARGET_PS2 in a draft) stay inside: a regex up to the first
    #endif stopped at theirs and lost the block's INCLUDE_ASM."""
    out, stack = [], []
    for m in DIRECTIVE.finditer(text):
        kw = m.group(1)
        if kw in ("if", "ifdef", "ifndef"):
            stack.append([kw == "ifdef" and m.group(2).split()[:1] == ["NON_MATCHING"], m.end(), None])
        elif kw in ("else", "elif") and stack:
            if stack[-1][2] is None:
                stack[-1][2] = (m.start(), m.end())
        elif kw == "endif" and stack:
            nm, start, els = stack.pop()
            if nm:
                out.append((text[start:els[0]], text[els[1]:m.start()]) if els else (text[start:m.start()], ""))
    return out


def drafts(files):
    """[(file, symbol)] of every #ifdef NON_MATCHING ... #else INCLUDE_ASM(.., sym) block."""
    out = []
    for p in sorted((ROOT / "src").rglob("*.cpp")):
        name = p.relative_to(ROOT / "src").with_suffix("").as_posix()
        if files and not any(name == f or name.startswith(f.rstrip("/") + "/") for f in files):
            continue
        for _draft, fallback in draft_blocks(p.read_text(encoding="utf8", errors="replace")):
            for s in ASM.findall(fallback):
                out.append((name, s))
    return out


def kill():
    subprocess.run(["taskkill", "/IM", "pcsx2-qt.exe", "/F"], capture_output=True)


def pine_read32(addr, port=28011):
    with socket.create_connection(("127.0.0.1", port), timeout=5) as s:
        s.sendall(struct.pack("<IBI", 9, 2, addr))
        buf = b""
        while len(buf) < 9:
            c = s.recv(9 - len(buf))
            if not c:
                raise IOError("PINE closed")
            buf += c
        size, res, val = struct.unpack("<IBI", buf)
        if res:
            raise IOError("PINE read failed")
        return val


def build(batch, tag):
    d = OUT / tag
    d.mkdir(parents=True, exist_ok=True)
    (d / "list.txt").write_text("\n".join(f"{f}:{s}" for f, s in batch) + "\n")
    rel = (d / "SLUS_214.48").relative_to(ROOT).as_posix()
    r = subprocess.run(["sh", "tools/dock", "env", "NM_GAME=build/nm/game.elf", "python3", "tools/nm_overlay.py", "--skip-bad",
                        "--list", (d / "list.txt").relative_to(ROOT).as_posix(), "-o", rel],
                       cwd=ROOT, capture_output=True, text=True)
    (d / "build.log").write_text(r.stdout + r.stderr)
    if r.returncode:
        return None, set()
    rows = [l.split("\t") for l in (d / "SLUS_214.48.drafts.tsv").read_text().splitlines() if l]
    return {(r[0], r[1]): int(r[4], 16) for r in rows}, skipped_by(r.stdout, batch)


def skipped_by(stdout, batch):
    """The drafts of batch nm_overlay.py skipped: 'SKIP <file>:<sym> why' for
    one symbol, 'SKIP <file>: why' for a file that did not build."""
    skipped = set()
    for l in stdout.splitlines():
        m = re.match(r"SKIP ([^\s:]+):(\S*) ", l)
        if m:
            skipped |= {(f, s) for f, s in batch if f == m.group(1) and m.group(2) in ("", s)}
    return skipped


def boot(tag, timeout):
    """'ok' or 'fail' (crash or no intro), and the log."""
    d = OUT / tag
    log = d / "emulog.txt"
    log.unlink(missing_ok=True)
    kill()
    time.sleep(2)
    p = subprocess.Popen([PCSX2, "-nogui", "-logfile", os.path.normpath(log), "-elf",
                          os.path.normpath(d / "SLUS_214.48"), "--", os.path.normpath(ISO)],
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    t0, state = time.time(), "fail"
    while time.time() - t0 < timeout:
        time.sleep(2)
        text = log.read_text(errors="replace") if log.exists() else ""
        if CRASH.search(text):
            break
        if "FMV ended" in text:
            time.sleep(5)
            state = "ok" if not CRASH.search(log.read_text(errors="replace")) else "fail"
            break
        if p.poll() is not None:
            break
    return state, p


def read_counter(addr):
    try:
        return pine_read32(addr)
    except OSError as e:
        print(f"  PINE: {e} (is EnablePINE on?)")
        return -1


def test(batch, tag, timeout, results):
    """Fill results for batch, splitting it on failure. True when some
    draft of it was found to break the boot."""
    counters, skipped = build(batch, tag)
    if counters is None:
        # a merge may be regenerating asm/ right now: one retry before splitting
        time.sleep(90)
        counters, skipped = build(batch, tag)
    for k in skipped:
        results[k] = ("skip", 0)
    if counters is not None:
        # built but not in the drafts table, with no SKIP line read: still
        # not tested, and never silently absent from boot.tsv
        for k in batch:
            if k not in counters and k not in skipped:
                results[k] = ("skip", 0)
    if counters is None:
        if len(batch) == 1:
            results[batch[0]] = ("skip", 0)
            return False
        h = len(batch) // 2
        found = test(batch[:h], tag + "a", timeout, results)
        return test(batch[h:], tag + "b", timeout, results) or found
    live = [k for k in batch if k in counters]
    state, p = boot(tag, timeout)
    print(f"{tag}: {len(live)} drafts, boot {state}", flush=True)
    if state == "ok":
        for k in live:
            n = read_counter(counters[k])
            results[k] = ("ran-ok" if n > 0 else "not-run" if n == 0 else "unknown", n)
        kill()
        return False
    if len(live) <= 1:
        # one failed boot is not proof: the emulator can miss the intro once
        # (timeout, a slow disk). Its counter, read while PCSX2 still runs,
        # tells a draft that ran from one never called; a second boot of the
        # same build tells a draft that breaks the boot from a flake.
        for k in live:
            n = read_counter(counters[k])
            kill()
            again, _ = boot(tag, timeout)
            print(f"{tag}: {k[0]}:{k[1]} again, boot {again}", flush=True)
            results[k] = ("breaks-boot" if again != "ok" else "flaky", n)
        kill()
        return any(results[k][0] == "breaks-boot" for k in live)
    kill()
    h = len(live) // 2
    found = test(live[:h], tag + "a", timeout, results)
    found = test(live[h:], tag + "b", timeout, results) or found
    if not found:
        # the whole batch failed and no part of it does: two drafts that
        # break only together, or a flake; the rows alone would read ran-ok
        print(f"{tag}: failed as a whole, its halves boot: interaction or flake", flush=True)
        for k in live:
            if results.get(k, ("",))[0] in ("ran-ok", "not-run"):
                results[k] = (results[k][0] + "?", results[k][1])
    return found


def main():
    global ISO
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*", help="src files or directories (default: all)")
    ap.add_argument("--iso", default=ISO, help="the game disc image (or env ROR_ISO)")
    ap.add_argument("--batch", type=int, default=40, help="drafts per first-round batch")
    ap.add_argument("--timeout", type=int, default=120, help="seconds to reach the end of the intro")
    a = ap.parse_args()
    ISO = a.iso
    if not Path(ISO).exists():
        sys.exit(f"no disc image at {ISO}: pass --iso or set ROR_ISO")
    # freeze the matching ELF: builds may run while this does
    src = ROOT / "build/SLUS_214.48.elf"
    if not (ROOT / "build/ok").exists() or src.read_bytes()[:4] != b"\x7fELF":
        sys.exit("no finished matching build (build/ok): build first")
    (OUT.parent).mkdir(parents=True, exist_ok=True)
    (OUT.parent / "game.elf").write_bytes(src.read_bytes())
    todo = drafts(a.files)
    print(f"{len(todo)} drafts in {len({f for f, _ in todo})} files", flush=True)
    results = {}
    state, _ = (build([], "base")[0] is not None and boot("base", a.timeout)) or ("fail", None)
    kill()
    if state != "ok":
        sys.exit("the harness alone does not reach the end of the intro: check PCSX2 and the ISO")
    for i in range(0, len(todo), a.batch):
        test(todo[i:i + a.batch], f"b{i // a.batch:02d}", a.timeout, results)
        write(results)
    write(results)


def write(results):
    OUT.mkdir(parents=True, exist_ok=True)
    rows = sorted(results.items())
    (OUT.parent / "boot.tsv").write_text("file\tsymbol\tresult\tcalls\n" + "".join(
        f"{f}\t{s}\t{r}\t{n}\n" for (f, s), (r, n) in rows))
    c = {}
    for _, (r, _n) in rows:
        c[r] = c.get(r, 0) + 1
    print("  so far: " + ", ".join(f"{k} {v}" for k, v in sorted(c.items())), flush=True)


if __name__ == "__main__":
    main()
