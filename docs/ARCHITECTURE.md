# How Rule of Rose is organised

This is a map of the game's code for new contributors: which subsystems
exist, which object owns which, what each virtual slot of the main class
families does, and where each part lives in `src/`. It is written from the
decompiled code on `main` (commit `afee9030`, December 2026), not from
memory of the game.

Read [README.md](../README.md) first for the build, and
[docs/DECOMPILING.md](DECOMPILING.md) for how to decompile a function. Most
names below are still placeholders (`func_XXXXXXXX`, `Class::vfunc_NN`,
`m_unkNN`); renames are in progress, so a name here may already be
different in your checkout. Addresses do not change: search for the
address if a name has moved. Line numbers are for commit `afee9030`.

## How much of this is proven

Every statement carries one of three marks.

| Mark | Meaning |
|---|---|
| **[M]** | **Proven.** The code that shows it is matched (identical bytes and relocations), or the name is an original symbol: an RTTI class name, a `.gnu.linkonce` method name, an assert or debug string. |
| **[D]** | **From a draft.** The code that shows it is a `NON_MATCHING` draft: C++ that does not yet compile to the game's bytes. Drafts are usually right about control flow and calls, less often about types. |
| **[I]** | **Inferred.** From the place of a function in the link order, from what the callers do with it, from research notes (`notes/research/`), or from the game's content. Treat as a working hypothesis. |

How to tell matched from draft in a file: code outside `#ifdef NON_MATCHING`
is matched; a `NON_MATCHING` block is a draft (its `#else` branch is the
original assembly); an `INCLUDE_ASM` with no C++ above it has not been
started. Where names come from is recorded per function in
`symbols/ghidra_symbols.tsv` (column 6: `linkonce` = exact original name,
`vtable-override` = inferred from an override, `vtable-slot` = placeholder
`vfunc_NN`).

The generated `asm/` directory is not in the repository (it is made from
your own copy of the game); paths like `asm/nonmatchings/...` in `src/`
refer to it.

## Contents

1. [The big picture](#1-the-big-picture)
2. [Source tree and link order](#2-source-tree-and-link-order)
3. [Boot and the main loop](#3-boot-and-the-main-loop)
4. [The task system](#4-the-task-system)
5. [The frame: MagSystem and MagScene](#5-the-frame-magsystem-and-magscene)
6. [Lives: the MagLife objects](#6-lives-the-maglife-objects)
7. [Actors and models: dog/](#7-actors-and-models-dog)
8. [Enemies: EmyManager, EmyMain, EmyOut](#8-enemies-emymanager-emymain-emyout)
9. [Effects: Eff0 and EffMan](#9-effects-eff0-and-effman)
10. [Game state: GamMan, triggers and objects](#10-game-state-gamman-triggers-and-objects)
11. [Event scripts: the sequence virtual machine](#11-event-scripts-the-sequence-virtual-machine)
12. [Message windows](#12-message-windows)
13. [Menus](#13-menus)
14. [Sound](#14-sound)
15. [Memory card](#15-memory-card)
16. [File loading](#16-file-loading)
17. [The i3d graphics library](#17-the-i3d-graphics-library)
18. [Support code: bed/, utl/, system/, debug/](#18-support-code-bed-utl-system-debug)
19. [Open questions](#19-open-questions)
20. [Where to start](#20-where-to-start)

## 1. The big picture

The executable (`SLUS_214.48`) has three layers, in link order:

- **Game code**, 0x100258 to 0x218500: C++ written by the developer,
  built with ee-gcc 2.96 `-Os`. This is what `src/` decompiles. **[M]**
  (`config/splits.tsv`)
- **Middleware**: `mw/i3d` (0x218500 to 0x237D00), SCE Japan's "i3d
  package", a C graphics library built with another compiler; then the RX
  library in 25 files (`rx/`, 0x237D00 to 0x24B490): sound, files, threads,
  GS vsync. **[M]** for the boundaries and the RX file names
  (`config/splits.tsv`, `notes/I3D.md`, README).
- **SDK**: Sony's libraries (libc, libgraph, libpad2, libmc, libcdvd...),
  180 objects. **[M]** (`config/splits.tsv`)

The game code is built around a handful of global objects. Their
addresses are fixed, so you will see them as `D_XXXXXXXX` everywhere:

The "Type" column gives the name the code uses today; "original" means
the class name is in the game (RTTI, a mangled name or an assert),
"ours" means a placeholder chosen by this project.

| Global | Type | What it is | Where it is declared | Mark |
|---|---|---|---|---|
| `D_006E9800` | `BedMemory` (ours, after the file) | the global heap | `src/bed/bedmemory.h` | [M] |
| `D_006E9840` | `MagSystem` (original) | display, pads, frame timing; owns the scene | `src/mag/magsystem.h` | [M] |
| `D_006FBD80` | `MagScene` (original) | the 3D world, at `MagSystem + 0x12540` | `src/mag/magsystem.h:57` | [M] |
| `D_007812C0` | `GamMan` (original) | game state: player, map, flags, items, triggers, sound requests | `src/game/gamman.h` | [M] |
| `D_007A3D80` | `GamTaskMan` (ours) | the task scheduler | `src/game/gamsnd.h:125` | [M] |
| `D_007A4440` | `ScrMan` (ours) | the event-script virtual machine | `src/unk/0020ED9C.h:214` | [M] |
| `D_007B2140` | `EmyManager` (original) | the enemy manager, the first task the main loop starts | `src/unk/002043DC.cpp:52` (as `int`) | [I]: `GamMan` passes it to `func_00162B68` and `func_001634D4`, which take an `EmyManager *` (`src/game/gamman.cpp:3956, 4115`; `src/emy/emy_main.cpp:180, 213`), and 0x430 bytes fit before `SndMan` |
| `D_007B2580` | `SndMan` (ours) | low-level sound driver state | `src/snd/sndman.h` | [M] |
| `D_007B40C0` | `RxMpegPlayer` (ours) | movie and stream player | `src/snd/rxmpeg.h` | [M] |

```mermaid
flowchart TD
    subgraph Game["Game code (src/)"]
        Main["main and main loop<br/>unk/002043DC"]
        Tasks["GamTaskMan<br/>game/gamsnd"]
        Script["ScrMan script VM<br/>unk/0020ED9C"]
        Gam["GamMan game state<br/>game/"]
        Sys["MagSystem<br/>mag/magsystem"]
        Scene["MagScene<br/>mag/magscene*"]
        Lives["MagLifeManager and lives<br/>mag/maglife*"]
        Dog["DogActor models<br/>dog/"]
        Emy["Enemies<br/>emy/, unk/*Main"]
        Eff["EffMan effects<br/>unk/Eff*"]
        Menus["Menus<br/>mnu/, unk/Mnu*"]
        Snd["SndMan, GamSndMan<br/>snd/, game/gamsnd"]
    end
    subgraph MW["Middleware"]
        I3D["mw/i3d graphics"]
        RX["rx/ sound, files, threads"]
    end
    SDK["Sony SDK libraries"]
    Main --> Tasks
    Main --> Script
    Main --> Gam
    Main --> Sys
    Sys --> Scene
    Scene --> Lives
    Scene --> Dog
    Scene --> Eff
    Tasks --> Emy
    Lives --> Menus
    Gam --> Snd
    Dog --> I3D
    Scene --> I3D
    Snd --> RX
    Sys --> SDK
    RX --> SDK
```

## 2. Source tree and link order

Each file in `src/` is one original source file, cut out of the binary at
the address in `config/splits.tsv` (column 6 says how the cut was found:
`certain`, `anchor`, `likely`, `family`, `manual`, `conflict`,
`signature`; the file's header explains each). Files whose
original name is known keep it (`mag/magscene.cpp`); the rest are under
`unk/`, named after their first address or their main class. **[M]** for
the addresses; the `unk/` file names are ours.

| Directory | Address range | What is in it |
|---|---|---|
| `bed/` | 0x100258-0x102490 | base layer: sub-mode stack, heaps, RTPK pack headers, pads |
| `utl/` | 0x102490-0x10737C | utilities: game queries, battle helpers, TIM2 images, file helpers, find |
| `dog/` | 0x10737C-0x117654 | models, actors, motion blending, camera, lights, textures |
| `mag/` | 0x117654-0x1445D8 | `MagSystem`, `MagScene`, the life manager and every `MagLife*` |
| `unk/*Main`, `emy/` | 0x1445D8-0x16A8A4 | enemies: one file per kind, then `emy/emy_main`, `EmyOut` |
| `unk/Eff*` | 0x16A8A4-0x17B7CC | effects and `EffMan` |
| `unk/SctLayer`, `unk/WrdSrv` | 0x17B7CC-0x17F0D0 | map sectors and the room graph (the classes `SctLayer` and `WrdSrv` are both in `unk/WrdSrv.cpp`, see `src/unk/WrdSrv.h:1-2`) |
| `snd/` | 0x17F0D0-0x1831A8 | `SndMan`, `RxMpegPlayer` |
| `msg/` | 0x1831A8-0x1875C0 | message windows |
| `mcd/` | 0x1875C0-0x18BB28 | memory card |
| `spr/`, `unk/0018BD94` | 0x18BB28-0x1916C4 | menu sprites and texture packs |
| `unk/mnuBase`, `unk/Mnu*`, `mnu/`, `unk/001A6830`, `unk/001B64C4` | 0x1916C4-0x1BE2CC | menus |
| `unk/001BE2CC` | 0x1BE2CC-0x1C0D44 | `FileReader` and font canvas |
| `game/`, `unk/001D1BEC`, `unk/001D3B44` | 0x1C0D44-0x1E7F28 | `GamMan`, status, triggers, `GamSndMan` and the task manager |
| `unk/Tsk*`, `task/`, `unk/DisplayMessage`, `unk/SeManager`, `unk/VoiceManager`, `unk/001FD424`, `unk/002039A4` | 0x1E7F28-0x2043DC | task classes, cutscene playback, the task clock |
| `unk/002043DC` | 0x2043DC-0x204BF8 | `main` and the main loop |
| `system/` | 0x204BF8-0x20D624 | loading screen, then the script natives (see [section 11](#11-event-scripts-the-sequence-virtual-machine)) |
| `sequence/`, `unk/0020ED9C` | 0x20D624-0x2155F4 | more natives, the script VM |
| `unk/002155F4`, `unk/00215A30` (`ror_assert`), `debug/`, `unk/00216690`, `unk/EventTestTask` | 0x2155F4-0x218500 | asserts and debug helpers |
| `mw/` | 0x218500-0x237D00 | the i3d library (C, other compiler) |

Two things to know about this table. The order is the link order, which
follows the original makefile, so neighbours are usually related **[I]**.
And `config/splits.tsv` has 341 files but `src/` has 129 `.cpp` files: the
rest (all of `rx/` and `sdk/`, and game files such as `mag/maglifepcmsg`,
`snd/unitque`, `debug/mimu_debug` or `unk/00215A30`) are built from
assembly only. `notes/source_files.txt` lists the 72 original paths known
from strings. **[M]**

## 3. Boot and the main loop

All of this is in `src/unk/002043DC.cpp`.

| Step | Function | What it does | Mark |
|---|---|---|---|
| 1 | `main` (line 134) | reads the command line (step 2), builds the version string with the build date "Jul 27 2006", loads `IOPRP300.IMG`, starts the RX library, sets up the global heap and hands its allocators to the RX library, then runs steps 3 to 5 | [D] (one relocation differs) |
| 2 | `func_002043DC` (line 56) | command line: `-m N` gives the starting chapter or mode passed to step 3 (default 99), `-l fre`, `ger`, `spa` or `ita` calls `MagSystem::startSequence(1..4)`, `-a` is ignored | [M] |
| 3 | `func_002046D4` (line 167) | starts the sound driver, `sceDbcInit`, `scePad2Init` and `sceMcInit` (`func_0020499C`, line 236), resets the GS (`func_0020491C`, line 222), runs `func_00204148`, initialises `MagSystem`, shows the loading screen (`SysNowLoading`), sets up the scene (`func_0013C928`), starts `MagSystem`, sets up the script VM (`func_0020E3D8`), initialises `GamMan` (`func_001C1B48`) and, unless the argument is -1, loads that chapter (`func_001C204C`); then removes the loading screen and switches to the 448-line display | [M] |
| 4 | `func_00204864` (line 206) | the main loop, below; never returns | [M] |
| 5 | `func_0020483C` (line 199) | shutdown: `MagSystem::term`, then `sceMcEnd`, `scePad2End`, `sceDbcEnd` | [M] |

The main loop is matched **[M]** (`src/unk/002043DC.cpp:206-220`; the
comments are added here):

```cpp
func_00203EA8(getTaskBase(&D_007A3D80));        // start the task clock
func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)&D_007B2140, 0, &D_007B45C0, 0);
                                                // first task: the enemy manager [I]
*T0_MODE = 0x83;                                // hardware timer 0, used to time the frame
for (;;) {
    *T0_COUNT = 0;
    func_00204014(getTaskBase(&D_007A3D80));    // task clock: one frame more
    func_0020F98C(&D_007A4440);                 // run event-script threads
    func_001C526C(&D_007812C0);                 // GamMan: before the tasks
    func_001E7A20(&D_007A3D80);                 // run the tasks that are due
    update__9MagSystem(&D_006E9840);            // pads, scene, sound, draw, vsync
    func_001C53D8(&D_007812C0);                 // GamMan: after the frame (empty)
}
```

So one iteration is one displayed frame: game logic runs as tasks and
script threads, then `MagSystem::update` updates the scene and draws it.

```mermaid
sequenceDiagram
    participant Main as main loop (unk/002043DC)
    participant Clock as GamTaskBase (unk/002039A4)
    participant VM as ScrMan (unk/0020ED9C)
    participant Gam as GamMan (game/gamman)
    participant Tasks as GamTaskMan (game/gamsnd)
    participant Sys as MagSystem (mag/magsystem)
    Main->>Clock: func_00204014, one frame more
    Main->>VM: func_0020F98C, run global, world and area threads
    Main->>Gam: func_001C526C, positions, listener, triggers
    Main->>Tasks: func_001E7A20, exec every due task
    Tasks->>Gam: func_001C57A0, pause and resume handling
    Main->>Sys: MagSystem::update
    Sys->>Sys: pads, scene update, sound, draw, vsync, send packet
    Main->>Gam: func_001C53D8, empty
```

## 4. The task system

Game logic that lasts several frames (moving a character to a point,
showing a message, playing a cutscene, background loading, the enemy AI)
is written as **tasks**: objects derived from `CmnITask`, run by the
scheduler `GamTaskMan`. Files: `src/task/cmnitask.h`, the scheduler in
`src/game/gamsnd.h:104-143` and `src/game/gamsnd.cpp:2200-2560`, its clock
in `src/unk/002039A4.cpp:147-205`, the task classes in `src/unk/Tsk*.cpp`,
`src/unk/TskMsgMan.cpp`, `src/task/`.

### CmnITask

`CmnITask` is an original class name (RTTI) with five virtual slots
(`src/task/cmnitask.h:21-25`). It has no virtual destructor; most
subclasses add one at slot 6.

| Slot | Name | Meaning | Mark |
|---|---|---|---|
| 1 | `get_task_type()` | small integer kind, stored in the task node | [M] `get_task_type__8CmnITask` |
| 2 | `pause(bool)` | stop or resume; the base does nothing | [M] `pause__8CmnITaskb` |
| 3 | `init()` | called once when the task is added | [M] name from `EmyManager::init` (linkonce); [M] call in `func_001E71FC` |
| 4 | `exec(int id, int time, void *user)` | one frame of work; nonzero return ends the task | [M] name `exec__11PLScenePlayiiPv`; [D] call in `func_001E7A20` |
| 5 | `term()` | called when the task is removed | [M] name from `EmyManager::term` (linkonce) |
| 6 | `~Class()` | destructor, in subclasses | [M] (`TskTest` has 6 slots, `func_001E7C7C` deletes directly) |

Because the slot meaning is the same for every `CmnITask` subclass, a
placeholder `Foo__vfunc_04` on any task class is that class's `exec`.
**[M]**

### GamTaskMan, the scheduler

- **Clock.** `GamTaskMan::m_base` (`GamTaskBase`, +0x40) holds a frame
  counter (the header calls this field `m_prio`); `func_00204014` adds one
  per frame (`src/unk/002039A4.cpp:178-189`). While the clock runs
  (`func_00203EA8` starts it, `func_00203EFC` stops it) the same call also
  updates an elapsed-time value from `GamMan`'s system time
  (`m_sysTime = vcount * 1000 / 25`, line 206); that value is what
  `exec` receives as `time`. **[M]** for the code; [I] that it is used as
  a time base.
- **Adding.** `func_001E71FC(man, ?, start, interval, lifetime, task,
  user, &id, flags)` (`src/game/gamsnd.cpp:2258`) allocates a 0x40-byte
  `GamTaskNode`, gives it a new id, stores the task type, sets the next
  run frame (`start`, or now if -1), the interval and the last frame
  (`start + lifetime - 1`, or 0 for no limit), calls `init()`, and inserts
  the node into a list sorted by next run frame (`func_001E7184`, line
  2225). A node is due when its next run frame is not after the frame
  counter (`popReady`, `src/game/gamsnd.h:133-140`). Flag bit 0 means
  "delete the object when the task is removed". **[M]**
- **Running.** `func_001E7A20` (line 2471) pops every due node. A running
  node (state 0) gets `exec(id, time, user)` and is then retired (nonzero
  return, or past its last frame) or moved on by its interval and
  re-inserted; a paused node (state 1) is only moved on; a node marked for
  removal (state 2) is retired. Afterwards it removes every state-2 node
  left in the list, records the ids of the live tasks in `m_history`, and
  runs `GamMan`'s pause handler (`func_001C57A0`). **[D]** (line 2467:
  "139/140 differ", 96 edits from matching)
- **Other operations** **[M]**: remove (`func_001E7C7C`, line 2519: `term()`,
  then delete if flag bit 0), find by id (`func_001E79C0`, line 2447), is
  alive (`func_001E7D7C`, line 2547, looks in `m_history`), kill by id
  (`func_001E76B8`, line 2364), kill by type (`func_001E77B4`, line 2393), pause or
  resume by id (`func_001E7414`, line 2304), by a list of types
  (`func_001E747C`) or all but a fixed set of types (`func_001E7544`). The
  node state is 0 running, 1 paused, 2 to be removed; only tasks of type
  0x10, 5, 0x13 and 0x14 are told through `pause()` (`func_001E7340`,
  line 2292).
- **Pausing the game.** `func_001C57A0` (`src/game/gamman.cpp:1355`)
  pauses or resumes all tasks (`func_001E7544`) when `GamMan`'s system
  flags ask for it. **[M]**

### Task classes

| Class | File | Type | Role | Mark |
|---|---|---|---|---|
| `EmyManager` | `src/emy/emy_main.cpp` | - | runs every enemy, [section 8](#8-enemies-emymanager-emymain-emyout) | [M] name; [M] exec |
| `TskMsgMan` | `src/unk/TskMsgMan.cpp:4277-4360` | 0x10 | one message window: show text, wait for a time, for Cross or for the end of the text | [M] |
| `TskMoveTypeGen`, `TskMoveTypeRound`, `TskMovePointPath`, `TskMoveSecta`, `TskMoveSectaFindPath`, `TskMoveAdj`, `TskRotAdj`, `TskMovePhysic`, `TskAvoidMove`, `TskChrRot` | `src/unk/TskMsgMan.cpp` | 8 to 0xE; `TskMovePhysic` and `TskAvoidMove` 0 | move or turn a character over several frames | [M] names; [I] roles from fields |
| `TskFrameFunc`, `TskGenFrameFunc`, `TskSysFunc` | `src/unk/TskMsgMan.cpp` | 7, -, 0x17 | call a function every frame | [M] names; [I] roles |
| `TskMovie`, `TskSeqEvent`, `TskAttach` | `src/unk/TskMsgMan.cpp` | | movie playback, scripted event, attach an object to an actor node | [M] names; [I] roles |
| `TskMtnMove` | `src/unk/TskMtnMove.cpp` | | motion-driven movement | [M] name |
| `TskSnd` | `src/unk/TskSnd.cpp:74` | 0 | sound command (exec calls a member-function pointer) | [M] |
| `TskAttack`, `TskDamage`, `TskCamera` | `src/unk/` | | attack, damage reaction, camera move | [M] names; [I] roles |
| `TskEnemyMove`, `TskEnemyTurn` | `src/unk/` | | enemy movement helpers | [M] |
| `TskBGLoad`, `TskBGLoadArea`, `TskBGLoadMap` | `src/task/tsk_bg_load.cpp` | 0x11 | background file loading, [section 16](#16-file-loading) | [M] names; [M] `TskBGLoad` exec, the others assembly |
| `ScenePlay`, `ScenePlaySingle`, `PLScenePlay` | `src/task/tsk_scene.cpp` | | cutscene playback; owns a `DisplayMessage`, `SeManager` and `VoiceManager` | [M] names |
| `TskLogger`, `TskTest` | `src/game/gamsnd.h` | 0x11, 0 | logging and test tasks | [M] names |
| `EventTestTask` | `src/unk/EventTestTask.cpp` | | debug event test | [M] |

The type numbers above are what `get_task_type()` returns (inline bodies
in `src/unk/TskMsgMan.h` and `src/game/gamsnd.h`); a blank means we did
not find one. Types 1, 2, 5, 7, 0xF, 0x11, 0x12 and 0x17 are left running
when the whole game pauses (`func_001E7544`, `src/game/gamsnd.cpp:2331`). The class names are original (RTTI, `notes/class_hierarchy.txt`).

```mermaid
flowchart TD
    Add["func_001E71FC add task<br/>new GamTaskNode, init(), insert"] --> Ready
    Ready["ready list<br/>sorted by next run frame"]
    Clock["func_00204014<br/>frame counter + 1"] --> Run
    Ready --> Run["func_001E7A20<br/>pop every due node"]
    Run --> Exec["task->exec(id, time, user)"]
    Exec -->|"returns 0, still in its lifetime"| Again["next run frame += interval"]
    Paused["paused node, state 1"] --> Again
    Again --> Ready
    Exec -->|"returns nonzero, or lifetime over"| Remove["func_001E7C7C<br/>term(), delete if flag bit 0"]
    Kill["kill by id or type<br/>func_001E76B8, func_001E77B4"] -->|"state 2"| Remove
    Run --> Pause["GamMan func_001C57A0<br/>pause or resume all tasks"]
```

## 5. The frame: MagSystem and MagScene

### MagSystem

`MagSystem` (`src/mag/magsystem.h`, `src/mag/magsystem.cpp`) owns the
display (512x448, double buffered), the two pads (`BedPad m_pad[2]` at
+0x40), frame timing and the scene (`MagScene m_scene` at +0x12540). At
start-up it checks the sizes of 36 i3d types against the library's own
table and stops with the i3d package version if they differ
(`src/mag/magsystem.cpp:259`). **[M]**

`MagSystem::update` (`src/mag/magsystem.cpp:912`) is one frame **[M]**:

1. stop the vibration when its time runs out; update both pads;
2. `func_00181204`: tells the movie player (`snd/rxmpeg`) which field
   is being shown (`m_frame & 1`, line 922);
3. `m_scene.func_001327DC(pad0, pad1)`: **scene update** (below);
4. `func_0017F200`: the sound driver's frame (`snd/sndman`), which also
   runs the movie player;
5. `beginDraw()` (line 940, starts an i3d draw with `func_0021F6A0`);
6. `m_scene.func_0013BCC0(...)`: **scene render** (`mag/magscenerender`,
   still assembly), then `func_0013C29C` (`mag/magsceneoption`);
7. `func_0021F200` closes the i3d draw; `endFrame()` (line 1152),
   `waitVSync()` (line 1190), `sendPacket()`; frame count + 1.

### MagScene

`MagScene` (`src/mag/magscene.h:93-240`) is one large object that holds
the 3D world. Main members **[M]** (offsets from the header):

| Member | Offset | What it holds |
|---|---|---|
| `m_light_pool` | +0x2050 | lights (`dog/doglightpool`) |
| character and map loaders | +0x215C, +0x224C | `MagCharaLoader`, `MagMapLoader` ([section 16](#16-file-loading)) |
| `m_sub_mode` | +0x22D0 | `BedSubMode`: the scene's mode stack |
| `m_life_man` | +0x2330 | `MagLifeManager`: up to 64 lives ([section 6](#6-lives-the-maglife-objects)) |
| `m_window[4]` | +0x2734 | pointers to the open `MagLifeWindow`s |
| `m_actor[128]` | +0x2920 | `DogActor`: every character model ([section 7](#7-actors-and-models-dog)) |
| `m_tex_info` | +0x29520 | shared textures |
| `m_camera` | +0x2AB70 | `DogCamera`: the scene camera (`getCamera()`), also the sound listener; the scene option ZOOM_RATIO sets its `m_zoom_ratio` |
| `m_pc` | +0x2ADC0 | `MagLifePC`: the player character |
| `m_bwn` | +0x2AFE0 | `MagLifeBwn`: the dog companion [I: "Bwn" read as Brown, the dog in the game] |
| `m_s2dMes` | +0x42BB0 | `S2dMes`, 2D text |
| `m_eff_man` | +0x837E0 | `EffMan`, the effect manager ([section 9](#9-effects-eff0-and-effman)) |
| `m_sctMap` | +0x8542C | sector map (`unk/SctLayer`, `unk/WrdSrv`) |

`MagScene::func_00131B90` (`src/mag/magscene.cpp:437`) sets the scene up:
it adds the scene's built-in lives to the life manager with priorities
0x8000, 0x8004, 0x8006, 0x8008 and 0x800A (lines 453-465) and initialises
`EffMan` (line 466). **[M]**

**Scene update** `MagScene::func_001327DC` (`src/mag/magscene.cpp:722`,
a **[D]** draft) switches on the current sub-mode. What each mode runs is
read from the draft; the names in brackets are ours **[I]**:

| Mode | Runs | Leaves to |
|---|---|---|
| 0 (start-up) | effects (`func_0017772C`), lives with mask 2, the player (`m_pc.live()`), actors, camera and listener transform | 1, as soon as the player has an actor |
| 1 (normal play) | effects, lives with mask 1, Start or Select open a menu (`func_001357B0` with 0x10000 or 0x10001, lines 779 and 785), L2 or R2, the player's pad (`m_pc.vfunc16(pad0)`), the player, the dog's pad (`MagLifeBwnCtrl__vfunc_09(pad1)`), actors, transform | 6 |
| 2 (message windows) | closes each of the 4 windows when its text is done or on Cross, lives with mask 1 | 1, when no window is left |
| 3, 4 (opening a menu) | lives with mask 1; 4 also the player and actors | 7 (from 3), 1 (from 4) |
| 5 (system message) | effects, lives with mask 1, the player, flagged actors; Circle or Cross closes the window | |
| 6 (camera move) | lives with mask 1, the player, then the listener is moved around the player's actor | |
| 7 (menu open) | lives with mask 1, flagged actors, the open menu's `processPad(pad0)` (slot 12, [section 13](#13-menus)) | |
| 8 | lives with mask 4 and the listener transform (`func_001327A0`, line 680, matched); pushed by `func_00132744` (line 664) | pops back |
| 9 (debug) | the debug scene (`func_0014313C`, `mag/magscenedebug`) | |

`func_0013262C` (`src/mag/magscene.cpp:645`) updates the actors: for each
of the 128 slots that holds a loaded model it runs
`DogActor::func_0010D388` (motion commands, blending, eyes). With argument
0 it skips actors whose scene flag has bit 3 (8); with argument 1 it runs
only those. **[M]**

```mermaid
flowchart TD
    Update["MagSystem::update<br/>mag/magsystem.cpp:912"] --> Pads["BedPad::update x2"]
    Update --> Movie["RxMpegPlayer field<br/>snd/rxmpeg"]
    Update --> SceneUpd["MagScene::func_001327DC<br/>scene update, by sub-mode"]
    SceneUpd --> EffExec["EffMan exec<br/>func_0017772C"]
    SceneUpd --> LifeLive["MagLifeManager::live(mask)"]
    SceneUpd --> PC["MagLifePC::live"]
    SceneUpd --> Actors["func_0013262C<br/>DogActor::func_0010D388 x128"]
    Update --> SndFrame["SndMan frame<br/>func_0017F200"]
    Update --> Draw["beginDraw, i3d"]
    Draw --> SceneDraw["MagScene::func_0013BCC0<br/>scene render, asm"]
    SceneDraw --> LifeRender["MagLifeManager::render"]
    SceneDraw --> EffRender["EffMan render<br/>func_00177830"]
    SceneDraw --> End["endFrame, waitVSync, sendPacket"]
```

The render step is still assembly; which lives and effects it draws is
[I] from the callers of `MagLifeManager::render` and `func_00177830`.

## 6. Lives: the MagLife objects

A **life** is anything the scene updates and draws each frame: the player,
the dog, enemies' controllers, 2D overlays, fades, menus. Lives are
original classes (RTTI) derived from `MagLife0`; the hierarchy is in
`notes/class_hierarchy.txt`.

`MagLifeManager` (`src/mag/maglifeman.h`, `src/mag/maglifeman.cpp`) keeps
up to 64 lives in a list sorted by a priority word, `0x8000 | kind`.
`add` (line 194) inserts in order, `remove` (line 229) takes one out;
`live(mask)` (line 293) calls `live()` on every life whose mask word
(+0x10) has a bit of `mask`; `render(stage, type)` (line 311) calls
`render()` on every life whose flags `& 0xC000` equal `type` and that is
not hidden (`getHide()`). **[M]**

### Virtual slots

| Slot | `MagLife0` / `MagLife` (`src/mag/maglife.h:63-87`) | Mark |
|---|---|---|
| 1 | `~MagLife0()` | [M] |
| 2 | `live()`: one frame of update | [M] linkonce name |
| 3 | `attached(MagLifeManager *)`: called when added | [M] |
| 4 | `getLevel()` | [M] |
| 5 | `getName()` (pure in `MagLife0`) | [M] |
| 6 | `render(tag_I3dRenderStage_s *)` | [M] |
| 7 | `setHide(bool)` | [M] |
| 8 | `getHide()` | [M] |

`MagLifeControlChara` (a life that drives one `DogActor`) adds
(`src/mag/maglife.h:128-152`) **[M]**: 9 `vfunc09(int, int)` (unnamed;
the player and the dog controller take a pad here), 10 `setActor`, 11
`getActor`, 12 `reset4MapJump`, 13 `termWorld`, 14 `message(int, int,
void *)`, 15 `renderPostProcess`.

### Families

| Family | Classes | Files | Mark |
|---|---|---|---|
| Player | `MagLifePC` and 21 `MagLifePCMode*` states | `src/mag/maglifepc*.cpp`, `maglifepcmode.cpp`, `maglifepcmove.cpp`, `maglifepcbtl.cpp` | [M] names |
| Dog companion | `MagLifeBwn`, `MagLifeBwnCtrl`, 15 `MagLifeBwnCtrlMode*`, 10 `MagLifeBwnMode*` | `src/mag/maglifebwn*.cpp`, `src/unk/MagLifeBwnModeSit.cpp` | [M] names |
| Other characters | `MagLifeBillboard`, `MagLifeTest` (from `MagLifeControlChara`) | `src/mag/maglifetest.cpp` | [M] names |
| Menus | `MagLifeMenuBase` and 16 `MagLifeMenu*` | `src/mag/maglifemenu.cpp`, `maglifemenusp.cpp` | [M] names, [section 13](#13-menus) |
| Screen effects | `MagLifeFader`, `MagLifeFadeKeyHole`, `MagLifeNoise` | `src/mag/maglifefadekey.cpp` | [M] names |
| Windows | `MagLifePos`, `MagLifeWindow`, `MagLifeWindowDebug` | `src/mag/maglifewindow.cpp`, `src/unk/MagLifeWindowDebug.cpp` | [M] names |
| 2D | `S2dBg`, `S2dCineSco`, `S2dMes` | `src/spr/sprtexture.h` | [M] names |

The player and the dog are state machines: the `*Mode` classes are the
states, and the owner switches between them. **[I]** from the class
names and the `BedSubMode` stack they use.

```mermaid
flowchart TD
    Man["MagLifeManager<br/>64 slots, sorted by 0x8000 or kind"]
    Man -->|"live(mask)"| Live["MagLife::live"]
    Man -->|"render(stage, type)"| Render["MagLife::render"]
    L0["MagLife0<br/>slots 1-5"] --> L["MagLife<br/>slots 6-8"]
    L --> CC["MagLifeControlChara<br/>slots 9-15, drives a DogActor"]
    CC --> PC["MagLifePC<br/>player"]
    CC --> Bwn["MagLifeBwn<br/>dog companion"]
    CC --> Bb["MagLifeBillboard, MagLifeTest"]
    PC --> PCModes["MagLifePCMode* states"]
    Bwn --> BwnModes["MagLifeBwnMode*, MagLifeBwnCtrlMode* states"]
    L --> MenuB["MagLifeMenuBase<br/>slots 9-12"]
    MenuB --> Menus["16 MagLifeMenu*"]
    L --> Fx["MagLifeFader, MagLifeFadeKeyHole, MagLifeNoise"]
    L --> Win["MagLifePos, MagLifeWindow"]
    L --> S2d["S2dBg, S2dCineSco, S2dMes"]
```

## 7. Actors and models: dog/

`dog/` is the model layer between the game and i3d. Class names, the order
of the virtual methods and the linkonce method names are original **[M]**;
see the comments at the top of each header.

| Class | File | Role |
|---|---|---|
| `DogEntity`, `DogEntityEx` | `src/dog/dogentity.h:89-155` | position, rotation and matrix; `DogEntityEx` adds a parent |
| `DogModel` | `src/dog/dogmodel.h:35`, `dogmodel.cpp` | a `DogEntityEx` with an i3d model (`I3rRoot`), its nodes, textures, hide flag, drawing |
| `DogActor` | `src/dog/dogactor.h`, `dogactor.cpp` | an animated character: motion commands, blending, eyes, node matrices |
| `DogMotionBlend` | `src/dog/dogmotionblend.cpp` | mixing two motions |
| `DogCamera` | `src/dog/dogcamera.cpp` | the camera, a `DogEntityEx` |
| `DogLight`, `DogLightPool` | `src/dog/doglight.cpp`, `doglightpool.cpp` | lights |
| `DogTexInfo` | `src/dog/dogtexinfo.cpp` | texture tables |

### Virtual slots

The slot names `vfuncNN` are ours; the order is original (from the
linkonce methods). Every body listed below is matched, so the meanings
are read from matched code **[M]**; the words used for them are ours.

| Slot | Class that adds it | Meaning | Where |
|---|---|---|---|
| 1 | `DogEntity` | `reset()` | `src/dog/dogentity.h:107` (linkonce) |
| 2 | `DogEntity` | `transform()`: rebuild the matrix | `dogentity.h:138` |
| 3 | `DogEntity` | `~DogEntity()` | `dogentity.h:139` |
| 4 | `DogEntityEx` | `getParent()` | `dogentity.h:152` |
| 5 | `DogModel` | `vfunc05(I3rRoot *)`: take a model root | `src/dog/dogmodel.cpp:672` |
| 6 | `DogModel` | `vfunc06(force)`: release the model (the destructor calls it with 1) | `dogmodel.cpp:1558` |
| 7 | `DogModel` | `getNodeMatrixPtr(node)` | `dogmodel.h:104` (linkonce) |
| 8, 9 | `DogModel` | `setHide`, `isHide` | `dogmodel.h:105-106` (linkonce) |
| 10 | `DogModel` | `setAttachNode` | `dogmodel.h:107` (linkonce) |
| 11 | `DogModel` | `vfunc11(dir, pos)`: billboard matrix | `dogmodel.cpp:742` |
| 12 | `DogModel` | `vfunc12`: draw; `DogActor` overrides it with the per-frame motion step, then draw (`src/dog/dogactor.cpp:3861`) | `dogmodel.cpp:893` |
| 13 | `DogModel` | `vfunc13`: draw with a unit matrix | `dogmodel.cpp:920` |
| 14 | `DogModel` | load from an RTPK (`.RPK`) pack | `dogmodel.cpp:1389`; `dogactor.cpp:4238` |
| 15 | `DogModel` | load from memory | `dogmodel.cpp:1335`; `dogactor.cpp:4227` |
| 16 | `DogModel` | copy from another model | `dogmodel.cpp:1522` |
| 17 | `DogActor` | world matrix of a node | `dogactor.cpp:4086` |
| 18 | `DogActor` | world position of a node | `dogactor.cpp:4110` |
| 19 | `DogActor` | draw with the node matrices | `dogactor.cpp:3540` |
| 20 | `DogActor` | draw | `dogactor.cpp:3827` |
| 21 | `DogActor` | copy from another actor | `dogactor.cpp:2778` |

Slot lists: `src/dog/dogmodel.h:100-113`, `src/dog/dogactor.h:89-97`.
The per-frame actor update that the scene calls is not virtual:
`DogActor::func_0010D388` (`dogactor.cpp:2917`, matched).

```mermaid
flowchart TD
    E["DogEntity<br/>slots 1-3: reset, transform, dtor"] --> EX["DogEntityEx<br/>slot 4: getParent"]
    EX --> M["DogModel<br/>slots 5-16: model, nodes, draw, load"]
    EX --> Cam["DogCamera"]
    M --> A["DogActor<br/>slots 17-21: node matrices, draw, copy"]
    A --> Blend["DogMotionBlend"]
    A --> Tex["DogTexInfo"]
    Scene["MagScene m_actor[128]"] --> A
    CC["MagLifeControlChara::setActor"] --> A
    A --> I3D["mw/i3d: I3rRoot, animation, draw"]
    Light["DogLightPool, DogLight"] --> I3D
```

## 8. Enemies: EmyManager, EmyMain, EmyOut

Enemies are not lives: they are run by `EmyManager`, a `CmnITask`.
Files: `src/emy/emy.h`, `src/emy/emy_main.cpp`, one file per enemy kind
(`src/unk/HfmMain.cpp`, `BdsMain`, `BdlMain`, `MrtMain`, `ClrMain`,
`NorMain`, `GrgMain`, `FshMain`, `GotMain`, `PigMain`, `DwfMain`, with
their attack states in `*OutAtk*.cpp`, `NorOutAttack.cpp`, `DwfOutFort.cpp`),
`src/unk/EmyOut.cpp` (about 85 helper functions shared by the enemy
states), `src/unk/00166AD0.cpp`, `src/unk/001693A4.cpp`. There are 77
`EmyOut` subclasses, one per kind and state (`BdlOutAtk`, `BdlOutDead`,
… in `notes/class_hierarchy.txt`).

An enemy has a "main" object (`EmyMain` subclass, 0x204 bytes, vtable at
+0x200) and one "out" object per state (`EmyOut` subclass, 0x38 bytes,
vtable at +0x34), kept in `m_unk48[]`. A "brain" object (`m_brain`, +0x1C)
decides which state transitions are allowed. **[M]** layout from
`src/emy/emy.h`.

**EmyManager::exec** (`EmyManager__vfunc_04`, `src/emy/emy_main.cpp:113`)
**[M]**: a group pass (`func_0016278C`, assembly), then `func_001629C0`
(line 122): for each of the 64 enemy slots, group handling, then, if the
enemy is active, slots 4, 5 and 6 of its `EmyMain` vtable, in that order.

| Slot | `EmyMain` meaning | Evidence | Mark |
|---|---|---|---|
| 1 | destructor: frees the brain and every out | `EmyMain__vfunc_01`, `emy_main.cpp:809` | [M] |
| 2 | enter the current state: `m_curOut = outs[m_curState]`, out slot 2 | `NorMain__vfunc_02` (`src/unk/NorMain.cpp:162`), `PigMain__vfunc_02` (`src/unk/PigMain.cpp:481`) | [M] |
| 3 | not established | | |
| 4 | think: look at the senses and choose `m_nextState` | `NorMain__vfunc_04` (`NorMain.cpp:81`) | [M] |
| 5 | commit: ask the brain to change state (`func_0016968C`), set `m_stateChanged` | `EmyMain__vfunc_05` (`emy_main.cpp:896`), `NorMain.cpp:125` | [M] |
| 6 | act: if the state changed, exit the old out (out slot 4) and enter the new one (slot 2); then run the current out (out slot 3), whose return value is the next state | `NorMain.cpp:153`, `PigMain.cpp:464` | [M] |
| 7 | only in some kinds (`NorMain` has 8 slots); not established | `NorMain__vfunc_07` (draft) | [D] |

| Slot | `EmyOut` meaning | Mark |
|---|---|---|
| 1 | destructor | [M] |
| 2 | enter the state | [M] (called by `EmyMain` slot 2) |
| 3 | exec one frame; returns the next state or -1 | [M] (called by `EmyMain` slot 6) |
| 4 | exit the state | [M] (called by `EmyMain` slot 6) |

The words "think", "commit", "act" are ours; what each slot does is
matched code. Earlier notes called slots 4 to 6 `think`, `updateState`,
`execState` and the out slots `enter`, `exec`, `exit`; those names are
ours too.

```mermaid
stateDiagram-v2
    [*] --> Think
    Think: slot 4 think, choose m_nextState
    Commit: slot 5 commit, brain allows or refuses
    Act: slot 6 act
    Exit: old EmyOut slot 4 exit
    Enter: EmyMain slot 2, new EmyOut slot 2 enter
    Exec: current EmyOut slot 3 exec, returns next state
    Think --> Commit
    Commit --> Act
    Act --> Exit: state changed
    Exit --> Enter
    Enter --> Exec
    Act --> Exec: same state
    Exec --> [*]: next frame
```

## 9. Effects: Eff0 and EffMan

Particles, fog, fire, water, light shafts, footprints and the like are
`Eff0` subclasses (42 of them, all original names) managed by `EffMan`.
Files: `src/unk/Eff0.h`, `src/unk/Eff0.cpp`, `src/unk/EffMan.h`,
`src/unk/EffMan.cpp`, and the kinds in `src/unk/Eff*.cpp` (most still
assembly). `EffMan` lives inside the scene (`MagScene + 0x837E0`).

| Slot | `Eff0` meaning (`src/unk/Eff0.h:5-8`) | Mark |
|---|---|---|
| 1 | destructor | [M] |
| 2 | `init` | [I] |
| 3 | `term` | [I] |
| 4 | `exec`: one frame; 0 means finished (see `EffMan`) | [M] behaviour, [I] name |
| 5 | `liveExec` (pure in `Eff0`) | [I] |
| 6 | `render` | [M] name on 13 subclasses (linkonce) |
| 7 | `renderPreMain` | [I] (override name) |
| 8 | `renderMain` (pure in `Eff0`) | [M] name on 18 subclasses (linkonce) |
| 9 | `createPacketEntry` | [M] name on 10 subclasses (linkonce) |
| 10 | `setVisible` | [I] |
| 11 | `liveActivateExec` | [I] |
| 12 | `updateZDepth` | [I] |

`EffMan` **[M]** unless noted:

- `func_00176AFC` init (`EffMan.cpp:126`): remembers the scene, clears
  the 0x110 effect pointers and calls `func_0017820C` for kinds 1, 2, 3,
  4, 0x32, 0x1F, 0x26, 0x27 and 0x1A (that this preloads those kinds is
  [I]). The effect data come from `data/eff/eff.bin` (line 500).
- `func_00176CC8` create an effect (assembly, line 173), called by
  cutscenes (`src/task/tsk_scene.cpp:263`), `GamMan`
  (`src/game/gamman.cpp:3712`), the player (`src/mag/maglifepc2.cpp:491`)
  and by effects that spawn others (`src/unk/EffWater1.cpp:639`,
  `src/unk/EffFire1.cpp:519`).
- `func_0017772C` exec (line 238): first the 16 persistent slots
  0x100-0x10F, then, if any are active, the 256 regular slots 0-0xFF; each
  effect's slot 4 runs and an effect that returns 0 is deleted. Called
  from the scene update.
- `func_00177830` render (line 264): sets up two draw stages, calls slot
  12 on every effect, sorts them by depth (`func_001779B8`, line 288), then
  calls slot 6 on each in that order.

```mermaid
flowchart TD
    Init["EffMan init func_00176AFC<br/>preload kinds, data/eff/eff.bin"] --> Pool
    Create["func_00176CC8 create<br/>from tsk_scene, maglifepc2"] --> Pool["EffMan<br/>0x100 effects + 16 persistent"]
    SceneUpd["MagScene update"] --> Exec["func_0017772C<br/>Eff0 slot 4 exec"]
    Exec -->|"returns 0"| Del["delete, slot 1"]
    Exec --> Pool
    SceneDraw["MagScene render"] --> Rend["func_00177830"]
    Rend --> Z["slot 12 updateZDepth, sort"]
    Z --> Draw["slot 6 render"]
    Draw --> I3D["i3d packets"]
```

## 10. Game state: GamMan, triggers and objects

`GamMan` (`src/game/gamman.h`, `src/game/gamman.cpp`) is the game's state
object: chapter and area, the player and dog positions, system flags,
items and their stock, the trigger manager (`m_trg`, +0x40), map objects
(`m_mapObj`, +0x18C00) and sound routing (`m_snd`, +0x18E00, a
`GamSndMan`). The class name and 180 inline method names are original
(linkonce, `src/game/gamman.h:1-14`). **[M]**

- **Before the tasks** `func_001C526C` (`gamman.cpp:1242`) **[M]**: counts
  the frame (`m_vcount`), sets system flag bit 0 every 25 frames, copies
  the player's and the dog's actor positions into their `ObjStat` objects
  (`func_001D8F04`, `src/game/gamtrg.cpp:404`), moves the sound listener
  (`func_001E100C`) and, when system flag 2 is set, checks triggers
  against the player (`func_001DEE78`).
- **After the frame** `func_001C53D8` (line 1265) is empty. **[M]**
- **Objects**: `ObjStat`, `ACHRstat`, `FCHRstat` (`src/game/gamtrg.h`),
  original names. **[M]**
- **Triggers, map objects, doors**: `src/game/gamtrg.cpp`; collision and
  sector queries: `src/game/gamstat.cpp`; object access helpers:
  `src/unk/001D1BEC.cpp`. **[M]** file contents, names partly ours.
- **Map sectors and rooms**: `SctLayer` and `WrdSrv`
  (`src/unk/WrdSrv.h`), original class names; the scene keeps the map at
  `m_sctMap`. **[M]**
- **Start and chapter loading**: `func_001C1B48` (`gamman.cpp:696`, init,
  a draft) and `func_001C204C` (line 780, still assembly) load a chapter;
  `func_001CD7C8` (a draft near line 4330) switches on `m_curStat` and,
  in state 2, calls `func_001C47C4` (assembly). What those assembly
  functions load is not established. **[D]**/[I]
- **Member names**: the class and method names are original, but a
  member's spelling (`m_chapter` from `getChapter`) is ours; only its
  offset and width are certain (`src/game/gamman.h:8-10`).

```mermaid
flowchart TD
    Gam["GamMan D_007812C0"] --> Trg["trigger manager m_trg<br/>game/gamtrg"]
    Gam --> Obj["ObjStat, ACHRstat, FCHRstat<br/>game/gamtrg.h"]
    Gam --> MapObj["map objects, doors m_mapObj"]
    Gam --> SndR["GamSndMan m_snd<br/>game/gamsnd"]
    Gam --> Items["items m_itemHave, m_itemStock"]
    Gam --> Stat["collision and sectors<br/>game/gamstat"]
    Stat --> Sct["SctLayer, WrdSrv<br/>unk/WrdSrv"]
    Pre["func_001C526C each frame"] --> Obj
    Pre --> SndR
    Pre --> Trg
    Script["script natives"] --> Gam
```

## 11. Event scripts: the sequence virtual machine

Story events, doors, cameras and most game logic of a map are scripts.
The full research is `notes/research/R32-sequence-vm.md`; this is the
shape. The loaders, the interpreter and the natives named below are
**[M]**; the per-frame thread runner is a **[D]** draft; the meaning of
most natives is **[I]** (from what they call).
The research calls the W### level a "world"; we use the same word.

- **Scripts are MIPS machine code** compiled by GCC, packed in an
  `ELFR101` image inside the RTPK packs: one global script
  (`DATA/SEQ/G000.GRB`), one per world (`W###/W000.WRD`) and one per
  area (`W###/A###/A###.ARA`). Formats: `docs/formats/ara.md`,
  `docs/formats/rpk.md`.
- **Loading**: `ScrMan` (`D_007A4440`, `src/unk/0020ED9C.h:214`) copies
  the script into its buffer (`func_0020EEA8` global, 0x20000 bytes;
  `func_0020EDA4` world, 0x18000; `func_0020EFAC` area, 0x30000;
  `src/unk/0020ED9C.cpp:82-101`), sets up
  the VM state (`func_00213F48`, line 1883) and starts the master
  thread.
- **Running**: each frame `func_0020F98C` (`src/unk/0020ED9C.cpp:302`,
  draft, "335/361 differ") runs the threads of the global, world and area
  slots in that order. A thread is a `ScrCtx` (saved registers and
  stack); the interpreter `func_00214C24` (line 2058, matched) runs MIPS
  instructions through two tables of handler functions until the thread
  yields; a call into the native table is at line 2081.
- **Natives**: a `jal` to a low address calls entry n of a table of 512
  C functions; 41 are real. They live in `src/system/sysnowloading.cpp`
  (from line 334: `func_002053F4` is native 0) and
  `src/sequence/sequence.cpp`; the file name `sysnowloading` covers only
  the loading screen at its start. The return value can yield the thread
  for a frame, wait, or end it. Examples: native 6 shows a message window
  through `TskMsgMan` (`func_00205928`, line 511), native 110 starts and
  stops threads (`func_002099BC`, line 2524), native 212 drives
  `EmyManager` (`func_0020C4C8`, line 3804), native 252 plays sound
  (`func_0020C6FC`, line 4072, assembly). The full table with use counts
  is in `notes/research/R32-sequence-vm.md` section 4.

```mermaid
flowchart TD
    Packs["RTPK packs on disc<br/>G000.GRB, W000.WRD, A###.ARA"] --> Load["ScrMan loaders<br/>func_0020EEA8, func_0020EDA4, func_0020EFAC"]
    Load --> Img["ELFR101 image in a ScrMan buffer<br/>func_00213F48 sets gp, sp, code base"]
    Img --> Threads["threads ScrCtx<br/>global, world, area"]
    Frame["main loop each frame"] --> Run["func_0020F98C run threads"]
    Run --> Threads
    Threads --> Interp["func_00214C24 MIPS interpreter<br/>MAIN and SPECIAL handler tables"]
    Interp -->|"jal to a low address"| Natives["512 natives D_002D90F8<br/>system/sysnowloading, sequence/sequence"]
    Natives -->|"yield, wait or end"| Threads
    Natives --> Gam["GamMan, MagScene, tasks, sound, camera"]
```

## 12. Message windows

Text boxes are `MsgWin` objects (`src/msg/msgman.h`, `src/msg/msgman.cpp`,
0x3BC bytes). A window parses its string with 41 command handlers and 41
parsers, stored as member-function pointers at +0x12C and +0x274 (escape
codes in the text). **[M]** layout; command meanings **[I]**.

- `TskMsgMan` (`src/unk/TskMsgMan.cpp`) is the task that shows one
  message: `func_001F50B8` (line 4363) opens a scene window and starts
  the text; its `exec` (`TskMsgMan__vfunc_04`, line 4320) ends the task
  according to `m_mode` **[M]**:
  - 1: after `m_time` frames;
  - 2: when the text has finished (`func_001875C0` returns 0) and Cross is
    pressed (pad bit 14, `BEDPAD_BIT_CROSS`), not before frame 11;
  - 3: like 2, or after `m_time` frames, whichever comes first;
  - 4: as soon as the text has finished.

  It then closes the window (`func_0018761C`). Its `pause` (slot 2,
  line 4309) pauses and resumes the window. `m_window_no` is an original
  member name (a `printf` in the constructor).
- `DisplayMessage` (`src/unk/DisplayMessage.cpp`) is the cutscene's message
  list, owned by `ScenePlay`. **[M]** name, roles **[I]**.
- The scene keeps up to four windows (`MagScene::m_window[4]`) and
  `S2dMes` draws 2D text. **[M]**
- Scripts reach message windows through natives 6, 7 and 9 (and 200,
  by `notes/research/R32-sequence-vm.md`). **[I]**

```mermaid
flowchart TD
    Native["script native 6, 7, 9, 200"] --> Task["TskMsgMan task<br/>unk/TskMsgMan"]
    Cut["ScenePlay cutscene"] --> DM["DisplayMessage"]
    Task --> Open["func_001F50B8<br/>open a scene window"]
    Open --> Win["MsgWin<br/>msg/msgman"]
    DM --> Win
    Win --> Cmd["41 command handlers, 41 parsers"]
    Task -->|"exec: time, Cross, or text done"| Close["close the window, task ends"]
    Win --> Scene["MagScene m_window[4], S2dMes"]
```

## 13. Menus

Menus have two layers **[M]**, both visible in
`src/mag/maglifemenu.cpp:132-479`:

1. a **life** `MagLifeMenu*` (16 classes under `MagLifeMenuBase`) that the
   scene's life manager runs and draws; the scene pointer is at +0x30 and
   it holds
2. the **menu proper** at offset +0x40: a plain struct (`MnuTitle`,
   `MnuOpt`, `MnuSvld`, `MnuMcd`, `MnuItem`...) or a subclass of the
   original base class `mnuBase` (`MnuMap`, `MnuPBook`, `MnuDiary`). The
   RTTI spells the base `7mnuBase` with a lower-case m; the code calls it
   `MnuBase` (`src/unk/mnuBase.h:1`).

`MagLifeMenu*` adds four slots after the eight of `MagLife`. Their exact
names come from the linkonce methods of `MagLifeMenuBoard2D` (0x285710 to
0x285784 in `symbols/ghidra_symbols.tsv`); every other menu life has
linkonce `term` and `isInit` too. The order is [I]: it follows the
addresses and matches the argument types of the matched
`MagLifeMenuBoard3D__vfunc_09` to `_12` (`maglifemenu.cpp:448-479`).

| Slot | Name | What the matched wrappers do | Mark |
|---|---|---|---|
| 9 | `init(DogTexInfo *)` | copy the scene pointer into the menu, then start the menu (`MagLifeMenuMap__vfunc_09` calls `MnuMap__vfunc_02`, line 172) | [M] name, [I] position |
| 10 | `term()` | stop it | [M] name, [I] position |
| 11 | `isInit()` | is it running | [M] name, [I] position |
| 12 | `processPad(const BedPad &)` | one frame of input; the scene's mode 7 calls it and keeps the result (`MnuMap__vfunc_05` for the map) | [M] name, [I] position |
| 6 | `render` (from `MagLife`) | draw the menu (`MnuMap__vfunc_06`) | [M] |

So the placeholder names `MagLifeMenu*__vfunc_09` to `_12` stand for
`init`, `term`, `isInit` and `processPad` (an inference that a build
check can confirm by renaming them).

| `mnuBase` slot | Meaning (`src/unk/mnuBase.h:5-9`) | Mark |
|---|---|---|
| 1 | destructor | [I] |
| 2 | `init` | [I] |
| 3 | `term` | [I] |
| 4 | `isInit` | [M] linkonce `isInit__7mnuBase` |
| 5 | `exec` | [I] |
| 6 | `draw` | [I] |
| 7 | `setupTex` | [I] |
| 8 | `getType` | [M] linkonce |
| 9 | `getFlags` | [M] linkonce |
| 10 | `openRpk` | [I] |
| 11 | `closeRpk` | [I] |

| Menu | Life | Menu code | Mark |
|---|---|---|---|
| Title | `MagLifeMenuTitle` | `MnuTitle`, `src/unk/001A6830.cpp` | life names [M]; `MnuTitle`, `MnuOpt`, `MnuBoard`, `MnuMovie`, `MnuNow`, `MnuItem` are our names for code ranges (`src/unk/001A6830.h:4-10`) |
| Options | `MagLifeMenuOpt` | `MnuOpt`, same file | |
| Items | `MagLifeMenuItem` | `MnuItem`, same file; sub-screens `src/unk/001B64C4.cpp` | |
| Movies, "now" screen, board | `MagLifeMenuMovie`, `MagLifeMenuNow`, `MagLifeMenuBoard2D/3D` | `MnuMovie`, `MnuNow`, `MnuBoard`, same file | |
| Map | `MagLifeMenuMap` | `MnuMap`, `src/unk/mnuBase.cpp` | |
| Picture book, diary | `MagLifeMenuPBook` | `MnuPBook`, `MnuDiary`, `src/unk/MnuPBook.cpp`, `src/unk/MnuDiary.cpp` | |
| Item stock | `MagLifeMenuStock` | `MnuStock`, `src/unk/MnuDiary.cpp` | |
| Save, load | `MagLifeMenuSave`, `MagLifeMenuLoad` | `MnuSvld`, `src/mnu/mnusvld.cpp` | [section 15](#15-memory-card) |
| Memory card check | `MagLifeMenuMcd` | `MnuMcd`, `src/mnu/mnudlg.cpp` | |
| Language | `MagLifeMenuSelLang` | `src/mnu/mnuSelectLanguage.cpp` | |
| Dialogs, selection | | `MnuDlg` (`src/mnu/mnudlg.cpp`), `src/mnu/mnuselect.cpp` | |

Shared menu pieces: `MnuMsgWin` (a typedef of `MsgWin`,
`src/mnu/mnucommon.h:163`), `MnuRpk` (texture pack,
`src/spr/sprloader.h`), sprite drawing (`src/unk/0018BD94.cpp`,
`src/spr/sprman.cpp`, `src/spr/sprtexture.cpp`), the font canvas
(`src/utl/fntcanvas.h`, `src/unk/001BE2CC.cpp`). **[M]** names where RTTI
exists, otherwise ours.

```mermaid
flowchart TD
    Man["MagLifeManager"] --> Life["MagLifeMenu*<br/>16 lives, slots 1-12"]
    Scene["MagScene mode 7"] -->|"slot 12 processPad"| Life
    Life -->|"slot 9 init"| Open["menu init"]
    Life -->|"slot 12 processPad"| Exec["menu exec"]
    Life -->|"slot 6 render"| Draw["menu draw"]
    Open --> Menu["menu at +0x40"]
    Exec --> Menu
    Draw --> Menu
    Menu --> Base["mnuBase subclasses<br/>MnuMap, MnuPBook, MnuDiary"]
    Menu --> Plain["plain menus<br/>MnuTitle, MnuOpt, MnuItem, MnuSvld, MnuMcd"]
    Plain --> Parts["MnuMsgWin, MnuRpk, MnuDlg"]
    Base --> Parts
    Parts --> Spr["sprites, textures, fonts<br/>spr/, unk/0018BD94, unk/001BE2CC"]
```

## 14. Sound

Three layers **[M]** unless noted:

1. **`GamSndMan`** (`src/game/gamsnd.h`, `src/game/gamsnd.cpp:142-2190`),
   inside `GamMan` at +0x18E00: what the game asks for. `GamSndMan` and
   `SND_PARAM` are original names (`src/game/gamsnd.h:2`). It keeps the SE
   and stream parameter tables, a queue of positioned sounds sorted by
   distance (`m_queue`; insertion in `func_001E239C`, line 573, a draft),
   BGM and ambient state, and the listener position, updated each frame
   by `func_001E100C` (line 197). Sound banks are loaded from
   `data/snd/xv/` (`func_001E4540`, line 1075). Some commands run as a
   `TskSnd` task, whose `exec` calls a stored member-function pointer
   (`src/unk/TskSnd.cpp:74`).
2. **`SndMan`** (`src/snd/sndman.h`, `src/snd/sndman.cpp`, global
   `D_007B2580`; the name is ours, `sndman.h:1`): 48 playback slots
   (`SndSlot`, 0x84 bytes each), 65 bank handles, master volume.
   `func_0017F200` (line 109) is its frame, called by `MagSystem::update`:
   slot updates, the movie player's frame (`func_0018120C`), `rxSndProc`,
   the master fade. Streamed ADPCM playback (`func_0017FD58`, line 497)
   creates a `TskSnd` and opens files with the RX file calls.
3. **`RxMpegPlayer`** (our name; `src/snd/rxmpeg.cpp`, `D_007B40C0`)
   plays movies and streams. Below all of it is Sony's RX library
   (`rx/sndsys`, `sndbgm`, `sndse`, `sndadpcm`, `sndspu`...), assembly
   only.

Cutscenes (`ScenePlay`, `src/task/tsk_scene.cpp:189-190` deletes them) own a
`SeManager` (`src/unk/SeManager.h`, 0x308 bytes) and a `VoiceManager`
(`src/unk/VoiceManager.cpp`) for their sound effects and voices **[M]**
names, roles **[I]**. Scripts use native 252 for BGM, SE and voices
**[I]**.

```mermaid
flowchart TD
    Script["script native 252"] --> GS["GamSndMan<br/>GamMan + 0x18E00"]
    Game["game code, triggers"] --> GS
    Cut["ScenePlay"] --> SeM["SeManager, VoiceManager"]
    SeM --> GS
    GS --> Q3D["3D sound queue<br/>sorted by distance"]
    GS --> Tables["SE and stream tables SND_PARAM<br/>banks from data/snd/xv/"]
    GS --> TskSnd["TskSnd tasks"]
    Pre["GamMan before the tasks"] -->|"listener position"| GS
    GS --> SM["SndMan D_007B2580<br/>48 slots, banks, master volume"]
    TskSnd --> SM
    Sys["MagSystem::update"] -->|"func_0017F200"| SM
    SM --> Mpeg["RxMpegPlayer D_007B40C0"]
    SM --> RX["rx/ sound library"]
    Mpeg --> RX
```

## 15. Memory card

**[M]** unless noted.

- **`McdMan`** (`src/mcd/mcdman.h`, `src/mcd/mcdman.cpp`, 0xAC0 bytes) is a
  state machine around Sony's `libmc`: 22 commands, a busy, ok or error
  status, port and slot, directory listing (19 entries), file open, read,
  write, seek and delete with retries, the `icon.sys` data and an icon
  pack (layout in `src/mcd/mcdman.h:1-96`). `func_00187788` (line 172, a
  **[D]** draft) initialises it, including the table of 21 error names
  `ERR_NoErr` to `ERR_ChangedCard` (lines 208-228).
- **`MnuMcd`** (`src/mnu/mnudlg.h`, `src/mnu/mnudlg.cpp`) embeds `McdMan` at
  +0xC0 and drives the checks with dialog boxes; `MagLifeMenuMcd`
  forwards to it (`func_001A134C`, `mnudlg.cpp:202`).
- **`MnuSvld`** (`src/mnu/mnusvld.h`, `src/mnu/mnusvld.cpp`, 0x2780 bytes)
  is the save and load screen: it embeds an `MnuMcd`, a texture pack and
  two message windows, and keeps 12 save slots. `MagLifeMenuSave` and
  `MagLifeMenuLoad` forward to it (`src/mag/maglifemenu.cpp:212-246`).
- The first functions of `mcd/mcdman.cpp` (`func_001875C0` at line 33 to
  `func_001876E8` at line 93) take a `MsgWin`, and `TskMsgMan` uses
  `func_001875C0` to ask whether a window's text has finished
  ([section 12](#12-message-windows)); `McdMan` itself starts at
  0x187724 (`mcdman.h:1`). So these belong to `msg/msgman` and the split
  between the two files is a little early. **[I]**
- What the save data contains is not documented yet. **[I]**

```mermaid
flowchart TD
    Title["title or save point"] --> Life["MagLifeMenuSave, MagLifeMenuLoad, MagLifeMenuMcd"]
    Life --> Svld["MnuSvld<br/>mnu/mnusvld, 12 slots"]
    Life --> Mcd["MnuMcd<br/>mnu/mnudlg, dialogs"]
    Svld --> Mcd
    Svld --> Win["MnuMsgWin x2, MnuRpk"]
    Mcd --> Man["McdMan<br/>mcd/mcdman, 22 commands"]
    Man --> LibMC["libmc: sceMcGetInfo, sceMcGetDir,<br/>sceMcOpen, sceMcRead, sceMcWrite, sceMcSync"]
    Man --> Icon["icon.sys and icon pack"]
```

## 16. File loading

**[M]** unless noted.

- **Packs.** Almost every file on the disc is an RTPK pack (`*.RPK` and
  others): a header, tables of sizes, offsets and names, then the files.
  `BedPfh` (`src/bed/bedpfh.h`, `bedpfh.cpp`) reads them; the format is in
  `docs/formats/rpk.md`. `m_top`, `m_num_file`, `getNumFile`, `checkID`
  and `getFileOffset` are original names (assert strings).
- **Reading.** `FileReader` with a `FileReadReq` (`src/utl/filereader.h`;
  code in `src/unk/001BE2CC.cpp`) runs a small state machine
  (`func_001BE564`, line 284): open, seek, read, close, with
  `rxFileOpen`, `rxFileSeek`, `rxFileRead` and `rxFileSync` from the RX
  library. `func_001BE768` (line 360) returns a file's size, running the
  sound driver's frame while it waits. Names are
  ours. Note: `FileReadReq` is also declared in `src/unk/001BE2CC.h`
  with other field names; both describe the same 0x24 bytes.
- **Catalogues.** `MagCharaLoader` and `MagMapLoader`
  (`src/mag/magloader.h`, `magloader.cpp`) read the name lists of the
  character and map packs (`MagNameList`) and load one entry by index or
  name; the scene owns one of each.
- **In the background.** `TskBGLoad`, `TskBGLoadArea`, `TskBGLoadMap`
  (`src/task/tsk_bg_load.cpp:28-49`) are tasks of type 0x11 that read a
  file over several frames. Original class names; `TskBGLoad`'s exec is
  at line 175, the two others are still assembly (lines 218 and 233).
- **Other readers.** Textures and TIM2 images (`src/utl/utltm2.cpp`,
  `src/spr/sprtexture.cpp` with RTCM decompression), effect data
  (`data/eff/eff.bin`), sound banks (`data/snd/xv/`), scripts
  ([section 11](#11-event-scripts-the-sequence-virtual-machine)), the
  loading screen (`cdrom0:\DATA\CMNTEX\LOADING.BIN`,
  `src/system/sysnowloading.h`), chunked debug files
  (`src/task/naga_chunk.cpp`, `src/debug/naga_debug.cpp`). Memory comes
  from the `BedMemory` heaps (`src/bed/bedmemory.h`).

```mermaid
flowchart TD
    Disc["disc files, cdrom0:"] --> RX["rx/ file library<br/>rxFileOpen, rxFileRead, rxFileSync"]
    RX --> FR["FileReader and FileReadReq<br/>unk/001BE2CC, utl/filereader.h"]
    FR --> Pfh["BedPfh RTPK packs<br/>bed/bedpfh"]
    FR --> Loaders["MagCharaLoader, MagMapLoader<br/>mag/magloader"]
    FR --> BG["TskBGLoad, TskBGLoadArea, TskBGLoadMap<br/>task/tsk_bg_load"]
    FR --> Others["GamSndMan banks, EffMan eff.bin,<br/>ScrMan scripts, textures"]
    Pfh --> Dog["DogModel load from pack"]
    Pfh --> Scr["script images"]
    Heap["BedMemory heaps<br/>bed/bedmemory"] --> FR
```

## 17. The i3d graphics library

`mw/i3d` (0x218500 to 0x237D00) is SCE Japan's "i3d package", version
`050121-stable-050826`, a C library built with a different compiler (ee-gcc
3.2 `-O2`). The only other game where it is confirmed is Ape Escape 3
(version `050121`; of our 464 i3d functions, 336 are
instruction-identical there). No copy with symbols is known, so its
function names are lost. Everything is in `notes/I3D.md`; the
declarations the game uses are in `src/mw/i3d.h` and the other
`src/mw/*.h`, the code in `src/mw/i3d.cpp` (still mostly
`INCLUDE_ASM`). **[M]** for the version string (MagSystem's size check,
`notes/I3D.md:10-13`) and the boundaries; roles are **[I]** from the
callers and from the comparison with Ape Escape 3.

What the game uses, by group (addresses from `notes/I3D.md`):

- **Models**: root check (`I3rRoot__CheckIdString`, "I3D_BIN"), node
  lookup by name, node hierarchy; used through `DogModel`.
- **Animation** (`I3D_I3M`): unpack, sample, blend, pose to matrices;
  used through `DogActor` and `DogMotionBlend`.
- **Collision** (`I3D_I3C`): segment, sphere and capsule queries.
- **Draw**: the draw context (`MagSystem::m_draw`; begin `func_0021F6A0`,
  end `func_0021F200`), render stages (`tag_I3dRenderStage_s`), a render
  queue sorted by depth, the model draw entry `0x21FE68` called through
  `i3dCallLocked` (`src/unk/00106658.cpp:131`).
- **GS packets and VIF**: register writes (`0x21B550`, 120 call sites in
  18 files by `notes/I3D.md:75`; `EffMan`'s render is one), DMA tags, VU1
  microcode overlays.
- **Textures**: TIM2 pictures and CLUTs (`tag_I3dTexInfo_s`).
- **Math**: matrices and quaternions.

```mermaid
flowchart TD
    Sys["MagSystem<br/>draw context m_draw"] -->|"begin func_0021F6A0, end func_0021F200"| Draw
    Dog["DogModel, DogActor<br/>dog/"] --> Model["models I3D_BIN<br/>root, nodes"]
    Dog --> Anim["animation I3D_I3M<br/>sample, blend, pose"]
    Gam["GamMan, player"] --> Coll["collision I3D_I3C"]
    Scene["MagScene render, lives"] --> Draw["render stages and queue<br/>model draw 0x21FE68"]
    Eff["effects, magscenerender"] --> Pkt["GS register writes 0x21B550,<br/>DMA tags, VIF"]
    Draw --> Pkt
    Model --> Tex["TIM2 textures, CLUTs"]
    Pkt --> VU1["VU1 microcode overlays"]
    Pkt --> GS["GS hardware via libgraph, libdma"]
```

## 18. Support code: bed/, utl/, system/, debug/

| Part | Files | What it does | Mark |
|---|---|---|---|
| Heaps | `src/bed/bedmemory.*` | `BedMemory`: a buffer cut into blocks with headers (`BEDMEMHEADER`), each allocation tagged with source file and line | [M] |
| Pads | `src/bed/bedpad.*` | `BedPad`: one controller port on `scePad2`, buttons, sticks, vibration | [M] |
| Packs | `src/bed/bedpfh.*` | `BedPfh`: RTPK packs | [M] |
| Mode stack | `src/bed/bedsubmode.*` | `BedSubMode`: a 16-byte state plus a stack of saved states; used by the scene and the lives | [M] |
| Game queries | `src/utl/utlgame.cpp` | helpers on `GamMan`, actors and enemies (5 functions still assembly) | [M] |
| Battle helpers | `src/utl/utlbtl.*` | random numbers, `GamMan` queries, hit checks (`src/utl/utlbtl.h:1-2`; names ours except `theHitCheck`) | [M] code |
| Images | `src/utl/utltm2.*` | TIM2 reader | [M] |
| Misc | `src/utl/utlfile.cpp`, `utlmisc.cpp`, `src/unk/001056E8.cpp` | file helpers; VU0 conversions, a text tokenizer, a frame counter, the global `operator new` and `delete` (`001056E8.cpp:1-4`) | [M] code, names ours |
| Dog search | `src/utl/utlfind.*` | the objects the dog's "find" mode looks for (`utlfind.h:1`) | [M] code, names ours |
| Loading screen | `src/system/sysnowloading.*` (start of the file) | `SysNowLoading`, shown during boot and loads | [M] |
| Asserts | `ror_assert` at 0x215A30 (`config/symbol_addrs_manual.txt:14`, split `unk/00215A30`, still assembly), declared in `include/ror.h:10-12` | assert handler: prints `Assertion Failed: %s(%d)   %s` and spins; the real name is unknown | [I] name, [M] address |
| Debug | `src/debug/naga_debug.cpp`, `motnamecnv*.cpp`, `src/mag/magscenedebug.cpp`, `src/unk/MagLifeWindowDebug.cpp`, `src/unk/EventTestTask.cpp` | debug loaders, motion-name tables, the debug scene mode and window | [M] |

Many matched functions keep `ASSERT`s on fixed lines because the original
`__LINE__` is compiled into the code: do not move those lines (the file
comments say which). **[M]**

```mermaid
flowchart TD
    Bed["bed/"] --> Mem["BedMemory heaps"]
    Bed --> Pad["BedPad pads"]
    Bed --> Pfh["BedPfh packs"]
    Bed --> Sub["BedSubMode mode stack"]
    Utl["utl/"] --> Tm2["TIM2 images"]
    Utl --> Btl["battle helpers"]
    Utl --> Find["file and search helpers"]
    Sys["system/sysnowloading"] --> Load["loading screen"]
    Dbg["debug/, magscenedebug, EventTestTask"] --> Assert["ror_assert"]
    Mem --> Everything["every subsystem"]
    Pad --> MagSys["MagSystem m_pad[2]"]
    Sub --> Scene["MagScene, lives"]
```

## 19. Open questions

- `EmyMain` slot 7, `TskBGLoadArea`/`TskBGLoadMap` slot 7 and
  `X__vfunc_136`: left open in `notes/research/duet-2026-12/APPLY_NAMES.md`.
  `EmyMain` slot 3 is not established either.
- `TskMsgMan__vfunc_04`: one research note calls it `update`, the vtable
  map calls it `exec`. It is `CmnITask` slot 4, whose original name is
  `exec` (`exec__11PLScenePlayiiPv`), and its body is a per-frame step
  that ends the task by returning 1, so `exec` fits. **[M]** for the slot.
- The order of the `MagLifeMenu*` slots 9 to 12 (`init`, `term`, `isInit`,
  `processPad`, [section 13](#13-menus)) is inferred; renaming the
  placeholders and checking that the build is still identical would
  confirm it.
- What the scene render (`MagScene::func_0013BCC0`, `mag/magscenerender`)
  does in which order; it is still assembly.
- The cut between `mag/maglifewindow` and `mag/maglifetest` near 0x1308BC
  (open in `APPLY_NAMES.md`), and between `msg/msgman` and `mcd/mcdman`
  ([section 15](#15-memory-card)).
- `main` (`src/unk/002043DC.cpp:134`) is a draft with one relocation that
  differs; `MagScene::func_001327DC` and `GamTaskMan`'s runner
  `func_001E7A20` are drafts too, so the frame described in sections 3 to
  5 rests partly on drafts.
- The meaning of most script natives' sub-commands
  (`notes/research/R32-sequence-vm.md`, section 7).
- The save data layout.

## 20. Where to start

- To follow one frame, read `func_00204864` (`src/unk/002043DC.cpp:206`),
  then `MagSystem::update` (`src/mag/magsystem.cpp:912`), then
  `MagScene::func_001327DC` (`src/mag/magscene.cpp:722`).
- To understand a character, start with `src/dog/dogactor.h` and the
  `MagLifeControlChara` slots in `src/mag/maglife.h`.
- To understand game logic, read a task's `exec` (search for `__vfunc_04`
  in `src/unk/Tsk*.cpp`) and the script natives in
  `src/system/sysnowloading.cpp`.
- `notes/class_hierarchy.txt` lists every class with its slot count;
  `symbols/ghidra_symbols.tsv` says which names are original.
- `notes/PROJECT_STATE.md` is the project's running log (in Spanish);
  `notes/research/` has the research notes this document cites.
