#!/usr/bin/env python3
"""Explain a call's argument setup order in ee-gcc 2.96 scheduler dumps.

    tools/.venv/Scripts/python.exe tools/sched_why.py unk/001A6830 mnuItemReadSlots
    tools/.venv/Scripts/python.exe tools/sched_why.py unk/001A6830 mnuItemReadSlots --call sprSetTracks:2
    tools/.venv/Scripts/python.exe tools/sched_why.py unk/SctLayer effWater3IsCellSeen --nm --src build/try.cpp

The compiler's -fsched-verbose=5 table gives priorities and forward
dependences before scheduling. Its input row order gives relative LUID
order within a basic block (the absolute LUID is not printed). LOG_LINKS
identify true, anti and output dependencies. Compare pairs that were on
the same sorted ready list, using the observed ranking: priority, relation
to the last issued instruction, dependent count, then source order.
An unknown means the dump cannot establish that comparison. The .dbr
dump also shows the final argument order, including call delay slots.
"""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass, field, replace
import itertools
import os
from pathlib import Path
import re
import sys
import time

from regalloc import hard, section
import match

ROOT = Path(__file__).resolve().parent.parent
ARG_REGS = set(range(4, 12)) | set(range(44, 52))
RTL_START = re.compile(r"^\((?:insn|jump_insn|call_insn|note|code_label|barrier)"
                       r"(?:/\w+)?(?::\w+)? \d+ ", re.M)
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|[()\[\]]|[^\s()\[\]"]+')
BLOCK = re.compile(r"\[bb (\d+)\] NOTE_INSN_BASIC_BLOCK")
SCHED_BLOCK = re.compile(r"-- basic block (\d+) from")
TABLE_BLOCK = re.compile(r"Region Dependences --- b (\d+) bb")
TABLE_ROW = re.compile(r"^;;\s+(?P<group>\+\s+)?(?P<uid>\d+)\s+-?\d+\s+\d+\s+\d+\s+"
                       r"(?P<priority>\d+)\s+(?P<cost>\d+)\s+\d+\s*-\s*\d+\s+"
                       r"(?P<unit>[^:]+):\s*(?P<forward>.*?)\s*$")
READY = re.compile(r"Ready list \(t =\s*(\d+)\):\s*(.*)")
ISSUE = re.compile(r"--> scheduling insn <<<(\d+)>>>")
QUEUE = re.compile(r"Ready-->Q: insn (\d+):")


def rtl(text):
    """Parse one parenthesized RTL expression, including bracket vectors."""
    tokens = iter(TOKEN.findall(text))

    def group(end):
        values = []
        for token in tokens:
            if token == end:
                return values
            if token in ("(", "["):
                values.append(group(")" if token == "(" else "]"))
            elif token in (")", "]"):
                raise ValueError("unbalanced RTL")
            else:
                values.append(token)
        raise ValueError("unterminated RTL")

    if next(tokens, None) != "(":
        raise ValueError("expected RTL expression")
    return group(")")


def kind(node):
    if isinstance(node, list) and node and isinstance(node[0], str):
        return re.split(r"[:/]", node[0], maxsplit=1)[0]
    return ""


def nodes(node, name):
    """All subexpressions with this RTL code."""
    if isinstance(node, list):
        if kind(node) == name:
            yield node
        for child in node:
            yield from nodes(child, name)


def register(node):
    if kind(node) == "reg":
        return int(node[1])
    if kind(node) == "subreg" and node[-1] == "0":
        return register(node[1])
    return None


def value(node):
    """A compact RTL value, with hard-register names and hex constants."""
    reg = register(node)
    if reg is not None:
        return hard(reg) if reg < 64 else f"r{reg}"
    if kind(node) == "const_int":
        return f"{int(node[1], 0):#x}"
    if kind(node) == "symbol_ref":
        return node[1][0].strip('"')
    if isinstance(node, list):
        return "(" + " ".join(value(child) for child in node) + ")"
    return node


@dataclass
class Insn:
    uid: int
    opcode: str
    block: int | None
    pattern: list
    links: dict = field(default_factory=dict)
    uses: tuple = ()
    delay: bool = False

    @property
    def sets(self):
        return {reg: value(s[2]) for s in nodes(self.pattern, "set")
                if (reg := register(s[1])) is not None}

    @property
    def clobbers(self):
        return {reg for c in nodes(self.pattern, "clobber")
                if (reg := register(c[1])) is not None}

    @property
    def target(self):
        call = next(nodes(self.pattern, "call"), None)
        if call:
            symbol = next(nodes(call[1], "symbol_ref"), None)
            if symbol:
                return value(symbol)
        return "indirect"


def instruction(node, block, delay=False):
    """The first list after the pattern code/name is LOG_LINKS. The third
    on a call_insn is CALL_INSN_FUNCTION_USAGE, separate from REG_NOTES."""
    tail = node[6:]
    if tail and isinstance(tail[0], str) and tail[0].startswith("{"):
        tail = tail[1:]
    links = {}
    if tail:
        for link in nodes(tail[0], "insn_list"):
            relation = link[0].partition(":")[2]
            links[int(link[1])] = {"": "t", "REG_DEP_ANTI": "a",
                                   "REG_DEP_OUTPUT": "o"}.get(relation, relation)
    uses = ()
    if kind(node) == "call_insn" and len(tail) >= 3:
        uses = tuple(dict.fromkeys(reg for use in nodes(tail[2], "use")
                                   if (reg := register(use[1])) in ARG_REGS))
    return Insn(int(node[1]), kind(node), block, node[4], links, uses, delay)


def instructions(text):
    """Final RTL chain of a dump. In a .dbr call sequence, the slot executes
    before the callee reads its arguments; retain its actual slot marker."""
    block = None
    starts = list(RTL_START.finditer(text))
    for i, start in enumerate(starts):
        chunk = text[start.start():starts[i + 1].start() if i + 1 < len(starts) else None]
        node = rtl(chunk)
        opcode = kind(node)
        if opcode == "note":
            m = BLOCK.search(chunk.splitlines()[0])
            if m:
                block = int(m[1])
        elif opcode in ("insn", "call_insn", "jump_insn"):
            if kind(node[4]) == "sequence":
                children = node[4][1]
                branch, *slots = children
                if kind(branch) == "call_insn":
                    for slot in slots:
                        yield instruction(slot, block, delay=True)
                    yield instruction(branch, block)
                else:
                    yield instruction(branch, block)
                    for slot in slots:
                        # A branch slot can execute on only one path. Its
                        # definition is not a move in the next call's block.
                        yield instruction(slot, None, delay=True)
            else:
                yield instruction(node, block)


@dataclass
class Row:
    block: int
    rank: int
    priority: int
    cost: int
    unit: str
    forward: tuple
    grouped: bool


@dataclass
class ReadyRound:
    block: int
    tick: int
    previous: int | None
    ready: tuple
    rows: dict


def schedule(text):
    """Read the pre-schedule dependency table and actual issue trace.

    Sched1 can print the region again after scheduling, with changed dep
    counts and row order. Only pre-ready tables establish source order.
    """
    rows, issued = {}, {}
    local_rows = {}
    block = table_block = previous = None
    round_ = None
    remaining = set()
    ranks = Counter()
    for line in text.splitlines():
        if m := SCHED_BLOCK.search(line):
            block = int(m[1])
            table_block = previous = round_ = None
            local_rows = {}
        elif m := TABLE_BLOCK.search(line):
            table_block = int(m[1])
        elif round_ is None and table_block is not None and (m := TABLE_ROW.match(line)):
            uid, priority, cost = int(m["uid"]), int(m["priority"]), int(m["cost"])
            forward = tuple(map(int, m["forward"].split()))
            unit, grouped = m["unit"].strip(), bool(m["group"])
            if uid not in rows:
                ranks[table_block] += 1
                rows[uid] = Row(table_block, ranks[table_block], priority, cost, unit, forward, grouped)
            source = rows[uid]
            local_rows[uid] = Row(source.block, source.rank, priority, cost, unit, forward, grouped)
        elif block is not None and (m := READY.search(line)):
            round_ = ReadyRound(block, int(m[1]), previous, tuple(map(int, m[2].split())), local_rows)
            remaining = set(round_.ready)
        elif round_ is not None and (m := QUEUE.search(line)):
            remaining.discard(int(m[1]))
        elif round_ is not None and (m := ISSUE.search(line)):
            uid = int(m[1])
            issued[uid] = replace(round_, ready=tuple(r for r in round_.ready if r in remaining))
            remaining.discard(uid)
            previous = uid
    return rows, issued


@dataclass
class Move:
    reg: int
    source: Insn
    value: str


@dataclass
class Call:
    insn: Insn
    moves: list
    missing: tuple


def calls(insns):
    """Last explicit definition of each used argument register in the
    call's block. A previous call can clobber it; do not guess across calls
    or block boundaries. A missing move can be an unchanged incoming arg."""
    result = []
    definitions = {}
    block = None
    for pos, insn in enumerate(insns):
        if insn.block != block:
            definitions.clear()
            block = insn.block
        if insn.opcode == "call_insn":
            found = sorted((definitions[r] for r in insn.uses if r in definitions),
                           key=lambda item: item[0])
            result.append(Call(insn, [move for _, move in found],
                               tuple(r for r in insn.uses if r not in definitions)))
            definitions.clear()
        elif insn.opcode == "jump_insn":
            definitions.clear()
        elif insn.block is not None:
            for reg in insn.clobbers:
                definitions.pop(reg, None)
            for reg, val in insn.sets.items():
                if reg in ARG_REGS:
                    definitions[reg] = (pos, Move(reg, insn, val))
    return result


class Phase:
    def __init__(self, text, source=""):
        self.insns = list(instructions(text))
        self.by_uid = {i.uid: i for i in self.insns}
        self.calls = {c.insn.uid: c for c in calls(self.insns)}
        self.rows, self.issued = schedule(text)
        self.preorder = {i.uid: n for n, i in enumerate(instructions(source), 1)}
        self.links = defaultdict(dict)
        for insn in self.insns:
            for uid, relation in insn.links.items():
                self.links[uid][insn.uid] = relation

    def row(self, uid):
        event = self.issued.get(uid)
        return event.rows.get(uid, self.rows.get(uid)) if event else self.rows.get(uid)

    def dependents(self, uid):
        """The scheduler's forward list, with LOG_LINKS relation labels.
        Count only dependents in the original basic block."""
        row = self.row(uid)
        if row:
            targets = row.forward
            block = row.block
            same = {t: self.links[uid].get(t, "?") for t in targets
                    if t in self.rows and self.rows[t].block == block}
            other = [t for t in targets if t not in same]
        else:
            block = self.by_uid[uid].block
            same = {t: k for t, k in self.links[uid].items()
                    if self.by_uid[t].block == block}
            other = [t for t in self.links[uid] if t not in same]
        return same, other

    def reason(self, first, second):
        """Return the first observed ranking rule that explains this pair.
        Only compare candidates in the same sorted ready list. Instructions
        freed during a cycle, resource conflicts and interblock motion can
        change issue order without a fresh ranking."""
        a, b = first.source.uid, second.source.uid
        event = self.issued.get(a)
        if event is None or a not in event.ready or b not in event.ready:
            return "unknown (no shared sorted ready list at issue)"
        if event.ready.index(a) < event.ready.index(b):
            return "unknown (ready-list ranking favored the later move)"
        ra, rb = event.rows.get(a), event.rows.get(b)
        if ra is None or rb is None:
            return "unknown (priority unavailable)"
        if ra.grouped or rb.grouped:
            return "unknown (scheduler groups instructions)"
        if ra.priority != rb.priority:
            if ra.priority > rb.priority:
                return "priority"
            return "unknown (priority favored later move)"
        last = event.previous
        rel_a = first.source.links.get(last)
        rel_b = second.source.links.get(last)
        last_row = event.rows.get(last)
        if last_row and ((a in last_row.forward and rel_a is None)
                         or (b in last_row.forward and rel_b is None)):
            return f"unknown (relation to last insn {last} not in LOG_LINKS)"
        if rel_a != rel_b or (rel_a == "t" and (ra.cost, ra.unit) != (rb.cost, rb.unit)):
            return f"unknown (relation to last insn {last}: {rel_a or '-'} vs {rel_b or '-'})"
        if ra.block != rb.block:
            return "unknown (different source blocks)"
        da, xa = self.dependents(a)
        db, xb = self.dependents(b)
        if len(da) != len(db):
            if len(da) > len(db) and len(da) + len(xa) >= len(db) + len(xb):
                return "dependents"
            return "unknown (same-block dependent count favored later move or cross-block links differ)"
        if len(xa) != len(xb):
            return "unknown (cross-block dependent counts differ)"
        if ra.rank < rb.rank:
            return "LUID"
        return "unknown (source LUID order favored later move)"


def show_move(phase, move):
    uid = move.source.uid
    row = phase.row(uid)
    if row:
        rank = f"{row.rank} (bb {row.block}, relative)"
    elif uid in phase.preorder:
        rank = f"unknown (pre-pass position {phase.preorder[uid]})"
    else:
        rank = "unknown"
    same, other = phase.dependents(uid)
    deps = ", ".join(f"{n}{kind_}" for n, kind_ in same.items()) or "-"
    extra = f"; outside block: {', '.join(map(str, other))}" if other else ""
    priority = str(row.priority) + (" (grouped)" if row.grouped else "") if row else "unknown"
    log_links = {t: k for t, k in phase.links[uid].items()
                 if phase.by_uid[t].block == move.source.block}
    links_note = ""
    if row and set(log_links) != set(same):
        links_note = "; LOG_LINKS: " + (", ".join(f"{t}{k}" for t, k in log_links.items()) or "-")
    print(f"    {hard(move.reg):>4} = {move.value}  uid={uid}  source LUID={rank}"
          f"  priority={priority}  dependents={len(same)} [{deps}]{extra}{links_note}")


def show_phase(phase, call, label):
    print(f"  {label}:")
    if call is None:
        print("    unknown (call UID absent)")
        return
    for move in call.moves:
        show_move(phase, move)
    for reg in call.missing:
        print(f"    {hard(reg):>4}: unknown (no explicit same-block argument move)")
    if not call.moves and not call.missing:
        print("    no explicit argument register uses")
    for a, b in itertools.combinations(call.moves, 2):
        print(f"    {hard(a.reg)}[uid {a.source.uid}] before {hard(b.reg)}[uid {b.source.uid}]: "
              + phase.reason(a, b))


def choose_calls(phases, selector):
    """Number call-name occurrences in final RTL order and correlate passes
    by UID, so repeated calls are not confused when their order changes."""
    all_calls = {}
    for phase in reversed(phases):
        all_calls.update({uid: call for uid, call in phase.calls.items() if uid not in all_calls})
    seen = Counter()
    selected = []
    target, sep, number = (selector or "").rpartition(":")
    if not sep or not number.isdigit():
        target, number = selector, None
    for uid, call in all_calls.items():
        name = call.insn.target
        seen[name] += 1
        if target is None or (name == target and (number is None or seen[name] == int(number))):
            selected.append((uid, name, seen[name]))
    return selected


def analyze(name, function, src, nm):
    if not match.server_up():
        match.server("start")
    dumps = Path("build/match/dumps") / name / f"sched-why-{os.getpid()}-{time.time_ns()}"
    extra = "-da -fsched-verbose=5" + (" -DNON_MATCHING" if nm else "")
    obj, _ = match.compile_file(name, src, extra=extra, dumps=dumps.as_posix())

    def read(ext, required=True):
        path = next((ROOT / dumps).glob(f"*.{ext}"), None)
        if path is None:
            if required:
                sys.exit(f"cc1 left no .{ext} in {dumps}")
            return ""
        return section(path.read_text(errors="replace"), function)[1]

    return (Phase(read("sched"), read("regmove", False)),
            Phase(read("sched2"), read("ce2", False)), Phase(read("dbr")), obj, dumps)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name", help="file as in config/splits.tsv")
    ap.add_argument("function")
    ap.add_argument("--call", help="call target, optionally :n (1-based occurrence in final RTL)")
    ap.add_argument("--nm", action="store_true", help="compile with -DNON_MATCHING")
    ap.add_argument("--src", help="compile this variant of the file instead")
    a = ap.parse_args()
    sched1, sched2, final, obj, dumps = analyze(a.name, a.function, a.src, a.nm)
    chosen = choose_calls([sched1, sched2, final], a.call)
    if not chosen:
        sys.exit("no calls selected")
    print(f"{a.function} ({a.name})")
    print("  source LUID = relative input-table order in its basic block; t=true, a=anti, o=output")
    for uid, target, n in chosen:
        print(f"\n{target}:{n} (call uid {uid})")
        show_phase(sched1, sched1.calls.get(uid), "sched1")
        show_phase(sched2, sched2.calls.get(uid), "sched2")
        print("  final (.dbr):")
        call = final.calls.get(uid)
        if call is None:
            print("    unknown (call UID absent)")
        else:
            for move in call.moves:
                slot = " [call delay slot]" if move.source.delay else ""
                print(f"    {hard(move.reg):>4} = {move.value}  uid={move.source.uid}{slot}")
            for reg in call.missing:
                print(f"    {hard(reg):>4}: unknown (no explicit same-block argument move)")
            if not call.moves and not call.missing:
                print("    no explicit argument register uses")
    print(f"\nobject: {obj}\ndumps: {dumps.as_posix()}/")


if __name__ == "__main__":
    main()
