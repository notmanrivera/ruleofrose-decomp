#!/usr/bin/env python3
"""Inline assembly statements in the compiled code, not in the diff's text.

    tools/.venv/bin/python tools/inline_asm_check.py unk/SctLayer game/gamman
    tools/.venv/bin/python tools/inline_asm_check.py            # every src/ file
    tools/.venv/bin/python tools/inline_asm_check.py --update   # write the baseline

A function written as asm() inside C++ matches byte for byte and is no
decompilation (CLAUDE.md: no inline asm to force a match). merge_worker.sh's
text filter missed __asm__ __volatile__, an asm on the line after `if (a)`,
one split over two lines or hidden in a #define (2026-12-11 review). The
compiler marks every asm statement it emits with #APP / #NO_APP in its -S
output, whatever the spelling; register or symbol pins (asm("$6"),
asm("D_...")) emit none. This compiles each file with -S in the ror-build
image and counts those blocks between a function's .ent and .end (INCLUDE_ASM
is file-scope asm, #APP too but outside any function); no file may have more than
config/inline_asm.tsv says (today: the assert handler's nop loops, faithful to
the game). Exit 1 when one does. Three exceptions. The first (owner, 2026-12-22) is the
SDK's inlined sceVu0CopyVector, `lq $6` + `sq $6`: a block with exactly that
pair is not counted, and only include/sdk/vu0copy.h may spell it. The second
(owner, 2026-12-23) is a hand-written emergency stop, a lone `break 0`, which
only include/debug_break.h may spell. The third (owner, 2026-12-28) is the SDK's
ExitHandler(), the end of an interrupt handler: `sync.l` + `ei`, which only
include/sdk/eekernel.h may spell.

File-scope asm (2026-12-13 audit) is read from the -E output of the same
run: a whole function written as a top-level __asm__ split over lines passed
the text filter, this count and match.py (a plain FUNC symbol, no
.NON_MATCHING), and progress.py counted it as decompiled. A file-scope asm
may hold only INCLUDE_ASM, INCLUDE_RODATA and directives (.set, .section,
data in .rodata); and every asm function it pulls in must be one of the
file's INCLUDE_ASM lines as progress.py reads them (an INCLUDE_ASM behind
another macro name would count as decompiled too). Neither has a baseline.
"""
import argparse
import codecs
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import configure  # noqa: E402
import match  # noqa: E402

BASELINE = ROOT / "config/inline_asm.tsv"
APP = re.compile(r"^\s*#APP\s*$")
NO_APP = re.compile(r"^\s*#NO_APP\s*$")
SDK_COPY = re.compile(r"lq\s+\$6,\s*0\(\$\w+\)\nsq\s+\$6,\s*0\(\$\w+\)$")
SDK_COPY_HOME = "include/sdk/vu0copy.h"
BREAK = re.compile(r"break\s+0$")
BREAK_HOME = "include/debug_break.h"
EXIT_HANDLER = re.compile(r"sync\.l\s*[;\n]\s*ei$")
EXIT_HANDLER_HOME = "include/sdk/eekernel.h"
FUNC_START = re.compile(r"^\s*\.ent\s")
FUNC_END = re.compile(r"^\s*\.end\s")
ASM_KW = re.compile(r"\b(__asm__|__asm|asm)\b")
ASM_OPEN = re.compile(r"\s*(?:volatile|__volatile__|goto)?\s*\(")
STRING = re.compile(r'\s*"((?:[^"\\]|\\.)*)"')
SCOPE_BRACE = re.compile(r'(\bnamespace(\s+\w+)?|\bextern\s*"C(\+\+)?")\s*$')
DATA = re.compile(r"\.(word|half|hword|byte|dword|space|skip|fill|incbin|ascii|asciz|string|insn|inst)\b")


def files_all():
    return sorted(p.relative_to(ROOT / "src").with_suffix("").as_posix() for p in (ROOT / "src").rglob("*.cpp"))


def count(names, pre=None):
    """{file: number of #APP blocks in its -S output}; a compile error exits.
    `pre`, if given, gets {file: its -E output} from the same run."""
    script = ["set -u", "cd /work/src"]
    for n in names:
        cmd = configure.compile_cmd(n, n + ".cpp", "-", "")
        script.append(f"echo '@@@ {n}'; {cmd.replace(' -c ', ' -S ')} 2>/dev/null || echo '@@@FAIL {n}'")
        if pre is not None:
            script.append(f"echo '@@@E {n}'; {cmd.replace(' -c ', ' -E ')} 2>/dev/null; echo '@@@/E'")
    # by stdin: a header that many files include makes a script longer than a
    # Windows command line may be; as bytes, so that no \\r gets in
    r = subprocess.run([match.docker(), "run", "--rm", "-i", *match.image_args(),
                        "sh", "-c", "cat >/tmp/count.sh && sh /tmp/count.sh"],
                       input="\n".join(script).encode(), capture_output=True)
    text = r.stdout.decode(errors="replace").replace("\r\n", "\n")
    if pre is not None:
        pat = re.compile(r"^@@@E (\S+)\n(.*?)^@@@/E\n?", re.S | re.M)
        pre.update((m.group(1), m.group(2)) for m in pat.finditer(text))
        text = pat.sub("", text)
    out, failed = parse(text, names)
    if failed:
        sys.exit("could not compile with -S: " + ", ".join(failed))
    return out


def hidden_asm(name, preprocessed, src_text):
    """(file-scope asm lines that are code, asm functions pulled in that
    tools/progress.py does not subtract) of one file: either way a
    function would count as decompiled while it is still asm."""
    import progress
    code, funcs = [], []
    for t in top_level_asm(preprocessed):
        c, f = asm_contents(t)
        code += c
        funcs += f
    return code, sorted(set(funcs) - set(progress.asm_funcs(src_text)))


def top_level_asm(text):
    """The templates of the file-scope asm statements in preprocessed C++
    (-E output): string literals joined, escapes kept. A file-scope asm
    emits no #APP inside a function, so the -S count cannot see one; an asm
    label on a declaration (int f() asm("x");) is not a statement."""
    out, stack, depth, i, n = [], [], 0, 0, len(text)
    while i < n:
        c = text[i]
        if c == "#" and (i == 0 or text[i - 1] == "\n"):      # line marker
            j = text.find("\n", i)
            i = n if j < 0 else j + 1
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
        elif c == "{":
            scope = bool(SCOPE_BRACE.search(text[max(0, i - 200):i]))
            stack.append(scope)
            depth += not scope
            i += 1
        elif c == "}":
            depth -= stack and not stack.pop()
            i += 1
        elif (m := ASM_KW.match(text, i)) and (i == 0 or not (text[i - 1].isalnum() or text[i - 1] in "_$")):
            prev = re.sub(r"(^|\n)#[^\n]*", "", text[max(0, i - 2000):i]).rstrip()
            q = ASM_OPEN.match(text, m.end())
            if q and depth == 0 and (not prev or prev[-1] in ";{}"):
                k, parts = q.end(), []
                while (st := STRING.match(text, k)):
                    parts.append(st.group(1))
                    k = st.end()
                out.append("".join(parts))
                i = k
            else:
                i = m.end()
        else:
            i += 1
    return out


def asm_contents(template):
    """(lines that put code in .text, asm functions it includes) of one
    file-scope asm template. INCLUDE_ASM, INCLUDE_RODATA, labels.inc and
    directive-only blocks (.set, .section, .align; data words in .rodata)
    have no code lines; a label, an instruction, data in .text or an
    .include of anything but asm/ and labels.inc is code."""
    sec, code, funcs = ".text", [], []
    for ln in codecs.decode(template, "unicode_escape").split("\n"):
        t = ln.split("#")[0].strip()
        if not t:
            continue
        m = re.match(r"\.section\s+(\S+)|\.(text|data|rdata|rodata|bss)\b", t)
        if m:
            sec = m.group(1) or "." + m.group(2)
        elif t.startswith(".include"):
            f = re.match(r'\.include\s+"asm/nonmatchings/[^"]+/([^/"]+?)(?:\.words)?\.s"$', t)
            if f and sec.startswith(".text"):
                funcs.append(f.group(1))
            elif not re.match(r'\.include\s+"(asm/[^"]+\.s|include/labels\.inc)"$', t):
                code.append(t)
        elif not t.startswith(".") or DATA.match(t) and sec.startswith(".text"):
            code.append(t)
    return code, funcs


def parse(text, names):
    """({file: #APP blocks inside functions}, [files that failed]) from the
    '@@@ <file>' separated -S outputs."""
    out, cur, failed, inside, block = {n: 0 for n in names}, None, [], False, None
    for line in text.splitlines():
        if line.startswith("@@@FAIL "):
            failed.append(line[8:])
        elif line.startswith("@@@ "):
            cur, inside, block = line[4:], False, None
        elif block is not None:
            # an empty block is a compiler barrier (asm volatile("" ::: "memory"),
            # asm("" : "+r"(x))): it emits no instruction and stays allowed
            if NO_APP.match(line):
                out[cur] += bool(block) and not any(a.match("\n".join(block)) for a in (SDK_COPY, BREAK, EXIT_HANDLER))
                block = None
            elif line.strip() and not line.strip().startswith("#"):
                block.append(line.strip())
        elif FUNC_START.match(line):
            inside = True
        elif FUNC_END.match(line):
            inside = False
        # only inside a function: INCLUDE_ASM and INCLUDE_RODATA are
        # file-scope asm, which the compiler wraps in #APP too
        elif cur and inside and APP.match(line):
            block = []
    return out, failed


def copy_spelled(root=ROOT):
    """Files that write an accepted asm themselves: the SDK copy's outside
    include/sdk/vu0copy.h, a break outside include/debug_break.h, the end of an
    interrupt handler outside include/sdk/eekernel.h."""
    out = []
    for d in ("src", "include"):
        for p in sorted((root / d).rglob("*")):
            f = p.relative_to(root).as_posix()
            if p.suffix not in (".cpp", ".h", ".c"):
                continue
            text = p.read_text(encoding="utf8", errors="replace")
            if (f != SDK_COPY_HOME and re.search(r'"\s*[ls]q\s+\$', text)
                    or f != BREAK_HOME and re.search(r'asm\w*\s*(?:\w+\s*)?\(\s*"\s*break\b', text)
                    or f != EXIT_HANDLER_HOME and re.search(r'asm\w*\s*(?:\w+\s*)?\(\s*"\s*(?:sync\.l|ei)\b', text)):
                out.append(f)
    return out


def load():
    base = {}
    if BASELINE.exists():
        for l in BASELINE.read_text(encoding="utf8").splitlines():
            if l and not l.startswith("#"):
                f, n = l.split("\t")[:2]
                base[f] = int(n)
    return base


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*")
    ap.add_argument("--update", action="store_true", help="write the counts as the baseline")
    a = ap.parse_args()
    names = [f.removeprefix("src/").removesuffix(".cpp") for f in a.files] or files_all()
    pre = {}
    res = count(names, pre)
    base = load()
    hidden = {}
    for n in names:
        code, funcs = hidden_asm(n, pre.get(n, ""), (ROOT / "src" / f"{n}.cpp").read_text(encoding="utf8"))
        if code or funcs:
            hidden[n] = (code, funcs)
    if a.update:
        base = {**base, **res} if a.files else res
        BASELINE.write_text("# file\tinline asm statements (#APP blocks; tools/inline_asm_check.py --update)\n"
                            + "".join(f"{f}\t{n}\n" for f, n in sorted(base.items()) if n), encoding="utf8", newline="\n")
        print(f"baseline: {sum(1 for n in base.values() if n)} files with inline asm")
        return
    worse = [f for f, n in res.items() if n > base.get(f, 0)]
    for f in worse:
        print(f"WORSE {f}: {res[f]} inline asm statements (baseline {base.get(f, 0)}): write it in C++")
    for f, (code, funcs) in sorted(hidden.items()):
        if code:
            print(f"WORSE {f}: file-scope asm with code ({'; '.join(code[:3])}): write it in C++")
        if funcs:
            print(f"WORSE {f}: pulls in asm for {', '.join(funcs)} without a plain INCLUDE_ASM line "
                  "(tools/progress.py would count it as decompiled)")
    spelled = copy_spelled()
    for f in spelled:
        print(f"WORSE {f}: spells an accepted asm itself: include sdk/vu0copy.h, debug_break.h or sdk/eekernel.h")
    print(f"inline asm check: {len(res)} files, {len(set(worse) | set(hidden) | set(spelled))} worse")
    sys.exit(1 if worse or hidden or spelled else 0)


if __name__ == "__main__":
    main()
