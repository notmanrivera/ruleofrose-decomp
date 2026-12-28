#!/usr/bin/env python3
"""Where in our code an address of a PS Vita is.

    vita_where.py RORPC messages.txt               every address in the messages
    vita_where.py RORPC messages.txt 8123ABCD ...  addresses of that same start
    vita_where.py RORPC rorpc@1+0x1ABCD ...        as vita-parse-core writes them

RORPC is the file `rorpc` that the build leaves beside rorpc.vpk, and has to be of the
same build: it holds the names and lines, which the package does not. The system
places the program's code and data where it likes at each start; step 1 in messages.txt
says where. `addr2line` is vitasdk's ($VITASDK, or the PATH).
"""
import os
import re
import shutil
import struct
import subprocess
import sys

STEP_1 = re.compile(r"step 1 of .*?: (\w{3} +\d+ \d{4}) ([\d:]{8}); program at (\w{8})-(\w{8})(?:, its data at (\w{8})-(\w{8}))?")


def loads(elf):
    """(address, size, is it code) of each part that is loaded."""
    at, = struct.unpack_from("<I", elf, 28)
    size, count = struct.unpack_from("<HH", elf, 42)
    out = []
    for i in range(count):
        kind, _, address, _, _, memory, flags, _ = struct.unpack_from("<8I", elf, at + i * size)
        if kind == 1:
            out.append((address, memory, bool(flags & 1)))
    return out


def addr2line():
    name = "arm-vita-eabi-addr2line"
    own = os.path.join(os.environ.get("VITASDK", "/usr/local/vitasdk"), "bin", name)
    found = own if os.path.exists(own) else shutil.which(name)
    return found or sys.exit(f"{name} is not there: set VITASDK")


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__.strip())
    path, rest = sys.argv[1], sys.argv[2:]
    with open(path, "rb") as f:
        elf = f.read()
    if elf[:4] != b"\x7fELF":
        sys.exit(f"{path} is not the build's `rorpc` (nor is rorpc.vpk or eboot.bin)")
    linked = loads(elf)
    placed = None           # where each part was: (first, end, distance from where it was linked)
    text = ""
    if os.path.isfile(rest[0]):
        with open(rest.pop(0), encoding="utf-8", errors="replace") as f:
            text = f.read()
        m = STEP_1.search(text)
        if not m:
            sys.exit("there is no step 1 in these messages: the program did not get that far, or is an older one")
        if m[1].encode() not in elf or m[2].encode() not in elf:
            sys.exit(f"these messages are of the build of {m[1]} {m[2]}, and {path} is of another")
        ends = [int(x, 16) for x in m.groups()[2:] if x]
        placed = []
        for first, end in zip(ends[::2], ends[1::2]):
            address = linked[len(placed)][0]
            placed.append((first, end, first - address))
        print(f"build of {m[1]} {m[2]}; code at {ends[0]:08X}, linked at {linked[0][0]:08X}")
    asked = []              # (as written, linked address)
    if text and not rest:
        rest = sorted(set(re.findall(r"\b[89A-F][0-9A-F]{7}\b", text)))
        code = placed[0]
        rest = [a for a in rest if code[0] < int(a, 16) < code[1]]
        if not rest:
            print("the messages name no address in the code")
    for a in rest:
        part = re.search(r"@(\d+) *\+ *0x([0-9a-fA-F]+)", a)
        if part:
            asked.append((a, linked[int(part[1]) - 1][0] + int(part[2], 16)))
            continue
        value = int(a, 16)
        if not placed:
            sys.exit(f"{a}: give messages.txt first, which says where the program was")
        for first, end, distance in placed:
            if first <= value < end:
                if first == placed[0][0]:
                    asked.append((a, value - distance))
                else:
                    print(f"{a} = {value - distance:08X}: in the data")
                break
        else:
            print(f"{a}: not in the program")
    tool = addr2line() if asked else ""
    for name, address in asked:
        # Bit 0 of a return address says Thumb code.
        out = subprocess.run([tool, "-f", "-p", "-i", "-C", "-e", path, f"{address & ~1:x}"], capture_output=True, text=True, check=True).stdout
        print(f"{name} = {address & ~1:08X}: {out.strip()}")


if __name__ == "__main__":
    main()
