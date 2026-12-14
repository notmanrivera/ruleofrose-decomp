#!/usr/bin/env python3
"""Check tools/shapes.py against real ee-gcc 2.96 output: each function of
tests/shapes_probes.cpp is compiled twice (-DA and -DB, two source forms of
one shape), and shapes.py must name the probe's shape first.

    tools/.venv/Scripts/python.exe tests/shapes_probes.py          # all probes
    tools/.venv/Scripts/python.exe tests/shapes_probes.py p_likely # and print its diff

The probes are our own code (no game code). Variant A plays the game, B the
draft. Uses `ee-cc` when it is on PATH (inside the ror-build image), else
runs it in the ror-build docker image as tools/match.py does. Writes only
under build/shapes_probes/.
"""
import difflib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import shapes  # noqa: E402

SRC = "tests/shapes_probes.cpp"
OUT = "build/shapes_probes"
FLAGS = "-Os -G0 -fno-exceptions -fno-strict-aliasing -x c++".split()

# probe -> the shape it was written to show
WANT = {
    "p_store": "S-store-order", "p_movn": "S-movn", "p_width": "S-width",
    "p_signed": "S-signed", "p_tail": "S-tailcall", "p_switch": "S-switch",
    "p_loop": "S-loop", "p_addu": "S-addu-order", "p_frame": "S-frame",
    "p_copy": "S-copy", "p_compare": "S-blocks", "p_likely": "S-likely",
    "p_blocks": "S-blocks", "p_hi16": "S-hi16", "p_float": "S-float",
    "p_inline": "S-inline", "p_regs": "S-regs",
}


def compile_variant(v):
    out = f"{OUT}/probe_{v}.o"
    (ROOT / OUT).mkdir(parents=True, exist_ok=True)
    cmd = ["ee-cc", "ee-gcc2.96", *FLAGS, f"-D{v}", "-c", SRC, "-o", out]
    if not shutil.which("ee-cc"):
        import match  # docker helpers; needs the ror-build image
        cmd = [match.docker(), "run", "--rm", *match.image_args(), *cmd]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    return ROOT / out


def listings(obj):
    """{function: [rabbitizer lines with '# R_MIPS_xx sym' notes]}"""
    import rabbitizer
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    with open(obj, "rb") as f:
        elf = ELFFile(f)
        text = elf.get_section_by_name(".text")
        data = text.data()
        idx = elf.get_section_index(".text")
        symtab = elf.get_section_by_name(".symtab")
        rels = {}
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection) and sec.name in (".rel.text", ".rela.text"):
                st = elf.get_section(sec["sh_link"])
                for r in sec.iter_relocations():
                    s = st.get_symbol(r["r_info_sym"])
                    name = s.name or (elf.get_section(s["st_shndx"]).name
                                      if isinstance(s["st_shndx"], int) else "")
                    kind = {4: "R_MIPS_26", 5: "R_MIPS_HI16", 6: "R_MIPS_LO16"}.get(r["r_info_type"], "R_MIPS_%d" % r["r_info_type"])
                    rels[r["r_offset"]] = f"{kind} {name}"
        funcs = sorted((s["st_value"], s["st_size"], s.name) for s in symtab.iter_symbols()
                       if s["st_info"]["type"] == "STT_FUNC" and s["st_shndx"] == idx)
    out = {}
    for addr, size, name in funcs:
        lines = []
        for o in range(addr, addr + size, 4):
            w = int.from_bytes(data[o:o + 4], "little")
            ins = rabbitizer.Instruction(w, vram=o, category=rabbitizer.InstrCategory.R5900)
            note = f"  # {rels[o]}" if o in rels else ""
            lines.append(f"{o:06X}: {ins.disassemble()}{note}")
        out[name.split("__")[0]] = lines
    return out


def main():
    a, b = listings(compile_variant("A")), listings(compile_variant("B"))
    first = 0
    for name, want in WANT.items():
        g, o = shapes.parse_listing("\n".join(a[name])), shapes.parse_listing("\n".join(b[name]))
        res, edits = shapes.analyse(g, o)
        ids = [r.sid for r in res]
        rank = ids.index(want) + 1 if want in ids else None
        first += rank == 1
        print(f"{name:10} want {want:14} rank {rank}  got {' '.join(ids[:4])}  ({edits} edits)")
        if name in sys.argv[1:]:
            print("\n".join(difflib.unified_diff([x.raw for x in g], [x.raw for x in o],
                                                 "A", "B", n=2, lineterm="")))
    print(f"shape named first in {first} of {len(WANT)} probes")


if __name__ == "__main__":
    main()
