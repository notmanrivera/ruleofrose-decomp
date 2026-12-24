#!/usr/bin/env python3
"""virtual_check.py OBJDUMP game.o SLUS_214.48: virtual calls that pass other
arguments than the function they reach reads.

A virtual function declared without an argument still matches on the PS2: the
register keeps the caller's value. On a PC the argument is not on the stack.
For each vtable in the user's ELF this compares, from the debug information
of game.o, the function in each slot with the declarations of that slot in
the class and its bases (and in the views that src/ calls through, VIEWS).
Exit 1 if any disagree. The views come from src/ itself: g++ writes no
debug information for a class that is only named in casts."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_link as g  # noqa: E402
import vtable_check as v  # noqa: E402

# PS2 classes (a pattern) whose virtual functions src/ calls through a view.
VIEWS = [(r"Eff[0-9A-Z]\w*", "Eff0VCall"), (r"[A-Z][a-z][a-z]Out\w*", "EmyOutVCall"), (r"[A-Z][a-z][a-z]Main", "EmyMainVCall"),
         (r"MagLifeBwnMode\w+", "MagLifeBwnModeV"), (r"MagLifeBwnCtrlMode\w+", "MagLifeBwnCtrlModeV"),
         (r"Mnu[A-Z]\w+", "MnuBase"), (r"Tsk\w+", "CmnITask")]


def signature(dies, types, d, member):
    sig, first = "", True
    for c in d["children"]:
        cd = dies[c]
        if cd["tag"] != "DW_TAG_formal_parameter":
            continue
        if first:               # `this`, however it is written
            first = False
            continue
        t = types.resolve(g.attr_ref(cd["attrs"].get("DW_AT_type", "")))
        sig += {"float": "f", "int64": "l", "double": "d"}.get(t[0]) or ("i" if t[1] <= 4 else "s%d" % t[1])
    return sig


def source_views(root=os.path.join(v.ROOT, "src")):
    """{view: {slot: (name, signature)}}, from the `virtual` lines of src/."""
    wanted, out = {view for _, view in VIEWS}, {}
    for d, _, files in os.walk(root):
        for f in files:
            if not f.endswith((".h", ".cpp")):
                continue
            with open(os.path.join(d, f), encoding="utf-8") as fh:
                text = fh.read()
            for m in re.finditer(r"^struct (\w+) \{(.*?)^\};", text, re.M | re.S):
                if m.group(1) not in wanted or m.group(1) in out:
                    continue
                slots = out[m.group(1)] = {}
                for name, args in re.findall(r"^\s*virtual\s+[^(]*?(\w+)\(([^)]*)\)", m.group(2), re.M):
                    sig = ""
                    for a in args.split(","):
                        if a.strip() not in ("", "void"):
                            sig += "f" if re.match(r"\s*float\b[^*]*$", a) else "i"
                    slots[len(slots)] = (name, sig)
    return out


def main():
    dies = g.dwarf_dies(sys.argv[1], sys.argv[2])
    ps2 = v.Elf32(sys.argv[3])
    types = g.TypeInfo(dies)
    names = {}
    for f in ("symbols/symbol_addrs.txt", "config/symbol_addrs_manual.txt"):
        with open(os.path.join(v.ROOT, f), encoding="utf-8") as fh:
            for ln in fh:
                m = re.match(r"([^\s=/]+)\s*=\s*0x([0-9A-Fa-f]+);", ln)
                if m:
                    names.setdefault(int(m.group(2), 16), []).append(m.group(1))
    defs, virtuals, bases = {}, {}, {}
    for d in dies.values():
        at = d["attrs"]
        if d["tag"] == "DW_TAG_subprogram" and "DW_AT_low_pc" in at:
            spec = dies.get(g.attr_ref(at.get("DW_AT_specification", ""))) or {"attrs": {}}
            for x in (at, spec["attrs"]):
                for key in ("DW_AT_linkage_name", "DW_AT_name"):
                    if key in x:
                        defs.setdefault(g.attr_str(x[key]), signature(dies, types, d, True))
        if d["tag"] not in ("DW_TAG_structure_type", "DW_TAG_class_type") or "DW_AT_name" not in at:
            continue
        name = g.attr_str(at["DW_AT_name"])
        for c in d["children"]:
            cd = dies[c]
            if cd["tag"] == "DW_TAG_inheritance":
                b = dies.get(g.attr_ref(cd["attrs"].get("DW_AT_type", "")))
                if b and "DW_AT_name" in b["attrs"]:
                    bases.setdefault(name, set()).add(g.attr_str(b["attrs"]["DW_AT_name"]))
            loc = re.search(r"DW_OP_constu: (\d+)", cd["attrs"].get("DW_AT_vtable_elem_location", ""))
            if cd["tag"] == "DW_TAG_subprogram" and loc:
                virtuals.setdefault(name, {})[int(loc.group(1))] = (
                    g.attr_str(cd["attrs"].get("DW_AT_name", "?")), signature(dies, types, cd, True))
    for view, slots in source_views().items():
        virtuals.setdefault(view, slots)
    bad, checked, unseen = {}, 0, []
    for addr, syms in sorted(names.items()):
        cls = next((s[4:] for s in syms if s.startswith("_vt$")), None)
        if not cls:
            continue
        plain = re.sub(r"^\d+", "", cls)
        todo, chain = [plain] + [view for pat, view in VIEWS if re.fullmatch(pat, plain)], []
        while todo:
            c = todo.pop()
            if c not in chain:
                chain.append(c)
                todo += bases.get(c, ())
        chain = [c for c in chain if c in virtuals]
        if not chain:
            unseen.append(plain)
            continue
        i = slot = 0
        size = max(max(virtuals[c]) for c in chain) + 1
        while i < size:
            theirs = ps2.word(addr + 8 + 8 * slot + 4)
            slot += 1
            mine = names.get(theirs, [])
            if any(x.startswith("_$_") for x in mine) or (slot == 1 and "vfunc01" in str(virtuals[chain[0]].get(1))):
                i += 2
                continue
            sig = next((defs[x] for x in mine if x in defs), None)
            for c in chain:
                if sig is not None and i in virtuals[c]:
                    checked += 1
                    if not virtuals[c][i][1].startswith(sig):    # an argument too many does no harm
                        bad.setdefault((c, virtuals[c][i], sig), []).append(mine[0])
            i += 1
    for (c, (name, decl), sig), users in sorted(bad.items()):
        print(f"{c}::{name}({decl}) reaches ({sig}): " + ", ".join(sorted(set(users))))
    if unseen:
        print("no virtual declarations for: " + ", ".join(unseen))
    print(f"virtual_check: {checked} slots, {len(bad)} declarations that disagree")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
