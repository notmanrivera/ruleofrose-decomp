#!/usr/bin/env python3
"""Run a static initializer (or any straight-line function) on paper and
print the table it fills.

    tools/.venv/Scripts/python.exe tools/sinit.py <function>          # e.g. __static_initialization_and_destruction_0, wrdSrvInitTerm
    tools/.venv/Scripts/python.exe tools/sinit.py <function> --all    # also stores through $sp / unknown bases
    tools/.venv/Scripts/python.exe tools/sinit.py --list [--file f]   # the game's static initializers

C++ globals with constructors or non-constant initializers are filled by a
per-file function (`__static_initialization_and_destruction_0`, or a
func_ the .ctors table points at). Reading their stores one by one is how a
table's layout and values show up: which slot holds which function pointer,
which float, which string. This walks the function's asm (the whole-file
asm/<file>.s) once from top to bottom, tracking registers through lui,
addiu/ori/addu/daddu/or/sll, lw-free moves and the %hi/%lo pairs; every
sw/sh/sb/swc1/sd to a known address is recorded as `symbol+offset = value`,
values that are addresses printed as the symbol they point at, floats as
floats. Branches are not followed (both sides' stores are listed, in order);
a call clobbers $v0/$v1/$a0-$a3/$t0-$t9. Idea from RosePan's sinit.py
(wagrenier/RosePan, no licence: only the idea is used, the code is ours).
"""
import argparse
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)\s*(.*)$")
START = re.compile(r"^\s*(?:glabel|alabel|jlabel)\s+(\S+)")
REG = {f"${n}": n for n in ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3",
                            "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
                            "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]}
NUMREG = {f"${i}": n for i, n in enumerate(["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1",
                                            "t2", "t3", "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3",
                                            "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp",
                                            "fp", "ra"])}
CLOBBER = ["v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9", "at"]


def symbol_table():
    """address -> name and name -> address, from the generated and manual lists."""
    by_name, by_addr = {}, {}
    for p in (ROOT / "symbols/symbol_addrs.txt", ROOT / "config/symbol_addrs_manual.txt"):
        if not p.exists():
            continue
        for ln in p.read_text(errors="replace").splitlines():
            m = re.match(r"\s*([^\s=/]+)\s*=\s*0x([0-9A-Fa-f]+)", ln)
            if m:
                a = int(m.group(2), 16)
                by_name[m.group(1)] = a
                by_addr.setdefault(a, m.group(1))
    return by_name, by_addr


def sym_addr(name, by_name):
    m = re.match(r"(?:D|func|jtbl)_([0-9A-F]{8})$", name)
    if m:
        return int(m.group(1), 16)
    return by_name.get(name)


def describe(v, by_addr):
    if v is None:
        return "?"
    v &= 0xFFFFFFFF
    if v in by_addr:
        return by_addr[v]
    if 0x00100000 <= v < 0x00900000:
        return f"D_{v:08X}"
    f = struct.unpack("<f", struct.pack("<I", v))[0]
    if v and 1e-6 < abs(f) < 1e7 and (v & 0xFFF) == 0:
        return f"0x{v:08X} ({f:g}f)"
    return f"{v} (0x{v:X})" if v > 9 else str(v)


def find_function(name):
    for p in sorted((ROOT / "asm").rglob("*.s")):
        rel = p.relative_to(ROOT / "asm").as_posix()
        if rel.startswith(("nonmatchings/", "data/")):
            continue
        text = p.read_text(errors="replace")
        if f"glabel {name}\n" not in text and f"alabel {name}\n" not in text:
            continue
        out, on = [], False
        for ln in text.splitlines():
            if on and ln.strip() == f"endlabel {name}":
                break
            m = START.match(ln)
            if m and not m.group(1).startswith(".L"):
                if on:
                    break
                on = m.group(1) == name
                continue
            if on:
                mi = INSN.match(ln)
                if mi:
                    out.append((int(mi.group(1), 16), mi.group(3), mi.group(4)))
        return rel[:-2], out
    return None, []


def operand(tok, regs, by_name):
    tok = tok.strip()
    r = REG.get(tok) or NUMREG.get(tok)
    if r:
        return regs.get(r)
    m = re.fullmatch(r"%hi\(([^)]+)\)", tok)
    if m:
        a = sym_addr(m.group(1), by_name)
        return None if a is None else ((a + 0x8000) >> 16)
    m = re.fullmatch(r"%lo\(([^)]+)\)", tok)
    if m:
        a = sym_addr(m.group(1), by_name)
        return None if a is None else (((a & 0xFFFF) ^ 0x8000) - 0x8000)
    m = re.fullmatch(r"\((0x[0-9A-Fa-f]+) >> 16\)", tok)
    if m:
        return int(m.group(1), 16) >> 16
    m = re.fullmatch(r"\((0x[0-9A-Fa-f]+) & 0xFFFF\)", tok)
    if m:
        return int(m.group(1), 16) & 0xFFFF
    try:
        return int(tok, 0)
    except ValueError:
        return None


def mem_operand(tok, regs, by_name):
    m = re.fullmatch(r"(.*)\((\$\w+)\)", tok.strip())
    if not m:
        return None
    off = operand(m.group(1) or "0", regs, by_name)
    base = regs.get(REG.get(m.group(2)) or NUMREG.get(m.group(2)))
    if off is None or base is None:
        return None
    return (base + off) & 0xFFFFFFFF


def run(insns, by_name):
    regs = {"zero": 0}
    fregs = {}
    stores = []
    pending = None                  # a call waits for its delay slot
    for i, (addr, op, args) in enumerate(insns):
        if pending is not None and i == pending[0]:
            pass
        elif pending is not None:
            stores.append(pending[1:-1] + ((regs.get("a0"), regs.get("a1")),))
            for r in CLOBBER:
                regs[r] = None
            pending = None
        a = [x.strip() for x in re.split(r",\s*(?![^()]*\))", args)] if args else []
        dst = REG.get(a[0]) or NUMREG.get(a[0]) if a else None
        if op == "lui":
            v = operand(a[1], regs, by_name)
            regs[dst] = None if v is None else (v << 16) & 0xFFFFFFFF
        elif op in ("addiu", "daddiu", "addi"):
            s, v = operand(a[1], regs, by_name), operand(a[2], regs, by_name)
            regs[dst] = None if s is None or v is None else (s + v) & 0xFFFFFFFF
        elif op == "ori":
            s, v = operand(a[1], regs, by_name), operand(a[2], regs, by_name)
            regs[dst] = None if s is None or v is None else (s | (v & 0xFFFF))
        elif op in ("addu", "daddu", "or"):
            s, t = operand(a[1], regs, by_name), operand(a[2], regs, by_name)
            regs[dst] = None if s is None or t is None else ((s + t) if op != "or" else (s | t)) & 0xFFFFFFFF
        elif op == "move":
            regs[dst] = operand(a[1], regs, by_name)
        elif op == "sll":
            s, v = operand(a[1], regs, by_name), operand(a[2], regs, by_name)
            regs[dst] = None if s is None or v is None else (s << v) & 0xFFFFFFFF
        elif op == "mtc1":
            fregs[a[1]] = operand(a[0], regs, by_name)
        elif op in ("sw", "sh", "sb", "sd", "swc1"):
            where = mem_operand(a[1], regs, by_name)
            val = fregs.get(a[0]) if op == "swc1" else operand(a[0], regs, by_name)
            size = {"sw": 4, "sh": 2, "sb": 1, "sd": 8, "swc1": 4}[op]
            stores.append((addr, where, size, val, op, a[1]))
        elif op in ("jal", "jalr"):
            pending = (i + 1, addr, "call", 0, a[0] if a else "?", op, None)
            continue
        elif op in ("lw", "lh", "lhu", "lb", "lbu", "ld", "lq", "lwc1", "mfc1", "addiu.s") or dst:
            if dst and dst != "zero":
                regs[dst] = None
    if pending is not None:
        stores.append(pending[1:-1] + ((regs.get("a0"), regs.get("a1")),))
    return stores


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name", nargs="?")
    ap.add_argument("--all", action="store_true", help="also stores whose address is unknown")
    ap.add_argument("--list", action="store_true", help="the game's static initializers")
    ap.add_argument("--file")
    a = ap.parse_args()
    by_name, by_addr = symbol_table()
    if a.list:
        # the ELF's .ctors table: -1, the constructors' entry thunks, 0
        from elftools.elf.elffile import ELFFile
        e = ELFFile(open(ROOT / "disc/SLUS_214.48", "rb"))
        d = e.get_section_by_name(".ctors").data()
        for v in struct.unpack(f"<{len(d) // 4}I", d):
            if v in (0, 0xFFFFFFFF):
                continue
            n = by_addr.get(v, f"func_{v:08X}")
            file, insns = find_function(n)
            calls = [x[2] for x in insns if x[1] == "jal"]
            print(f".ctors 0x{v:08X} {n} ({file}): calls {', '.join(calls) or 'nothing'}")
        return
    if not a.name:
        ap.error("give a function name, or --list")
    file, insns = find_function(a.name)
    if not insns:
        sys.exit(f"{a.name}: not found in the whole-file asm")
    print(f"# {a.name} ({file}, {len(insns)} instructions)\n")
    for addr, where, size, val, op, raw in run(insns, by_name):
        if where == "call":
            a0, a1 = raw
            args = ", ".join(describe(x, by_addr) for x in (a0, a1) if x is not None)
            print(f"  0x{addr:08X}  call {val}" + (f"({args})" if args else ""))
            continue
        if where is None:
            if a.all:
                print(f"  0x{addr:08X}  {op} {raw} = {describe(val, by_addr)}")
            continue
        base = max((x for x in by_addr if x <= where and where - x < 0x10000), default=None)
        loc = f"{by_addr[base]}+0x{where - base:X}" if base is not None else f"D_{where:08X}"
        print(f"  0x{addr:08X}  {loc} ({size} B) = {describe(val, by_addr)}")


if __name__ == "__main__":
    main()
