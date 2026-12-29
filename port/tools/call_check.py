#!/usr/bin/env python3
"""call_check.py [--aapcs] OBJDUMP game.o [OBJECT...]: calls that pass arguments the PC way
to a function that reads them another way.

On the PS2 every integer argument takes one 64-bit register, so a caller that
declares `int` and a definition that takes `long long` agree. On a 32-bit PC
the arguments are on the stack and a `long long` takes two slots: everything
after it moves. This compares, from the debug information, each function's
definition with every declaration its callers were compiled with: sizes and
float or integer, argument by argument. Exit 1 if any disagree. With the
runtime's objects too (CMakeFiles/ror_runtime.dir), also those that the game
calls there.

--aapcs, for an ARM game.o (hard float): there floats travel in the VFP's
registers and the rest in r0-r3 and the stack, 64 bits in an even pair, so an
`int` where the definition says `float` breaks on ARM and not on x86, and one
too many does no harm. Lists only the calls that leave an argument where the
function does not look for it, or its result where the caller does not."""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_link as g  # noqa: E402


def aapcs_places(sig):
    """Where each argument of a signature travels."""
    out, core, vfp, stack = [], 0, 0, 0
    for a in re.findall(r"s\d+|\w", sig):
        size = int(a[1:]) if a[0] == "s" else 8 if a in "ld" else 4
        if a in "fd":
            vfp += vfp % 2 if a == "d" else 0
            if vfp < 16:
                out.append((a, "s%d" % vfp))
                vfp += size // 4
                continue
        else:
            core += core % 2 if a == "l" else 0
            if core < 4 and core + size // 4 <= 4:
                out.append((a, "r%d" % core))
                core += size // 4
                continue
            core = 4
        stack += stack % 8 if size == 8 else 0
        out.append((a, "sp+%d" % stack))
        stack += size
    return out


TABLE = g.load_symbol_tables()


def read(some, defs, decls, dies=None):
    """The definitions and declarations of one object, or `some` of them."""
    dies = dies or some
    types, unit = g.TypeInfo(dies), "?"
    for off, d in some.items():
        at = d["attrs"]
        if d["tag"] == "DW_TAG_compile_unit":
            unit = g.attr_str(at.get("DW_AT_name", "?")).split("/src/")[-1]
        if d["tag"] != "DW_TAG_subprogram":
            continue
        spec = dies.get(g.attr_ref(at.get("DW_AT_specification", "")))
        name = None
        for x in (d, spec):
            if x and not name:
                name = g.attr_str(x["attrs"].get("DW_AT_linkage_name", "")) or None
        for x in (d, spec):
            if x and not name:
                name = g.attr_str(x["attrs"].get("DW_AT_name", "")) or None
        if name and name.startswith("_Z"):
            # C++ names carry their types, but gen_link.py joins a free
            # function defined as C++ to callers that declare it extern "C".
            plain = [g.attr_str(x["attrs"].get("DW_AT_name", "")) for x in (d, spec) if x]
            name = next((p for p in plain if p.startswith("func_") or TABLE.get(p, (0, ""))[1] == "func"), None)
            if "DW_AT_low_pc" not in at:
                continue
        if not name:
            continue
        sig, dots = "", False
        for c in d["children"]:
            cd = dies[c]
            if cd["tag"] == "DW_TAG_formal_parameter":
                t = types.resolve(g.attr_ref(cd["attrs"].get("DW_AT_type", "")))
                sig += {"float": "f", "int64": "l", "double": "d"}.get(t[0]) or ("i" if t[1] <= 4 else "s%d" % t[1])
            elif cd["tag"] == "DW_TAG_unspecified_parameters":
                dots = True
        # A method's definition leaves its result to the declaration in the class.
        typed = next((x["attrs"] for x in (d, spec) if x and "DW_AT_type" in x["attrs"]), None)
        t = types.resolve(g.attr_ref(typed["DW_AT_type"])) if typed else ("void", 0, "void")
        ret = {"float": "f", "int64": "l", "void": "v", "double": "d"}.get(t[0]) or ("i" if t[1] <= 4 else "s%d" % t[1])
        if "DW_AT_low_pc" in at:
            defs[name] = (sig, ret, unit)
        elif not dots:
            decls[name][(sig, ret)].add(unit)


def main():
    aapcs = "--aapcs" in sys.argv
    objdump, *objs = [a for a in sys.argv[1:] if a != "--aapcs"]
    defs, decls = {}, collections.defaultdict(lambda: collections.defaultdict(set))
    read(g.dwarf_dies(objdump, objs[0]), defs, decls)
    for obj in objs[1:]:            # of the runtime, what the game can call: its C functions
        dies = g.dwarf_dies(objdump, obj)
        read({k: d for k, d in dies.items() if d["depth"] <= 1 and "DW_AT_linkage_name" not in d["attrs"]
              and ("DW_AT_external" in d["attrs"] or d["tag"] == "DW_TAG_compile_unit")}, defs,
             collections.defaultdict(lambda: collections.defaultdict(set)), dies)
    bad = 0
    for name, (sig, ret, unit) in sorted(defs.items()):
        for (dsig, dret), users in sorted(decls.get(name, {}).items()):
            why = []
            if dsig != sig and not (aapcs and aapcs_places(dsig)[:len(aapcs_places(sig))] == aapcs_places(sig)):
                why.append("arguments")
            if dret != "v" and dret != ret and not (aapcs and ret == "v"):
                why.append("result")
            if why:
                bad += 1
                print(f"{name} ({unit}): {'/'.join(why)}: defined {ret}({sig}), used as {dret}({dsig}) in "
                      + ", ".join(sorted(users)))
    print(f"call_check: {len(defs)} C functions, {bad} declarations that disagree")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())
