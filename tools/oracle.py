#!/usr/bin/env python3
"""Does a near miss do what the game does? Run both on random inputs and compare.

    tools/.venv/Scripts/python.exe tools/oracle.py                       # every eligible NON_MATCHING attempt
    tools/.venv/Scripts/python.exe tools/oracle.py mw/i3d i3dPackSpriteFlatRaw  # one
    tools/.venv/Scripts/python.exe tools/oracle.py --trials 200

A near miss differs from the game in a few instructions (order, registers),
which matters for the matching build but often not for the port: what the PC
and Vita versions need is the same behaviour. For a NON_MATCHING attempt this
runs the game's bytes and ours (compiled with -DNON_MATCHING) in an emulated
MIPS64 CPU (unicorn; the EE is a MIPS III/IV core with extensions) on the
same random inputs: arguments pointing into random memory, random floats in
$f12-$f15, and compares what comes out: $v0/$v1, $f0/$f1 and every byte of
that memory.

Both run at the game's address of the function with the game's load image
(code, .rodata, .data; .bss zero) in memory, ours linked against the game's
symbols as match.py links it, so globals read and write the same places.
Calls are not followed: a jump outside the function is a call, recorded
(target, $a0-$a3, $f12) and answered with 0, and both must make the same
calls in the same order (2026-12-06: before, 266 of 300 near misses were left
out for calling something). An EE-only instruction the emulator does not know
(MMI, lq/sq, VU0) makes it "unsupported"; a symbol our object needs that the
game's symbol lists lack, "skipped". Results: build/oracle.tsv (same / different / unsupported /
skipped and why); 'same' over all trials is evidence, not proof.
"""
import argparse
import random
import re
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from unicorn import Uc, UcError, UC_ARCH_MIPS, UC_MODE_MIPS64, UC_MODE_LITTLE_ENDIAN, UC_PROT_ALL, UC_HOOK_CODE
from unicorn import mips_const as M

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402
import permute_queue  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build/oracle.tsv"
OURS = 0x00800000                     # where our version runs
BUF, NBUF, BUFSZ = 0x04000000, 8, 0x4000
STACK = 0x05000000
RA = 0x06000000
GAME_LO, GAME_HI = 0x00100000, 0x02000000   # the game's memory (load image, .bss)
ARGS = [M.UC_MIPS_REG_4, M.UC_MIPS_REG_5, M.UC_MIPS_REG_6, M.UC_MIPS_REG_7,
        M.UC_MIPS_REG_8, M.UC_MIPS_REG_9, M.UC_MIPS_REG_10, M.UC_MIPS_REG_11]
FARGS = [getattr(M, f"UC_MIPS_REG_F{n}") for n in (12, 13, 14, 15)]
RESULTS = [M.UC_MIPS_REG_2, M.UC_MIPS_REG_3, M.UC_MIPS_REG_F0, M.UC_MIPS_REG_F1]


def original(name, fn):
    """(address, bytes, asm text) of the game's function, or None."""
    s = ROOT / "asm/nonmatchings" / name / f"{fn}.s"
    if not s.exists():
        return None
    text = s.read_text(encoding="utf8", errors="replace")
    m = re.search(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/", text)
    sz = re.search(rf"^nonmatching {re.escape(fn)}, (0x[0-9A-Fa-f]+)", text, re.M)
    if not m or not sz:
        return None
    addr, size = int(m.group(1), 16), int(sz.group(1), 16)
    rom = (ROOT / "build/SLUS_214.48.rom").read_bytes()
    return addr, rom[addr - match.BASE:addr - match.BASE + size], text


def ours(obj, fn):
    """(bytes, relocations in it) of our compiled function, or None."""
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        text = elf.get_section_by_name(".text")
        sym = None
        for sec in elf.iter_sections():
            if sec.name == ".symtab":
                sym = next((y for y in sec.iter_symbols() if y.name == fn and y["st_info"]["type"] == "STT_FUNC"),
                           None)
        if sym is None or not sym["st_size"]:
            return None
        lo, hi = sym["st_value"], sym["st_value"] + sym["st_size"]
        rel = 0
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection) and sec.name in (".rel.text", ".rela.text"):
                rel += sum(1 for r in sec.iter_relocations() if lo <= r["r_offset"] < hi)
        return text.data()[lo:hi], rel


_IMAGE = None


def image():
    global _IMAGE
    if _IMAGE is None:
        _IMAGE = (ROOT / "build/SLUS_214.48.rom").read_bytes()
    return _IMAGE


def run_once(code, at, seed, limit=200000, game_mem=True, code_len=None, data=(), skip=()):
    """{'regs': [...], 'mem': bytes, 'calls': [...]} after running code at
    address at (with the game's memory when game_mem), or an error string."""
    rng = random.Random(seed)
    mu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS64 + UC_MODE_LITTLE_ENDIAN)
    if game_mem and GAME_LO <= at < GAME_HI:
        # 0 .. GAME_LO too, all zero: the game's pointers in .bss are null
        # until it runs, and a read through one is not worth ending on
        mu.mem_map(0, GAME_HI, UC_PROT_ALL)
        mu.mem_write(match.BASE, image())
        for daddr, dbytes in data:          # our own .rodata, where our build puts it
            mu.mem_write(daddr, dbytes)
    else:
        page = at & ~0xFFF
        mu.mem_map(page, ((at + len(code) - page) | 0xFFF) + 1, UC_PROT_ALL)
    mu.mem_write(at, code)
    mu.mem_map(BUF, NBUF * BUFSZ, UC_PROT_ALL)
    # four kinds of input in turn: random memory; every argument at one
    # buffer; small values (0-3, many zeros); buffers that are copies of each
    # other. Random bytes alone never take an "equal" or "zero" path (a
    # mutation in one went unseen, 2026-12-06)
    # Kinds 4 and 5 (2026-12-07): every other word a 16-aligned pointer into
    # the middle half of some buffer, the rest random (4) or small (5). Most
    # functions take a structure holding pointers; random bytes made 97 of
    # 168 "unsupported" (invalid or unaligned address through a member).
    kind = seed % 6
    if kind >= 4:
        words = []
        for _ in range(NBUF * BUFSZ // 4):
            if rng.random() < 0.5:
                words.append(BUF + rng.randrange(NBUF) * BUFSZ + BUFSZ // 4 + rng.randrange(BUFSZ // 32) * 16)
            elif kind == 4:
                words.append(rng.getrandbits(32))
            else:
                words.append(rng.choice((0, 0, 0, 1, 2, 3)))
        mem = b"".join(w.to_bytes(4, "little") for w in words)
    else:
        if kind == 2:
            one = bytes(rng.choice((0, 0, 0, 1, 2, 3)) for _ in range(BUFSZ))
        else:
            one = bytes(rng.getrandbits(8) for _ in range(BUFSZ))
        if kind in (2, 3):
            mem = one * NBUF
        else:
            mem = one + bytes(rng.getrandbits(8) for _ in range((NBUF - 1) * BUFSZ))
    mu.mem_write(BUF, mem)
    mu.mem_map(STACK, 0x10000, UC_PROT_ALL)
    mu.mem_map(RA, 0x1000, UC_PROT_ALL)
    mu.reg_write(M.UC_MIPS_REG_29, STACK + 0x8000)
    mu.reg_write(M.UC_MIPS_REG_31, RA)
    for i, r in enumerate(ARGS):           # pointers into the middle of a buffer
        mu.reg_write(r, BUF + (0 if kind == 1 else i % NBUF) * BUFSZ + BUFSZ // 2)
    for r in FARGS:
        bits = rng.choice((0, 0x3F800000, 0xBF800000, rng.getrandbits(32), rng.getrandbits(32)))
        try:
            mu.reg_write(r, bits)
        except UcError:
            pass
    calls = []
    lo, hi = at, at + len(code)
    skip_hi = at + max(len(code), code_len or 0)   # the longer version's code: not data

    def on_code(uc, addr, size, _):
        # a jump outside the function: a call (or a tail call). Record it,
        # answer 0, and go back to the return address.
        if (lo <= addr < hi) or addr == RA:
            return
        # an address in the stack (&local) depends on the frame size, which
        # differs between versions: compared as 'some stack address'
        # an address in the game's memory (a string or table in .rodata) is
        # compared by what it points to: a NON_MATCHING build lays .rodata
        # out differently (scePrintf's format string moved, 2026-12-06)
        def norm(v):
            if STACK <= v < STACK + 0x10000:
                return "stack"
            if GAME_LO <= v < GAME_HI and not (lo <= v < hi):
                try:
                    raw = bytes(uc.mem_read(v, 32))
                except UcError:
                    return v
                return ("mem", raw.split(b"\0", 1)[0] if b"\0" in raw[:31] else raw)
            return v
        args = tuple(norm(uc.reg_read(r) & 0xFFFFFFFF) for r in ARGS[:4])
        calls.append((addr, args))
        if len(calls) > 2000:
            uc.emu_stop()
            return
        for r in (M.UC_MIPS_REG_2, M.UC_MIPS_REG_3):
            uc.reg_write(r, 0)
        try:
            uc.reg_write(M.UC_MIPS_REG_F0, 0)
        except UcError:
            pass
        uc.reg_write(M.UC_MIPS_REG_PC, uc.reg_read(M.UC_MIPS_REG_31))

    mu.hook_add(UC_HOOK_CODE, on_code)
    try:
        mu.emu_start(at, RA, count=limit)
    except UcError as e:
        if "CPU exception" in str(e):
            # the same error for an instruction the emulator lacks (MMI,
            # lq/sq, VU0: EE-only) and for a trap the input set off
            # (break/teq of a division by zero): told apart by the word at pc
            pc = mu.reg_read(M.UC_MIPS_REG_PC)
            try:
                w = int.from_bytes(mu.mem_read(pc, 4), "little")
            except UcError:
                w = None
            if w is not None and (w & 0xFC00003F) in (0x0000000D, 0x00000034, 0x00000036):
                return "emulator: trap (break/teq: a division by zero?)"
            return f"emulator: Invalid instruction (EE-only?) {w if w is None else hex(w)} at {pc:08X}"
        return f"emulator: {e}"
    if mu.reg_read(M.UC_MIPS_REG_PC) != RA:
        return "did not return (loop or limit)"
    regs = []
    for r in RESULTS:
        try:
            regs.append(mu.reg_read(r))
        except UcError:
            regs.append(None)
    out = bytes(mu.mem_read(BUF, NBUF * BUFSZ))
    if game_mem and GAME_LO <= at < GAME_HI:
        out += bytes(mu.mem_read(0, GAME_LO))
        g = bytearray(mu.mem_read(GAME_LO, GAME_HI - GAME_LO))
        # not compared: the function's own code (the two versions differ there)
        # and each skip range (the file's .rodata, laid out per build)
        for s_lo, s_hi in [(at, skip_hi)] + list(skip):
            g[s_lo - GAME_LO:s_hi - GAME_LO] = bytes(s_hi - s_lo)
        out += bytes(g)
    return {"regs": regs, "mem": out, "calls": calls}


def linked(name, obj, fn):
    """Our function's bytes as the linker writes them at the game's address
    of the function (match.py's link), (address, bytes), or a reason."""
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        syms = match.link_symbols()[0]
        rng = match.ranges(name)
        text = elf.get_section_by_name(".text")
        data = bytearray(text.data())
        fns = match.functions(elf)
        orig = match.original_functions(name)
        start = rng[".text"][0]
        if orig is None or len(orig) != len(fns):
            orig = [(None, None)] * len(fns)
        # each function of the object at the game's address of its name (the
        # symbol lists), else at its index's address: sizes differ between a
        # NON_MATCHING build and the game, so counting would drift (mw/i3d)
        spans = [(off, size, syms.get(fname, addr if addr is not None else start + off), fname)
                 for (off, size, fname, _), (addr, _) in zip(fns, orig)]

        def place(sec, off):
            if sec == ".text":
                return next((a + off - o for o, n, a, _ in spans if o <= off < o + n), rng[".text"][0] + off)
            return rng[sec][0] + off if sec in rng else None

        def text_name(off):
            return next((fname for o, n, _, fname in spans if o <= off < o + n), ".text")

        relocs = match.link(elf, ".text", bytes(data), place, syms, text_name, set())
        span = next(((o, n, a) for o, n, a, fname in spans if fname == fn), None)
        if span is None:
            return "not in our object"
        o, n, a = span
        for off, rr in relocs.items():
            if o <= off < o + n:
                if rr.word is None:
                    return f"unresolved: {rr.label}"
                data[off:off + 4] = rr.word.to_bytes(4, "little")
        # our .rodata (strings, tables) at its place: our code points into it,
        # and a NON_MATCHING build lays it out unlike the game's
        chunks = []
        ro = elf.get_section_by_name(".rodata")
        if ro is not None and ".rodata" in rng and ro["sh_size"]:
            rod = bytearray(ro.data())
            for off, rr in match.link(elf, ".rodata", bytes(rod), place, syms, text_name, set()).items():
                if rr.word is not None:
                    rod[off:off + 4] = rr.word.to_bytes(4, "little")
            chunks.append((rng[".rodata"][0], bytes(rod)))
        return a, bytes(data[o:o + n]), chunks


LIB_ARITY = {"memset": 3, "memcpy": 3, "memmove": 3, "memcmp": 3, "strcpy": 2, "strcmp": 2, "strncpy": 3,
             "strlen": 1, "strcat": 2, "__builtin_new": 1, "__builtin_vec_new": 1, "__builtin_delete": 1,
             "__builtin_vec_delete": 1, "sprintf": 4, "printf": 4, "rand": 0}
_CALLEES = None


def callees():
    """(address -> name, name -> int argument count) for comparing calls: a
    callee reads only its own arguments, the other argument registers hold
    leftovers (__builtin_new(0xc0) differed in $a1, memset in $a3: false
    'different', 2026-12-06). Counts from auto_m2c's signatures
    (build/auto/sigs.json) and LIB_ARITY; unknown: the first argument only."""
    global _CALLEES
    if _CALLEES is None:
        import json
        names = {}
        for n, v in match.link_symbols()[0].items():
            base = n.removesuffix(".NON_MATCHING")
            if v not in names or names[v].endswith(".NON_MATCHING"):
                names[v] = base
        arity = dict(LIB_ARITY)
        sp = ROOT / "build/auto/sigs.json"
        if sp.exists():
            for n, sig in json.loads(sp.read_text()).items():
                try:
                    arity.setdefault(n, min(4, len(sig[1])))
                except (TypeError, IndexError):
                    pass
        _CALLEES = (names, arity)
    return _CALLEES


# libgcc's soft-float helpers have no side effects: a version that calls one
# once and reuses the result behaves like one that calls it twice
# (TskMsgMan func_001F0B50: one fptodp fewer, 2026-12-07). Left out of the
# call comparison; their (stubbed) results still flow through both versions.
PURE = {"fptodp", "dptofp", "dpcmp", "fpcmp", "dpadd", "dpsub", "dpmul", "dpdiv", "dpneg",
        "fpadd", "fpsub", "fpmul", "fpdiv", "fpneg", "litodp", "dptoli", "litofp", "fptoli",
        "dptoul", "fptoul", "__muldi3", "__divdi3", "__udivdi3", "__moddi3", "__umoddi3",
        "__ashldi3", "__ashrdi3", "__lshrdi3", "__cmpdi2", "__ucmpdi2"}


def effective(calls):
    names = callees()[0]
    return [c for c in calls if names.get(c[0], "") not in PURE]


def same_call(x, y):
    """Whether two recorded calls are the same call: same target, and the
    same values in the argument registers the target reads."""
    if x[0] != y[0]:
        return False
    names, arity = callees()
    n = arity.get(names.get(x[0], ""), 1)
    return x[1][:n] == y[1][:n]


def returns(name, fn):
    """What our attempt returns: 'void', 'float', 'wide' (64-bit) or 'int'.
    A void function's $v0 is whatever was left there (a false 'different'
    on MagLifeFader__vfunc_02, 2026-12-06)."""
    import work
    text = (ROOT / "src" / f"{name}.cpp").read_text(encoding="utf8", errors="replace")
    m = work.nm_block(text, name, fn)
    head = re.search(r"^([^\n;{}]*)\b\w+\s*\([^;{]*\)\s*\{", m.group(1), re.M) if m else None
    h = re.sub(r'extern\s+"C"|static|inline', "", head.group(1)).strip() if head else ""
    if re.fullmatch(r"void", h):
        return "void"
    if re.search(r"\b(float|double)\b", h) and "*" not in h:
        return "float"
    if re.search(r"long\s+long|u?int64|u_long128", h) and "*" not in h:
        return "wide"
    return "int"


def check(name, fn, obj, trials):
    o = original(name, fn)
    if o is None:
        return "skipped", "no original"
    addr, game, asm = o
    mine = linked(name, obj, fn)
    if isinstance(mine, str):
        return "skipped", mine
    at, code, ours_data = mine
    if at != addr:
        return "skipped", f"our function lands at {at:08X}, the game's at {addr:08X}"
    ret = returns(name, fn)
    keep = {"void": [], "int": [0], "wide": [0, 1], "float": [2]}[ret]
    # A trial where both versions stop on an error (a bad address the input
    # led to, a division by zero's break, the step limit) says nothing: it
    # does not count. An unknown instruction (EE-only) ends the check. One
    # version stopping on a memory error where the other ran through is a
    # difference: the same input took them to different addresses. "same"
    # needs enough completed trials (2026-12-07; before, any error made the
    # function "unsupported").
    ran, first_err = 0, None
    n = max(len(game), len(code))
    skip = [(d_at, d_at + len(d)) for d_at, d in ours_data]
    for t in range(trials):
        a = run_once(game, addr, t, code_len=n, skip=skip)
        b = run_once(code, addr, t, code_len=n, data=ours_data, skip=skip)
        for e in (a, b):
            if isinstance(e, str) and "Invalid instruction" in e:
                return "unsupported", e[:80]
        if isinstance(a, str) and isinstance(b, str):
            first_err = first_err or a
            continue
        if isinstance(a, str) or isinstance(b, str):
            e = a if isinstance(a, str) else b
            if "did not return" in e:      # the step limit: longer code, not behaviour
                first_err = first_err or e
                continue
            who = "game" if isinstance(a, str) else "ours"
            return "different", f"trial {t}: only {who} stopped ({e[:60]})"
        ran += 1
        ca, cb = effective(a["calls"]), effective(b["calls"])
        if len(ca) != len(cb) or not all(map(same_call, ca, cb)):
            k = next((i for i, (x, y) in enumerate(zip(ca, cb)) if not same_call(x, y)), min(len(ca), len(cb)))
            return "different", f"trial {t}: call {k} differs (game {len(ca)} calls, ours {len(cb)})"
        if a["mem"] != b["mem"]:
            return "different", f"trial {t}: memory differs"
        if any(a["regs"][k] != b["regs"][k] for k in keep):
            return "different", f"trial {t}: return value differs ({ret})"
    need = max(4, trials // 4)
    if ran < need:
        return "unsupported", f"only {ran} of {trials} trials ran ({(first_err or '')[:60]})"
    return "same", f"{ran} of {trials} trials ran, all equal"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name", nargs="?")
    ap.add_argument("function", nargs="?")
    ap.add_argument("--trials", type=int, default=50)
    a = ap.parse_args()
    jobs = [(a.name, a.function)] if a.function else \
        [(n, f) for _, n, f, _ in permute_queue.near_misses(10 ** 6, set())]
    objs, rows = {}, []
    for name, fn in jobs:
        if name not in objs:
            try:
                objs[name] = match.compile_file(name, extra="-DNON_MATCHING")[0]
            except Exception as e:
                objs[name] = None
                print(f"{name}: does not compile with -DNON_MATCHING ({str(e)[:80]})")
        if objs[name] is None:
            rows.append((name, fn, "skipped", "file does not compile"))
            continue
        st, why = check(name, fn, objs[name], a.trials)
        rows.append((name, fn, st, why))
        if a.function or st in ("same", "different"):
            print(f"{st:11} {name} {fn}  ({why})")
    if not a.function:
        OUT.parent.mkdir(parents=True, exist_ok=True)
        with open(OUT, "w", encoding="utf8", newline="\n") as f:
            f.write("# file\tfunction\tresult\tdetail  (tools/oracle.py)\n")
            for r in rows:
                f.write("\t".join(r) + "\n")
        from collections import Counter
        c = Counter(r[2] for r in rows)
        print(f"{len(rows)} NON_MATCHING attempts: " + ", ".join(f"{k} {v}" for k, v in c.most_common())
              + f" -> {OUT.relative_to(ROOT).as_posix()}")


if __name__ == "__main__":
    main()
