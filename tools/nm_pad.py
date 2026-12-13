#!/usr/bin/env python3
"""Scripted pad input for boot tests (phase 3): no gamepad, no GUI.

    python3 tools/nm_pad.py check script.txt          # parse, print the steps
    python3 tools/nm_pad.py p2m2 rec.p2m2 > script.txt # a PCSX2 input recording as a script
    python3 tools/nm_pad.py to-p2m2 script.txt out.p2m2

The game reads the pad once per frame in BedPad::update (src/bed/bedpad.cpp,
0x00101CCC) with one `jal scePad2Read`. tools/nm_overlay.py --pad points that
call at hook_code() below, which lives in the cave with a state block:

  pass    (mode 0)  the real read, untouched; counts reads
  replay  (mode 1)  overwrites m_rawButton and m_rawStick from a script
  record  (mode 2)  logs each read (buttons, sticks, a game word) in a ring
  freeze            at read number `freeze_at` the hook spins until the
                    runner writes `release` over PINE: both the original and
                    a draft stop at the same point of the game's own clock

Only port 0 is touched (BedPad::m_portNo == 0). Everything is in RAM, so a
savestate taken while frozen keeps the hook, its counters and the script.

Script text, one step per line ('#' starts a comment):

    <reads> [BUTTON+BUTTON|-] [lx=N] [ly=N] [rx=N] [ry=N] [after ADDR==VALUE[/MASK]]

  60 -                    neutral for 60 reads
  2 START                 START held for 2 reads
  2 CROSS after @area==3  first wait (neutral input, not counted) until the
                          word at @area masked is 3, then CROSS for 2 reads
  30 - ly=0               left stick up for 30 reads

ADDR is hex or one of NAMED (GamMan fields; their meaning is inferred from
the decomp, see game/gamman.h). Buttons are active-high here; the game's
buffer is active-low, the hook inverts. Stick values 0..255, 128 = centre.
"""
import argparse
import re
import struct
import sys

# ---- the BedPad layout and the button bits (src/bed/bedpad.h) -------------
BUTTONS = ["SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT",
           "L2", "R2", "L1", "R1", "TRIANGLE", "CIRCLE", "CROSS", "SQUARE"]
BIT = {n: 1 << i for i, n in enumerate(BUTTONS)}
PAD_RAW_BUTTON, PAD_RAW_STICK, PAD_PORT_NO = 0x00, 0x02, 0x24

SCE_PAD2_READ = 0x0026B3E0
BEDPAD_UPDATE = (0x00101CCC, 0x00101E64)   # BedPad::update .. getRightX

# GamMan is one object at D_007812C0 (game/gamman.h); field meanings inferred.
GAMMAN = 0x007812C0
NAMED = {"@curStat": GAMMAN + 0x21F40, "@sysFlg": GAMMAN + 0x21F48,
         "@chapter": GAMMAN + 0x21F50, "@vcount": GAMMAN + 0x21F60,
         "@area": GAMMAN + 0x21F7C}

# ---- state block (its own 4 KB page, after the code page) -----------------
S_MAGIC, S_MODE, S_STEP, S_COUNT, S_READS, S_FREEZE_AT, S_RELEASE, S_FROZEN = range(0, 32, 4)
S_SYNC, S_REC_COUNT, S_REC_CAP, S_REC_PTR, S_SCRIPT = range(32, 52, 4)
STATE_SIZE = 64
MAGIC = 0x44504D4E          # "NMPD"
MODE_PASS, MODE_REPLAY, MODE_RECORD = 0, 1, 2
STEP_SIZE = 32              # n, buttons, sticks, wait_addr, wait_value, wait_mask, 0, 0
REC_SIZE = 8                # u16 buttons (active-high), u16 sync, u8 rx, ry, lx, ly

# Harness layout from its base H (page aligned): code, state, script, ring.
H_CODE, H_STATE, H_SCRIPT, H_RING, H_SIZE = 0x0000, 0x1000, 0x1040, 0x4000, 0x8000
SCRIPT_MAX = (H_RING - H_SCRIPT) // STEP_SIZE
RING_CAP = (H_SIZE - H_RING) // REC_SIZE        # 2048 reads, about 34 s at 60 reads a second


# ---- a tiny MIPS I encoder (enough for the hook) --------------------------
R = {n: i for i, n in enumerate(
    "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split())}


def _i(op, rs, rt, imm):
    return (op << 26) | (R[rs] << 21) | (R[rt] << 16) | (imm & 0xFFFF)


def _r(rs, rt, rd, sa, fn):
    return (R[rs] << 21) | (R[rt] << 16) | (R[rd] << 11) | (sa << 6) | fn


class Asm:
    """Two passes over a list of ops; labels resolve branch offsets."""

    def __init__(self, base):
        self.base, self.ops, self.labels = base, [], {}

    def label(self, name):
        self.labels[name] = len(self.ops)

    def __getattr__(self, name):
        def add(*args):
            self.ops.append((name, args))
        return add

    def assemble(self):
        out = []
        for i, (op, a) in enumerate(self.ops):
            pc = self.base + 4 * i
            if op in ("beq", "bne"):
                off = self.labels[a[2]] - (i + 1)
                w = _i(4 if op == "beq" else 5, a[0], a[1], off)
            elif op in ("lw", "sw", "lhu", "sh"):
                w = _i({"lw": 0x23, "sw": 0x2B, "lhu": 0x25, "sh": 0x29}[op], a[2], a[0], a[1])
            elif op == "addiu":
                w = _i(9, a[1], a[0], a[2])
            elif op == "lui":
                w = _i(0xF, "zero", a[0], a[1])
            elif op in ("addu", "and_", "nor", "sltu"):
                w = _r(a[1], a[2], a[0], 0, {"addu": 0x21, "and_": 0x24, "nor": 0x27, "sltu": 0x2B}[op])
            elif op in ("sll", "srl"):
                w = _r("zero", a[1], a[0], a[2], 0 if op == "sll" else 2)
            elif op in ("j", "jal"):
                tgt = self.base + 4 * self.labels[a[0]] if isinstance(a[0], str) else a[0]
                if (tgt ^ pc) & 0xF0000000:
                    raise ValueError("jump out of the 256 MB region")
                w = ((2 if op == "j" else 3) << 26) | ((tgt >> 2) & 0x03FFFFFF)
            elif op == "jr":
                w = _r(a[0], "zero", "zero", 0, 8)
            elif op == "nop":
                w = 0
            else:
                raise ValueError(op)
            out.append(w)
        return struct.pack(f"<{len(out)}I", *out)


def hi_lo(v):
    return ((v + 0x8000) >> 16) & 0xFFFF, v & 0xFFFF


def hook_code(base, state, pad_read=SCE_PAD2_READ):
    """The hook at `base`, a drop-in for `jal scePad2Read` (a0 socket, a1 the
    BedPad, whose raw buffer is at its start). Clobbers only what a call may."""
    a = Asm(base)
    a.addiu("sp", "sp", -32)
    a.sw("ra", 16, "sp")
    a.sw("a1", 20, "sp")
    a.jal(pad_read)
    a.nop()
    a.lw("a1", 20, "sp")
    a.sw("v0", 24, "sp")
    hi, lo = hi_lo(state)
    a.lui("t0", hi)
    a.addiu("t0", "t0", lo)
    a.lw("t1", PAD_PORT_NO, "a1")
    a.bne("t1", "zero", "done")
    a.nop()
    a.lw("t1", S_READS, "t0")
    a.addiu("t1", "t1", 1)
    a.sw("t1", S_READS, "t0")
    a.lw("t2", S_MODE, "t0")
    a.addiu("t3", "zero", MODE_REPLAY)
    a.bne("t2", "t3", "not_replay")
    a.nop()
    # replay: t5 = &script[step]
    a.lw("t4", S_STEP, "t0")
    a.sll("t5", "t4", 5)
    a.lw("t6", S_SCRIPT, "t0")
    a.addu("t5", "t5", "t6")
    a.lw("t6", 0, "t5")                 # n reads; 0 ends the script
    a.beq("t6", "zero", "neutral")
    a.nop()
    a.lw("t7", S_COUNT, "t0")
    a.bne("t7", "zero", "apply")        # step under way: no second wait
    a.nop()
    a.lw("t8", 12, "t5")                # wait_addr
    a.beq("t8", "zero", "apply")
    a.nop()
    a.lw("t8", 0, "t8")
    a.lw("t9", 20, "t5")
    a.and_("t8", "t8", "t9")
    a.lw("t9", 16, "t5")
    a.bne("t8", "t9", "neutral")        # still waiting: neutral, not counted
    a.nop()
    a.label("apply")
    a.lw("t8", 4, "t5")
    a.nor("t8", "t8", "zero")
    a.sh("t8", PAD_RAW_BUTTON, "a1")
    a.lw("t8", 8, "t5")
    a.sh("t8", PAD_RAW_STICK, "a1")
    a.srl("t8", "t8", 16)
    a.sh("t8", PAD_RAW_STICK + 2, "a1")
    a.addiu("t7", "t7", 1)
    a.sltu("t9", "t7", "t6")
    a.bne("t9", "zero", "keep_step")
    a.nop()
    a.addiu("t4", "t4", 1)
    a.sw("t4", S_STEP, "t0")
    a.addu("t7", "zero", "zero")
    a.label("keep_step")
    a.sw("t7", S_COUNT, "t0")
    a.j("freeze")
    a.nop()
    a.label("neutral")
    a.addiu("t8", "zero", -1)           # 0xFFFF: nothing pressed
    a.sh("t8", PAD_RAW_BUTTON, "a1")
    a.addiu("t8", "zero", -0x7F80)      # 0x8080: both sticks centred
    a.sh("t8", PAD_RAW_STICK, "a1")
    a.sh("t8", PAD_RAW_STICK + 2, "a1")
    a.j("freeze")
    a.nop()
    a.label("not_replay")
    a.addiu("t3", "zero", MODE_RECORD)
    a.bne("t2", "t3", "freeze")
    a.nop()
    a.lw("t4", S_REC_COUNT, "t0")
    a.lw("t5", S_REC_CAP, "t0")         # a power of two
    a.addiu("t5", "t5", -1)
    a.and_("t5", "t4", "t5")
    a.sll("t5", "t5", 3)
    a.lw("t6", S_REC_PTR, "t0")
    a.addu("t5", "t5", "t6")
    a.lhu("t6", PAD_RAW_BUTTON, "a1")
    a.nor("t6", "t6", "zero")
    a.sh("t6", 0, "t5")
    a.lw("t6", S_SYNC, "t0")
    a.beq("t6", "zero", "no_sync")
    a.addu("t7", "zero", "zero")        # delay slot: 0 when there is no sync word
    a.lw("t7", 0, "t6")
    a.label("no_sync")
    a.sh("t7", 2, "t5")
    a.lhu("t6", PAD_RAW_STICK, "a1")
    a.sh("t6", 4, "t5")
    a.lhu("t6", PAD_RAW_STICK + 2, "a1")
    a.sh("t6", 6, "t5")
    a.addiu("t4", "t4", 1)
    a.sw("t4", S_REC_COUNT, "t0")
    a.label("freeze")
    a.lw("t1", S_READS, "t0")
    a.lw("t2", S_FREEZE_AT, "t0")
    a.bne("t1", "t2", "done")
    a.nop()
    a.addiu("t3", "zero", 1)
    a.sw("t3", S_FROZEN, "t0")
    a.label("spin")                     # 6+ instructions: the R5900 short-loop erratum
    a.lw("t3", S_RELEASE, "t0")
    a.nop()
    a.nop()
    a.nop()
    a.nop()
    a.beq("t3", "zero", "spin")
    a.nop()
    a.sw("zero", S_RELEASE, "t0")
    a.sw("zero", S_FROZEN, "t0")
    a.label("done")
    a.lw("v0", 24, "sp")
    a.lw("ra", 16, "sp")
    a.jr("ra")
    a.addiu("sp", "sp", 32)
    return a.assemble()


def state_block(base, mode=MODE_PASS, freeze_at=0, sync=0):
    """The initial state block for a harness at `base` (H_STATE inside it)."""
    w = [0] * (STATE_SIZE // 4)
    w[S_MAGIC // 4], w[S_MODE // 4], w[S_FREEZE_AT // 4], w[S_SYNC // 4] = MAGIC, mode, freeze_at, sync
    w[S_REC_CAP // 4], w[S_REC_PTR // 4], w[S_SCRIPT // 4] = RING_CAP, base + H_RING, base + H_SCRIPT
    return struct.pack(f"<{len(w)}I", *w)


def harness(base, steps=(), mode=None, freeze_at=0, sync=0):
    """The whole harness image (H_SIZE bytes) for a page-aligned `base`."""
    if base & 0xFFF:
        raise ValueError("harness base must be page aligned")
    if mode is None:
        mode = MODE_REPLAY if steps else MODE_PASS
    img = bytearray(H_SIZE)
    code = hook_code(base, base + H_STATE)
    img[H_CODE:H_CODE + len(code)] = code
    img[H_STATE:H_STATE + STATE_SIZE] = state_block(base, mode, freeze_at, sync)
    s = script_bytes(steps)
    img[H_SCRIPT:H_SCRIPT + len(s)] = s
    return bytes(img)


def call_word(addr):
    return 0x0C000000 | ((addr >> 2) & 0x03FFFFFF)


# ---- scripts ---------------------------------------------------------------
def sticks_word(rx=128, ry=128, lx=128, ly=128):
    return rx | (ry << 8) | (lx << 16) | (ly << 24)


def parse_script(text):
    """[(n, buttons, sticks, wait_addr, wait_value, wait_mask)]"""
    steps = []
    for no, line in enumerate(text.splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        m = re.fullmatch(r"(\d+)\s+(\S+)((?:\s+[lr][xy]=\d+)*)(?:\s+after\s+(\S+?)==(\w+)(?:/(\w+))?)?", line)
        if not m:
            raise ValueError(f"line {no}: cannot parse {line!r}")
        n, btn, st, addr, val, mask = m.groups()
        b = 0
        if btn != "-":
            for name in btn.upper().split("+"):
                if name not in BIT:
                    raise ValueError(f"line {no}: unknown button {name}")
                b |= BIT[name]
        sv = {"rx": 128, "ry": 128, "lx": 128, "ly": 128}
        for k, v in re.findall(r"([lr][xy])=(\d+)", st or ""):
            if int(v) > 255:
                raise ValueError(f"line {no}: {k} over 255")
            sv[k] = int(v)
        wa = wv = wm = 0
        if addr:
            wa = NAMED[addr] if addr.startswith("@") else int(addr, 16)
            wv, wm = int(val, 0), int(mask, 0) if mask else 0xFFFFFFFF
            if wa & 3:
                raise ValueError(f"line {no}: wait address not word aligned")
        if int(n) == 0:
            raise ValueError(f"line {no}: a step holds at least one read")
        steps.append((int(n), b, sticks_word(**sv), wa, wv & wm, wm))
    if len(steps) >= SCRIPT_MAX:
        raise ValueError(f"script too long: {len(steps)} steps, room for {SCRIPT_MAX - 1}")
    return steps


def script_bytes(steps):
    out = b"".join(struct.pack("<8I", n, b, s, wa, wv, wm, 0, 0) for n, b, s, wa, wv, wm in steps)
    return out + bytes(STEP_SIZE)          # n == 0 ends it


def format_step(n, b, s, wa=0, wv=0, wm=0):
    names = "+".join(x for x in BUTTONS if b & BIT[x]) or "-"
    extra = [f"{k}={(s >> sh) & 0xFF}" for k, sh in (("rx", 0), ("ry", 8), ("lx", 16), ("ly", 24))
             if (s >> sh) & 0xFF != 128]
    line = " ".join([str(n), names] + extra)
    if wa:
        named = {v: k for k, v in NAMED.items()}.get(wa, f"0x{wa:08X}")
        line += f" after {named}==0x{wv:X}" + ("" if wm == 0xFFFFFFFF else f"/0x{wm:X}")
    return line


# ---- recordings (the hook's ring, read over PINE) --------------------------
def decode_records(data):
    """[(buttons, sync16, sticks_word)] from the ring's raw bytes, oldest first."""
    out = []
    for i in range(0, len(data) - REC_SIZE + 1, REC_SIZE):
        b, sync, rs, ls = struct.unpack_from("<4H", data, i)
        out.append((b, sync, rs | (ls << 16)))
    return out


def records_to_steps(recs, sync_addr=0):
    """Run-length steps; with a sync word, a step starting after the word
    changed waits for the new value (low 16 bits), so the replay keeps to the
    game's pace across loads."""
    steps, last_sync = [], None
    for b, sync, s in recs:
        wait = sync_addr and last_sync is not None and sync != last_sync
        last_sync = sync
        if steps and not wait and steps[-1][1:3] == (b, s):
            steps[-1] = (steps[-1][0] + 1,) + steps[-1][1:]
        else:
            steps.append((1, b, s, sync_addr, sync, 0xFFFF) if wait else (1, b, s, 0, 0, 0))
    return steps


# ---- PCSX2 input recordings (pcsx2/Recording/InputRecordingFile.h) ---------
P2M2_HEADER = 1 + 50 + 255 + 255          # version, emulator, author, game
P2M2_FRAMES_AT = P2M2_HEADER + 4 + 4 + 1  # totalFrames, undoCount, fromSavestate
P2M2_PORT = 18                            # 2 flag bytes, 4 analog, 12 pressure
P2M2_FRAME = 2 * P2M2_PORT
# pressure byte for each pressure-sensitive button (PadData.cpp)
P2M2_PRESSURE = {"RIGHT": 6, "LEFT": 7, "UP": 8, "DOWN": 9, "TRIANGLE": 10, "CIRCLE": 11,
                 "CROSS": 12, "SQUARE": 13, "L1": 14, "R1": 15, "L2": 16, "R2": 17}


def read_p2m2(data, port=0):
    """(header dict, [(buttons active-high, sticks_word)] one per frame)."""
    if data[0] != 1:
        raise ValueError(f"p2m2 version {data[0]}, only 1 is known")
    total, undo, from_state = struct.unpack_from("<IIB", data, P2M2_HEADER)
    txt = lambda o, n: data[o:o + n].split(b"\0")[0].decode("latin-1")  # noqa: E731
    hdr = {"emulator": txt(1, 50), "author": txt(51, 255), "game": txt(306, 255),
           "frames": total, "undo": undo, "from_savestate": bool(from_state)}
    frames = []
    for f in range(total):
        o = P2M2_FRAMES_AT + f * P2M2_FRAME + port * P2M2_PORT
        if o + P2M2_PORT > len(data):
            raise ValueError(f"p2m2 ends at frame {f} of {total}")
        g1, g2, rx, ry, lx, ly = data[o:o + 6]
        frames.append(((~(g1 | g2 << 8)) & 0xFFFF, sticks_word(rx, ry, lx, ly)))
    return hdr, frames


def write_p2m2(frames, game="", author="nm_pad", emulator="nm_pad", from_savestate=False):
    """A version-1 .p2m2 with port 0 from `frames` and port 1 neutral."""
    out = bytearray(P2M2_FRAMES_AT + P2M2_FRAME * len(frames))
    out[0] = 1
    for o, n, s in ((1, 50, emulator), (51, 255, author), (306, 255, game)):
        b = s.encode("latin-1")[:n - 1]
        out[o:o + len(b)] = b
    struct.pack_into("<IIB", out, P2M2_HEADER, len(frames), 0, int(from_savestate))
    for f, (b, s) in enumerate(frames):
        for port, (bb, ss) in enumerate(((b, s), (0, sticks_word()))):
            o = P2M2_FRAMES_AT + f * P2M2_FRAME + port * P2M2_PORT
            low = ~bb & 0xFFFF
            out[o:o + 6] = bytes([low & 0xFF, low >> 8, ss & 0xFF, (ss >> 8) & 0xFF,
                                  (ss >> 16) & 0xFF, ss >> 24])
            for name, i in P2M2_PRESSURE.items():
                out[o + i] = 0xFF if bb & BIT[name] else 0
    return bytes(out)


def frames_to_steps(frames):
    steps = []
    for b, s in frames:
        if steps and steps[-1][1:3] == (b, s):
            steps[-1] = (steps[-1][0] + 1,) + steps[-1][1:]
        else:
            steps.append((1, b, s, 0, 0, 0))
    return steps


def steps_to_frames(steps):
    """For the GUI's player: waits cannot be kept, so they are dropped."""
    return [(b, s) for n, b, s, *_ in steps for _ in range(n)]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("check").add_argument("script")
    p = sub.add_parser("p2m2")
    p.add_argument("recording")
    p = sub.add_parser("to-p2m2")
    p.add_argument("script")
    p.add_argument("out")
    a = ap.parse_args()
    if a.cmd == "check":
        steps = parse_script(open(a.script).read())
        for st in steps:
            print(format_step(*st))
        print(f"# {len(steps)} steps, {sum(s[0] for s in steps)} reads plus waits", file=sys.stderr)
    elif a.cmd == "p2m2":
        hdr, frames = read_p2m2(open(a.recording, "rb").read())
        print(f"# from {a.recording}: {hdr['frames']} frames, game {hdr['game']!r}, "
              f"{'from a savestate' if hdr['from_savestate'] else 'from power on'}")
        print("# frames are vsyncs; the hook counts the game's pad reads: check the counts")
        for st in frames_to_steps(frames):
            print(format_step(*st))
    else:
        steps = parse_script(open(a.script).read())
        if any(st[3] for st in steps):
            print("warning: 'after' waits are dropped in a .p2m2", file=sys.stderr)
        open(a.out, "wb").write(write_p2m2(steps_to_frames(steps)))


if __name__ == "__main__":
    main()
