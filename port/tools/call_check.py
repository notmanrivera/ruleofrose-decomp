#!/usr/bin/env python3
"""call_check.py OBJDUMP game.o: calls that pass arguments the PC way to a
function that reads them another way.

On the PS2 every integer argument takes one 64-bit register, so a caller that
declares `int` and a definition that takes `long long` agree. On a 32-bit PC
the arguments are on the stack and a `long long` takes two slots: everything
after it moves. This compares, from the debug information, each function's
definition with every declaration its callers were compiled with: sizes and
float or integer, argument by argument. Exit 1 if any disagree."""
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_link as g  # noqa: E402


def main():
    objdump, obj = sys.argv[1:3]
    dies = g.dwarf_dies(objdump, obj)
    types = g.TypeInfo(dies)
    unit, defs, decls = "?", {}, collections.defaultdict(lambda: collections.defaultdict(set))
    for off, d in dies.items():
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
            name = next((p for p in plain if p.startswith("func_")), None)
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
        t = types.resolve(g.attr_ref(at.get("DW_AT_type", ""))) if "DW_AT_type" in at else ("void", 0, "void")
        ret = {"float": "f", "int64": "l", "void": "v", "double": "d"}.get(t[0]) or ("i" if t[1] <= 4 else "s%d" % t[1])
        if "DW_AT_low_pc" in at:
            defs[name] = (sig, ret, unit)
        elif not dots:
            decls[name][(sig, ret)].add(unit)
    bad = 0
    for name, (sig, ret, unit) in sorted(defs.items()):
        for (dsig, dret), users in sorted(decls.get(name, {}).items()):
            why = []
            if dsig != sig:
                why.append("arguments")
            if dret != "v" and dret != ret:
                why.append("result")
            if why:
                bad += 1
                print(f"{name} ({unit}): {'/'.join(why)}: defined {ret}({sig}), used as {dret}({dsig}) in "
                      + ", ".join(sorted(users)))
    print(f"call_check: {len(defs)} C functions, {bad} declarations that disagree")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())
