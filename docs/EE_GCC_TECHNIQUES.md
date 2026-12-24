# ee-gcc 2.96: what changes the code (short list)

For a function a few instructions off. Each item is a source change and the
difference it fixes. Sources: our own `DECOMPILING.md` §3 (the long reference,
with this project's cases: search it, do not read it whole), the Gran Turismo
4 decomp's [ee-gcc-2.96.md](https://github.com/gustavocanepa/gt4-decomp/blob/master/knowledge/ee-gcc-2.96.md)
and Xenosaga's [MATCHING-PLAYBOOK.md](https://github.com/LinuxJessi/decomp-compat-kit/blob/main/docs/MATCHING-PLAYBOOK.md),
same compiler. Theirs use `-O2`, ours `-Os`: treat their items as ideas to
check, not facts about this game.

Starting from the diff instead of the fix: `docs/shapes-catalog.md` lists
the same changes by asm symptom, with counts and commits, and
`tools/shapes.py` names the likely ones for a `match.py --diff`.

**How to work:** one hypothesis per check; after 4 checks in a row that do
not lower the "edits" count, change approach or move on. Do not read the
whole `src/<file>.cpp`: work.py's scratch file has the draft, the twin, the
earlier attempt and the class layout; grep the file for the names you need.

**Record what worked:** every function commit carries a second line,
`Technique: <the change that closed the last difference>` on a MATCH or
`Blocker: <what still differs>` on a NON_MATCHING attempt (since
2026-11-24). `tools/techniques.py` counts them by family and by model;
techniques that keep paying off get promoted into this list.

## Branches: `bnel`/`beql` (likely) vs `bne`/`beq`

- **`throw()` on the callees near the branch** (`ASM_NOTHROW`, include/ror.h):
  it changes the branch next to the call. In every recorded case the nothrow
  callee gave the plain branch with a useful slot and the may-throw one the
  likely form (func_0012B870, func_001D544C, func_001B64C4, func_001D480C;
  `tests/shapes_probes.cpp` p_likely), but it depends on the code around it,
  so try each nearby callee on and off. A function compiled earlier in the
  file counts as nothrow; an `INCLUDE_ASM` one does not, so its declaration
  needs `ASM_NOTHROW` (only functions of the same file: on an external one the
  macro is wrong).
- **Put the test in a `bool` first** (`bool b = x != -1; if (b)`), or return
  it from an inline. The jump's probability note is then 50 % instead of
  40 %, and reorg tries the target before the fall-through (twelfth round).
- Invert the `if`/`else` (test the opposite condition, swap the arms).
- `if (f() == 0) { ...; return N; } return 0;` gives `bnel` with zero in the
  slot; `if (f() != 0) return 0; ...` gives a plain `bne`.
- Test a local flag (`int ok = f() == K; if (!ok) ...`) instead of the call
  directly (DogModel::loadTM2).
- `__builtin_expect(p, 0)` on the value itself (not `p != 0`) makes reorg
  stop taking from the target. A diagnostic: prefer a natural form that does
  the same (usually an inline getter such as `hasDamageFlag`).

## Registers (`$v0`/`$v1`/`$a0`, `$sN`, `$fN`)

- The allocator follows live ranges and use counts, not declaration order
  (reordering declarations alone did nothing in 813 of our functions).
  `tools/regalloc.py <file> <func> [--nm] [--src variant.cpp]` prints each
  pseudo's register, uses, live length and priority (about
  floor(log2 uses) * uses * size / live length): the value that should win
  a register needs more uses or a shorter life.
- Two constants stored one after the other (`... = 1; q[2] = 2;`) become two
  registers loaded at the top; one local set twice (`c = 1; ... = c; c = 2;
  q[2] = c;`) shares one register and keeps the second load late
  (MnuPBook__vfunc_07, confirmed at -Os). Give it its own local, not one
  that also holds a call's result.
- Add or remove a temporary; assign a value later (after the early returns)
  or before a call; read a field again after a call instead of keeping it.
- One variable used for two roles is one register: split it, or merge two.
- The callee's real return type: `void` frees `$v0` (the next temporary
  takes it), `int` keeps it busy (the next one takes `$v1`).
- A constant swapped with a loaded value (`$v0`/`$v1`): pass the constant
  through a `static inline` helper's parameter.
- Narrow types show as masks: `andi 0xff` is `u8`, `sll 16; sra 16` is
  `s16`; none means `int`. Signedness picks `lh`/`lhu`, `slti`/`sltiu`.
- Floats: a value used before and after a call lives in `$f20`+; one float
  local reused keeps one register, separate locals change them;
  `float a = 0.0f` at the declaration vs in a branch changes `mov.s`.

## Store and instruction order

- Among stores ready at once, the one that is the last use of its register
  goes first; otherwise source order. Write a constructor's vtable store
  first, then the fields by ascending offset.
- `a = b = 0.0f` routes the zero through an FPU register (`swc1`); separate
  statements store `$zero` (`sw`), and can change the order.
- `M2C_FIELD(p, int *, off)` accesses may alias anything, so they keep their
  order; a typed struct field lets the scheduler move them, which may be what
  the game did.
- Order of a call's arguments decides the order of their setup.
- `p += a; p += b;` keeps two adds; `p + a + b` folds them.
- Read fields in the order the asm loads them, even backwards
  (`p->m_z`, `p->m_y`, `p->m_x`), and re-read a member after a store when
  the game reloads it (`m_unk236` in GrgMain__vfunc_04).

## Addresses and `addu` operand order

- `E *e = p->arr + i; e->x = v;` vs `p->arr[i].x = v` flip which register
  holds the base.
- `p[i]` vs `*(p + i)`, and `base + i*size + off` vs `((T *)(base + off))[i]`,
  flip the `addu` operands.
- An array inside the struct (`t->arr[i]`) takes two address registers; a
  pointer member (`T *arr`) one.
- A global table declared with its real shape (`D_002F0410[][3]`,
  `D_002EFC98[][4][3]`) instead of flat index arithmetic, and a pointer
  local to the owning object (`EffMgr *m = ...`), flip the `addu` operands
  (five matches on 2026-11-24: GrgMain, emy_main, magscenecamera, Eff0).
- An indexed byte address can retain the game's integer-add order when an
  array expression commutes it: use the named member, `sizeof(Element)` for
  the stride, and `offsetof(Owner, member)` for an embedded table. No numeric
  field displacement belongs in the function (MnuRpk's font slot, 2026-11-29).

## Control flow, switch, loops

- Blocks come out in source order; a body after unrelated code is a `goto`.
- A shared `return K;` in the middle (a `b` to an epilogue with a `nop` slot)
  is `goto fail; ... fail: return K;`.
- Two failure exits with the same value through one shared `return` turn a
  `bnel` (the slot annulled) into a plain `bne` with the comparison in the
  slot (unk/001BE2CC func_001BEDC0, GPT-6.2-Astra, 2026-11-29, after three
  failed attempts by other models).
- The store that fills a `jal`'s delay slot is the last of a group written
  before the call: load the constants in the order of their registers, then
  group the stores (mnu/mnuselect func_001A06E8, same day).
- A jump table needs about 5 distinct cases; fewer give a compare tree.
  Write each case on its own (identical bodies merge later), cases in
  address order, explicit `default:` and empty low cases.
- `x = c ? A : B` gives `movz`/`movn`; an `if` keeps the branch.
- A natural `for (i = 0; i < N; i++)` lets the compiler make the
  down-counter; a hand-written `do`/`while` with `p++` usually does not match.
- `for (j = 0, p = base; ...)` and `for (p = base, j = 0; ...)` fill the
  delay slot differently.
- `return f(...)` (non-void) is a tail call `j`; a final call with the result
  unused keeps `jal` and the epilogue.
- Early returns (`if (d <= near) return;`) rather than the rest of the body
  nested in an `if`: the most common control-flow fix on 2026-11-24 (six
  matches in Eff0, emy_main, tsk_scene).
- In a class family (enemies `Nor*`, `Grg*`), an instruction sequence
  repeated across the file's functions is the family's inline helper
  (`NorAnimDone`, `GrgAnimDone`): write it once in the header and call it
  everywhere (four matches).

## Ideas from gt4-decomp: confirmed at `-Os`

Tested at `-Os` against this repo's `NON_MATCHING` functions (sources: gt4-decomp
`knowledge/ee-gcc-2.96.md` (ee) and `gcc296-codegen-map.md` (map)):

- **A `const` table removes false load/store dependences** (ee 171-172):
  **MATCH** on `unk/FshMain::FshOutAtk__vfunc_02` — changing `extern int D_002F0BF8;`
  to `extern const int D_002F0BF8[];` flipped the `sh $zero, 0x42($s0)` / `0x40($s0)`
  store order (works even under `-fno-strict-aliasing` via `RTX_UNCHANGING_P`).
- **Constructor initializer list vs body assignments (`name(n ? n : D_x)` vs `if`)**
  (map 117-122): **MATCH** on `unk/TskMsgMan::func_001F5244` — writing it as a C++
  constructor with `: m_oid(arg1)` fixed the epilogue `ld $s0/$s2` swap. Comparing
  `: m_nodeName(arg3 ? arg3 : D_002FDBF0)` (`0x64` bytes) against
  `if (arg3 == 0) arg3 = D_002FDBF0; m_nodeName = arg3;` in the body (`0x70` bytes)
  also confirmed distinct live ranges and register allocation.
- **Pointer local vs the address written at each use** (map 495-509):
  confirmed on `game/gamman::func_001CD044` — caching `char *sw = (char *)sysWork_CD044();`
  vs rematerialising `sysWork_CD044()` at each use changed codegen by `0x18` bytes
  (`0x1E0` -> `0x1C8`).
- **Loop-free scheduling region 10 basic blocks / 100 insns** (map 227-232):
  confirmed on `unk/FshMain::FshOutAtk__vfunc_02` — adding one extra `||` branch
  (crossing 10 BBs) stopped hoisting `daddu $a0, $s0`, `addiu $a3, 0x20`,
  `addiu $a2, 0x100`, `addiu $t0, 1` above the branch chain (`0xB8` -> `0xC0`);
  similarly on `game/gamman::func_001CD044` when removing a condition.
- **Split `if (a) return 0; if (f()) return 0;` (plain) vs `if (a || f()) return 0;`
  (likely)** (map 243-246): confirmed on `game/gamstat::func_001D5A0C` —
  `if (arg2 == 0 || func_001D1720(...) != 0) return 0;` emitted `beql $v0, $zero`,
  whereas split `if (arg2 == 0) return 0; if (func_001D1720(...) != 0) return 0;`
  emitted plain branches. (Tried on `unk/00166AD0::func_00167CA0` and
  `unk/MnuPBook::func_00193D1C` without a match.)
- **A store through a `volatile` pointer never goes into a delay slot** (ee 148-151):
  diagnostic confirmed on `game/gamstat::func_001D5A0C` (not committed) — making
  the `u_long128 *` store `volatile` pulled `sq $a2, 0x0($v0)` out of the `beqz $s3`
  delay slot (`6/111` -> `4/111` differ). A branch delay slot filled with a store
  proves it was not `volatile`.
- **A store written in both arms of an `if`/`else` can come out as a likely slot
  after it** (ee 280-281, 366-370): confirmed on `unk/FshMain::FshOutAtk__vfunc_02`
  — writing the `0x42`/`0x40` stores in both arms emits `bnel` with `sh $zero, 0x42($s0)`
  in its delay slot (matching the game), whereas factoring them into a local `v`
  after the `if` drops `bnel` to plain `bne` + `andi`. Also changed branching on
  `unk/0020ED9C::func_002107AC`.
- **Float locals: reading a field into a local first (`float ay = a->y;`) and
  initialization order picking `$f20`+** (map 135-143, ee 838-842): reading fields
  into locals first changed float register allocation (`$f0` -> `$f2`) and load/store
  interleaving on `game/gamstat::func_001D811C`. For `$f20`+, **initialization order**
  (`float life = spread * 3.0f; float size = spread * 0.5f;` vs `size` then `life` on
  `unk/Eff0::EffBloodSpray1__vfunc_02`) swapped `$f20` and `$f21` cleanly (bare
  uninitialized declaration order alone did nothing; see below).
- **Bottom-tested loop `k = 0; goto test; do { ... test:; } while (...)`**
  (ee 832-837): confirmed on `unk/MnuPBook::func_00194688` — produced the game's
  `b .Ltest` bottom-entry loop without `volatile` (`5` edits vs `for`'s `14`).
- **2-value range `switch` as a compare tree** (ee 424-427): confirmed on
  `unk/0020ED9C::func_002107AC` — `switch (arg1)` with `case 0`/`case 1` emits a
  2-value compare tree distinct from `if (arg1 != 1) ... else ...`.
- **Callee declared `__attribute__((const))` lets loads stay across the call**
  (ee 517-521): confirmed on `unk/MnuPBook::func_00193D1C` (`func_00193E20`,
  `0xE0` -> `0xCC`, eliminated post-call reloads of `arg0+0x18`/`0x20`) and
  `unk/TskMsgMan::func_001F2920` (`func_001311F4`, `0x164` -> `0x11C`). Caveats:
  `__attribute__((const))` must follow `asm("...")`, and GCC will drop calls to
  `const` functions whose return value is unused.

## Ideas from GT4 and Xenosaga still to check at `-Os` (external research, 2026-11-29)

Matches their authors report at `-O2`; not yet tried here. Sources:
gt4-decomp `knowledge/ee-gcc-2.96.md` and `knowledge/gcc296-codegen-map.md`,
decomp-compat-kit `docs/MATCHING-PLAYBOOK.md`.

- Register priority through an inline helper's parameter: passing a constant
  through a `static inline` helper (`set2(2, mask, t)` calling
  `set(mask, 2, t)`) changes the pseudo and its priority (GT4
  `func_0055C398`: 8 differences to MATCH; a sibling did not improve).
- `&global` handed to an inline helper (`put(&g_value, n)` with
  `*dst = read(n)` inside) computes the address before the `jal` and keeps it
  for the store after it; `g_value = read(n)` does not (GT4 `func_00563CC8`).
- Only the `%hi` reused: some originals keep `lui $sN, %hi(D)` across calls
  and add `%lo` later in each arm. Compare the HI16 and LO16 relocations
  apart; a named pointer local (`T *p = &D;`) and the inline-helper form are
  the two shapes to try.

## Ideas from gt4-decomp: no effect seen at `-Os`

- **C++ class members having alias set 0 vs `int *` / `M2C_FIELD`** (map 379-394):
  zero instruction change on `unk/FshMain::FshOutAtk__vfunc_02` (without `const`),
  `mcd/mcdman::func_00188EC0`, and `unk/Eff0::EffBloodSpray1__vfunc_02` (struct
  `int` store before `float` load). Explained by `-fno-strict-aliasing` in
  `tools/configure.py`'s `CFLAGS`: every access already has alias set 0.
- **Bare declaration order of uninitialized `float` locals picking `$f20`+**
  (ee 838-842): zero change on `unk/Eff0::EffBloodSpray1__vfunc_02` when reordering
  `float life, size, speed, spread;` before identical assignment order (reordering
  first initializations does swap `$f20`/`$f21`; see above).
- **Loop bound reset inside body / rotated `if (j < n) do ... while (j < n);`**
  (ee 136-140, 232-235): zero change on `unk/EffFire1::EffDust2__vfunc_05`
  (`n = 12;` reset inside loop) and `unk/MnuPBook::func_00193D1C`
  (`if (i < count) do { ... } while (i < count);` vs `while (i < count)`).
- **Switch full-copy cases merged later** (ee 481-485): not merged at `-Os` on
  `unk/TskMoveTypeGen::func_001EC344` — duplicating `case 0..3` into `case 4..7` grew
  the function from `0x258` to `0x2A8` instead of merging back.

## Learning log: near misses closed by hand (2026-12-21)

What closed 16 drafts in one day, most useful first. Each was tried on real
drafts; the commit named has the case.

- **Remove the register pins first.** A sweep over the 158 drafts with
  `PS2_REG` matched one outright and brought 21 closer (func_001AF5E0,
  EffGeneric1__vfunc_02). A pin added early hides the real cause.
- **Rewrite m2c output as plain code**: one call per case, no shared
  temporaries, no `goto`; the compiler merges equal tails itself
  (func_002076CC 49 edits -> match, func_00208640, func_001ED998).
- **Two parameters in each other's `$sN`: look for a tie** in
  `tools/regalloc.py`. The parameter copied later has the shorter life and
  wins, so moving a `float` between two `int` parameters swaps them. The
  calling convention does not show where the floats go (func_001ED998,
  func_001F14CC, func_001E5660).
- **`sltu $v, $zero, $v` after an `andi`** is a `bool` getter: use
  `checkFlg()` instead of `m_flg & N` (func_001C96C8).
- **Address computed before the range test** (`sll; addu; slt; bnez; addiu;
  move 0`): the getter is `if (i >= n) return 0; return p[i];`, not `?:` nor
  a default value (func_001A3568).
- **`this + 4` (or + 8) with every offset 4 lower**: the member is read
  through a second base or sub-object. A reference taken before the test, or
  inside the loop body, gives the game's code; a pointer adds a null check
  (`movz`/`movn`) (func_001BB12C).
- **Four floats stored and copied in one block**: an aggregate initializer
  `{x, y, 1.0f, 1.0f}`; two such copies through the same four registers are
  one struct copy (EffLight1__vfunc_08).
- **Only the order of a constructor's stores left**: hill-climb the order
  (about 100 compiles) instead of guessing (func_001ED998).
- **Tried without gain**: `do {} while (0)` to stop constant sharing,
  `__builtin_trap()` for `break 0` (not supported), copying a parameter to a
  local or pinning the copy (the compiler removes it).

Second round, same day (GamMan aligned to 64, then the drafts it moved):

- **Class alignment shows in member addresses.** The game reads
  `m_unk22470[i].m_unk04` as `(this + 0x34) + (0x22440 + i * 0x30)`: the array
  offset is cut at a multiple of the class's alignment (0x22440 = 64 * 0x891)
  and the rest goes to the base. An odd "one element earlier" base is a hint
  to try `ALIGNED(64)` (or 16) on the class, not raw offsets. After such a
  change, measure every draft of the includers again: several fell from 13-20
  edits to 2-9 with no other work.
- Destination computed before a float call (`a[i].f = g();`): put the call in
  an inline getter that stores the result in a local and returns it.
- `a = b = c = 0.0f` keeps 0.0 in a float register; separate stores of 0.0f
  use `$zero`.
- Early `if (x != 7) return 0;` against `if (x == 7) { ... return 1; }
  return 0;`: same test, different layout of the last `return`.
- One `long` for the function, updated in steps (`off = p->x; off += base;
  off += 4;`), separates the 64-bit sum from its truncation.
- An argument with a ternary goes in its own local before the call.
- A constant in a local before `a && b` is loaded ahead of `b`'s field.
- A clamp or min that needs a register of its own: an inline function.
- When a function that held `double` constants becomes C++, delete its
  `INCLUDE_RODATA` lines, or match.py reports `.rodata` too long.

### Third round, 2026-12-21

- **`__builtin_expect` in a draft is a symptom.** Sweeping it over every
  condition of the close drafts (one compile per index for all drafts of a
  file) found where the branch prediction was off; the cause was a missing
  inline getter. `stat->hasDamageFlag(8)` (returns `(word & mask) != 0`)
  gives the delay slots, the `andi`/`sltu` pair of bit 0 and the shared
  `addiu base, 0x3EC` with no hint. Look for the class's getter first; it
  closed six functions in unk/GotMain, unk/DwfMain and unk/PigMain, three
  of them 1184 bytes.
- Early exits: write `return 0;` in each `if`. A `goto` to one shared exit
  lets the compiler merge the tests and drop reloads the game keeps. The
  opposite case exists: when the game has `bnez` and we get `bnel`, one test
  with `||` is right (gamman func_001C6C38).
- Repeated tails: write them twice and let gcc merge them (func_001A92A0,
  live of AtkWait2D). Which copy survives gives the order of the branches in
  the source (pad of Run2D).
- `break` to one `return result` at the end keeps `result` in its register;
  `return result` in the middle turns it into the constant.
- `a[i] = f()` evaluates the call first. If the game has the address of
  `a[i]` ready before the call, the call is in a small inline function
  (Eff0 func_0016E92C).
- An address built as `base + (i * size + offset)` (`sll`, `addiu`, `addu`)
  comes from an array element used twice as an lvalue, as in `a[i] += x`.
- A local declared at its call instead of at the top can swap two saved
  registers (`int r1 = f(...)`, DwfMain func_0015CF30).
- A copy loop: `do {} while (n-- != 0)` with `n` declared between the two
  pointers gives the game's order of the three setups (HfmMain func_00145A10).
- Two accesses to one global object: take both through the same getter
  (`getDogActor(&D_006FBD80, id)`), never one of them through the symbol of
  the inner array, so that they share the `lui` (TskMoveTypeGen func_001EBDE8).
- A do/while with hand-made "next" variables is a plain `for` with `index++`
  at the end (MnuDiary func_0019BD6C); the last store of a repeated constant
  is moved up by the scheduler, so write it last (GrgMain func_00153E40).
- A clamp left as `beql` + `bltzl` (no `movz`/`movn`): two `if`s that reach
  one shared `v = 0`, by a `goto` into the second. If-conversion turns the
  separate assignments into conditional moves (vfunc_05 of MrtMain, ClrMain).
- A dead second test of a call's result (`beqz v1` twice): an inline helper
  tests it, acts and returns it; the caller tests again (FshOutAppear 03).
- `daddu tN,a0` at the start of a leaf function: its body is an inlined helper
  (EffLight2 func_00174D14).
- `if (x < N) return 0; return 1;` ends in `sltiu v0,v0,1`; `return x >= N`
  in `xori v0,v0,1` (sprman func_0018BB28).
- `for (...) if (hit) { store; break; }` and the same with `return` rotate the
  loop differently; try both (MnuPBook func_00194688).
- `prev = f(prev)` in one variable and the source byte read again at each use:
  the `daddu` copy before a `bne` (001BE2CC func_001BEA18).
- Open: 128-bit copies through `$a2` with the address in a register
  (`addiu v1,s0,0x90; lq a2,0(v1); sq a2,0(s1)`) look like an SDK inline-asm
  vector copy. Neither a struct copy nor PS2_REG pins gave them in TskMsgMan
  func_001EAB54.

### Fifth round, 2026-12-21

- The place of a float parameter in a signature changes the order of the
  argument copies, though not the registers. `mov.s` and `daddu` swapped before
  a call: move the float in the callee's (or our own) parameter list
  (`collideWall(from, to, radius, hit)`, func_00133D10).
- A free argument register that the function never reads (`a3` skipped, `t1`
  used first) is a live parameter passed on: the callee's prototype lacks an
  argument (func_00183DB0 has four).
- A local pointer to a global scene costs a saved register. Use
  `D_006FBD80.getActor(i)` at each use (func_00169F94).
- Damage flags: `hasDamageFlag(8) && hasDamageFlag(0x10)`, one call per flag;
  flag copies in locals never gave the branches (three DwfOut functions).
- A frame 0x10 or 0x20 larger than ours is unused stack: a longer or an extra
  local array (func_00161E74, func_00161F28).
- `x -= y` on vectors through an inline taking references: the first load goes
  through the base register (func_00127558).
- Saved registers swapped between a counter and a constant: change how many
  times the counter is written (`total += width; total += step` with one
  `step` local; 001BE2CC func_001C02F8).
- `beql` where the game has `beq` with a constant in the slot: assign the
  constant before the test (`width = 0xA; if (c != mid) width = f();`).
- `bnel` to the loop end against `beql` plus `b`: a `cond ? a : b` test, with
  the simple side computed before it (func_0013B2AC).
- `(p->arr + j)->x` and `p->arr[j].x` add their terms in the other order
  (func_0013AD24); so do `m[i][k]` and `m[i].k`.
- A pinned cursor that starts as a parameter: reuse the parameter itself
  (EffBreath2Prim 08).
- `xori; bnez` is a comparison kept in an int before other stores
  (func_001D0EFC, still open by one `swc1`).
- A draft held together by register pins and doubleword copies: throw it away
  and write plain struct copies in source order plus an aggregate initialiser
  (`EffVec4A8 c = { 1.0f, 1.0f, 1.0f, a };`). func_001733CC lost 18 pins.
- An empty destructor loop (`for (p = begin; p != end; ++p) p->~T();`) is kept
  by 2.96, with `nop`s; no asm barrier is needed (gamman func_001C845C). When
  only store order is left, try every order of the four or five statements.
- `((x >> n) & 1) != 0` on a short drops an `andi 0xFFFF`; a float local
  stored once after the if/else swaps registers against a store in each
  branch (MnuPBook func_00195430).
- Open: struct copies from a pointer derived from an argument are hoisted
  (all `ld` first), from a pointer loaded from memory they stay in `ld`/`sd`
  pairs. The game has pairs with an argument-based pointer in func_00141184.
- Many variants per compile: put N renamed copies of the function in one
  source and score each symbol of the object. 5040 orders of seven stores
  took 35 s (func_0014FEBC); one compile per variant does about 20 a minute.
  Exhaust the orders of a store block before reaching for register pins.
- `x = p ? p->f() : 0` and `x = 0; if (p) x = p->f();` are different code for
  CSE: after the second, values loaded before the `if` are reused; after the
  conditional they are loaded again (gamman func_001CED18, 1488 bytes).
- An empty counted loop is unrolled by four; its start constant gives the
  count (0x167 is 0x169 turns, func_001D68A0). A constant kept in a local
  (`int one = 1;`) keeps its register across a chain of compares.
- Write pi as 3.14159265358979323846: 2.96 rounds 3.141592653589793 to
  another double, which shows only in .rodata.
- A vector with a repeated value is `float r = v; T s = { r, r, 1.0f, 1.0f };
  out = s;`, not member stores (EffCloud1__vfunc_08).
- Drafts (`#ifdef NON_MATCHING`) can see other member types than the matched
  build (MagScene::m_unk29540). Try the variant in the real build too.

### Seventh round (2026-12-22, coordinator)

- The menus keep two arrays side by side, `m_cursor[n]` and `m_max[n]`, of the
  same length; a lone field after a short `m_max` (`+0x4DB4`, `+0x2C`) is one
  of its entries. A scrolled list uses two index variables (`menu = 1`,
  `scroll = 3`). Drafts with `int *cursor = &m_cursor[1]` or pins came down to
  0 with this in ten functions (mnusvld, mnudlg, 001A6830, MnuDiary).
- `m_cursor[menu]` with `int menu = 1;` keeps `self+4` apart from the
  offset; `m_cursor[1]` folds. Seen all over `mnu/mnusvld`.
- A float parameter declared before an int one takes the same registers but
  changes the order the arguments are loaded in: try it on near misses.
- `if (x >= 13 && x < 17)` folds to one unsigned compare; two signed
  compares are a `switch` with four consecutive cases.
- A closing call written in both arms (cross-jump merges it) keeps its
  arguments apart; an index passed to an inline is not folded into the offset.
- `slots[n]` then `slots[n++]` in the next statement; `(len = a - p) < b - p`.
- `if (slot == 0xC) { end = 0xC; } else {...}` keeps the compared constant
  in its own register.
- Empty loops of two are unrolled away; they survive when their body held a
  condition that was compiled out.
- `bool empty() const` gives a branch-likely that `size() != 0` does not.

### Eighth round (2026-12-22, coordinator; the item menu, unk/001A6830)

- **Which argument move goes first.** Between moves of equal priority the
  scheduler takes the one with more dependents in its basic block: the call,
  every later call (it clobbers the register), the next insn that sets the
  register again (the count ends there) and the closing jump. Then source
  order. So `a2 = v0` goes before `a1 = 0x49` only when enough calls follow
  before the block ends. Count them in the `.sched2` dump before trying
  variants; what the source cannot change may need a pin.
- **`&arg0->m_rpk[0]` or a local `rpk`?** Passing the address in every arm
  makes gcse hoist it (a fresh `addiu` before the branch) and puts its move
  first; a shared local is propagated from the previous block. func_001B4488
  went from 117 differing instructions to 13 with this alone, func_001B05EC
  and func_001AFF5C closed with it.
- Hoisted expressions come out in the order they first appear in the
  *function*: declare the pointer after the table read in the first arm.
- Large drafts: compare first with the saved registers masked. The swaps of a
  1500-instruction function vanished when the last structural
  differences were fixed.
- A helper that calls and then sets the flag, used in both arms of an `if`,
  is merged by cross-jump with a fresh `li 1` after the join.
- An inline `(pad, mask)` test keeps `x & 0x10 || x & 0x40` as two tests; the
  bare expression folds them into one mask.
- `itemSprXyz(rpk, no, p.x, p.y, p.z)` loads the three values, then stores; a
  pointer argument interleaves loads and stores.
- `&m_cursor[0]` kept in a register comes from `int list = 0;` as the index.
- `case 1: frames = 10;` (repeating the initial value) gives the switch tree
  its third test; a loop counter shared by two loops sits at function scope.
- Case order in the source decides the order of the blocks.
- A wrong last digit of a double shows in .rodata: write `n * PI / 8.0`.

### Ninth round (2026-12-22, coordinator): the item, title and option menus

- **Constant index at the top.** `int page = 5;` beside `int result = 0;`, used
  only as `self->m_cursor[page]`, keeps `li` + `addu` (func_001AB04C); folded
  indexes never do.
- **`int &value = cursor[n];`** keeps the element's address in its own register
  (`addiu a1,a1,8; lw 0(a1)`); `cursor[n]` folds it into the offset. One
  reference per switch arm (func_001AC5B0).
- **What -Os gcse shares and what it does not.** It replaces an address only if
  exactly one earlier computation reaches the use. When the game computes
  `self + 0x7D0` or a `%hi` again after a switch, one arm computed it too:
  write `&self->m_rpk` afresh in that arm instead of using the shared variable.
  Code hoisting then puts the new copy before the next switch if every path
  needs it (func_001ABB58: 142 -> 0 with four such uses).
- **`ASM_NOTHROW` is for functions of the same file.** On an external function
  it is wrong and turns `bnel`/`beql` with a slot stolen from the target into
  `bnez`/`beqz` (func_001A98FC, func_001B099C). If a draft matches with
  `-DNON_MATCHING` and not without it, look here first: the macro is empty there.
- **Use the class's inline test.** `D_007812C0.chkSysFlg2(0x400)` fills the
  delay slot from the branch target, the open-coded mask from the fall-through
  (func_001AC5B0's last two instructions).
- **strcpy of a literal** is expanded inline; passed through an inline
  function's `const char *` parameter it stays a call.
- **Dead tests leave constants behind.** `if (x == three || x == four) {}` with
  both constants in locals gives the two `li` in the prologue. A dead
  assignment under a long `||` loses its last test and keeps the operands of
  the one before (func_001B113C).
- **`do { ... } while (0)`** round a function's tail makes loop.c hoist its
  constants and `%hi`s before an earlier `if` (func_001B1CD4).
- **A store repeated in both arms** keeps the branches; one store of a ternary
  becomes `movn`/`movz` (func_001B5C20).
- **Data after a jump table** that starts on 16 needs its line in
  `config/rodata_align_manual.tsv`, and a new `configure.py` run.
- `nds.sh`-style diffs hide `bnez` against `bnel`: end with `match.py`.

### Tenth round (2026-12-22, coordinator): the stock menu, unk/MnuDiary (11.6 KB in one sitting)

- **Named indexes at the top of the function, everywhere.** The menus index
  their cursors with constants declared first: `int row = 1; int have = 2;
  int list = 3;`, then `self->m_cursor[have]`. cse cannot fold the constant
  outside the first block, so gcse sees `cursor + 8` where a literal index
  gives `self + 0xC`, and the whole function changes: where addresses are
  recomputed, what lives in a saved register, even which `1` a store reuses.
  func_0019FBC8 went 117 -> 53 with `have` and 28 -> 0 with `row`;
  func_0019E474 (5.7 KB) from 2,051 lines of diff to 91 with the three. In a
  menu function that looks right but keeps addresses in the wrong registers,
  try this before anything else. func_0019BD6C (`int page = 1`) was the clue.
- **Element accessors returning a reference** (`int &cursor(self, no)`) keep
  `&m_cursor[no]` in a register when it is used more than once; a plain
  `cursor[no]` folds it into the offset.
- **gcse -Os in gcc's own words** (gcse.c, 3.0.4): an expression is replaced
  by an earlier one only if a single computation reaches it; hoisting takes an
  expression up to a block when two or more blocks below compute it and every
  path needs it, and once one expression is hoisted into a block, all the
  other very busy ones go with it. So a constant hoisted to the prologue may
  be there because of another expression.
- **An address computed twice in a block** (once through a local pointer, once
  afresh) makes two computations reach the later blocks, which then compute
  their own (func_0019CF48).
- **Arms that must not share a load**: `f(&self->m_rpk, n)` in each arm gives
  each its own pointer, so gcse does not hoist the table's load above the
  branch; `rpk` in both arms does (func_0019E474's last test).
- **Three separate tests with the same body** (`if (a) f(3); else if (b) f(3);
  else if (c) f(3);`) are cross-jumped into one, but the labels they leave cut
  the block for cse; one `if (a || b || c)` does not.
- A constant assigned after the calls it does not affect (`changed = 1;` last)
  changes only the scheduler's dependent counts: try its position when two
  argument moves are swapped.

- **Fresh `&self->m_rpk` in each call, or in one arm, instead of a local
  pointer** settled the saved registers of func_0019A824, func_0019E010 and
  func_0019B020: in a file with this pattern, try every mix of the two forms
  (2^calls variants, one batch).
- **An `if` whose two arms are the same store** (`if (high == 0) {t[0] = ' ';}
  else {t[0] = ' ';}`) leaves no branch in the code, the arms are merged at the
  very end, but its label cuts cse and gcse: the later blocks compute their
  addresses again (func_0019DCBC, 59 -> 4). Suspect it when the code after a
  store recomputes what the block before has in registers and nothing in the
  asm explains the cut.
- **Sprite and index numbers declared inside each arm** (`int num = i + 0x59;`
  twice) give each arm its own pseudo; declared above, `num * 4` is hoisted
  (func_0019B384, 66 -> 23). `i + 0x59` written again in one call: 23 -> 7.
- **Order of hoisted expressions = order of first use in the whole function.**
  `it + 1` and `i + 1` hoisted in the third loop swapped stack slots because of
  the *first* loop's `it++, i++`.
- **A named constant for one store** (`int uid = 0xA00;` at the top) keeps the
  constant in its register from the start of the block: closed two swapped
  stores that no order of the statements could (func_0019B020).

### Eleventh round (2026-12-22, coordinator): reading global.c's order

- **The allocation order is arithmetic; do it before trying variants.** A
  pseudo's priority is `floor(log2(refs)) * refs / live`, both printed in the
  `.lreg` dump ("used N times across M insns"); the order is on `regs to
  allocate` in `.greg`. When only two registers are swapped, write down which
  pseudo must come first and by how many references or insns it misses. That
  gives the shape: func_001A0BE4 needed one reference less on `i` (18 -> 17),
  func_0019B7F4 two copies of a block instead of three.
- **Dead code left by copy and paste still counts.** A counter nobody reads
  leaves no instruction, but cse saw it: it ranks equal registers by their last
  use, so a dead `n++` in a later loop (func_001A0BE4) or a dead `dirty |= 1`
  (func_001A8D44) decides which register stands for a shared 0 or 1. When a
  sibling loop or function keeps a counter, keep it in the copy too.
- **One loop variable for all loops, or one each?** Shared variables add their
  references; a loop's own `int i` starts from zero. Both change the order.
- **`return 1` in each arm** keeps a label before the last test, so jump does
  not turn `if (x == 2) return 0; return 1;` into sltu (func_00198318).
- **Base pointer first.** `words = f(); words[no >> 5] &= ~bit;` and
  `f()[no >> 5] &= ~bit;` differ in which register takes the sum
  (MnuDiary__vfunc_05).

### Twelfth round (2026-12-22, coordinator): how reorg picks a branch's slot

- **The 40 % / 50 % rule.** Every conditional jump gets a REG_BR_PROB note:
  `==` a constant 3999, `!=` 6001, and exactly 5000 when the jump tests a
  stored truth value (a `bool` local, an inline that returns `x != 0`). From
  5000 up reorg looks for the slot in the *target* first, below it in the
  fall-through. So a game branch whose slot is the target's first
  instruction (`beql`, or a plain branch that lands one instruction late)
  asks for `bool b = <test>; if (b)` or an inline test
  (func_0018F0EC, `MagGameFlags::chkFlag` in MnuMap__vfunc_06). The slot is
  the only difference `nds`-style diffs without branch offsets can miss:
  confirm with match.py.
- **A `jal` slot holding an indexed load of a table** (`lui; addu; jal; lw`)
  is filled by the assembler, and only when the table is *defined* earlier
  in the same file. Blocked while the file's .data is asm (func_00191DC8,
  func_0011DD40).
- **Constants loaded early tell how they were computed.** 244.0 in a saved
  register one call before its use is `(232.0f + q.m_h)` folded, found again
  by cse. Write texture coordinates in pixels: `(x + w) / 512.0f`
  (MnuMap__vfunc_06, all 2256 bytes at once).
- **Pointer and index copied for every access** = a small inline per access
  taking `&p->m_member` and the index; a value `or`ed from the tested
  register is that inline's argument (func_001920C4).
- **`for (;;)` rotates only when its exit test is near the top**: stmt.c looks
  about 30 insns ahead, and inline accessors push the test out of reach
  (func_001A09B8).
- **`x = 0.0f;` one statement each** on a struct in memory stores `$zero`; a
  chain `a = b = 0.0f` keeps the value in an FP register.
- **A string nothing refers to** in .rodata is a branch on a constant:
  `if (0)` still emits its strings (MnuDiary__vfunc_05).
- **`(n * 88 + n + 1) * 2`** gives shifts where `n * 178 + 2` gives `mult`.
- **A call to a function compiled earlier in the file** is known not to
  throw. A delay slot the game leaves empty there is evidence of a file
  boundary between the two (MnuMap::exec / func_00193A1C).
- **`lq $6, 0(src)` / `sq $6, 0(dst)`** is the SDK's sceVu0CopyVector, inline
  asm that also orders the instructions around it. 24 functions have it; none
  can match without it (func_001949BC is exact with it).

### Thirteenth round (2026-12-22, coordinator): long straight functions and cse's flush

From unk/001B64C4 (func_001B69D0: 14,800 bytes, about 150 sprites in a row).

- **cse forgets everything about every 1000 insns of one path** (both cse
  passes, each with its own count of the RTL it is given). In a very long
  straight function the flush is visible: a pointer or a constant suddenly
  moves to another register though nothing in the source changed. Where it
  falls depends on how many RTL insns each inline helper expands to (dump
  `02.jump`, count per call): naming the result (`int *kept = ...; return
  kept;`) is one insn more than returning the expression; a nested inline,
  one or two more. Count, move the flush to where the game's is, and
  hundreds of differences go at once.
- **regmove undoes a pointer copy** when the old pointer dies later in the
  same block: all its uses are renamed to the copy. If the game still uses
  the old register after `daddu new,old`, the copy was written after those
  uses (the scheduler moved it up, even over a call).
- A helper that saves a value and **returns** the pointer to it, used as
  the call's last argument, reloads the table after the copy and reuses the
  index product; the same with two statements does not.
- An `int` function without a `return` value makes no sibling call at the
  end of a case. If the game has `jal` + `b` where ours has `j`, try it.
- `li` before `lw` = the value is an inline setter's parameter; `lw` before
  `li` = a direct store.
- A test through `inline bool` has a 50 % branch probability, which decides
  whether the delay slot is filled from the target (`beql`) or from below.
- A loop counter declared per loop (`for (int i ...)`) gets a register per
  loop; one shared `i` keeps one for the whole function.
- `&self->m_member` written again after a loop is computed again; a local
  from before the loop is not.
- Converting `this` to a second base as a pointer adds a null check
  (`movn`); as a reference it does not.

### Fourteenth round (2026-12-22/23, coordinator): the last 3 % of the game

Copies and aliases:

- **A register copy that survives** (`lwc1 $f0; ...; mov.s $f24,$f0`): one
  variable was copied, given another value before the copy is read again, and
  read once more late in the function. cse makes the longer-lived original
  the canonical register, copy propagation stops at the reuse, and regmove
  hands the reads left back to the copy. The reuse may be dead code
  (func_001F184C: `ang = side;`). Without the late read the copy is merged.
- **An aggregate initializer** (`Vec a = { p[0], p[1], p[2], 0.0f };`) emits a
  clobber of the struct first. That extra dependence orders the copy's stores
  before the next vector's first store; a helper that returns the struct
  filled member by member does not (func_00207AE8).
- An address kept in an integer (`__PTRDIFF_TYPE__`), or in a pointer that is
  set from two arrays or copied from a parameter, is no alias base: loads and
  stores around it stay in order. A struct whose alias base is unknown is
  copied ld/sd one pair at a time.
- `DogVector v = *src;` is one lq/sq. A struct that is only 4-byte aligned gets
  no ld and no `and` joining; an 8-aligned union member gives ld/sd.

Hoisting and shared registers:

- **`hoist_code` (-Os) counts per basic block, not per expression**: once one
  expression is wanted on several paths, every later one anticipated in that
  block is hoisted too, even if used once. Write the member where it is used
  (`efx.m_pos = arg0->m_unk58;`) instead of a pointer declared at the top.
- cse's canonical register is the one read last in the function; one variable
  reused for unrelated values changes that. Two values in one register with
  disjoint lives are often one variable (loop index, search result, angle).
- Global allocation avoids registers that a lower-priority conflicting pseudo
  prefers; preferences travel along chains of registers that die into each
  other. A pseudo used in two blocks is allocated after all the local ones.
- `hasFlag(8)` leaves the constant 8 in a register that a later `x == 8`
  reuses. A constant used once moves next to its use only when its register
  is seen in more than one block.

Order of statements and branches:

- sched1 ranks by priority, register weight, class against the last insn,
  number of dependents, then source order: a tie in priority is settled by
  whether a value dies there and by how many insns wait for it.
- The same statements in every arm, or duplicated in each arm of an if, raise
  the reference counts before cross-jumping removes them; a store repeated in
  each arm is not the same as one after the join.
- An early `return` before a `for` stops its rotation; a loop written with goto
  is not rotated; `do { f(); } while (0);` stops a sibling call.
- A clamp that changes its argument's own register was a macro; the one that
  copies was an inline.
- `if (x) a = 200; else a = 300;` and the ternary differ (branch or movz).

Data:

- This compiler truncates float literals (3.1415926f is 0x40490FDA).
- `extern const T name[N];` at the top and the table later in the file puts it
  where the game has it. Uninitialised globals go to .data, only statics to
  .bss.

Still open: in three functions (func_001EF888, func_00144AE0, func_00182C08)
the game keeps only the `%hi` of an address in a saved register and rebuilds
the `%lo`. cse1 can be blocked, cse2 then merges it again; no source form
found keeps both apart. `tools/la_force.py` shows it is not a refused address.

### Fifteenth round (2026-12-23, coordinator): merged arms, preferences and spills

- **An `if` choosing between two constants that is still a branch** (ours
  becomes `movn`/`movz`), followed by one `movn x, zero, flag` in the next
  call's delay slot: both arms end with the same second choice, each its own
  ternary: `base = flag ? 0 : 0xE00;` / `base = flag ? 0 : 0x12C0;`. The two
  `movn` are merged after reload, too late to convert the branch. Nothing
  after the `if` is duplicated, even when values of the code below it (`w +
  15`, `h < 0`) are computed above the branch: the scheduler moves them up
  from the block that always follows (func_001812A8).
- **Two arms share only the `lui` of an address** (ours computes the whole
  address above the branch) when the same constant is both compared and
  passed. func_001853CC, its twin with another number, matched at once; with
  the 1 of `arg1 == 1` equal to the channel number, an empty
  `do { } while (0)` (a compiled-out macro) in the first arm keeps the two
  apart. Test for it by changing one of the constants (func_00185594).
- **Which copy of the code the allocator saw** can be read from the saved
  registers: priority is floor_log2(refs) * refs / length. Work out what each
  hypothesis (one copy or two) gives before writing variants.
- **A load nobody uses, right before a call** is a condition with two equal
  arms. They are merged after reload, so the compare goes and its load
  stays (usually in the call's delay slot). Write both arms out. With a
  condition already in a register nothing at all is left (func_001ADCD8).
- **A delay slot filled from the fall-through where ours takes the branch
  target** (or `beql` for `beq`): reorg treats every register as live at a
  label it cannot place in a basic block, i.e. one made after reload. Look
  for merged code, or for a register assignment that keeps `$2` live there.
- **`move` from an equal register where the game recomputes**
  (`sll $2,$4,2`): post-reload cse forgets values at a label. Empty extra
  `case`s leave such a label in a switch's test tree (func_002107AC).
- **A value in `$5` instead of `$3`**: global-alloc's first pass avoids the
  registers that a conflicting pseudo still to be allocated prefers. Read
  `N conflicts` and `N preferences` in the greg dump, find who prefers the
  missing register, and change that variable's life. Here one pointer
  declared before the switch and shared by three cases (func_0013CAF0).
- **"Frame struct" members in a draft are spilled locals.** When $16-$23
  and $30 are all used, a variable stored once and reloaded from the stack
  is a plain local. Rewriting it so removed ten pins (func_001FAE14).
- **A flag test repeated in both arms and not hoisted** goes through an
  inline bool, `(flg & bits) != 0`: a plain `flg & 0x400` in each arm is one
  expression to gcse, which moves it above the branch.
- **A table's last access with its own `lui $at`** (no shared %hi) indexes
  from the field: `*(&tab[0].m_id + i * 2)` (func_0012CF3C, 29 edits to 3).
- **A table's %hi copied to another register before a loop** (`lui $2; move $7,$2`)
  is a copy cse2 did not merge: an empty `do { } while (0);` after the `if`
  inside the loop stops it (func_0012CF3C, 3 edits to 0). The hint came from
  `tools/flag_sweep.py`: `-fno-rerun-cse-after-loop` alone matched it. Read
  such a lead as "this pass did nothing here" and look for the source reason;
  it is not a flag to adopt.
- **`slt; daddu d,a; movn d,b` against ours `slt; daddu d,b; movz d,a`** (which
  operand of a minimum is copied): regmove copies an operand that outlives the
  move. An inline min that ends `a = r; return a;` after an `if`/`else`, not a
  ternary, gives the game's form (func_0013DFE0, 2 edits to 0).
- **A loop test that recomputes an invariant (`limit + 2`) every pass** is not
  a `goto` loop: jump copies the test above the loop, gcse then reuses the
  first `limit + 2`, unless the loop reads a copy (`int end = limit;`). The two
  tests merge again after reload, so nothing shows, but their temporaries
  change local-alloc's order in the block before the loop, which here also
  fixed a swapped `$2`/`$3` (func_00195A34, 2 edits to 0). With two free
  registers swapped just before a loop, count the block's quantities first.
- **Brute force is cheap when the variants share one compile.** A compile costs
  about 4 s however many copies of a small function it holds: 3,772 forms of
  func_0017FAC4 (all orders of its declarations x an empty run-once statement
  at each place x the `if` test in a variable) took 100 s and 165 matched.
  The game's: the test in a `bool` before the barrier, the low mask after it.
- **A pointer copied in a chain, each access through the previous copy**
  (`daddu $6,$3; lw 0x18($3); daddu $7,$6; lw 0x1C($6); ...`, func_00214BCC):
  no pointer in the source. The index is written in full at every access,
  `table[i].m_r[6]`, `table[i].m_r[7]`, on a table declared with its real element
  type. A cast of the table (`((T *)table)[i]`) folds the field's offset into the
  base instead (`table+0x18`). Find the idiom's other uses by scanning the
  binary for it: three solved functions had it and showed the source form.
- **A load that has to stay after a struct copy's stores, before a call**
  (func_00172934, `f(getScene(), (float *)&copy, n)`): put the address argument
  in a variable first (`float *color = (float *)&copy;`). 18 edits to 0; found by
  random composition of small edits (argument in a temporary, statement orders,
  empty run-once statements) in 25 s, about 450 variants.
- **Only the order of loads and stores differs, and the function reads a table
  in `.rodata`: declare the table `const`.** A read of a `const` object is
  unchanging for the scheduler, so it no longer ties with the other loads. It
  gave func_00166F50 and func_001670DC at once, after about 15,000 statement
  orders had given nothing. Check every `extern` table by its address first.
- **`memset` of only the first member, then the other fields, then a struct
  copy**: a brace initialiser, `T user = { { 0 }, { x, y, z, w }, 1.0f, 1, 1 };`
  (renderPreMain of EffWater1). GCC clears the zeroed array with `memset` and
  builds the object in a temporary. A draft that spells the memset, the fields
  and the copy keeps a register tie wrong that no reordering fixes. All members
  need an initialiser, so padding must come from the alignment, not a `pad` field.
- **sched1 breaks ties by register weight, then by order.** An insn that
  kills a register goes before one that does not; two swapped insns often
  mean that the operand is still needed later in the original.
- **Two registers swapped between two variables**: allocation order follows
  the number of uses. Assign in every arm instead of once after them.

- **One `case` recomputes what cse knows in its siblings** (a copy of an
  argument still in `$a0`, a global's address already in a saved register):
  cse follows a jump only to a label right after a barrier. A loop note in
  between stops it, so the *previous* case ends in a loop: `do { return
  f(x); } while (0);`, a macro (func_00144AE0, both cases at once).
- **A long run of constant stores**: which constants sit in the saved
  registers gives the order of the source's blocks (func_00187788).

- **Loops that run once are real in this code**, `for (i = 0; i < 1; i++)`
  or `do {} while (0)`, and leave no branch. Signs: a global reloaded or
  only its %hi shared across a call, a constant 1 set in a saved register
  before a call and stored after it. Try the loop around every statement
  run: it gave func_00144AE0 and func_00182C08, and took func_001EF888
  from 13 edits to 4.

Sweeps: when the statement order is already the structure's order, moving
statements does not help (913 orders of func_001670DC, none closer).

- **Two adjacent insns swapped at the start of a block: look at how the block
  ends** (`func_001F3D98`). sched2 breaks ties by the number of dependents,
  and a jump followed by a barrier depends on every insn of its block. A
  `case` with its own `return 1;` (load first) therefore orders differently
  from one that falls into the shared `return 1;` (`lui` first). The two
  copies of the tail are cross-jumped afterwards, so the final code hides
  which arm owned the return. Try moving the shared `case N: return 1;` to
  the other arms, one at a time.
- **A constant kept apart from the `addu` that uses it** (`func_001ADCD8`,
  `li v1,4; addu; lw 0(v0)`): combine folds this inside one basic block,
  whatever the pins. It cannot across blocks, so set the constant in every
  `case` that reaches the shared code and use it after the `switch`; gcse
  leaves a pinned register alone, and jump2 merges the equal tails back
  into one copy. The tails must be equal insn by insn: a barrier (below)
  keeps the rest of each case out of them.
- **Delay slot filled from the wrong side of a branch**: `REG_BR_PROB` is
  set from the comparison before combine simplifies it. `if (on != 1)`,
  `on` being `bit != 0` in its own statement, gives the same `bnez` as
  `if (!on)` with the opposite prediction.
- **`do { ... } while (0)` is a scheduling barrier** (`func_001EF888`,
  `func_001F0434`): its loop notes stop sched1 from moving anything across
  either end, and it emits no code. When a call's argument set-ups or two
  stores come out in the wrong order, name the arguments (pinned to their
  argument registers), then put a barrier around the statements that must
  stay together. Search the partitions of the statement list instead of
  its permutations: 40-100 variants were enough for both, after thousands
  of failed reorderings. Afterwards drop the pins one by one.
- **A store to a local waits for stores through a parameter**
  (`EffFog2Prim__vfunc_02`): normally the compiler knows a stack array and
  `*arg0` cannot overlap, so it moves the stack stores up. When the game
  keeps them in source order, its base pointer was "unknown":
  `register T *self PS2_REG("$16") = arg0;` after the first call gives that.
  It fixed 11 differences at once, far from the stores as well.
- **Only registers rotate: pin one and split the last expression**
  (`func_001D091C`): with the order right, `PS2_REG` on one variable fixed
  all three registers, and `y - box[4] - 1.0f` had to become two statements.
  Remove pins one at a time afterwards; most were not needed.
- **A call result the game copies to `$5` at once** (`func_00181AB4`): pin
  the result, and also the function pointer loaded after it, or the load
  takes the freed `$2`'s place.
- **The last function of a file** makes the build take `.data`/`.bss` from
  the C++ object. Uninitialised globals go to `.data` in g++ 2.96 (no
  common), so `.bss` needs `static`; define `.data` at the end of the file
  in link order. Wrong starts go in `MANUAL_DATA`/`MANUAL_BSS`
  (`tools/split_files.py`), and `.bss` must have its full size, or every
  later address moves.
- **A box turned round its centre** (`func_00209D4C`): two swapped registers
  went away by writing each corner in one statement
  (`pts[1][0] = c * w + s * -d + x`) instead of naming every product, with
  `/ 2` for the halves and the corners in the order 0, 1, 3, 2. Names given
  to subexpressions are the draft's, not the source's: remove them first.
- **Registers rotated inside one block** (`func_001D091C`):
  local-alloc's priority is floor(log2(refs)) * refs / length. The `.lreg`
  dump gives refs and length per register, so the lengths the game needs can
  be worked out before searching statement orders.
- **A null test the game makes twice.** `T *p = (T *)alloc(n); if (p) {..}`
  followed by an assert on `p` is threaded into one branch. When the game
  tests twice, the first test is on another variable: the allocator's own
  return value (`int mem = alloc(n); T *p = (T *)mem; if (mem) {..}`)
  (snd/unitque func_001830FC).
- **`&global` and a large member offset kept apart** (`lui/addiu` of the
  global, then `lui $at/ori/addu`): the global's address came from an inline
  accessor or a local pointer. `global.m_member.f()` folds both into one
  relocation (unk/00216690).
- **An array index the loop walks as a byte offset** (`addiu $t1,$zero,0x1C;
  addu; addiu 4`), while a constant start value leaves `sll` in the loop:
  the start value was an expression (`10 - keep`) that only folds later
  (debug/mimu_debug func_00215E1C).
- **`beql` where every form of the source gives `beqz`** (or the reverse):
  look at the calls after the branch. Once g++ 2.96 has compiled a function,
  later calls to it in the same file cannot throw, and the delay-slot pass
  sees other registers live. If renaming the callee's definition in a copy of
  the file makes the caller match, the two were in different files: look for
  the boundary. RTTI names of a shared base (`8CmnITask`) are written once a
  file, at the end of its .rodata, so each copy marks a file's end
  (func_001F2F0C, which split unk/TskMsgMan from unk/TskMoveTypeGen).
- **Two argument moves in the wrong order**: sched1 puts first the one whose
  pseudo dies there. If the game has the other order, that pseudo was used
  later in the source, even when no later use is visible: a store of the
  value already in memory lives through sched1 and is deleted by reload
  (func_001377F0, where the original statement is unknown and a marked filler stands in).
- **Assert texts with no assert in the code** name an inline method: "c" and
  "r" next to "dog/dogmodel.h" in .rodata were `ASSERT(c); ASSERT(r);` on
  addresses of locals, folded away, so the caller used
  `DogModel::copyClipSphere`. Read the strings around a function first.
- **Effect arguments take 0x80 bytes of stack** whatever the effect's own
  fields need (EffBreath1Param, EffMuzzleFlash1Param): a frame 0x60 too
  small before a func_00176CC8 call is this.

## What closed each blocker kind (commit log, 2026-11-24 to 12-13)

Compiled by a read-only Sonnet pass over the `Technique:` (889) and
`Blocker:` lines (`tools/techniques.py`). Only 22 Blocker -> later-match
pairs exist, so most evidence is Technique wording that names the same
symptom; counts are approximate. Open Blockers at the time: ~132 sched,
44 regs, 24 size, 21 bnel, 18 other, 6 align, 4 hi16 (284 of 307 never
matched).

**bnel/beql vs bne (delay slot, branch likely)**
- Early return / range guard instead of nesting (~4; 644eae6f func_001D2ADC).
- `ASM_NOTHROW` on the callees next to the branch: `bnel` -> `bne` with the
  return value in the slot (~3; b5487605 func_001D544C, 6c161a4d).
- Invert the condition, or if/else-if instead of a switch (~4; 0acbaffa,
  aadb40a2 func_001D2E2C: plain `while (it != last)` instead of goto/do-while).
- One shared `return K` for two failures (cdee0bb6 func_001BEDC0).
- Wanting `beql`: inline predicate returning a ternary, `if (x) ... else ++pc`,
  or a switch with only cases 0 and 1 (~4; 5e5246b9, b33e79f0, c3a54fe3).
- Fill a `jal` slot by ordering the stores before the call (~6; 191e1eb8).

**Registers ($v0/$v1, $sN, $fN)**
- Name and type the objects (typed struct/array/inline helper, not offsets)
  (~15; d2ce35e7, 9cd3a2ab `D_002EA340[][4]`).
- Declaration/initialisation order for `$f20+` and stack slots (~6;
  c9c5f543: `DogVector delta` before `float rot = 0.0f`).
- Reuse one local (4412254f, 126f4385) or split it into unpinned temporaries
  (a882eedb, bf797e44).
- Fix the callee's real parameter order/types (~4; f7f88977, d74c803e).
- Re-read a member after a store, or bind a base pointer local before the
  loop (~5; f20f1c6a, 7f862343).
- `PS2_REG` pins (~4; counted as matches, owner's policy).

**Instruction order / scheduling (largest open kind)**
- Source store order = asm store order (~25; 89ead4f3, 53b8c9a0).
- Initialise in another order/place: clear `m_hide` before base fields
  (f55eb5e7), live mask after the frame/mode reset (7788a2bf); member
  initialiser list in constructors (TskMsgMan func_001F5244).
- Read order (`m_z`, `m_y`, `m_x`: 88f07669); argument order (d74c803e).
- Index typed arrays instead of pointer arithmetic (d74c803e, 876c9d73).
- Take a test into a local `bool` before the next one (94132b79 func_0012FEF8).

**Size off by 1-2 instructions**
- Frame too big/small: declare the variable first or hoist it to function
  scope (afe2c029, 11412012); zero-initialised local buffer instead of a
  global (126f4385).
- Two exits into one shared label (3aa1d958); duplicated tail in both arms
  so the `jal` cross-jumps (3017fe45).
- No named temporary: `ABS_F(wrap(a-b))` as one expression (83028825).
- 16-byte aligned type so `strcpy` uses `lhu/lw` pieces (b9d78fec).
- Separate `if (a<0)` / `if (a>=0x30)` against an unsigned `sltiu` fold (ac4179e5).

**movn/movz vs branch, sltu/xori**
- `if` clamp or inverted ternary for `movn` (1cda10aa, e3c20aee); `(short)`
  ternary against `movz` (f866920e); `(signed char)` cast for `movz` (0b5b84ef).
- Pre-initialise `no = -1`, then if/else-if: double `movn` (1e9411ed).
- `== 0` compare against a stray `xori` (8d034c75); int temp
  `int more = ++t < n; done = (more == 0);` gives `sltiu` (5c0af3ca, NM).
- Inline predicate for a missing `sltu` (99cc4dfb).

**Relocations / call target / %hi**
- Address in separate locals (bf797e44, c9baa212); typed members instead of
  a raw pointer (c44296b5).
- Check the symbol table first: `main` only needed `__main` named in
  `config/symbol_addrs_manual.txt` (ac21113d).
- `.rodata` order: literals shared through the same header; real literals in
  first-use order instead of `INCLUDE_RODATA` (3f051262, 83028825).

**No known fix yet (stop early, flag for Duet/Astra)**
- `bnel` where the game has `bnez` (or the reverse) in loop latches (31 open).
- Hoisting `%hi(D)` into `$sN` or not (21 open; the `D_006FBD80+0x2920` fold).
  Before rewriting the C, check whether it is a refused address ("Host heap
  addresses" below: `match.py --compiler ee-gcc2.96-rejsym`, `la_force.py`).
- `slt`+`movz` where the game has `beql`/`bltzl` (MrtMain__vfunc_05, NorMain__vfunc_07).
- Right frame size, wrong spilled value (18 open; func_001D6078).
- Stack temporaries in the `GamList` iterator path (func_001C8A28, func_001CBA0C).
- VU0 transposes stay `INCLUDE_ASM` by policy.

## Data (.rodata)

- A string or float literal goes to `.rodata` when the first function using
  it is compiled, in first-use order. A string the asm still uses stays an
  `INCLUDE_RODATA`: refer to its `D_` symbol (`ASSERT_S`, `ASSERT_FILE`).
- Alignment, measured on ee-gcc 2.96 -Os with `-S` (2026-11-23): every
  string literal (any length, 8 to 32 bytes tried), every named array
  (char, short, int, float, double) and struct goes `.align 3` (8 bytes):
  the R5900's word is 64 bits. Jump tables go `.align 4` (16). In the game
  the assert file-name strings sit 76 times at 0 mod 16 and 66 times at 8
  mod 16: no 16 rule for strings; a 16-aligned one has something else
  before it (game/gamsnd: 12 zero bytes after its jump table).
- When a function MATCHes but its object's .rodata does not, an
  INCLUDE_RODATA piece after it usually needs splat's `.align` raised:
  `tools/rodata_align_fix.py <file> <func>` finds it and writes
  `config/rodata_align_manual.tsv` (merge by hand: config/).

## Not allowed as a fix

Inline asm with instructions, `.word`, `volatile` added only to pin an
access, and raw address casts where the game used a symbol (`&D_...`).

## Our compiler is the stock decompme ee-gcc2.96 (2026-11-23)

One exception since 2026-12-15: 15 bytes of cc1plus are patched in the image
("Host heap addresses" below).

Use `operator delete(p)` for C++ deallocation. A manual
`extern "C" void __builtin_delete(void *);` can corrupt the C++ declaration
the compiler's garbage collector marks: large files crash in `lang_mark_tree`
although a small probe compiles. `operator delete` emits the same call without
the conflicting declaration (unk/0018BD94, 2026-11-29).

docker/Dockerfile downloads `ee-gcc2.96.tar.xz` from decompme/compilers
(cc1 "2.96-ee-001003-1"). decomp-compat-kit (LinuxJessi; Xenosaga, `-O2`)
byte-patches that cc1 to match Xenosaga's retail code (literal rounding,
loop padding, LO_SUM alias, gcse, extendqidi2). Rule of Rose does not need
the literal patch: stock cc1 truncates decimal float literals (0.1f ->
0x3DCCCCCC, 0.3f -> 0x3E999999) and the game has exactly those (4 each,
never the rounded 0x3DCCCCCD / 0x3E99999A); test in
notes/research/float_literal_test_2026-11-23.cpp. The other patches are
unmeasured here; hundreds of functions match with the stock cc1.
Measured 2026-11-23 with tools/order_probe.py on the 40 "order" near misses
that compile: no global load (R_MIPS_LO16) is ever ordered differently from
a store, in either direction; the 35 load/store pairs that differ are other
loads, split 15 game-first / 20 ours-first. So nothing points to Xenosaga's
A3 (LO_SUM alias) fix: an "order" near miss here is a source-order or
temporary problem, not a compiler build.

## Host heap addresses (2026-12-15, task 24)

**Symptom.** A function changes although nothing it uses changed: a member
renamed in a header, an `extern` added, a longer `-include` path, another
machine. What changes is always the same choice: `lw $2,%lo(sym+off)($3)`
(folded) against `lui`/`addiu`/`addu` and a plain `lw`, often with the
`%hi` hoisted into an `$sN`. Task 16's "interning" and the stock
compiler's 4 NON_MATCHING differences between hosts were this.

**Cause.** `mips_legitimate_address_p` accepts `(plus reg CONSTANT)` only if
`!TARGET_64BIT || INTVAL (xplus1) > 0`. The R5900 is TARGET_64BIT, so
INTVAL reads 8 bytes. On an i386 host every rtx field is 8 bytes (an
rtunion with a `long long`); a SYMBOL_REF, CONST, HIGH or LABEL_REF keeps a
4-byte pointer there, and the upper 4 bytes are whatever the GGC page held
before (`rtx_alloc` clears only the header). When that stale word is
negative the address is refused and combine does not fold it. It is an old
pointer (negative on a 64-bit host, where a 32-bit process maps near
0xF7000000) or the high word of an old negative CONST_INT. Which word lands
where follows the file's whole allocation history: every identifier and
every byte of a path the compiler interns.

**Fix in the image.** docker/eegcc296_heapfix.py makes every xplus1 but a
CONST_INT legal, as SCE's hosts did (heap below 0x80000000, fresh pages
zero). Measured on main e2d222c7: matched code needs "legal" (refusing
SYMBOL_REF/CONST/HIGH changes 157 matched functions, refusing all non-
CONST_INT 256; none needs a refusal); the normal build is unchanged; 4
NON_MATCHING functions change (func_001C2F50, func_0020A368, func_001AF5E0,
func_0019DCBC). With the fix, 16 random header pads change nothing; with
the stock compiler every pad changed 2-10 functions and 4 of 16 changed
matched code. `setarch -L -R` (low addresses) is not enough: one pad still
changed func_0018B2BC through a stale 0xffffffff.

**What it means for matching.** Header text carries no fingerprint of the
original headers: with the fixed compiler it cannot change codegen. Do not
rename, reorder or pad headers to move a near miss. The one thing the
original compiler may still have done is refuse an address when an old
negative CONST_INT's high word sat under it: rare (one case in 16 pads),
and not reproducible from source.

**Guard.** `tools/dock python3 tools/heap_canary.py` compiles the canary
files with and without unused-declaration pads, both modes, and fails on
any difference (`--all`: every file; `--compiler ee-gcc2.96-stock` shows it
failing). Run it after any change to the image or the compiler.

**Diagnostic for "hoisted %hi" near misses.** The image keeps
ee-gcc2.96-stock, -rejsym (SYMBOL_REF/CONST/HIGH refused), -rejall (all but
CONST_INT refused) and -force (refuses what a spec names):

    tools/.venv/bin/python tools/match.py unk/001693A4 --compiler ee-gcc2.96-rejsym
    tools/.venv/bin/python tools/la_force.py list unk/001693A4 func_00169F94 --nm
    tools/.venv/bin/python tools/la_force.py try  unk/001693A4 func_00169F94 --nm

If a function matches only with a refusal, the original compiler refused
that address: keep the function NON_MATCHING with a comment naming the
symbol and this section; no C change reproduces it.
