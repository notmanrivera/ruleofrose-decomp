#!/usr/bin/env python3
"""PCSX2 savestates for boot tests (phase 3): one state, every draft.

    python3 tools/nm_state.py crc build/nm/run/SLUS_214.48
    python3 tools/nm_state.py patch base.p2s harness.elf draft.elf out.p2s
    python3 tools/nm_state.py diff a.p2s b.p2s [--skip 0x829000:0x8B0000 ...]

A .p2s is a zip; eeMemory.bin in it is the EE's 32 MB of main RAM
(pcsx2/SaveState.cpp, SavestateEntry_EEMemory). A state made with the
original ELF cannot run a draft: loading it restores all of RAM, cave and
trampolines included. So states are made once with the harness ELF
(nm_overlay.py --reserve N --pad, no drafts) and every draft build with the
same --reserve is written into a copy of the state: the bytes where the
draft ELF's PT_LOAD images differ from the harness ELF's (trampolines and
cave) go into eeMemory.bin. The heap starts at the same place in both
because --reserve fixes _end, so nothing else in RAM has to move.

`patch` refuses a difference outside the game's code and the cave (data
that would need the state's run-time value). Entries are copied as they
are; eeMemory.bin is written back with the same method it had (store,
deflate, or zstd if this Python can write it; else deflate, which PCSX2
reads too: SaveState.cpp opens entries with libzip).
"""
import argparse
import struct
import sys
import zipfile
from pathlib import Path

EE_ENTRY = "eeMemory.bin"
EE_SIZE = 32 * 1024 * 1024


def elf_crc(data):
    """PCSX2's game CRC of an ELF: XOR of its little-endian words
    (pcsx2/Elfheader.cpp, ElfObject::GetCRC). Names the slot files."""
    n = len(data) // 4
    crc = 0
    for (w,) in struct.iter_unpack("<I", data[:4 * n]):
        crc ^= w
    return crc


def slot_name(serial, crc, slot):
    """pcsx2/VMManager.cpp GetSaveStateFileName: "{serial} ({crc:08X}).{slot:02d}.p2s".
    With -elf and a disc the serial is the disc's and the CRC the ELF's, so
    each overlay ELF has its own slot files."""
    return f"{serial} ({crc:08X}).{slot:02d}.p2s"


def load_segments(data):
    """[(vaddr, bytes)] of an ELF's PT_LOAD file images (filesz only)."""
    if data[:4] != b"\x7fELF":
        raise ValueError("not an ELF")
    phoff, = struct.unpack_from("<I", data, 28)
    phentsize, phnum = struct.unpack_from("<HH", data, 42)
    segs = []
    for i in range(phnum):
        p_type, off, va, _, filesz, memsz, flags, _ = struct.unpack_from("<8I", data, phoff + i * phentsize)
        if p_type == 1:
            segs.append((va, data[off:off + filesz], memsz, flags))
    return segs


def image(data):
    """The ELF loaded into 32 MB: (bytes, mask of the bytes it sets)."""
    mem, known = bytearray(EE_SIZE), bytearray(EE_SIZE)
    for va, img, memsz, _ in load_segments(data):
        a = va & 0x1FFFFFF
        mem[a:a + len(img)] = img
        known[a:a + memsz] = b"\1" * memsz      # .bss: known to be zero
    return mem, known


def ranges(mask):
    out, i, n = [], 0, len(mask)
    while i < n:
        j = mask.find(b"\1", i)
        if j < 0:
            break
        k = mask.find(b"\0", j)
        k = n if k < 0 else k
        out.append((j, k))
        i = k
    return out


def elf_delta(harness, draft, allowed):
    """[(address, bytes)] where the draft ELF's load image differs from the
    harness ELF's; every range must lie in one of `allowed` [(lo, hi)]."""
    hm, hk = image(harness)
    dm, dk = image(draft)
    diff = bytearray(EE_SIZE)
    for a in range(0, EE_SIZE, 4096):       # page compare first: fast
        if hm[a:a + 4096] != dm[a:a + 4096] or hk[a:a + 4096] != dk[a:a + 4096]:
            for b in range(a, a + 4096):
                if hm[b] != dm[b] or hk[b] != dk[b]:
                    diff[b] = 1
    out = []
    for lo, hi in ranges(diff):
        lo &= ~3
        hi = (hi + 3) & ~3
        if not any(a <= lo and hi <= b for a, b in allowed):
            raise ValueError(f"draft ELF differs at {lo:08X}..{hi:08X}, outside code and cave")
        out.append((lo, bytes(dm[lo:hi])))
    return out


def text_ranges(data):
    """Executable PT_LOAD ranges of an ELF."""
    return [(va & 0x1FFFFFF, (va & 0x1FFFFFF) + len(img)) for va, img, _, flags in load_segments(data) if flags & 1]


def read_ee(p2s):
    with zipfile.ZipFile(p2s) as z:
        return z.read(EE_ENTRY)


def patch_state(src, dst, patches):
    """Copy the state `src` to `dst` with `patches` [(address, bytes)] written
    into eeMemory.bin; every other entry is copied unchanged."""
    with zipfile.ZipFile(src) as zin:
        info = zin.getinfo(EE_ENTRY)
        ee = bytearray(zin.read(EE_ENTRY))
        if len(ee) != EE_SIZE:
            raise ValueError(f"{EE_ENTRY} is {len(ee)} bytes, expected {EE_SIZE}")
        for addr, b in patches:
            a = addr & 0x1FFFFFF
            ee[a:a + len(b)] = b
        method = info.compress_type
        if method not in (zipfile.ZIP_STORED, zipfile.ZIP_DEFLATED) and not hasattr(zipfile, "ZIP_ZSTANDARD"):
            method = zipfile.ZIP_DEFLATED
        with zipfile.ZipFile(dst, "w") as zout:
            for it in zin.infolist():
                if it.filename == EE_ENTRY:
                    zi = zipfile.ZipInfo(EE_ENTRY, it.date_time)
                    zi.compress_type = method
                    zout.writestr(zi, bytes(ee))
                else:
                    zout.writestr(it, zin.read(it.filename), compress_type=it.compress_type)


def can_read(p2s):
    """False when this Python cannot unpack the state's entries (zstd
    before Python 3.14): save states with SavestateCompressionType=1."""
    with zipfile.ZipFile(p2s) as z:
        try:
            z.read(EE_ENTRY)
            return True
        except NotImplementedError:
            return False


def diff_ram(a, b, skip=(), noise=None, granule=16):
    """[(lo, hi)] of 16-byte granules that differ between two RAM images,
    leaving out `skip` ranges and granules set in `noise` (a bytearray of
    one flag per granule, from two runs of the same ELF)."""
    out = []
    n = min(len(a), len(b))
    for off in range(0, n, 4096):
        if a[off:off + 4096] == b[off:off + 4096]:
            continue
        for g in range(off, min(off + 4096, n), granule):
            if a[g:g + granule] == b[g:g + granule]:
                continue
            if any(lo <= g < hi for lo, hi in skip):
                continue
            if noise is not None and noise[g // granule]:
                continue
            if out and out[-1][1] == g:
                out[-1] = (out[-1][0], g + granule)
            else:
                out.append((g, g + granule))
    return out


def noise_mask(*images, granule=16):
    """Granules that differ between runs of the same build: not evidence."""
    n = min(len(x) for x in images)
    mask = bytearray(n // granule)
    for other in images[1:]:
        for lo, hi in diff_ram(images[0], other, granule=granule):
            for g in range(lo, hi, granule):
                mask[g // granule] = 1
    return mask


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("crc").add_argument("elf")
    p = sub.add_parser("patch")
    for k in ("base", "harness", "draft", "out"):
        p.add_argument(k)
    p.add_argument("--cave", required=True, help="lo:hi of the harness cave (from nm_overlay's layout)")
    p = sub.add_parser("diff")
    p.add_argument("a")
    p.add_argument("b")
    p.add_argument("--skip", action="append", default=[], help="lo:hi, hex")
    a = ap.parse_args()
    if a.cmd == "crc":
        crc = elf_crc(Path(a.elf).read_bytes())
        print(f"{crc:08X}  slot 1: {slot_name('SLUS-21448', crc, 1)}")
    elif a.cmd == "patch":
        h, d = Path(a.harness).read_bytes(), Path(a.draft).read_bytes()
        lo, hi = (int(x, 16) for x in a.cave.split(":"))
        delta = elf_delta(h, d, text_ranges(h) + [(lo, hi)])
        patch_state(a.base, a.out, delta)
        print(f"{len(delta)} ranges, {sum(len(b) for _, b in delta)} bytes -> {a.out}")
    else:
        skip = [tuple(int(x, 16) for x in s.split(":")) for s in a.skip]
        for lo, hi in diff_ram(read_ee(a.a), read_ee(a.b), skip):
            print(f"{lo:08X}..{hi:08X}  {hi - lo} B")


if __name__ == "__main__":
    sys.exit(main())
