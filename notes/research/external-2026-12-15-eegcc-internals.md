# ee-gcc internals for our blocker kinds (external research, 2026-12-15)

Scope: why ee-gcc 2.96 `-Os` picks `bnel` vs `bne`, hoists `%hi` into `$sN`, and
swaps `$v0/$v1`. No game code here.

## Source status (read this first)

- The real SCE ee-gcc 2.96 source was NOT found. The PS2 Linux kit gcc was
  2.95.2 + SCE r5900 patches (linux-mips.org/wiki/PS2); the sps2dev/ps2dev
  trees are gcc 3.0.3/3.2.2 + r5900 patch (ps2dev/ps2toolchain-ee), a later
  generation. Neither is 2.96-ee-001003.
- Fallback used and READ in full for the relevant functions: upstream **gcc
  2.95.3** (closest public ancestor; ee cc1 reports "2.96-ee-001003-1").
  Fetched from `https://raw.githubusercontent.com/gcc-mirror/gcc/releases/gcc-2.95.3/gcc/<file>`
  (reorg.c, resource.c, rtlanal.c, jump.c, loop.c, gcse.c, global.c, local-alloc.c,
  flow.c, haifa-sched.c, toplev.c, config/mips/mips.{c,h,md}). Tag list:
  `https://api.github.com/repos/gcc-mirror/gcc/git/matching-refs/tags/releases/gcc-2`.
- Not in 2.95.3: ifcvt.c (does not exist; if-conversion is in jump.c), r5900
  support in mips.c/mips.h (no `r5900` string). Branch-likely is
  `GENERATE_BRANCHLIKELY = mips_isa >= 2` there, so any ISA >= 2 target gets it.
- Tags: **[source-read]** = I read the 2.95.3 code and it says this;
  **[inferred]** = my deduction from that code, to be verified with the
  compiler; **[observed]** = already confirmed in our docs/commits.
- Caveat for everything: SCE patched the tree (decomp-compat-kit byte-patches
  gcse, loop padding, LO_SUM alias in cc1), so a rule that contradicts our
  measurements loses to the measurements.
- Diagnostic that exposes the passes (2.95 toplev.c letters, via `ee-cc ... -dd`
  etc., dumps next to the output): `-dj` jump, `-ds` cse, `-dG` gcse, `-dL` loop,
  `-dl` local-alloc, `-dg` global-alloc, `-dS` sched1, `-dR` sched2, `-dd`
  delayed-branch (reorg; its dump marks which jumps got slots), `-dr` first RTL.
  Not recorded in our docs yet; a `-dd` dump of a near miss is the fastest
  way to see whether reorg used simple vs eager fill. [source-read: toplev.c]

## Part 1A. Branch likely (`bnel`/`beql`) vs plain `bne` with a slot

### How the machine description allows slots [source-read: mips.md define_delay]

```
(define_delay (and (eq_attr "type" "branch") ...)
  [(and (eq_attr "dslot" "no") (eq_attr "length" "1"))   ; normal slot
   (nil)                                                  ; annul-if-TRUE: never
   (and (eq_attr "branch_likely" "yes") ... length 1)])   ; annul-if-FALSE: yes
```
Consequences:
1. A slot insn must be a single machine insn (`length 1`) and not
   branch/jump/call/xfer/hilo/fcmp (attribute `dslot`). A two-instruction
   pattern (a 64-bit constant, some FP moves) never goes in a slot.
2. A likely branch (`bnel`) executes the slot only when the branch is TAKEN. The
   only way reorg can fill it is with an insn from the TARGET thread
   (`thread_if_true = 1`, `eligible_for_annul_false`) or, via `optimize_skip`,
   the single insn the branch jumps over. Never with a fall-through insn
   (`annul-if-true` is `nil`). So: `bnel` in the game's absence means "reorg
   found a target insn it could only place annulled".
3. Printing: `mips_branch_likely = (final_sequence && INSN_ANNULLED_BRANCH_P(insn))`
   then `%?` prints the `l`. There is no flag deciding likely-ness other than
   INSN_ANNULLED_BRANCH_P set by reorg.

### Order of events in `dbr_schedule` [source-read: reorg.c]
Two passes (`MAX_REORG_PASSES`) of: `fill_simple_delay_slots(1)` (calls),
`fill_simple_delay_slots(0)` (jumps), `fill_eager_delay_slots()`,
`relax_delay_slots()`. For a conditional jump:
1. **Backward scan in the same basic block** (`fill_simple`): candidates are insns
   before the branch, back to the first `CODE_LABEL`, `JUMP_INSN`, `BARRIER`,
   `asm` or an already filled `SEQUENCE` (`stop_search_p(trial, 1)`). A candidate
   must neither reference/set what the branch or insns between need, nor set
   what the branch reads. Result: plain `bne` + slot. No trap or liveness test:
   it executes on both paths anyway.
2. `optimize_skip`: if the branch jumps over exactly ONE insn (or that insn is
   followed by a jump to the same label), the branch is inverted and the insn
   goes in the slot **annulled** => `beql`/`bnel`/`bltzl`... with the skipped
   insn. Needs `recog_memoized`, a plain `INSN` (not a call), any kind of
   store/load allowed (it is annulled). Runs only if step 1 found nothing.
3. `fill_eager_delay_slots` uses `mostly_true_jump()` (below) to choose a
   thread order:
   - prediction > 0: first the TARGET thread, then (only if `own_fallthrough`
     and nothing found) the fall-through thread;
   - prediction <= 0: first the fall-through thread (if owned), then the target.
   In `fill_slots_from_thread` an insn wins WITHOUT annul only if it does not
   set a register live at the opposite thread (`mark_target_live_regs`) AND
   `!may_trap_p(pat)`; otherwise it is accepted only in an annulled slot (and
   only for the target thread, since MIPS has no annul-if-true), which prints
   `bnel`. If the target insn is also a CODE_LABEL / call / jump etc. the search
   stops (`lose`).
4. If the target thread is `own_thread` (this branch is the only user of the
   label, e.g. a loop top reached only by the entry jump), the insn is MOVED
   and the label advanced; otherwise it is COPIED and the branch retargeted
   past it.

### `may_trap_p` decides "plain" vs "likely" [source-read: rtlanal.c]
Cannot trap: registers, constants, `symbol`/`%lo(symbol)`, `sp/fp/ap + const`
addresses, integer ALU ops, division by a non-zero constant.
Can trap: any memory access whose base is another register (`lw v0,4(s0)`,
`sw v0,8(a0)`), any FP arithmetic, division by a non-constant, `EXPR_LIST` calls.
Source rules [inferred from the above]:
- If the first insn at the branch target is a pointer load/store or FP op, the
  best reorg can do is `bnel`; if it is `li`/`move`/ALU/global `lw %lo()` it
  can be plain `bne` + slot (when not live on the other path).
- Making the access something reorg cannot move (volatile; docs already record it,
  RAC3 wiki too) turns the candidate off entirely -> `nop` or the next insn.

### `mostly_true_jump` (prediction) [source-read: reorg.c, no -fbranch-probabilities]
In this order: (a) a branch whose target label is `LABEL_OUTSIDE_LOOP_P` => -1;
(b) the target label is preceded by `NOTE_INSN_LOOP_BEG` => 2 (loop top, "very
likely"); (c) followed by `NOTE_INSN_LOOP_VTOP` => 1; (d)
`rare_destination(fallthrough) - rare_destination(target)`: a path that reaches
`RETURN`/function end before any label = rare (1), one that hits a BARRIER after
a call (noreturn, `abort`-like assert) = very rare (2); (e) by condition: `EQ` ->
0, `NE` -> 1, `LT/LE` vs 0 -> 0, `GT/GE` vs 0 -> 1; (f) otherwise backward => taken.
`>0 => target thread first`.
Source rules [inferred, consistent with the commit log]:
- `if (x == 0) { ...; return N; }` compiles the jump as `bne x,0,Lskip`
  (prediction 1: NE) so reorg TRIES THE TARGET FIRST and typically yields
  `bnel` with the target's first insn (matches the docs: "`if (f()==0) {...;return N;} return 0;`
  gives `bnel` with zero in the slot"). `if (f() != 0) return 0;` makes the
  jump `beq` (EQ, prediction 0): fall-through first, plain `bne/beq` result.
  Inverting the condition therefore changes thread order, not just sense.
- A branch to the shared epilogue is "rare destination" (type d): a failure
  `return` path pulled out via a shared label is predicted not-taken, so reorg
  fills from the fall-through. With TWO failure exits to ONE shared `return`, the
  label is no longer reached "rarely" in the same way (commit cdee0bb6 effect).
  `rare_destination` stops at the first CODE_LABEL (=> 0), so inserting a label
  (a `goto`/join) between the branch and the return makes the path non-rare.
- `assert`/`abort` style noreturn callee on one arm: that arm is "very rare"
  (2) so the branch is predicted AWAY from it. `ASM_NOTHROW` does not change
  that rule; it changes whether the call is a `CALL_INSN` that can end a
  basic block for EH (no `-fexceptions`, so this is a different mechanism;
  our observation stands as [observed], I found no 2.95 source reason).

### Loop latches (our 31 open `bnel` vs `bnez` cases) [inferred from source-read]
- The back-branch has prediction 2 (loop top has LOOP_BEG). Step 1 (backward
  scan) runs BEFORE eager. It scans to the nearest label. A `for`/`while` loop
  that is entered by `b .Ltest` has a label right before the test, so the latch
  block is only `[i++ ; slt ; bne]` and the increment feeds the compare: step 1
  finds NOTHING -> eager takes the first insn at the loop top: plain `bne` if
  that insn is ALU/non-live-out, else `bnel` (pointer load/store/FP).
  A do-while / guarded loop (`if (n>0) do {...} while (...)`, our "bottom-tested
  loop" win, and the RAC3 wiki "write count-up loops as a guarded do-while") has
  no label before the test: the last body insns are in the same block and fill
  the slot -> plain `bne` with a body insn in the slot.
- The latch slot insn must not be what the compare reads. Anything computing the
  loop counter feeding the test cannot be the slot. A pointer bump
  (`p++`) independent of the counter can.
- `check_dbra_loop`/second loop pass can rewrite the count direction; the RAC3
  wiki used `-fno-rerun-loop-opt` per function (not allowed for us: file-wide
  flags only, so treat as a clue, not a fix).

## Part 1B. `slt`+`movz/movn` vs `beql/bltzl`

[source-read: jump.c `jump_optimize`, optabs.c, mips.md movsicc]
- 2.95.3 has no ifcvt.c. The conversion of `if (c) x = b;` to a conditional move is
  in `jump_optimize` (jump.c ~l.880-1010), run before reload, only when:
  a conditional jump skips ONE `INSN` that is `(set (reg) b)`, the destination is a
  REG (pseudo), `b` has no side effects and `!may_trap_p(b)`, the compare mode is
  not BLKmode, and `emit_conditional_move` succeeds (`movsicc`/`movdicc` need
  `mips_isa >= 4`, which `movn/movz` on the R5900 satisfies).
- So a branch with a single-insn arm stays a BRANCH (then `optimize_skip` makes it
  `beql/bltzl`...) when: the destination is memory (`p->f = v`, array element,
  global), the source is a pointer load (can trap) or FP op, the arm is two or
  more insns, or the destination is not a plain pseudo (a value that must live
  in a hard reg / is a parameter-in-place). Conversely a conditional move shows
  when the arm is `reg = reg/const/ALU/global load`.
  Rules [inferred]: to get `beql/bltzl` instead of `slt+movz`: store the result
  to a field instead of a local, or make the conditional value a load through a
  pointer or a float expression; to get `movz`: keep it a local int assigned from
  a register/constant.
- `x = c ? A : B` in expr.c builds a diamond that jump.c may still convert (same
  conditions: both arms single-set, no trap). Pointer loads in the arms keep it a
  branch.
- Matches our "movn/movz" commit family (`(short)` ternary, `(signed char)`
  casts change the SET shape so recog/ALU form changes) [observed].
- RAC3 wiki (same compiler family): "keep a branch instead of a conditional
  move by making the source value a memory load" and "`long` variable gives the
  `movz` chain, `int` folds to xor/sltu" (see Part 2).

## Part 1C. `%hi(sym)` in `$sN` or rebuilt per use

- With `-G0` there is no small data: every non-function symbol passes
  `mips_check_split` (SYMBOL_REF_FLAG unset), so each global access is
  `(mem (lo_sum (reg) sym))` and the reg is a pseudo set from `(high sym)`
  [source-read: mips.c `mips_check_split`, mips.h GO_IF_LEGITIMATE_ADDRESS /
  LEGITIMIZE_ADDRESS; split is on only if `TARGET_SPLIT_ADDRESSES && optimize`].
- `mips_check_split` returns 0 when `GET_MODE_SIZE(mode) > UNITS_PER_WORD`: 16-byte
  accesses (`sq/lq`, struct block copies) and maybe `double`/`long long` on a
  32-bit-word build get a full `la` address instead (separate pseudo, different
  hoisting behaviour). [source-read; applicability to ee is inferred]
- **loop.c does NOT move invariants at `-Os`**: `if (! optimize_size) move_movables(...)`
  (loop.c l.1160, comment "Generally this increases code size"). So a `lui`
  living in `$sN` across a loop at `-Os` is not loop.c's doing. [source-read]
  (A RAC3 note says a `do{}while(0)` wrapper made loop.c hoist addresses into `$s`
  at THEIR flags, `-O2`; not applicable at `-Os` if 2.96-ee follows 2.95.3.)
- What does keep it: (1) `cse` within an extended basic block
  (`cse_follow_jumps`, `cse_skip_blocks`): a second `(high sym)` in the same EBB
  becomes the first one's register; (2) at `-Os` **classic GCSE**
  (`one_classic_gcse_pass`, not PRE, gcse.c l.716): `want_to_gcse_p` rejects only
  REG/SUBREG/CONST_INT/CONST_DOUBLE/CALL, so `(high sym)` IS a GCSE
  expression and a later identical `lui` that is available on EVERY path in is
  replaced by a copy of the earlier pseudo. That pseudo is then live across
  calls and loops, so `global.c` can only give it a callee-saved reg
  (`REG_N_CALLS_CROSSED`). [source-read for gcse/global; chain inferred]
- What removes it [inferred]:
  - the first use is in a branch arm that does not dominate the later uses (not
    available on all paths) -> each use keeps its own `lui`;
  - different expression: `HIGH(sym+8)` and `HIGH(sym)` are different RTL, so
    accessing two fields as `D.a`/`D.b` (distinct offsets from a global) does
    not share a `lui` unless the offset is the same constant or one base pointer
    (`T *p = &D;`) is used; this is the `D_006FBD80+0x2920` case.
  - register pressure: allocation priority is
    `floor_log2(n_refs)*n_refs*size / live_length` (global.c `allocno_compare`,
    local-alloc `QTY_CMP_PRI`) and `n_refs` is weighted by loop depth (flow.c
    `REG_N_REFS += loop_depth`). A pseudo with few refs and a long life loses to
    locals that are used more in loops; with all 8 `$s` taken it stays
    unallocated and, being equivalent to a constant, is rematerialized at each
    use [inferred: reload's constant-equivalence replacement]. So adding or
    removing ONE loop-live local across a call can flip hoisted/not-hoisted.
- Our open (b) cases are therefore decided by: dominance of the first use,
  same-expression offsets, and how many call-crossing locals compete for `$s`.

## Part 1D. Register choice, `$v0` vs `$v1`, `$sN` numbering [source-read]

- `REG_ALLOC_ORDER` for MIPS is plain numeric 0..75 (mips.h l.1900); the mips16
  reorder (`mips_order_regs_for_local_alloc`) does not apply. Allocation is
  first-fit: the lowest-numbered register whose hard-reg conflicts and
  [birth,death] permit => `$v0` (2) before `$v1` (3), then `$a0..$a3`, `$t0..`.
  Call-crossing pseudos can only use `$s0..` (16+) in numeric order.
- Two allocators. `local-alloc.c`: pseudos whose whole life is inside ONE basic
  block (and do not cross a call... crossing calls goes to global). Sorted by
  `QTY_CMP_PRI = floor_log2(refs)*refs*size / (death-birth)`; ties by qty number.
  Preferences (copy suggestions to hard regs: return value, argument regs) are
  tried first (`qty_sugg_compare`). `global.c`: everything else, sorted by the same
  formula with `live_length`, ties by allocno number. The best-priority pseudo gets
  the lowest free reg => `$s0` is the highest-priority call-crossing pseudo.
- At `-Os` local-alloc skips the "avoid regs born right after / dying right
  before" refinement (`flag_schedule_insns_after_reload && !optimize_size` in
  local-alloc.c l.1449/1470): so false-dependence avoidance is off and plain
  first-fit applies. A `$v0/$v1` swap is then a PRIORITY swap between two
  overlapping quantities, or a different overlap. Levers [inferred]:
  one more use (refs 2->3->4 steps `floor_log2*n`: 2, 3, 8: note the jump at 4),
  a shorter life (compute later, reorder), loop depth (a use in a loop counts
  `depth`), or a hard-reg preference (callee returns `int` vs `void`: `$v0` is
  claimed by the call's result suggestion) [observed in docs].
- sched1 (before alloc) ranks: priority (critical path), then `INSN_REG_WEIGHT`
  (prefer the insn with smaller register-pressure contribution), then class vs
  last scheduled insn, then number of dependents, then original `INSN_LUID`
  (haifa-sched.c `rank_for_schedule`); sched2 (after reload) has no reg weight,
  so ties fall to dependents then source order. Practical: equal-priority
  stores/loads keep SOURCE order; "write B, C, D, A" rotations in the RAC3 wiki
  and our "last use of a register goes first" rule come from `INSN_REG_WEIGHT`
  and dependents count. [source-read for the ordering; link to our observations
  inferred]
- `-Os` still enables sched1/sched2 (toplev.c: `optimize_size` forces
  `optimize = 2`, which turns on gcse, strength-reduce, rerun-loop, scheduling,
  regmove). [source-read]

## Part 2. Other PS2 matching decomps (links)

Compilers differ (RAC uses ee-gcc 2.95.2/2.95.3 SN builds, KH2 gcc 3.2, ours 2.96-ee),
so treat each trick as a lead. I could not verify decomp.me scratch pages
(they are not indexed) and found no Discord export.

- **rac3-uya-decomp wiki, "Matching Patterns"** (best find, same GCC family,
  `-O2`): https://github.com/vetusmagnus/rac3-uya-decomp/wiki/Matching-Patterns
  (also https://github.com/OpenRAC/rac3-uya-decomp). Items matching our kinds:
  - (a) early `return` vs if/else changes which branch is likely;
    `if (x == 0) return 0;` instead of nesting gives `bnel`-into-return;
    put the `!=` arm first in if/else for a likely branch to the later block;
    "assign first, then test" so the first store lands in the slot;
    write the shared tail ONCE after the join so reorg does not copy it into both
    arms' slots; index a null-terminated table `for (i=0; T[i]!=0; i++)` to get the
    `beql` at loop entry; `*(T*)0xADDR` constant-address globals are never put in
    a delay slot (they report producing `bnel ... sltu`); selector type
    (`s32` vs `u8`) flips `beq` vs `bne`.
  - (a) loops: wrap the test in `do { } while (0)` for the duplicated-exit-test
    rotated form; guarded do-while `if (n>i){do{..}while(..);}`;
    `for (p=arr; *p>=0; p++)` for the delay-slot increment; `-fno-rerun-loop-opt`
    one-function override (cannot do file-wide).
  - (b) objects <= 8 bytes become one `la` pseudo that cse/loop hoists far away:
    declare the object larger/smaller to match retail; write a neighbouring
    global's field as `*(T*)((u8*)&D + 8)` so one `la` stays in a saved reg; copy
    an index after an if/else join so only `%lo` is recomputed; scalar vs
    `X[]` declaration chooses the macro `lui+lw` vs split `%hi/%lo`
    (assembler-level, they use a different assembler flow).
  - (c) toggle the callee's return type (`void`/`s32`/64-bit) to change
    `$v0/$v1`; reuse one variable for an unrelated earlier value so it gets
    global-allocated; two loops two counters; `a = b = f();` chained
    assignment for store order; separate variables for identical constant
    args so each `li` has one dependent; two-step assignment (176 -> 30 diffs);
    `tools/regalloc.py` priority tool (same idea as ours).
  - Caution they flag: empty `asm` fences and `do{}while(0)` are "forms still under
    review"; our rules forbid inline asm.
- **gt4-decomp** `knowledge/ee-gcc-2.96.md`, `gcc296-codegen-map.md`
  (https://github.com/gustavocanepa/gt4-decomp) and **decomp-compat-kit**
  (https://github.com/LinuxJessi/decomp-compat-kit): already digested in
  docs/EE_GCC_TECHNIQUES.md; the unexplored items there are the `%hi` reuse via a
  pointer local / inline helper (see Try next 4).
- **Other PS2 decomps found, no tips docs located**: RC1
  (https://codeberg.org/isaka2025/RC1, ee-gcc 2.95.2 SN 2.73a, decomp.me), RAC1
  (https://github.com/OpenRAC/rac1-decomp), Sly 1
  (https://github.com/TheOnlyZac/sly1, docs at https://theonlyzac.github.io/sly1,
  ProDG not ee-gcc 2.96), Kingdom Hearts II (https://github.com/sh1ftmaker/kh2,
  ee-gcc 3.2-040921), Crystal OSD (https://tomevault.io/tome/JeanxPereira/CrystalOSD,
  ee-gcc2.9-991111), CodeMatcher (https://github.com/felinis/CodeMatcher), LoM
  (https://github.com/celophi/lom-decomp). Their READMEs list only tooling.
- Source for the toolchain generation we do NOT match: ps2dev gcc 3.2.2 patches
  (https://github.com/ps2dev/ps2toolchain-ee); gcc-3.0.3-r5900.patch (sps2dev era).
  Useful only to see what SCE changed for r5900 (not read).

## Try next (ranked; each tied to a blocker kind)

1. (a, loop latch) For each open `bnel`-where-game-has-`bnez` loop, check whether
   ours is entered by `b .Ltest` (label before the test). Rewrite the loop as a
   guarded do-while (`if (n > 0) do { ... } while (...)`) so the last body insns
   share the latch block and can fill the slot (step 1 beats eager). Also move
   any pointer bump `p++` AFTER the compare-feeding code so an independent insn is
   the last before the branch.
2. (a, loop latch inverse: game has `bnel`, we have `bne`) The slot insn must be a
   pointer load/store or FP op at the loop top. Make the first insn of the body a
   pointer-based access (`p->x` read/write) and avoid an ALU first insn; or make
   the latch block start at a label so step 1 finds nothing.
3. (a) For `bnel` vs `bne` at forward branches, flip EQ/NE of the test and the arm
   order (prediction thread order, section 1A): `if (x == 0) {...return}` gives
   target-first (likely); `if (x != 0) return` gives fall-through-first. Try both
   senses before anything else; this is the mechanism behind the commit-log
   "invert the condition" wins.
4. (b) For `lui` hoisted in the game but not in ours: make a first
   UNCONDITIONAL access to the symbol early (before the first branch/call), so
   the `(high sym)` dominates every later use (gcse/cse reuse); or bind
   `T *p = &D;` at the top. For the opposite (game rebuilds per use), put the
   first use inside a branch arm, or access via different `sym+off`
   expressions (fields at different offsets of a global struct) so HIGH
   expressions differ.
5. (b) Control `$s` pressure: count call-crossing locals. If the game's `lui` is
   NOT kept in `$sN`, make one more local live across the calls (priority above
   the hi pseudo's low ref count) or read a value into a local before the call
   instead of after; if kept, drop a local (reload it after the call).
6. (a/cmov) For `beql/bltzl` where we emit `slt+movz`: make the conditional arm a
   store to memory (`p->f = v`, array element, global) or a pointer load/FP op
   (anything `may_trap_p`), not a local-register assignment. Reverse for `movz`
   wanted: keep it a local int `= reg/const`.
7. (a) Single-insn `if (c) x;` bodies: `optimize_skip` yields `beql` with the
   insn in the slot (inverted branch). If we emit `bne`+`nop`/different, check
   the arm is exactly ONE machine insn (not `lui+addiu`, not a multi-insn
   constant) and that no earlier insn in the block is eligible (step 1 wins).
8. (c) `$v0/$v1` swap: compute reference counts (loop-weighted) and live
   length for the two competing quantities with `tools/regalloc.py`; shift one use
   across the boundary where `floor_log2(refs)*refs` jumps (2->3 small, 3->4
   large) by adding a trivial re-read or removing a temporary, rather than reordering
   declarations (documented as ineffective).
9. (c) Store/load order ties: when equal priority, order is `INSN_REG_WEIGHT`, then
   dependents, then source order. Prefer a statement order where the later store's
   source register dies at that store (smaller weight) and use separate locals for
   repeated identical constants (RAC3, each `li` gets one dependent).
10. (a/c) For a shared tail written in both arms (reorg copies it into both slots):
    write it once after the join; for a call whose slot we fail to fill, put an
    independent store/constant load immediately before the call (RAC3
    `func_003AA0B8` pattern, ours 191e1eb8).

Unverified assumption to test first: that SCE 2.96-ee behaves like 2.95.3 in
`reorg.c`/`mostly_true_jump`. A cheap check: compile `tests/shapes_probes.cpp`
variants with `-dd` and compare the dump's "got N delays" counts with the rules
above before investing in a case-by-case campaign.
