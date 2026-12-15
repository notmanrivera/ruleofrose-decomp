#!/usr/bin/env python3
"""Audit config/splits.tsv: score every file boundary with compiler fingerprints.

    tools/.venv/bin/python tools/tu_bounds.py                 # from the build (map, asm/, rom)
    tools/.venv/bin/python tools/tu_bounds.py --stub DIR      # without the game: compile src/ with stubs
    ... --out build/tu_bounds.tsv --suspects build/tu_bounds_suspects.tsv

split_files.py places the cuts; this tool checks them, one fingerprint per
column, and lists the cuts that some evidence argues against and the places
where evidence asks for a cut that splits.tsv does not have. It changes
nothing. What ee-gcc 2.96 -Os does that the columns rely on (checked by
compiling, notes/research/duet-2026-12/task23-tu-bounds.md):

  ro_cross  a translation unit's .rodata follows its .text order (strings at
            first use, jump tables and local statics at their function;
            file-scope const tables go to the END of the unit's .rodata), so
            the functions before a cut use the .rodata before the matching
            .rodata cut and those after it the .rodata after it. Counted:
            references from one side into the other side's .rodata (a shared
            extern const is the innocent explanation).
  pad16     every .rodata item is 8-aligned except jump tables (16) and
            explicitly 16-aligned data (VU vectors), so >= 8 zero bytes past
            the 8-aligned end of a string or jump table, before a 16-aligned
            string, cannot happen inside one unit: a unit starts there (or an
            unused 8-byte zero local static sits there).
  jt_align  a unit that owns a jump table starts its .rodata at a multiple
            of 16 (R2/R5/R6).
  calls     calls are local: a call to the next function is in the same file
            99.7% of the time, within 16 functions ~89%, beyond 64 ~3%.
            call_E sums -log(1 - p(distance)) over the calls that cross the
            cut (0 = nothing crosses); short = crossing calls over <= 4
            functions. Weak alone (AUC 0.63), useful with the rest.
  ctor      a function that stores class X's vtable (a constructor or
            destructor) is in the file that holds X's methods (104 of the 109
            compiled ones are): one outside it, next to a cut, says the cut
            is on the wrong side of it. Three or more unrelated classes are
            the members of the constructor's class instead (vtable-members,
            weak).
  throw     a declaration that marks a function of another file throw()
            (or ASM_NOTHROW): matched code needs it when the original had the
            callee earlier in the same unit, or declared it throw() in a
            header. Next-door files make the first likely.
  tags      assert paths (symbols/function_sources.tsv): window in which the
            cut must lie; a cut inside one file's run of tags is wrong.

--stub needs ee-cc on the PATH and nothing from the game: it copies src/ and
include/ to DIR, replaces every INCLUDE_ASM/INCLUDE_RODATA piece with a stub,
compiles every game file and reads addresses from the symbol names; only
compiled functions and files whose .rodata has no stub then give evidence.
"""
import argparse
import bisect
import math
import re
import shutil
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

TEXT_START = 0x00100000
GAME_END = 0x00218500           # first SDK object (split_files.py's game_end)
TEXT_END = 0x00280E88
RODATA = (0x002E5300, 0x00307F70)

# P(callee in the caller's file | distance in functions), measured on the
# 4200 compiled functions (2026-12-15, main e2d222c7; task23 note). Keys are
# bucket lower bounds: 1..7 exact, then 8, 16, 32, 64+.
P_SAME = {1: 0.997, 2: 0.973, 3: 0.967, 4: 0.908, 5: 0.991, 6: 0.930, 7: 0.934,
          8: 0.886, 16: 0.709, 32: 0.459, 64: 0.032}


def bucket(d):
    return d if d < 8 else 8 if d < 16 else 16 if d < 32 else 32 if d < 64 else 64


class Func:
    __slots__ = ("addr", "end", "name", "calls", "refs", "vts", "jtbls", "lq", "known", "file")

    def __init__(self, addr, name):
        self.addr, self.end, self.name = addr, addr, name
        self.calls, self.refs, self.vts, self.jtbls, self.lq = set(), set(), set(), set(), set()
        self.known = True      # False: a stub, nothing known about its body
        self.file = None


def load_splits():
    rows = []
    for line in (ROOT / "config/splits.tsv").read_text().splitlines():
        if line.startswith(("#", "text\t")) or not line.strip():
            continue
        t, ro, da, bs, name, conf = line.split("\t")[:6]
        rows.append(dict(text=int(t, 16), rodata=None if ro == "-" else int(ro, 16), file=name, conf=conf))
    rows.sort(key=lambda r: r["text"])
    return rows


def vt_class(sym):
    """'_vt$14MagLifeBwnCtrl' -> 'MagLifeBwnCtrl' (outer class of nested names)."""
    m = re.match(r"_vt\$(\d+)(\w+)", sym)
    if not m:
        return None
    n = int(m.group(1))
    return m.group(2)[:n]


# --------------------------------------------------------------- loaders

def load_build():
    """Functions from splat's asm/ and the build's map; bytes from the rom."""
    import split_files
    names = split_files.load_map()
    funcs = {}
    insn = re.compile(r"\s+/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)")
    for path in split_files.linked_asm():
        if "/data/" in str(path) or "/inline/" in str(path):
            continue
        label, cur = None, None
        for line in path.read_text(errors="replace").splitlines():
            m = re.match(r"(glabel|jlabel) (\S+)", line)
            if m:
                label = m.group(2) if m.group(1) == "glabel" else label
                continue
            m = insn.match(line)
            if not m:
                continue
            pc = int(m.group(1), 16)
            if not TEXT_START <= pc < TEXT_END:
                continue
            if label is not None:
                cur = funcs.setdefault(pc, Func(pc, label))
                label = None
            if cur is None:
                continue
            cur.end = max(cur.end, pc + 4)
            op, args = m.group(2), m.group(3)
            for sym in re.findall(r"%(?:lo|hi|gp_rel)\(([^)+\-\s]+)", args):
                if sym.startswith("_vt$"):
                    cur.vts.add(vt_class(sym))
                a = split_files.resolve(sym, names)
                if a is not None and RODATA[0] <= a < RODATA[1]:
                    cur.refs.add(a)
                    if sym.startswith("jtbl_"):
                        cur.jtbls.add(a)
                    if op in ("lq", "lqc2", "sq", "sqc2"):
                        cur.lq.add(a)
            if op in ("jal", "j"):
                a = split_files.resolve(args.split()[0], names)
                if a is not None:
                    cur.calls.add(a)
    out = sorted(funcs.values(), key=lambda f: f.addr)
    for f, g in zip(out, out[1:]):
        f.end = g.addr
    rom = (ROOT / "build/SLUS_214.48.rom").read_bytes()

    def read(a, n):
        o = a - TEXT_START
        return rom[o:o + n] if 0 <= o and o + n <= len(rom) else None
    return out, read, split_files.known_files(), split_files.function_classes()


def stub_tree(dest):
    """DIR/src, DIR/include and a stub for every asm piece; returns the files."""
    dest = Path(dest)
    for d in ("src", "include"):
        if (dest / d).exists():
            shutil.rmtree(dest / d)
        shutil.copytree(ROOT / d, dest / d, symlinks=True)
    ia = re.compile(r'^[ \t]*INCLUDE_ASM\(\s*"([^"]+)"\s*,\s*([^\s)]+)\s*\)', re.M)
    ir = re.compile(r'^[ \t]*INCLUDE_RODATA\(\s*"([^"]+)"\s*,\s*([^\s)]+)\s*\)', re.M)
    files = []
    for p in sorted((ROOT / "src").glob("**/*.cpp")):
        rel = p.relative_to(ROOT / "src").with_suffix("").as_posix()
        if rel.split("/")[0] == "port" or rel == "mw/i3d":
            continue
        t = p.read_text(errors="replace")
        for folder, name in ia.findall(t):
            f = dest / folder / f"{name}.s"
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(f".globl {name}\n.type {name}, @function\n{name}:\n.word 0x7000003F\n.size {name}, 4\n")
        for folder, name in ir.findall(t):
            f = dest / folder / f"{name}.s"
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(f".globl {name}\n{name}:\n")
        files.append((rel, set(n for _, n in ia.findall(t)), set(n for _, n in ir.findall(t))))
    (dest / "include_labels").mkdir(exist_ok=True)
    return files


def symbol_addrs():
    by = {}
    for p in (ROOT / "symbols/symbol_addrs.txt", ROOT / "config/symbol_addrs_manual.txt"):
        if not p.exists():
            continue
        for line in p.read_text(errors="replace").splitlines():
            m = re.match(r"\s*([^\s=/]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
            if m:
                by[m.group(1)] = int(m.group(2), 16)
    return by


def addr_name(name, syms):
    m = re.match(r"^(?:func|D|jtbl|L)_([0-9A-F]{8})$", name)
    return int(m.group(1), 16) if m else syms.get(name)


def read_object(path, stubs):
    """Functions, .text/.rodata bytes and relocations of one object."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    with open(path, "rb") as fh:
        e = ELFFile(fh)
        idx = {s.name: i for i, s in enumerate(e.iter_sections())}
        st = e.get_section_by_name(".symtab")
        ti = idx[".text"]
        text = e.get_section(ti).data()
        rodata = e.get_section(idx[".rodata"]).data() if ".rodata" in idx else b""
        funcs = sorted((s["st_value"], s["st_size"], s.name, s["st_info"]["bind"]) for s in st.iter_symbols()
                       if s["st_shndx"] == ti and s["st_info"]["type"] == "STT_FUNC")
        out = []
        for k, (off, size, name, bind) in enumerate(funcs):
            nxt = funcs[k + 1][0] if k + 1 < len(funcs) else len(text)
            out.append(dict(off=off, size=size or nxt - off, span=nxt - off, name=name,
                            local=bind == "STB_LOCAL", stub=name in stubs))
        rels, rorels = [], set()
        for sec in e.iter_sections():
            if not isinstance(sec, RelocationSection):
                continue
            target = e.get_section(sec["sh_info"]).name
            if target not in (".text", ".rodata"):
                continue
            sst = e.get_section(sec["sh_link"])
            for r in sec.iter_relocations():
                s = sst.get_symbol(r["r_info_sym"])
                sect = s["st_info"]["type"] == "STT_SECTION"
                tgt = e.get_section(s["st_shndx"]).name if sect else s.name
                if target == ".text":
                    rels.append((r["r_offset"], r["r_info_type"], sect, tgt))
                elif tgt == ".text":
                    rorels.add(r["r_offset"])      # a jump-table word
        rels.sort()
    return out, text, rodata, rels, rorels


def load_stub(dest, jobs):
    """Compile every game file against stubs and place its functions.

    A file's compiled functions are laid out from its .text start in
    splits.tsv; every stub restarts the count at the address its name gives,
    and functions after a stub with no name-address are placed backwards from
    the next anchor. Checked on main e2d222c7: 4195 of 4195 functions whose
    name gives an address land on it. Only compiled code counts as evidence:
    stubs are kept as functions with nothing known about them."""
    dest = Path(dest)
    files = stub_tree(dest)
    flags = re.search(r'^CFLAGS = "([^"]+)"', (ROOT / "tools/configure.py").read_text(), re.M).group(1)

    def comp(item):
        rel = item[0]
        out = dest / "obj" / f"{rel}.o"
        out.parent.mkdir(parents=True, exist_ok=True)
        r = subprocess.run(f"ee-cc ee-gcc2.96 {flags} -c {rel}.cpp -o {out}", shell=True,
                           cwd=dest / "src", capture_output=True, text=True)
        if r.returncode:
            print(f"tu_bounds: {rel}.cpp did not compile:\n{r.stderr[-600:]}", file=sys.stderr)
        return item, out if r.returncode == 0 else None
    with ThreadPoolExecutor(jobs) as ex:
        objs = list(ex.map(comp, files))
    rows = load_splits()
    for i, r in enumerate(rows):
        r["text_end"] = rows[i + 1]["text"] if i + 1 < len(rows) else TEXT_END
    row_of = {r["file"]: r for r in rows}
    syms = symbol_addrs()
    per = []
    for (rel, stubs, ro_stubs), obj in objs:
        if obj is None or rel not in row_of:
            continue
        fs, text, rodata, rels, rorels = read_object(obj, stubs)
        row = row_of[rel]
        known = [addr_name(f["name"], syms) if (not f["local"] or f["name"].startswith("func_")) else None
                 for f in fs]
        addr, cur = [None] * len(fs), row["text"]
        for i, f in enumerate(fs):
            if f["stub"]:
                addr[i], cur = known[i], None
                continue
            if cur is None:
                cur = known[i]
            addr[i] = cur
            if cur is not None:
                cur += f["span"]
        nxt = row["text_end"]
        for i in range(len(fs) - 1, -1, -1):
            if fs[i]["stub"]:
                nxt = known[i]
                continue
            if addr[i] is None and nxt is not None:
                addr[i] = nxt - fs[i]["span"]
            nxt = addr[i]
        bad = [(f["name"], k, a) for f, k, a in zip(fs, known, addr) if k is not None and a is not None and k != a]
        if bad:
            print(f"tu_bounds: {rel}: {len(bad)} function(s) not where their name says, e.g. {bad[0]}",
                  file=sys.stderr)
        exact_ro = bool(rodata) and not ro_stubs and row["rodata"] is not None
        per.append((rel, row, fs, addr, text, rodata if exact_ro else None, rels, rorels))
    glob = {}
    for rel, row, fs, addr, *_ in per:
        for f, a in zip(fs, addr):
            if a is not None and not f["local"]:
                glob[f["name"]] = a
    funcs, rodata_bytes = [], {}
    for rel, row, fs, addr, text, rodata, rels, rorels in per:
        if rodata is not None:
            rodata_bytes[row["rodata"]] = rodata
        by_off = {f["off"]: a for f, a in zip(fs, addr)}
        for f, a in zip(fs, addr):
            if a is None:
                continue
            F = Func(a, f["name"])
            F.file, F.known = rel, not f["stub"]
            funcs.append(F)
            if f["stub"]:
                continue
            lo, hi = f["off"], f["off"] + f["size"]
            k = bisect.bisect_left(rels, (lo,))
            his = {}
            for ro, typ, sect, tgt in rels[k:]:
                if ro >= hi:
                    break
                w = int.from_bytes(text[ro:ro + 4], "little")
                if typ == 4:                                  # R_MIPS_26: jal / j
                    t = (by_off.get((w & 0x3FFFFFF) << 2) if sect and tgt == ".text"
                         else glob.get(tgt) or addr_name(tgt, syms))
                    if t is not None and w >> 26 in (2, 3):
                        F.calls.add(t)
                elif typ in (5, 6):                           # HI16 / LO16
                    if not sect and tgt.startswith("_vt$"):
                        F.vts.add(vt_class(tgt))
                    if typ == 5:
                        his[tgt] = w & 0xFFFF
                        continue
                    lo16 = w & 0xFFFF
                    full = (his.get(tgt, 0) << 16) + (lo16 - 0x10000 if lo16 & 0x8000 else lo16)
                    if sect and tgt == ".rodata":
                        if rodata is None:
                            continue
                        a2 = row["rodata"] + full
                        if full in rorels:
                            F.jtbls.add(a2)
                    elif not sect:
                        a2 = addr_name(tgt, syms)
                        if a2 is None or not RODATA[0] <= a2 < RODATA[1]:
                            continue
                        a2 += full
                        if tgt.startswith("jtbl_"):
                            F.jtbls.add(a2)
                    else:
                        continue
                    F.refs.add(a2)
                    if w >> 26 in (0x1E, 0x1F, 0x36, 0x3E):    # lq, sq, lqc2, sqc2
                        F.lq.add(a2)
    funcs.sort(key=lambda f: f.addr)
    dedup = []
    for f in funcs:
        if dedup and dedup[-1].addr == f.addr:
            continue
        dedup.append(f)
    for f, g in zip(dedup, dedup[1:]):
        f.end = g.addr
    starts = sorted(rodata_bytes)

    def read(a, n):
        k = bisect.bisect_right(starts, a) - 1
        if k < 0:
            return None
        b = rodata_bytes[starts[k]]
        o = a - starts[k]
        return b[o:o + n] if o + n <= len(b) else None
    import split_files
    return dedup, read, split_files.known_files(), split_files.function_classes()


# --------------------------------------------------------------- fingerprints

def a8(x):
    return (x + 7) & ~7


def chunk(read, a):
    """Up to 256 bytes at a (fewer near the end of what read() knows)."""
    for n in (256, 64, 16, 8):
        b = read(a, n)
        if b:
            return b
    return None


def item_end(read, a, jt):
    """(kind, end) of the .rodata item at a: a jump table (size from its
    words, all pointing into .text), a string, or unknown."""
    if a in jt:
        n = 0
        while True:
            w = read(a + 4 * n, 4)
            if w is None or not TEXT_START <= int.from_bytes(w, "little") < TEXT_END:
                break
            n += 1
        return "jtbl", a + 4 * n
    b = chunk(read, a)
    if not b:
        return None, None
    e = b.find(b"\0")
    s = b[:e]
    if e > 0 and all(32 <= c < 127 or c in (9, 10) for c in s):
        return "str", a + e + 1
    return None, None


def is_string(read, a):
    b = chunk(read, a)
    if not b:
        return False
    e = b.find(b"\0")
    return e > 0 and all(32 <= c < 127 or c in (9, 10) for c in b[:e])


def pad16(funcs, read):
    """.rodata addresses N where a unit must start: >= 8 zero bytes past the
    8-aligned end of a string or jump table, then a 16-aligned string."""
    items, jt, lq = set(), set(), set()
    for f in funcs:
        items |= f.refs
        jt |= f.jtbls
        lq |= f.lq
    items = sorted(items)
    out = []
    for p, n in zip(items, items[1:]):
        if n % 16 or n in jt or n in lq:
            continue
        kind, e = item_end(read, p, jt)
        if e is None or e > n:
            continue
        ae = a8(e)
        z = read(ae, n - ae)
        if n >= ae + 8 and z is not None and not any(z) and is_string(read, n):
            out.append((p, n, kind))
    return out


def throw_decls(syms, glob):
    """(file, callee address) for every declaration in src/ that marks a
    function throw() (directly or by ASM_NOTHROW): a call to it compiles as
    if the callee were defined earlier in the same unit."""
    decl = re.compile(r'([A-Za-z_][\w:$]*)\s*\([^;{)]*\)\s*(?:const\s*)?(?:throw\s*\(\s*\)|ASM_NOTHROW)'
                      r'(?:\s*asm\("([^"]+)"\))?')
    out = set()
    for p in sorted((ROOT / "src").glob("**/*.cpp")):
        rel = p.relative_to(ROOT / "src").with_suffix("").as_posix()
        if rel.split("/")[0] == "port":
            continue
        for m in decl.finditer(p.read_text(errors="replace")):
            name = m.group(2) or m.group(1)
            a = addr_name(name, syms) or glob.get(name)
            if a is not None and TEXT_START <= a < GAME_END:
                out.add((rel, a))
    return sorted(out)


def analyse(funcs, read, tags, classes):
    rows = load_splits()
    game = [f for f in funcs if f.addr < GAME_END]
    addrs = [f.addr for f in game]
    idx = {a: k for k, a in enumerate(addrs)}
    starts = [r["text"] for r in rows]
    pos = {r["file"]: i for i, r in enumerate(rows)}

    def row_at(a):
        return bisect.bisect_right(starts, a) - 1

    def file_at(a):
        return rows[row_at(a)]["file"]
    for f in funcs:
        f.file = file_at(f.addr)
    ro_rows = sorted([r for r in rows if r["rodata"] is not None], key=lambda r: r["rodata"])
    for k, r in enumerate(ro_rows):
        r["rodata_end"] = ro_rows[k + 1]["rodata"] if k + 1 < len(ro_rows) else RODATA[1]

    # calls crossing each gap (gap g = before game[g])
    cross = defaultdict(list)
    for k, f in enumerate(game):
        if not f.known:
            continue
        for t in f.calls:
            j = idx.get(t)
            if j is None or j == k or abs(j - k) > 64:
                continue
            lo, hi = min(j, k), max(j, k)
            for g in range(lo + 1, hi + 1):
                cross[g].append((hi - lo, f.addr, t))

    def call_e(g):
        return sum(-math.log(1 - min(P_SAME[bucket(d)], 0.99)) for d, _, _ in cross[g])

    # .rodata: does the text cut agree with the rodata cut?
    def ro_cross(i):
        a, b = rows[i - 1], rows[i]
        if a["rodata"] is None or b["rodata"] is None or b["rodata"] != a.get("rodata_end"):
            return []
        bad = []
        for f in game[bisect.bisect_left(addrs, a["text"]):bisect.bisect_left(addrs, b["text"])]:
            bad += [(f.addr, r) for r in f.refs if b["rodata"] <= r < b["rodata_end"]]
        for f in game[bisect.bisect_left(addrs, b["text"]):bisect.bisect_left(addrs, b.get("text_end", TEXT_END))]:
            bad += [(f.addr, r) for r in f.refs if a["rodata"] <= r < b["rodata"]]
        return bad
    for i, r in enumerate(rows):
        r["text_end"] = rows[i + 1]["text"] if i + 1 < len(rows) else TEXT_END

    # vtable stores: a function that stores only vtables of classes living in
    # another file is that class's constructor/destructor
    methods = defaultdict(list)
    for a, c in classes.items():
        if TEXT_START <= a < GAME_END:
            methods[c].append(a)
    home = {}
    for c, ms in methods.items():
        cnt = Counter(file_at(a) for a in ms)
        h, n = cnt.most_common(1)[0]
        if len(ms) >= 2 and n >= 0.6 * len(ms):
            home[c] = h
    ctor, members = [], []
    for f in game:
        vts = sorted(c for c in f.vts if c)
        hs = {home[c] for c in vts if c in home}
        if not hs or f.file in hs:
            continue
        # three or more classes with no common owner (X and its XMode...):
        # the members of some other class, constructed in its constructor
        owner = [c for c in vts if all(d.startswith(c) for d in vts)]
        (ctor if owner or len(vts) < 3 else members).append(
            (f.addr, f.file, [c for c in vts if c in home], sorted(hs)))

    # assert tags
    tag_bad = [(a, src, file_at(a)) for a, src in tags
               if TEXT_START <= a < GAME_END and src[:-4] != file_at(a) and not file_at(a).startswith("unk/")]
    tag_list = sorted(tags)
    tag_addrs = [a for a, _ in tag_list]

    # throw() declarations of functions defined in another file
    glob = {f.name: f.addr for f in funcs}
    throws = [(rel, a, file_at(a)) for rel, a in throw_decls(symbol_addrs(), glob) if file_at(a) != rel]

    # .rodata start alignment for files owning a jump table
    jt_all = sorted(a for f in funcs for a in f.jtbls)
    jt_bad = set()
    for r in ro_rows:
        k = bisect.bisect_left(jt_all, r["rodata"])
        if k < len(jt_all) and jt_all[k] < r["rodata_end"] and r["rodata"] % 16:
            jt_bad.add(r["file"])

    pads = pad16(funcs, read)
    ro_starts = [r["rodata"] for r in ro_rows]

    out = []
    for i, r in enumerate(rows):
        if not i or r["text"] >= GAME_END:
            continue
        g = bisect.bisect_left(addrs, r["text"])
        prev = rows[i - 1]["file"]
        short = sorted({(d, a, t) for d, a, t in cross[g] if d <= 4})
        why = []
        if short:
            why.append(f"{len(short)} call(s) over <= 4 functions cross it")
        rx = ro_cross(i)
        if rx:
            why.append(f"{len(rx)} .rodata reference(s) to the other side's .rodata, e.g. "
                       f"0x{rx[0][0]:08X} -> 0x{rx[0][1]:08X}")
        for a, fl, cs, hs in ctor:
            if (fl == r["file"] and prev in hs) or (fl == prev and r["file"] in hs):
                why.append(f"0x{a:08X} stores the vtable of {', '.join(cs)} whose methods live in {', '.join(hs)}")
        for rel, a, cf in throws:
            if {rel, cf} == {prev, r["file"]}:
                why.append(f"{rel} declares func 0x{a:08X} of {cf} throw()")
        k = bisect.bisect_left(tag_addrs, r["text"])
        before = tag_list[k - 1] if k else None
        after = tag_list[k] if k < len(tag_list) else None
        window = ""
        if before and after and before[0] >= rows[i - 1]["text"] and after[0] < r["text_end"]:
            window = f"{before[0]:08X}..{after[0]:08X}"
            if before[1] == after[1]:
                why.append(f"inside the run of assert tags for {before[1]}")
        if r["file"] in jt_bad:
            why.append(".rodata start not 16-aligned but the file has a jump table")
        out.append(dict(text=r["text"], file=r["file"], prev=prev, conf=r["conf"],
                        ro_cross=len(rx), call_e=round(call_e(g), 1),
                        short=" ".join(f"{a:08X}->{t:08X}" for d, a, t in short),
                        tag_window=window, why="; ".join(why)))
    extra = []
    for p, nn, kind in pads:
        k = bisect.bisect_left(ro_starts, nn)
        if k < len(ro_starts) and ro_starts[k] == nn:
            continue
        users = sorted(f.addr for f in funcs if nn in f.refs)
        extra.append(("missing-rodata-cut", nn, ro_rows[max(bisect.bisect_right(ro_starts, nn) - 1, 0)]["file"],
                      f"16-aligned string after >= 8 bytes of padding past a {kind} at 0x{p:08X}; "
                      f"used by {' '.join(f'0x{a:08X}' for a in users[:4])}"))
    for a, fl, cs, hs in ctor:
        extra.append(("vtable-owner", a, fl, f"stores the vtable of {', '.join(cs)} whose methods live in "
                      f"{', '.join(hs)}" + (" (adjacent file)" if any(abs(pos[h] - pos[fl]) == 1 for h in hs) else "")))
    for a, fl, cs, hs in members:
        extra.append(("vtable-members", a, fl, f"stores the vtables of {', '.join(cs)} (members of an unknown "
                      f"class?) whose methods live in {', '.join(hs)}; weak"))
    for a, src, fl in tag_bad:
        extra.append(("assert-tag", a, fl, f"tagged {src} by its assert path"))
    for rel, a, cf in throws:
        d = abs(pos[rel] - pos[cf])
        extra.append(("throw-decl", a, cf, f"{rel} declares it throw(); {d} file(s) apart"))
    return out, extra


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--stub", metavar="DIR", help="compile src/ against stubs in DIR (no game files needed)")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--out", default=str(ROOT / "build/tu_bounds.tsv"), help="every boundary, scored")
    ap.add_argument("--suspects", default=str(ROOT / "build/tu_bounds_suspects.tsv"),
                    help="boundaries with evidence against them, and other findings")
    a = ap.parse_args()
    funcs, read, tags, classes = load_stub(a.stub, a.jobs) if a.stub else load_build()
    out, extra = analyse(funcs, read, tags, classes)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    cols = ["text", "prev", "file", "conf", "ro_cross", "call_e", "short", "tag_window", "why"]
    with open(a.out, "w") as f:
        f.write("\t".join(cols) + "\n")
        for r in out:
            f.write("\t".join(f"{r[c]:08X}" if c == "text" else str(r[c]) for c in cols) + "\n")
    with open(a.suspects, "w") as f:
        f.write("kind\taddress\tfile\tevidence\n")
        for r in out:
            if r["why"]:
                f.write(f"boundary\t{r['text']:08X}\t{r['prev']} | {r['file']}\t{r['why']}\n")
        for kind, addr, fl, ev in extra:
            f.write(f"{kind}\t{addr:08X}\t{fl}\t{ev}\n")
    n = sum(1 for r in out if r["why"])
    print(f"{len(funcs)} functions ({sum(f.known for f in funcs)} with known bodies), {len(out)} boundaries, "
          f"{n} with evidence against them; " + ", ".join(f"{k} {v}" for k, v in Counter(e[0] for e in extra).items())
          + f" -> {a.suspects}")


if __name__ == "__main__":
    main()
