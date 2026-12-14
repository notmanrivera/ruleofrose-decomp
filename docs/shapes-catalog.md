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
| [W-call](#w-call) | call to another symbol | 20 | 0 | 3 | 0 |
| [W-nothrow](#w-nothrow), [W-size](#w-size), [W-foreign](#w-foreign) | split, size, compiler | 15 "split" + 17 ".rodata" | 2 | 13 | 3 |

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

### S-compare

Extra xori/sltiu/sltu/slt: a boolean made, not branched on.

**Symptom.** `xori x, y, K` + `sltiu x, x, 1` (a `==` turned into a value)
or `sltu x, $zero, y` (a `!= 0` value) before a branch on one side only.

**Fix.** Test `== 0` / `!= 0` directly (live__17MagLifePCModeItemR9MagLifePC
8d034c75: `== 0` avoids the xori); or the reverse: put the test in a local
bool or an inline predicate returning a ternary (func_0012FEF8 935317ad,
func_001FE160 5e5246b9); order the compares as the game does
(func_0017FD58 83a543da: `strcmp == 0` first).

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

### S-imm

Only constants or field offsets differ.

**Symptom.** Same instructions and registers; an offset (`0x24($a0)` vs
`0x28($a0)`), a constant, or a frame offset differs. If every constant is
still present but at another place, it is S-store-order, not this.

**Fix.** The class layout or the literal: add the missing member or tail
(EffBreath2PrimArg's 0x38-byte tail, EffBreath2__vfunc_05 43cca1f9), the
exact float literal (`0.52359879f`, same commit), `sizeof(Element)` and
`offsetof` instead of numbers.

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

### W-size

Same code, different size at the end.

**Symptom.** Every instruction matches but the function is longer or
shorter: padding, a neighbour's first instructions, or data after the
literals.

**Fix.** The boundary in `config/splits.tsv` or the symbol's size. A
function that matches while its object's `.rodata` comes out short has data
after its literals in its own asm piece: give it a label of its own
(func_00139308 1c8c6356).

### W-foreign

Instructions ee-gcc 2.96 -Os does not emit here.

**Symptom.** MMI (`pmfhi`, `mult1`, `plzcw`…), VU0 macro (`lqc2`, `vmulx`,
`vcallms`), `sync.p`; or `$t7`/`$t6` allocated first.

**Meaning.** Hand-written asm or another compiler. `config/impossible.tsv`
(`tools/impossible.py`) lists the functions that cannot come from C;
`mw/i3d` is ee-gcc 3.2 -O2 and allocates `$t7`/`$t6` first
(`tools/configure.py` FILE_TOOLCHAIN). If a 2.96 file's function shows the
3.2 pattern, the split may have put an i3d function in the wrong file.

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
- **Not tested:** the game's own asm. Run it on the full set of near misses
  with `match.py --diff` and add the cases it gets wrong to the tests.
