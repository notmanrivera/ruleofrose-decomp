# The RX library (`rx/`, 0x237D00-0x24B490)

Sound, files and threads, over the IOP driver `RXSNDDRV.IRX`. Not the game's
own: PoPoLoCrois and Arc the Lad have the same code, and their symbol tables
name most of it (`donor-*` in `symbols/`). 25 files, 80 KB.

## Compiler: ee-gcc 2.96, C, `-O2 -G0`

Found 2026-12-28. Twelve small functions without calls, or with one tail call,
were written in C and compiled with the 17 compilers of the `ror-build` image
at `-O1 -G0`, `-O2 -G0`, `-O3 -G0`, `-Os -G0` and `-O2 -G8`; each word was
compared with the game's, minus the fields that the linker fills in.

| Function | File | ee-gcc 2.96 `-O2 -G0` |
| --- | --- | --- |
| `xseqVariableValue` | rx/sndformat | identical |
| `IsOnlyFileName` | rx/filecdrom | identical |
| `SetDeviceName` | rx/filehost | identical |
| `rxSysMonClearLine` | rx/rxdebug | identical |

- No compiler of another family (2.9, 2.95, 3.2) gives any of the twelve.
- `-Os` and `-O1`, which the game's own code would point to, give none of the
  four; `-O3` gives the same code as `-O2` here, so inlining by itself is
  neither shown nor excluded.
- `-G8` loses `SetDeviceName`, which reads a small variable: `-G0`.
- It is C: compiled as C++ `SetDeviceName` is 4 words away.
- `-fno-strict-aliasing`, `-fno-common` and `-g` change none of the four.
- The five builds of 2.96 in the image give the same code here.

`tools/configure.py` builds `rx/` with it (`RX_FLAGS`).

Whole files then showed one flag more: `-fno-strict-aliasing`, as in the game's
code. Without it the reads after a store through another type go away.

## State

Every function of the 25 files is C with the game's bytes, except those of
`config/impossible.tsv` (they use COP0 instructions, so they stay
`INCLUDE_ASM`) and two attempts under `NON_MATCHING`, below. Three of the
impossible ones are interrupt handlers that have the game's bytes when written
with the SDK's `ExitHandler()` (`func_0023FAC8`, `SyncVCallback`,
`RpcCallFinishedCallback`): that is inline assembly, so their C is kept next to
the asm and does not count.

| Function | File | Differs |
| --- | --- | --- |
| `rxThDeleteThread` | rx/rxthsys | 1 word of 53: `bltz` in the game, `bltzl` in ours |
| `CopyFromCache` | rx/filecdrom | 3 words of 138: the order of two loads, and the base register of a third |

Some 45 variants of the first and 180 of the second were compiled; no closer.

Functions named `func_*` have no name in either donor. `D_002DBE8C`, `90`, `94`
and `98` are the hooks for malloc (two), realloc and free.

## How the source is written

What made the difference, more than once, between a near miss and a match:

- **Clamps and defaults** are `?:`, stored in the parameter first and used
  afterwards (`theDevice = theDevice == -1 ? rxSysGetBootDevice() : theDevice;`).
  `rxfileut`, `rxsys` and `rxfile` use `if (theFunc == 0) ...` instead.
- **Getters by index** set a result and return it once; a lookup that fails
  either returns early or ends in `else result = 0`, and only one of them
  matches (the second when the game has no tail call).
- **Loops.** `for (;;)` and `while (1)` are not the same for this compiler: the
  second gets its test copied to the bottom (`GetIdentString`). `while (1)` with
  a `break` to a `return 0` differs from `return 0` inside it (`GetIdent`).
  Plain `out[i++] = c; out[i] = 0;` gives the moving pointer that m2c shows
  after the loop's constants; a pointer written by hand comes before them.
- **Lists** have a header node. A walk that removes keeps `next` and moves it
  first. Linking and unlinking are macros in `do { } while (0)`; so are the
  repeated RPC packets. Inline functions there leave copies of the arguments.
- **Inline functions**: `AppendName(out, name)`, `IsCrlf`, `IsBlank`, the
  comparison of two 64-bit counts. `CreateSemaDirect` is a static copy in each file.
- **Repeated text**: the switch over `sceCdGetError` is written out in every
  function that has it, and the compiler merges the ends. The order of its cases shows.
- **volatile** where the threads share: `gThBgHead`, `gThBgTail`,
  `gCdStatus`, a request's thread, and `m_done`, `m_requests` and `m_left` of
  an open file.
- `printf` as the last call of a function that returns nothing needs a
  prototype without a result (`RX_THREAD_PRINT` in `rx/rxth.h`).
- A parameter that takes another value, or a variable used for a second thing,
  decides registers: `name = ExtractFileName(theName);` used twice matches
  where two variables do not (`rxSysSetBootFileName`).

## Data and the build

- `// C .data/.bss: <reason>` at the top of a file with asm functions says that
  all its variables are in C. The asm finds them by their names of
  `config/symbol_addrs_manual.txt`, with `// size:0x...` for tables.
  Such a file must define every byte of both sections.
- `rx/rxdebug` is all C but keeps its variables in asm (`// asm .data/.bss:`): its
  font of 96 letters is a picture of the game's, and those are not committed.
- A string of code that the compiler throws away stays in `.rodata`
  (`rxSysRebootIop` has three): only the full build shows that it is missing.
  So do the order of functions, of strings and of two equal stores, which a
  comparison function by function, with the relocations left out, cannot see.
- `libkernl` keeps its kernel patches, which are MIPS code, inside `.data`, and
  splat takes words of them for pointers into `rx/`'s buffers.
  `config/linker_extra.ld` gives the addresses of those, and of one that the font seems to point to.
- The files are C but called `.cpp`; `host_check` compiles them as C++, so `void *`
  needs its cast, and an EE `long` in a structure is `long64` or `u_long64`.
- The port leaves `src/rx/` out, as it does `src/sdk/`: `port/src/sdk/rx*.cpp` are the
  host's versions, with the same names.
- Names and boundaries: `config/splits_manual.tsv`, each with its evidence.
