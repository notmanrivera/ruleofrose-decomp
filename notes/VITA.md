# From the port to a PS Vita: what has to be built

Read from the code at 8edc5a33 and from SDL 3.4.22's sources; nothing here was
run on a Vita. **G** marks a guess, or something known from outside this
repository and not checked. What works today is in port/README.md: the port
builds for ARMv7 and its arithmetic gives what x86 gives, under qemu.

**In short:** let the PS2's memory lie anywhere and correct the pointers in the
game's data on loading; put a renderer at `func_0021FE68`, with a second door
for the 500 or so places where the game builds packets itself; do both on the PC,
where the software GS says whether the picture is right.

## 1. Memory

| What the port takes | MB |
|---|---|
| The PS2's 32 MB at 0x00100000: program, data, the game's heap up to 0x01FFF000 | 31 |
| 64 more above it, for `--improve models` only: left out of a Vita's program (`ROR_MORE_MEMORY`) | (64) |
| Program at `-O0`: 5.6 of code, the rest tables and names | 8 |
| Software GS: its memory, and a copy for textures that are also targets | 8 |
| Everything else the program keeps in fixed places | 1.3 |
| Registers, VU memories, scratchpad (four small ranges) | 0.2 |
| The C library's heap: pictures to show (4), packets on their way, VU1 decoded, sound, films | at most 61 |
| Stacks: 1 for the game, 256 KB for each of up to 6 threads | 2.5 |

A Vita program has 256 MB of main memory (365 if its package asks) and 112 for
graphics (vita-rust's book, and a comment in SDL). **Size is no problem**: the program asks for
about 180, 128 of them for the heap.
The rest is for the system's graphics library and SDL.
So the package asks for nothing: no `ATTRIBUTE2` in `param.sfo` (which gives 29, 77 or 109 MB
more and takes them from what runs beside the program, G) and no memory budget in the program's file.

**How that was measured** (`host/room.cpp`; the line `room:` in the log). With `--folder` each thread
paints its stack when it starts, and the heap is looked at every 30 vsyncs. The game on i686: the films, the title,
the storybook, the first road, chapters 2 and 3 begun by `--do`.

| | Used | Given on a Vita |
|---|---|---|
| Heap, as it was | 114 MB | |
| Heap, with `--queue 4` | 61 MB | 128 MB (`_newlib_heap_size_user`) |
| Game's stack | 30 KB | 1 MB (`sceUserMainThreadStackSize`) |
| VIF1, GIF and GS, each drawing thread | 8 KB at most | 256 KB (`_pthread_stack_default_user`) |

Half of the heap was the packets of jobs already done, kept for the next ones: up to 64 for each of three threads, each as
large as the largest it ever held. `--queue MB` limits what may wait for a thread and what is kept; a Vita has 4. The
pictures are the same, and on a PC the speed too. Without the option a PC does as before.

**Large blocks are not in the heap on a Vita** (`room.cpp`: `malloc` and `free` of the program's own, from 64 KB on). On the
console 21 to 29 MB were in use and the heap still grew, to 44 MB in seven minutes of play and to all of its 128 in five with
`--sample`: the jobs' blocks, another size in each vsync, left holes, and small things that stay fell into them. The same comes in the
emulator with made-up jobs, and stops when the small things are left out. Now each large block is of the system's, whole pages
in a few sizes, and some that were given back are kept. The log has them in a `room:` line of their own.

**Threads.** `std::thread` gives 4 KB of stack on a Vita unless the program says otherwise, and works only with all of
pthread linked in (`port/CMakeLists.txt`). The C library does not tell how many processors there are, so the number of threads that draw is
set: 3, as many as a program may use (G). `--draw-threads N` in `options.txt` tries others.

**Addresses are the problem.** The code reads 914 names at fixed PS2 addresses,
and the port writes jumps at those of the PS2's functions. A Vita program cannot
ask for an address: the system places it, near 0x81000000 (G). What needs the
old ones:

| Who | What to do |
|---|---|
| The 914 names in our C++ | `gen_link.py` makes them places in a section of ours instead of numbers. The compiler and the loader do the rest |
| Pointers inside the ELF's data (0x295F00 to 0x307FFC): tables, texts, vtables, callbacks | correct each once, after loading |
| Pointers to functions there | the same, straight to our function. Then no jumps have to be written, and no memory has to be executable, which a normal Vita program does not get (G) |
| Models, motions, collisions | nothing: they hold offsets, and i3d turns them into pointers on loading |
| Scripts (MIPS code, `vmRun`) | jumps are relative to where the script lies (`D_007B47D0`). Bit 31 marks a jump taken. `j` and `jal` kept the top bits of the place, which only worked from 0x80000000 to 0x87FFFFFF; with `ROR_GUEST_AT` they are left out. Their data too: a `lui` of 0x41, 0x42, 0x45 or 0x46 gives the script's own place (`vmOpLui`), any other stays a number |
| i3d's DMA tags | 36 places drop the top four bits of an address (`<< 4 >> 4`). They are put back where VIF1 follows a tag (`guest_whole`). But at seven of them the library follows the address itself, after `\| I3D_UNCACHED`, and at one more (`subAddrBase` in `func_002210F0`) without: there i3d.cpp has to put them back |
| The bridge (`ee.cpp`), whose MIPS code holds addresses | add the distance in its `mem()`, or finish the functions first |
| Registers and scratchpad: `T0_*`, `GS_*`, the IPU in `rxmpeg.cpp`, 0x70000000 in `i3d.cpp` | point the few macros at arrays of ours (`EE_REGISTER`, `GS_REGISTER`, `SCRATCHPAD`, target.h) |

Built since: `-DROR_GUEST_AT` (port/README.md, "Guest memory") does the first,
second, third, fifth, sixth, seventh and last rows on Linux, for i686 and ARM, and with it no code is written.
The registers and the scratchpad are arrays of the program (`hardware_at`, `runtime.h`).

**On a Vita the code and the data are two blocks**, each where the system puts
it. The DMA is also given tables of ours without their top four bits, and gets them back
from where the program lies. `guest_reserve` asks the system for both places
(`sceKernelGetModuleInfo`), and `guest_whole` looks in each, so what lies between them, or
another top digit for one of them, does no harm. On Linux the program is one block. If one of the two
crosses a multiple of 0x10000000 the program says so and stops; near 0x81000000 it cannot.

**Recommendation: correct the pointers.** The other way, linking the program so
that its own data lies at the PS2's addresses, is what the Windows build does
(`tools/pe_script.py`), and it needs a system that respects them.

The list of pointers has to be right: a number that looks like an address must
stay. `guest_member_pointers_install` tells how one such mistake kept Jennifer
on the floor. Take it from the disassembly, where splat has already said which
words are names: a file with places only, no game data. The owner has to make
it, as it needs the ELF.

## 2. Drawing

All models go through `i3dCallLocked`, that is `func_0021FE68`(stage, model, node
matrices, world, blend shapes). The stage holds what the scene set: lights,
camera, fog, texture. Below it the library builds DMA and GIF packets, and VU1's
own program does the transformation, the lights and the fog.

| A native renderer needs | Who has it | Missing |
|---|---|---|
| Parts of a model and which are seen | `func_0021FE68`, `func_00220098`, `func_00220838` | `func_00220290` (a kind of part) and the culling `func_002268B0` are asm |
| Vertices | each part's buffers: `func_0021FB50` puts two at VU 0x1DC and 0x22C and, per strip, two at 0x17 and 0x2B | their formats. Positions, normals, texture places and colours (G). Turn them into buffers once, on loading |
| Bones | node matrices are the third argument; weights in `m_itemData[5]` | `func_00225670` and `func_00225AF0`, which apply them, are asm |
| Blend shapes (faces) | `func_00220670` (weights of five channels), `func_00225498` | nothing |
| World matrix, camera | the fourth argument; `func_00226C58` | nothing |
| Lights | the lists of `DogLightSet` before `func_0021B148`: ambient, direct, point, spot, hemi, dist | nothing: the formulas are in [VU1.md](VU1.md) |
| Fog | `m_fogBlock`, `func_0021A158` | the function is asm; the formula is in [VU1.md](VU1.md) |
| Textures | `func_002193F0` and what follows (TIM2), the cache `func_00228650` | a hook that gives picture and palette. The chip reads paletted textures (G) |
| Material: tests, blending, filter | `func_00229678`, `func_0022A050` | `func_00229380` and `func_00229B70` are asm |
| Order | depth of the stage (`func_0021F7E0`), then of the draw (`func_00223298`) | nothing |

**The second door.** 21 files of the game call the packet functions some 500 times:
shadows, effects, menus, letters, the window frame. Rewriting each is not
needed: `func_0021B550` takes a GS register and a value, and the others add
quads. A layer that keeps those registers and turns each quad into a draw is a
small part of what `gs.cpp` and `gsgl.cpp` do already.

**Effects that read the picture back**

| Effect | How |
|---|---|
| Focus | `focusCopyPicture` copies the picture to 256 x 256 (frame 0x138), `focusDrawPicture` draws it back at a distance; up to three times |
| Shadow of a character | `sceneRenderShadowTex` draws it from the light into frame 0x118; `sceneDrawShadow` draws the ground again with it. Up to 10 |
| Menu over the game | `unk/0018BD94.cpp`: the last picture as a texture |
| Mirror | no reading: `sceneDrawMirrored` draws the model again |

Each is a target and a texture, which any chip does. On one that draws in tiles
every change of target costs (G), so join the focus passes.
`(A - B) * C + D` with 128 as one covers most blending with the chip's own
modes; what uses the alpha already on the screen needs care, as in `gsgl.cpp`.

`FPS60.md` wants the same door: a list of what was drawn (model, matrices,
state) at `func_0021FE68`, sent twice with other matrices. Build the list first
and let the renderer read only the list.

**Which interface?** `gsgl.cpp` is OpenGL 3.3. SDL's OpenGL for the Vita is ES
through libraries that are off by default. So write the renderer over a dozen
calls of our own (buffer, texture, target, state, draw), first for OpenGL, then
for the Vita's own library.

## 3. The rest of the machine

| | What the port uses | On the Vita |
|---|---|---|
| Threads | `std::thread`: one for VIF1, one for the GS, up to 8 drawing | done: see section 1. Three cores for a program (G). With a native renderer one drawing thread is left |
| Sound | 48 kHz float stream, mixed once a vsync | SDL has it, 16-bit stereo, and converts. Nothing to do |
| Films | our MPEG-2 decoder, on the game's thread | plain C++, it runs; speed unknown. The console's own decoder wants another format (G), so converting would be the player's step. Measure first, then give it a thread |
| Files | `std::filesystem` in the disc, card, launcher and gallery code | SDL gives `app0:/` and `ux0:/data/`. Whether vitasdk's `filesystem` is whole is not known; the uses are few |
| Saves | a folder of ordinary files | the same, in `ux0:/data/` |
| Controls | SDL's gamepad | done: SDL maps the pad. **No L2, R2, L3, R3 and no vibration** but on a PS TV (G). The camera is on R2 and L2, `skip` on R3, `weapons` on L3: they are on the touch panels, which SDL reports as two devices, one direct (front) and one not (behind); its mouse events from touch are off. **Only the one in front from 2026-12-30 on**: in each of the owner's runs the hands had touched all four quarters behind, and the camera changed without sense; with `front` it no longer does (`--touch-buttons`, `touch_press` in `input.cpp`) |
| First screen | asks for the disc with the system's window | SDL has no such window there, nor `SDL_CreateProcess`: list the `.iso` files of one folder |

**Compiler traps for vitasdk** (g++ 15.2, tried):

| | |
|---|---|
| Enums | as small as their values allow unless `-fno-short-enums`. The game's structs need the flag, and 14 structs of SDL's have such enums, so SDL needs it too: `port/cmake/vita.cmake` gives it to both. The C library and libstdc++ were built without, so the linker warns; I know of no call of ours that hands them one (G) |
| `int32_t` | is `int`, not `long` as I had guessed. No warning about a format in any file |
| `char` | has a sign already |
| Instruction set | Thumb by default. 52 of the port's own files were tried, and compile either way; `vita.cmake` asks for ARM code, which is what ran under qemu |
| `off_t` | **32 bits**, whatever `_FILE_OFFSET_BITS` says. The disc has more than 2 GB, so its image is read with the system's own calls (`host/disc_file.h`) |
| `_ctype_` and `_impure_ptr` | the C library is newlib, as on the PS2, and the game's table of names has both. `gen_link.py` would have given the PS2's table to the C library itself: `isspace` and the rest would have read zeros before the ELF is loaded |
| Constructors | get no `argc` and `argv`: only glibc does that. `main.cpp` read its options there |
| `symbol + number` in a linker script | becomes a number, not a place, and would stay behind if the program is loaded elsewhere. `LD_FEATURE("SANE_EXPR")` keeps it a place. On Linux `-DROR_PROGRAM_AT=any` tries that: the program lies elsewhere at each start |

Integer division by zero gives 0 there and stops the program on a PC.

**What is left before it starts**, by file. All 196 objects compile and link with
SDL and vitasdk's libraries (`port/cmake/vita.cmake`), and `vita-elf-create` takes the result.
Nothing was run on a Vita; in Vita3K the package plays the films of the start.

| File | What |
|---|---|
| `host/disc_file.h` | done: the disc's image goes through `sceIoOpen` and `sceIoPread`, with 64 bits. Tried on Linux with calls of the same form (`tests/disc.cpp`). A disc given as a folder of files still goes through the C library, which is enough for files below 2 GB |
| `host/crash.cpp` | nothing: a Vita program is not told of its own faults. The system writes a dump, `ux0:data/*.psp2dmp` (vita-parse-core's README). `start.cpp` leaves a trail instead: 13 numbered steps, each on the card before the next begins and on the screen until the game has a picture, then a line of speed and memory each minute; an exception of C++'s is told in words. `tools/vita_where.py` turns addresses into names and lines. How to try it on a console: [VITA_TEST.md](VITA_TEST.md) |
| `host/launcher.cpp` | not used: no window to choose a file, no second process (`SDL_CreateProcess`), no `/proc/self/exe` |
| `host/start.cpp` | done, in its place (`--folder`, port/README.md): everything is in `ux0:data/ruleofrose`, the disc is the `.iso` that lies there, and what goes wrong is told on a plain screen, drawn by SDL's software renderer straight into the display's memory (`sceDisplaySetFrameBuf`), and in `messages.txt` |
| `host/keep.cpp` | the quick save is a copy of the process (`fork`): off, as on Windows |
| `host/gsgl.cpp` | `host/gsgxm.cpp` takes its place there: the console's graphics chip, off unless `--improve card` asks for it (`notes/VITA_GXM.md`). Before that: SDL has no OpenGL there (its two ways to it, PVR and PIB, are off unless asked for when it is built, and need libraries that vitasdk does not bring), so `gl_start` says so and the software GS draws. Seen in Vita3K with `--improve resolution=2` |
| `host/video.cpp` | done: the window is 960 x 544, for SDL believes any size it is asked for; SDL's own gxm renderer shows the software GS's picture. If it does not start, or with `--no-gl`, SDL's software renderer draws in memory and `start.cpp` puts that on the screen: SDL's own window for that renderer is switched off in its sources on a Vita |
| `host/room.cpp` | done: the heap, the stacks and how many threads draw (section 1) |

### Films

`host/mpeg2.cpp` decodes, `host/film.cpp` does it on a thread of its own, up to three pictures ahead: always on a Vita, on a PC with `ROR_FILMS_AHEAD=1` in the environment. The game feeds the
decoder 2 KB at a time when it asks for a picture, too late to be ahead. So the thread takes the same data where the demuxer gives it to the game's queue of 512 KB, and a picture is
handed out only when the game has fed all that the decoder needs for it. The game gets the answers that it would get without the thread, in the same order. If it ever feeds something
else than what came, the log says so and the film goes on without the thread, from its next whole picture.

**Two threads for one picture** (task 45; `FilmHelper`, on a PC with `ROR_FILMS_AHEAD=2`, off on a Vita with 1). On the owner's console the films' thread worked some 16.5 ms in each vsync: 12.2 decoding, 4.3 for the colours. A
picture's slices each write a row of macroblocks of their own and read only pictures that are done, and its colours are made column by column. So the slices wait until the picture has
all of them, and then the films' thread and a helper take one row after the other, whichever is free; then the same with the columns. The films' thread waits only for the row that the helper has begun: if no processor is free for the
helper, it does all by itself, as before. When a picture counts as there has not changed. `port/tests/film.cpp` (target `film`) compares it all with the decoder alone.

By llvm-mca's Cortex-A9 a made-up picture of 512 x 448 at 5 Mbit/s costs 8.8 million cycles to decode, 56 before, and 1.6 for the colours, 4.9 before (G: no waiting for memory).
Vita3K is no measure for it: there the transform with NEON takes four times as long as float by float.

### Where the time goes, by functions

`--sample=vu1,gs` in `options.txt` does the same for the threads that draw, in turns (`game`, `films` and `all` are there too; `--sample` alone is the game's). Only looks at a
thread that has work count. Their functions are long and full of others, so there are lines with places, too: addresses of 32 bytes each and their share.
`port/tools/sampled_lines.py arm-vita-eabi-addr2line build/port-vita/rorpc messages.txt` turns them into functions, the inlined ones for themselves, and lines of the source. It needs the
`rorpc` of the same build.

**Who waits is not stopped.** On the owner's console `--sample=vu1,gs` stood still after six vsyncs, before the first picture (2026-12-29): the pixels' threads had drawn, and the
GS's never came back from its wait for them. Why is not known. A stage's thread was stopped wherever it was, and it waits most of the time; its waits had no time limit (`pthread_cond_wait` asks the system for
the semaphore without one), so a word that got lost would have been lost for good. So now the sampler asks first what a thread is doing: not at work, or `SCE_THREAD_WAITING`, and it is left alone (at work and
waiting counts as `(waits, for the system or a lock)`). On a console all these
waits now look by themselves too, every 100 ms, and every 20 with `--sample` (`wait_until`, `stage.h`): a lost word costs a pause and not the game. The log says how each kind of
wait went, by name (`waits: ...`): `slow` was told, and went on 5 ms after the word or later, for want of a processor or of the lock; `crossed` found the word there when its time was
over, but the word came at the end of its sleep or after it (the pictures' threads wait 20 ms and more in a film: 845 in a minute of it with `--sample` on the owner's console); `LOST`
slept on for 5 ms and more with the word given, until its time was over, and `for one that had slept` is how long it had when the word came. `rorahead.vpk` tries the same without the
game: with processors to spare, all busy, one thread too many, a shorter limit, and told without the lock. And if there is no vsync for six seconds
the sampler lets go whoever is stopped, looks at nobody until the next one, and writes what each thread is at, twice, a second apart (`sampler: then: thread 3 ...`): its `SpentPart`, the system's status and what it
waits for, how often it was stopped, and the jobs that its stage has to do.

A thread made with `sceKernelCreateThread` itself, as these have to be, lacks what `pthread_create` gives: a wait with a time limit then reads at address 8. `like_a_pthread` gives it.

**The lock and the wait are the system's own** (`lock.h`: `SceKernelLwMutexWork`, `SceKernelLwCondWork`) for the stages, the GS's drawing threads and the one that goes
ahead. The C++ library's go through vitasdk's pthread. Read in its `libpthread.a`: who waits asks first whether its thread is to be cancelled and then waits for a semaphore for
500 microseconds, twice as long each time until 100 ms; a word still wakes it at once. A time limit is in whole milliseconds, and an error of `sceKernelSignalSema` is dropped.
What it costs: three calls of the system from a word to who waits for it, and three more each time that it looks, in place of two and none. A thread that waits with these needs
nothing of pthread's. `rorahead.vpk` times both kinds. The films and the replaced textures still have the library's.

### The game's thread

`--sample` in `options.txt` (off unless asked for; `port/src/host/sampler.cpp`). Every 0.7 to 1.3 ms a thread of its own stops the game's, asks
for its registers and lets it go on; if the game was at its own code just then, the function counts. Beside the pulse:

```
sampler: game: 45000 looks, 24000 of them at the game's own code, 20.0 ms a vsync, in 300 functions; stopped 23000 times, for 20 us; 0 failed
sampler: game:  12.0%   2.40 ms  someFunction  (90% called by another)
```

(Made-up numbers.) Up to 30 such lines. The percentages are of the game's own code; the ms are for each vsync. "Called by" is there while a function has not called another: that of
a small one, `memcpy` say, is right. The names come from `functions.txt` in the package, which the build takes from the program itself
(`port/tools/function_names.py`); inlined functions count for the one they are in.

**How.** `sceKernelSuspendThreadForVM`, `sceKernelGetThreadContextForVM` and `sceKernelResumeThreadForVM`: vitasdk has the names, no header.
They work on a thread made with the attribute 0x04000000, so with `--sample` the window, the sound and the game run on such a thread and `main` waits for it.
They work so on a console, with this package as it is (2026-12-29: a look took 31 to 34 us, none failed). If one refuses, a line says `the system does not let it look at the game's thread: ` with the error, and the game goes on as without `--sample`.

**The other way**, which needs nothing of the system: build with `-DROR_CALLS=ON` and use `--sample` as before. Each function of the game says when it begins and when it ends, and the
sampler reads which is the last that began. It is slower, small functions that are called often look larger than they are, and what a function takes in the C library or in the
port counts as its own. It works on a PC, too: `ROR_FUNCTIONS=FILE` names the list, `port/tools/function_names.py nm rorpc FILE` makes it.

**A table from a package built today is one of code without optimisation**: on a Vita the game's own sources are compiled with `-O0` (`ROR_GAME_OPT` adds flags after it),
because they are not yet free of undefined behaviour. What is long in the table is what is worth trying with `-O1` first, file by file.

**Two of its files are at `-O1` from 2026-12-30 on** (`ROR_GAME_QUICK`, on for ARM): `src/mw/i3d.cpp` and `src/mag/magscenerender.cpp`, where most of what was left of the game's own time was (some 3 ms
a vsync with several children on the screen). On a PC with `ROR_GAME_SSE` 91 pictures are the same with and without. A compiler that optimises makes one `sincosf` of a sine and a cosine, which the port
took for a missing function: it has one now (`stubs.cpp`). All of the game at `-O1` stops at the first room, by a call to FFFF0000: not looked into.

**What copying a chain costs.** What the game sends to be drawn lies in thousands of pieces, and its own thread copies them (`dma.cpp`). For a made-up chain of 5717 pieces and 879 KB
(`port/tests/chain.cpp`) the port ran 2.08 million ARM instructions, 363 a piece, counted under qemu. `--chain 3`, the default from 2026-12-30 on, runs 0.80 million, 139 a piece: one short loop for the
tags that need no look, and no list of where each piece comes from unless `--improve smooth` asks for it. `--chain 0` is the old way, to compare with. Both bring the same.

**On the console (2026-12-30), with the game, `--ahead on`, six ways by turns, eight times 600 chains:** the old one took 1.54 to 1.81 us a piece; the quick one 0.94 to 1.11, whether it asked for 8, 16
or 24 lines ahead, and 1.17 to 1.32 when it asked for the place written to as well. Only 0 and 3 (16 lines) are left. `rorchain.vpk` says the same, 8.09 ms against 5.57 for that chain, and has the parts
of the work apart: with everything near it takes 1.74 ms, so **the memory is the larger part**, not the instructions; and with two other threads that copy all the time everything takes nearly twice as long.

**Whether the game writes over a chain.** `ROR_DMA_CHECK=1` in the environment (a PC; slow) says whether the game writes over what it has sent, and when: whether VIF1 could read a chain where it lies. It also names each picture that is another than the last one sent from the same place.

**Looking at the pictures.** A chain sends textures by reference, and all of each is read to know whether it was sent before (`picture_sum`, `picture.h`): the game may write there whenever no chain is on its way. In a room with the
children that is 1382 KB a vsync, 5.1 ms, some 115 ns for a line of 32 bytes: as long as the console's memory takes in `chain`'s other tests, so what helps is to read less. What one chain sends twice is read once (`SentNow`, `dma.cpp`;
the log's line `time: looked at each vsync`), for the game stands still meanwhile. From one chain to the next nothing is known for certain. A PS2 game that writes new texels must tell its own cache of textures
(`i3dTextureResourceEvictResource`), or the old ones stay in the GS's memory; whether this one always does, the check above could show (G). `chain` measures the look, too.

## 4. Order of the work

The tests need no Vita.

| | Work | Test |
|---|---|---|
| 1 | The PS2's memory anywhere, pointers corrected | On Linux, put it at 0x81000000 and play one `--press` list: the same screenshots as today, byte for byte. Then at 0x84000000 |
| 2 | No written code: no jumps in the PS2's text | the same list with that memory not executable |
| 3 | i3d's last 58 functions in C++, the bridge off | the list with `--stop-at-first-stub`; `call_check.py --aapcs` |
| 4 | Build with vitasdk, headless (it compiles and links; see section 3) | in CI; `layout_check` and `tests/arith.sh`'s sums, as a package of its own (`rorarith.vpk`, `notes/VITA_TEST.md`): all right in Vita3K |
| 5 | The list at `func_0021FE68` | the GS draws from the list: same pictures |
| 6 | The renderer, on the PC in OpenGL: world, lights, fog, characters, then the second door, then what reads back | next to the software GS: a picture of the difference per scene, and a limit for it |
| 7 | The same behind the Vita's library; sound, pad, files | what an emulator allows; the rest needs the console |
| 8 | Measure on the console: logic, building the list, drawing | none without a Vita. The game is compiled at `-O0` today: optimise file by file with step 1's test, minding the results that `void` functions leave behind (task 35's report) |

**Step 6, begun (2026-12-28).** VU1's routines are C++ with the program's own bits (`vu1.cpp`), so what goes to
the GS no longer needs the interpreter for 98 % of the lists. Below it `gsgl.h` is already the small set of calls
section 2 asks for (texture, target, state, triangles), and `gs.cpp` turns packets into it. So a nearer way than a
renderer at `func_0021FE68` is: keep the lists, give `gsgl.h` a second half for the Vita, and move the lights and
matrices to the chip only if the measurement in step 8 says so. The door at `func_0021FE68` stays for FPS60.

How that second half is to be made with the Vita's own library: [VITA_GXM.md](VITA_GXM.md).

What VU1's program computes is in [VU1.md](VU1.md). The largest risk is speed, and only the last step measures it.

## Not known

- Whether files other than models hold pointers.
- Whether a script compares an address of its own as a signed number (`slt`,
  `bltz`), which changes from 0x80000000 on. The game's C++ was read for that: it
  compares none, but rounds sixteen with a signed division (`ADDRESS_INT`).

## The game itself, moved (2026-12-28)

Whole games of 4200 frames, one picture every 60, against today's PC build:

| Where the memory is | Pictures equal |
|---|---|
| 0x00100000, 0x81230000, in a program at 0x81000000, in a program anywhere (i686) | 70 of 70 each |
| in a program at 0x81000000, on ARM (qemu) | the same picture but for a few pixels (next paragraph) |

Later the same day, with the registers, VU0's memories and the scratchpad in arrays of the program too: 0x41230000
and the program at 0x81000000, 70 of 70; a second saved game 61 of 61; the films of the start 60 of 60.

**The pixels that ARM changes are the PC's doing.** The PC's game code uses the x87, which rounds
`a * b + c * d` once; ARM rounds each step. A PC build with `-DROR_GAME_SSE=ON` gives ARM's pictures exactly
(70 of 70), and differs from today's PC in 19 of them, at the same speed. The PS2 also rounds each step, but
towards zero and not to the nearest: whether this build is nearer to a PS2 than today's is not measured yet.
