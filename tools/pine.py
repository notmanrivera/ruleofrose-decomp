#!/usr/bin/env python3
"""A small PINE client for PCSX2 (standard library only).

    python3 tools/pine.py status            # running / paused / shutdown
    python3 tools/pine.py read 0x0082A010   # one word
    python3 tools/pine.py dump 0x00100000 0x1000 out.bin

PCSX2 serves PINE when [EmuCore] EnablePINE = true (slot PINESlot, default
28011). Protocol, from pcsx2/PINE.cpp: a request is a u32 total length
(itself included) then one or more commands back to back; the reply is a
u32 length, one status byte (0 ok, 0xFF fail) and each command's result in
order. One bad command fails the whole batch. Requests up to 650000 bytes,
replies up to 450000 (MAX_IPC_SIZE, MAX_IPC_RETURN_SIZE).

Socket: Linux $XDG_RUNTIME_DIR/pcsx2.sock (or /tmp), macOS $TMPDIR, with
".<slot>" appended when the slot is not 28011; Windows TCP 127.0.0.1:<slot>.

There is no pause, resume, frame step or pad command. Save and load state
(opcodes 9 and 0xA) only queue the work on the emulator's CPU thread and
answer at once: wait for the file, or for a counter, before going on.
"""
import os
import socket
import struct
import sys

DEFAULT_SLOT = 28011
READ8, READ16, READ32, READ64 = 0, 1, 2, 3
WRITE8, WRITE16, WRITE32, WRITE64 = 4, 5, 6, 7
VERSION, SAVE_STATE, LOAD_STATE, TITLE, ID, UUID, GAME_VERSION, STATUS = range(8, 16)
STATUS_NAMES = {0: "running", 1: "paused", 2: "shutdown"}
MAX_REQUEST, MAX_REPLY = 650000, 450000
_RSIZE = {READ8: 1, READ16: 2, READ32: 4, READ64: 8}
_WFMT = {WRITE8: "<B", WRITE16: "<H", WRITE32: "<I", WRITE64: "<Q"}


class PineError(Exception):
    pass


def socket_path(slot=DEFAULT_SLOT):
    if sys.platform == "darwin":
        base = os.environ.get("TMPDIR", "/tmp")
    else:
        base = os.environ.get("XDG_RUNTIME_DIR", "/tmp")
    name = os.path.join(base, "pcsx2.sock")
    return name if slot == DEFAULT_SLOT else f"{name}.{slot}"


def encode(cmds):
    """Bytes of one request for [(opcode, args...)]."""
    body = bytearray()
    for op, *a in cmds:
        body.append(op)
        if op in _RSIZE:
            body += struct.pack("<I", a[0])
        elif op in _WFMT:
            body += struct.pack("<I", a[0]) + struct.pack(_WFMT[op], a[1])
        elif op in (SAVE_STATE, LOAD_STATE):
            body.append(a[0] & 0xFF)
        elif op not in (VERSION, TITLE, ID, UUID, GAME_VERSION, STATUS):
            raise ValueError(f"opcode {op}")
    return struct.pack("<I", len(body) + 4) + bytes(body)


def decode(cmds, reply):
    """Results of a batch: ints for reads and status, str for strings."""
    size, code = struct.unpack_from("<IB", reply)
    if code != 0:
        raise PineError("command failed (no VM, bad address or bad opcode)")
    out, i = [], 5
    for op, *_ in cmds:
        if op in _RSIZE:
            n = _RSIZE[op]
            out.append(int.from_bytes(reply[i:i + n], "little"))
            i += n
        elif op == STATUS:
            out.append(struct.unpack_from("<I", reply, i)[0])
            i += 4
        elif op in (VERSION, TITLE, ID, UUID, GAME_VERSION):
            n, = struct.unpack_from("<I", reply, i)
            out.append(reply[i + 4:i + 4 + n].rstrip(b"\0").decode("utf-8", "replace"))
            i += 4 + n
        else:
            out.append(None)
    if i != size:
        raise PineError(f"reply is {size} bytes, parsed {i}")
    return out


class Pine:
    def __init__(self, slot=DEFAULT_SLOT, timeout=5.0):
        if sys.platform == "win32":
            self.s = socket.create_connection(("127.0.0.1", slot), timeout)
        else:
            self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
            self.s.settimeout(timeout)
            self.s.connect(socket_path(slot))

    def close(self):
        self.s.close()

    def _recv(self, n):
        buf = bytearray()
        while len(buf) < n:
            c = self.s.recv(n - len(buf))
            if not c:
                raise PineError("PCSX2 closed the connection")
            buf += c
        return bytes(buf)

    def batch(self, cmds):
        self.s.sendall(encode(cmds))
        head = self._recv(4)
        size, = struct.unpack("<I", head)
        return decode(cmds, head + self._recv(size - 4))

    def read32(self, addr):
        return self.batch([(READ32, addr)])[0]

    def write32(self, addr, value):
        self.batch([(WRITE32, addr, value & 0xFFFFFFFF)])

    def read(self, addr, size):
        """`size` bytes from `addr` (word aligned), in batches of 64-bit reads."""
        out = bytearray()
        per = (MAX_REPLY - 5) // 8
        a, end = addr, addr + ((size + 7) & ~7)
        while a < end:
            n = min(per, (end - a) // 8)
            vals = self.batch([(READ64, a + 8 * k) for k in range(n)])
            out += b"".join(struct.pack("<Q", v) for v in vals)
            a += 8 * n
        return bytes(out[:size])

    def write(self, addr, data):
        """Data only: writing code over PINE while the EE runs races the
        recompiler's page protection (pcsx2/vtlb.cpp: the fault that drops
        compiled blocks is taken on the PINE thread). Patch code in a
        savestate instead (tools/nm_state.py)."""
        data = data + bytes(-len(data) % 4)
        per = (MAX_REQUEST - 4) // 9
        for i in range(0, len(data), 4 * per):
            chunk = data[i:i + 4 * per]
            self.batch([(WRITE32, addr + i + 4 * k, struct.unpack_from("<I", chunk, 4 * k)[0])
                        for k in range(len(chunk) // 4)])

    def status(self):
        return STATUS_NAMES.get(self.batch([(STATUS,)])[0], "?")

    def save_state(self, slot):
        self.batch([(SAVE_STATE, slot)])

    def load_state(self, slot):
        self.batch([(LOAD_STATE, slot)])


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--slot", type=int, default=DEFAULT_SLOT)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("status")
    sub.add_parser("read").add_argument("addr")
    p = sub.add_parser("dump")
    p.add_argument("addr")
    p.add_argument("size")
    p.add_argument("out")
    a = ap.parse_args()
    pine = Pine(a.slot)
    if a.cmd == "status":
        print(pine.status())
    elif a.cmd == "read":
        print(f"{pine.read32(int(a.addr, 0)):08X}")
    else:
        open(a.out, "wb").write(pine.read(int(a.addr, 0), int(a.size, 0)))


if __name__ == "__main__":
    main()
