# Decompiling a file

The loop for turning one original source file back into matching C++,
one function at a time.

## 1. Pick a file and start it

`config/splits.tsv` lists every file with its `.text`/`.rodata`/`.data`/`.bss`
starts. Small game files with real names (from assert paths) are the easiest.
`tools/.venv/bin/python tools/progress.py` shows what is done.

Check its edges first: boundaries marked `likely` can be off by a function
or two. `bed/bedpfh` was split one function early: its first function was
`bed/bedmemory`'s heap constructor (another class's fields, called only from
a static initialiser). If the first or last functions belong elsewhere
(class layout, callers), move the start with a row in
`config/splits_manual.tsv` (with the evidence), then run
`tools/.venv/bin/python tools/split_files.py` and reconfigure. Assert line
numbers help too: `utl/utlfile.cpp`'s first asserts are on lines 15-16, so
the function holding them is the file's first, and the 25 functions before
it (placed there by `split_files.py`, which starts a file as early as it
can) became `unk/001056E8`. A row can also force where a file's `.rodata`
starts, when the inferred cut is wrong: `unk/0010F3A4`'s strings come after
`dog/dogactor`'s RTTI names, which a file emits last.

```bash
tools/dock python3 tools/configure.py --new bed/bedpfh
```

writes `src/bed/bedpfh.cpp` with one `INCLUDE_ASM` per function (and an
`INCLUDE_RODATA` per piece of `.rodata` several functions share), and puts
each function in `asm/nonmatchings/bed/bedpfh/<name>.s` together with the
`.rodata` only it uses. That file already builds identical: `tools/dock
ninja` must stay green before you change anything.

While a `.cpp` still has `INCLUDE_ASM`/`INCLUDE_RODATA` it is **partial**:

- `.text` and `.rodata` come from the compiled object, in source order, so
  keep the functions in their original order.
- `.data` and `.bss` stay in asm (`asm/data/<file>.{data,bss}.s`); refer to
  them as `extern` with their `D_xxxxxxxx` names (`#define zDmaBuf
  D_00308280` keeps the code readable). They move to C++ once nothing is
  asm any more.
- The `__FILE__` string is usually shared by several functions, so it is an
  `INCLUDE_RODATA`: `#define ASSERT_FILE D_xxxxxxxx` before including
  `ror.h` makes `ASSERT` use it instead of a second copy of `__FILE__`.
- C++ calling a function that is still asm declares it `extern "C"` with its
  `func_xxxxxxxx` name, or names it first (step 4).
- A function of the file that is still asm and is called by C++ further
  down ends its declaration in `ASM_NOTHROW` (`include/ror.h`). With
  `-fno-exceptions`, g++ 2.96 knows that a function it has already compiled
  cannot throw, and a call to it can compile differently (`beql` instead of
  `beq` in `DogActor::vfunc12`); an asm function is never compiled.
- Asm that uses a label inside the compiled `.rodata` (the linkonce copies
  of the file's inline methods, an `INCLUDE_ASM` function using a string
  the C++ emits) gets it from `build/cpp_syms.ld`, which `configure.py`
  writes.
- A string used by both C++ and asm functions stays an `INCLUDE_RODATA`;
  the C++ asserts name it with `ASSERT_S(expr, D_xxxxxxxx)` (and
  `ASSERT_FILE` for the `__FILE__` string). Back to `ASSERT` once the file
  has no asm left.
- A function that will not match yet keeps its C++ next to the asm, the
  usual decomp convention (`bed/bedmemory`):

  ```cpp
  #ifdef NON_MATCHING
  void Foo::bar() { ... }
  #else
  INCLUDE_ASM("asm/nonmatchings/foo/foo", bar__3Foo);
  #endif
  ```

  `tools/match.py <file> --extra=-DNON_MATCHING` shows how close it is.

GNU as 2.10-ee sometimes loses the `lui` of a macro load or store through a
symbol (`lw $2,$L12($2)`, `sw $0,D_xxx($3)`): another instruction of the
expansion lands on it, with the `R_MIPS_HI16` still attached. It depends on
the assembler's internal state, so it comes and goes as a file changes. The
build and `match.py` run `tools/fix_hi16.py` on every compiled object, which
rebuilds those `lui`s; no workaround is needed in the source.

The `.s` files are assembled by ee-gcc 2.96's own assembler (GNU as
2.10-ee) as part of the compiler's output; `include/include_asm.h` and
`include/labels.inc` are ours (splat's generation is off).

Classes with virtual methods: the file with a class's key method (its first
non-inline virtual, e.g. `~DogActor`) emits the vtable, the `__tf<Class>`
RTTI function and its copies of the inline methods as linkonce sections.
The build drops the compiler's copies and links the game's from
`asm/inline/` and `asm/data/vtbl/`, but their strings stay in the file: the
RTTI names (`8DogActor`) and the inline methods' assert strings close its
`.rodata`. A class without a key method (`DogEntity`, all virtuals inline)
emits them in every file that constructs one. The `__ti<Class>` type_info
objects are COMMON symbols of those files; `symbols/symbol_addrs.txt` names
them (provenance `rtti-node`) so they resolve to the game's `.bss`.

## 2. Draft a function

```bash
tools/.venv/bin/python -m m2c.main -t mips-gcc-c --function <func> asm/<file>.s
```

Use the whole-file `asm/<file>.s` (splat keeps it for decompiled files too):
the `asm/nonmatchings/` copies use numbered registers (`$31`), and m2c then
fails to see the returns. m2c does not know the R5900's `sqrt.s`, which
spimdisasm prints as `c1 0xC0084`: that is g++'s inline `sqrtf` (see below).

Ghidra (`tools/ghidra_setup.sh`) helps with types and callers. Useful facts
straight from the binary:

- **Asserts**: a call to `ror_assert` (0x00215A30) passes the file path,
  the `__LINE__` (`addiu $a1, $zero, <line>`) and the expression text.
  Reproduce them with `ASSERT(expr)` on exactly that source line (pad with
  blank lines); the expression text is in the file's `.rodata`.
- **Member and parameter names** often appear in those expressions
  (`m_depth < MAX_STACK`, `theName`).
- `tools/.venv/bin/python tools/asserts.py <file> [--lines]` lists every
  assert of a source file across the game. Inline methods of a header assert
  with the header's path and line, so run it on the `.h` first: it tells
  which line each inline sits on (keep them there) and what it reads, from
  every file that includes it (`bed/bedpfh.h`: lines 70-73, 81, 85-86, 91).
- `lq`/`sq` are 128-bit copies: `u_long128` (see `include/ror.h`).
- g++ 2.96 names the global `operator new(size_t)`, `new[]`, `delete` and
  `delete[]` `__builtin_new`, `__builtin_vec_new`, `__builtin_delete` and
  `__builtin_vec_delete`; other overloads mangle normally (`__nw__FUiPCcii`).
- Linker script symbols (`_end`, `_stack_size`, `_ctype_`) are named in
  `config/symbol_addrs_manual.txt`; declare them `extern char _end[];`.

## 3. Match it

Replace the function's `INCLUDE_ASM` line in `src/<file>.cpp` with C++ (and
put the types in a header under `src/` if other code needs them), then:

```bash
tools/.venv/bin/python tools/match.py <file> --diff
```

It compiles inside Docker from `src/` (so `__FILE__` is the original path)
and compares every function, `.rodata`, `.data` and `.bss` against the game;
functions still in asm are listed as `asm`. Each function is compared at its
address in the game, so one of the wrong size does not throw off the rest.
Relocations are filled in the way the linker would, with the game's
addresses (imported names from the last link map, `build/SLUS_214.48.map`),
so a call to the wrong function or a load of the wrong symbol shows as
`N relocs differ`, one line per reference, e.g. `reloc at +0x74:
txtSkipCtrl__FPc (0x00105750), game 0x00105710 (txtSkipSpace__FPc)`. While
the object's `.rodata`, `.data` or `.bss` has the wrong size, everything
after the wrong piece moves, so references into it are not checked (its
line says so). Iterate until it prints `OK:
object matches (N functions still INCLUDE_ASM)`, or `OK: whole object
matches` once the file is complete. `--src` compiles a
variant file and `--extra` adds compiler flags for experiments. Imported
addresses come from the last link: after a failed build, references into
everything it moved show as wrong until the build is green again.

Things that changed codegen so far:

- `-fno-strict-aliasing` is required (the game re-reads values after
  stores through other types).
- Walking a string with a separate pointer (`for (const char *p = name; ...)`)
  vs. modifying the parameter changes register use.
- `x[i++] = y` vs `x[i] = y; i++` changes the order of stores.
- Equivalent loops can differ: skipping a string with `while (*p) p++; p++;`
  matched where `while (*p++);` gave `lbu` instead of `lb` and a different
  loop (`BedPfh::getName`). m2c's draft is a start, not the answer.
- A tail call (`j callee` instead of `jal`) only happens when the function
  returns the callee's value: `int close() { ...; return scePad2DeleteSocket(s); }`
  (`BedPad::close`). A `void` function gets one from `return f();` with a
  `void` f (`DogEntityEx::transform`), never from a plain call statement.
- Chained assignments share one register: `m_x = m_y = 0.0f` stores
  `mtc1 $zero` + `swc1`, separate `= 0.0f` store `sw $zero`. The chain's
  order sets the order of the stores (`BedPad::update`).
- Write the members, not locals, when the original does: `m_press = ~raw;
  m_trigger = m_press & ~m_old;` keeps the 32-bit value and truncates only
  where a 16-bit value is compared (`andi 0xFFFF`); a local `unsigned short`
  truncates at once.
- Bit tests: `(m_press >> 4) & 1` on an `unsigned short` compiles to
  `srl; andi 1; andi 0xFFFF`, `m_press & 0x10` to `andi 0x10`, and a bit
  field to `lw` + `andi`.
- A value re-read from memory in each branch (`lbu` again) means the source
  used the member each time; a helper function, even inline, reads it once.
- Evaluation order follows statements: `d = d * 100.0f * 0.001f; return
  a + d;` differs from `return a + d * 100.0f * 0.001f;`.
- Operand order matters for jump threading: after `if (dir == m_dir ...)`,
  `if (dir != m_dir)` is recognised as the same test and skipped, `if (m_dir
  != dir)` is not.
- A load in the delay slot of a plain (non-likely) branch was before the
  branch in the source: GCC never moves a load from the code after a branch
  into its delay slot (it could trap if the branch is taken).
- `sqrtf` declared `extern "C" float sqrtf(float);` (`include/sdk/math.h`)
  becomes the inline `sqrt.s` + NaN check + call that the game has.
- Stores through two different pointers (`this` and a header pointer)
  keep their source order: GCC cannot tell that they do not alias. The
  same goes for a load after such a store, so when the original reads a
  field before writing elsewhere, so must the source (`BedMemory::free`,
  `shrink`). Stores through one pointer to different fields can be
  reordered: a run of them at the end of a leaf comes out rotated, the
  last one first and the second-to-last in the `jr $ra` delay slot, so
  its statement order has to be found by trial (`MagLifeManager::clearPod`).
- Register choice follows priority: uses per instruction of lifetime. A
  local working copy of a parameter (`int size = theSize;`) starts later
  and can win a register the parameter lost (`BedMemory::init`).
  Temporaries of equal priority take `$v0`, `$v1`, `$a0`... in the order
  they were created, i.e. source order.
- `.rodata` strings no code refers to are real: an assert whose condition
  is always true (`ASSERT(p->m_header_size = sizeof( BEDMEMHEADER ))`, `=`
  for `==`) or code under `if (0)` still emit their strings. Reproduce
  them the same way (`BedMemory::alloc`, `check`).
- `tools/pad_asserts.py src/<file>.cpp <lines>` adds or removes blank lines
  so every assert sits on its original line, and moves the padding above
  the function (`tools/asserts.py <file>.cpp` lists the lines; it misses
  asserts whose arguments are set far from the call, which m2c's draft
  shows).
- `tools/try_variants.py <file> <function> variants.json` compiles text
  variants of a file one after another and prints each function's status:
  the fastest way to find a statement order; `--extra=-DNON_MATCHING` tries
  a function kept under `NON_MATCHING`.
- `-fno-schedule-insns` breaks nearly every matched function: the first
  scheduling pass is on, and the flags in CLAUDE.md stand.
- To see why GCC placed something, dump its passes: copy `src/` to
  `build/dump/` and compile there with `-da -S` inside the image; the
  `.28.mach` file shows each branch's `REG_BR_PROB` (the delay-slot pass
  fills from the target when it is 5000 or more).
- A value computed into the variable's own register (`sll $s1` after
  `subu $s1`) means an assignment to it: `max = ...; max = (max >> 8) << 8;`,
  `ival *= 10; ival += c - '0';` (`heapInit`, `txtParse`).
- A `char c` local is a byte register: `lbu`, then `sll 24`/`sra 24` where
  it is used as an int. `*p` used directly is `lb`. Reading through an
  `unsigned char *` gives `lbu` and unsigned compares (`sltiu`) throughout
  (`txtNextLine`).
- `for (p++; test(*p); p++) { char c = *p; ... }` loads `*p` separately in
  the test and the body, like the game; `c = *p++` let CSE merge the loads.
- A call used as an argument (`heap.alloc(size, attr(align))`) comes after
  g++ has loaded the other arguments (here `&heap`), which then take saved
  registers across it; with a local first (`int a = attr(align);
  heap.alloc(size, a);`) they are loaded after the call.
- A small `switch` is a balanced tree: with cases 32, 64, 128 g++ tests 64
  first. The game testing 32 first (then `< 33`) means a fourth case below
  32 that did nothing, so its test vanished (`heapAlignAttr`).
- A `for (;;)`/`break` retry loop and the equivalent `do { } while` place
  the argument set-up of the next call differently; try both (`heapInit`).
- `sym1 + (sym2 + K)` loads `sym2+K` with `lui`/`addiu` and adds `sym1` as
  `la sym1($reg)`; `(sym1 + sym2) + K` does the reverse. `match.py` reports
  the swap as two wrong references (`reloc at +0x0: _end (0x00828E94), game
  0x00081000`).
- Inline asm: an `"f"` input that the asm itself reads from `$f12` (and
  clobbers) makes g++ copy it to `$f0` first, a dead `mov.s` the game has
  (`vu0FTOI15`). The assembler fills the `jr $ra` delay slot with the asm's
  last instruction.
- g++ 2.96 puts zero-initialised globals (`int n = 0;`) in `.data`.
- A class with a user-written copy constructor is BLKmode: its locals get
  16-byte stack slots, in declaration order (`GamList::iterator` in
  `utlFindNearest`: 0x0, 0x10, 0x20). Without one they pack 4 bytes apart.
- CSE reuses a register that holds an array's address only for element 0:
  `float *w = wpos; w[0] = w[1] = w[2] = 0.0f;` stores `[0]` through the
  register and the rest `$sp`-relative, as the game does, and the extra use
  moves that register up in the allocation order.
- An inline accessor that writes through a `void *` (`get_o_smell_range(&r)`)
  keeps the local in the frame.
- A constant loaded before a branch, with the store in a `bc1tl` delay slot,
  is a conditional expression: `*yaw = x < 0.0f ? -HALF_PI : HALF_PI;`; the
  same `if`/`else` loads each constant in its own block (`vecDistYaw`).
- `if (col == cur || cur == -1) return id;` and two separate `if`s pick
  different delay-slot fillers (`sndConvertId`).
- A local initialised where it is declared (`float a = 0.0f;`) shares the
  register of that constant; assigned later, in a branch, it gets its own
  register and a `mov.s` copy (`vecPitch`).
- Then and else blocks keep their source order: `if (mf == 0.0f) { m_time
  = 0; } else { ... }` puts the short block first (a `b` over the long
  one), `if (mf != 0.0f)` the other way round (`DogMotionBlend::update`).
- An early `if (no < 0) return 0.0f;` loads the 0.0 at the top of the
  function; `if (no >= 0) { ... } return 0.0f;` loads it in the last block
  (`getTimeRatio`, `getPosture`).
- In a loop, `if (a && b) { ... }` and two `continue` tests give different
  code (`getNodeWeight`).
- Code hoisting (`-Os` GCSE) moves an expression to the block that
  dominates its uses only when two or more blocks compute it, so writing a
  call or store in both branches instead of once after them changes the
  result (`DogActor::func_0010BF08`, `func_0010F73C`).
- `int r; if (c) r = f(); else r = 1;` and `int r = 1; if (c) r = f();`
  differ in CSE and register allocation; try both (`func_0010CD5C`,
  `func_0010C568`, `vfunc12`).
- `while (c) { }` and `do { } while (c)` differ in CSE's jump following, e.g.
  whether repeated `$a0 = this` copies are deleted (`func_0010D388`).
- A negation passed through an inline function's parameter stays `neg.s` +
  `add.s`; written directly, `a + -b` folds to `sub.s`.
- An inline whose `if (n < 0) return 0;` makes a following `ASSERT(n >= 0)`
  always true drops the test but still emits its string.
- String literals go to `.rodata` when a function using them is first
  expanded, so `.rodata` follows the order of first use in the file.
- The original `ASSERT` stringified its expression after macro expansion:
  `#define`d constants appear expanded (`theIndex < (4)`, `== (2048)`,
  `__null` for `NULL`) while enum and `const` names stay. Ours does not
  expand, so write the expanded form.
- A register that holds a value before a call is not always an argument:
  `$a2` before `func_0010BF08`'s call was only a free register.
- `getSubMode()->m_step++` and `++getSubMode()->m_step` differ: the
  post-increment folds the member offset into the pointer (`addiu $v1,
  $s1, 0x134`) and later reads reuse the value; the pre-increment keeps
  `0x130` + `4($v1)` and the next read loads again (`DogCamera::update`).
- One local variable reused for two values (`r = deg; ...; r = result;`)
  dies twice, so local allocation leaves it to global allocation and the
  registers change; two variables, or none, give other registers
  (`DogCamera::func_0010FAC0`).
- Stores to a member struct through an inline method of that struct
  (`m_rot_offset.clear()`, `m_unk70.set(...)`) use a pointer (`addiu $v0,
  $s0, 0x80` and offsets 0 to 0xC); stores written member by member use
  offsets from `this` (0x80 to 0x8C). The order of a chained assignment
  (`m_x = m_y = m_z = 0.0f`) sets the order of the stores
  (`DogEntityEx::reset`, `setParent`).
- A function returning early (`if (!m_unk90) return 0;`) loads the 0 into
  `$v0` before the test; `if (m_unk90) { ...; return 1; } return 0;` loads
  it at the end (`DogEntity::makeMatrix`), as with floats above.
- g++ 2.x mangles `float (*)[4]` as `PA3_f`: the array bound minus one.
- A `switch` with five or more cases becomes a jump table in `.rodata`;
  a chain of compares in the game (each `bne` in turn, in source order)
  means `if`/`else if` (`DogLightPool::setParam`: 5, 0, 1, 2, 3, 4).
- `xori $v0, $x, 1; andi $v0, $v0, 1; bnez` is a negated flag kept in a
  variable: `bool off = !(mask & 1); mask >>= 1; if (!off)`
  (`getNearestPoint`); `(mask & 1) == 1` gives `bne` against a register
  holding 1.
- A return value (`-1`) loaded into `$v0` before an early test means an
  early `return -1;` was hoisted ahead of it; `if (n >= 32) return -1;` at
  the top leaves `$v0` free and loads it in the branch delay slot
  (`DogLightPool::add`).
- Arguments past the fourth come in `$t0`, `$t1` (EABI). Check which value
  each callee receives before naming them: swapped names compile to the
  same mangled signature (`setSetParam`).
- A copy of `this` (`const T *self = this;`) to call `const` overloads is
  one more register; make the method `const` instead (`apply`).
- A function-scope `static const` table goes to `.rodata` right after that
  function's strings; a file-scope one after everything the file emits.
  Count the game's entries: a table can have more than the code reads
  (`sLightSize[8]` with six types).
- Stores that stay in source order where the scheduler would hoist the
  constants ahead of them sit in a `do { } while (0)` (a macro, most
  likely): its loop notes stop the scheduler (`DogLight::init`).
- An assert the compiler can prove (`if (!m_spot) return; ASSERT(m_spot);`)
  leaves no code but still emits its string where it is expanded; strings
  in `.rodata` that no code of the function uses, in that function's
  order, point to such asserts (`DogLight::setParam`).
- A struct copied with `ld`/`sd` (neither `lw`/`sw` nor `lq`/`sq`) has
  8-byte alignment (`DogLightAmbient`); a static one placed at a multiple
  of 16 also needs `__attribute__((aligned(16)))` on the variable.
- The scheduler issues a store as early as it can when a register dies
  there (the last use of a constant's register, or of `this`); other
  independent stores keep source order. So the statement that uses a
  register last shows up first: `getSubMode()->m_step = -1;
  getSubMode()->m_mode = -1;` puts `m_mode` first (`DogModel::init`,
  `vfunc05`, `transform`'s matrix rows).
- A chained float assignment (`a = b = c = 0.0f`) keeps the constant in an
  FPR (`swc1 $fN`); separate `a = 0.0f;` statements store `$zero`
  (`DogModel::init`, `vfunc14`).
- Through an inline helper's pointer parameter (`fromI3d(&hit->m_normal.m_x,
  n)`) or an inline method on another object (`theOriginal->incRefCount()`)
  the address goes to a register first (`addiu $v0, $s0, 0x10`); written
  member by member it stays an offset of the base.
- `for (i = 0; i < 0x1C; i++) { dst[i] = src[i]; if (src[i] == 0) break; }`
  comes out with the first copy peeled (constant offsets) and `i++` plus
  the bound test at the loop's top (`DogModel`'s collision callbacks).
- `&tbl[i]` adds the pointer first; `addu $v0, $v0, $v1` with the index in
  `$v0` and the result there is integer arithmetic, index first:
  `(short *)(i * sizeof(short) + (unsigned int)tbl)` (`makeColliTbl`).
- A member read before a call and used after it is reloaded; the game
  keeping it in a saved register means a local (`DogEntityEx *p =
  m_parent;`, `DogModel::transform`). A value computed before an assert
  and used after it also needs a saved register: compute it there
  (`vfunc06`: the pack's offset table before `ASSERT(m_tex_info)`).
- A frame 16 bytes bigger than the locals means a bigger or unused local
  (`collideSphere`: `float sphere[8]` like the segment's).
- The key-method file emits its class's inline methods out of line; their
  new assert strings go after the class's RTTI name, followed by the RTTI
  names of other classes it instantiates (`"8DogModel"`, `"p"`, `"n>0"`,
  `"9DogEntity"`). Check what follows the RTTI name before fixing where a
  file's `.rodata` ends; a missing string there is a missing inline method.
- A callee's real return type matters even when the result is unused:
  declaring a `void` function as the generic `int X_func(...)` alias changes
  register choice and order around the call (`snd/rxmpeg` func_00181150,
  func_001828C4). Give asm callees their true prototype (argument count
  too: m2c invents arguments for `sceMpegInit`).
- A leaf that leaves a constant in `$v0` may be returning it: `int r =
  0x180; m30 = r; ...; return r;` (func_001810F4).
- A constant used in two places can be one local set before both
  (`int one = 1;`, func_0018252C, func_00181780).
- Loops that share one register in the game share one variable in the
  source: `int i;` for a search loop and the trimming loop after it
  (`DogTexInfo::releaseModel`), or `i` and `name` reused by three loops
  (`loadPack`); a variable per loop gets other registers.
- Writing the element out (`m_tex_info[i].pszTexName` twice) instead of
  a local `name` changes how the loop is rotated (`func_00116B5C`).
- `__LINE__` passed to `BedMemory::alloc` must sit on the game's line too;
  `pad_asserts.py` only places asserts, so pad those calls by hand
  (`loadTM2`: lines 501 and 505).
- A reload (`lw`) of a bit-field just stored with `ld`/`sd`, then 32-bit
  arithmetic (`andi 0x1FF; sll 1`), is a read through an `int` pointer:
  `(*(unsigned int *)&m_db.disp[1].dispfb & 0x1FF) * 2`; reading the
  `unsigned long` bit-field reuses the stored register and shifts with
  `dsll`. Two inserts of one value with different masks (`0x1FF`, `0x1FE`)
  are a chained assignment (`MagSystem::setDisplay448`).
- Argument set-up hoisted above a test (`a0..t1` filled before a `bltz`)
  is interblock scheduling: it only happens when the function is small
  enough, so an `if`/`switch` written differently can stop it.
- A `switch` on 0, 1, 2 that tests `== 1`, `== 0`, `== 2` (no ordered
  compare) has an unsigned index: the left leaf (0) is bounded by the
  type's minimum, so `< 1` becomes `== 0` (`func_00117FC4`).
- Cases that map to the same value must share one body (`case 'NORM':
  case 'RMAL':`), not repeat it: sharing is what lets GCC drop the second
  compare, and the delay slots of the whole tree follow. The game's dead
  `ori` before the values that share a body is the tell
  (`MagSystem::setPlayer`).
- A function whose only work is a call and a dead `x / n` keeps the
  divide-by-zero trap (`beql $v0, $zero; break 7`) when `n` is a variable
  set to a constant; the trap register is `$v0` only in a `void` function
  (`getPacketSize`).
- Element-by-element copies with loads and stores interleaved
  (`lwc1`/`swc1` pairs) are through pointers that may alias
  (`DogVector::set(const float *)`); all loads first, then all stores, is a
  temporary built from values (`DogVector(x, y, z, w)`).
- A member reached through a pointer kept in a saved register after a call
  (`s1 + 0x29120`) is an inline method on that member, or a local pointer;
  written `m_scene.m_x[r]` the offsets fold into one constant from `this`
  (`loadModel`).
- A branch after a call compiled as a branch-likely (`beql`, filled from
  its target) has no predicted direction: the result went through a flag,
  `bool ok = f(...) == I3D_OK; if (!ok)`. Tested directly, `if (f(...) != 0)`
  is predicted not taken (EQ is "unlikely") and fills from the fall-through
  (`loadTM2`). `-fsched-verbose` and the `.28.mach` notes show it.
- Two tests that each return (`if (!name) return i; if (!name[0]) return
  i;`) branch to one shared `jr $ra`; a `||` gave a `movz` and a second
  return, and with two tests the tail still has to be `if (n >= max)
  return -1; return n;`, not `if (n < max) return n; return -1;`
  (`findFree`).
- loop.c moves a `return -N` block out of a loop when a barrier at the
  same depth follows (a `return 0;` closing the branch); an `if`/`else` with
  one `return 0;` after it leaves the blocks in place (`loadPack`).
- A search loop with the bound in its condition and the failure test after
  it (`for (i = 0; i < n; i++) if (!strcmp(...)) break; if (i >= n) return
  -3;`) matched; the test inside the loop put the compare in another
  register (`loadPack`).
- `(const char *)((int)(h + 1) + n * sizeof(int))` adds the constant
  first (`addiu` then `addu`); `(const char *)(h + 1) + n * sizeof(int)`
  adds `n * 4` first (`releasePack`).
- An early `if (rest < 64) return thePtr;` puts `$v0 = thePtr` in the
  test's delay slot and keeps `$v0` out of the temporaries computed
  before it (`shrink`).
- Stores the game shares between branches (one copy, reached by a jump
  from one branch and a fall-through from the other) can be one copy in
  the source too, after the `if`, with a `goto` past them from the branch
  that does not do them; separate copies were scheduled differently before
  cross-jumping (`shrink`).
- Interblock scheduling (sched1, inside a loop) appends insns that become
  ready to the ready list without sorting, so one that is freed by the insn
  just issued is issued next: `a1 = i` before a call frees the loop's `i++`
  from the latch block (`func_0010DF54`, still not matching).
- `tools/sched_why.py <file> <function> [--call name[:n]] [--nm] [--src x.cpp]`
  prints the last move into each argument register at sched1 and sched2.
  The `-fsched-verbose=5` dump exposes priority, the forward dependencies
  and their source order (relative LUID within a block); the final `.dbr`
  dump includes call delay-slot moves. For candidates in the same sorted
  ready list, compare priority, relation to the last issued insn, dependent
  count, then LUID. In `func_001AF21C`'s first call to `func_0018C448`,
  sched2 moves `$a2` before `$a1` with equal priority 19 and five vs three
  forward dependencies. Sched1 can group moves and calls; an individual move
  may never be ranked separately. Unknown decisions include dependencies on
  the last issue, newly ready insns and cases where the observed ranking
  fails to predict the order.
- If-conversion (`.15.ce`, "IF-CASE-2") hoists `x = k` from a `case` body
  above the compare that jumps to it when the body is one insn and `x` is
  dead on the other path (`MagSystem::setPlayer`, still not matching).
- The moves of a call's arguments come out in reverse declaration order, and
  a float argument is one of them even though it has its own registers: the
  game moving `$a2` before `$f12` means the int is declared before the float
  (`DogActor::func_0010B1B0(int, int, float, int, int)`). Names ending in
  our own `func_` signature can change for this.
- A store of a constant loaded into a saved register (`addiu $s2, $zero, 5`
  after a call) is a local set before the call: `int mode = 5; sub->push();
  ...[0] = mode;` (`func_0013F210`, `func_00132744`).
- A `.rodata` table referred to by file-scope data or by code in another
  function follows all the strings: at file scope it goes after the jump
  tables, inside a function right after its strings (`sOption`,
  `mag/magsceneoption`).
- `#line N` right before an assert saves padding a partial file with
  thousands of blank lines (`mag/magscene`).
- In a partial file a string used by asm stays `INCLUDE_RODATA`: `ASSERT_S`
  with its `D_` symbol, `ASSERT_FILE` for the path. A literal of the same text
  makes a second copy and `.rodata` comes out too big. Strings used only by
  C++ can stay literals, and asm finds them through `build/cpp_syms.ld`.
- A string an asm `.data` table points at (`.word D_002EC900`) whose bytes
  live inside one function's own `.rodata` is not an `INCLUDE_RODATA` piece:
  `match.py` can say MATCH while the full link fails on the undefined
  symbol. Emit the strings in the function's literal pool with plain
  function-scope statics (`static const char p_hit1[8] = "p_hit1";`):
  `build/cpp_syms.ld` then defines the labels the asm `.data` uses, so
  no `asm` names or `.globl` are needed (merge_worker refuses inline asm).
  `mag/maglifepcbtl`'s weapon-node names `D_002EC900..D_002EC938`
  (2026-12-21): MATCH alone is not enough when asm
  `.data` points into your `.rodata`.
- Inline methods of a header that assert: if asm of the file uses their
  strings too, write the assert out with the `D_` symbols
  (`actorAlive` in `mag/magscene2`).
- An empty function that `--new` writes for you is plain C++: when asm calls
  it, it needs `extern "C"` or the link fails (`msg/msgman`).

### Typed members, not offsets

A match must read and write fields by name. m2c's draft is full of
`M2C_FIELD(arg0, int *, 0x124)`; before (or while) matching, give the
function its class (`MnuDiary *self`) and use `self->m_curPage`. If the
header lacks the field, add it there (`int m_unk124; // +0x124`), with its
offset in a comment, and keep the size check (`STATIC_ASSERT`/typedef) true.
This is not cosmetic: with the right types the compiler sees the same
expressions the original did. unk/MnuDiary func_00199714 went from 136 to
63 edits, exact size and relocations, only by typing it and using one
counter variable the way the game does (2026-11-23).

- `tools/rules_check.py <file> --list` lists the raw offsets and bad
  declarations (aliases, `(...)` prototypes, declarations whose type
  disagrees with the symbol's definition or header) left in a file's
  matched code; merges (merge_worker.sh, verify_change.py, the cpp_permuter
  queue) refuse a file whose counts grow. A permuter match on an attempt that still breaks them is logged
  ("MATCH ... but ...") and waits until someone cleans it.
- Declare each game symbol once, under its own name and with its real
  types: `extern "C" void func_0019A290(MnuDiary *, int);`. m2c's drafts
  and old files are full of aliases (`Xiii_func_0019A290(int, int)
  asm("func_0019A290")`, `X_func_...(...)`): one symbol under five names
  and five types hides wrong argument types and never fails to compile.
  With its own name, a second declaration that disagrees is an error.
- Declare each type once, in a header. A second copy of a class under
  another name (`Obj_9A598` beside `MnuStock`, `Msg_9A598` beside
  `MnuMsgWin`) hides bugs and blocks the next person: reuse or extend the
  existing one.
- Unknown is fine, untyped is not: `int m_unk58;` is a typed member.

### Fake matches: identical bytes, wrong source

A function that matches only through code no programmer would write is a
fake match: it hides what the source really was (a missing inline, a
wrong type, two variables merged) and breaks the next function that
depends on it. Each item below is a clue to look for the real shape, not
an allowed trick (after the checklist of lemiur's
Game-Decompilation-Skill-For-Claude, CC BY 4.0):

| In the code | Usually means |
|---|---|
| `volatile` on a local or ordinary data | a wrong type or aliasing |
| a dummy local, a variable only carried around | a missing helper/inline, or two variables the source kept apart |
| an empty `{}` block or a bare `;` | a scoped local or a macro |
| `do { ... } while (0)` in a body | a macro the original called |
| `x + 0`, `x * 1`, `!!x`, `x = x` | steering the compiler: find the real expression |
| an offset cast `*(T *)((char *)p + 0x58)` | a typed member (rules_check counts these) |
| `new_var`, `new_var2`, `perm_*`, `__typeof__` | a permuter result kept as it came: name and type the variable (rules_check counts these) |
| padding members or padding virtuals | placeholder members and the real class hierarchy |
| `goto` into a loop | a structured loop |

The project's one accepted exception is the register pin `PS2_REG("$n")`
(the owner decided to keep register pins as full matches): keep it rare, and say why
in a comment. When a plateau is left, diagnose in this order and permute
only the last: (1) a call or data reference differs (wrong referent or
type), (2) the set of calls/inlines differs, (3) the control flow
differs (size or block order), (4) only registers or scheduling differ.

### The fast loop

```bash
tools/.venv/bin/python tools/match.py --server start     # once per session
tools/.venv/bin/python tools/work.py mag/maglifepc func_0011ACF4 --watch
```

`match.py --server start` keeps a container up, so a compile is a `docker
exec` (about 1.5 s, against a minute on Windows, where every `docker run`
copies the tree first). `--src` then takes a file from anywhere in the repo,
so variants live under `build/`, never in `src/` (`configure.py` takes every
`.cpp` there for a file of the game). `match.compare()` is the same check
from Python, safe to call from several threads.

`tools/work.py <file> <function>` writes `build/work/<file>/<function>.cpp`
with m2c's draft as a comment and a first version under it, and prints the
function's diff with the game; `--watch` does it again on every save,
`--done` writes the function into `src/` once the object matches.

`tools/auto_m2c.py` does the mechanical part for whole files (see its
docstring): `--show <function>` prints its candidate for one function and
the diff, a good starting point; `--report` says why each function it tried
did not match.

### What this compiler does

Found while matching; each one cost a function at least once.

- **Float constants are cut off, not rounded.** `0.1f` is `0x3DCCCCCC` in the
  game (rounded it would end in `CD`), pi is `0x40490FDA`. Write the constant
  the source most likely had (`0.1f`, `3.14159265f`); m2c prints the
  shortest decimal that *rounds* to the bits, and that one can compile to
  one less. `auto_m2c.py` writes a value a quarter of a step above instead.
- **Consecutive stores can come out last to first.** `a = 1; b = 1;` at the
  end of a block compiles to the store of `b` first, and so do some pairs of
  different constants. The draft follows the code, so try the statements in
  the other order (`build/climb.py`, local, searches these swaps).
- **A load repeated at a branch's target is skipped only for an expression.**
  `if (c) { p->m->f(); } x = p->m->g();` puts the load of `p->m` in the
  branch's delay slot and jumps past the second copy. With `T *t = p->m;`
  before the `if`, the same instructions come out but the branch lands one
  earlier. m2c always writes the temporary.
- **Virtual calls address the vtable entry first.** `addiu $v0, $v0, 0x20;
  lh $a0, 0($v0); lw $v0, 4($v0); jalr $v0` is a call of the fourth virtual
  function (8-byte entries: `this` adjustment, function; entry 0 is the
  type). Reading the two halves with casts compiles to `lh 0x20` / `lw
  0x24` instead: only a real virtual call on a class with its vtable pointer
  at that offset gives the game's code.
- **Struct assignment of a type aligned to 4 is `ldl/ldr/sdl/sdr`**, up to
  four 8-byte pieces loaded before they are stored, then the last word.
  Field by field it compiles to something else: assign the struct.
- **`if (a || b) return X; return Y;`** gives a likely branch (`bnel`) where
  the same logic as nested ifs gives a plain one.
- **Flags decided by a chain** (`if (k == A && !p) f = 1; else if (k == B &&
  !q) f = 1; else f = 0;`) only match in that shape, with `if (f) return 0;`
  after it; the enemies (`unk/*Main`) are full of them.
- **Arguments are evaluated in the order of the prototype.** With ints and
  floats mixed, a wrong order in the declaration moves the `mov.s` among
  the `daddu`s. A mangled name gives the real order.
- **Declaration order of locals does not choose registers** (tried on 813
  functions): look at how the values are used instead.

From recovering `game/gamman`'s types (2026-11-12):

- **Recover a file's class first, from its linkonce inline accessors**
  (`symbols/symbol_addrs.txt`, `asm/inline/<name>.s`): each gives a
  member's offset and its original name. Read them before the asm, write
  the class with offset comments and `static_assert`-style checks, then the
  file's medium and large functions become tractable; its flattened C copy
  in `tools/m2c_context/<file>.c` makes m2c's drafts say `this->m_x`.
- **A by-value struct parameter is copied by the callee** (EABI): `ld/sd`
  from `$a1` to the stack at entry means `T theItem`, not `T *`.
- A struct aligned to 16 whose assignment is `ldl/ldr` has an `operator=`
  that assigns an inner struct aligned to 4.
- `if ((unsigned)list->size() >= N) return 0;` in the caller, then an
  unchecked inline `push_back`, matched; the same test inside an inline
  returning `bool` gave `xori`, or the temporary in `$v0` instead of `$v1`.
- `--m_num` / `++m_num` in an inline keeps `lw/sw off(base)`; `m_num--`
  computes the member's address first.
- Unlinking a middle node, `p->m_next = n->m_next; Node *prev = n->m_prev;
  p = n->m_next; p->m_prev = prev;` (one variable reused) gives the game's
  registers (six functions).
- `erase(it); return;` and `it = erase(it); return;` differ: the game does
  not store the result when it returns right after.
- A `return 1` in each branch, not one after the `if/else`, gives each path
  its own `addiu $v0` in the delay slot.
- A local used only as an out-parameter gets its stack slot by declaration
  order among the 16-byte iterator slots; iterators declared inside the
  `if`, after a call, are zeroed after that call.

- **Jump tables are 16-aligned** (all 267 of the game's): a file with
  tables starts its `.rodata` at a multiple of 16. A switch that matches
  but whose table reference is 8 bytes off ("1 reloc differs ... .rodata
  +8") means the file's `.rodata` boundary in `config/splits.tsv` is 8
  off; `tools/configure.py` lists the files where that is so, and gives
  the asm tables `.align 4` everywhere else.

- **Near-miss tells** (survey of the NON_MATCHING attempts, R8):
  - `bnel` vs `bnez` / `bltzl` vs `bltz` is gcc's branch-probability
    guess, not one idiom: split `if (a && b) return;` into two tests,
    turn a loop to count down (`for (i = 3; i >= 0; i--)`), or try the
    early-return form. Try both ways.
  - Same-lifetime temporaries take registers in creation order
    (`$v0`/`$v1`, `$f20`/`$f21`, `$s2`/`$s3`): reorder the two
    expressions in the source.
  - Stores in another order: permute the statements (`build/climb.py`).
  - Loads tell the type: game `lhu` where we emit `lw` means an
    `unsigned short` member; `slt`/`blez` vs our `sltu`/`beqz` means a
    signed bound; `ld`/`sd` vs our `lq`/`sq` means an 8-byte type, not
    `u_long128`.
  - The game re-reads a member after an assert or call (`lw` in the
    delay slot): write the member again, not a local copy.
  - Frame restored then `j callee`: `return f();` with the callee's own
    return type. A frame 0x10 larger: one more live local.

- **From other ee-gcc decomps** (R11: Sly1, Sly2, kh1, crashwoc):
  - `__ptmf`/`__ptmd` type_info (0x295C90-0x295E00) and their strings in
    `sdk/libc`'s .rodata are emitted by the compiler's library, not by game
    source: never write them in a game file.
  - To see which file owns a stretch of .rodata, list every `%hi/%lo`
    reference into it; a file's data runs to its last referenced address
    plus the access width (crashwoc's method), and is contiguous.
  - `tools/permute.py` (randomized source permutations) exists but found
    nothing in 42 near-misses; decomp-permuter itself is C-only.
  - Their float expression shapes come from `-ffast-math`, which this game
    does not use: do not copy them.

- **Padding after a jump table** (R7, gamtrg): when a function matches but
  enabling it moves later functions' .rodata references by 4 or 8 bytes,
  the game has padding after a jump table that our compile omits. Forcing
  the alignment of the next .rodata item (`ALIGNED(8)` on a const table,
  `ALIGNED(16)` on a named string) restores the layout; say so in a
  comment, since the original shape is not known.

### Compiler crashes

ee-gcc 2.96 sometimes dies on a source that is fine ("Internal error:
Segmentation fault", `match.py` says COMPILER CRASH). Seen 2026-12-07:
including `sdk/stdio.h` in task/tsk_scene made it crash in
`PLScenePlay__vfunc_06`, with any one of the header's declarations removed
too; gamtrg, EffFire1, MnuDiary and MnuPBook crash with some aliases
replaced by real names. It depends on what was declared before, not on the
function it names. Don't rewrite the function: undo the last declaration
change, or declare the one symbol you need locally under its real name
with a comment saying why (task/tsk_scene's `sprintf`).

`__builtin_delete` / `__builtin_new` under their own names: g++ 2.96 treats
them as its builtins and can emit different code than through an alias
(`X___builtin_delete(void *) asm("__builtin_delete")`). Where the alias is
what matches, it stays (tools/dealias.py keeps it). Do not redeclare them
`extern "C"` for ee-gcc: that leaves its garbage collector a dangling
pointer, and it segfaults ("Internal error: Segmentation fault") whenever a
collection happens to run at the wrong moment, so an unrelated declaration
added to a header can break the file. task/tsk_scene keeps those
declarations under `#ifndef TARGET_PS2` for the PC compilers.

### Portability (the PC and Vita ports)

The matching build is one target; the ports will build the same sources
for a 32-bit PC (and the PS Vita's 32-bit ARM). As sm64 does with
`TARGET_N64` and its host-gcc pass, the code says what only the PS2 needs
(`include/target.h`, included by `ror.h` and `include_asm.h`):

- `TARGET_PS2` is defined for the matching build (the default),
  `TARGET_PC` for everything else. Code that only makes sense on the PS2
  (VU0 macros, GS registers, scratchpad, hand-scheduled asm) goes under
  `#ifdef TARGET_PS2` with a portable `#else` that does the same thing.
- Register hints that only the matching needs: `register int i
  PS2_REG("$5") = 0;`, never `asm("$5")` (a PC compiler rejects MIPS
  register names). Symbol aliases (`... asm("func_0011A888")`) are fine.
- `u_long128` is the EE's 128-bit type on the PS2 and 16 aligned bytes on
  a PC: copy it (`*(u_long128 *)dst = *(u_long128 *)src`), do not do
  arithmetic on it or assign integers to it.
- `STATIC_ASSERT(sizeof(T) == 0x40, T_size);` for recovered layouts,
  `UNUSED`, `ALIGNED(16)`.
- A member that holds an EE `long` (64 bits, 8-aligned) is a `long64` or
  `u_long64`, never `long`: on a 32-bit PC `long` is 4 bytes and
  `long long` only 4-aligned in a struct. On the PS2 they are macros for
  `long` / `unsigned long`, so ee-gcc reads the same code.
- Offset comments (`// +0x40`) are PS2 offsets, checked on every member
  by `tools/layout_check.py` with g++ and clang++ (CI, and host_check runs
  it). One PC difference stays: g++ 2.96 puts the vtable pointer after the
  own members of the class that introduces it, a PC compiler at +0x00, so
  that class's members are at the comment + 4 on a PC. Where the class
  starts with an unused pad, size it `ROR_VPTR_PAD(n)` (n - 4 on a PC) and
  the members after it keep their PS2 offsets; end such a base class with
  `ROR_PC_TAIL(m_pcTail, n)` when a PC compiler would put a derived class's
  first member in its tail padding (GamMan, ObjStat, DogEntity). An offset
  comment is relative to the record whose body it is in; an outer offset
  goes in parentheses after it (`// +0x04 (SndSlot +0x1C)`).
- Keep the `NON_MATCHING` branches compiling (`work.py --keep` checks
  with `-DNON_MATCHING`); a behaviour difference that only undefined
  behaviour explains goes under `#ifdef AVOID_UB`, as in sm64.

`tools/host_check.py [<file>...]` compiles files with a modern g++ and clang++
(`-m32`, `TARGET_PC`, `NON_MATCHING`, `AVOID_UB`, syntax only; image
`docker/host/`). `config/host_check.tsv` is each file's error count when it
was last updated, per compiler (old code has some, mostly integers assigned to
`u_long128`); a merge that makes a file worse is refused, and `--update
<file>` records a file that got better.

- **Changing a parameter's type changes the callers' header too.** On the PS2
  an `int` and an `unsigned long long` argument are one register each, so a
  definition and a header that disagree still match; on a 32-bit PC every
  argument after it moves. `func_0021C940` did that and half the picture went
  dark. `port/tools/call_check.py` lists the disagreements.
- **A pointer in a data table may name a function hidden in the asm of the one
  before it** (`.word 0x002242E0` without a symbol). Until the caller is C++ the
  port's bridge runs it from the ELF; after that the port crashes. Give it a
  symbol and a size in `config/symbol_addrs_manual.txt` and write it.

## 4. Name it

Functions in the binary are referenced by other (asm) files, so the C++ name
must be known to splat: add the **GCC2-mangled** name to
`config/symbol_addrs_manual.txt`, and say which names are ours:

```
push__10BedSubMode = 0x00100258; // type:func size:0x68
```

Exact names from `symbols/symbol_addrs.txt` (provenance `linkonce`) win
over invented ones. Naming a function that is still `INCLUDE_ASM` renames its
`.s` too: change its `INCLUDE_ASM` line to match, then reconfigure. Names
with `$` (destructors, `_$_6BedPad`) work.

## 5. Build

```bash
tools/dock python3 tools/configure.py
tools/dock ninja
```

`configure.py` (without `--no-split`, so splat sees the new names and
`INCLUDE_ASM` lines) switches the file to a `cpp` segment when
`src/<file>.cpp` exists. `build/ok` must be recreated (SHA-1 of the whole image matches);
if not, `tools/.venv/bin/python tools/first_diff.py` points at the first
difference.

## 6. Several agents at once (worktrees)

Each worker agent gets its own git worktree, so two agents never edit the
same checkout:

```bash
tools/new_worktree.sh <name>            # ../ror-wt-<name> on branch wt/<name>
tools/new_worktree.sh --remove <name>   # when its work is merged or dropped
```

The script branches from the main checkout's current branch, copies
`disc/SLUS_214.48`, runs `configure.py` and `ninja` in the new worktree and
stops unless `build/ok` appears (about the time of a full build). A worktree
has no `tools/.venv`: run the main checkout's interpreter
(`../ruleofrose-decomp-main/tools/.venv/Scripts/python.exe tools/work.py ...`
on Windows); the tools find the repo from their own path. `match.py` gives
every linked worktree its own compile server (`ror-match-<dir>`), so
`--server start` in one worktree never compiles another's files.

Ownership: a worker edits its `src/<file>.cpp` and the headers it needs
(`src/**/*.h`, `include/**/*.h`); it may lower its file's baseline in
`config/rules_check.tsv` (`rules_check.py --update`) and add what it learnt
to `docs/*.md`. Other `config/` files, `symbols/` and `notes/` change only in
the main checkout: a worker writes the lines it needs (for example for
`config/symbol_addrs_manual.txt` or a `.align` in
`config/rodata_align_manual.tsv`, as a `Blocker: align:` line) in its report.

Taking a worker's commits: `tools/merge_worker.sh <name>` (`--check` to
only verify) re-runs `match.py` on every file they touch inside the
worker's worktree, refuses commits outside `src/**/*.cpp|h`,
`include/**/*.h`, `docs/**/*.md` and `config/rules_check.tsv` (whose
baselines may only go down), also checks every file that includes a changed
header (through other headers too), `rules_check.py` and `host_check.py`,
cherry-picks them, requires `build/ok` (undoing the merge otherwise; with
`--defer` the build runs after the worker got its next batch and a failure
writes `build/workers/BUILD_FAILED`, which stops every loop), notes the
worker and model on each commit (`git notes --ref=worker`) and resets the
worker's branch to the result. A commit made by hand in the main checkout
gets the same checks with `tools/verify_head.sh <range>`. `tools/backlog.py` lists what is left by size, per
file, for the next batch; the briefs themselves are in `WORKER_BRIEF.md`.

Orca on Windows splits a multi-line `agent launch --prompt` into separate
command-line arguments, and the agent refuses them. Launch the agent
without `--prompt`, then send the brief as one line with
`orca terminal send --text "..." --enter`.
