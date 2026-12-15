# Shapes catalog: asm symptom → source change

For a function that is a few instructions off. Each entry starts from what
the diff shows (the game's asm against ours) and gives the C/C++ change
that closed that difference before, with the commits where it did.

- `docs/EE_GCC_TECHNIQUES.md` is the short list ordered by fix; this file
  is ordered by **symptom**, and adds counts, examples and the shapes that
  say the code is fine but a split, a declaration or the compiler is wrong
  (the `W-` entries).
- `tools/shapes.py` reads a `match.py --diff` (or two listings) and names
  the likely shapes, strongest first, with the evidence and the usual fix.
  Each heading below is one of its ids; `tests/test_tools.py` keeps the two
  in step.

```
tools/.venv/Scripts/python.exe tools/match.py unk/Eff0 --diff > d.txt
tools/.venv/Scripts/python.exe tools/shapes.py d.txt                 # every mismatching function
tools/.venv/Scripts/python.exe tools/shapes.py d.txt --func func_0012B870 -n 3
tools/.venv/Scripts/python.exe tools/shapes.py --game g.s --ours o.s  # two listings (rabbitizer, objdump, gcc -S)
```

`tools/shape_perm.py` (Triborg) tries the shapes for you: it compiles the changes
each shape's "Fix" names (in the function, on any callee's declaration in
the file or a header it includes), the ones the diff points at first, and
combines up to a few of them. See its docstring and
`notes/research/shape-perm-2026-12-15.md` for what it finds and misses.

A shape is a hypothesis for one compile, not a verdict. Work as
EE_GCC_TECHNIQUES says: one change per compile, and after four that do not
lower the edits count, change approach.

## How the counts were made

From every `Technique:` and `Blocker:` line in the history up to
`e2d222c7` (1206 entries; `tools/techniques.py` reads the same lines),
grouped by keywords into the shapes below. A line can count for several
shapes, and keyword groups are approximate: read the counts as an order of
size, not as measurements. "2.96" is every file built with ee-gcc 2.96 -Os;
"i3d" is `mw/i3d` (ee-gcc 3.2 -O2, plain C: about half of all Technique
lines, mostly twins and order). *T* = Technique (it closed the difference),
*B* = Blocker (it was still open when the attempt stopped).

| id | symptom (short) | T 2.96 | T i3d | B 2.96 | B i3d |
|---|---|---:|---:|---:|---:|
| [S-regs](#s-regs) | registers permuted | 55 (+88 "locals") | 48 (+34) | 51 (+27) | 23 (+5) |
| [S-inline](#s-inline) | call vs code | 62 | 10 | 5 | 1 |
| [S-switch](#s-switch) | jump table / case order | 56 | 5 | 15 | 1 |
| [S-float](#s-float) | float forms | 46 | 15 | 17 | 6 |
| [S-args](#s-args) | argument setup (prototype) | 41 | 33 | 12 | 4 |
| [S-loop](#s-loop) | loop form | 40 | 24 | 27 | 15 |
| [S-store-order](#s-store-order) | stores in another order | 34 | 40 | 10 | 9 |
| [S-width](#s-width) | masks, sign extension | 33 | 26 | 11 | 13 |
| [S-blocks](#s-blocks) | blocks, early return, cross-jump | 39 | 6 | 7 | 0 |
| [S-movn](#s-movn) | movn/movz vs branch | 28 | 1 | 11 | 1 |
| [S-signed](#s-signed) | slt/sltu, sra/srl | 25 | 23 | 11 | 0 |
| [S-compare](#s-compare) | xori/sltiu (a bool made) | 24 | 14 | 14 | 3 |
| [S-copy](#s-copy) | copy width | 20 | 15 | 7 | 4 |
| [S-frame](#s-frame) | frame, saved registers | 20 | 5 | 14 | 8 |
| [S-slot](#s-slot) | delay slot nop vs filled | 14 | 7 | 32 | 7 |
| [S-tailcall](#s-tailcall) | `j` vs `jal` + epilogue | 10 | 30 | 0 | 1 |
| [S-likely](#s-likely) | bnel/beql vs bne/beq | 16 (7 + 9 nothrow) | 1 | 34 | 4 |
| [S-addu-order](#s-addu-order) | addu operands swapped | 9 | 1 | 22 | 1 |
| [S-read-order](#s-read-order) | loads in another order | 7 | 9 | 7 | 5 |
| [S-hi16](#s-hi16) | lui/%hi materialised otherwise | 3 | 0 | 10 | 1 |
| [S-imm](#s-imm) | offsets/constants (layout) | 86 "typed access" | 94 | 20 | 0 |
| [S-ctor](#s-ctor) | constructors, operator new, delete | 17 | 0 | 3 | 0 |
| [S-dup-arm](#s-dup-arm) | a block repeated in each arm | 21 | 2 | 6 | 3 |
| [S-lib](#s-lib) | library call vs inline | 10 | 7 | 2 | 0 |
| [S-assert](#s-assert) | ror_assert line/string | 8 | 0 | 3 | 0 |
| [S-dead](#s-dead) | dead branch / empty arm kept | 6 | 0 | 3 | 0 |
| [S-twin](#s-twin) | same form as a matched sibling (method) | 30 | 125 | 0 | 0 |
| [S-pin](#s-pin) | `PS2_REG` register pin (method) | 32 | 11 | 1 | 0 |
| [W-call](#w-call) | call to another symbol | 20 | 0 | 3 | 0 |
| [W-nothrow](#w-nothrow), [W-size](#w-size), [W-foreign](#w-foreign) | split, size, compiler | 15 "split" + 17 ".rodata" | 2 | 13 | 3 |
| [W-rodata](#w-rodata) | `.rodata` content/alignment | 23 | 1 | 6 | 4 |

The first block of rows (to W-call) is the original count; the rows added
on 2026-12-14 (S-ctor to S-pin, W-rodata) and the "Harvest" paragraph under
each entry are a recount of the whole history to that date (405 Technique
lines of 2.96 files, 442 of i3d, 325 Blockers; `tools/techniques.py` reads
them) by narrower keywords, so the two do not add up.

What the table says beyond the order:

- **The hard ones are not the common ones.** Delay slots, branch-likely and
  `addu` order have more Blocker lines than Technique lines: they are what
  attempts stop on. Registers and loops are both common and often left
  open.
- **i3d differs.** Its Technique lines are mostly "same as the twin",
  operand and store order and tail calls (-O2 makes `j` freely); nothrow,
  movn and early return barely appear there. Do not carry 2.96 shapes into
  `mw/i3d` without checking.

## Using an entry

Each entry has: **Symptom** (what the diff shows, game left, ours right
unless said), **Fix** (the source change, most frequent first), **Why**
(what ee-gcc does, when known), **Examples** (function, commit). The asm in
the entries is ours: either written to show the pattern or the output of
`tests/shapes_probes.cpp`, compiled with the project's flags. No game code.

---

## Source shapes (the C/C++ is wrong)

### S-regs

Same instructions, registers permuted.

**Symptom.** Every instruction lines up but the register names differ:
`$v0`↔`$v1`, `$a1`↔`$a2`, `$s0`↔`$s1`, `$f20`↔`$f21`. Often a `move` or a
`daddu x, y, $zero` appears or vanishes with it.

**Fix.** Change live ranges and use counts, not declaration order
(reordering declarations alone did nothing in 813 functions; see
EE_GCC_TECHNIQUES "Registers").
- Reuse one local for two roles, or split one into two (`int r` across the
  whole function, func_0017820C f08c873a; one local assigned in both arms,
  func_001B64C4 56d98ecf).
- Add or drop a temporary; read a member again after a call instead of
  keeping it (GrgMain__vfunc_04 f20f1c6a).
- The callee's real return type (`void` frees `$v0`).
- Float registers: declare and first use the floats in the order the game
  allocates `$f20`, `$f21`, … (live__11MagLifeTest c9c5f543: `DogVector
  delta` declared before `float rot = 0.0f`).
- A local `bool` taken before a clamp changes which compare gets `$v0`
  (func_0012FEF8 935317ad).
- Last resort, visible in the source: `PS2_REG("$5")` on a local
  (include/target.h). Many matches use it (b297aff3, d2de69db, ce54e855);
  prefer a natural form when one exists.

**Why.** Local-alloc gives registers by priority, about
floor(log2 uses) × uses / live length (`tools/regalloc.py` prints it);
ties go by pseudo number, which follows first use in the RTL, not the
declaration.

**Examples.** func_0012FEF8 935317ad; func_00102DC0 9b954693 (named pointer
`&pos.x` keeps the address in a register); func_00150B24 b297aff3.

**Harvest (2026-12-14).** 93 Technique lines of 2.96 files (73 of i3d) name a
pin, a reused or split local, a temporary or a register; 67 Blocker lines.
More cases:
- **EffBloodSpray2__vfunc_08 (Eff0, fc1c387a)**, **EffBloodSpray1__vfunc_08
  (5a3e57df)**: one local reused for the sort's best index and the render's
  last mode, so ee-gcc keeps it in `$s4` / `$s5` on its own.
- **func_00151D4C (NorOutAttack, 2755ee60)**: `float *p2 = pos2` (a pointer
  local) gives the CSE the register reuse the game has.
- **EventTestTask__vfunc_04 (d1475433)**: two `MagSystem` locals `sys`/`sys2`
  instead of one; **init__22MagLifePCModeAtkWait2D (aad78a75)**: an `int *last`
  local before the call.
- **func_00124D7C (maglifebwn, b2253a3b)**: `int mode` declared before the
  `nodes[]` array.
Variants not listed above: a two-step base pointer (NorMain__vfunc_02
0694df74); `DogVector *ppc` for a vector reached through a pointer
(live__16MagLifePCModeHugR9MagLifePC 92c5c91e); a pointer to `pos` handed to
every user so the address stays in a register (func_00102DC0).
Pins that were later dropped once a natural form existed: fff6f64b
(BdsOutDead__vfunc_02), 9e79ff31 (func_00202380); see S-pin.

### S-inline

A call where the game has code, or code where the game calls.

**Symptom.** One side has a `jal` the other does not, and in its place a
short run of loads, compares or a bit test; or the same 3–6 instruction
sequence appears in several functions of a class family.

**Fix.** A `static inline` helper or accessor the family shares, written
once in the header: `NorAnimDone`, `DwfAnimDone`, `DwfWinClearFlags`
(func_00160E44 9c028bb2, DwfOutAtkFar__vfunc_03 f8dbae1a), `padTriggerU`
(MagLifePC__vfunc_16 1e9411ed), `setVec3`/`subVec3` (func_0013D8F8
4e0b2362), `wrapAngle` (func_001D27DC 9ef5b7e9). The reverse: a real call
where the draft inlined (`DogModel::isAlive()`, EffBreath1Space__vfunc_05
7c553d9c).

**Why.** -Os inlines small static inline functions; the inlined copy is
scheduled with its caller, so it also moves stores and registers around it.
A helper returning a ternary also sets branch probabilities (see S-likely).

**Harvest (2026-12-14).** 60 Technique lines of 2.96 files (19 of i3d) name an
inline helper or accessor; only 3 Blockers: this fix is cheap and usually
closes the function. The families that came back:
- `<Class>AnimDone` per state class: GrgAnimDone (GrgOutTest__vfunc_03
  bd38c5d1), NorAnimDone (func_00151F1C 326d9538, NorOutTest__vfunc_03
  bdd10cce), PigAnimDone (PigOutTest__vfunc_03 817d6785, which also stores
  `m_owner->m_unk2C`), HfmAnimDone (HfmOutBitten__vfunc_03 7818065f),
  GotAnimDone (GotOutTest__vfunc_03 fd7b2ac9).
- `getSnd` / `getGamSnd` slot accessors: func_0017F8FC fb06a141, func_001F9484
  3cf52969, func_001F9670 3ab1d5f1 (it also stops the `D_007812C0+0x18E00` from
  folding), func_00165498 d7c443ac, func_001F70C8 15c4d195, func_001F728C
  05230181.
- Scene and task accessors: `getTaskBase` (func_00204864 14a5681d),
  `getSctGroup` (func_00132430 2a726eeb), `isAliveModel` (func_0013262C
  d23a5d35), `GamMan::getSysTime` (func_00203F38 57183ec0),
  `MagLifeWindow::setSize` (func_00134944 026f867b), `setVRate`
  (func_002046D4 3a4cc2e3), `chkMotionEnd`/`chkMoveEnd` (MrtOutAtk__vfunc_03
  2c145862).
Variants: pass `self` to the state-check helpers that ignore it so the
argument setup matches (FshMain__vfunc_04 f3cb8d8d); an inline helper that
wraps `operator new` and an init call (func_001F59B4 550e39f4, see S-ctor).

### S-switch

Jump table against a compare tree, or cases in another order.

**Symptom.** `sltiu` + `sll` + `lw` from a table + `jr $reg` on one side
and a chain of `beq`/`bne` on the other; or both have tables but the case
bodies come in another order (labels shifted, delay slots differ).

**Fix.**
- About five distinct cases for a table; fewer give a tree. Write each case
  out (identical bodies are merged later), explicit `default:`.
- Case bodies in the game's address order, not numeric order
  (func_001D9044 12e91bc8: 1..0x18 then 0x1004 before 0x1000..; func_00188EC0
  e888f70c: case 4 before case 5; func_001F8FC0 8074a318: case 7 before 6).
- If/else-if instead of a switch, or the reverse
  (live__18MagLifeBwnModePathR10MagLifeBwn 0acbaffa).
- Keep duplicated case bodies separate (func_001C772C 140b4e00).

**Why.** Case labels are emitted in source order; the table only maps
values to them. The cost model for a table needs a range with enough
distinct targets.

**Wrong-split tell.** Every jump table of the game is 16-aligned. A file
with tables whose `.rodata` does not start at a multiple of 16 has a wrong
boundary in `config/splits.tsv` (configure.py `align_jump_tables` lists
them); an asm table landing 8 bytes early comes from that, not from the
switch.

**Harvest (2026-12-14).** 56 Technique lines of 2.96 files (5 of i3d) name a switch
or case order; 17 Blockers.
More cases:
- **func_00200D18 (TskEnemyMove, 26047cda)**: `case 0..5` written out for the
  jump table; **func_001637CC (emy_main, 8e42ddfd)** a 12-case switch over
  the `EmyOut3C` fields; **func_00163C74 (14efa06c)** early returns and an
  8-case table.
- **func_001311F4 (magscene, e2cf8823)**: the 5-case switch wrapped in
  `if (req->m_type >= 0)` with each of cases 1..3 written separately emits
  the table.
- **func_001D2724 (001D1BEC, a995cd26)**, **DwfOutStared__vfunc_02
  (0eecdec8)**: an `unsigned` switch operand gives the linear chain without
  `slti`.
- **func_00180078 (sndman, ff494fc6)**: `switch` on cases 0 and 1 only gives
  the `beql`/`bne` pair (also S-likely).
Variants: `switch (arg0 - 0xC8)` (func_0020DE34 534e755e); `switch (id >> 30)`
(func_00213D00 63921337); `switch (m_status)` repeated inside each outer case
instead of one nested switch (mcdman func_0018A50C 09d020f8, func_0018ADE0
36291f74); a `break` to one `return ret` in case 1 and default (func_001A8B7C
f61ec62e); `case 1` falling through into the next (func_0017F9AC 15f8ca35);
a switch instead of an if/else chain (func_001F92C8 e463a6e7). No-fix cases
are in "No known fix".

### S-float

Float forms differ.

**Symptom.** `neg.s` against `sub.s` from `mtc1 $zero`; an extra `mov.s`;
`swc1 $f0` against `sw $zero`; a constant loaded from `.rodata` against
`lui`+`mtc1`; `$f20`+ permuted (then it is also S-regs).

**Fix.**
- `-(a * b)` gives `neg.s`; `0.0f - a * b` gives `mtc1 $zero` + `sub.s`
  (probe `p_float`).
- `a = b = 0.0f` routes the zero through an FPU register (`swc1`);
  separate statements store `$zero` (`sw`).
- One expression instead of a temporary (`ABS_F(fshWrapAngle(yaw -
  rot[1]))`, FshOutCollision__vfunc_02 34aa0962: a single hoisted `mov.s`).
- The literal as the source had it: double `M_PI` constants
  (func_001D27DC 9ef5b7e9), `3.14159255f` (func_0016F80C 2381f9f7); the
  compiler truncates, it does not round (docs/DECOMPILING.md).
- Float parameters first in a prototype if `$f12` should get them
  (func_0013D240 015e7329: swapped `(float, int)` order).
- Separate double bounds per axis (func_001CFE78 e75adabe).

**Harvest (2026-12-14).** 48 Technique lines of 2.96 files (17 of i3d) name float
forms, literals or chained assignments; 15 Blockers.
More cases:
- **Chained zero stores** (`a = b = 0.0f`), seven times in 2.96:
  func_001406B8 0a60972a, EffFoot2Prim__vfunc_08 213c760f, func_00165074
  2fcbadc2, func_00135FA4 dc27f901, func_0012F298 7c51a7b9, func_00200988
  e3c20aee, EffBloodStay2__vfunc_08 bb7e7295.
- **Full-precision literals**: double pi and half-pi in EventTestTask
  (func_00217F10 cce2e518, func_002180E4 dce5e5bc, func_00217BEC ffaa82d9);
  `155.999985f` (func_001517E0 6f8a8e58); `0.39269906282424927f`
  (DwfOutAtkFar__vfunc_03 f8dbae1a).
- **func_00140D40 (magscenefocus, fcae6067)**: compute the lerp before the
  max check.
- **MagLifePCModeTurn__vfunc_03 (86e86586)**: a non-const float local stops
  `neg.s` being constant-folded.
- **func_00133658 (magscene, 8ccac5af)**: early returns on `fparg0 <= 0`
  give `c.le.s`/`bc1t` and one shared `-1.0f` epilogue.
Variants: a `unsigned int` cast over `m_vcount * 1000 / 25.0f` (func_002040AC
d97ba0ae); an `int` cast of a float division (func_0017F264 c94c3495); float
parameters declared first so `0.0f` hoists into a `beqz` slot (func_00132430
2a726eeb); a `<= 0.0f` fade clamp (render__13MagLifeWindow fe419379).

### S-args

Argument setup differs before a call.

**Symptom.** Around a `jal`, the `$a0`–`$a3` / `$f12`… moves come in
another order, one is missing, or a value is set up that the game never
passes. Often the prologue moves (`daddu $s0, $a1, $zero`) differ too.

**Fix.** The callee's real prototype: count, order, int vs float, return
type (func_00140D94 f7f88977: `(float start, float end, int frames)`;
func_001F96C0 9a316bda: real two-argument signatures; main ac21113d).
Then evaluate arguments in prototype order.

**Why.** Argument registers are set in parameter order after all argument
expressions are computed; a wrong prototype moves both.

**Harvest (2026-12-14).** 33 Technique lines of 2.96 files (24 of i3d) name a
prototype or an argument order; 22 Blockers.
More cases:
- **func_0020E40C (sequence, 72ab6430)**: `snprintf` was missing its first two
  arguments.
- **func_001A8B7C (mnusvld, f61ec62e)**: a six-argument `func_001A1C08`.
- **func_00151328 (NorMain, 26ea9a26)**, **func_001D1D5C (001D1BEC,
  32b4f325)**: the float argument first in the callee's prototype.
- **func_0020FF34 (0020ED9C, b33e79f0)**: called with four arguments
  `(0,0,0,0)`; **func_001AE040 (c4a9e976)**: a float argument for
  `func_0021C8C8`.
- **func_0016D3E4 (Eff0, 4238142a)**: typed prototypes and `b` before `a`.
Variants: the owner class as the first parameter (`EmyOut` signature,
func_00167E38 3bececb9); per-call guards `arg1 == 0xFFFF && arg0 == N`
(func_002041F8 475405a5); real callee signatures plus the typed global
(func_001F97C8 48e63f61).

### S-loop

Loop test at the top against the bottom, or another counter.

**Symptom.** A `bnez` on a counter counting down against an `slt` +
`bnez` latch counting up (probe `p_loop`); a jump to the test before the
first iteration on one side only; a base pointer stepped (`addiu $a0,
$a0, 4`) against an index multiplied each time.

```
game (for, natural)              ours (do/while, hand-made)
blez  $a1, done                  daddu $a3, $zero, $zero
daddu $v1, $zero, $zero          blez  $a1, done
lw    $v0, 0x0($a0)              daddu $a2, $zero, $zero
addiu $a0, $a0, 0x4              lw    $v1, 0x0($a0)
addiu $a1, $a1, -0x1             addiu $a0, $a0, 0x4
nop                              addiu $a2, $a2, 0x1
nop                              slt   $v0, $a2, $a1
bnez  $a1, loop                  nop
addu  $v1, $v1, $v0              bnez  $v0, loop
```

**Fix.** A natural `for (i = 0; i < n; i++)` and let the compiler make the
down-counter and the stepped pointer; `while` vs `do/while`; test `i ==
0x40` first and read the element inside the loop (func_001634D4 c4d7f1eb);
check the count before a do-while scan (func_001C98C0 31970fbf); index
directly in the loop for strength reduction (EffBreath1Space__vfunc_05
7c553d9c); post-increment inside the condition (func_0021838C c727130a).

**Why.** Loop optimisation reverses an up-count whose index is only used
for addressing; a do/while with its own counter is not recognised. The two
`nop`s are the EE short-loop padding of the assembler, the same on both
sides.

**Harvest (2026-12-14).** 94 Technique lines of 2.96 files (38 of i3d) name a loop
form; 50 Blockers: the commonest source shape left open next to S-regs.
More cases:
- **Natural down-counter**: func_001F723C ae619e71, func_00165404 9528e3e4
  and func_00165638 b0ca7f06 (a natural `for` over the 0x1C-byte slot array),
  func_0017FC90 05cdc958, func_001A08D4 a92338dd, func_0014159C 1a2c8e5f.
- **Count up, not down**: `for (int i = 0; i < 0x41; i++)` initialising
  `m_vabHandles` (func_0017F188 b89d23c2, func_0017F0D0 77291a6f).
- **Index directly instead of a cached pointer**: `m_unk437E0[i].m_sub` in
  func_00134698 5979b441, func_00134460 984c336a, func_00133EFC 626049eb;
  `m_unk29120[i]` func_0013262C d23a5d35; `arg0->m_unk50[idx]` in a do-while
  for strength reduction (EffBreath1Space__vfunc_05 7c553d9c).
- **Step a pointer**: `DogModel` pointer by `sizeof(MagSceneLayerEntry)`
  (func_0013AB30 676ca0a8); `*dst++` copy (func_001406B8 0a60972a); a
  pointer-stepped copy (EffBloodStay2__vfunc_08 bb7e7295).
Variants: a shared loop counter `i` for two loops (EffBloodSpray2__vfunc_05
ef78ac8d, func_0016B50C 40a8e724); a `goto` loop (func_0014186C 37243cd2);
a bottom-tested four-point loop with `ASM_NOTHROW` callees (func_001D480C
6c161a4d); post-decrement `i--` (func_001F7338 05e2b331).

### S-store-order

Stores or statements in another order.

**Symptom.** The same stores (same offsets) in another order; often the
constants that feed them are swapped too (`li $v0, 1` / `li $v1, 2`
against 2 / 1).

**Fix.** Write the statements in the game's order. Among stores ready at
the same time, the one that is the last use of its register goes first;
otherwise source order. Constructors: vtable first, then fields by
ascending offset. Examples: func_00133EFC 626049eb (m_unk0E, m_unk0C,
m_unk00, m_unk04), func_0017F0D0 77291a6f, func_0011F0B4 b6a45050,
func_001C0D70 ab34a185, func_00188EC0 e888f70c (store m_status first).

**Why.** sched1 orders by dependency and priority; untyped
`M2C_FIELD` accesses alias everything and pin the order, typed members let
it move them (the game was typed).

**Harvest (2026-12-14).** 102 Technique lines of 2.96 files (57 of i3d) name a store
or statement order; the biggest family, and also 114 Blockers (the open kind
is called `sched`). Recurring forms:
- **Swap the two stores**: m_unk04/m_unk00 (MagLifeBwnCtrlModeWait__vfunc_
  fa3ebb2d), m_unkD8/m_unkDC (func_001305EC eafed9ca), y0/y1 and x0/x1
  (func_00139920 719138e6), m_unk08/m_name (func_0013836C baa67577),
  next[1]/next[0] (func_00125704 89ead4f3).
- **Rotate the trailing stores**: func_0012D58C 4ce375c4, func_001FC89C
  98450069 (trailing zero stores), func_00203DD0 3a8b12e4 (`m_unk04/08/10`
  separately and `m_unk28` last).
- **Ascending offsets**: func_001417E4 e2b18aef, func_001AF024 53b8c9a0 (23EC/
  23F0 before 23E4/23E8), func_001AED5C 709ab818, func_00204014 72ca8468.
- **Vtable and member stores** in constructors: func_001F764C 32abfe82,
  func_001F7D54 d8f2f0d4; `FileReadReq` field order (func_001F81A8 0f09a105).
- **A counter increment after the field copies** (func_0013C930 8f5757a6).
Variant: an initialiser written as one chained store (S-float).

### S-width

Masks or sign extensions differ.

**Symptom.** `andi 0xFF`/`0xFFFF`, `sll 16; sra 16` or `sll 24; sra 24`
on one side only; `lb` vs `lbu`, `lh` vs `lhu`, `lw` vs `lbu`.

**Fix.** The type of the member, return or parameter: u8/s8/u16/s16, or
`int` where no mask shows. An `int` temporary before a store avoids a
16-bit mask (func_0016913C d2de69db); `mask & (1 << i)` with a signed shift
keeps shift-and-and (func_00176430 9684c07d); an inline accessor drops an
`andi 0xFFFF` (MagLifePC__vfunc_16 1e9411ed); `(unsigned char)(m = see)`
keeps the unmasked int in one register and the mask in another
(MrtMain__vfunc_04 fa0211d2).

Probe `p_width`: a `(unsigned char)` result also narrows the load (`lbu`
of the low byte) and adds `andi 0xFF` at the end.

**Harvest (2026-12-14).** 31 Technique lines of 2.96 files (27 of i3d) name a width
or signedness; 19 Blockers.
More cases:
- **MagLifeMenuBoard3D__vfunc_12 (6feaca3d)**: `pad->m_repeat` into an
  `unsigned int` local; **EventTestTask__vfunc_04 (d1475433)** `padRepeatU`;
  **func_001AE330 (67ac7d4e)** and **MagLifeTest__vfunc_16 (3335669b)**
  `padTriggerU`: the inline accessor drops an `andi 0xFFFF`.
- **func_001AABB4 (2583533d)**: widen the pad reads before the bit tests.
- **FshMain__vfunc_04 (f3cb8d8d)**: `m_unk259` as `unsigned char` (`lbu`).
- **func_0016621C (EmyOut, 3bef3069)**: `unsigned short` locals.
Variant: an `unsigned int` cast around an arithmetic expression
(func_002040AC d97ba0ae).

### S-blocks

A block missing, extra or laid out the other way (control flow).

**Symptom.** Branch counts differ, a branch has the opposite sense
(`beq` against `bne` with the blocks swapped), a `b` to a shared epilogue
on one side, an extra `jr $ra`, or a whole arm missing.

**Fix.**
- Early return instead of nesting the body in an `if` (the most common
  control-flow fix: init__17MagLifePCModeNullR9MagLifePC 80fe83fe,
  func_001D2ADC 644eae6f, func_001D2AAC 6201dbfe).
- Invert the test / swap the arms.
- A test taken into a local bool (`int ok = f() == b; if (!ok) ...`) lays
  the blocks out differently from `if (f() != b)` (probe `p_compare`:
  return-0 block first and the tail call last, against the reverse).
- `goto fail;` to one shared `return K;` (func_001BEDC0 cdee0bb6).
- The same tail written in both arms lets cross-jumping merge it, or
  separate labels stop it (func_00202900 3aa1d958, func_00193258 9b8a43fc,
  func_0013D5E4 ca1f7b85).
- A test re-done under the outer check to get the game's dead second branch
  (FshOutTest__vfunc_03 18447dd1).
- Clean `while (it != last)` and an else-if chain instead of
  goto/do-while/continue (func_001D2E2C 1fb4d7b4).

**Why.** Blocks are emitted in source order; jump optimisation and
cross-jumping merge identical tails afterwards.

**Harvest (2026-12-14).** 70 Technique lines of 2.96 files (5 of i3d) name an early
return, an inverted test or a shared exit; 7 Blockers: it is the shape that
closes best. More cases:
- **Early return replaces nesting or a temporary**: func_001FC9E8 9d061911
  (`m_buf == 0`, `fd < 0`), func_001FCB14 d1049957, func_001513EC 6fa5d2e5,
  func_001F974C bd1c1c57 (`ret` local dropped), func_001F76E0 949ec1f0,
  func_0016AE00 44badf3c (`dist <= near`), EffBloodSpray1__vfunc_05 0c309ff5
  (`alpha < 0x100`), func_0011B204 e513efd9.
- **Inverted test**: live__10MagLifeBwn fd07db97 (`m_unkCC4 > 0`),
  func_001CF2E8 95a22143 (`kind != 2`), func_002043DC e3e57dc2,
  MagLifeMenuPBook__vfunc_09 b776aa02 (the else-if around `ror_assert`).
- **Flipped ternary**: BdsOutDead__vfunc_02 fff6f64b, func_00200988 e3c20aee.
Variants: a nested range check (func_00165AA8 2e6d2b9c); a `while (it !=
last)` with an else-if chain (func_001D327C 0443a6a5, func_001D2FF0
f32f666b). The tail written in both arms (S-dup-arm).

### S-movn

movn/movz against a branch.

**Symptom.** A `slt`/`sltu` + `movn`/`movz` on one side, a `beqz`/`blez`
around a move on the other (probe `p_movn`).

```
game: r = a > 0 ? a : b          ours: if (a > 0) { r = a; ... }
daddu $v0, $a0, $zero            blez  $a0, 1f
slt   $a0, $zero, $v0            ...
...                              daddu $a1, $a0, $zero
jr    $ra                        jr    $ra
movz  $v0, $a1, $a0              daddu $v0, $a1, $zero
```

**Fix.** `x = c ? a : b` gives movn/movz; an `if` with a side effect in
the arm keeps the branch. A cast in the ternary keeps or stops it: `(short)`
avoided movz (func_00140390 f866920e), `(signed char)` gave it
(func_00155648 0b5b84ef). Pre-initialise then if/else-if for a double
movn (MagLifePC__vfunc_16 1e9411ed). An inverted ternary (func_00200988
e3c20aee), an `if` clamp (func_00162B68 1cda10aa).

**Probe note.** At -Os a plain `if (c) x = a; else x = b;`, an early
`return` and a clamp all gave movn/movz too: only a side effect in an arm
(a call or a store) kept the branch.

**Harvest (2026-12-14).** 26 Technique lines of 2.96 files (1 of i3d) name a
ternary, a clamp or a conditional move; 10 Blockers.
More cases:
- **MagLifeFader__vfunc_06 (maglifefadekey, e2cb7b79)**: `if (denom <= 0)
  denom = 1;` instead of the ternary.
- **func_00123F78 (maglifebwn, a99c97fb)**: a ternary return avoids writing
  back to an addressable stack local.
- **func_00166048 (EmyOut, d172ec26)**: a ternary `pcOid` and the bitwise OR
  of call comparisons.
- **func_0015122C (NorMain, 47aeec3c)**: `PS2_REG($2)` for the `sra` that
  should not be `srl` (a pin, see S-pin).
No known fix: `slt`+`movz` where the game has `beql`/`bltzl`
(MrtMain__vfunc_05, NorMain__vfunc_07): see the end of this file.

### S-signed

Signedness differs.

**Symptom.** `slt` vs `sltu`, `slti` vs `sltiu`, `sra` vs `srl`, `bltz`
vs `beqz`, `lh` vs `lhu` (then also S-width). One instruction different and
nothing else is typical (probe `p_signed`).

**Fix.** The signed or unsigned type of the value or of the bound. Two
separate signed guards (`if (a < 0) ...; if (a >= 0x30) ...`) stop the
compiler folding them into one unsigned `sltiu` range test (func_0017F584
7b9fe388). `(unsigned long long)` for a sign-extended 64-bit field
(MagLifeFadeKeyHole__vfunc_06 7dbd84f2).

**Harvest (2026-12-14).** 16 Technique lines of 2.96 files (20 of i3d) name
signedness; 9 Blockers. More cases:
- **func_00120A54 (maglifepcmode, 557a1600)**: `r < 5U` unsigned range
  check with an early return.
- **func_001D2724 (001D1BEC, a995cd26)**, **DwfOutStared__vfunc_02
  (0eecdec8)**: an unsigned switch operand.
- **func_0017F584 (sndman, 7b9fe388)**: two signed guards (already above).
- **MagLifeMenuBoard3D__vfunc_12 (6feaca3d)**: an `unsigned int` local for `m_repeat`.

### S-compare

Extra xori/sltiu/sltu/slt: a boolean made, not branched on.

**Symptom.** `xori x, y, K` + `sltiu x, x, 1` (a `==` turned into a value)
or `sltu x, $zero, y` (a `!= 0` value) before a branch on one side only.

**Fix.** Test `== 0` / `!= 0` directly (live__17MagLifePCModeItemR9MagLifePC
8d034c75: `== 0` avoids the xori); or the reverse: put the test in a local
bool or an inline predicate returning a ternary (func_0012FEF8 935317ad,
func_001FE160 5e5246b9); order the compares as the game does
(func_0017FD58 83a543da: `strcmp == 0` first).

**Harvest (2026-12-14).** 18 Technique lines of 2.96 files (11 of i3d) name a
boolean, a `== 0` or a predicate; 3 Blockers. More cases:
- **func_001FAA70 (TskDamage, 99cc4dfb)**: the encoded damage flags tested
  through an inline `ACHRstat` predicate; the first bit test materialises the
  boolean with `sltu`.
- **MnuPBook__vfunc_02 (004ee6fd)**: `(cur & 1) == 0` instead of `!(cur &
  1)`.
- **func_001AE6A0 (001A6830, e1dc5a80)**: a step local and a negated
  less-than bool.
- **func_001E43A4 (gamsnd, 4d443d94)**: value and result pinned for the
  boolean normalisation.

### S-copy

Copy width differs.

**Symptom.** `ld`/`sd` pairs (8 bytes) or `lq`/`sq` (16) against `lw`/`sw`
or `lwc1`/`swc1` per field; `ldl`/`ldr` (unaligned) against `ld`.

```
game: *d = *s  (aligned(8))      ours: field by field
ld   $v0, 0x0($a1)               lwc1 $f0, 0x0($a1)
sd   $v0, 0x0($a0)               swc1 $f0, 0x0($a0)
ld   $v0, 0x8($a1)               ... (4 pairs)
```

**Fix.** Assign the whole struct; give the type its alignment
(`ALIGNED(8)` on GamSndMessage, func_001F8FC0 8074a318; aligned HfmRect3,
func_00143FD0 2f4e7fde; EffVec4A8, updateZDepth__14EffBloodSpray2
ce54e855); `u_long128` only for 16-byte data (func_00102DC0 9b954693);
`memcpy` of the size where the game used unaligned copies.

**Why.** Block moves use the widest access the alignment allows; an
unknown alignment gives `ldl`/`ldr` pairs.

**Harvest (2026-12-14).** 20 Technique lines of 2.96 files (14 of i3d) name an
aligned or wide copy; 5 Blockers. More cases:
- **Whole-struct copies**: func_001406B8 0a60972a (`0x38`-byte
  `MagSceneFocusView`), func_00131B90 5fa2b03d (`MagShadowParam` copied twice),
  EffBreath1Space__vfunc_02 5a5aab5e (an `EffVec4` copy).
- **Alignment on the type**: `m_iconSys` aligned to 8 with `sceVu0FVECTOR[3]`
  (func_0018A17C 93ba33f1); an 8-aligned global (func_001FAC60 e88da192); a
  2-byte aligned texture buffer (func_00140B20 9cca3921); a 16-byte aligned
  `UtlVector` (func_00193258 9b8a43fc); an aligned vector local
  (func_001E4EBC 2d5a9eaa).
- **memcpy of a size** (func_0018A3F4 35418ced, 14 bytes), `GamTrgCopy16`
  packed (func_001DB31C 72984b18, func_001DB520 4a6ede21).

### S-frame

Frame size or saved registers differ.

**Symptom.** `addiu $sp, $sp, -N` with another N, one more or one less
`sd $sN` / `ld $sN`, locals at other stack offsets.

**Fix.** One local more or less alive across a call; hoist a variable to
function scope (func_001CC250 afe2c029); declaration order of stack objects
(func_0011F884 11412012: `DogVector move` before `float rot/turn`;
MagLifeFadeKeyHole__vfunc_06 7dbd84f2); a stack buffer against a global
(func_001419D8 126f4385: zero-initialised `char buf[0x80]`).

**Note.** The frame often follows from another shape (an inlined call, a
merged local): fix that first. shapes.py halves this score when a
structural shape is also present.

**Harvest (2026-12-14).** 18 Technique lines of 2.96 files (3 of i3d) name the stack
or frame; 22 Blockers (the commonest open kind after sched/regs; the "right
frame, wrong spilled value" cases are under "No known fix"). More cases:
- **func_001F6D8C (SeManager, c27820f4)**: a stack `BgIter` struct;
  **func_0020491C (b057cd65)**: a `sceGsDBuff` on the stack with the SDK
  headers.
- **func_0016E9F4 (Eff0, 4ac69c1f)**: a local `float p[3]` array.
- **func_00120DEC (maglifepcmode, a1515e03)**: inline float pointer helpers
  put `diff` on the stack.
- **func_00123F78 (a99c97fb)**: a ternary return avoids writing back to an
  addressable stack local.

### S-slot

Delay slot filled on one side, `nop` on the other.

**Symptom.** After a `jal`, `beqz`, `bnez` or `jr`, the game has a useful
instruction where we have `nop`, or the reverse; the instruction usually
appears one place earlier on the other side.

**Fix.**
- nothrow callees (`ASM_NOTHROW`): reorg fills a branch slot from the
  fall-through only when the call before it cannot throw (func_001B64C4
  56d98ecf, func_001D480C 6c161a4d, func_001D544C b5487605). See S-likely.
- Group the stores before a call so the last one fills the `jal` slot;
  load constants in register order (func_001A06E8 191e1eb8).
- Separate unpinned temporaries (func_001C3D38 a882eedb).
- An early-return range guard puts the move in the `beqz` slot with a single
  `jr` (func_001D2ADC 644eae6f).
- Case order inside a switch (func_001D9044 12e91bc8).

This is the shape with the most open Blockers (32 in 2.96): if four
attempts fail, record it and move on.

**Harvest (2026-12-14).** 22 Technique lines of 2.96 files (11 of i3d) name a
delay slot; 43 Blockers (it leads the open list). More cases:
- **func_00213C6C (0020ED9C, 189f811c)**: pass the typed begin and end
  iterators by value in each slot case, so the end iterator is built in `t2`
  in the call's delay slot.
- **func_001D2AAC (001D1BEC, 6201dbfe)**: early-return guard
  `idx >= 0x80` puts the move in the `beqz` slot.
- **func_001D2E2C (1fb4d7b4)**: a clean `while (it != last)` so the `beqz`
  slot fills with a load.
- **func_00132430 (magscene, 2a726eeb)**: floats first in the prototype so
  `0.0f` hoists into the `beqz` slot.
Measured on current open cases (end of this file): the shape named for the
Blockers that say "delay slot" is often S-regs or S-store-order; the slot
is the visible effect of the order.

### S-tailcall

Tail call (`j`) against `jal` + epilogue.

**Symptom.** The game ends with `ld $ra` … `j func` (the frame popped in
the slot); ours has `jal func` then the epilogue and `jr $ra`, or the
reverse (probe `p_tail`).

**Fix.** `return f(...)` with the callee's real non-void return type gives
`j`; a `void` function, a dropped result, or a label shared by a `goto`
keeps `jal` (init__17MagLifePCModeNullR9MagLifePC 80fe83fe). To stop a
tail call, return `int` instead of `void` (func_001B1BA0 a6ed6d74). A
deleting destructor's final `__builtin_delete` is a tail call
(MagLifeMenuSpecial2__vfunc_01 593396da). Three times as common in i3d,
where -O2 makes tail calls freely.

**Harvest (2026-12-14).** 13 Technique lines of 2.96 files (34 of i3d) name a tail
call; 19 Blockers. More cases:
- **Void return that keeps `jal`/gets `j`**: func_0015246C 7b61114a (`void`
  return on func_0016649C), func_001D25E4 428d192b, func_00217BEC ffaa82d9,
  MagLifeMenuSpecial__vfunc_01 c1829d64 (twin).
- **An explicit `return` after the last call**: live__19MagLifePCModeDamage
  ea57e334.
- **Tail-called allocation/free**: `__builtin_delete` (MagLifeMenuBoard3D__
  vfunc_01 2317a321, ScenePlay__vfunc_06 f956b1ca), `snprintf` (func_0020E3D8
  9d44c859).

### S-likely

Branch-likely (`bnel`/`beql`) against a plain branch.

**Symptom.** Everything matches except one branch: `bnel` against `bne`
(or `beql` against `beq`), and the slot instruction is the target's first
instruction on the likely side, the fall-through's (or `nop`) on the other.

**Fix, in the order to try.**
1. `ASM_NOTHROW` / `throw()` on the callees around the branch, on or off.
   In every recorded case the **nothrow** callee gave the **plain** branch:
   func_0012B870 4d062ef7 (game `bnez`, ours likely until
   func_0012B19C got `throw()`), func_001D544C b5487605, func_001B64C4
   56d98ecf, func_001D480C 6c161a4d; probe `p_likely` shows the same
   (callees declared `throw()` → `bne`, may-throw → `bnel`, nothing else
   changed). The effect depends on the surrounding code: in simpler probes
   the same switch changed nothing. (EE_GCC_TECHNIQUES says the opposite
   direction; try both.)
2. Invert the test or swap the arms (live__18MagLifeBwnModePathR10MagLifeBwn
   0acbaffa).
3. One shared `return K;` for two failure exits (func_001BEDC0 cdee0bb6).
4. A local bool, or an inline helper returning a ternary
   (func_001FE160 5e5246b9: sets branch probability 50%;
   func_00213450 3fbc842e: `bool isEmptyCtx`).
5. `if (x != 0) ... else ++pc` for a `beql` (func_00214C24 b33e79f0).

**Why.** With -fno-exceptions g++ 2.96 still treats a call to a function
it has not compiled as may-throw; it knows that a function compiled earlier
in the same file cannot throw (include/ror.h). How that reaches the branch
is not verified; the likely path is that the may-throw call changes the
block structure or the branch probabilities that reorg uses to choose
between filling the slot from the fall-through and annulling it.

If only `throw()` on a callee **in another file** fixes it, see W-nothrow.

**Harvest (2026-12-14).** 11 Technique lines of 2.96 files (1 of i3d) name `bnel`,
`beql` or nothrow, against 34 Blockers: the ratio that makes it a hard
shape. More cases:
- **MagLifeMenuBoard3D__vfunc_09 (ffbeaaf4)**, **EmyMain__vfunc_01
  (ea70cb7b)**: `ASM_NOTHROW` on the call before the branch
  (func_0012CF3C, `__builtin_delete`).
- **func_001A44FC (mnudlg, 5bff8b9e)**: `ASM_NOTHROW`, split status-bit
  clears and `padTriggerU`.
- **pad__18MagLifePCModeRopedR9MagLifePC (de7e23e2)**: exact if/else branch
  order for the stick thresholds.
- **func_001FA768 (TskDamage, fc067162)**: the raw flag mask for the branch
  hint.
Measured on current open cases: `bnel` where the game has `bnez` in a loop
latch (GamList loops) stays open (see "No known fix").

### S-addu-order

`addu`/`daddu` operands swapped (base vs index).

**Symptom.** `addu $a0, $a0, $a1` against `addu $a1, $a1, $a0`: the same
sum with the base and the index in the other order, and the register that
holds the result changes with it (probe `p_addu`).

**Fix.** Index a typed array or member instead of offset arithmetic, or
the reverse: `p->arr[i]` vs `*(int *)((char *)p + off + i * 4)`; a global
table with its real shape (`D_002F0410[][3]`, func_00155498 03fb5546;
`D_002EA340[][4]`, func_0011D1CC 9cd3a2ab); an array cast on a member
(func_0013D52C 3525674e); `angles.angle[index][0]` (EffBloodSpray1__vfunc_02
ca8a8a20). More in EE_GCC_TECHNIQUES "Addresses".

**Harvest (2026-12-14).** 32 Technique lines of 2.96 files (14 of i3d) name an
addu order or a typed array; 24 Blockers. More cases:
- **func_00164364 (emy_main, 1f36f4a5)**: `data[base + c]` flipped the
  operands; **func_0016D8E8 (Eff0, c7b392f2)**: an `EffMgr` pointer local.
- **func_0016AC84 (Eff0, 5ff85465)**: bind `unsigned char *tbl` inside the
  loop before the position and index `*((256 - i) + tbl)` after it.
- **func_00154E20 (GrgMain, f244be2a)**: the 3D array `D_002EFC98`.
- **func_0016CEBC (Eff0, b695bdd4)**: `scales.v[i]` array indexing.
- **func_00133454 (magscene, 49c2920f)**: `m_unk29890[3]` as a real array
  member so the index arithmetic is the game's.

### S-read-order

Loads or address computations in another order.

**Symptom.** The same loads at other places; a load before a store on one
side and after it on the other; an address recomputed against kept.

**Fix.** Read the fields in the order the asm loads them, even backwards
(func_0013E190 88f07669: m_z, m_y, m_x); read a value before a call
(func_00186DF4 d8701990); re-read a member after a store
(GrgMain__vfunc_04 f20f1c6a, NorMain__vfunc_04 3bc68f5a); read before the
store that the game reads before (func_001FA9C4 a8175549).

**Why.** Stock ee-gcc 2.96 does not move a load from a `%lo` global above
an earlier store (`tools/order_probe.py`), so the order of such reads is the
source's.

**Harvest (2026-12-14).** 19 Technique lines of 2.96 files (18 of i3d) name a read
or load order; 32 Blockers. More cases:
- **func_001AABB4 (001A6830, 2583533d)**: load the vsync rate before taking
  its destination address.
- **func_0011F4A8 (maglifepcmove, 6ff841f4)**: load the actor before
  initialising the motion vectors.
- **func_001E4120 (gamsnd, 0bc4e550)**: prepare both channel volumes before
  the fade duration; **func_001E4EBC (2d5a9eaa)** delay the channel pointer.
- **func_00154E20 (GrgMain, f244be2a)**: load order 0, 1, 2.

### S-hi16

`%hi`/`lui` address materialised another way.

**Symptom.** One `lui` + `addiu` and offsets from it against a `lui` per
access; a `lui` hoisted against repeated; the same `%hi` in another
register.

**Fix.** A named pointer local (`T *p = &D;`) or an inline accessor; the
global's real type (one struct rather than base + offset; probe `p_hi16`:
two fields of one struct share a `lui`+`addiu`, two globals take a `lui`
each); separate locals for an offset and an address (func_001F2BCC
bf797e44). The build repairs some `lui` pairings itself
(`tools/fix_hi16.py`): check that first.

**Header text tell.** func_00103510 changed its `lui` registers when only
a header that the file includes changed (utl/utlgame f110f7a1). ee-gcc 2.96
can change another function's code when unrelated declarations change: if
a function that matched stops matching after a header edit, compare the
preprocessed file, not the function.

**Harvest (2026-12-14).** 17 Technique lines of 2.96 files (2 of i3d) name a hoist,
an anchor or an offset local; 24 Blockers (the `D_006FBD80+0x2920` fold
stays open, see "No known fix"). A recurring fix that is not in the list
above: an **`int off = 0x12540` (or `0x18E00`) local** keeps the base and the
offset unfolded the way the game computed them: func_001D2494 ce769c22,
func_001D25E4 428d192b, func_00151F1C 326d9538, func_0015246C 7b61114a,
func_001D0C64 71d5088b (runtime `D_006E9840 + 0x12540`), func_001F5E48
528c1f8e (`int off = offsetof(MagSystem, m_scene)`). Also a named sound
storage offset (func_001C1B48 f7a84f59) and an inline accessor that stops
`D_007812C0+0x18E00` folding (func_001F9670 3ab1d5f1).

### S-imm

Only constants or field offsets differ.

**Symptom.** Same instructions and registers; an offset (`0x24($a0)` vs
`0x28($a0)`), a constant, or a frame offset differs. If every constant is
still present but at another place, it is S-store-order, not this.

**Fix.** The class layout or the literal: add the missing member or tail
(EffBreath2PrimArg's 0x38-byte tail, EffBreath2__vfunc_05 43cca1f9), the
exact float literal (`0.52359879f`, same commit), `sizeof(Element)` and
`offsetof` instead of numbers.

**Harvest (2026-12-14).** 73 Technique lines of 2.96 files (112 of i3d) name a typed
member, a layout or a struct; they are the "typed access" lines of the table
above. More cases:
- **func_00133454 (magscene, 49c2920f)**: `m_unk29890[3]` typed as a real
  `MagUnk29890` array member.
- **func_00201D58 (TskEnemyMove, 7a1d9111)**: `TskEnemyMoveWork` embedded at
  +0x2C for the 0x18 + 0x270 split.
- **func_001FC4F0 (naga_chunk, f7ae9b9c)**: an `int m_id[2]` array field
  avoids hoisting base+4.
Measured: a function whose own `.rodata` offsets differ shows S-imm too;
shapes.py now skips an immediate that sits on our unlinked `# .rodata+0x..`
offset (see "Measured on current near misses").

### S-ctor

Construction or destruction differs.

**Symptom.** A `jal` to a constructor (`__<len>Class`), a destructor
(`_$_<len>Class`) or `__builtin_delete` / `__nw` / `__builtin_new` on one
side only; the vtable pointer stored at another place in the function; the
epilogue's `ld $s1` / `ld $ra` order differs; a `jal` where the game has
inline field stores (an inline constructor), or the reverse. tools/shapes.py
names it when the calls that differ have such a name.

**Fix.**
- Write the real constructor (`TskSnd::TskSnd`, func_001F8FC0 8074a318: it
  fixed the epilogue order), with the base constructor and the array
  constructor of its members (`MagLifePC::MagLifePC()`, func_0011BF0C
  0dbb3c3f; `clear()` constructor for `DogVector`s, func_001308BC b449abfd).
- `placement new` for the sub-objects (func_0012D398 f55eb5e7, which also
  clears `m_hide` before the base fields; `placement new FCHRstat` with
  `throw()` and a `virtual ~FCHRstat()`, func_001CC044 c6e9e75e); an
  inline ctor and virtual dtor (func_001CC560 791a8c4d).
- `::operator new(0xC0)` through a small inline wrapper (`init_mtn1`,
  func_001F59B4 550e39f4; `init_mtn2`, func_001F5BDC c603576d: keeps `$v0`
  in `$a0`); an inline new-wrapper that evaluates the left-hand array index
  before the call (func_001F7F68 601c57d7).
- Deleting destructor: `virtual ~T()` for the `delete` (ScenePlay__vfunc_05
  dabea060), the final `__builtin_delete` as a tail call (a `void` return,
  MagLifeMenuSpecial2__vfunc_01 593396da, ScenePlay__vfunc_06 f956b1ca,
  MagLifeMenuBoard3D__vfunc_01 2317a321 via its twin) or
  `ASM_NOTHROW` on it (EmyMain__vfunc_01 ea70cb7b).
- Member destructors in order (`~MnuRpk` with `~FntCanvas`/`~SprTexture`,
  func_0018BC18 2040a86c).

**Counts.** 17 Technique lines of 2.96 files, none in i3d (plain C); 3
Blockers.

### S-dup-arm

A block the game repeats in each arm, ours has it once (or the reverse).

**Symptom.** The game is a few instructions longer and the same short run
(a store group, a call and its argument setup) appears twice where ours has
it once after a join; or the game's branch targets a block that reloads a
value that ours keeps in a register. tools/shapes.py names it when a run of
three instructions with a store or call is repeated in the game and not in
ours and the game is up to 12 instructions longer.

**Fix.**
- Write the statement in each arm: `m_err = 7` duplicated in the retry `else`
  arm so the branch target reloads the block (eight mcdman functions: func_0018894C
  cd8eccc8, func_00189068 91209961, func_00189B7C 1ea569b6, func_001892B0
  9f603016, func_00188CD4 a0cff74a, func_001885D4 5cca2b41, func_001883C0
  d444a3da, func_001881C0 7d93f527).
- Duplicate a call tail in both arms so GCSE hoists a shared load
  (func_00193258 9b8a43fc: a 4-call draw tail; func_0017F8FC fb06a141: the
  `func_001E4908` call).
- A body per case instead of a shared one: the typed iterators built in each
  slot case (func_00213C6C 189f811c), the duplicated switch bodies
  (func_001C772C 140b4e00), cases 1..3 written individually (func_001311F4
  e2cf8823), per-call guards (func_002041F8 475405a5), per-case calls
  (func_00203A28 9e04b266), `switch (m_status)` in each case (func_0018ADE0
  36291f74).
- The reverse (ours has two copies, the game one): shared labels stop the
  merge from being undone (func_00202900 3aa1d958, func_0013D5E4 ca1f7b85)
  and a single shared `return K` (S-blocks).

**Counts.** 21 Technique lines of 2.96 files (2 in i3d), 6 + 3 Blockers.

### S-lib

A library function called where ours inlines it, or the reverse.

**Symptom.** A `jal strlen` / `memcpy` / `strcmp` / `snprintf` / `tolower`
on one side; a byte loop (`lbu`/`sb`) or a block of `lw`/`sw` on the other;
an `snprintf` with fewer arguments loaded. tools/shapes.py names it from the
callee names when they come from `symbols/symbol_addrs.txt`.

**Fix.**
- Include the SDK or libc header so the compiler sees the real prototype or
  builtin: `sdk/string.h` for `strlen` (func_001F6D20 966e7ded), `ctype.h`
  with `_U`, `isupper`, `tolower` added (func_00218338 0cb42da7: the loop
  `while (*src != '\0') { *dst = tolower(*src); src++; dst++; }`),
  SDK headers for the stack `sceGsDBuff` (func_0020491C b057cd65).
- A constant size for `memcpy` (func_0018A3F4 35418ced, 14 bytes; func_001DB520
  4a6ede21 case 0x43) so it expands to loads and stores.
- Every argument of `snprintf` (func_0020E40C 72ab6430), and a tail-called
  `snprintf` with a dead `else` for the `.rodata` strings (func_0020E3D8
  9d44c859).
- Order the compares: `strcmp == 0` first and `strlen < 0x40` first
  (func_0017FD58 83a543da); `strlen` + `strncmp` in a natural `for`
  (func_0014159C 1a2c8e5f).

**Counts.** 10 Technique lines of 2.96 files, 7 of i3d; 2 Blockers.

### S-assert

An `ror_assert` call differs: line, string or presence.

**Symptom.** `jal ror_assert` (0x00215A30) with `addiu $a1, $zero, N` in the
slot: N differs; or a `jal ror_assert` on one side only (the assert sits in
an inline helper, or was dropped by a branch); the three `lui`/`addiu`
pairs before it point at strings ours does not have (match.py prints
`reloc at ...: ror_assert`).

**Fix.** The assert's original file, line and expression, with `#line` and
the `ASSERT` macro (CLAUDE.md). Variants: a shared "bad type" assert in a
`switch` default (init__19MagLifePCModeDamageR9MagLifePC 10ad1591); an assert
inside an inline helper (`getSize`, func_0013910C bc49419a; the helper's
own `#line`, func_00138BC4 ea77e010; func_0013A464 85abe0fa); a ternary
assert (func_0013B580 11d594cc); an else-if inverted around the call
(MagLifeMenuPBook__vfunc_09 b776aa02); `ror_assert` after `DogVector move/abs`
(func_00120668 bfaa17dd); the string table kept when the file is split
(func_001FD9BC e75402bc). The strings go to `.rodata` in first-use order
(W-rodata).

**Counts.** 8 Technique lines of 2.96 files; 3 Blockers.

### S-dead

A branch over only its delay slot: dead code the game kept.

**Symptom.** A `beqz`/`bnez` whose target is the second instruction after it
(it skips only its own delay slot), a loop with an empty body, an empty
`case`, a `.rodata` string never used. tools/shapes.py counts the branches
that jump over only their slot on each side.

**Fix.** Keep the dead construct the game had: re-test a value under the
outer check (`ries = animDone != 0;` tested again, FshOutTest__vfunc_03
18447dd1, the NorOutWalk__vfunc_03 trick); an empty `switch` case
(func_002043DC e3e57dc2); a stray-semicolon loop `while (it != end) ++it;`
(func_00213450 3fbc842e); a dead `else` that emits `.rodata` strings
(func_0020E3D8 9d44c859).

**Counts.** 6 Technique lines of 2.96 files; 3 Blockers.

### S-twin

The function has the shape of an already matched sibling.

**Symptom.** No asm symptom of its own: the function is one of a family
written by copy (the `Dwf*`/`Nor*`/`Hfm*`/`Grg*`/`Bds*`/`Bdl*` state
classes, the `mw/i3d` list and fixup functions, the menu `MagLifeMenu*`
vfuncs) and its asm has the same skeleton as a matched one.

**Fix.** Start from the matched twin (`tools/twins.py`, which `work.py` uses
for its first draft) and change only what the game's asm shows: same locals,
same helpers, same types. Cases: BdsMain func_00149D18 adef8ee9 (twin of
BdlMain func_0014B3BC), BdsOutWalk__vfunc_03 197aa84d, GotOutTest__vfunc_03
fd7b2ac9 (adapted from PigOutTest__vfunc_03), EffBg1__vfunc_05 58854564
(twin EffGeneric1__vfunc_05), func_0016A6B4 cdcfb25c (same form as
func_0016A7AC), func_0013CA10 26f9e1b5 (from func_0013C930), func_001D56F4
ebb0bd5d (from func_001D5A0C), func_001D35AC 0419c5db, func_00150B24
b297aff3 (HfmMain twin with pinned constants), FshOutTest__vfunc_03 18447dd1
(the NorOutWalk trick). In `mw/i3d` the same: first draft with an aligned
matrix and two row scales (func_0021E520 126ae6b5), twin using list 4
(func_0022CDF0 7ae87533), item fixup twin (func_0022D458 1c6da757), fixup
twin (func_0022E1E0 fcc50dec), predicate twin (func_0022E5A8 45d60e70).

**Counts.** 30 Technique lines of 2.96 files and 125 of i3d: the biggest
single family (152 "first draft / twin" in tools/techniques.py). It is a
method, not a shape the tool can detect.

### S-pin

Natural forms exhausted: one register left in the wrong place.

**Symptom.** Same as S-regs, after the usual changes of live ranges did not
move it; often a single register (`$a1` where the game has `$v1`, `$s1` held
across a call).

**Fix.** `PS2_REG("$N")` on a local (include/target.h), counted as a full
match under the owner's policy. Cases: func_00150B24 b297aff3 (constants and
arg1 in `$s4`), func_0016913C d2de69db (`m_mot[12] = 9`), updateZDepth__14
EffBloodSpray2 ce54e855 (position pointer), func_001F6F4C 9c92f0ca
(`PS2_REG($9)` for a constant one), func_0015122C 47aeec3c (`$2` so `sra`,
not `srl`), func_0014186C 37243cd2 (`$5` on `off`), func_00141634 a80caffe,
func_00140990 83a0e790 (`arg8` pinned as 64-bit `r8`), HfmOutCounter__vfunc_03
2f45c1cc (`$6` for `pcOid`), func_0011F4A8 6ff841f4 (the player pointer in
`$s1`). Take the pin off again when a natural form is found: BdsOutDead__
vfunc_02 fff6f64b, func_00202380 9e79ff31.

**Counts.** 32 Technique lines of 2.96 files and 11 of i3d; 1 Blocker.
Try S-regs first: a pin that a local split would have made
unnecessary hides the real source shape.

---

## Shapes that say the code is not the problem

When these fire, check the split, the declarations and the compiler before
changing the function.

### W-call

A call goes to another function.

**Symptom.** Everything lines up except a `jal` target (or a `j`).

**Fix.** A wrong name or declaration, not wrong code:
`symbols/symbol_addrs.txt` and `config/symbol_addrs_manual.txt` give the
real symbol (main ac21113d: `func_0025D770` is `ChangeThreadPriority`; it
was also blocked while `__main` was unnamed). An `asm()` alias to the
wrong name, or two spellings of one function, give the same symptom.

**Harvest (2026-12-14).** 3 Technique lines of 2.96 files name a callee's
real signature or symbol (the Blocker side has 2). More cases:
- **func_001F97C8 (TskSnd, 48e63f61)**: `GamTaskMan D_007A3D80` and the real
  callee signatures.
- **func_001F96C0 (9a316bda)**: real two-argument signatures.
**Detector note (2026-12-14).** The game's call may be shown as a raw address
(`0x00237F90`) and ours as the symbol at that address (`rxSndSetOutputMode`):
that is the same callee. shapes.py now resolves names through
`symbols/symbol_addrs.txt` and `config/symbol_addrs_manual.txt` before
comparing, so W-call only fires for two different functions.

### W-nothrow

Only a branch-likely or a delay slot differs, and the callee near it is in
another file.

**Symptom.** S-likely or S-slot is the only difference, and the fix that
works is `throw()` on a callee that lives in another file.

**Meaning.** g++ only knows "cannot throw" for a function compiled earlier
in the same file. If a callee from another file needs it, that callee
probably belongs to this file: the cut in `config/splits.tsv` is likely
wrong (func_0012B870 4d062ef7: the `likely` cut at 0x12B870 between
mag/maglifebwnctrl and mag/maglifepcbtl; the declaration carries a comment
saying so). Record it in the commit; moving the cut is a separate change.

**Harvest (2026-12-14).** More split evidence from the history: a TU split kept
`getNodeIndexByName` assert strings with `getActor` (func_001FD9BC e75402bc)
and a new `TskMovePhysic` constructor needed one (func_001FE87C a3f9d87d); a
`.align 3` after the function's strings (func_00131A28 443cc9e3, func_001850FC
31e55f35) is W-rodata.

### W-size

Same code, different size at the end.

**Symptom.** Every instruction matches but the function is longer or
shorter: padding, a neighbour's first instructions, or data after the
literals.

**Fix.** The boundary in `config/splits.tsv` or the symbol's size. A
function that matches while its object's `.rodata` comes out short has data
after its literals in its own asm piece: give it a label of its own
(func_00139308 1c8c6356).

**Harvest (2026-12-14).** See W-rodata for the data cases (`.align 3` after the
function's strings, pieces split off into their own `INCLUDE_RODATA`: 31e55f35,
443cc9e3, 4b81a24c, 1c8c6356). A `-0x10`-byte difference at the end of a
function with all its instructions in order (func_00214BCC, size 0x48 against
0x58) is the compiler folding chained `daddu` copies, not a boundary.

### W-foreign

Instructions ee-gcc 2.96 -Os does not emit here.

**Symptom.** MMI (`pmfhi`, `mult1`, `plzcw`…), VU0 macro (`lqc2`, `vmulx`,
`vcallms`), `sync.p`; or `$t7`/`$t6` allocated first.

**Meaning.** Hand-written asm or another compiler. `config/impossible.tsv`
(`tools/impossible.py`) lists the functions that cannot come from C;
`mw/i3d` is ee-gcc 3.2 -O2 and allocates `$t7`/`$t6` first
(`tools/configure.py` FILE_TOOLCHAIN). If a 2.96 file's function shows the
3.2 pattern, the split may have put an i3d function in the wrong file.

### W-rodata

The function matches but its `.rodata` (literals, strings, tables) does not.

**Symptom.** Every instruction equal; the object's `.rodata` is shorter or
longer, a literal sits at another offset, an asm jump table is 8 bytes early,
match.py says `(not checked: .rodata has another size)`.

**Fix.** The data side, not the function:
- A function that matches while its `.rodata` comes out short: data after
  its literals inside its own asm piece gets a label (func_00139308
  1c8c6356).
- `.align 3` on the 8-byte data after the function's strings (func_001850FC
  31e55f35, func_00131A28 443cc9e3), or `tools/rodata_align_fix.py <file>
  <func>` (EE_GCC_TECHNIQUES "Data (.rodata)").
- Literals in first-use order and shared through the header instead of an
  `INCLUDE_RODATA` (func_001D27DC 9ef5b7e9: exact double M_PI constants
  removed eight `INCLUDE_RODATA`; func_00165AA8 2e6d2b9c; func_00173948
  8e291b58 aligned rodata); a local `const` table instead of its
  `INCLUDE_RODATA` (func_0020DEA8 58869970; dead one dropped, func_00124D7C
  b2253a3b).
- Strings of later inline methods split into their own `INCLUDE_RODATA`
  piece (func_00135F44 4b81a24c).

**Counts.** 23 Technique lines of 2.96 files mention rodata, an alignment,
a literal or a string; 6 + 4 Blockers (the Blocker kind `align`: five
`mw/i3d` functions wait only on this, see `tools/techniques.py`).

---

## Wrong split or wrong declaration: the tells in one place

| tell | likely cause | example |
|---|---|---|
| only `throw()` on another file's callee fixes a branch | the cut between the files | 0x12B870, 4d062ef7 |
| a header change alters a function nobody touched | text/declarations, not code | f110f7a1 |
| a call target differs and nothing else | the symbol's name or alias | main, ac21113d |
| registers, prologue and call order all off at once | the prototype (S-args) | 9a316bda, f7f88977 |
| `.rodata` short with code matching | data after literals unlabelled | 1c8c6356 |
| an asm jump table 8 bytes early | the file's `.rodata` start not 16-aligned | configure.py `align_jump_tables` |
| MMI/VU0, `$t7` first | asm or ee-gcc 3.2 | config/impossible.tsv |
| a raw address on one side, its name on the other | the same function: not a split problem | rxSndSetOutputMode, 0x00237F90 |
| all code equal, `.rodata` another size | data after literals, order or `.align` (W-rodata) | 1c8c6356, 31e55f35 |

## No known fix

Cases where every recorded attempt stopped (open Blockers; stop early, as
EE_GCC_TECHNIQUES says, and record the commit). The current ones, with the
functions that show them in the 2026-12-14 measurement:

- **`bnel` where the game has `bnez` (or the reverse) in loop latches.**
  Open for the `GamList` iterator loops (func_001CA0DC), the `Mnu*` cursor
  switches (func_0019AFB0) and the `Pig*`/`Got*` state checks (func_00158F2C,
  func_0015B8B8): the slot gets the hoisted `lui` of the next block. The
  only fixes ever recorded are in S-likely; none worked for these.
- **Hoisting `%hi(D)` into `$sN` or `$fp`, or not** (the
  `D_006FBD80+0x2920` fold into `D_006FE6A0`: func_00169F94, func_0016A1DC,
  func_00169810). ee-gcc folds the constant offset into the symbol where the
  game kept the base in a register.
- **`slt` + `movz` where the game has `beql`/`bltzl`** (MrtMain__vfunc_05,
  NorMain__vfunc_07): S-movn has no direction that produces the branch.
- **Right frame size, wrong spilled value** (func_001D6078: `arg1` stays in
  `$s4` and spills the vfchr end instead of spilling start to `0xB0($sp)`).
- **Stack temporaries in the `GamList` iterator path** (func_001C8A28,
  func_001CBA0C).
- **Redundant copies in delay slots** (`daddu x, y, $zero` in a `beqz` slot,
  or four chained `daddu` copies of `&D[arg0]` without folding the offset:
  func_0017FA90, func_0017FAC4, func_00180230, func_00214BCC): the compiler
  removes the copy where the game kept it.
- **Quadword load before the destination address** (func_001CB520,
  func_001CB57C) and **`sched2` interleaving paired `ld`/`sd` copies**
  (func_00141184): no source order moved them.
- **VU0 transposes** stay `INCLUDE_ASM` by policy.

## Not fixes

As EE_GCC_TECHNIQUES "Not allowed as a fix": inline asm with instructions,
`.word`, `volatile` added only to pin an access, raw address casts where
the game used a symbol. A shape tool naming S-regs is never a reason for
any of these.

---

## Adding entries (template)

Claude Code and the workers see many more near misses than the history
above. Add a case under the shape it belongs to, in this form, one bullet
per case:

```
- **<function> (<file>, <commit or "open">)**: <symptom in one line, game vs ours>
  → <the source change, in one line>. <optional: why, or what did not work>
```

Example:

```
- **func_0012B870 (mag/maglifepcbtl, 4d062ef7)**: `bnez` in the game, `bnel` ours, after
  the call to func_0012B300 → `throw()` on func_0012B19C. Also a tell for the 0x12B870 cut.
```

Rules:

- Describe the asm in words or with your own minimal example; do not paste
  the game's instructions.
- One case shows one shape. If a fix needed two changes, list it under
  both with the same commit.
- A new shape gets a new `### S-name` (or `W-`) heading here **and** an
  entry in `SHAPES` in tools/shapes.py with its one-line fix;
  `tests/test_tools.py` fails until both exist. Put the detection rule in
  `analyse()` and a synthetic case in tests/test_tools.py.
- If shapes.py named the wrong shape for a case, add the case to the tests
  with the right answer (a short hand-written listing, no game code), and
  fix the rule.
- Keep the counts table as it is unless you recount (`tools/techniques.py`
  groups the same lines by fix family).

## How well shapes.py does (2026-12-14)

- **Probes** (`tests/shapes_probes.py`, 17 pairs of our own C, compiled with
  ee-gcc 2.96 -Os): the probe's shape is named first in 16, third in one
  (`p_compare`, a local bool: it shows as a layout and register change).
  The rules were tuned on these probes, so this is a check, not a measure.
- **History** (162 function pairs rebuilt from the commit before and after
  a MATCH, both compiled here; labels from the Technique line's keywords):
  of 65 labelled, the labelled shape is first in 55 %, in the top 3 in
  78 %, in the top 5 in 82 %. A fixed guess of S-regs, S-read-order,
  S-store-order already gets 78 % in its top 3, because those labels are
  broad. For the specific shapes (switch, nothrow, likely, delay slot,
  early return, addu order) it finds about half to all; it cannot see
  `.rodata` problems or a wrong split from the function's code alone.
- **The game's own asm** was tested on 2026-12-14: see "Measured on
  current near misses" below. Add the cases it gets wrong to the tests.

## Measured on current near misses (2026-12-14)

The first test of tools/shapes.py on the game's own asm. 47 functions with a
`#ifdef NON_MATCHING` copy and a `Blocker: <kind>:` line in their latest
commit were run with `work.py <file> <func> --full` (outside `mw/`, spread
over the Blocker kinds and 27 files; `work.py` does not touch `src/`)
and the output given to `tools/shapes.py`. Eight did not compile in the
scratch file (a member the draft lacks: func_001D5EC4, func_00180230,
EffBg1__vfunc_02, func_0016E438, func_0010376C, func_00103A90, func_001D6078,
func_00126928) and are not in the table: **39 measured**.

Two ways to say "agree":

- **kind**: the Blocker kind maps to a set of shapes (`bnel`: S-likely,
  S-slot, W-nothrow, S-blocks, S-movn, S-compare; `sched`: S-store-order,
  S-read-order, S-slot, S-hi16, S-addu-order, S-float; `regs`: S-regs; `hi16`:
  S-hi16, S-slot; `size`: S-inline, S-blocks, S-loop, S-frame, W-size, S-slot,
  S-copy). The one `other` case counts for any shape and is left out.
- **text**: whether the shape the Blocker's own words describe is first (or
  in the top 3), judged by hand.

| | top-1 | top-3 |
|---|---:|---:|
| kind (38 functions) | 26 (68 %) | 34 (89 %) |
| text (39 functions) | 22 (56 %) | 34 (87 %) |

What the measurement found:

- **`bnel` (14 cases) is the surest**: the kind's shape first in 12, and
  S-likely in the top 3 in 13 (once the likely count is used). **`sched`
  (9)**: 7 first, 8 in the top 3, but the kind's set is wide (store and read
  order, slot, hi16, addu order, float). **`regs` (10)**: S-regs in the top 3
  in 9 but first in only 5: when the schedule also differs, registers
  permuted show as S-read-order, S-float or S-frame first. **`size` (3) and
  `hi16` (2)** are the weak kinds (1 of 3 and 1 of 2 first): a missing
  copy or a different frame has no shape of its own for chained copies.
- **Noise grows with the edit count.** Above about 40 edits (an object whose
  string literals or frame differ everywhere) the list is S-imm, S-frame,
  S-regs in some order. Fix the layout first (S-assert and W-rodata make
  these long) and re-run.
- **Fixed by this measurement** (cases in tests/test_tools.py): W-call
  fired when the game side showed `0x00237F90` and ours its symbol
  `rxSndSetOutputMode`; an immediate on our unlinked `# .rodata+0x4E8`
  scored S-imm 24 on a function that only had other string addresses (it
  hid every other shape); a likely branch plus a hoisted `lui` shifted the
  listing so S-likely was not found (the count of branch-likely now counts);
  a branch-likely over one instruction is a conditional instruction, not
  S-dead.
- **Still wrong:** argument evaluation order (func_00133D10) is named
  S-read-order, not S-args; a stack object's order (EffWater1__vfunc_02)
  only produces S-imm; the boolean-materialisation `bc1tl`/`bc1fl` form
  (FshOutWalk__vfunc_03) is not found; an inlined call (func_001A3568) is
  not found when the call count is equal.

| function (file) | blocker kind | shapes top-3 | agree kind (1/3) | agree text (1/3) | note |
|---|---|---|---|---|---|
| func_001C3A48 (game/gamman) | bnel | S-likely S-width S-regs | Y/Y | n/Y | text: asserts and s1/s2 swap; the likely count is the only branch fact |
| func_001C6C38 (game/gamman) | bnel | S-likely W-nothrow | Y/Y | Y/Y |  |
| func_001C7A4C (game/gamman) | sched | S-hi16 S-regs S-args | Y/Y | Y/Y |  |
| func_001C9C1C (game/gamman) | regs | S-regs | Y/Y | Y/Y |  |
| func_001CA0DC (game/gamman) | bnel | S-loop S-hi16 S-likely | n/Y | n/Y | a loop latch; S-loop is a fair first name |
| func_001CB520 (game/gamman) | sched | S-read-order S-addu-order | Y/Y | Y/Y |  |
| func_001D81F0 (game/gamstat) | sched | S-regs S-width S-args | n/n | Y/Y | text names addu order; not in top 3 |
| func_001D9908 (game/gamtrg) | sched | S-store-order S-regs | Y/Y | Y/Y |  |
| func_0012AB20 (mag/maglifebwnctrl) | regs | S-frame S-regs S-imm | n/Y | n/Y | compile-noise: 171/181 differ, frame and `$fp` differ |
| func_00130A2C (mag/maglifetest) | regs | S-regs | Y/Y | Y/Y |  |
| func_00130258 (mag/maglifewindow) | bnel | S-likely S-loop S-read-order | Y/Y | Y/Y |  |
| func_0013C664 (mag/magscenecamera) | sched | S-float S-regs S-read-order | Y/Y | Y/Y |  |
| func_0013B2AC (mag/magscenerender) | bnel | S-blocks S-compare S-likely | Y/Y | n/Y | the compare (S-compare) is second |
| func_0017FA90 (snd/sndman) | size | S-regs S-read-order S-args | n/n | Y/Y | redundant `daddu` is named as an extra register copy |
| func_00180108 (snd/sndman) | regs | S-regs S-read-order | Y/Y | Y/Y |  |
| func_00169810 (unk/001693A4) | regs | S-regs | Y/Y | Y/Y |  |
| func_00169F94 (unk/001693A4) | hi16 | S-frame S-regs S-hi16 | n/Y | n/Y | `%hi` fold named third; frame/regs noise |
| func_002107AC (unk/0020ED9C) | sched | S-likely S-blocks S-hi16 | n/Y | n/n | real likely-vs-plain difference found; the Blocker text only says CSE |
| func_00214BCC (unk/0020ED9C) | size | S-regs S-addu-order S-store-order | n/n | n/n | chained `daddu` copies: no shape for it (S-hi16 would be closest) |
| func_0014BAF8 (unk/BdlMain) | regs | S-read-order S-regs | n/Y | Y/Y |  |
| DwfOutDead__vfunc_02 (unk/DwfOutFort) | bnel | S-blocks S-likely S-dup-arm | Y/Y | n/Y | S-likely second |
| EffSteam1__vfunc_05 (unk/EffWater1) | regs | S-float S-regs S-read-order | n/Y | Y/Y |  |
| func_00165D7C (unk/EmyOut) | bnel | S-blocks S-likely S-compare | Y/Y | n/Y | blezl vs slt: S-likely second |
| func_001562AC (unk/FshMain) | bnel | S-addu-order S-likely S-hi16 | n/Y | n/Y | S-likely third after the fix; addu-order was noise from the shifted listing |
| FshOutWalk__vfunc_03 (unk/FshMain) | bnel | S-slot S-blocks S-regs | Y/Y | n/Y | boolean materialisation (S-compare) not in top 3 |
| func_00158F2C (unk/GotMain) | bnel | S-likely S-hi16 S-read-order | Y/Y | Y/Y |  |
| func_00145A10 (unk/HfmMain) | regs | S-read-order S-regs S-frame | n/Y | n/Y | a pin/regs case; read-order first |
| func_00191DC8 (unk/mnuBase) | hi16 | S-slot S-read-order | Y/Y | Y/Y |  |
| func_0019AFB0 (unk/MnuDiary) | bnel | S-blocks S-compare S-likely | Y/Y | Y/Y | a switch layout; S-blocks is the nearest shape |
| MrtMain__vfunc_05 (unk/MrtMain) | bnel | S-movn S-compare S-likely | Y/Y | Y/Y |  |
| func_0015B8B8 (unk/PigMain) | bnel | S-likely S-slot S-loop | Y/Y | Y/Y |  |
| func_001FAE14 (unk/TskDamage) | regs | S-regs | Y/Y | Y/Y |  |
| func_001BAFF4 (unk/001B64C4) | size | S-loop S-compare S-regs | Y/Y | n/Y |  |
| func_001C5BF4 (game/gamman) | sched | S-hi16 S-addu-order S-read-order | Y/Y | Y/Y |  |
| func_00133D10 (mag/magscene) | sched | S-read-order S-regs | Y/Y | n/n | argument evaluation order: S-args expected, S-read-order given |
| func_00153E40 (unk/GrgMain) | sched | S-store-order | Y/Y | Y/Y |  |
| EffWater1__vfunc_02 (unk/EffWater1) | other | S-imm | Y/Y | n/n | stack object order: S-frame expected, only S-imm fired |
| func_00199714 (unk/MnuDiary) | regs | S-movn S-compare S-blocks | n/n | n/n | 63 edits: noise |
| func_001A3568 (mnu/mnudlg) | bnel | S-blocks S-likely S-addu-order | Y/Y | n/Y | inline call (S-inline) not found |

