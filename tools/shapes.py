#!/usr/bin/env python3
"""Name the likely "shapes" behind a near miss: ours against the game's asm.

    tools/.venv/bin/python tools/match.py unk/Eff0 --diff | tools/.venv/bin/python tools/shapes.py -
    tools/.venv/bin/python tools/shapes.py diff.txt --func func_0012B870
    tools/.venv/bin/python tools/shapes.py --game game.s --ours ours.s
    tools/.venv/bin/python tools/shapes.py --pair pair.json          # {"before": [...], "after": [...]}

Reads one of:

- the output of `match.py <file> --diff` (every function shown side by side,
  `game | ours`; `--func` picks one, otherwise each mismatching function is
  analysed), or
- two instruction listings of the same function (`--game`, `--ours`): rabbitizer
  or spimdisasm text, `objdump -d`, or `ee-gcc -S` output (numeric registers,
  `$L` labels and `%hi/%lo` are understood; directives and labels are skipped).

It aligns the two instruction streams, compares them, and prints the shapes
of docs/shapes-catalog.md that fit the differences, the strongest first, each
with the evidence and the source change that usually fixes it. It is a
pointer to the catalog, not an oracle: a shape it names is a hypothesis to
test with one compile, and "no shape" means only that nothing it knows fits.

Each shape id (`S-...`, `W-...`) is a heading in docs/shapes-catalog.md;
tests/test_tools.py checks that the two stay in step.

No game code is needed or stored: the tool reads the text it is given.
"""
import argparse
import collections
import difflib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CATALOG = ROOT / "docs/shapes-catalog.md"

# id: (title, the usual fix in one line). S- = source shape (the C/C++ is
# wrong), W- = the split, a declaration or the compiler is wrong, not the code.
SHAPES = {
    "S-store-order": ("Stores or statements in another order",
                      "write the stores in the game's order (the last use of a register goes first); "
                      "vtable first, then fields by ascending offset"),
    "S-read-order": ("Loads or address computations in another order",
                     "read the fields / evaluate the operands in the order the game loads them; "
                     "re-read a member after a store or call instead of caching it"),
    "S-regs": ("Same instructions, registers permuted",
               "change live ranges, not declaration order: reuse or split a local, add/remove a "
               "temporary, give the callee its real return type, initialise $f20+ floats in the game's order"),
    "S-addu-order": ("addu/daddu operands swapped (base vs index)",
                     "index a typed array or member (`p->arr[i]`, `T tbl[][N]`, a pointer local to the owner) "
                     "instead of offset arithmetic, or the reverse"),
    "S-likely": ("Branch-likely (bnel/beql) against a plain branch",
                 "ASM_NOTHROW/throw() on the nearby callees, invert the test, split or merge `a || b`, "
                 "early return vs nesting, one shared `return K`"),
    "S-slot": ("Delay slot filled on one side, nop on the other",
               "nothrow callees (ASM_NOTHROW), group the stores before the call so the last fills the "
               "jal slot, a `return` in each arm, or one shared return"),
    "S-movn": ("movn/movz against a branch",
               "`x = c ? a : b` gives movn/movz, an `if` keeps the branch; (short)/(signed char) casts, "
               "pre-initialise then if/else-if for a double movn"),
    "S-compare": ("Extra xori/sltiu/sltu/slt (a boolean made, not branched on)",
                  "test `== 0` / `!= 0` directly, or the reverse: put the test in a local bool or an "
                  "inline predicate returning a ternary"),
    "S-width": ("Masks or sign extensions differ (andi 0xff/0xffff, sll+sra, lb/lbu, lh/lhu)",
                "fix the type: u8/s8/u16/s16 members, returns and parameters; int where no mask shows"),
    "S-signed": ("Signedness differs (slt/sltu, slti/sltiu, sra/srl, bltz vs beqz)",
                 "signed vs unsigned type of the value or the bound; separate signed guards against a "
                 "single unsigned `sltiu` range fold"),
    "S-tailcall": ("Tail call (j) against jal + epilogue",
                   "`return f(...)` with the callee's real non-void return type gives `j`; a void "
                   "return or an unused result keeps `jal`"),
    "S-switch": ("Jump table against a compare tree, or cases in another order",
                 "about 5 distinct cases for a table; cases in address order, explicit default, "
                 "each case written out; if/else-if instead of a switch or the reverse"),
    "S-loop": ("Loop test at the top against the bottom, or another counter",
               "natural `for (i = 0; i < n; i++)` (the compiler makes the down-counter), "
               "`while` vs `do/while`, bottom-tested `goto test` form"),
    "S-blocks": ("A block missing, extra or laid out the other way (control flow)",
                 "early return instead of nesting, invert the test, a test taken into a local bool, "
                 "`goto fail` to one shared return, the same tail in both arms (cross-jump), an `if` the draft lost"),
    "S-inline": ("A call where the game has code, or code where the game calls",
                 "a static inline helper / accessor the family shares (XxxAnimDone, getSnd), "
                 "or a real call where the draft inlined"),
    "S-hi16": ("%hi/lui address materialised another way",
               "a named pointer local (`T *p = &D;`) or an inline accessor; separate address locals; "
               "the global's real type (a struct, not base+offset)"),
    "S-frame": ("Frame size or saved registers differ",
                "one local more or less live across calls; hoist a variable to function scope or "
                "declare it first; a stack buffer vs a global; split or merge locals"),
    "S-float": ("Float forms differ (neg.s, mov.s, mtc1 $zero vs swc1, literals)",
                "non-const float local, `a = b = 0.0f` chains through the FPU, the literal the source "
                "had (truncated, not rounded), float parameters first in the prototype"),
    "S-copy": ("Copy width differs (ld/sd, lq/sq, ldl/ldr against lw/sw pairs)",
               "assign the whole struct; ALIGNED(8)/ALIGNED(16) types; u_long128 only for 16-byte data"),
    "S-args": ("Argument setup differs before a call",
               "the callee's real prototype (order, int/float, count); evaluate the arguments in "
               "prototype order"),
    "S-imm": ("Only constants or field offsets differ",
              "a constant or a member offset in the source is off: fix the class layout or the literal"),
    "S-ctor": ("Construction or destruction differs (ctor/dtor, operator new, __builtin_delete)",
               "write the real constructor/destructor (placement new, `virtual ~T()`, an inline new-wrapper), "
               "keep vtable stores first, the deleting destructor's `__builtin_delete` as a tail call"),
    "S-dup-arm": ("A block the game repeats in each arm, ours has once (or the reverse)",
                  "write the statements in each arm/case (duplicate the tail) so nothing is merged or hoisted; "
                  "or give the arms their own labels to stop cross-jumping"),
    "S-lib": ("A library function called where ours is inlined, or the reverse (str*/mem*/snprintf/tolower)",
              "include the SDK/libc header for the real prototype or builtin (sdk/string.h, ctype.h); "
              "pass the constant size to memcpy; give snprintf all its arguments"),
    "S-assert": ("An ror_assert call differs: line number, string or presence",
                 "reproduce the assert with #line and the ASSERT macro: the exact expression text, file path "
                 "and the line of the original; asserts inside inline helpers move with them"),
    "S-dead": ("A branch over only its delay slot (dead code the game kept)",
               "the game's source had a dead test or an empty arm: re-test a value under the outer check, "
               "keep an empty `case`, a stray `;` loop body or a dead `else`"),
    "S-twin": ("The function has the shape of an already matched sibling (no asm symptom of its own)",
               "start from the matched twin (tools/twins.py): same locals, order, helpers and types; change "
               "only what the game's asm shows"),
    "S-pin": ("Natural forms exhausted: one register left in the wrong place",
              "PS2_REG(\"$N\") on a local (include/target.h) as a last resort, after S-regs; "
              "recorded as a match under the owner's policy"),
    "W-rodata": ("The function matches but its .rodata (literals, strings, tables) does not",
                 "literal first-use order, a dead string, an unlabelled piece after the literals, "
                 ".align of the next INCLUDE_RODATA (tools/rodata_align_fix.py)"),
    "W-call": ("A call goes to another function",
               "a wrong declaration or name: check symbols/symbol_addrs.txt (and config/symbol_addrs_manual.txt) and the callee's real "
               "symbol (main/__main, an alias) before touching the code"),
    "W-foreign": ("Instructions ee-gcc 2.96 -Os does not emit here (MMI, VU0, $t7-first, odd moves)",
                  "hand asm or another compiler (mw/i3d is ee-gcc 3.2 -O2): keep INCLUDE_ASM or use "
                  "that file's rules; check the split"),
    "W-size": ("Same code, different size at the end (padding or a neighbour's code)",
               "the function's boundary in config/splits.tsv or its .size is off"),
    "W-nothrow": ("Only a branch-likely or slot differs and the callee is in another file",
                  "if only throw() on another file's callee fixes it, the split is likely wrong "
                  "(the callee belonged to this file, compiled earlier = nothrow)"),
}

# --------------------------------------------------------------------- parse

REG_NUM = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3",
           "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
           "t8", "t9", "k0", "k1", "gp", "sp", "s8", "ra"]
GPR = set(REG_NUM) | {"fp"}
BRANCH = {"beq", "bne", "blez", "bgtz", "bltz", "bgez", "beql", "bnel", "blezl", "bgtzl",
          "bltzl", "bgezl", "bc1t", "bc1f", "bc1tl", "bc1fl", "bltzal", "bgezal"}
LIKELY = {b for b in BRANCH if b.endswith("l") and b not in ("bltzal", "bgezal")}
STORES = {"sb", "sh", "sw", "sd", "sq", "swc1", "sdc1", "swl", "swr", "sdl", "sdr", "sqc2"}
LOADS = {"lb", "lbu", "lh", "lhu", "lw", "lwu", "ld", "lq", "lwc1", "ldc1", "lwl", "lwr",
         "ldl", "ldr", "lqc2"}
# R5900 multimedia (MMI) and VU0 macro mnemonics: ee-gcc 2.96 -Os does not
# write these from ordinary C (only u_long128 copies give lq/sq).
MMI = re.compile(r"^(p(add|sub|cpy|ext|pac|int|cge|ceq|max|min|abs|lzcw|mf|mt|mul|madd|msub|div|"
                 r"sll|srl|sra|and|or|xor|nor|rot|exch|exe|hadd|hm|rev)\w*|qfsrv|mfhi1|mflo1|mthi1|"
                 r"mtlo1|mult1|multu1|div1|divu1|madd1|maddu1|qmfc2|qmtc2|cfc2|ctc2|lqc2|sqc2|"
                 r"v[a-z]+(\.[xyzw]+)?|vcallms\w*)$")


class Insn:
    __slots__ = ("mn", "ops", "raw", "target", "sym", "rel")

    def __init__(self, mn, ops, raw, target=None, sym=None, rel=None):
        self.mn, self.ops, self.raw = mn, ops, raw
        self.target = target      # branch: index of the target instruction, when known
        self.sym = sym            # call/relocation symbol, when known
        self.rel = rel            # relocation kind (hi/lo/26), when known

    def key(self):
        """Mnemonic with operands, branch targets and symbols left out."""
        return self.mn

    def full(self):
        return (self.mn,) + tuple(o for o in self.ops if o != "@")

    def regs(self):
        out = []
        for o in self.ops:
            if isinstance(o, tuple):
                o = o[2]
            if isinstance(o, str) and (o in GPR or re.fullmatch(r"f\d+", o)):
                out.append(o)
        return out

    def __repr__(self):
        return self.raw


def _reg(tok):
    t = tok.strip()
    if t.startswith("$"):
        t = t[1:]
    if t.isdigit() and int(t) < 32:
        return REG_NUM[int(t)]
    if t == "fp":
        return "s8"
    return t


def _imm(tok):
    t = tok.strip().lower()
    try:
        return int(t, 0)
    except ValueError:
        if t.startswith("-"):
            try:
                return -int(t[1:], 0)
            except ValueError:
                pass
    return None


SYM_ADDR = re.compile(r"^(?:func_|D_|jtbl_|L|\.L)?(?:0x)?([0-9A-Fa-f]{6,8})$")


def _sym(tok):
    """A call target or relocation symbol: an address-named symbol becomes
    its address so `func_12B800` and `func_0012B800` compare equal."""
    t = tok.strip().split("+")[0]
    m = SYM_ADDR.match(t)
    if m:
        return "0x%08X" % int(m.group(1), 16)
    return t


_SYM_LINE = re.compile(r"^\s*([A-Za-z_][\w$.@<>:,~*&-]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
_NAMES = {}      # symbol name -> "0x%08X", from symbols/symbol_addrs.txt and config/symbol_addrs_manual.txt
_NAMES_LOADED = [False]


def _load_names():
    """Names of linked symbols, so a raw address on one side and the name at
    that address on the other compare equal (not a W-call)."""
    if _NAMES_LOADED[0]:
        return _NAMES
    _NAMES_LOADED[0] = True
    for rel in ("symbols/symbol_addrs.txt", "config/symbol_addrs_manual.txt"):
        try:
            for line in (ROOT / rel).read_text(encoding="utf-8", errors="replace").splitlines():
                m = _SYM_LINE.match(line)
                if m:
                    _NAMES[m.group(1)] = "0x%08X" % int(m.group(2), 16)
        except OSError:
            pass
    return _NAMES


def _canon(sym):
    """The address form of a symbol when its name is a known one."""
    if not sym or sym.startswith("0x"):
        return sym
    return _load_names().get(sym, sym)


REL_NOTE = re.compile(r"#\s*(?:R_MIPS_(?P<kind>\w+)\s+)?(?P<sym>[^\s(]+)")


def parse_insn(text, pc=None, labels=None):
    """One instruction's text -> Insn (or None for a label, directive or blank)."""
    raw = text.rstrip()
    t = raw
    note = None
    m = re.search(r"\s#\s.*$", t)
    if m:
        note = m.group(0)
        t = t[:m.start()]
    t = re.sub(r"/\*.*?\*/", " ", t).strip()          # spimdisasm address/word comment
    t = re.sub(r"^[0-9a-fA-F]+:\s+([0-9a-fA-F]{8}\s+)?", "", t)   # objdump "100000:\t27bdfff0"
    t = t.replace("\t", " ").strip()
    if not t or t.startswith((".", "#", ";")) or t.endswith(":") or t.startswith(("glabel", "endlabel", "jlabel", "dlabel")):
        return None
    parts = t.split(None, 1)
    mn = parts[0].lower()
    rest = parts[1] if len(parts) > 1 else ""
    ops_txt = [o.strip() for o in re.split(r",(?![^()]*\))", rest)] if rest else []
    ops, target, sym, rel = [], None, None, None
    for o in ops_txt:
        if not o:
            continue
        mm = re.match(r"^(%(hi|lo)\(([^)]*)\)|[-\w.+x]*)\((\$?\w+)\)$", o)          # off(base)
        if mm:
            off = mm.group(1)
            if mm.group(2):
                rel, sym = mm.group(2), _sym(mm.group(3))
                ops.append(("mem", "%" + mm.group(2), _reg(mm.group(4))))
            else:
                ops.append(("mem", _imm(off) if off else 0, _reg(mm.group(4))))
            continue
        mm = re.match(r"^%(hi|lo)\((.*)\)$", o)
        if mm:
            rel, sym = mm.group(1), _sym(mm.group(2))
            ops.append("%" + mm.group(1))
            continue
        mm = re.match(r"^\.\s*\+\s*4\s*\+\s*\((-?(?:0x)?[0-9A-Fa-f]+)\s*<<\s*2\)$", o)   # rabbitizer branch
        if mm:
            target = ("rel", _imm(mm.group(1)) + 1)
            ops.append("@")
            continue
        r = _reg(o)
        if r in GPR or re.fullmatch(r"f\d+", r) or re.fullmatch(r"vf\d+|vi\d+|acc|q", r):
            ops.append(r)
            continue
        v = _imm(o)
        if v is not None:
            if mn in BRANCH or mn in ("b", "beqz", "bnez", "beqzl", "bnezl", "bal"):
                target = ("abs", v)              # objdump: absolute address
                ops.append("@")
            elif mn in ("j", "jal"):
                sym = "0x%08X" % v
                ops.append("@sym")
            else:
                ops.append(v)
            continue
        mm = re.match(r"^([0-9a-fA-F]+)\s*<([^>]*)>$", o)          # objdump "100034 <f+0x34>"
        if mm:
            if mn in ("j", "jal"):
                sym = _sym(mm.group(2).split("+")[0]) if "+" not in mm.group(2) else "0x%08X" % int(mm.group(1), 16)
                ops.append("@sym")
            else:
                target = ("abs", int(mm.group(1), 16))
                ops.append("@")
            continue
        # a label or a symbol
        if mn in ("j", "jal") and not (labels and o in labels):
            sym = _sym(o)
            ops.append("@sym")
        else:
            target = ("label", o)
            ops.append("@")
    # canonical pseudo-instructions
    if mn in ("beqz", "bnez", "beqzl", "bnezl") and ops:
        mn = {"beqz": "beq", "bnez": "bne", "beqzl": "beql", "bnezl": "bnel"}[mn]
        ops = [ops[0], "zero"] + ops[1:]
    elif mn == "b":
        mn, ops = "beq", ["zero", "zero"] + ops
    elif mn == "j" and target is not None:            # gcc -S "j $L5": a local jump
        mn, ops = "beq", ["zero", "zero", "@"]
    elif mn in ("daddu", "addu", "or") and len(ops) == 3 and ops[2] == "zero":
        mn, ops = "move", ops[:2]
    elif mn == "move":
        pass
    elif mn in ("addiu", "daddiu", "ori") and len(ops) == 3 and ops[1] == "zero" and isinstance(ops[2], int):
        mn, ops = "li", [ops[0], ops[2]]
    elif mn == "sll" and ops == ["zero", "zero", 0]:
        mn, ops = "nop", []
    elif mn == "negu" and len(ops) == 2:
        mn, ops = "subu", [ops[0], "zero", ops[1]]
    if note:
        # a relocation note (match.py's "# label", or "# R_MIPS_26 sym") names
        # the target better than the field; one against a section (".text")
        # says only "somewhere in this object": unknown.
        mm = REL_NOTE.search(note)
        if mm and not mm.group("sym").startswith("("):
            s = mm.group("sym")
            sym = None if s.startswith(".") else _sym(s)
            rel = "sec" if s.startswith(".") else ((mm.group("kind") or "").lower() or rel or "note")
    shown = re.sub(r"\s+", " ", t, count=1) + (f"  # {sym}" if sym and mn in ("jal", "j") else "")
    return Insn(mn, tuple(ops), shown, target, sym, rel)


def parse_listing(text):
    """A listing (one function) -> [Insn]. Branch targets become indices."""
    lines = text.splitlines()
    labels, insns, addrs = {}, [], []
    pending = []
    for ln in lines:
        rm = re.match(r"^\s*[0-9a-fA-F]+:\s+R_MIPS_(\w+)\s+(\S+)", ln)      # objdump -r line
        if rm:
            if insns:
                kind, name = rm.group(1).lower(), rm.group(2).split("+")[0]
                insns[-1].sym = None if name.startswith(".") else _sym(name)
                insns[-1].rel = "sec" if name.startswith(".") else ("note" if kind == "26" else kind)
            continue
        s = re.sub(r"/\*.*?\*/", " ", ln).strip()
        m = re.match(r"^([$.\w]+):\s*(.*)$", s)
        if m and not re.match(r"^[0-9a-fA-F]+$", m.group(1)):
            pending.append(m.group(1))
            s = m.group(2)
            if not s:
                continue
            ln = s
        ins = parse_insn(ln)
        if ins is None:
            continue
        for lab in pending:
            labels[lab] = len(insns)
        pending = []
        am = re.match(r"^\s*([0-9a-fA-F]+):", ln) or re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s", ln)
        addrs.append(int(am.group(1), 16) if am else None)
        insns.append(ins)
    for lab in pending:
        labels[lab] = len(insns)
    _resolve(insns, labels, addrs)
    return insns


def _resolve(insns, labels, addrs):
    by_addr = {a: i for i, a in enumerate(addrs) if a is not None}
    for i, ins in enumerate(insns):
        if not ins.target:
            continue
        kind, v = ins.target
        if kind == "rel":
            ins.target = i + v
        elif kind == "abs":
            ins.target = by_addr.get(v)
        elif kind == "label":
            ins.target = labels.get(v)
        if ins.mn in ("j", "jal") and ins.target is not None:
            pass


ROW = re.compile(r"^    ([* ]) (.*?)\s*\| ?(.*)$")
FN = re.compile(r"^  0x([0-9A-F]{8}) (\S+)\s+0x[0-9a-fA-F]+\s+(.*)$")


def parse_matchpy(text):
    """match.py --diff output -> {function: (game [Insn], ours [Insn], status, notes)}."""
    out, cur = {}, None
    for ln in text.splitlines():
        m = FN.match(ln)
        if m:
            cur = m.group(2)
            out[cur] = ([], [], m.group(3), [])
            continue
        if cur is None:
            continue
        m = ROW.match(ln)
        if m:
            g, o = m.group(2), m.group(3)
            gi = parse_insn(g) if g.strip() else None
            oi = parse_insn(o) if o.strip() else None
            if gi:
                out[cur][0].append(gi)
            if oi:
                out[cur][1].append(oi)
        elif ln.startswith("      ") or ln.strip().startswith("blocks:"):
            out[cur][3].append(ln.strip())
    for name, (g, o, _, _) in out.items():
        for seq in (g, o):
            _resolve(seq, {}, [None] * len(seq))
    return out


# ------------------------------------------------------------------- analyse

class Finding:
    def __init__(self, sid, score, evidence):
        self.sid, self.score, self.evidence = sid, score, list(evidence)


def _is_ctl(ins):
    return ins.mn in BRANCH or ins.mn in ("j", "jal", "jr", "jalr")


def _slots(seq):
    """Delay slot instructions: index -> the control instruction before it."""
    return {i + 1: seq[i] for i in range(len(seq) - 1) if _is_ctl(seq[i])}


def _frame(seq):
    for ins in seq[:4]:
        if ins.mn in ("addiu", "daddiu") and ins.ops[:2] == ("sp", "sp") and isinstance(ins.ops[2], int):
            return -ins.ops[2]
    return 0


def _saved(seq):
    out = set()
    for ins in seq[:24]:
        if ins.mn in ("sd", "sq", "sw", "swc1", "sdc1") and ins.ops and isinstance(ins.ops[-1], tuple) \
                and ins.ops[-1][2] == "sp" and re.fullmatch(r"s\d|s8|ra|f2\d|f3\d", str(ins.ops[0])):
            out.add(ins.ops[0])
    return out


def _count(seq, pred):
    return sum(1 for x in seq if pred(x))


def _mask(ins):
    return ins.mn == "andi" and len(ins.ops) == 3 and ins.ops[2] in (0xFF, 0xFFFF)


def _sext(seq):
    """sll x,16/24 followed by sra x,16/24: a short/char sign extension."""
    n = 0
    for a, b in zip(seq, seq[1:]):
        if a.mn == "sll" and b.mn == "sra" and len(a.ops) == 3 and len(b.ops) == 3 \
                and a.ops[2] in (16, 24) and b.ops[2] == a.ops[2]:
            n += 1
    return n


def _known(sym):
    """A call target worth comparing: a name, or a linked address (not the
    0 or small offset an unlinked object's field holds)."""
    return bool(sym) and not (sym.startswith("0x") and int(sym, 16) < 0x100000)


def _calls(seq):
    return [_canon(i.sym) for i in seq if i.mn == "jal" or (i.mn == "j" and i.sym)]


_ADDR_NAME = {}


def _name(sym):
    """The name of a linked address (when the symbol files have one)."""
    if not _ADDR_NAME:
        for n, a in _load_names().items():
            _ADDR_NAME.setdefault(a, n)
    return _ADDR_NAME.get(sym, sym)


# constructors (__<len>Class), destructors (_$_<len>Class), operator new/delete
CTOR_CALL = re.compile(r"^(__\d|_\$_\d|__nw|__dl|__vc|__builtin_(vec_)?(new|delete))")
LIB_CALLS = {"memcpy", "memset", "memcmp", "memmove", "strlen", "strcmp", "strncmp", "strcpy", "strncpy",
             "strcat", "strchr", "snprintf", "sprintf", "vsnprintf", "tolower", "toupper", "isupper",
             "islower", "strcpyn", "strcpynlower", "snprintf_char"}


def _asserts(seq):
    """The line number (`addiu $a1, $zero, N` next to the call) of each call
    to ror_assert, in order."""
    out = []
    for k, i in enumerate(seq):
        if i.mn != "jal" or not i.sym or _name(_canon(i.sym)) != "ror_assert":
            continue
        line = None
        for j in range(max(0, k - 6), min(len(seq), k + 2)):
            x = seq[j]
            if x.mn == "li" and len(x.ops) == 2 and x.ops[0] == "a1" and isinstance(x.ops[1], int):
                line = x.ops[1]
            elif x.mn == "addiu" and len(x.ops) == 3 and x.ops[:2] == ("a1", "zero") and isinstance(x.ops[2], int):
                line = x.ops[2]
        out.append(line)
    return out


def _dead_branches(seq):
    """Plain branches that jump over only their own delay slot (a branch-likely
    there is one conditional instruction, not dead code)."""
    return sum(1 for k, i in enumerate(seq) if i.mn in BRANCH and i.mn not in LIKELY and i.target == k + 2)


def _triples(seq):
    """Runs of three instructions (registers apart) that hold a store or a call."""
    forms = [_loose(x) for x in seq]
    out = collections.Counter()
    for k in range(len(seq) - 2):
        if any(x.mn in STORES or x.mn in ("jal", "jalr") for x in seq[k:k + 3]):
            out[tuple(forms[k:k + 3])] += 1
    return out


def _jumptable(seq):
    return _count(seq, lambda i: i.mn == "jr" and i.ops and i.ops[0] != "ra")


def _tail(seq):
    """The tail-called symbols (a `j` to a function, not a local jump)."""
    return sorted(str(_canon(i.sym)) for i in seq if i.mn == "j" and i.sym)


def _backward(seq):
    return [i for i, x in enumerate(seq) if x.mn in BRANCH and isinstance(x.target, int) and x.target <= i]


def _loops(seq):
    """Each loop's form: its latch, and whether the latch tests a value made
    by slt/sltu in the body (an up-counter compared to the bound) or the
    counter itself (the down-counter ee-gcc makes from a natural for)."""
    out = []
    for i in _backward(seq):
        t = seq[i].target
        body = seq[t:i]
        tested = [r for r in seq[i].regs() if r != "zero"]
        made = {x.ops[0] for x in body if x.mn in ("slt", "sltu", "slti", "sltiu") and x.ops}
        form = "compare" if set(tested) & made else "counter"
        out.append((seq[i].mn, form))
    return out


def _dir(seq, i):
    t = seq[i].target
    return None if not isinstance(t, int) else ("back" if t <= i else "fwd")


def _cls(r):
    if r in ("v0", "v1"):
        return "v"
    if r and r[0] in "astf" and r != "sp" and r != "ra":
        return r[0] + ("" if r[0] != "f" else ("20+" if int(r[1:]) >= 20 else "<20"))
    return r


def analyse(game, ours):
    """[Finding] for two instruction lists, the strongest first."""
    F = collections.defaultdict(lambda: Finding(None, 0.0, []))

    def hit(sid, score, ev):
        f = F[sid]
        f.sid = sid
        f.score += score
        if ev and len(f.evidence) < 6:
            f.evidence.append(ev)

    # our `lui/addiu/lw ... # .rodata+0x4E8` carries an offset inside our own
    # unlinked section: the game's linked address for the same instruction
    # (same mnemonic and registers) cannot be compared by its immediate either
    sec = {(x.mn,) + tuple(x.regs()) for x in ours if x.rel == "sec"}
    if sec:
        game = [Insn(x.mn, x.ops, x.raw, x.target, x.sym, "sec")
                if x.rel is None and (x.mn,) + tuple(x.regs()) in sec else x for x in game]

    gk = [x.key() for x in game]
    ok = [x.key() for x in ours]
    ops = difflib.SequenceMatcher(None, gk, ok, autojunk=False).get_opcodes()
    gslot, oslot = _slots(game), _slots(ours)
    regmap = collections.defaultdict(collections.Counter)    # ours reg -> game regs
    gf, of = [_cmpform(x) for x in game], [_cmpform(x) for x in ours]
    edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in
                difflib.SequenceMatcher(None, gf, of, autojunk=False).get_opcodes() if t != "equal")
    imm_only = True

    # instructions both sides have, at other places (difflib sees a delete
    # and an insert): a move, not an extra instruction
    dels = collections.Counter(_loose(x) for t, i1, i2, j1, j2 in ops if t in ("delete", "replace") for x in game[i1:i2])
    ins_ = collections.Counter(_loose(x) for t, i1, i2, j1, j2 in ops if t in ("insert", "replace") for x in ours[j1:j2])
    moved = dels & ins_
    left_g, left_o = collections.Counter(moved), collections.Counter(moved)

    def unmoved(seq, left):
        out = []
        for x in seq:
            if left[_loose(x)] > 0:
                left[_loose(x)] -= 1
            else:
                out.append(x)
        return out

    def reorder(G, O, why):
        """A run whose instructions are the same on both sides in another
        order (or with other registers): store order or read order."""
        kinds = {x.mn for x in G}
        same = collections.Counter(_cmpform(x) for x in G) == collections.Counter(_cmpform(x) for x in O)
        ev = (f"{why}: game {' ; '.join(x.raw for x in G[:3])}{' ...' if len(G) > 3 else ''} | "
              f"ours {' ; '.join(x.raw for x in O[:3])}{' ...' if len(O) > 3 else ''}")
        if kinds & STORES:
            hit("S-store-order", 3 if same else 2, ev)
        elif kinds & {"lui", "ori"} and kinds & {"addu", "daddu"}:
            hit("S-read-order", 2.5 if same else 2, ev)
            hit("S-addu-order", 1, None)
        else:
            hit("S-read-order", 2.5 if same else 1.5, ev)

    def regions():
        """Runs of differences, merged across equal runs of 3 or fewer
        instructions (one statement moved shows as delete + insert)."""
        out = []
        for t, i1, i2, j1, j2 in ops:
            if t == "equal":
                continue
            if out and i1 - out[-1][1] <= 3 and j1 - out[-1][3] <= 3:
                out[-1] = (out[-1][0], i2, out[-1][2], j2, out[-1][4] + [(t, i1, i2, j1, j2)])
            else:
                out.append((i1, i2, j1, j2, [(t, i1, i2, j1, j2)]))
        return out

    # equal-mnemonic stretches: registers, operand order, constants, or a
    # few instructions of the same kind in another order
    for t, i1, i2, j1, j2 in ops:
        if t != "equal":
            continue
        k = 0
        n = i2 - i1
        while k < n:
            a, b = game[i1 + k], ours[j1 + k]
            if _cmpform(a) == _cmpform(b):
                if (a.sym and b.sym and _canon(a.sym) != _canon(b.sym)
                        and _known(_canon(a.sym)) and _known(_canon(b.sym))):
                    hit("W-call", 3 if a.mn in ("jal", "j") else 1, f"game {a.raw} | ours {b.raw}")
                k += 1
                continue
            # a group of consecutive differences
            e = k
            while e < n and _cmpform(game[i1 + e]) != _cmpform(ours[j1 + e]):
                e += 1
            G, O = game[i1 + k:i1 + e], ours[j1 + k:j1 + e]
            sg = [_loose(x) for x in G if x.mn in STORES and not _stack(x)]
            so = [_loose(x) for x in O if x.mn in STORES and not _stack(x)]
            lg = [_loose(x) for x in G if x.mn in LOADS and not _stack(x)]
            lo = [_loose(x) for x in O if x.mn in LOADS and not _stack(x)]
            if (sg != so and collections.Counter(sg) == collections.Counter(so)) or \
                    (lg != lo and collections.Counter(lg) == collections.Counter(lo)):
                reorder(G, O, "the same memory accesses in another order")
                imm_only = False
                k = e
                continue
            if len(G) > 1 and collections.Counter(_cmpform(x) for x in G) == collections.Counter(_cmpform(x) for x in O) \
                    and not all(_stack(x) or x.mn not in LOADS | STORES for x in G):
                reorder(G, O, "same instructions in another order")
                imm_only = False
                k = e
                continue
            for a, b in zip(G, O):
                ar, br = a.regs(), b.regs()
                if ar != br:
                    imm_only = False
                    if a.mn in ("addu", "daddu", "add", "dadd", "or", "and", "xor", "mul.s", "add.s", "mul", "mult") \
                            and len(ar) == 3 and ar[1:] != br[1:] and \
                            (sorted(ar[1:]) == sorted(br[1:]) or (ar[1] == br[2] or ar[2] == br[1])):
                        hit("S-addu-order", 2.5, f"game {a.raw} | ours {b.raw}")
                        continue
                    if len(ar) == len(br):
                        for x, y in zip(br, ar):
                            if x != y:
                                regmap[x][y] += 1
                elif a.rel == "sec" or b.rel == "sec":
                    # the other side's immediate is an offset inside an unlinked
                    # section (`# .rodata+0x4E8`): it cannot equal the game's
                    pass
                elif not ((_stack(a) or "sp" in ar) and _frame(game) != _frame(ours)):
                    hit("S-imm", 0.5, f"game {a.raw} | ours {b.raw}")
            k = e

    for i1, i2, j1, j2, parts in regions():
        imm_only = False
        G, O = game[i1:i2], ours[j1:j2]
        _args_near_call(game, ours, i1, i2, j1, j2, hit)
        if collections.Counter(x.mn for x in G) == collections.Counter(x.mn for x in O):
            reorder(G, O, "same mnemonics in another order")
            continue
        for t, a1, a2, b1, b2 in parts:
            if t == "replace" and a2 - a1 == b2 - b1:
                for a, b in zip(game[a1:a2], ours[b1:b2]):
                    _pair(a, b, hit)
        # the instructions only one side has
        UG, UO = unmoved(G, left_g), unmoved(O, left_o)
        gc = collections.Counter(x.mn for x in UG)
        oc = collections.Counter(x.mn for x in UO)
        only_g = gc - oc
        only_o = oc - gc
        # a signed/unsigned or likely/plain counterpart is a variant, not an extra
        for x, y in TWINS:
            for p, q in ((x, y), (y, x)):
                n = min(only_g[p], only_o[q])
                if n:
                    only_g[p] -= n
                    only_o[q] -= n
        only_g, only_o = +only_g, +only_o
        _extra(only_g, only_o, UG, UO, hit, G, O, i1, j1, gslot, oslot)

    # the order of the memory accesses over the whole function, registers apart
    for kinds, sid, what in ((STORES, "S-store-order", "stores"), (LOADS, "S-read-order", "loads")):
        a = [_loose(x) for x in game if x.mn in kinds and not _stack(x)]
        b = [_loose(x) for x in ours if x.mn in kinds and not _stack(x)]
        if a != b and collections.Counter(a) == collections.Counter(b):
            d = next(n for n, (x, y) in enumerate(zip(a, b)) if x != y)
            hit(sid, 2, f"the same {len(a)} {what} (offsets) in another order, first at "
                        f"{what[:-1]} #{d + 1}: game {_fmt(a[d])}, ours {_fmt(b[d])}")
    if moved:
        st = sum(n for k, n in moved.items() if k[0] in STORES)
        ld = sum(n for k, n in moved.items() if k[0] in LOADS)
        other = sum(moved.values()) - st - ld
        if st:
            hit("S-store-order", 1 + 0.5 * st, f"{st} store(s) present on both sides at other places")
        if ld:
            hit("S-read-order", 0.5 + 0.5 * ld, f"{ld} load(s) present on both sides at other places")
        if other:
            hit("S-read-order", 0.5 + 0.5 * min(other, 4), f"{other} other instruction(s) moved: "
                + ", ".join(k[0] for k in list(moved)[:4]))

    # register permutation
    perm = {x: c.most_common(1)[0][0] for x, c in regmap.items()}
    if perm:
        pairs = sorted(perm.items())
        classes = sorted({_cls(x) for x, _ in pairs} | {_cls(y) for _, y in pairs})
        hit("S-regs", 1 + min(len(pairs), 6) * 0.5,
            "ours -> game: " + ", ".join(f"{x}->{y}" for x, y in pairs[:8]) + f" (classes {', '.join(classes)})")

    # whole-function features
    fg, fo = _frame(game), _frame(ours)
    sg, so = _saved(game), _saved(ours)
    calls_differ = len(_calls(game)) != len(_calls(ours))
    if fg != fo:
        hit("S-frame", 1 if calls_differ else 3, f"frame 0x{fg:X} in the game, 0x{fo:X} in ours")
    if sg != so:
        hit("S-frame", 0.5 if calls_differ else 2, f"saved registers: game {sorted(sg)}, ours {sorted(so)}")
    for name, pred, sid in (("movn/movz", lambda i: i.mn in ("movn", "movz", "movn.s", "movz.s"), "S-movn"),
                            ("andi 0xff/0xffff", _mask, "S-width"),
                            ("xori / sltiu 1 (a value made of a test)",
                             lambda i: i.mn == "xori" or (i.mn == "sltiu" and i.ops[-1:] == (1,)), "S-compare"),
                            ("neg.s", lambda i: i.mn == "neg.s", "S-float"),
                            ("mov.s", lambda i: i.mn == "mov.s", "S-float"),
                            ("mtc1 $zero", lambda i: i.mn == "mtc1" and i.ops and i.ops[0] == "zero", "S-float"),
                            ("ld/sd (not stack)", lambda i: i.mn in ("ld", "sd") and i.ops and isinstance(i.ops[-1], tuple) and i.ops[-1][2] != "sp", "S-copy"),
                            ("ldl/ldr/sdl/sdr", lambda i: i.mn in ("ldl", "ldr", "sdl", "sdr", "lwl", "lwr", "swl", "swr"), "S-copy"),
                            ("lq/sq", lambda i: i.mn in ("lq", "sq"), "S-copy"),
                            ("lui", lambda i: i.mn == "lui", "S-hi16")):
        a, b = _count(game, pred), _count(ours, pred)
        if a != b:
            hit(sid, {"S-hi16": 1, "S-movn": 3.5, "S-copy": 3, "S-compare": 2.5}.get(sid, 1.5),
                f"{name}: game {a}, ours {b}")
    a, b = _sext(game), _sext(ours)
    if a != b:
        hit("S-width", 1.5, f"sll+sra sign extensions: game {a}, ours {b}")
    a, b = _jumptable(game), _jumptable(ours)
    if a != b:
        hit("S-switch", 6, f"jump-table dispatch (jr through a register): game {a}, ours {b}")
    ta, tb = _tail(game), _tail(ours)
    if len(ta) != len(tb):
        hit("S-tailcall", 4, f"tail calls (j to a function): game {len(ta)}, ours {len(tb)}")
    # the same branches with the sense inverted (blocks laid out the other way)
    pg = [x.mn.rstrip("l") for x in game if x.mn in BRANCH]
    po = [x.mn.rstrip("l") for x in ours if x.mn in BRANCH]
    if len(pg) == len(po) and pg != po and collections.Counter(
            {"beq": 0, "bne": 0}) is not None:
        flips = [(a, b) for a, b in zip(pg, po) if a != b and {a, b} in ({"beq", "bne"}, {"blez", "bgtz"}, {"bltz", "bgez"})]
        if flips:
            hit("S-blocks", 2.5, f"{len(flips)} branch(es) test the opposite sense (the blocks are laid out the other way)")
    # branch-likely count: a likely branch's slot fill shifts the listings, so
    # the two branches are not paired by position (bnez | bnel + hoisted lui)
    lg, lo_ = sum(x.mn in LIKELY for x in game), sum(x.mn in LIKELY for x in ours)
    if lg != lo_ and "S-likely" not in F:
        hit("S-likely", 4.5, f"branch-likely (bnel/beql...): game {lg}, ours {lo_}")
    cg, co = _calls(game), _calls(ours)
    kg, ko = [c for c in cg if _known(c)], [c for c in co if _known(c)]
    if len(cg) != len(co) or (len(kg) == len(cg) and len(ko) == len(co) and
                              collections.Counter(kg) != collections.Counter(ko)):
        extra_g = collections.Counter(kg) - collections.Counter(ko)
        extra_o = collections.Counter(ko) - collections.Counter(kg)
        names = [(s, _name(c)) for s, ex in (("game", extra_g), ("ours", extra_o)) for c in ex]
        ctors = [f"{s} {n}" for s, n in names if CTOR_CALL.match(n)]
        libs = [f"{s} {n}" for s, n in names if n in LIB_CALLS]
        if ctors:
            hit("S-ctor", 4, "construction/destruction calls differ: " + ", ".join(ctors[:4]))
        if libs:
            hit("S-lib", 4, "library calls differ: " + ", ".join(libs[:4]))
        if len(cg) == len(co):
            if not (ctors or libs) or len(names) > len(ctors) + len(libs):
                hit("W-call", 4, f"calls differ: game {sorted(_name(c) for c in extra_g)} "
                                 f"where ours has {sorted(_name(c) for c in extra_o)}")
        elif not (ctors or libs) or len(names) > len(ctors) + len(libs):
            hit("S-inline", 3, f"calls: game {len(cg)}, ours {len(co)}"
                               + (f"; only the game calls {sorted(_name(c) for c in extra_g)[:3]}" if extra_g else "")
                               + (f"; only ours calls {sorted(_name(c) for c in extra_o)[:3]}" if extra_o else ""))
    # assert calls: a different line number or an assert on one side only
    ag, ao = _asserts(game), _asserts(ours)
    if len(ag) != len(ao):
        hit("S-assert", 3, f"ror_assert calls: game {len(ag)}, ours {len(ao)}")
    elif ag != ao:
        hit("S-assert", 6, f"assert line numbers differ: game {ag[:4]}, ours {ao[:4]}")
    # a branch over its own delay slot only: dead code the game kept
    dg, do_ = _dead_branches(game), _dead_branches(ours)
    if dg != do_:
        hit("S-dead", 5.5, f"branches over only their delay slot: game {dg}, ours {do_}")
    # a block that the game repeats where ours has it once (the arms each
    # carry the statements, nothing was merged)
    if 0 < len(game) - len(ours) <= 12:
        tg, to = _triples(game), _triples(ours)
        rep = [t for t in tg if tg[t] >= 2 and tg[t] > to.get(t, 0)]
        if rep:
            hit("S-dup-arm", 2.5, f"the game repeats a block ours has once: {_fmt(rep[0][0])} ... "
                                  f"x{tg[rep[0]]} in the game, x{to.get(rep[0], 0)} in ours")
    lg_, lo_ = _loops(game), _loops(ours)
    if lg_ and lo_ and lg_ != lo_:
        hit("S-loop", 3, f"loop form: game {lg_[:2]}, ours {lo_[:2]}")
    bg, bo = _backward(game), _backward(ours)
    if len(bg) != len(bo):
        hit("S-loop", 3, f"backward branches (loop latches): game {len(bg)}, ours {len(bo)}")
    elif bg and [game[i].mn for i in bg] != [ours[i].mn for i in bo]:
        hit("S-loop", 1.5, f"loop latch: game {', '.join(game[i].raw for i in bg[:2])} | ours {', '.join(ours[i].raw for i in bo[:2])}")
    nb_g = _count(game, lambda i: i.mn in BRANCH)
    nb_o = _count(ours, lambda i: i.mn in BRANCH)
    if nb_g != nb_o:
        hit("S-blocks", 2 + min(abs(nb_g - nb_o), 3), f"conditional branches: game {nb_g}, ours {nb_o}")
    foreign = [x.raw for x in game if MMI.match(x.mn)]
    if foreign:
        hit("W-foreign", 5, f"game has {len(foreign)} MMI/VU0 instruction(s), e.g. {foreign[0]}")
    if _t7_first(game) and not _t7_first(ours):
        hit("W-foreign", 3, "the game allocates $t7/$t6 first (ee-gcc 3.2 style, as in mw/i3d)")
    if len(game) != len(ours) and not edits_inside(game, ours):
        hit("W-size", 4, f"identical except the length: game {len(game)} instructions, ours {len(ours)}")
    # every constant and offset is still there, only elsewhere: statements in
    # another order (li 1 / li 2 swapped with their stores), not a wrong value
    def _imms(seq):
        return collections.Counter(o if not isinstance(o, tuple) else o[1] for x in seq
                                   for o in x.ops if isinstance(o, (int, tuple)))
    if "S-imm" in F and _imms(game) == _imms(ours):
        del F["S-imm"]
        imm_only = False
        if any(k in F for k in ("S-store-order", "S-read-order")):
            for k in ("S-store-order", "S-read-order"):
                if k in F:
                    F[k].score += 2
    if imm_only and len(game) == len(ours) and "S-imm" in F:
        F["S-imm"].score += 4
    # only a likely/slot difference and a call in another file nearby
    keys = set(F)
    if keys and keys <= {"S-likely", "S-slot", "S-blocks"} and "S-likely" in keys:
        hit("W-nothrow", 1, "only the branch-likely/slot differs: if ASM_NOTHROW on a callee "
                            "from another file is what fixes it, check the split")
    # register and order noise that a structural difference explains anyway
    structural = [k for k in ("S-switch", "S-loop", "S-tailcall", "S-inline", "S-copy", "S-movn")
                  if k in F and F[k].score >= 3]
    if structural:
        for k in ("S-regs", "S-read-order", "S-blocks", "S-frame", "S-imm", "S-args"):
            if k in F and k not in structural:
                F[k].score *= 0.5
    res = sorted(F.values(), key=lambda f: -f.score)
    return res, edits


TWINS = [("slt", "sltu"), ("slti", "sltiu"), ("sra", "srl"), ("lb", "lbu"), ("lh", "lhu"),
         ("lw", "lwu"), ("div", "divu"), ("mult", "multu"), ("beq", "beql"), ("bne", "bnel"),
         ("blez", "blezl"), ("bgtz", "bgtzl"), ("bltz", "bltzl"), ("bgez", "bgezl"), ("beq", "bne"),
         ("jal", "j"), ("lb", "lh"), ("lb", "lw"), ("lh", "lw"), ("lbu", "lhu"), ("sb", "sh"), ("sh", "sw")]
ARGREGS = {"a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3"} | {f"f{n}" for n in range(12, 20)}


def _stack(x):
    return any(isinstance(o, tuple) and o[2] == "sp" for o in x.ops)


def _fmt(k):
    return f"{k[0]} {k[1]:#x}" if len(k) > 1 and isinstance(k[1], int) else " ".join(map(str, k))


def _cmpform(x):
    """What must be equal for two instructions to count as the same: the
    full form, but a section-relative relocation field of an unlinked object
    (pairs rebuilt from history) compares by registers only."""
    if x.rel == "sec":
        return (x.mn,) + tuple(x.regs())
    return x.full() + ((_canon(x.sym),) if x.sym and x.mn in ("jal", "j") and _known(_canon(x.sym)) else ())


def _loose(x):
    """Identity of an instruction for "the same one, elsewhere": a memory
    access by its mnemonic and offset (registers apart), others in full."""
    if x.mn in LOADS or x.mn in STORES:
        m = [o for o in x.ops if isinstance(o, tuple)]
        if m:
            return (x.mn, m[0][1], m[0][2] if m[0][2] in ("sp", "gp") else "")
    return x.full()


def _args_near_call(game, ours, i1, i2, j1, j2, hit):
    """A difference in the few instructions before a jal that sets argument
    registers: argument order or the callee's prototype."""
    for seq, a, b in ((game, i1, i2), (ours, j1, j2)):
        nxt = next((k for k in range(b, min(b + 5, len(seq))) if seq[k].mn in ("jal", "jalr", "j")), None)
        if nxt is None:
            continue
        dests = [x.ops[0] for x in seq[a:b] if x.ops and isinstance(x.ops[0], str)]
        if dests and sum(d in ARGREGS for d in dests) * 2 >= len(dests):
            hit("S-args", 1.5, f"argument registers set differently before {seq[nxt].raw}")
            return


def edits_inside(game, ours):
    n = min(len(game), len(ours))
    return any(a.raw != b.raw and a.full() != b.full() for a, b in zip(game[:n], ours[:n])) \
        or any(x.mn not in ("nop",) for x in (game[n:] if len(game) > n else ours[n:]))


def _t7_first(seq):
    for ins in seq:
        r = ins.regs()
        if ins.mn in ("addiu", "daddiu") and ins.ops[:2] == ("sp", "sp"):
            continue
        for x in r[:1]:
            if x in ("t7", "t6", "t5"):
                return True
            if x in ("v0", "v1", "a0", "a1", "a2", "a3", "s0", "s1"):
                return False
    return False


def _pair(a, b, hit):
    """One game instruction against the ours one at the same place."""
    am, bm = a.mn, b.mn
    if am in BRANCH and bm in BRANCH and am != bm:
        if (am in LIKELY) != (bm in LIKELY) and am.rstrip("l") == bm.rstrip("l"):
            hit("S-likely", 4, f"game {a.raw} | ours {b.raw}")
        elif {am, bm} <= {"beq", "bne", "beql", "bnel"}:
            hit("S-likely" if (am in LIKELY) != (bm in LIKELY) else "S-blocks", 2,
                f"branch sense inverted: game {a.raw} | ours {b.raw}")
        elif (am in ("bltz", "bgez", "blez", "bgtz", "bltzl", "bgezl", "blezl", "bgtzl")) != \
                (bm in ("bltz", "bgez", "blez", "bgtz", "bltzl", "bgezl", "blezl", "bgtzl")):
            hit("S-signed", 2, f"signed test against equality test: game {a.raw} | ours {b.raw}")
        return
    pairs = {frozenset(("slt", "sltu")), frozenset(("slti", "sltiu")), frozenset(("sra", "srl")),
             frozenset(("lb", "lbu")), frozenset(("lh", "lhu")), frozenset(("div", "divu")),
             frozenset(("mult", "multu")), frozenset(("lw", "lwu")), frozenset(("dsra", "dsrl")),
             frozenset(("dsra32", "dsrl32"))}
    if frozenset((am, bm)) in pairs:
        sid = "S-width" if am[0] == "l" else "S-signed"
        hit(sid, 3, f"game {a.raw} | ours {b.raw}")
    elif {am, bm} <= {"lb", "lbu", "lh", "lhu", "lw"} and am != bm:
        hit("S-width", 3, f"load width: game {a.raw} | ours {b.raw}")
    elif {am, bm} <= {"sb", "sh", "sw", "sd"} and am != bm:
        hit("S-width", 2, f"store width: game {a.raw} | ours {b.raw}")
    elif {am, bm} <= {"addu", "daddu", "subu", "dsubu", "addiu", "daddiu", "move"} and am != bm:
        hit("S-width", 1, f"32/64-bit arithmetic: game {a.raw} | ours {b.raw}")
    elif {am, bm} == {"j", "jal"}:
        hit("S-tailcall", 3, f"game {a.raw} | ours {b.raw}")


def _extra(only_g, only_o, UG, UO, hit, G, O, i1, j1, gslot, oslot):
    def raws(seq, names):
        return "; ".join(x.raw for x in seq if x.mn in names)[:90]
    for side, only, seq, full, base, slots in (("game", only_g, UG, G, i1, gslot), ("ours", only_o, UO, O, j1, oslot)):
        if not only:
            continue
        other = "ours" if side == "game" else "game"
        # nop in a delay slot on one side: the other side filled it
        nops = [k for k, x in enumerate(full) if x.mn == "nop" and base + k in slots]
        if "nop" in only and nops:
            hit("S-slot", 3, f"{side} leaves a delay slot empty ({slots[base + nops[0]].raw}) where {other} fills it")
        if "move" in only:
            hit("S-regs", 1.5, f"extra register copy in {side}: {raws(seq, {'move'})}")
            hit("S-args", 0.5, None)
        if "andi" in only and any(_mask(x) for x in seq):
            hit("S-width", 2.5, f"mask only in {side}: {raws(seq, {'andi'})}")
        if {"sll", "sra"} <= set(only):
            hit("S-width", 2, f"sign extension only in {side}: {raws(seq, {'sll', 'sra'})}")
        if {"xori", "sltiu", "sltu", "slt", "slti"} & set(only):
            hit("S-compare", 2.5, f"compare-to-value only in {side}: {raws(seq, {'xori', 'sltiu', 'sltu', 'slt', 'slti'})}")
        if {"movn", "movz"} & set(only):
            hit("S-movn", 3, f"conditional move only in {side}: {raws(seq, {'movn', 'movz'})}")
        if {"lui"} & set(only) or (side == "ours" and "addiu" in only and any(x.rel == "lo" for x in seq)):
            hit("S-hi16", 2, f"address built only in {side}: {raws(seq, {'lui', 'addiu'})}")
        if set(only) & LOADS:
            hit("S-read-order", 1, f"load(s) only in {side}: {raws(seq, LOADS)}")
            ldst = [x for x in seq if x.mn in LOADS | STORES and x.ops and isinstance(x.ops[-1], tuple) and x.ops[-1][2] == "sp"]
            if ldst:
                hit("S-frame", 1.5, f"stack access only in {side}: {ldst[0].raw}")
        if set(only) & STORES:
            st = [x for x in seq if x.mn in STORES]
            sp = [x for x in st if x.ops and isinstance(x.ops[-1], tuple) and x.ops[-1][2] == "sp"]
            if sp:
                hit("S-frame", 1.5, f"stack store only in {side}: {sp[0].raw}")
            else:
                hit("S-store-order", 0.5, f"store(s) only in {side}: {raws(seq, STORES)}")
        if set(only) & BRANCH or "j" in only:
            hit("S-blocks", 2, f"branch only in {side}: {raws(seq, BRANCH | {'j'})}")
        if "jal" in only:
            hit("S-inline", 2, f"call only in {side}: {raws(seq, {'jal'})}")
        if {"mov.s", "neg.s", "mtc1", "swc1", "lwc1"} & set(only):
            hit("S-float", 1.5, f"float op only in {side}: {raws(seq, {'mov.s', 'neg.s', 'mtc1', 'swc1', 'lwc1'})}")


# -------------------------------------------------------------------- report

def report(name, game, ours, out, limit=5, notes=()):
    res, edits = analyse(game, ours)
    out.append(f"{name}: {len(game)} game / {len(ours)} ours instructions, {edits} edits")
    if not res:
        out.append("  no known shape fits (identical, or only what the tool does not compare)")
    for f in res[:limit]:
        title, fix = SHAPES[f.sid]
        out.append(f"  {f.sid} ({f.score:.1f}) {title}")
        for e in f.evidence[:3]:
            out.append(f"      {e}")
        out.append(f"      try: {fix}")
    return res


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("diff", nargs="?", help="match.py --diff output (file, or - for stdin)")
    ap.add_argument("--func", help="only this function of the match.py output")
    ap.add_argument("--game", help="the game's listing of one function")
    ap.add_argument("--ours", help="our listing of the same function")
    ap.add_argument("--pair", action="append", help="JSON with 'after' (the game/matching code) and 'before' (ours)")
    ap.add_argument("-n", type=int, default=5, help="shapes to show per function")
    ap.add_argument("--json", action="store_true", help="machine-readable output")
    a = ap.parse_args(argv)
    jobs = []
    if a.game or a.ours:
        if not (a.game and a.ours):
            ap.error("--game and --ours go together")
        jobs.append((Path(a.ours).stem, parse_listing(Path(a.game).read_text(errors="replace")),
                     parse_listing(Path(a.ours).read_text(errors="replace")), ()))
    for p in a.pair or ():
        d = json.loads(Path(p).read_text())
        jobs.append((d.get("func", Path(p).stem), parse_listing("\n".join(d["after"])),
                     parse_listing("\n".join(d["before"])), ()))
    if a.diff:
        text = sys.stdin.read() if a.diff == "-" else Path(a.diff).read_text(errors="replace")
        fns = parse_matchpy(text)
        if not fns:
            ap.error("no function rows found: is this match.py --diff output?")
        for name, (g, o, status, notes) in fns.items():
            if a.func and name != a.func:
                continue
            if not a.func and (not o or not g or status.endswith(("MATCH", "asm"))):
                continue
            jobs.append((f"{name} [{status}]", g, o, notes))
    if not jobs:
        ap.error("nothing to analyse (give a diff, --game/--ours or --pair)")
    out, js = [], []
    for name, g, o, notes in jobs:
        res = report(name, g, o, out, a.n, notes)
        js.append({"function": name, "shapes": [{"id": f.sid, "score": round(f.score, 1),
                                                  "evidence": f.evidence} for f in res]})
    print(json.dumps(js, indent=1) if a.json else "\n".join(out))


if __name__ == "__main__":
    main()
