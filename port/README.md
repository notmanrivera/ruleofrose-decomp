# port/: the PC build

A CMake project that compiles the game's C/C++ (`src/` without `src/sdk` and `src/rx`, the files that
`tools/host_check.py` checks) for **32-bit x86**, links it with stubs for
everything that is still assembly, and runs the game's `main` in a SDL3
window. The pictures come from a software version of the PS2's graphics chip.
Today it plays the first chapter and part of the second, with music and sound effects
(see "Where it is today"), on Linux and on Windows. The first outdoor scene runs
at about full speed on a 16-thread PC, with little to spare.

Nothing from the game is in this directory or in the build: the ELF and the
disc are read at run time from the user's own copy, chosen in the first
screen or given on the command line. The PS2 build (`tools/configure.py`, `ninja`) does not read `port/`.

## Build

Needs CMake 3.20+, Ninja (or Make), Python 3, and a 32-bit C/C++ toolchain.
SDL3 comes from the system (`find_package(SDL3)`) or, when there is no
32-bit SDL3 installed, from SDL's release tarball (3.4.22, pinned by
SHA-256) built statically. `-DROR_SDL3=system|fetch|auto` (default `auto`).

**Docker** (both targets, nothing to install): `docker build -t ror-port
docker/port`, then run the commands below inside it with the repository at
`/work`.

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

**32-bit ARM Linux** (ARMv7-A with NEON and hard float, the processor of the
PS Vita), cross-built and run under `qemu-arm`:

```sh
sudo apt-get install cmake ninja-build python3 g++-arm-linux-gnueabihf qemu-user
cmake -S port -B build/port-arm -G Ninja -DROR_SDL3=fetch \
    -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/linux-armhf.cmake
cmake --build build/port-arm
ROR_RUN="qemu-arm -L /usr/arm-linux-gnueabihf" port/tools/smoke.sh build/port-arm/rorpc
```

`-DROR_ARM_MODE=thumb` builds Thumb-2 code. It passes the smoke test and nothing
more: it has not been run with the game's data nor on a real ARM machine. On
Ubuntu `g++-arm-linux-gnueabihf` and `g++-multilib` exclude each other, so it
needs a machine or a container of its own, not `docker/port`.

**PS Vita**, with [vitasdk](https://vitasdk.org) (tried with the release and the
checksum that `.github/workflows/checks.yml` names; its one package is unpacked at
`/usr/local/vitasdk`, or where `VITASDK` says):

```sh
cmake -S port -B build/port-vita -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/vita.cmake
cmake --build build/port-vita          # rorpc.vpk, some 3 MB
```

`-DROR_MORE_MEMORY=OFF`, the default there, leaves out the 64 MB for `--improve models`.
`rorpc.vpk` installs as "Rule of Rose (port)", title id `RORP00001`
(`-DROR_VITA_ID`). It holds the program and an icon of our own, nothing of the
game's. `notes/VITA_TEST.md` says how to try it.

`-DROR_GAME_SSE=ON` (x86, off by default) rounds the game's floats after each
operation, as the PS2 and ARM do; the x87 that is used otherwise keeps more bits in between.
The pictures change a little and are then ARM's. Run `port/tools/aligned_moves.py BUILD_DIR`
after a change to the flags: the game copies 16 bytes to places that are not a multiple of
16, which most SSE instructions refuse. It is fine at `-O0` and `-O1`; with
`-DROR_GAME_OPT=-O2` one function keeps such a value on the stack. (Still to the nearest
float, on every system: the PS2's own unit rounds towards zero.)

`-DROR_GAME_ZERO=ON` (on x86 with `ROR_GAME_SSE`; ARM needs nothing else; off by default) rounds the game's floats towards zero, and takes
denormals for zero, as the PS2 does. Everything else keeps its rounding: `tools/zero_calls.py` puts a few
instructions between the game and each function outside it (C library, SDL, runtime), and `GameFloat`
(`host/runtime.h`) goes around the runtime's calls into the game. The log says so if a vsync finds the wrong
mode on either side. The runtime's own arithmetic does not change: `tests/arith.sh` gives the same sums. What still differs from a PS2:

- 72 of the game's functions add, subtract, multiply or divide in `double`, most to keep an angle within a turn. The PS2 does
  that in software, to the nearest; here it goes towards zero, for it is the same unit.
- A division by zero gives infinity, on the PS2 the largest float. (An overflow gives the largest float in both.)
- `sinf`, `cosf`, `fmodf` and `powf` are this system's, to the nearest. The PS2's are newlib's, on its own unit. (`asinf`, `acosf`,
  `atanf`, `atan2f` and `tanf` are the PS2's in every build: `src/sdk/ps2math.c`.) `sqrtf` is one instruction there and rounds as the game does.
- The PS2's multiplier is said to be one bit low now and then, even towards zero (a guess: not checked).
- A crash report does not see past those instructions: it names fewer callers.

MSVC is not supported: the game's sources name the functions still in
assembly with GCC's `__asm__("label")`, which MSVC does not have. clang
(`-target i686-pc-windows-gnu`) should work like MinGW but was not tried.

## Play

Open the program with a double click. The first time it asks for your own disc,
the American one (SLUS-21448), as an `.iso` file: choose it, or drop it on the
window. It checks it (another edition, a changed, compressed or cut file is
refused, and it says why) and remembers where it is. Then it asks how to play:
*Recommended* (wide screen, twice the resolution, 60 pictures a second, smooth
letters, quick save and fast scenes; as hard as the original), *As on the PS2*
(nothing added) or *Choose one by one*. "Improvements" changes that later; what
was chosen by hand stays in `ror-settings-before.txt`. The same
screen has the language of the program's own words (English
at first, or Spanish), that of the game's texts (the others need the European
disc too), full screen and the folder of the saved games. The arrows and Enter, the
mouse or a pad work. In the game Enter skips the films, F1 opens the
improvements and F11 changes the full screen. The improvements that change how
the game is drawn or loaded wait for the next start: on leaving the list it asks
whether to start again now. For a disc in the drive choose its `SYSTEM.CNF`.

What it keeps (`launcher.txt`, the settings, the memory card, the log
`ror-log.txt` and those of the four games before, `ror-log-1.txt` the newest) is
in one folder of the user: `%APPDATA%\ruleofrose-decomp` on
Windows, `~/.local/share/ruleofrose-decomp` on Linux. With an empty
`launcher.txt` beside the program, everything is kept beside it.

The screen, its letters, its rose and the program's icon are drawn by our own
code (`src/host/chalk.cpp`); once there is a disc, the blackboard behind them is
read from it. The code is `src/host/launcher.cpp`. For tests, `ROR_HOME` is the
folder to use, and `ROR_LAUNCHER_TEST` a list of `FRAME:up`, `down`, `left`,
`right`, `confirm`, `cancel`, `drop=FILE`, `shot=FILE.bmp` and `quit`,
separated by `;`.

## Run with options

```sh
build/port/rorpc --play                                 # with what was chosen in the first screen
build/port/rorpc --iso RuleOfRose.iso
build/port/rorpc --headless --frames 120 --timeout 5   # no data: how far init gets
```

| Option | |
|---|---|
| `--play` | start with the disc, the language and the folder of the first screen |
| `--fullscreen` | all the screen; F11 or Alt+Enter change it at any time |
| `--elf PATH` | the game's executable (SLUS_214.48, USA), by default the one in the disc. Its sections are copied to the PS2 addresses (the SHA-1 is checked; `--allow-unknown-elf` skips that) |
| `--iso PATH` / `--disc DIR` | the disc, served as `cdrom0:` (ISO 9660, names matched without case and without `;1`) |
| `--text LANG` | the texts and the menus' drawn words in `es`, `fr`, `de` or `it`, taken from the European disc (see below), or `--text FILE`: a translation made by hand |
| `--euro-iso PATH` | the European disc (SLES-54218), needed the first time a language is used |
| `--frames N` | exit 0 after N vsyncs |
| `--timeout S` | exit 4 if no vsync comes for S seconds, with where the game thread is |
| `--headless` | no window (for CI) |
| `--no-gl` | a window that does not use the graphics card |
| `--card DIR` | the memory card in slot 1, a directory (default `./ror-card`); formatting it never erases files |
| `--screenshots DIR`, `--every N` | write the picture as `DIR/<vsync>.png` every N vsyncs (default 60), also with `--headless`. Game pictures: do not commit or publish them |
| `--wav FILE` | write the sound as a WAV file, also with `--headless` |
| `--draw-last N` | draw only the N vsyncs before each screenshot; the game goes on without pictures in between. For long `--press` lists on a slow machine; 60 gives the same pictures |
| `--press N:BUTTON,...` | press buttons by themselves, each at vsync N, for tests (`--press 2600:start`); `N-M:up` holds one, `N-M/60:cross` repeats it, `@FILE` reads the list from a file, and at `N:more` the game writes a screenshot and stops until that file has more items: a way to play step by step (see below for `keep` and `back`) |
| `--do N:WHAT=V,...` | for tests: at vsync N go to a `room`, get a `thing` (its uid), give the `foes` here or her (`hurt`) a blow of V, full `health`, set the story's `step`, begin a `chapter`, or get a thing for Brown to `smell` (0: the log lists what each thing makes him look for, and where it is), or `drop` what is in a place of her bag (1 to 12) |
| `--tour` | the game starts by itself, goes through all rooms of all chapters, and `tour.txt` says of each how fast it was, what the threads took and what was drawn (`src/host/tour.cpp`). It has a memory card of its own, `tour-card`. If the program stops, the next start says in which room and goes on after it. With a `tour-rooms.txt` (lines like `W001 A168`) it goes to those alone |
| `--improve LIST`, `--settings FILE` | optional changes to how the game plays, all off by default (see "Improvements") |
| `--keys NAME` | the keys, `modern` or `classic` (see the controls below) |
| `--prompts NAME` | the button pictures of the menus: `auto` (what was used last, the default), `keys` or `pad` |
| `--touch-buttons W` | L2, R2, L3 and R3 on touch panels, for a PS Vita has none of the four: `front` (a finger on a corner of the screen: L2 and R2 above, L3 and R3 below), `back` (the same four on the quarters of the panel behind), `both` or `off`. A PS Vita has `front`, for the hands that hold it touch the panel behind without a thought and the camera changed by itself; everything else has `off`. Both lower corners of the screen, touched together, open the options; the panel behind never does, for the hands that hold the console rest there. With the improvement `fingers` the screen is for that, and only the panel behind has the buttons |
| `--draw-threads N` | how many threads draw the software GS's pixels, 1 to 8 (by default two fewer than the processors there are) |
| `--ahead W` | a thread of the lowest priority does some of VU1's programs before their turn: `off`, `on`, or `check`, which does them twice and compares |
| `--chain N` | how what the game sends to be drawn is copied (`src/host/dma.cpp`): 3, the default, or 0, the way until 2026-12-30, to compare with. Both bring the same |
| `--queue MB` | how much drawing may wait for its thread, and how much of its memory is kept: less memory, and the game waits sooner. 4 on a PS Vita; by default 16, and what is kept has no limit |
| `--fast` | do not hold the game to 60 vsyncs a second |
| `--stop-at-first-stub` | exit 5 at the first call of a function without a body |
| `--quiet-stubs` | no log line per first stub call |
| `--assert-abort` | exit 8 at the first failed `ASSERT` (default: log it and go on) |
| `--log PATH` | also write the log to a file |
| `-- args` | arguments for the game's `main` (after `cdrom0:\SLUS_214.48;1`) |

#### Save states for tests

With `--headless --press @FILE` on Linux, two more items save playing a long
way again:

- `N:keep` stops like `N:more`, and keeps the game as it is at vsync N.
- `N:back` returns to the last keep in about 0.1 s. Write it with the vsync
  where the game stands. At the keep itself it returns to the one before.

After `back` the game waits at the keep for more items. The port cuts FILE
there, so FILE is always the whole way to the present; what it cuts goes to
`FILE.dropped`. The log says `kept vsync N` and `back at vsync N`: append the
next items only after that line. A crash, a hang or a failed `--assert-abort`
after a keep also returns to it. The same buttons then give the same pictures.

A keep is a process that waits, so it ends with the run (there is one more
`rorpc` for each; the newest plays) and cannot be used by another build. After
building a fix, play FILE again from the start. What the game wrote to the
memory card stays written.

Exit codes: 0 frames done or window closed, 2 usage, 3 crash, 4 hang,
5 stub, 6 setup (memory, ELF, SDL), 7 the game's `main` returned, 8 assert.

At exit the log lists every stubbed function in the order of its first
call, with its PS2 address and the file of `config/splits.tsv` it belongs
to. A crash names the guest function (from `symbols/symbol_addrs.txt`) when
the fault is a jump into PS2 code, and the host function and line
otherwise (`addr2line -f -C -e rorpc ADDR`).

`host0:` (logs and dumps the game writes to the development host) is the
directory `./ror-host0/`.

Controls: any SDL gamepad, or the keyboard and the mouse (`src/host/input.cpp`),
with two sets of keys, `--keys modern` (the default) and `--keys classic`:

| Action | Modern | Classic |
|---|---|---|
| `up` `left` `down` `right` | W A S D, arrows | arrows |
| `walk` (held; she runs otherwise) | Left Ctrl | |
| `confirm` (✕) | E, Enter, left button; F in the menus | Z |
| `cancel` (○) in the menus | Esc, Backspace | X |
| `call` (○) at play: Brown, come | F | as ○ |
| `skip`, held in a scene (`--improve skip`) | V | V |
| `dodge` at play (`--improve dodge`; without it, as `call`) | Space | C |
| `weapon` at play (`--improve weapons`; L3) | X | E |
| `save`, `load` at play (`--improve quicksave`) | F5, F9 | F5, F9 |
| `find` (△) | Q | S |
| `stay` (□) | G | A |
| `ready` (R1, held) | right button, Left Shift | W |
| `reload` (L1, the revolver) | R | Q |
| `camera` (R2; L2 does the same) | C, wheel | 1, 2 |
| `inventory` (Start) | Tab | Enter |
| `map` (Select) | M | Backspace |
| `zoom`, `reset` on the map (□, △) | wheel or Z, R | as □, △ |
| `previous`, `next` (L1, R1) on the map and in the storage | Q, E | as L1, R1 |

`key.ACTION=KEY,KEY` in the `--settings` file changes an action's keys (SDL's
names of them, `MouseLeft`, `WheelUp`...); a key taken from another action is
logged. `keys=classic` there picks the set and goes before those lines.

The menus show the key of each button while the keyboard or the mouse was used
last, and the pad's own buttons once the gamepad is touched
(`src/game/keycaps.cpp`; `--prompts` or `prompts=` keeps one of them). The keys
are drawn from the ones in use. The game's documents still name the buttons.

`--options FILE` takes options from a file: one a line, and after a space its value,
to the end of the line. Lines that start with `#` are for you:

```
# the American disc
--iso Rule of Rose.iso
--log log.txt
```

`--folder DIR` starts as a PS Vita does, where nobody gives a program options: the
folder is `ux0:data/ruleofrose` there. It becomes the current one, so the memory card and the
settings are in it. `options.txt` in it is read if there is one. The disc is the `.iso`
that lies there, whatever its name; with several, those that are not the American disc
are left out, and if more than one is left a plain screen of text asks which. If there
is none, the screen says so, or what is wrong with each. When the program stops for something
that went wrong, that screen says that too. All it says is in `messages.txt` in the folder; those of the
four runs before are `messages-1.txt` (the newest) to `messages-4.txt`. The file also
has the start in 13 numbered steps, each written to the disk before the next begins, and then how
fast the game goes and what memory it uses, each minute. `tools/vita_where.py` finds the code of an address of a
PS Vita's. `tests/folder.sh RORPC [DISC.iso]` tries it all. For tests, `ROR_SCREEN_PRESS=down,x;FILE.bmp` presses that screen's buttons and
keeps its picture. The code is `src/host/start.cpp`.

## Improvements

The port plays as the original does. These changes are optional; each has its
own switch, and the matching PS2 build never contains them (their hooks in
`src/` are under `#ifdef ROR_ENHANCE`, their code in `src/game/enhance.cpp`,
their values in `src/host/enhance.cpp`).

```sh
rorpc ... --improve all                 # every one, at its "on" value
rorpc ... --improve getup,boss=3,map    # some of them
rorpc ... --settings ror.txt            # the same, one name=value a line, # for comments
```

They can also be changed in the game: Esc while Jennifer can be moved, F1 at any
time, or both sticks pressed in, opens a screen over the stopped game. It writes
what it changes to the `--settings` file, or to `ror-settings.txt` in the current
folder, which the game reads by itself (not with `--headless`).

| Name | on | off | |
|---|---|---|---|
| `getup` | 2.5 | 1 | speed of lying there and getting up after a fall (a fall takes 340 vsyncs in the original, 188 with it) |
| `mercy` | 60 | 0 | frames (30 a second) without damage or being taken hold of once she is up again |
| `swing` | 1.5 | 1 | speed of a blow |
| `reach` | 1.5 | 1 | size of the spheres a blow hits with |
| `cancel` | 1 | 0 | letting go of R1 before a blow lands stops it |
| `aim` | 1 | 0 | the revolver shoots where she aims, not up to 10 degrees to either side |
| `boss` | 2 | 1 | damage to bosses; not to Gregory, who has to be left alive for the good ending |
| `brown` | 100 | 0 | Brown bites every foe, not only two kinds of them: what a bite takes (a blow of hers takes some 330); it stops what the foe was doing |
| `stay` | 1 | 0 | The common foes she beat neither get up again, nor are replaced, nor are there when she comes back, until the story moves on (or a game is loaded); the waves some fights are made of still come |
| `quicksave` | 1 | 0 | F5 (`save`) saves wherever she can be moved, F9 (`load`) goes back there; the options screen has both too |
| `autosave` | 1 | 0 | Each room and each step of the story is saved by itself, apart from the quick save |
| `retry` | 1 | 0 | After her death she goes on from the newest of those two, not from the title; from one of the second kind with half her health at least |
| `space` | 1 | 0 | Things found with all 12 places taken go to the storage; for one the story needs, a coin, film, record or the like makes room instead |
| `sort` | 1 | 0 | The item menu opens with the things in order: weapons, food, the dog's, the story's, the rest |
| `weapons` | 1 | 0 | L3, or the `weapon` key, takes the next weapon she carries |
| `menu` | 1 | 0 | the item menu starts on an action that can be used, wraps around (one press up from the top is Drop) and shows the chosen one in yellow |
| `map` | 1 | 0 | Select opens the map even when its item is not carried |
| `touch` | 35 | 0 | when the cross button finds nothing, doors, people and things this much farther answer too |
| `camera` | 1 | 0 | the right stick or the mouse takes the camera and turns it around her; L2, R2 or C gives it back to the game |
| `music`, `voices`, `effects` | 1 | 1 | loudness of each, 0 to 2 (films keep theirs) |
| `grain` | 1 | 1 | the film grain over the picture, 0 to 1 |
| `finegrain` | 1 | 0 | the remaster's look: that grain drawn anew by the graphics card, small and soft as on film, most in the middle tones. As strong as the game wants it in each place, times `grain`; not on a PS Vita |
| `resolution` | 2 | 1 | the picture drawn by the graphics card (OpenGL 3.3) so many times larger each way, 2 to 4; 1 is the original, drawn by the processor |
| `card` | 1 | 0 | the graphics card draws the original size too: lighter for a slow processor, and nearly the same picture. On a PS Vita, its graphics chip; there 2 takes the GS's own texture filter, slower (`notes/VITA_GXM.md`). Not seen on a console yet |
| `smooth` | 1 | 0 | 60 pictures a second instead of 30: between two pictures of the game, one with everything half way. The game itself goes as always. Drawn by the graphics card (OpenGL 3.3); without it, 30 |
| `wide` | 1 | 0 | the scene seen 4/3 as wide, for a 16:9 screen; menus and texts keep their shape, films stay at 4:3 |
| `bright` | 1 | 1 | the picture brighter, up to 2, the dark parts most |
| `textures` | 1 | 0 | larger textures in place of the game's, from the folder `textures` beside the saves, or `--textures DIR` (see "Restored textures") |
| `models` | 1 | 0 | better models in place of the game's, from the folder `models` beside the saves, or `--models DIR` (see "Better models") |
| `corners` | 0.5 | 0 | the remaster's look: soft shade where things meet, 0 to 1. Drawn by the graphics card, like the next two; menus, texts and films stay as they are, and `all` leaves the three alone |
| `vignette` | 0.25 | 0 | ... the scene darker towards the edges of the picture, 0 to 1 |
| `colour` | 0.5 | 0 | ... cool shadows, warm lights and more contrast, 0 to 1 |
| `look=remaster` | | `original` | sets those three and `finegrain` |
| `find` | 1 | 0 | Brown leaves prints while he searches; a line says which room the trail goes on to, or why he gives up; he tries again when he is only stuck, and always comes when called |
| `marks` | 1 | 0 | the map marks the doors she knows of: open, locked, with their key in her hands, not tried in this chapter; the one nearest the middle says it in words |
| `glows` | 1 | 0 | the glow of a candle or lamp no longer cuts, along a straight line, the glow behind it (a fault of the game) |
| `letters` | 1 | 0 | the texts drawn at the size of the picture, with smooth edges; it needs `resolution` 2 or more |
| `shade` | 0.5 | 0 | with `letters`: darkens the picture behind the words, 0 to 1 |
| `hide` | 1 | 0 | the things to find that the story does not need (food, coins, films, records, things to trade) lie in each other's places, another way with each number up to 99. It holds from the next chapter or loaded game on; `all` leaves it alone |
| `dress` | 1 | 0 | the clothes a finished game gives Jennifer: 1 doll, 2 gothic, 3 tennis, 4 nurse, 5 octopus; not in the chapters where the story has its own |
| `coat` | 1 | 0 | Brown's: 1 crab, 2 stuffed toy, 3 chair, 4 gothic |
| `feats` | 1 | 0 | 23 achievements, kept in `feats.txt` beside the memory card's files; the menu goes through them |
| `fingers` | 1 | 0 | a touch screen: sliding chooses, a tap confirms (zooms the map), two fingers cancel, three open the options; the map and the free camera are dragged. The mouse drags the map without it |
| `rest` | 1 | 0 | the game stands still, and silent, while its window is minimised or the system puts it in the background |
| `dev` | 1 | 0 | tools to try the game, at the end of the menu: go to a room, get a thing, set the story's step, bring down the foes here, full health; they can break a game, and `all` leaves them off |
| `photo` | 1 | 0 | P (or its line in the menu) stops the game and frees the camera; the pictures go to the `Rule of Rose` folder of your pictures, or `--photos DIR` |
| `captions` | 1 | 0 | the sounds that tell something (steps, voices, knocks, Brown) in words, at the side they come from |
| `goal` | 1 | 0 | a line high on the map says what to do now, by the step the story is at |
| `sign` | 1 | 0 | the key (or button) shows under the picture when a door, a person or a thing would answer it here |
| `hurt` | 1 | 1 | damage she takes, times this (0 to 4) |
| `strike` | 1 | 1 | damage she deals, times this |
| `difficulty=story` | | `original` | sets the last two and `boss`: `story`, `original` or `nightmare` |
| `skip` | 1 | 0 | R3 or V, held, runs scenes, films and waits as fast as the PC can, silent; it stops by itself once she can be moved. The key shows low at the right as a scene begins, and when another is pressed |
| `doors` | 1 | 0 | going from one room to the next (a walk, a fade and the loading, some 3 seconds) runs as fast as the PC can: only the loading the first time through a door, all of it from then on; messages and scenes there do not |
| `dodge` | 1 | 0 | ○ with the weapon ready, or the dodge key, is a quick step the way the stick points (back, if it is let go) that no blow or grab reaches; it costs a little stamina |

The same menu has two lines that need no option: *Films* shows again a film
seen so far, and *Record* plays a piece of music heard so far in place of the
room's. `gallery.txt`, beside the memory card's files, keeps which.

## Restored textures

`--improve textures` draws the scene with larger textures that you make from
your own disc, room by room (Python 3 with numpy and Pillow, and the program
[Real-ESRGAN ncnn](https://github.com/xinntao/Real-ESRGAN/releases)):

```sh
python port/tools/textures.py --iso RuleOfRose.iso --list
python port/tools/textures.py --iso RuleOfRose.iso --room au_vipwa --out room
python port/tools/restore.py --esrgan realesrgan-ncnn-vulkan --in room --out textures
```

For the whole game: `--all-rooms` and `--group ITEM` (or `FIX`, `DOOR`...; repeat
it) in place of `--room`, then `restore.py --more`, which goes on from where it
was stopped; it takes hours and some 10 GB.

`restore.py` holds each one to the original's colours and shapes and prints how
far it is from them. A file is `NAME.png`, 1 to 8 times the original's size,
where NAME is a number made from the original's pixels: `--dump-textures DIR`
writes what the game draws with those names, so one painted by hand works too.
Alpha is the PS2's (128 is solid). They are read in the background; until then
the original shows. They come from the game: do not commit or publish them.

## Better models

`--improve models` reads whole rooms and characters that you make from your own
disc (Python 3 with numpy and Pillow; [Blender](https://www.blender.org) 4.0 for
the rooms):

```sh
python port/tools/characters.py --iso RuleOfRose.iso --out models
python port/tools/characters.py --iso RuleOfRose.iso --out models --round BWN/bwn
python port/tools/models.py --iso RuleOfRose.iso --room au_vipwa --list
python port/tools/models.py --iso RuleOfRose.iso --room au_vipwa --out models \
    --blender blender --round au_vipwa_isu
python port/tools/characters.py --iso RuleOfRose.iso --out models --round ITEM
```

The first gives Jennifer, while you play, the mesh the disc has for the scenes
(10000 triangles, not 3000), on her own skeleton, so she moves as before; its hands are
closed as hers, its brows as worried as hers and its colours brought to hers. Only her everyday clothes; it
holds from the next start on. `--round` rounds others (the dog is `BWN/bwn`; a
group alone, `ENEMY`, is all of it): up to four times the triangles,
where it shows, on the curve their own
shading already draws, with the same points, pictures and bones. The
other two list a room's meshes and round the
ones named. The things seen close are `ITEM` (what she holds, finds or is
shown), the locks and boxes of `INST` (`INST/instdialkey`...) and, with
`--within 90`, what is smaller than 90 cm of `FIX`: their round sides are
rounded and their edges stay.
The files are the game's: do not commit or publish them.
With `models` on, the game has 64 MB more memory than on the PS2: 16 for each
picture's drawing orders, which many round characters at once overflow, and the
rest for the models themselves.

## Other languages

The US disc has only English. The European one (SLES-54218) has the same texts
in five languages, so `--text es --euro-iso RuleOfRoseEU.iso` pairs both discs'
texts, once, and writes the pairs beside the memory card: `text-es.tsv` (the
texts) and `text-es.pic` (the menus' pictures with words). After that
`--text es` is enough. Those files are the game's: do not commit or publish
them. The voices, the films and the names drawn on the maps stay in English, and so does what
the European disc has in English too (the months, some letters).

`text-es.tsv` is plain UTF-8: the US text, a tab, what to show instead. For a
language no disc has, copy it, change the second column and give it with `--text
FILE`; lines left out stay in English. The codes that begin with `#` (`#n` a
new line, `#K003` wait for a button) stay where they are. Besides ASCII there
are: `áéíóúüñ¿¡çãõâêôàèìòùäößîïûëœªº«»`, their capitals and `°`. The port's own words
(its options, its notices) can be translated in the same file; its Spanish is
in `src/host/words_es.h`.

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
   - *wrapper*: a function the game defines under the other compiler's name
     and rules (GCC 2 has one destructor, with a flags argument; constructors
     return `this`);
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

### The parts still in assembly: the bridge

The renderer library `mw/i3d` is not all C yet. A function of it whose
signature is known does not get an empty stub: `src/host/ee.cpp` runs its
MIPS code from the user's ELF in an interpreter (with VU0, `vu.cpp`), on the
same memory. Calls go both ways, so each function can move to C by itself.

### Pictures and movies

`sceDmaSend` (`src/sdk/libdma.cpp`) walks the DMA chain, copies its data and
returns; the game sees the transfer as finished. The rest is a chain of threads
(`stage.cpp`), each doing its jobs in order: one for VIF1, its unpacking and the
VU1 programs of the ELF (`vu.cpp`), one for the GIF (`gif.cpp`) and the GS with
its 4 MB of memory, swizzling included (`gs.cpp`), and up to eight that draw
pixels. At each vsync `video.cpp` asks for the buffer that the game chose and
shows the last one that is ready, usually of the vsync before; `--screenshots` waits for the picture of its
own vsync. With `--gs-trace` all but the pixels happens in the game's thread.

Movies: `src/sdk/libmpeg.cpp` hands the packets to the game's callbacks as
Sony's library did, and `src/host/mpeg2.cpp`, our own decoder, turns them into
pictures (what the disc has: progressive MPEG-2). Music and movie sound go through
`src/sdk/rxsnd.cpp`, which decodes the SPU's ADPCM and mixes one vsync at a time.
Samples in between go through the chip's own Gaussian filter (`g_spu_filter`).

### Guest memory

The game's code uses PS2 addresses as plain pointers (data symbols,
`0x70000000` scratchpad, hardware registers), so the port reserves them at
the same addresses in a 32-bit process: RAM `0x00100000-0x02000000`, the EE
registers `0x10000000` (64 KiB), VU memory `0x11000000` (64 KiB), the GS
registers `0x12000000` (8 KiB) and the scratchpad `0x70000000` (16 KiB). The
uncached views of the RAM (`+0x20000000`, `+0x30000000`) are not there: our code
does not use them, and the bridge maps them to the RAM.
The MIPS code in it is useless here: `guest_code_install` fills it with
breakpoints and, at the address of every function the port has (ours or a
stub), writes a jump to it. So a callback read from the ELF's data works, and
one to a function we do not have is reported by name. Two other
things in that data have GCC 2's layout and are converted at start: the
vtables that constructors written as C point to (`_vt$...`; a table of ours
takes the name) and the pointers to member functions. The game's own heap is
at its PS2 address, because the jumps in scripts only reach the low 256 MB. The game runs on a
stack below `0x80000000`, because it does signed arithmetic on addresses.
Windows places blocks of its own at `0x00200000` in every process, so there the
RAM is the program's own first section (`tools/pe_script.py`): it is linked at
`0x00100000`, without ASLR, and its code starts at `0x02000000`. The game and the
generated code are compiled with `-mabi=sysv`, so methods get `this` on the
stack, as on Linux and as the functions written in C expect it.

**At another place** (`-DROR_GUEST_AT`, Linux only). A PS Vita does not let a
program choose its addresses, so the RAM can also lie elsewhere: at an address
(`-DROR_GUEST_AT=0x41230000`) or in an array of the program
(`-DROR_GUEST_AT=program`, with `-DROR_PROGRAM_AT=0x81000000` for the whole
program there, much as a Vita has it). Then:

- the names of the game's data are places in that RAM (`gen_link.py --moved`);
- the pointers inside the ELF's data are corrected once, after loading, from
  `data/guest_pointers.tsv` and what `data/guest_pointers_settled.tsv` decides:
  those to data get the distance, those to functions become ours. The log counts them;
- addresses without their top four bits, which i3d puts in its DMA tags, get
  them back where a tag is followed (`guest_whole`);
- the bridge corrects the addresses in its MIPS code as it makes them;
- no jumps are written in the PS2's code, and that memory is not executable. A
  call that still goes to an address of the PS2 stops, and the report says which
  function it wanted, whether the port has it, and who called;
- the game's stack goes above `0x80000000` if the RAM does.

Code of the port that has an address of the PS2 goes through `guest_at`, and
back through `guest_ps2` (`runtime.h`). The place has to be a multiple of
`0x1000`, inside one block of `0x10000000`, and its low 28 bits must not be the
program's own; the program says so at start.

The registers, VU0's memories and the scratchpad are then arrays of the program.
The game's code finds them through `EE_REGISTER`, `GS_REGISTER` and `SCRATCHPAD`
(`target.h`), the runtime through `hardware_at`; the bridge turns the addresses in
its MIPS code when it uses them. On Linux the PS2's four ranges are taken and
closed, so that a use of one stops the program and the report says so.

`-DROR_PROGRAM_AT=any` (x86) lets the system
choose, differently at each start (one that crosses a multiple of `0x10000000`
is refused: `setarch -R` before the program gives the same place always). `tests/places.sh DIR` builds and tries four places, with an ELF
made up by `tests/guest.cpp`. `src/mw/i3d.cpp` does its part
(`I3D_UNCACHED` is the RAM's top four bits, `EE_REGISTER`, `SCRATCHPAD`): the
library follows such addresses itself.

## Where it is today (2026-12-24)

With the game's ELF and disc: the game loads its packs, runs the first script,
checks the memory card, shows the publisher's screens, plays the logo and
opening movies and reaches the title menu, which answers to the pad. New Game
plays the opening, starts the first scene and opens the storybook "The Little
Princess", whose pages turn with left and right (circle closes it). Then Jennifer
walks with the pad, the pause menu opens, and the path by the fence leads to
the next area. The road goes around on itself, as in the game. A frame outdoors takes
about two times what it should. To see it without a window:

```sh
build/port/rorpc --headless --fast --frames 3000 --press 2600:start \
    --elf SLUS_214.48 --iso RuleOfRose.iso --screenshots shots --every 100
```

Without the ELF the game waits forever in the i3d version check
(`MagSystem::init` compares 36 structure sizes with a table of the ELF), so
the smoke test ends there with exit code 4.

`gen/boot_path.md` has the static list of stubbed functions reachable from
`main` through direct calls; calls through vtables and function pointers are
not seen there.

## Known limits

- No reverb: the game asks for it, but in the room whose sound chip was read
  (chapter 2's cafeteria, in PCSX2) its return volume is 0. Music, room sounds
  and the menu's effect are within 0.3 dB of PCSX2 there.
- Drawing is done by the processor (several threads, four pixels at a time),
  or with `--improve resolution=2` by the graphics card (`gsgl.cpp`, in a thread
  of its own that `gsgl_queue.cpp` gives its orders; `gsgxm.cpp`
  on a PS Vita).
- `rxfile` reads finish at once.
- Without `--elf` all game data is zero.
- `T0_COUNT` and the other timers do not count.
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
- Windows is cross-built on Linux and tested less: from the title to a loaded
  game and its menu it gives Linux's pictures, but for the random film grain.

## Checks for PC-only faults

Code that matches on the PS2 can still be wrong here. Two tools list the
usual reasons:

- `tools/call_check.py OBJDUMP game.o`: functions declared in one file with
  other argument types than their definition (an `int` for a `long long` moves
  the arguments after it on a PC).
- `tools/vtable_check.py rorpc SLUS_214.48`: classes that lack one of their
  virtual functions, so that the PC's vtable calls the base class.
- `tools/virtual_check.py OBJDUMP game.o SLUS_214.48`: virtual functions
  declared without an argument that the function they reach reads. On the PS2
  the register still holds the caller's value; here it is garbage.

With `--aapcs`, `call_check.py` tells which of its rows also go wrong on ARM,
where a missing argument moves the others in fewer cases.

`tests/arith.sh BUILD_DIR` compares the runtime's arithmetic (vector units, the
bridge's EE, UNPACK, the GS) with `tests/arith.sums`, which every processor must
give; first `cmake --build BUILD_DIR --target arith arith-plain`. After a change
that is meant to alter a result, `--write` makes the new sums. For a PS Vita it is a
package that compares by itself, `rorarith.vpk` (`notes/VITA_TEST.md`).

`cmake --build BUILD_DIR --target card && BUILD_DIR/card` draws lists of made-up GS
commands twice, by the processor and by the graphics card, and counts the pixels that
differ. For a PS Vita it is a package, `rorcard.vpk` (`notes/VITA_TEST.md`).

`batch` and `orders`, made the same way, are for changes of `gs.cpp` and `gsgxm.cpp`. `batch` sends a
made-up room through the GS's thread, says what each part took and whether each triangle came right;
for a PS Vita it is `rorbatch.vpk`. Where vitasdk's headers are (`ROR_GXM_HEADERS`, or `VITASDK` in
the environment), `gsgxm.cpp` is compiled for the PC too, over a stand-in for the chip's library
(`tests/chip_apart.cpp`), and `orders` prints a number for each of `card`'s lists: the chip got the
same draws, with the same settings and the same corners, if the numbers before and after a change are
the same. Settings that a draw gives again unchanged don't alter the number.

For a wrong picture, `--gs-trace N:FILE` lists what the GS and VIF1 received
in the two vsyncs before vsync N.
