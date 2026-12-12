#!/usr/bin/env python3
"""Disassemble Rule of Rose's event scripts (the sequence VM's ELFR101 images).

    tools/.venv/Scripts/python.exe -I tools/seqdis.py W001/A168           # an area script
    tools/.venv/Scripts/python.exe -I tools/seqdis.py W001                # a chapter (world) script
    tools/.venv/Scripts/python.exe -I tools/seqdis.py G000                # the global script
    tools/.venv/Scripts/python.exe -I tools/seqdis.py W001/A168 --strings # only its strings
    tools/.venv/Scripts/python.exe -I tools/seqdis.py W001/A168 --natives # native calls only, with sub-commands
    tools/.venv/Scripts/python.exe -I tools/seqdis.py --list              # every script on the disc
    options: --iso <image> (default: the owner's US disc on E:), --file <.ARA/.WRD/.GRB already extracted>

The format is in notes/research/R32-sequence-vm.md (checked against the asm
and all 1,150 scripts). In short: scripts are MIPS code built by GCC,
packed in RTPK files (DATA/SEQ/G000.GRB member 4, DATA/SEQ/W###/W000.WRD
member 0, DATA/SEQ/W###/A###/A###.ARA member N+2), each an image starting
"ELFR101". The game runs them in a small MIPS interpreter (func_00214C24).
Three address rules make them readable:

- `jal`: only the low 16 bits count, T = imm16 * 4. T <= 0x815F is a call
  to engine native n = (T - 0x144) / 0x40 (table D_002D90F8; $a0 is the
  native's sub-command); otherwise a script function at code offset
  T - 0x8130 (code starts at file +0x30 = T 0x8160).
- `lui` 0x41/0x45 (+0x10000 for 0x42/0x46) with the next addiu/ori/lw/sw:
  link address V = 0x410000 + low half; V >= header[0x24] is data at file
  offset V - [0x24] + [0x14] (strings), below it a code address.
- addresses are shown as link addresses 0x408130 + file offset.

Our own tool, after the idea of RosePan's seqdis.py (wagrenier/RosePan, no
licence there: no code taken). Reads the disc read-only; writes nothing.
"""
import argparse
import os
import re
import struct
import sys

import rabbitizer

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import disc_scan  # noqa: E402

ISO = os.environ.get("ROR_ISO", "disc/Rule of Rose.iso")   # your own dump; set ROR_ISO or pass --iso
LINK = 0x408130                      # link address of file offset 0 of the image

# Natives (R32 section 4): number -> role. Roles from callees and the
# decompiled switches; sub-commands are $a0.
NATIVES = {
    0: "goto", 1: "reset_vars", 2: "scene_setup", 3: "yield", 4: "wait", 5: "rand",
    6: "message", 7: "message_helper7", 9: "message_helper9", 12: "lighting", 14: "debug_flag",
    16: "camera", 18: "system", 19: "pad", 20: "math", 21: "flags", 23: "trigger", 26: "spawn_task",
    27: "camera_fx", 28: "fade", 29: "scene_change", 32: "string", 33: "actor_motion", 35: "stub35",
    36: "thread_arg", 38: "game_var", 39: "engine_misc", 40: "end", 100: "actor", 106: "actor_prop",
    110: "thread", 151: "object", 152: "object_move", 155: "actor_fx", 156: "camera_vec",
    200: "text_window", 202: "actor_path", 211: "native211", 212: "enemy", 252: "sound",
    253: "movie", 281: "actor_cmd",
}


def rtpk_members(data):
    """[(offset, size)] of an RTPK pack (docs/formats/rpk.md)."""
    if data[:4] != b"RTPK":
        raise ValueError("not an RTPK pack")
    _, flags, align, num = struct.unpack_from("<hhhh", data, 8)
    pos = 0x20
    sizes = offs = None
    if flags & 1:
        sizes = struct.unpack_from(f"<{num}i", data, pos)
        pos += 4 * num
    if flags & 2:
        offs = struct.unpack_from(f"<{num}i", data, pos)
        pos += 4 * num
    if offs is None:
        raise ValueError("RTPK without an offset table")
    if sizes is None:
        ends = list(offs[1:]) + [len(data)]
        sizes = [e - o for o, e in zip(offs, ends)]
    return list(zip(offs, sizes))


def find_image(pack):
    for off, size in rtpk_members(pack):
        if pack[off:off + 8] == b"ELFR101\0":
            return pack[off:off + size]
    raise ValueError("no ELFR101 member in this pack")


def disc_path(script_id):
    m = re.fullmatch(r"[Ww](\d{3})/[Aa](\d{3})", script_id)
    if m:
        w, a = m.groups()
        return f"/DATA/SEQ/W{w}/A{a}/A{a}.ARA"
    m = re.fullmatch(r"[Ww](\d{3})", script_id)
    if m:
        return f"/DATA/SEQ/W{m.group(1)}/W000.WRD"
    if script_id.upper() == "G000":
        return "/DATA/SEQ/G000.GRB"
    raise SystemExit(f"{script_id}: give W###/A###, W### or G000")


def disc_files(iso):
    f = open(iso, "rb")
    vol = disc_scan.open_image(f)
    return vol, {p.upper(): (lba, n) for p, lba, n in vol.walk()}


def text_at(img, off):
    end = img.find(b"\0", off)
    if end < 0 or end - off > 0x400:
        return None
    raw = img[off:end]
    try:
        s = raw.decode("cp932")
    except UnicodeDecodeError:
        return None
    return s if s and all(c.isprintable() or c in "\n\t" for c in s) else None


def disassemble(img, mode):
    hdr = struct.unpack_from("<8I", img, 0x10)
    end_link, code_size, data_size, w1c, gp_link, data_link = hdr[0], hdr[1], hdr[2], hdr[3], hdr[4], hdr[5]
    words = struct.unpack_from(f"<{(code_size - 0x30) // 4}I", img, 0x30)
    # function starts: jal targets inside the image, and prologues
    starts = set()
    for i, w in enumerate(words):
        if w >> 16 == 0x27BD and (w & 0x8000):
            starts.add(0x30 + 4 * i)
        if w >> 26 == 3:
            t = (w & 0xFFFF) * 4
            if t > 0x815F:
                starts.add(t - 0x8130)
    out = []
    if mode == "all":
        out.append(f"; ELFR101  code 0x{code_size:X} B, data 0x{data_size:X} B, data link 0x{data_link:X}, "
                   f"end link 0x{end_link:X}, gp link 0x{gp_link:X}, [0x1C] 0x{w1c:X}")
    lui = {}                            # reg -> link base from lui 0x41/0x42/0x45/0x46
    a0 = None
    for i, w in enumerate(words):
        off = 0x30 + 4 * i
        if off in starts and mode == "all":
            out.append(f"\nsub_{off:05X}:")
        ins = rabbitizer.Instruction(w, LINK + off, rabbitizer.InstrCategory.R5900)
        name = ins.getOpcodeName()
        text = ins.disassemble()
        note = ""
        op = w >> 26
        rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 3:                     # jal
            t = imm * 4
            if t <= 0x815F:
                n = (t - 0x144) >> 6
                note = f"native {n} {NATIVES.get(n, '?')}" + (f" sub {a0}" if a0 is not None else "")
                if mode == "natives":
                    out.append(f"{LINK + off:08X}  {note}")
            else:
                note = f"call sub_{t - 0x8130:05X}"
        elif op == 15:                  # lui
            if imm in (0x41, 0x45):
                lui[rt] = 0x410000
            elif imm in (0x42, 0x46):
                lui[rt] = 0x420000
            else:
                lui.pop(rt, None)
        elif rs in lui and op in (9, 13, 35, 43, 49, 57):   # addiu ori lw sw lwc1 swc1
            v = lui[rs] + (imm if op == 13 else simm)
            if v >= data_link:
                foff = v - data_link + code_size
                s = text_at(img, foff) if foff < len(img) else None
                note = f"data +0x{foff:X}" + (f' "{s}"' if s else "")
                if s and mode == "strings":
                    out.append(f"{LINK + off:08X}  {s}")
            else:
                note = f"code sub_{v - LINK:05X}"
            if op in (9, 13) and rt != rs:
                lui.pop(rt, None)
        elif op in (9, 13) and rs == 0 and rt == 4:          # a0 = constant: native sub-command
            a0 = imm if op == 13 else simm
        if mode == "all":
            out.append(f"  {LINK + off:08X} {off:05X}  {w:08X}  {text:<36}" + (f"; {note}" if note else ""))
        if name in ("jal", "jalr"):
            pass
        elif op in (9, 13) and rt == 4 and rs == 0:
            pass
        elif rt == 4 and op not in (43, 41, 40, 57, 0x3F, 4, 5, 1):  # a0 written otherwise
            a0 = None
        if op == 0 and (w & 63) == 8 and rs == 31:          # jr ra: function end
            lui.clear()
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("script", nargs="?")
    ap.add_argument("--iso", default=ISO)
    ap.add_argument("--file", help="an extracted .ARA/.WRD/.GRB instead of the disc")
    ap.add_argument("--list", action="store_true")
    g = ap.add_mutually_exclusive_group()
    g.add_argument("--strings", action="store_true")
    g.add_argument("--natives", action="store_true")
    a = ap.parse_args()
    if a.list:
        _, files = disc_files(a.iso)
        for p in sorted(files):
            if p.startswith("/DATA/SEQ/") and p.endswith((".ARA", ".WRD", ".GRB")):
                print(p)
        return
    if a.file:
        pack = open(a.file, "rb").read()
    else:
        if not a.script:
            ap.error("give a script id, --file or --list")
        vol, files = disc_files(a.iso)
        path = disc_path(a.script)
        if path.upper() not in files:
            sys.exit(f"{path}: not on the disc")
        lba, n = files[path.upper()]
        pack = vol.read(lba, n)
    img = find_image(pack)
    mode = "strings" if a.strings else "natives" if a.natives else "all"
    sys.stdout.write("\n".join(disassemble(img, mode)) + "\n")


if __name__ == "__main__":
    main()
