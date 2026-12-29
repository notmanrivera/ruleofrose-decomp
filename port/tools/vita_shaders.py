#!/usr/bin/env python3
"""Compiles the shaders for a PS Vita (port/src/host/gxm/*.cg) into gxm/shaders.h,
and how long each is into gxm/steps.h.

    port/tools/vita_shaders.py VCG            make them again
    port/tools/vita_shaders.py VCG --check    only compare with what is there

VCG is the program `vcg` of VitaGX, an open compiler from Cg to the chip's own
code (https://github.com/Code-Grub/VitaGX, tools/vcg, zlib licence), built from its
source at the commit below:

    cmake -S VitaGX/tools/vcg -B build-vcg && cmake --build build-vcg --target vcg

No build of the port needs it: both are kept in the repository. The shaders
are ours; nothing of VitaGX's is in the result but the code its compiler makes.
Each is also run by vcg's evaluator on a PC against its own source, with
numbers of the GS's sizes (TRY in gs_f.cg). What the chip does is another matter: tests/card.cpp.
"""
import itertools
import os
import subprocess
import sys
import tempfile

COMMIT = "cbe4b9f2bf83d37c40e42af05128c7e86743031b"
HERE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "src", "host", "gxm")
SEEDS = "4000"


def programs():
    for fog, ahead in itertools.product(range(2), repeat=2):
        yield "gs_v%d%d" % (fog, ahead), "gs_v.cg", {"FOG": fog, "AHEAD": ahead}
    yield "show_v", "show_v.cg", {}
    for look in range(2):
        yield "show_f%d" % look, "show_f.cg", {"LOOK": look}
    for out, fog, kill, tex in itertools.product(range(3), range(2), range(2), range(5)):
        yield "gs_f%d%d%d%d" % (out, fog, kill, tex), "gs_f.cg", {"OUT": out, "FOG": fog, "KILL": kill, "TEX": tex}
    for out, fog, kill in itertools.product(range(2), repeat=3):
        yield "gs_fast%d%d%d" % (out, fog, kill), "gs_fast.cg", {"OUT": out, "FOG": fog, "KILL": kill}
    for out, fog, kill, tex in itertools.product(range(2), range(2), range(3), range(5)):
        yield "gs_lean%d%d%d%d" % (out, fog, kill, tex), "gs_lean.cg", {"OUT": out, "FOG": fog, "KILL": kill, "TEX": tex}


def run(args):
    done = subprocess.run(args, capture_output=True, text=True)
    if done.returncode:
        sys.exit("%s\n%s%s" % (" ".join(args), done.stdout, done.stderr))
    return done.stdout + done.stderr


def tried(command, name):
    """vcg's evaluator: at the sizes of the GS all at once, or half at a time where the
    extra multiplications are more than the chip's registers hold."""
    for sizes in (3,), (1, 2):
        told = []
        for size in sizes:
            done = subprocess.run([*command, "-D", "TRY=%d" % size, "--eval", "--seeds", SEEDS],
                                  capture_output=True, text=True)
            text = done.stdout + done.stderr
            if "register number too large" in text or "out of" in text:
                break
            last = text.strip().splitlines()[-1]
            if done.returncode or not last.startswith("SAME"):
                sys.exit("%s: %s" % (name, last))
            told.append(last)
        else:
            return told[-1] + (", in two halves" if len(told) > 1 else "")
    sys.exit("%s: no room to try it\n%s" % (name, text[:2000]))


def table(what, cell, names, sizes, count=None):
    """A C array of `sizes`, a row of the last one to a line."""
    lines = ["static const %s%s = {" % (what, "".join("[%d]" % n for n in sizes))]
    row = sizes[-1]
    for k in range(0, len(names), row):
        opens = closes = ""
        size = row
        for n in range(len(sizes) - 1, 0, -1):
            opens += "{" if k % size == 0 else ""
            closes += "}" if (k + row) % size == 0 else ""
            size *= sizes[n - 1]
        cells = ", ".join(cell % ({"steps": count[n]} if count else n) for n in names[k:k + row])
        lines.append("    %s%s%s," % (opens, cells, closes))
    return lines + ["};"]


def main():
    if len(sys.argv) not in (2, 3) or sys.argv[2:] not in ([], ["--check"]):
        sys.exit(__doc__)
    vcg = os.path.abspath(sys.argv[1])
    out = ["// Made by port/tools/vita_shaders.py from the .cg files here. Do not edit.",
           "// Compiled with vcg of VitaGX (https://github.com/Code-Grub/VitaGX, zlib licence),",
           "// commit %s." % COMMIT, ""]
    names, code, count = [], 0, {}
    with tempfile.TemporaryDirectory() as tmp:
        for name, source, defines in programs():
            flags = [x for k, v in defines.items() for x in ("-D", "%s=%d" % (k, v))]
            path = os.path.join(HERE, source)
            gxp, gxs = os.path.join(tmp, "a.gxp"), os.path.join(tmp, "a.gxs")
            run([vcg, path, *flags, "-o", gxp])
            run([vcg, path, *flags, "-o", gxs])
            told = tried([vcg, path, *flags], name)
            with open(gxp, "rb") as f:
                data = f.read()
            with open(gxs) as f:
                body = f.read().split("\n.primary", 1)[1]
            steps = sum(1 for line in body.splitlines() if line.startswith("\t"))
            code += len(data)
            count[name] = steps
            data += bytes(-len(data) % 4)
            words = [int.from_bytes(data[k:k + 4], "little") for k in range(0, len(data), 4)]
            out.append("static const uint32_t k_%s[] = {    // %d instructions" % (name, steps))
            for k in range(0, len(words), 12):
                out.append("    " + " ".join("0x%X," % w for w in words[k:k + 12]))
            out.append("};")
            names.append(name)
            print("%-9s %4d instructions, %5d bytes, %s" % (name, steps, len(data), told.split(": ", 1)[1]))
    # The PC's build counts with these too (gsgl_chip.h), and needs none of the programs.
    each = out[:3] + ["// How many instructions each program in shaders.h takes.", ""]
    out += ["", "// [what goes out][fog][alpha test][texture], see gs_f.cg."]
    out += table("uint32_t *const kPixel", "k_%s", [n for n in names if n.startswith("gs_f") and n[4].isdigit()], (3, 2, 2, 5))
    each += table("uint8_t kPixelSteps", "%(steps)d", [n for n in names if n.startswith("gs_f") and n[4].isdigit()], (3, 2, 2, 5), count)
    out += ["// [what goes out][fog][alpha test], see gs_fast.cg."]
    out += table("uint32_t *const kFast", "k_%s", [n for n in names if n.startswith("gs_fast")], (2, 2, 2))
    each += table("uint8_t kFastSteps", "%(steps)d", [n for n in names if n.startswith("gs_fast")], (2, 2, 2), count)
    out += ["// [what goes out][fog][alpha test][texture], see gs_lean.cg."]
    out += table("uint32_t *const kLean", "k_%s", [n for n in names if n.startswith("gs_lean")], (2, 2, 3, 5))
    each += table("uint8_t kLeanSteps", "%(steps)d", [n for n in names if n.startswith("gs_lean")], (2, 2, 3, 5), count)
    for name, lines in ("shaders.h", out), ("steps.h", each):
        text = "\n".join(lines + [""])
        path = os.path.join(HERE, name)
        if not sys.argv[2:]:
            with open(path, "w") as f:
                f.write(text)
            continue
        with open(path) as f:
            if f.read() != text:
                sys.exit("%s is not what these sources and this vcg give" % name)
        print("%s: the same" % name)
    if sys.argv[2:]:
        return
    print("%d programs, %d bytes" % (len(names), code))


if __name__ == "__main__":
    main()
