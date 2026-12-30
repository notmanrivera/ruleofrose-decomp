#!/usr/bin/env python3
"""Resolve the PC port's link: what the game objects reference and nothing
defines yet (data still in asm, asm-only functions, the PS2 SDK and rx).

    gen_link.py --nm NM --objdump OBJDUMP --cxxfilt CXXFILT --out-dir DIR \
                [--leading-underscore] [--aapcs] [--moved [--ram-at ADDR]] OBJECT...

Run by port/CMakeLists.txt between compiling and linking. It reads
`nm` of every object (game and runtime), the DWARF declarations the
compiler wrote for what they call (`objdump --dwarf=info`, for return
types and argument sizes) and the relocations of each function's section
(`objdump -r`, for the boot-path report), and writes into DIR:

- ror_guest.ld: an implicit linker script. Data that still lives in the
  game's own image (`D_XXXXXXXX`, named .data/.bss symbols, GCC2 vtables
  and static members) become absolute symbols at their PS2 address: the
  runtime maps the user's ELF there (port/src/host/guest_memory.cpp), so
  pointers stored inside that data stay valid. It also binds names that
  only differ in spelling: a GCC2-mangled asm label (`update__9MagSystem`)
  to the C++ definition of the same method (`_ZN9MagSystem6updateEv`).
  With --moved the PS2's memory lies elsewhere, and the same names become
  places in it: `ror_guest_ram` (its 0x00100000) plus a distance.
- ror_guest_pointers.c (--moved): where the ELF's data hold pointers, from
  port/data, for guest_pointers_install to correct.
- ror_stubs.c: one stub per function nothing defines. Each logs its first
  call (name, PS2 address, source file) and returns zero of its declared
  return type, with the caller's calling convention (DWARF), so the game
  goes on and the log shows what to implement next. Itanium vtables of
  classes whose key method is still asm get slots that log and return.
  Also wrappers between a function the game defines under one compiler's
  name and rules and a caller that uses the other's (constructors and
  destructors, mostly).
- missing.tsv: every unresolved symbol, what it became and why.
- boot_path.md: the asm-only/stubbed functions reachable from the game's
  `main` through functions that are C, by shortest call path (direct calls
  only: calls through vtables and function pointers are not seen).

Names that the host's C library provides (memcpy, sinf, sprintf...) are
left to the host linker. Nothing here reads game data: only our objects
and the committed symbol tables (symbols/, config/).
"""
import argparse
import re
import subprocess
import sys
from collections import defaultdict, deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import ror_symbols  # noqa: E402  (its GCC 2.x demangler)

# The host C library provides these: the game calls them under their
# standard names, from the SDK's newlib. Left unresolved here on purpose. (The ror_ ones are
# the PS2's own, src/sdk/ps2math.c.)
HOST_LIBC = set("""
abs atoi atof atol bsearch qsort calloc malloc realloc free exit abort atexit getenv
rand srand strtol strtoul strtod div labs memchr memcmp memcpy memmove memset
strcat strchr strcmp strcoll strcpy strcspn strerror strlen strncat strncmp strncpy
strpbrk strrchr strspn strstr strtok strcasecmp strncasecmp
sprintf snprintf vsprintf vsnprintf printf fprintf vprintf vfprintf puts putchar
fputs fputc fflush fopen fclose fread fwrite fseek ftell sscanf stdout stderr stdin
sin cos tan asin acos atan atan2 sqrt exp log log10 pow fabs floor ceil fmod modf
ldexp frexp sinf cosf tanf asinf acosf atanf atan2f sqrtf expf logf log10f powf
fabsf floorf ceilf fmodf modff ldexpf frexpf
sincos sincosf
isalpha isdigit isalnum isspace isupper islower isxdigit isprint ispunct iscntrl
toupper tolower strlwr strupr
ror_asinf ror_acosf ror_atanf ror_atan2f ror_tanf
_impure_ptr
__cxa_pure_virtual __cxa_atexit __dso_handle __gxx_personality_v0 _GLOBAL_OFFSET_TABLE_
""".split())

HOST_PREFIXES = ("_Znw", "_Zna", "_Zdl", "_Zda", "_ZSt", "_ZNSt", "_ZTVN10__cxxabiv1", "_ZTIN10__cxxabiv1",
                 "__cxa_", "__gxx_", "_Unwind_", "__chkstk", "___chkstk", "__alloca", "_alloca", "__mingw", "__ms_",
                 "__aeabi_", "__imp_", "__stack_chk", "__register_frame", "__deregister_frame", "__pei386_")


# Defined by the files this script writes.
GENERATED = {"ror_stub_table", "ror_stub_count", "ror_stub_calls", "ror_guest_names", "ror_guest_name_count",
             "ror_guest_functions", "ror_guest_function_count",
             "ror_guest_vtables", "ror_guest_vtable_count",
             "ror_guest_destructors", "ror_guest_destructor_count",
             "ror_guest_ram", "ror_guest_data_pointers", "ror_guest_data_pointer_count",
             "ror_guest_code_pointers", "ror_guest_code_pointer_count"}


def is_host(raw, name, dem=None):
    # i386 PE/COFF: '_memset', '__ZTVN10__cxxabiv1...', '___chkstk_ms'.
    for n in (raw, name, raw[1:] if raw.startswith("_") else raw):
        if n in HOST_LIBC or n.startswith(HOST_PREFIXES) or n.startswith("__libc"):
            return True
    return bool(dem) and dem.startswith(("std::", "typeinfo for std::", "vtable for std::",
                                         "typeinfo name for std::", "operator new", "operator delete",
                                         "vtable for __cxxabiv1::", "typeinfo for __cxxabiv1::"))


# The PS2's memory, as port/src/host/runtime.h has it. A name outside it is no
# place but a number (`_stack_size`), and stays one wherever the memory goes.
PS2_RAM = (0x00100000, 0x06000000)

# EE memory map (the game's ELF links its sections here).
GUEST_TEXT = (0x00100000, 0x00295F00)
RX_RANGE = (0x00237D00, 0x0024B490)
SDK_START = 0x0024B490


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    if r.returncode:
        sys.exit(f"gen_link: {' '.join(cmd[:3])} ... failed ({r.returncode}):\n{r.stderr[-2000:]}")
    return r.stdout


# ------------------------------------------------------------------ symbol tables

def load_symbol_tables():
    """{name: (addr, kind)} from symbols/symbol_addrs.txt, then the manual
    overrides; kind is 'func' or 'data'."""
    out = {}
    for f in (ROOT / "symbols/symbol_addrs.txt", ROOT / "config/symbol_addrs_manual.txt"):
        for ln in f.read_text().splitlines():
            m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)", ln)
            if not m:
                continue
            kind = "func" if "type:func" in m.group(3) else "data"
            out[m.group(1)] = (int(m.group(2), 16), kind)
    return out


def free_address(dem, table):
    """The PS2 address of a C++ definition whose mangled name the game's table
    does not have, by its plain name: the one its callers in C give it, be it
    func_XXXXXXXX or a real name. Without it they would get a stub."""
    m = re.search(r"\bfunc_([0-9A-F]{8})\(", dem)
    if m:
        return int(m.group(1), 16)
    addr, kind = table.get(dem.split("(")[0], (None, None))
    return addr if kind == "func" else None


def load_splits():
    """Sorted [(text_start, file)] from config/splits.tsv."""
    rows = []
    for ln in (ROOT / "config/splits.tsv").read_text().splitlines():
        if ln.startswith("#") or not ln.strip():
            continue
        w = ln.split("\t")
        try:
            rows.append((int(w[0], 16), w[4]))
        except (ValueError, IndexError):
            continue
    return sorted(rows)


def load_pointers():
    """{"data": [addresses], "code": [addresses]}: the places in the ELF's data
    that hold a pointer. guest_pointers.tsv is what the linker says, with its
    doubts; guest_pointers_settled.tsv, by hand, decides those that count."""
    kinds = {}
    for name in ("guest_pointers.tsv", "guest_pointers_settled.tsv"):
        for ln in (ROOT / "port/data" / name).read_text().splitlines():
            if ln.strip() and not ln.startswith("#"):
                w = ln.split()
                kinds[int(w[0], 16)] = w[1]
    return {k: sorted(at for at, kind in kinds.items() if kind == k) for k in ("data", "code")}


def file_of(splits, addr):
    best = None
    for a, f in splits:
        if a > addr:
            break
        best = f
    return best


def area_of(addr):
    if addr is None:
        return "unknown"
    if RX_RANGE[0] <= addr < RX_RANGE[1]:
        return "rx"
    if addr >= SDK_START and addr < GUEST_TEXT[1]:
        return "sdk"
    if GUEST_TEXT[0] <= addr < GUEST_TEXT[1]:
        return "game"
    return "data"


# ------------------------------------------------------------------ nm / objdump

def nm_symbols(nm, objs):
    """(defined: {raw: (obj, type)}, undefined: {raw: [obj...]})."""
    defined, undefined = {}, defaultdict(list)
    for o in objs:
        for ln in run([nm, "-P", "-g", o]).splitlines():
            w = ln.split()
            if len(w) < 2 or w[0].endswith(":"):
                continue
            name, typ = w[0], w[1]
            if name.startswith("."):
                continue            # a section symbol (PE/COFF COMDAT)
            if typ in "Uw":
                undefined[name].append(o)
            elif typ != "v":
                defined.setdefault(name, (o, typ))
    return defined, undefined


DIE_RE = re.compile(r"^\s*<(\d+)><([0-9a-f]+)>: Abbrev Number: (\d+)(?: \((DW_TAG_\w+)\))?")
ATTR_RE = re.compile(r"^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$")


def dwarf_dies(objdump, obj):
    """{offset: {"tag", "attrs", "children", "depth"}} of one object."""
    dies, stack, cur = {}, [], None
    p = subprocess.Popen([objdump, "--dwarf=info", obj], stdout=subprocess.PIPE, text=True, errors="replace")
    for ln in p.stdout:
        m = DIE_RE.match(ln)
        if m:
            depth, off, tag = int(m.group(1)), int(m.group(2), 16), m.group(4)
            if tag is None:          # null entry: closes a sibling list
                cur = None
                continue
            while stack and stack[-1][0] >= depth:
                stack.pop()
            cur = {"tag": tag, "attrs": {}, "children": [], "depth": depth}
            dies[off] = cur
            if stack:
                dies[stack[-1][1]]["children"].append(off)
            stack.append((depth, off))
            continue
        if cur is not None:
            a = ATTR_RE.match(ln)
            if a:
                cur["attrs"][a.group(1)] = a.group(2).strip()
    p.wait()
    return dies


def attr_str(v):
    """The value of a string attribute ('(indirect string, ...): name' or 'name')."""
    m = re.match(r"\(.*?\):\s*(.*)$", v)
    return (m.group(1) if m else v).strip()


def attr_ref(v):
    m = re.search(r"<0x([0-9a-f]+)>", v)
    return int(m.group(1), 16) if m else None


def attr_int(v):
    m = re.match(r"(-?\d+|0x[0-9a-f]+)", v)
    return int(m.group(1), 0) if m else None


class TypeInfo:
    """How a value of a DWARF type travels in the i386 calling conventions."""

    def __init__(self, dies):
        self.dies = dies

    def resolve(self, off, depth=0):
        """('void'|'int'|'float'|'double'|'int64'|'struct', size, name)."""
        if off is None:
            return ("void", 0, "void")
        d = self.dies.get(off)
        if d is None or depth > 20:
            return ("int", 4, "?")
        tag, at = d["tag"], d["attrs"]
        if tag in ("DW_TAG_typedef", "DW_TAG_const_type", "DW_TAG_volatile_type"):
            return self.resolve(attr_ref(at.get("DW_AT_type", "")), depth + 1)
        if tag in ("DW_TAG_pointer_type", "DW_TAG_reference_type", "DW_TAG_rvalue_reference_type",
                   "DW_TAG_ptr_to_member_type", "DW_TAG_subroutine_type"):
            return ("int", 4, "pointer")
        size = attr_int(at.get("DW_AT_byte_size", "4")) or 4
        name = attr_str(at.get("DW_AT_name", "")) or tag
        if tag == "DW_TAG_base_type":
            enc = at.get("DW_AT_encoding", "")
            if "float" in enc:
                return ("float" if size == 4 else "double", size, name)
            return ("int64" if size == 8 else "int", size, name)
        if tag == "DW_TAG_enumeration_type":
            return ("int", size, name)
        if tag in ("DW_TAG_structure_type", "DW_TAG_class_type", "DW_TAG_union_type"):
            return ("struct", size, name)
        return ("int", 4, name)


def declarations(objdump, objs, wanted_linkage):
    """{linkage name: decl} for every DWARF declaration whose linkage (or
    plain) name is in wanted_linkage. decl = dict(kind='func'|'data', ret,
    params (sizes), member (non-static), varargs, size)."""
    out = {}
    for o in objs:
        dies = dwarf_dies(objdump, o)
        types = TypeInfo(dies)
        for off, d in dies.items():
            tag, at = d["tag"], d["attrs"]
            if tag not in ("DW_TAG_subprogram", "DW_TAG_variable"):
                continue
            link = attr_str(at.get("DW_AT_linkage_name", at.get("DW_AT_MIPS_linkage_name", "")))
            name = link or attr_str(at.get("DW_AT_name", ""))
            if not name or name not in wanted_linkage or name in out:
                continue
            if tag == "DW_TAG_variable":
                out[name] = dict(kind="data", size=types.resolve(attr_ref(at.get("DW_AT_type", "")))[1])
                continue
            ret = types.resolve(attr_ref(at.get("DW_AT_type", ""))) if "DW_AT_type" in at else ("void", 0, "void")
            params, kinds, member, varargs = [], "", False, False
            for c in d["children"]:
                cd = dies[c]
                if cd["tag"] == "DW_TAG_formal_parameter":
                    t = types.resolve(attr_ref(cd["attrs"].get("DW_AT_type", "")))
                    if "DW_AT_artificial" in cd["attrs"] and not params:
                        member = True
                    params.append(max(4, (t[1] + 3) & ~3))
                    kinds += {"float": "f", "int64": "l"}.get(t[0], "q" if params[-1] == 16 else "i")
                elif cd["tag"] == "DW_TAG_unspecified_parameters":
                    varargs = True
            out[name] = dict(kind="func", ret=ret, params=params, kinds=kinds, member=member, varargs=varargs)
    return out


def call_edges(objdump, objs, leading):
    """{function raw name: set(raw names it references)}, from the
    relocations of each -ffunction-sections section of the objects."""
    edges = defaultdict(set)

    def names_of(n):
        return section_names(n, leading)
    sec_re = re.compile(r"^RELOCATION RECORDS FOR \[\.text[.$](.+)\]:")
    for o in objs:
        cur = None
        for ln in run([objdump, "-r", o]).splitlines():
            m = sec_re.match(ln)
            if m:
                cur = m.group(1)
                continue
            if ln.startswith("RELOCATION RECORDS"):
                cur = None
                continue
            if cur:
                w = ln.split()
                if len(w) >= 3 and re.match(r"^[0-9a-f]+$", w[0]):
                    tgt = re.sub(r"[+-]0x[0-9a-f]+$", "", w[2])
                    if tgt.startswith((".text.", ".text$")):
                        # A call through the callee's section symbol (PE/COFF
                        # after ld -r, or a local function).
                        targets = names_of(tgt[6:])
                    elif tgt.startswith("."):
                        continue
                    else:
                        targets = {tgt}
                    for key in names_of(cur):
                        edges[key].update(targets)
    return edges


def section_names(name, leading):
    """The symbol names a '.text$<name>' section can stand for: on i386
    PE/COFF a C or C++ symbol has a '_' that the section name lacks, and a
    name given with asm("...") has none."""
    return {name, "_" + name} if leading else {name}


# ------------------------------------------------------------------ names

def demangle_itanium(cxxfilt, names, leading):
    """{raw: demangled} for Itanium names (one c++filt call)."""
    names = [n for n in names if n.lstrip("_").startswith("Z")]
    if not names or not cxxfilt:
        return {}
    plain = [n[1:] if leading and n.startswith("__Z") else n for n in names]
    r = subprocess.run([cxxfilt], input="\n".join(plain) + "\n", capture_output=True, text=True)
    return dict(zip(names, r.stdout.splitlines()))


def norm_sig(s):
    """A signature reduced to what GCC2 and Itanium spell the same way."""
    s = re.sub(r"\bconst\b|\bvolatile\b|\s+", "", s)
    s = s.replace("(void)", "()").replace("wchar_t", "int")
    return s


def gcc2_sig(name):
    """'Class::method(args)' of a GCC2 mangled name, or None."""
    try:
        info = ror_symbols.demangle(name)
    except (ror_symbols.Demangle, ValueError, IndexError, KeyError):
        return None
    if info["kind"] == "vtable":
        return "vtable for " + info["cls"]
    if info["args"] is None:
        return None
    # T<n>: the type of an earlier argument again, which demangle() leaves.
    args = info["args"]
    for i, arg in enumerate(args):
        m = re.match(r"^<T(\d)>$", arg)
        if m and int(m.group(1)) < i:
            args[i] = args[int(m.group(1))]
    return ror_symbols.signature(info)


def gcc2_static_member(name):
    """'Class::member' of a GCC2 static data member (`_9MagSystem$m_v_rate`)."""
    m = re.match(r"^_((?:Q\d)?\d+\w+?)[$.](\w+)$", name)
    if not m:
        return None
    try:
        cls, i = ror_symbols._class_name(m.group(1), 0)
    except (ror_symbols.Demangle, ValueError, IndexError):
        return None
    return f"{cls}::{m.group(2)}" if i == len(m.group(1)) else None


TYPE_WORDS = {"int", "char", "short", "long", "unsigned", "signed", "float", "double",
              "void", "const", "volatile", "bool", "struct", "class", "enum", "union"}


def strip_param_names(params):
    """'int theStat, const char *p' -> 'int,char*' (as norm_sig spells it)."""
    out = []
    for p in params.split(","):
        p = re.sub(r"=.*$", "", p).strip()          # default argument
        if not p or p == "void":
            continue
        m = re.match(r"^(.*?[\s*&])(\w+)$", p)
        if m and m.group(2) not in TYPE_WORDS and m.group(1).strip():
            p = m.group(1)
        out.append(p)
    return norm_sig(",".join(out))


def structor_labels(root):
    """{'Cls::Cls(args)' normalized: 'func_XXXXXXXX'} for constructors and
    destructors that the source declares with asm("..."). GCC 3+ names
    a structor's clones (C1/C2, D0/D1/D2) by its Itanium name and ignores the
    label, so an asm-only structor shows up here as an undefined Itanium name
    that the symbol table does not know."""
    pat = re.compile(r"(~?)\b(\w+)\s*\(([^()]*)\)\s*asm\s*\(\s*\"([\w$]+)\"\s*\)")
    found = {}
    for f in list((root / "src").rglob("*.h")) + list((root / "src").rglob("*.cpp")) \
            + list((root / "include").rglob("*.h")):
        for m in pat.finditer(f.read_text(errors="replace")):
            tilde, cls, params, label = m.groups()
            key = f"{cls}::{tilde}{cls}({strip_param_names(params)})"
            found.setdefault(key, set()).add(label)
    return {k: next(iter(v)) for k, v in found.items() if len(v) == 1}


def structor_key(dem):
    """'A::B::B(int, char*)' -> 'B::B(int,char*)', or None if not a structor."""
    m = re.match(r"^(?:.*::)?(\w+)::(~?)(\w+)\((.*)\)$", dem)
    if not m or m.group(1) != m.group(3):
        return None
    return norm_sig(f"{m.group(1)}::{m.group(2)}{m.group(3)}({m.group(4)})")


# ------------------------------------------------------------------ main

def c_ident(i):
    return f"ror_stub_{i}"


def structor_kind(raw):
    """'C' or 'D0'/'D1'/'D2' for an Itanium structor's name, else ''."""
    m = re.match(r"^_{1,2}ZNK?(?:\d+\w+?)?(C|D)([0-3])E", raw)
    return "" if not m else "C" if m.group(1) == "C" else "D" + m.group(2)


AAPCS = False       # --aapcs: ARM's calls, with floats in the VFP's registers


def param_types(decl, first=0):
    """C types that take the place of a function's arguments. On i386 all are
    on the stack and only their sizes count. ARM has registers for floats and
    others for the rest, pairs of them for 64 bits."""
    if not AAPCS:
        return [f"struct ror_arg{n}" for n in decl["params"][first:]]
    out = []
    for n, k in list(zip(decl["params"], decl["kinds"]))[first:]:
        t = {("f", 4): "float", ("l", 8): "long long", ("i", 4): "int"}.get((k, n))
        if t is None:
            sys.exit(f"gen_link: an argument of {n} bytes by value: --aapcs does not know how it travels")
        out.append(t)
    return out


def returns_this(raw):
    """ARM's constructors and destructors return `this`, all but D0."""
    return AAPCS and structor_kind(raw) not in ("", "D0")


def wrapper_c(i, raw, target, decl):
    """C for a function called `raw` that hands its call to `target`, the
    same game function under the other compiler's name and rules. GCC 2: a
    constructor returns `this`; a destructor takes a second int (bit 0:
    delete the object, bit 1: destroy its virtual bases) and there is one of
    it. Itanium: neither, and D0/D1/D2 are separate."""
    rt, zero = stub_prototype(decl)
    params = param_types(decl, 1) if decl else []
    sig = ", ".join(["void *self"] + [f"{t} a{k}" for k, t in enumerate(params)])
    args = ["self"] + [f"a{k}" for k in range(len(params))]
    from_it, to_it = structor_kind(raw), structor_kind(target)
    ret = "return " if zero is not None else ""
    decls, after = [], ""
    csig = sig
    if from_it.startswith("D") and not to_it:
        csig = "void *self, int flags"
        args = ["self", {"D0": "3", "D1": "2", "D2": "0"}[from_it]]
        rt_target = "void"
        after = " return 0;" if ret else ""
        ret = ""
    elif to_it.startswith("D") and not from_it:
        csig, args, rt_target = "void *self", ["self"], "void"
        if params:
            decls.append("void ror_game_operator_delete(void *);")
            after = " if (*(int *)&a0 & 1) ror_game_operator_delete(self);"
        after += " return 0;" if ret else ""
        ret = ""
    elif from_it or to_it:
        rt_target = "void"
        after = f" return ({rt})self;" if ret and rt == "int" else ""
        ret = ""
    else:
        rt_target = rt
    if returns_this(raw):
        rt, ret, after = "void *", "", " return self;"
    return decls + [
        f"{rt_target} ror_target_{i}({csig}) __asm__(\"{target}\");",
        f"{rt} ror_wrap_{i}({sig}) __asm__(\"{raw}\");",
        f"{rt} ror_wrap_{i}({sig}) {{ {ret}ror_target_{i}({', '.join(args)});{after} }}"]


def vtables_c(vt_index, defined, defined_at, table, cstr):
    """C for the vtables that the game's constructors set by their GCC2 name:
    empty tables in the Itanium layout (offset to top, typeinfo, slots), which
    the runtime fills from the ELF's (guest_vtables_install), and, for the
    slots of destructors, the two that Itanium has (complete, deleting)."""
    g = ["#define ROR_VT_SLOTS 64"]
    for addr, i in sorted(vt_index.items()):
        g.append(f"const void *ror_ps2_vtable_{i}[2 + ROR_VT_SLOTS] __asm__(\"ror_ps2_vtable_{i}\");")
    g.append("const struct ror_guest_vtable ror_guest_vtables[] = {")
    g += [f"    {{0x{addr:08X}u, ror_ps2_vtable_{i} + 2}}," for addr, i in sorted(vt_index.items())]
    g += ["    {0xFFFFFFFFu, 0}", "};", f"const int ror_guest_vtable_count = {len(vt_index)};"]
    dtors = sorted({(addr, name) for name, (addr, kind) in table.items() if name.startswith("_$_")})
    g.append("void ror_game_operator_delete(void *);")
    rt, ret = ("void *", " return self;") if AAPCS else ("void", "")    # see returns_this
    rows, seen = [], set()
    for addr, name in dtors:
        if addr in seen:
            continue
        seen.add(addr)
        n, raw = f"ror_dtor_{addr:08X}", defined_at.get(addr)
        if not raw:
            for d in "10":
                g.append(f"static {rt} {n}_{d}(void *self) "
                         f"{{ (void)self; ror_missing_virtual({cstr(name)}, 0);{ret} }}")
        elif structor_kind(raw):
            deleting = re.sub(r"D[12]E", "D0E", raw, count=1)
            g.append(f"extern void {n}_1(void *) __asm__({cstr(raw)});")
            if deleting in defined:
                g.append(f"extern void {n}_0(void *) __asm__({cstr(deleting)});")
            else:
                g.append(f"static void {n}_0(void *self) {{ {n}_1(self); ror_game_operator_delete(self); }}")
        else:
            g.append(f"extern void {n}(void *, int) __asm__({cstr(raw)});")
            for d, flags in (("1", 2), ("0", 3)):
                g.append(f"static {rt} {n}_{d}(void *self) {{ {n}(self, {flags});{ret} }}")
        rows.append(f"    {{0x{addr:08X}u, (const void *){n}_1, (const void *){n}_0}},")
    return g + ["const struct ror_guest_destructor ror_guest_destructors[] = {"] + rows + [
        "    {0xFFFFFFFFu, 0, 0}", "};", f"const int ror_guest_destructor_count = {len(rows)};"]


def stub_prototype(decl):
    """(return C type, zero expression)."""
    if decl is None:
        return "int", "0"
    kind, size, _ = decl["ret"]
    if kind == "void":
        rt, zero = "void", None
    elif kind == "float":
        rt, zero = "float", "0.0f"
    elif kind == "double":
        rt, zero = ("double" if size == 8 else "long double"), "0.0"
    elif kind == "int64":
        rt, zero = "long long", "0"
    elif kind == "struct":
        rt, zero = f"struct ror_ret{size}", f"(struct ror_ret{size}){{{{0}}}}"
    else:
        rt, zero = "int", "0"
    return rt, zero


def bridge_c(i, s):
    """The stub of a function that port/src/host/ee.cpp runs from the ELF, or
    None if its signature is not known or not simple enough."""
    d = s["decl"]
    if s["file"] != "mw/i3d" or not d or d["varargs"]:
        return None
    kind = d["ret"][0]
    rt, code = {"void": ("void", "v"), "float": ("float", "f"), "int64": ("long long", "l"),
                "int": ("int", "i")}.get(kind, (None, None))
    if rt is None or any(n != {"q": 16, "l": 8}.get(k, 4) for n, k in zip(d["params"], d["kinds"])):
        return None
    args = ", ".join(f"{t} a{j}" for j, t in enumerate(param_types(d))) or "void"
    body, at = [f"unsigned int w[{max(1, sum(d['params']) // 4)}];"], 0
    for j, n in enumerate(d["params"]):
        body.append(f"__builtin_memcpy(w + {at}, &a{j}, {n});")
        at += n // 4
    call = f'ror_i3d_call({i}, 0x{s["addr"]:08X}u, "{code}{d["kinds"]}", w)'
    if kind == "void":
        body.append(call + ";")
    elif kind == "float":
        body.append("union { unsigned int u; float f; } r; r.u = (unsigned int)" + call + "; return r.f;")
    else:
        body.append(f"return ({rt}){call};")
    fn = c_ident(i)
    return [f"{rt} {fn}({args}) __asm__(\"{s['raw']}\");", f"{rt} {fn}({args}) {{ {' '.join(body)} }}"]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--nm", required=True)
    ap.add_argument("--objdump", required=True)
    ap.add_argument("--cxxfilt", default="")
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--leading-underscore", action="store_true",
                    help="C symbols get a '_' prefix (i386 PE/COFF)")
    ap.add_argument("--aapcs", action="store_true",
                    help="32-bit ARM's calling convention, hard float (without it, i386's)")
    ap.add_argument("--moved", action="store_true",
                    help="the PS2's memory lies at the symbol ror_guest_ram, not at its own address")
    ap.add_argument("--ram-at", type=lambda x: int(x, 16),
                    help="with --moved: that symbol's address (without it, the runtime defines it)")
    ap.add_argument("--entry", default="ror_game_main", help="the game's renamed main, for boot_path.md")
    ap.add_argument("--game-objects", type=int, default=0,
                    help="how many of the objects (first) are game code")
    ap.add_argument("--objects-from", help="a file with one object per line (or ';'-separated)")
    ap.add_argument("objects", nargs="*")
    a = ap.parse_args()
    global AAPCS
    AAPCS = a.aapcs
    out = Path(a.out_dir)
    out.mkdir(parents=True, exist_ok=True)
    lead = a.leading_underscore
    listed = list(a.objects)
    if a.objects_from:
        for ln in Path(a.objects_from).read_text().splitlines():
            listed += [x for x in ln.split(";") if x.strip()]
    objs = [o for o in listed if o.endswith((".o", ".obj"))]
    game_objs = objs[:a.game_objects] if a.game_objects else objs

    # What the game's objects need and neither they nor the runtime define.
    # The runtime's own needs (SDL, libc, libstdc++) are the host linker's.
    defined, undefined = nm_symbols(a.nm, objs)
    game_set = set(game_objs)
    missing = sorted(n for n, users in undefined.items()
                     if n not in defined and any(u in game_set for u in users))
    missing_set = set(missing)
    table = load_symbol_tables()
    splits = load_splits()

    def known(n):
        return (n in table or re.match(r"^(?:D|func|jtbl|jpt)_[0-9A-F]{8}$", n)
                or gcc2_static_member(n) or gcc2_sig(n))

    def logical(raw):
        """The name as the source spells it: C names get a '_' on i386
        PE/COFF, names given with asm("...") do not."""
        if lead and raw.startswith("_") and not raw.startswith("__Z"):
            if known(raw[1:]) or not known(raw):
                return raw[1:]
        return raw

    # Itanium definitions, indexed by their signature without const and spaces.
    itanium_defs = demangle_itanium(a.cxxfilt, list(defined), lead)
    by_sig = defaultdict(list)
    for raw, dem in itanium_defs.items():
        by_sig[norm_sig(dem)].append(raw)
    itanium_missing = demangle_itanium(a.cxxfilt, missing, lead)

    # The game's own names (GCC2), indexed the same way, for addresses.
    gcc2_by_sig = {}
    for name, (addr, kind) in table.items():
        s = gcc2_sig(name) or gcc2_static_member(name)
        if s:
            gcc2_by_sig.setdefault(norm_sig(s), (name, addr, kind))

    labels = structor_labels(ROOT)

    def dwarf_key(raw, name):
        return raw[1:] if lead and raw.startswith("__Z") else name

    wanted = {dwarf_key(n, logical(n)) for n in missing}
    decls = declarations(a.objdump, objs, wanted)

    absolute, aliases, stubs, storage, vtables, host, rows = {}, {}, [], {}, {}, [], []
    ps2_vtables = {}                    # raw -> (address of the GCC2 table, offset into ours)
    wrappers = {}

    def guest(name):
        if name.startswith("ror_ps2_"):     # renamed by game_symbols.syms
            name = name[len("ror_ps2_"):]
        m = re.match(r"^(?:D|func|jtbl|jpt)_([0-9A-F]{8})$", name)
        if m:
            return int(m.group(1), 16), ("func" if name.startswith("func_") else "data")
        if name in table:
            return table[name]
        return None, None

    # The functions the game's objects define, by PS2 address: a function can
    # be called under a name (GCC2, Itanium, an asm label, func_XXXXXXXX)
    # other than the one its definition got.
    defined_at = {}
    for raw, (obj, typ) in sorted(defined.items()):
        if obj not in game_set or typ not in "TW":
            continue
        dem = itanium_defs.get(raw)
        if dem and structor_kind(raw) in ("D0", "D2"):
            continue
        if dem:
            hit = gcc2_by_sig.get(norm_sig(dem))
            label = labels.get(structor_key(dem) or "")
            addr = hit[1] if hit else guest(label)[0] if label else None
            if addr is None:
                addr = free_address(dem, table)
        else:
            addr, kind = guest(logical(raw))
            addr = addr if kind == "func" else None
        if addr is not None:
            defined_at.setdefault(addr, raw)

    for raw in missing:
        name = logical(raw)
        decl = decls.get(dwarf_key(raw, name))
        if name in GENERATED:
            continue
        if is_host(raw, name, itanium_missing.get(raw)):
            host.append(raw)
            if lead and not raw.startswith("_") and raw == name and "_" + raw not in defined:
                # asm("memset") in the source: on i386 PE/COFF the C library
                # spells it _memset.
                aliases[raw] = "_" + raw
                rows.append((raw, "host", "_" + raw, "", "host C library, COFF spelling"))
            else:
                rows.append((raw, "host", "", "", "host C library"))
            continue
        # The same name spelt with or without the COFF prefix, defined elsewhere.
        for other in (name, "_" + name, raw[1:] if raw.startswith("_") else None):
            if other and other != raw and other in defined:
                aliases[raw] = other
                break
        # Missing under both spellings (an extern "C" declaration and an
        # asm("...") label): one stub, under the label.
        if raw not in aliases and lead and raw.startswith("_") and raw[1:] in missing_set:
            aliases[raw] = raw[1:]
        if raw in aliases:
            rows.append((raw, "alias", aliases[raw], "", "same symbol, other spelling"))
            continue
        dem = itanium_missing.get(raw)
        addr, kind = guest(dem.split("(")[0] if dem else name)
        sig = dem or gcc2_sig(name) or gcc2_static_member(name)
        # A GCC2 asm label of something C++ defines under its Itanium name.
        if sig and not dem:
            cands = by_sig.get(norm_sig(sig), [])
            if len(cands) == 1:
                aliases[raw] = cands[0]
                rows.append((raw, "alias", cands[0], f"{addr:08X}" if addr else "", "GCC2 label of " + sig))
                continue
        # An Itanium name of something the game's table knows by its GCC2 name.
        if dem and addr is None:
            hit = gcc2_by_sig.get(norm_sig(dem))
            label = labels.get(structor_key(dem) or "")
            if hit:
                addr, kind = hit[1], hit[2]
                name_g2 = hit[0]
            elif label:
                # A structor whose asm label GCC ignored (see structor_labels).
                addr, kind = guest(label)
                name_g2 = label
            else:
                name_g2 = None
        elif dem:
            name_g2 = dem.split("(")[0] if addr is not None else None
        else:
            name_g2 = name if addr is not None else None
        is_func = decl["kind"] == "func" if decl else (kind == "func" or (dem is not None and "(" in dem))
        if dem and dem.startswith(("vtable for ", "typeinfo for ", "typeinfo name for ", "VTT for ")):
            is_func = False
        if not is_func:
            if dem and dem.startswith("vtable for "):
                # An Itanium vtable: the game's GCC2 table has another layout.
                cls = dem[len("vtable for "):]
                vt = table.get(f"_vt${len(cls)}{cls}")
                if vt:
                    ps2_vtables[raw] = (vt[0], 0)
                    rows.append((raw, "vtable", f"_vt${len(cls)}{cls}", f"{vt[0]:08X}", "filled from the ELF's table"))
                else:
                    vtables[raw] = cls
                    rows.append((raw, "vtable", "", "", dem + ": slots log their call"))
            elif addr is not None and kind == "data" and (name_g2 or "").startswith("_vt$"):
                ps2_vtables[raw] = (addr, 8)
                rows.append((raw, "vtable", name_g2, f"{addr:08X}", "filled from the ELF's table"))
            elif addr is not None and kind == "data":
                absolute[raw] = addr
                rows.append((raw, "absolute", name_g2 or "", f"{addr:08X}", "guest data from the ELF"))
            elif addr is not None and kind == "func":
                # Code address taken as data (a function pointer table entry).
                absolute[raw] = addr
                rows.append((raw, "absolute", name_g2 or "", f"{addr:08X}", "guest code address"))
            else:
                size = (decl or {}).get("size") or 256
                storage[raw] = max(4, size)
                rows.append((raw, "storage", "", "", f"zeroed {storage[raw]} bytes: no guest address known"))
            continue
        target = defined_at.get(addr) if addr is not None else None
        if target:
            if (structor_kind(raw) or structor_kind(target)):
                wrappers[raw] = (target, decl)
                rows.append((raw, "wrapper", target, f"{addr:08X}", "same function, the other compiler's call"))
            else:
                aliases[raw] = target
                rows.append((raw, "alias", target, f"{addr:08X}", "same function by address"))
            continue
        src = file_of(splits, addr) if addr is not None else None
        stubs.append(dict(raw=raw, name=name, display=dem or sig or name, addr=addr,
                          area=area_of(addr), file=src or "", decl=decl, gcc2=name_g2 or ""))
        rows.append((raw, "stub", name_g2 or "", f"{addr:08X}" if addr is not None else "",
                     f"{area_of(addr)} {src or ''} {'ret ' + decl['ret'][0] if decl else 'signature unknown'}".strip()))

    # ---------------------------------------------------------------- outputs
    ld = ["/* Generated by port/tools/gen_link.py: do not edit. */"]
    if a.moved and a.ram_at is not None:
        ld.append(f"ror_guest_ram = 0x{a.ram_at:08X};")
    elif a.moved:
        # `symbol + number` stays a place in the symbol's section, which moves if
        # the program is loaded elsewhere. By default ld makes it a number.
        ld.append('LD_FEATURE("SANE_EXPR")')
    for raw, addr in sorted(absolute.items(), key=lambda x: x[1]):
        if a.moved and PS2_RAM[0] <= addr < PS2_RAM[1]:
            ld.append(f"{raw} = ror_guest_ram + 0x{addr - PS2_RAM[0]:X};")
        else:
            ld.append(f"{raw} = 0x{addr:08X};")
    for raw, tgt in sorted(aliases.items()):
        if raw in host:
            ld.append(f"EXTERN({tgt})")    # pull it from the C library's archive
        # A vtable's GCC2 name is what constructors written as C store: in the
        # PC compiler's table the slots start 8 bytes in.
        slots = "_vt$" in raw and tgt.lstrip("_").startswith("ZTV")
        ld.append(f"{raw} = {tgt}{' + 8' if slots else ''};")
    vt_index = {addr: i for i, addr in enumerate(sorted({v[0] for v in ps2_vtables.values()}))}
    for raw, (addr, off) in sorted(ps2_vtables.items()):
        ld.append(f"{raw} = ror_ps2_vtable_{vt_index[addr]} + {off};")
    (out / "ror_guest.ld").write_text("\n".join(ld) + "\n")

    c = ["/* Generated by port/tools/gen_link.py: do not edit. One stub per",
         "   function the game references that nothing defines yet. */",
         '#include "stub_runtime.h"', ""]
    all_decls = [d["decl"] for d in stubs if d["decl"]] + [d for _, d in wrappers.values() if d]
    sizes = sorted({d["ret"][1] for d in all_decls if d["ret"][0] == "struct"})
    for n in sizes:
        c.append(f"struct ror_ret{n} {{ unsigned char b[{n}]; }};")
    argsizes = sorted({n for d in all_decls for n in d["params"]})
    for n in argsizes:
        c.append(f"struct ror_arg{n} {{ unsigned char b[{n}]; }};")
    c.append("")

    def cstr(s):
        return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'

    c.append("const struct ror_stub_info ror_stub_table[] = {")
    for i, s in enumerate(stubs):
        c.append(f"    {{{cstr(s['display'])}, {cstr(s['gcc2'] or s['name'])}, "
                 f"0x{(s['addr'] or 0):08X}u, {cstr(s['area'])}, {cstr(s['file'])}}},")
    c.append("};")
    c.append(f"const int ror_stub_count = {len(stubs)};")
    c.append(f"unsigned int ror_stub_calls[{max(1, len(stubs))}];")
    c.append("")
    for i, s in enumerate(stubs):
        rt, zero = stub_prototype(s["decl"])
        bridge = bridge_c(i, s)
        if bridge:
            c += bridge
            continue
        fn = c_ident(i)
        if returns_this(s["raw"]):
            c.append(f"void *{fn}(void *self) __asm__({cstr(s['raw'])});")
            c.append(f"void *{fn}(void *self) {{ ror_stub_hit({i}); return self; }}")
            continue
        c.append(f"{rt} {fn}(void) __asm__({cstr(s['raw'])});")
        body = f"ror_stub_hit({i});"
        if zero is None:
            c.append(f"{rt} {fn}(void) {{ {body} }}")
        else:
            c.append(f"{rt} {fn}(void) {{ {body} return {zero}; }}")
    for i, (raw, (target, decl)) in enumerate(sorted(wrappers.items())):
        c += wrapper_c(i, raw, target, decl)
    c.append("")
    # Itanium vtables: offset-to-top, typeinfo, then slots that log.
    c.append("#define ROR_VT_SLOTS 64")
    for j, (raw, cls) in enumerate(sorted(vtables.items())):
        for k in range(64):
            c.append(f"static int ror_vt{j}_{k}(void) {{ ror_missing_virtual({cstr(cls)}, {k}); return 0; }}")
        slots = ", ".join(f"(const void *)ror_vt{j}_{k}" for k in range(64))
        c.append(f"const void *ror_vtable{j}[2 + ROR_VT_SLOTS] __asm__({cstr(raw)}) = {{ 0, 0, {slots} }};")
    for raw, size in sorted(storage.items()):
        ident = "ror_storage_" + re.sub(r"\W", "_", raw)
        c.append(f"unsigned char {ident}[{size}] __asm__({cstr(raw)}) __attribute__((aligned(16)));")
    (out / "ror_stubs.c").write_text("\n".join(c) + "\n")

    # The game's functions by address, for crash reports (a jump into PS2 code).
    funcs = sorted({(addr, name) for name, (addr, kind) in table.items()
                    if kind == "func" and GUEST_TEXT[0] <= addr < GUEST_TEXT[1]})
    g = ["/* Generated by port/tools/gen_link.py from symbols/ and config/. */",
         '#include "stub_runtime.h"', "const struct ror_guest_name ror_guest_names[] = {"]
    g += [f"    {{0x{addr:08X}u, {cstr(name)}}}," for addr, name in funcs]
    g += ["    {0xFFFFFFFFu, 0}", "};", f"const int ror_guest_name_count = {len(funcs)};"]
    # What to run when the game follows a pointer to PS2 code found in its own
    # data (a callback, a GCC2 vtable): our function, or its stub, by address.
    # Left out: structors (the two compilers call them differently). Methods
    # take `this` on the stack on Windows too (-mabi=sysv).
    code = {addr: raw for addr, raw in defined_at.items()
            if not structor_kind(raw)}
    for s in stubs:
        d = s["decl"]
        if s["addr"] and not structor_kind(s["raw"]):
            code.setdefault(s["addr"], s["raw"])
    code = sorted((a_, r_) for a_, r_ in code.items() if GUEST_TEXT[0] <= a_ < GUEST_TEXT[1])
    g += [f"extern void ror_code_{i}(void) __asm__({cstr(raw)});" for i, (_, raw) in enumerate(code)]
    g += ["const struct ror_guest_function ror_guest_functions[] = {"]
    g += [f"    {{0x{addr:08X}u, ror_code_{i}}}," for i, (addr, _) in enumerate(code)]
    g += ["    {0xFFFFFFFFu, 0}", "};", f"const int ror_guest_function_count = {len(code)};"]
    g += vtables_c(vt_index, defined, defined_at, table, cstr)
    (out / "ror_guest_names.c").write_text("\n".join(g) + "\n")

    if a.moved:
        p = ["/* Generated by port/tools/gen_link.py from port/data/guest_pointers*.tsv. */", '#include "stub_runtime.h"']
        for kind, places in load_pointers().items():
            p.append(f"const unsigned int ror_guest_{kind}_pointers[] = {{")
            p += ["    " + " ".join(f"0x{x:08X}," for x in places[i:i + 8]) for i in range(0, len(places), 8)]
            p += ["};", f"const int ror_guest_{kind}_pointer_count = {len(places)};"]
        (out / "ror_guest_pointers.c").write_text("\n".join(p) + "\n")

    with open(out / "missing.tsv", "w") as f:
        f.write("# symbol\tresolution\tgame name\tps2 address\tnote\n")
        for r in rows:
            f.write("\t".join(r) + "\n")

    # Boot path: asm-only functions reachable from the game's main.
    edges = call_edges(a.objdump, game_objs, lead)
    stubbed = {s["raw"]: s for s in stubs}
    resolve = dict(aliases)
    resolve.update({k: v[0] for k, v in wrappers.items()})
    entry = ("_" + a.entry) if lead else a.entry
    for raw, dem in itanium_defs.items():
        if dem.split("(")[0] == a.entry:
            entry = raw
    seen, prev, q = {entry}, {}, deque([entry])
    reached = []
    while q:
        f = q.popleft()
        for t in sorted(edges.get(f, ())):
            t = resolve.get(t, t)
            if t in seen:
                continue
            if t in stubbed:
                seen.add(t)
                prev[t] = f
                reached.append(t)
            elif t in edges:
                seen.add(t)
                prev[t] = f
                q.append(t)

    def path(t):
        p = [t]
        while p[-1] in prev:
            p.append(prev[p[-1]])
        return list(reversed(p))

    pretty = dict(itanium_defs)
    pretty.update({s["raw"]: s["display"] for s in stubs})
    md = ["# Boot path: functions without a body, reachable from the game's main",
          "",
          "Generated by `port/tools/gen_link.py` from the relocations of the game objects",
          "(direct calls only; calls through vtables and function pointers are not seen).",
          f"Entry: `{a.entry}` (the game's `main`). Breadth-first, so each function is",
          "listed with the shortest call path that reaches it.",
          "",
          "| # | Function | PS2 address | Area | File | Depth | Path |",
          "|---|---|---|---|---|---|---|"]
    for i, t in enumerate(reached, 1):
        s = stubbed[t]
        p = path(t)
        md.append(f"| {i} | `{s['display']}` | {('0x%08X' % s['addr']) if s['addr'] else '?'} | {s['area']} | "
                  f"{s['file']} | {len(p) - 1} | " + " → ".join(pretty.get(x, x).split("(")[0] for x in p) + " |")
    (out / "boot_path.md").write_text("\n".join(md) + "\n")

    kinds = defaultdict(int)
    for r in rows:
        kinds[r[1]] += 1
    areas = defaultdict(int)
    for s in stubs:
        areas[s["area"]] += 1
    nosig = sum(1 for s in stubs if not s["decl"])
    print(f"gen_link: {len(missing)} unresolved: " + ", ".join(f"{k} {v}" for k, v in sorted(kinds.items()))
          + f"; stubs by area: " + ", ".join(f"{k} {v}" for k, v in sorted(areas.items()))
          + f"; {nosig} stubs without a DWARF signature; {len(reached)} reachable from {a.entry}")


if __name__ == "__main__":
    main()
