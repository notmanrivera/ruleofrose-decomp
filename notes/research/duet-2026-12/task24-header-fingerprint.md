# Task 24: header fingerprint (header archaeology)

Measured on GitHub main **e2d222c7** (2026-12-15); the 5 commits were then
rebased on **6dd4ef5** and re-measured there: the same 4 NON_MATCHING
functions change with the patch (0 in the normal build), heap_canary is 0
with the patch (default set and --all) and 14 changes with the stock
compiler (15 on e2d222c7), and the 001693A4 keys are unchanged.
Toolchain measured: ee-gcc 2.96 (cc1plus "2.96-ee-001003-1", stock sha256
560e6f27...), run outside Docker on a 64-bit Linux host with the repo's
flags. No game ELF or game asm was available: "matched" means a function
that the repo's build reports as matching, so our object is the game's
bytes there.

## Idea

With ee-gcc 2.96, renaming a member or adding text to a header changes the
asm of functions in files that do not use it (task 16's "interning"). The
question: is that a signal (the original headers left a fingerprint in the
game's codegen, so we could deduce them, or tune headers to close near
misses), or only a hazard?

## Short answer

It is a hazard with a precise cause, and it is now fixed and guarded. It
is not a fingerprint of the original headers.

- The cause is one 4-byte stale read in `mips_legitimate_address_p`. It
  decides whether `sym+off($reg)` is a legal address. When it is refused,
  combine does not fold the address: we get `lui`/`addiu`/`addu`, often
  with the `%hi` hoisted into an `$sN`, instead of `lw x,%lo(sym+off)($r)`.
- On SCE's hosts the read was (almost) always "legal". Every matched
  function in the repo agrees: 157-256 matched functions break if it is
  refused, and none needs a refusal.
- With the read fixed to "legal", header text cannot change codegen any
  more: 16 random header pads and two real renames change nothing in
  either mode. So there is nothing left to read from header text.
- The residual lever is a diagnostic: a few near misses (the "hi16 /
  hoisted %hi" ones) may be exactly a refused address in the original
  build. Tools to test that against the real ELF are included.

## What existed, and how this differs

- docs/EE_GCC_TECHNIQUES.md, "No known fix yet": "Hoisting `%hi(D)` into
  `$sN` or not (21 open; the `D_006FBD80+0x2920` fold)". This is the same
  decision; the docs now point to the diagnostic.
- notes/HARD.md "hi16" rows (001693A4 func_00169F94 / func_0016A1DC,
  mnuBase func_00191DC8, 0020ED9C func_00213F48, and four "hi16?" rows).
- Task 16 (round 4) found that renames shifted unrelated NON_MATCHING
  functions and called it "interning"; it took it as an ordering effect of
  identifier creation. That was the symptom of this bug.
- tools/order_probe.py (2026-11-23) tested the Xenosaga "LO_SUM alias"
  patch idea and found nothing; tools/fix_hi16.py rewrites `%hi` reloc
  noise after assembly. Neither touches this decision.
- notes/research/external-2026-11-23-*regalloc* and tools/regalloc*.py are
  about register allocation; R23 is about the permuters. None looked at
  the compiler's own nondeterminism.
- The external research note that our compiler is "stock decompme" still
  holds except for these 15 bytes.

New here: the mechanism (traced in gdb down to the instruction), the
compiler patch, the A/B compilers, a per-symbol forcing tool and a guard.

## The mechanism

gcc snapshot 2000-10-03, config/mips/mips.c, `mips_legitimate_address_p`,
`(plus reg CONSTANT)` branch:

    && (!TARGET_64BIT || (INTVAL (xplus1) > 0))

- The R5900 is TARGET_64BIT, so INTVAL reads a 64-bit HOST_WIDE_INT.
- On an i386 host HOST_WIDE_INT is `long long`, so every rtx field (rtunion)
  is 8 bytes: fld[0] at +4, fld[1] at +12.
- A CONST_INT fills its 8 bytes. A SYMBOL_REF, CONST, HIGH or LABEL_REF
  keeps a 4-byte pointer in fld[0]; INTVAL's high half is bytes +8..+11,
  which nothing writes. `rtx_alloc` clears only the 4-byte header, so the
  word is whatever the GGC page held there before.
- Fresh mmap'd pages are zero, so usually the word is 0 and the test is
  `pointer > 0`: legal. It is refused when the stale word is negative:
  - an old pointer, on a 64-bit host where a 32-bit process maps near
    0xF7xxxxxx;
  - the high word of an old negative CONST_INT (0xffffffff), on any host.
- Every identifier, string and path the file interns shifts the GGC
  allocation history, so a header edit moves which stale word lands under
  which rtx.

Evidence:
- gdb breakpoint at 0x821b842 (`mov 0x8(%ebx),%eax`): the high word read
  there differs between two builds of the same function that come out
  different, and flips the branch.
- RTL dumps: the first pass that differs is combine; the `leasi`-style
  insn (insn 362 in the test case) is recognised in one build and not the
  other.

## Measurements (main e2d222c7, 129 game files, -S, both modes)

Builds: normal = 5,181 functions, NON_MATCHING (NM) = 5,601.

| Compiler | Normal vs stock | NM vs stock |
|---|---|---|
| stock under `setarch -L -R` (low addresses, no ASLR) | 0 | 4 |
| patched "legal" (acc) | 0 | 4 (the same 4) |
| acc vs stock under `setarch -L -R` | 0 | 0 |
| rejsym (SYMBOL_REF/CONST/HIGH refused) | 157 matched fns, 47 files | 202, 55 files |
| rejall (all but CONST_INT refused) | 256 matched fns, 69 files | 334, 76 files |

The 4 NM functions: game/gamman func_001C2F50, system/sysnowloading
func_0020A368, unk/001A6830 func_001AF5E0, unk/MnuDiary func_0019DCBC.
`-L` alone gives the low-address result; `-R` alone does not.

Example of what "refused" does to matched code (dogactor getTagSize):
`lw $2,$L2($2)` becomes `lui`/`addiu`/`addu`/`lw`.

### Header pads (random `-include` of 1-30 unused `extern int` lines)

| Compiler | Seeds 1-16 |
|---|---|
| stock, this host | every pad changes 2-10 NM functions; 4 of 16 change matched code (isMotionDone__10TskMtnMove, sysnowloading func_0020D428, four functions of unk/001693A4) |
| stock under `setarch -L -R` | 0 changes, except seed 12: NM mcd/mcdman func_0018B2BC (stale 0xffffffff CONST_INT word) |
| patched (acc) | 0 changes in both modes, all 16 |
| patched under `setarch -L -R` | 0, seed 12 included |

Even the `-include` path's length matters: the same pad contents at
another path changed a different matched function (mnuSelectLanguage
func_001BDDBC instead of isMotionDone).

### Real renames

- e1: `m_mat` -> `m_matrix`; e2: e1 plus `m_dirty` -> `m_matrixIsOutOfDate`.
- Stock: changes MATCHED mnu/mnuSelectLanguage func_001BDDBC (normal), and
  NM unk/001A6830 func_001AB04C, func_001AF5E0, unk/MnuDiary func_0019DCBC.
- Patched: no change. (unk/EffWater1 was left out: my sed created a
  duplicate `m_matrix` there, a compile error unrelated to this.)

### How often the decision is "refused" at all

gdb log of every evaluation, whole tree, stock, ASLR off:
- Normal build: 31,959 evaluations. Non-CONST_INT with a negative stale
  word: 1 (a CONST) on this host, 0 under `setarch -L -R`. SYMBOL_REF: 1,300
  zero, 21 positive. LABEL_REF: 262 positive, 66 zero.
- NM on this host: SYMBOL_REF negative 10, CONST negative 2.

So on a low-address host a refusal needs a stale negative CONST_INT word
under the rtx. That happened once in 16 pads (seed 12). This is the only
way the original build could carry a "fingerprint", and it is sparse and
not reproducible from source text.

## Near misses: is the decision live?

"Live" means the function's asm differs between the patched compiler and
rejsym/rejall (NM build), so a refusal could be the missing piece.

Live with rejsym and rejall (keys from `la_force.py list`, count of checks):

| File | Function | Keys |
|---|---|---|
| unk/0020ED9C | func_002107AC | D_007B4700 (6) |
| unk/0020ED9C | func_00213F48 (HARD.md hi16) | D_002D9C08 (8), D_002D9E08 (5) |
| game/gamtrg | func_001D8F04 | D_006FE6A0 (8), D_006FE6A0+64 (1) |
| mag/magloader | func_00142908 | D_00298D80 (7) |
| unk/001D3B44 | func_001D4370 (HARD.md hi16) | D_006FBD80+10528 (8) |
| mag/maglifepc3 | func_0011DD40 | D_00298178 (4), D_00297210 (4) |
| game/gamman | func_001C2F50 | chapterBank.1102 (7) |
| system/sysnowloading | func_0020A368 | *D_006FE6A0 (46), +64, +80, +96, label (3) |
| unk/001A6830 | func_001AF5E0 | D_002B88F8 (14), D_002B6E88 (7) |
| unk/MnuDiary | func_0019DCBC | D_006E9408 (8) |
| unk/001693A4 | func_00169F94 (HARD.md hi16) | D_006FE6A0 (8), D_006FBD80+10528 (8), D_00298DE8 (3) |
| unk/001693A4 | func_0016A1DC (HARD.md hi16) | same three, D_006FBD80 (1) |
| unk/mnuBase | func_00191DC8 (HARD.md hi16) | D_0029BB70 (3) |

Live with rejall only (jump-table LABEL_REFs): unk/TskMsgMan func_001EC344,
unk/PigMain func_0015AD18 and game/gamman func_001C9C1C (label, 3 each).

Not live (header text, refusals and this whole mechanism cannot help):
func_0015D680, 001CB01C, 0016E438, 0016E92C, EffBg1__vfunc_02, 0015D738,
MagLifeNoise__vfunc_06, 001F14CC, 001BEBEC, 0018F0EC, 0015FEE8, 00167230,
MnuPBook__vfunc_06, 00195A34, 0019BD6C, 0020F98C, and HARD.md's "hi16?"
rows mnusvld func_001A6AB8, maglifemenu func_0012CF3C, msgman
func_001848C4.

A `*` key means the symbol is declared with `asm("...")` (cc1's "no
prefix" mark); use it as `la_force.py list` prints it.

Whether any live function MATCHES with a refusal can only be seen against
the game's bytes: commands below.

## Results on the game's ELF (Claude Code, 2026-12-15)

- Image built with the expected hashes; full build with the patched
  compiler OK (2326/2326), normal build unchanged.
- The 4 NON_MATCHING drafts, stock -> patched, edits: func_001C2F50
  574 -> 570, func_0020A368 124 -> 93, func_001AF5E0 117 -> 97,
  func_0019DCBC 91 -> 95. Three got closer, one slightly further.
- Refused vs legal (step 5, 13 files): nothing reaches MATCH.
- Worse when refused, so "legal" is right and the gap is in the C:
  func_002107AC 1 -> 10, func_001D8F04 2 -> 9, func_00142908 3 -> 21,
  func_0011DD40 4 -> 16, func_00191DC8 3 -> 5, func_00169F94 33 -> 55,
  func_0016A1DC 33 -> 52, func_001D4370 6 -> 10. This covers every
  notes/HARD.md "hi16" row tested (00169F94, 0016A1DC, 001D4370,
  00191DC8): the hoisted `%hi` there is not the compiler's choice. Look
  for it in the source shape instead.
- Closer when refused, none matching: game/gamtrg func_001D95C4 11 -> 7,
  func_001DBC5C 29 -> 24, func_001DBB74 30 -> 29; game/gamman
  func_001C65E8 12 -> 8; unk/MnuDiary func_0019DCBC 95 -> 91,
  func_0019C16C 147 -> 145. In the 4 best, refusing one symbol gives the
  same result as refusing all of them.

What the 6 "closer" ones mean: in each, the game builds at least one
address with `lui`/`addiu`/`addu` where our C lets combine fold it. The
original compiler on SCE's hosts refused an address only through a stale
negative CONST_INT word, which is rare (1 case in 16 pads here). The
likelier cause is the original source: the address computed apart from
the access (a pointer local such as `T *tab = D_x;`, `&D_x[i]` taken once,
or the base passed in), which gives the same unfolded shape and can be
written in C. The remaining edits (4 to 140) are other differences, so
none of them is one refusal away from matching. Worth a try where the gain
is large relative to the rest: func_001D95C4 (11 -> 7) and func_001C65E8
(12 -> 8). Use `la_force.py list` to get the symbol, then write that
access through a pointer local. Do not commit a refusal (ee-gcc2.96-force)
into the build for these.

## Patches (git format-patch, on 6dd4ef5)

1. **docker: make ee-gcc 2.96 independent of the host's heap addresses**
   (docker/eegcc296_heapfix.py new, docker/Dockerfile, docker/ee-cc).
   Patches 15 bytes of cc1plus at 0x821b842 so any xplus1 but CONST_INT is
   legal; keeps ee-gcc2.96-stock and adds -rejsym, -rejall. Every file is
   checked by sha256 before and after. **Needs build check**: it changes
   the build's compiler. Expected: normal build identical; 4 NM functions
   change (listed above). Not tested inside Docker (no daemon here); the
   script was run on a copy of the compiler tree and is idempotent.
2. **match.py: --compiler** (tools/configure.py, tools/match.py). Default
   command line verified identical; mw/i3d keeps ee-gcc 3.2. Cannot change
   codegen.
3. **la_force** (docker/eegcc296_heapfix.py, docker/Dockerfile adds gdb,
   docker/ee-cc comment, tools/la_force_gdb.py, tools/la_force.py). An
   ee-gcc2.96-force compiler: the patched cc1plus under gdb, which refuses
   what build/la_force.txt names. Diagnostic only; with no spec it runs the
   same bytes as ee-gcc2.96. Tested on unk/001693A4 NM: no spec = patched
   output; `reject * *` = rejall output; one key changes one function.
   Needs the image rebuilt; gdb under Docker needs ptrace, which Docker's
   default seccomp profile allows on kernels >= 4.8.
4. **heap_canary** (tools/heap_canary.py, tests/test_tools.py). The guard:
   compiles 10 files, both modes, with and without 3 fixed pads; exit 1 on
   any change. Measured: patched 0 changes (and 0 with --all: 128 files x
   2 modes x 3 pads, about 6 s locally for the default set); stock exit 1,
   15 changes. Cannot change codegen.
5. **docs: Host heap addresses** (docs/EE_GCC_TECHNIQUES.md, this note).

tools/selftest.sh: OK. rules_check: none worse. layout_check needs Docker
(not run; no src/ or include/ change).

## Verdict

- **Fingerprint of the original headers: no.** The original compiler's
  decision did not depend on header text except through a rare stale
  negative CONST_INT word, which no source edit can aim at. Matched code
  constrains nothing about header names or order. Stop renaming, padding
  or reordering headers to move a near miss.
- **Hazard: yes, now closed.** Until patch 1, any header edit (task 16's
  names, round 4's renames) could silently change matched functions on a
  64-bit host, and different hosts could build different code. The patch
  removes it; heap_canary keeps it removed. Worth merging.
- **Lever: small and diagnostic.** For the ~13 live hi16 near misses,
  rejsym/la_force tell in one run whether a refused address is the whole
  difference. If one is, the C is not wrong and no C change will match it.
  Options then: leave it NON_MATCHING with a comment (recommended), or
  build that one file with ee-gcc2.96-force and a committed spec (exact
  replay of the original compiler's choice, but it ties the build to gdb;
  Rubén's call).

## Commands for Claude Code (real ELF, repo root)

1. Apply the 5 patches on 6dd4ef5 (`git am`), then rebuild the image:

       docker build -t ror-build docker/

   The build log must show `ee-gcc2.96: 11b95a17e5bbfd59`, `-rejall`,
   `-rejsym` and `ee-gcc2.96-force: wrapper`.
2. Build check of patch 1:

       tools/dock python3 tools/configure.py && tools/dock ninja

   build/ok must exist (normal build unchanged).
3. NM drafts that change (expect a different diff, not a regression of
   matched code):

       for f in game/gamman system/sysnowloading unk/001A6830 unk/MnuDiary; do
         tools/.venv/bin/python tools/match.py $f --extra=-DNON_MATCHING; done

   Report for each of func_001C2F50, func_0020A368, func_001AF5E0,
   func_0019DCBC whether it got closer or further (rows before/after).
4. Guard:

       tools/dock python3 tools/heap_canary.py
       tools/dock python3 tools/heap_canary.py --compiler ee-gcc2.96-stock   # must fail
       tools/dock python3 tools/heap_canary.py --all

   Exit 0 = no change, 1 = functions changed, 2 = compiles failed (check
   not run). Pads and outputs are under /tmp/heap_canary inside the
   container, so it also runs on a Windows bind mount (the first version
   put them under /work/build, where the 32-bit cc1plus gets EOVERFLOW).

5. Live near misses, refused vs legal (NM attempts):

       for f in unk/0020ED9C game/gamtrg mag/magloader unk/001D3B44 mag/maglifepc3 \
                game/gamman system/sysnowloading unk/001A6830 unk/MnuDiary unk/001693A4 \
                unk/mnuBase unk/TskMsgMan unk/PigMain; do  # 13 files
         for c in ee-gcc2.96-rejsym ee-gcc2.96-rejall; do
           echo "== $f $c"; tools/.venv/bin/python tools/match.py $f --extra=-DNON_MATCHING --compiler $c
         done; done

   Look only at the live functions' rows (table above). Any row that reads
   MATCH, or has fewer differing words than with the default compiler,
   goes to step 6.
6. Per symbol, for those functions:

       tools/.venv/bin/python tools/la_force.py list unk/001693A4 func_00169F94 --nm
       tools/.venv/bin/python tools/la_force.py try  unk/001693A4 func_00169F94 --nm

7. Send back: the build/ok result, the 4 NM rows of step 3, heap_canary's
   three last lines, the step 5 rows for the live functions, and every
   step 6 output.

## Files touched

docker/eegcc296_heapfix.py (new), docker/Dockerfile, docker/ee-cc,
tools/configure.py, tools/match.py, tools/la_force_gdb.py (new),
tools/la_force.py (new), tools/heap_canary.py (new), tests/test_tools.py,
docs/EE_GCC_TECHNIQUES.md, notes/research/duet-2026-12/task24-header-fingerprint.md
(new). No src/, include/ or config/ file. No game data.
