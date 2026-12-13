# port/: the PC build (milestone 1, skeleton)

A CMake project that compiles the game's C/C++ (`src/`, the 129 files that
`tools/host_check.py` checks) for **32-bit x86**, links it with stubs for
everything that is still assembly, and runs the game's `main` in a SDL3
window. It does not render: each PS2 vsync clears the window and swaps.
The goal of this milestone is a binary that starts, so the work can see
where init stops and why.

Nothing from the game is in this directory or in the build: the ELF and the
disc are read at run time from the user's own copies, given on the command
line. The PS2 build (`tools/configure.py`, `ninja`) does not read `port/`.

## Build

Needs CMake 3.20+, Ninja (or Make), Python 3, and a 32-bit C/C++ toolchain.
SDL3 comes from the system (`find_package(SDL3)`) or, when there is no
32-bit SDL3 installed, from SDL's release tarball (3.4.22, pinned by
SHA-256) built statically. `-DROR_SDL3=system|fetch|auto` (default `auto`).

**Linux** (Debian/Ubuntu):

```sh
sudo dpkg --add-architecture i386 && sudo apt-get update
sudo apt-get install cmake ninja-build python3 g++-multilib pkg-config \
    libx11-dev:i386 libxext-dev:i386 libxcursor-dev:i386 libxi-dev:i386 \
    libxrandr-dev:i386 libxss-dev:i386 libxfixes-dev:i386 libxtst-dev:i386 \
    libxkbcommon-dev:i386 libudev-dev:i386 libgl-dev:i386
cmake -S port -B build/port -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/linux-i686.cmake
cmake --build build/port
```

(The X11 `:i386` packages are for SDL's X11 video driver. Without them SDL
still builds, with only its dummy and offscreen drivers.)

**Windows**, with MinGW-w64 (MSYS2's *mingw32* environment, or a cross
compiler from Linux):

```sh
# MSYS2 mingw32 shell: pacman -S mingw-w64-i686-{gcc,cmake,ninja,python}
cmake -S port -B build/port -G Ninja
# Linux → Windows: apt-get install g++-mingw-w64-i686-posix
cmake -S port -B build/port-mingw -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/mingw-i686.cmake
cmake --build build/port-mingw
```

MSVC is not supported: the game's sources name the functions still in
assembly with GCC's `__asm__("label")`, which MSVC does not have. clang
(`-target i686-pc-windows-gnu`) should work like MinGW but was not tried.

## Run

```sh
build/port/rorpc --elf SLUS_214.48 --iso RuleOfRose.iso
build/port/rorpc --headless --frames 120 --timeout 5   # no data: how far init gets
```

| Option | |
|---|---|
| `--elf PATH` | the game's executable (SLUS_214.48, USA). Its sections are copied to the PS2 addresses (the SHA-1 is checked; `--allow-unknown-elf` skips that) |
| `--iso PATH` / `--disc DIR` | the disc, served as `cdrom0:` (ISO 9660, names matched without case and without `;1`) |
| `--frames N` | exit 0 after N vsyncs |
| `--timeout S` | exit 4 if no vsync comes for S seconds, with where the game thread is |
| `--headless` | SDL's dummy video driver and no OpenGL (for CI) |
| `--no-gl` | a window without a GL context |
| `--stop-at-first-stub` | exit 5 at the first call of a function without a body |
| `--quiet-stubs` | no log line per first stub call |
| `--assert-abort` | exit 8 at the first failed `ASSERT` (default: log it and go on) |
| `--log PATH` | also write the log to a file |
| `-- args` | arguments for the game's `main` (after `cdrom0:\SLUS_214.48;1`) |

Exit codes: 0 frames done or window closed, 2 usage, 3 crash, 4 hang,
5 stub, 6 setup (memory, ELF, SDL), 7 the game's `main` returned, 8 assert.

At exit the log lists every stubbed function in the order of its first
call, with its PS2 address and the file of `config/splits.tsv` it belongs
to. A crash names the guest function (from `symbols/symbol_addrs.txt`) when
the fault is a jump into PS2 code, and the host function and line
otherwise (`addr2line -f -C -e rorpc ADDR`).

`host0:` (logs and dumps the game writes to the development host) is the
directory `./ror-host0/`.

Controls: arrows, Enter (start), Backspace (select), Z ✕, X ○, A □, S △,
Q/W L1/R1, 1/2 L2/R2; or any SDL gamepad.

## How it links

1. **The game's objects** (`ror_game`, one object per `src/` file, built
   with `TARGET_PC NON_MATCHING AVOID_UB`, `-std=gnu++98 -m32`) are
   combined with `ld -r` into `gen/game.o`, where `objcopy` renames the
   symbols in `tools/game_symbols.syms`: the game's global `operator
   new/delete` (they allocate from the game's own heap and would otherwise
   serve libstdc++ and SDL too) and `_end`.
2. **`tools/gen_link.py`** lists what `game.o` references that nothing
   defines and resolves each name:
   - *absolute*: game data (`D_XXXXXXXX`, named data in
     `symbols/symbol_addrs.txt`) becomes a linker symbol at its PS2
     address, so it reads the bytes `--elf` copied there;
   - *alias*: the same symbol under another spelling (a GCC 2 label of a
     C++ function the C code defines under its Itanium name; the `_` of
     i386 PE/COFF; a structor whose `asm` label GCC ignored);
   - *stub*: a function that is still assembly. The stub has the
     signature of the declaration (from the objects' DWARF), logs its first
     call and returns zero;
   - *vtable*: the Itanium vtable of a class whose virtuals are all
     assembly: 64 slots that each log the call;
   - *host*: the C library.
   It writes `gen/ror_stubs.c`, `gen/ror_guest.ld`, `gen/missing.tsv` (one
   row per name, with how it was resolved) and `gen/boot_path.md` (the
   stubbed functions reachable from the game's `main` through direct calls,
   with the shortest call path to each).
3. **The runtime** (`src/host`, `src/sdk`): guest memory, the ELF loader,
   the disc, the window, crash and hang reports, and hand-written
   replacements for the parts of the SDK the start-up needs (libgraph,
   libdma, libpad, the IOP file calls of sif, libcdvd, kernel calls).

### Guest memory

The game's code uses PS2 addresses as plain pointers (data symbols,
`0x70000000` scratchpad, hardware registers), so the port reserves them at
the same addresses in a 32-bit process: RAM `0x00100000-0x02000000`, the EE
registers `0x10000000` (64 KiB), VU memory `0x11000000` (64 KiB), the GS
registers `0x12000000` (8 KiB) and the scratchpad `0x70000000` (16 KiB).
The memory is readable and writable but not executable, so a call through
a pointer into PS2 code (a vtable of the ELF, a callback) faults and is
reported as such. On Windows the executable is linked at `0x40000000`,
without ASLR, with a 256 KiB main stack, so that nothing of the process is
placed in the PS2 range before the reservation.

## Where init stops today (2026-12-13, no ELF, no disc)

`rorpc --headless --frames 120 --timeout 5` on Linux: the game's `main`
runs `rxSysInit`, `heapInit` (on host memory), the pad, memory card and
GS set-up, reaches its first vsync, then crashes in `func_001E1FA4`
(`src/game/gamsnd.cpp:514`) on a null `m_channels.m_begin`: the sound
manager inside the global `GamMan` (`D_007812C0`) was never constructed.

Stops, in order (the second and third were reached by working around the
one before in a debugger):

1. **Global constructors do not run.** On the PS2, crt0's
   `__do_global_ctors` (asm) walks the ELF's `.ctors` list before `main`.
   The constructors are in C (`func_001E0DF0` builds the `GamSndMan`), but
   the list and the functions that call them are not. Next step: run the
   guest `.ctors` entries that are C, mapped by address, before `main`.
2. **The i3d package version check** in `MagSystem::init`
   (`src/mag/magsystem.cpp:259`) compares 36 structure sizes with
   `func_0021F1A8`, which is assembly (a stub returning 0), and loops
   forever on a mismatch. On a PC the sizes will differ anyway until the
   layouts match; the check has to be skipped or answered on the PC.
3. **The disc.** `MagScene::func_00131A28` (`src/mag/magscene.cpp:556`)
   reads `cdrom0:\DATA\CMNTEX\LOADING.BIN`; with no `--iso` the open fails,
   `ASSERT(p)` logs, and `func_00104E64` (`src/utl/utltm2.cpp:55`)
   dereferences the null header. Not tried with a disc.

`gen/boot_path.md` has the static list: 159 stubbed functions are
reachable from `main` through direct calls (99 game, 47 rx, 13 SDK at the
time of writing); calls through vtables and function pointers are not
seen there.

## Known limits

- No rendering, no sound, no VU/DMA: the GS and DMA calls are logged and
  return success.
- Pointers stored in the ELF's data (vtables, callbacks, jump tables) point
  to PS2 code; following one faults.
- Without `--elf` all game data is zero.
- `T0_COUNT` and the other timers do not count.
- The uncached mirrors `0x20000000`/`0x30000000` are not mapped.
- Some structures do not have the PS2 layout yet (`long` is 64-bit on the
  EE and 32-bit here, so the GS register structures such as `tGS_PMODE`,
  built from `unsigned long` bit-fields, are 12 bytes here and 8 there), so data read
  from the ELF or the disc through them is misread. That is fixed in the
  headers, not here.
- A few functions are declared differently in different files (for
  example `rxGsVSync` returns `int` in one and `void` in another). A
  generated stub follows the declaration in its DWARF; the hand-written
  ones follow the SDK.
- `DogActor::getNodeIndexByName` is declared without a body in
  `unk/EffFire1.cpp` and defined nowhere; it is a stub with no PS2 address.
- Windows was only cross-built; it was not run (see the task report).
