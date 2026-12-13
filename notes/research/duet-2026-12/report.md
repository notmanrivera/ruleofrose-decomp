# Rule of Rose decomp — combined report for the four tasks

Repository `notmanrivera/ruleofrose-decomp`, `main` at `3005fbf` (2026-12-12). Four independent reports, written read-only; nothing in the repo or on GitHub was changed, and no game data is included. Each report is kept whole below, with its headings shifted down one level.

Companion files (same folder): `task2-symbols-vfunc.tsv` (426 rows), `task2-symbols-func.tsv` (108), `task2-splits.tsv` (62), `task2-fields.tsv` (24).

## Contents

1. Task 1 — Quality audit of matched code
2. Task 2 — Engine research and naming
3. Task 3 — Phase 3 plan: booting a NON_MATCHING build in PCSX2
4. Task 4 — PC port plan (PS2 layer replacement)

## Overview

- **Task 1:** the checkers are green but see one shape of each problem. About 350 more fixed-offset lines, 462 local struct definitions, 294 symbols declared with conflicting types and 552 uncommented `PS2_REG` pins. On a host build, `DogActor` is 0x4E0 instead of 0x4D0 and `MagScene`, `MagSystem`, `SysNowLoading` change layout, so hard-coded offsets break the PC port. New `rules_check.py` regexes and clang AST rules are in its section 6.
- **Task 2:** all 62 `unk/` files placed in 10 subsystems; 534 function names (426 vfunc, 108 func_), 24 field names, each citing file and line. Two points to check first: `TskMsgMan__vfunc_04` (R33 says `update`, the report proposes `exec`), and the `mag/maglifetest` split at 0x1308BC, which looks like `MagLifeWindow`'s constructor.
- **Task 3:** start with an overlay build that keeps every original byte in place (drafts after `.bss`, `ld --wrap`, trampoline and call counter), boot with `pcsx2-qt -elf`, and compare savestates over PINE. The shiftable build comes later, after a pointer audit. Nothing was built or booted; section 8 lists 20 questions only testing can answer.
- **Task 4:** at `-m32`, 124 of 129 files already compile with g++ (six small fixes make it 129); target 32-bit first; load data from the user's own ELF at original addresses; render is the critical path. Estimates (one experienced full-time person, about ×2.5 at hobby pace): first window 4–8 weeks, first frame 8–18, title screen 14–32, playable area 34–77. Biggest title-screen blocker: `unk/001A6830` (MnuTitle).


---

## 1. Task 1 — Quality audit of matched code

Repository: `notmanrivera/ruleofrose-decomp`, branch `main`, commit `3005fbf` (2026-12-12 02:06 -0600, "README: 623,544 bytes (001056E8's VU0 pair back to asm)").
Scope: matched code only (the `#else` side of every `#ifdef NON_MATCHING`). Nothing in the repository was changed.

### 1. Summary

The automatic checks are green (`tools/rules_check.py`: "288 raw offsets, 195 alias declarations in matched code, 129 files, none worse"), but they only see one shape of each problem. Reading the files and running wider scanners over the matched code found:

| What | Count in matched code | Seen by a checker today? |
|---|---|---|
| Fixed offsets in forms `rules_check.py` does not match (subscripted casts, `char *` variables + offset, offsets kept in an `int` local, `offsetof` arithmetic, call result + offset, stride multiplications) | **~350 lines** in 60+ files, on top of the 288 counted | No |
| Hard-coded DogActor stride `idx * 0x4D0` and `+ 0x2920` (start of `MagScene::m_actor`) | 14 sites in 8 files | No |
| Struct/class definitions inside `.cpp` files | **462** | No |
| Same type name defined in two or more places (layout views) | 30+ names, e.g. `FileReader` ×5, `FileReadReq` ×4, `PcEffParam` ×4, `Chain` ×4, `DogActor` ×2 | No |
| Global symbols declared with different types in different files | **294** of 2,305 `func_`/`D_` symbols (e.g. `D_006FE6A0`: 8 different types) | No |
| `(...)` prototypes | 124 (about 95 not aliases) | No |
| All-`void *` prototypes | 552 | No |
| `PS2_REG` pins with no comment on the line or the 2 lines before | **552 of 570** | No |
| `volatile` locals with no comment | 9 sites | No |
| Empty `asm("" ...)` barriers with operands | 7 | Allowed by `inline_asm_check.py` |
| Permuter leftovers (`new_var`, `perm_*`, `__typeof__`) | 38 `new_var`, 14 `perm_` | No |

The single most important result is that the hidden offsets are not just style: I compiled the headers with a host compiler (`g++ -m32`, `TARGET_PC`) and checked every `// +0xNN` comment with `offsetof`. **`MagScene` (67 of 101 commented members), `MagSystem` (10 of 33) and `SysNowLoading` (5 of 6) have different layouts on PC**, and `sizeof(DogActor)` is 0x4E0 on PC instead of 0x4D0. So every hard-coded `0x4D0`, `0x12540`, `0x42BB0`, `0x520` in matched code addresses the wrong memory in the PC build, while the typed member access next to it would be right. Section 5 has the numbers.

### 2. Method

1. Read `CLAUDE.md`, `docs/DECOMPILING.md` (Typed members, Fake matches, portability), `notes/TECH_DEBT.md`, `notes/IMPOSSIBLE.md`, and the three checkers.
2. Built a "matched view" of `src/`: every line inside `#ifdef NON_MATCHING` blanked, comments removed, line numbers kept, so all counts below are matched code only.
3. Ran my own scanners (not committed anywhere) on that view: hidden offsets by shape, `char *` variable tracking, conflicting declarations across files, local struct definitions and duplicate names, `PS2_REG`/`volatile`/`asm` without comment, permuter names.
4. Read the hot files by hand. Files read in full or in large part: `game/gamtrg.cpp`, `game/gamman.cpp`, `unk/TskEnemyTurn.cpp`, `unk/TskMsgMan.cpp`, `unk/HfmMain.cpp`, `unk/DwfMain.cpp`, `unk/001BE2CC.cpp` + `.h`, `utl/filereader.h`, `unk/EffFire1.cpp`, `mag/magscene.cpp`, `mag/magscene.h`, `mag/maglifemenu.cpp`, `mag/maglifefadekey.cpp`, `mag/maglifewindow.h`, `game/gamman.h`, `dog/dogentity.h`, `dog/dogactor.h`, `mw/i3d.h`, `mw/i3ddraw.h`, `unk/001056E8.cpp`, `system/sysnowloading.cpp`, `task/tsk_bg_load.cpp`, `task/tsk_scene.cpp`, `unk/0020ED9C.cpp`, `mnu/mnusvld.cpp`, `mnu/MnuDiary.cpp`, `mnu/MnuPBook.cpp`. Spot-checked (the cited lines): `mag/magscene2.cpp`, `mag/maglife.cpp`, `mag/magscenefocus.cpp`, `mag/maglifepc.cpp`, `unk/BdsMain.cpp`, `unk/EmyOut.cpp`, `unk/DwfOutFort.cpp`, `unk/001B64C4.cpp`, `unk/001693A4.cpp`, `unk/002043DC.cpp`, `unk/ClrMain.cpp`, `unk/FshMain.cpp`, `unk/GrgMain.cpp`, `unk/EffLight2.cpp`, `mw/i3d.cpp`, `mw/rxmpeg.cpp`, `game/gamsnd.cpp`, `game/gamstat.cpp`, `dog/dogactor.cpp`, `mag/maglifepc3.cpp`.
5. Host layout check: for each of 74 headers that carry `// +0xNN` comments, generated a test file that checks each commented offset with `offsetof` under `g++ -m32 -DTARGET_PC`, plus direct `sizeof` checks.

Limits: I could not run the ee-gcc build (no ELF or asm in the repo, by design), so "likely original" vs "forced" in category 4 is a judgment from the code shape, not from a rebuild. The scanners have some false positives; every row in the table below was checked by reading the line.

### 3. Findings table

Severity: **high** = wrong on the PC port or hides a real type/ABI problem; **medium** = breaks a CLAUDE.md rule, no known runtime effect; **low** = cosmetic or a missing comment.
For category 4 (compiler tricks) the "Problem" column says **likely original** or **forced**.

#### 3.1 Hidden fixed offsets

| File | Function | Line | Problem | Sev. | Suggested fix |
|---|---|---|---|---|---|
| game/gamtrg.cpp | `getDogActor` | 60-63 | `(char *)base + idx * 0x4D0) + 0x2920` = `&scene->m_actor[idx]`; stride is 0x4E0 on PC | high | `return &((MagScene *)&D_006FBD80)->m_actor[idx];` |
| unk/TskEnemyTurn.cpp | `getTurnActor` | ~153 | Same `idx * 0x4D0 + 0x2920` | high | Same as above, return `DogActor *` |
| unk/TskMsgMan.cpp | `getDogActor`, `getDogBase` | 168-171, 1756-1759 | Same stride twice, then `+ offsetof(MagScene, m_actor)` at 1768 | high | `&scene->m_actor[idx]` |
| unk/TskMsgMan.cpp | several | 831, 944, 1818, 4457 | `(DogActorStub *)((char *)&D_006FE6A0 + id * 0x4D0)` | high | Declare `extern DogActor D_006FE6A0[];` once, index it |
| game/gamman.cpp | several | 1368, 4280 | `(char *)&D_006FE6A0 + id * 0x4D0` | high | Same |
| game/gamman.cpp | — | 2865 | `(ActorStub_CAA14 *)((char *)scene + offset + 0x2920)` | high | `&scene->m_actor[n]` |
| mag/magscene.cpp | — | 948 | `((char *)thePtr - (char *)self - 0x2920) / sizeof(DogActor)` | medium | `thePtr - self->m_actor` |
| mag/magscene.cpp | — | 1019 | `*(float *)((char *)&self->m_actor[theNo] + 0x1E8)` (= motion speed) | high | `self->m_actor[theNo].m_motion_now.m_main.m_speed` |
| mag/magscene2.cpp | — | 323 | `*(void **)((char *)self + no * 0x520 + 0x29540) = p;` | high | Index the typed `MagUnk29890` array; its size is 0x530 on PC |
| mag/magscene.cpp | — | 517 | `(DogModel *)&self->m_unk29540[0x10 + i * sizeof(MagUnk29890)]` | medium | Make `m_unk29540` a `MagUnk29890[]` and use its `DogModel` member |
| mag/magscene.cpp | `func_0013580C` | 1759-1813 | 13 × `(MagLifeMenu *)&self->m_unk2BE60[0x2E5B0 - 0x2BE60]`: one blob holds ~13 menu objects | high | Split `m_unk2BE60[0x159F0]` into typed menu members; take their addresses |
| mag/magscene.cpp | several | 317-322, 441, 455, 469, 628, 669, 1411, 1720-1725, 1855 | `((int *)sub)[0/1]`, `((float *)m_unk2AA68)[6]`, `((int *)&self->m_sub_mode)[2..3]` | medium | Give those members their real struct types |
| mag/magscene.cpp | — | 623 | `((int *)self->m_unk85498)[3]` (TECH_DEBT says ICE workaround) | low | Keep, but add the TECH_DEBT reference as a comment on the line |
| game/gamman.cpp | `func_001C6470` | 1238-1245 | Offsets split over locals: `unsigned int off = 0x2AAE0; v0 += off; unsigned int dest_off = 0x22540; dest += dest_off;` = `arg0->m_unk22540[i] = scene->(member at 0x2AAE0)` | high | Name the MagScene member at +0x2AAE0 as `GamElem22540`, then assign typed |
| game/gamman.cpp | `func_001C651C` | 1250-1268 | `register unsigned int off PS2_REG("$16") = 0x22540;` and `*(float *)(arg0_reg + 0x22580)` | high | Loop over `arg0->m_unk22540[i]` members |
| game/gamman.cpp | `func_001C5094/5168/51E0/5240` | 889-926 | `unsigned int off = 0x42BB0; char *p = D_006FBD80 + off;` passed to `(...)` functions; MagScene already has `S2dMes m_s2dMes; // +0x42BB0` | high | `&scene->m_s2dMes` and real S2dMes prototypes |
| game/gamman.cpp | several | 818-820, 1110, 1240, 1678, 1692, 3214, 3250, 3264, 3959, 4310, 4344 | `int off = 0x12540; func_x(p + off, ...)` = `&D_006E9840.m_scene` | high | Typed `MagSystem` extern, `&sys.m_scene` (0x124A0 on PC) |
| unk/HfmMain.cpp | several | 171, 311, 317, 370, 378, 387, 441, 1147, 1257, 1601 | Same `int off = 0x12540;` pattern | high | Same |
| mnu/mnusvld.cpp | — | 396, 484, 496 | `base + 0x12540` | high | Same |
| game/gamman.cpp | `sysWork_CD044` + users | 3539, 3546-3547 | `*(int **)(p + 0xDC1C)`, `*(int *)((char *)sysWork_CD044() + 0xBC)` (call result + offset: not counted) | medium | Type the returned struct |
| game/gamman.cpp | — | 4509, 4531, 4628 | `*(int *)((char *)func_001D2BA8() + 0x120)`, `... func_001D2B8C(...) + 0x254)` | medium | Give `func_001D2B8C/func_001D2BA8` real return types (`ObjStat *`?) |
| unk/TskMsgMan.cpp | — | 2924, 3009, 3026, 3072 | `(int *)((char *)func_001D2B8C(&D_007812C0, arg0) + 0x3D8)` | medium | Same |
| unk/TskMsgMan.cpp | `func_001F42C4` | 3992-4020 | `char *p = base + 0x42BB0;` then `*(volatile int *)(p + 0x93C)` etc. | high | `scene->m_s2dMes.m_xxx` (typed S2dMes members) |
| unk/TskMsgMan.cpp | `func_001ECBE0` | 1248-1251 | `register int slot PS2_REG("$2") = (int)arg0; slot += m_unk218 * 4; *(TskPathWaypoint **)(slot + offsetof(...))` — pointer arithmetic on an `int` | high (int is 32-bit on host but pointers are 64-bit on a 64-bit PC build) | `arg0->m_waypoints[arg0->m_unk218]`; if it does not match, keep the pin with a comment but use `char *` not `int` |
| unk/HfmMain.cpp | `func_00145020` | ~448-475 | Writes `((int *)self->m_padEC)[0..10]` into a member named pad | medium | Replace `m_padEC` with typed members |
| unk/DwfMain.cpp | ctor | 257-327 | `((EmyOut **)self->m_unk48)[1..15] = out;` while `m_unk48` is `int` in the header | high (int holding a pointer array address) | `EmyOut **m_unk48;` in the header |
| unk/HfmMain.cpp | — | 676 | Same `((EmyOut **)self->m_unk48)[cur]` | high | Same |
| unk/DwfMain.cpp, ClrMain.cpp, FshMain.cpp, GotMain.cpp, GrgMain.cpp, PigMain.cpp | copy loops | DwfMain 615/617, ClrMain 453/455, FshMain 397/399, GotMain 180/182, GrgMain 356/358, PigMain 180/182 | `((int *)((char *)(dst + i) + 0x200))[0]` — same hidden member in six files | medium | Name the member at +0x200 in the shared element type |
| mag/maglifemenu.cpp | `MagLifeMenuSelLang__vfunc_09` and siblings | 131-160+ (33 lines) | Virtual functions written as `extern "C"` functions on `char *self`: `char *menu = self + 0x40; *(int *)(menu + 0x1078) = *(int *)(self + 0x30);` | high | Real member functions on the class; typed members |
| unk/0020ED9C.cpp | script VM | 391-557 (~94 lines) | `((int *)&D_007B4700)[argN]` everywhere | medium | Declare `extern int D_007B4700[N];` once and index it |
| system/sysnowloading.cpp | several | 669, 673, 679, 1796, 1805, 1814, 1817, 2492 | `base4 + offsetof(MagScene, m_...)` — offsetof arithmetic instead of `->` | medium | `scene->m_...` |
| system/sysnowloading.cpp | — | 3821 | `*(int *)((char *)&D_007B2294 + arg1 * 0x3C)` | medium | Typed array of a 0x3C struct |
| system/sysnowloading.cpp, task/tsk_bg_load.cpp, unk/EmyOut.cpp | — | 4126; 149, 165; 523 | m2c double-paren form `*((int *) (new_var + 0xC))` (not counted) | medium | Typed access |
| task/tsk_scene.cpp | ctor | 102 | `*(void **)&self->m_pad1C[0x80] = vtbl_15ScenePlaySingle;` — vtable written into a pad array | high (vptr location differs on host ABI) | Real class with `virtual`, or at least a named `m_vtbl` member under `TARGET_PS2` |
| mag/magscene.cpp, magscenefocus.cpp | — | 184, 190, 238; 57, 125 | `(MagFaderView *)&self->m_unk41850`, `*(MagSceneFocusView *)&arg0->m_unk2AA10` (member punned to another type) | medium | Change the member's declared type |
| unk/001B64C4.cpp | — | 903-904 | `(char *)&D_002B8920 + 0x40/0x80` | medium | Typed array |
| unk/EffLight2.cpp | — | 689 | `(EffUvKey *)((char *)track + (num * 0x10) + 0x18)` | medium | Typed key array in the track struct |
| mnu/MnuPBook.cpp | — | 794-798, 1610-1614 | `arg0 + 0x150/0x8C8/0x140/0x8B8` | medium | Typed members |
| game/gamsnd.cpp | — | 348, 350, 568 | `char *base20 = (char *)arg0 + 0x20` | medium | `&arg0->m_unk20` with a real type |
| unk/EffFire1.cpp, unk/BdsMain.cpp | — | 543; 637 | `int off = 0x837E0;` = `&scene->m_unk837E0` | medium | Typed member |
| unk/MagLifeWindowDebug.cpp | — | 111-155 | `int off = 0x2BD20;` = `&scene->m_unk2BD20` | medium | Typed member |
| game/gamman.cpp | — | 1515 | `*(int *)(arg0 + 4)` (decimal offset, not counted) | medium | Typed member |

#### 3.2 Duplicate or local struct definitions, layout views

| File | Function | Line | Problem | Sev. | Suggested fix |
|---|---|---|---|---|---|
| game/gamtrg.cpp | — | 8-28 | `struct GamTrgDogActor` = view of `DogEntity` (`pos` at +0x40 = `m_unk40`, `rot` at +0x50, `m_dirty` at +0x90, pad to 0x4D0); `extern GamTrgDogActor D_006FE6A0[]` (58) | high | Use `DogActor` and its named members |
| game/gamtrg.cpp | — | 6 | `#define M2C_FIELD(...)` in matched code (the checker skips `#define` lines) | medium | Remove; make `rules_check` flag the define |
| game/gamman.cpp | — | 413 | Same `#define M2C_FIELD` | medium | Same |
| unk/TskEnemyTurn.cpp | — | 13-48, 66-69 | Local `TskEnemyTurnObj`, `TskEnemyTurnActor` (pad 0x1E8 + `m_mtnSpeed`, size 0x4D0), a second `class TskEnemyTurn` (also in `002039A4.h:29`, which says `m_actor` is `DogActor *`), `TskEnemyTurnScene { pad[0x2920]; actors[1]; }` | high | Include `002039A4.h`, `dogactor.h`, `magscene.h`; delete local copies |
| unk/TskMsgMan.cpp | — | 148-171 | `DogActorStub` (pad to 0x4D0, `char *vtbl94`), `DogManStub { pad[0x2920]; actors[1]; }` | high | Same |
| unk/EffFire1.cpp | — | 326-337 | Under the **PC** branch: stub `DogVector` and `DogActor { getNodeIndexByName; virtual vfunc18; }` — a PC-only DogActor whose vtable has one slot | high (wrong vtable layout in the port) | Include `dog/dogactor.h` on both sides |
| unk/001BE2CC.h vs utl/filereader.h | — | 9-30 vs 8-30 | Two contradicting `FileReadReq` headers: one types path/buffer as `int`, the other as `const char *` / `void *`. Both are included across the tree | high | Keep `utl/filereader.h`, delete the other, fix includes |
| unk/001BE2CC.cpp | `__10FileReader` | 165-169 | Constructor defined as `extern "C" void __10FileReader(FileReader *)` while the header declares `FileReader()` | high | Define the member constructor |
| unk/001BE2CC.cpp | `func_001BE524` | 268-273 | Defined returning `void`; `utl/filereader.h` declares the member as returning `int` | high | One signature |
| dog/dogactor.cpp, mag/maglifepc3.cpp, unk/001B64C4.cpp | — | 20-46; 9-31; 1057-1061 | Three more local `FileReader`/`FileReadReq` copies (the 001B64C4 one is `{int unk0; int unk4;}`) | medium | Include the header |
| game/gamman.cpp, maglifepc2.cpp, 001B64C4.cpp, 001BE2CC.cpp | — | 374; 22; 91; 97 | `PcEffParam` defined 4 times | medium | One header |
| game/gamman.cpp | — | 106 and 262 | `Chain` defined twice in the same file, plus `gamlist.h:24`, `0020ED9C.h:144` | medium | One header |
| game/gamman.cpp, 001B64C4.cpp, 001BE2CC.cpp | — | 399/292; 119/10; 123/13 | `MapModel`, `Item1A6C0` defined 3 times each | medium | One header |
| EffBreath2Prim.cpp, EffWater1.cpp, Eff0.cpp, EffFire1.cpp | — | 32; 71; 151; 76 | `m2c_block12` (raw m2c type name) defined 4 times | medium | Name it, one header |
| EmyOut.cpp, DwfOutFort.cpp, DwfOutAtkFar.cpp | — | 60; 13; 3 | `EmyMainVtbl3` (hand-written vtable struct) ×3 | medium | One header, or real virtuals |
| dog/doglightpool.h vs unk/EffLight2.cpp | — | 93/32 vs 17/13 | Local `DogLightPool`, `DogLightAmbient` | medium | Include the header |
| mag/magscene.cpp vs maglifemenusp.cpp | — | 1750 vs 29 | `MagMenuSp2` twice | medium | One header |
| mag/magscene.cpp vs maglifetest.cpp | — | 29 vs 24 | `MagLifeTest`, with a local `MagLifeBase` view (`m_unk00[0x14]; void *m_vtbl;`) | medium | Include the header |
| mag/maglifewindow.h vs maglifefadekey.cpp | — | 12 vs 45 | `MagFadeReq` twice (identical today) | low | Delete the local copy |
| mag/magscene.h vs unk/001056E8.cpp | — | 37 vs 29 | `TxtToken` twice, union member named `m_str` in one and `m_string` in the other (ODR violation) | low | One header |
| mw/i3d.h vs mw/i3ddraw.h | — | 47 vs 46 | `I3dDraw` is an opaque `m_unk[0x12168]` on PS2 and a typed struct on PC; **no `STATIC_ASSERT` ties the two sizes** | medium | `STATIC_ASSERT(sizeof(I3dDraw) == 0x12168)` under `TARGET_PS2` once the typed struct is used there |
| gamman.cpp vs MnuDiary.cpp | — | 48 vs 12 | `GamGlobals4440` twice | medium | One header |
| DwfMain.cpp vs DwfOutFort.cpp | — | 35 vs 39 | `DwfObjStatView` twice | medium | One header |
| tsk_bg_load.cpp vs SeManager.h | — | 55 vs 8 | `BgIter` twice | low | One header |
| mnuBase.cpp vs 00106658.cpp | — | 27 vs 91 | `UtlVector` twice | medium | One header |
| tree-wide | — | — | 462 struct/class definitions in `.cpp` (top: gamman 31, Eff0 28, FshMain 19, HfmMain 18, 001D3B44 17, EffWater1 16, ClrMain 15) | medium | Move to headers; ban in checker |

#### 3.3 Untyped and conflicting declarations

| File | Function | Line | Problem | Sev. | Suggested fix |
|---|---|---|---|---|---|
| tree-wide | `D_006FE6A0` | gamman.cpp:408, gamtrg.cpp:58, 00166AD0.cpp:22, ClrMain.cpp:172, 001693A4.cpp:45, 001B64C4.cpp:127, EmyOut.cpp:176, TskEnemyTurn.cpp:71, utlgame.cpp:42 … | Declared as `DogActor[128]`, `GamTrgDogActor[]`, `char[]`, `int`, `DogActorStub_*[]`, `TskEnemyTurnActor[]`: 8 types | high | One declaration `extern DogActor D_006FE6A0[128];` in a header (or drop it and use `scene.m_actor`) |
| tree-wide | `D_006FBD80` | gamsnd.cpp:23, gamstat.h:102, 001693A4.cpp:50, 001D3B44.cpp:38, TskEnemyTurn.cpp:72, gamtrg.cpp:56, 001BE2CC.cpp | `MagScene`, `char`, `char[]`, `int`, `MagSceneStub_*`, `Scene4370`, `TskEnemyTurnScene` | high | `extern MagScene D_006FBD80;` once |
| tree-wide | `D_007812C0` | gamman.h:357, DwfMain.cpp:113, FshMain.cpp:186, GrgMain.cpp:142 | `GamMan`, `int`, `char[]`, `DwfGlobals7812C0`, `FshWrdGlobal`, `GrgWrdGlobal` | high | Same |
| tree-wide | `D_007A4440` | gamstat.h:104, gamman.cpp:53, MnuDiary.cpp:17, 0013E2EC.cpp:17, 001D3B44.cpp:40, GrgMain.cpp:144, MnuPBook.cpp:1639 | `ScrMan`, `GamGlobals4440`, `int`, `MagGameGlobals`, `Sys4440`, `GrgGlobalA`, `PBookSysWork` | high | Same |
| tree-wide | `D_007B205C` | gamflags.h:18 + 9 others | `MagGameState *`, `char *`, `int *`, `SceneGameState *`, `int`, `void *`, `ClrGlobal7B205C *`, `FshGlobalB *`, `GrgGlobalB *`, `NorGlobalB *` | high | Same |
| tree-wide | `D_006E9840`, `D_006E9800`, `D_007B2580`, `D_007B2140`, `D_007A3350` | many | `MagSystem`/`int`/`char[]`; `BedMemory`/`int`; `SndMan`/`int[]`; `EmyManager`/`char[]`; `ACHRstat *`/`ObjStat *`/`int` | high | Same |
| tree-wide | `func_001DA228` | 9 declarations | Return `void` in some, `int` in others; params `(...)`, `(ACHRstat *, , int *)` … | high | One prototype in a header |
| tree-wide | `func_001D890C` | 8 declarations | `int` vs `void` return; first param `ObjStat *`/`ACHRstat *`/`float *`/`void *` | high | Same |
| tree-wide | `func_0021B550`, `func_00166AD0`, `func_00176CC8`, `func_001DC48C`, `func_001D19A8`, `func_001CBE38` (one with `throw()`), `func_001D10D0`, `func_0010423C` | — | Different return or parameter types per file | high | Same |
| game/gamman.cpp | — | 179, 249, 287, 291, 308, 311, 358, 363, 389, 409, 433-444 | `(...)` prototypes, including `func_00118ED8__9MagSystemiii(...)` whose mangled name already says `(MagSystem *, int, int, int)` | high | Use the signature the mangled name gives |
| unk/001693A4.cpp | — | 73, 83 | `X_func_0025B890(...) asm("sceVu0SubVector")`, `X_memset(...) asm("memset")` — SDK and libc functions through variadic aliases | high | Include `libvu0.h` / `<string.h>` |
| unk/002043DC.cpp | — | 41-48 | `sceMc*`/`scePad2*` through `(...)` | high | Include `libmc.h`, `libpad2.h` |
| unk/001BE2CC.cpp | — | 127-160 | Local `rxFileRead(int,int,int)`, `rxFileClose(int)`, `rxFileSeek(int,int,int)` (pointers as `int`) | high | Use the rx header |
| others with `(...)` | — | FshMain.cpp:153-169, MagLifeWindowDebug.cpp:15,40-49, 001D3B44.cpp:77,133-140, sequence.cpp:11-12, maglifemenu.cpp:70-72, mnudlg.cpp:12-15, emy_main.cpp:52,55, TskDamage.cpp:58-60, utlgame.cpp:3, Pig/Bds/Bdl/Grg/Got/Hfm/NorOutAttack (`func_00165734`, `func_00166AD0`) | ~95 non-alias `(...)` prototypes | high | Real prototypes |
| game/gamtrg.cpp | — | 65-109 | Local prototypes and aliases (`X_func_001D966C_v(...)`, `X_func_0010A834__8DogActor(GamTrgDogActor *)`), `extern int D_006E9800/D_006E9840/D_007A4440` | high | Headers |
| unk/001BE2CC.cpp | `func_001BE338` | 180-184 | File path passed as `int` and cast `(const char *)arg1` | high | `const char *` parameter |
| game/gamtrg.cpp | — | 1046-1126 | `*(int *)&fchr->m_unk290` type punning of `m_unk28C/290/294` | medium | Fix the members' types |
| tree-wide | — | — | 552 all-`void *` prototypes | medium | Type them as the callers are typed |

**Port note on `(...)`:** calling a non-variadic function through a variadic prototype is undefined behaviour. On PS2 it happens to work. On x86-64 SysV `float` arguments are promoted to `double` and `%al` must hold the vector-register count; on ARM hard-float (e.g. Vita) variadic floats go in core registers instead of VFP registers. Any `(...)` call that passes a float is a likely PC/Vita bug.

#### 3.4 Compiler tricks (dead stores, temporaries, volatile, register pins)

| File | Function | Line | Problem | Sev. | Suggested fix |
|---|---|---|---|---|---|
| unk/TskEnemyTurn.cpp | `func_00203684`, `func_00203828` | 168-170, 201-203 | `volatile float yaw0, yaw1; volatile float *p1 = &yaw1;` no comment. **Forced**: the original almost certainly called a small inline (e.g. a getter that writes through a reference), which keeps the value in memory | medium | Look for the missing inline (`get_dest_and_start_rot`-style); else comment why |
| unk/TskMsgMan.cpp | `func_001F42C4` | 3999-4016 | `*(volatile int *)(p + 0x93C)` on S2dMes members. **Forced** | high (also hidden offsets) | Typed members; if `volatile` is needed, put it on the member with a comment |
| unk/BdsMain.cpp | — | 343 | `volatile int unused[12];` — stack padding. **Forced** | medium | Find the real local (likely a struct temporary) or comment it |
| unk/EffFire1.cpp | — | 249 | `(*(volatile unsigned int *)&arg0->m_tick)`. **Forced** | low | Comment, or make the member volatile if hardware-shared |
| mag/maglife.cpp | — | 629 | `volatile u_long128 *state` no comment. **Forced** | low | Comment |
| mw/rxmpeg.cpp | — | 776-778, 846-911 | Hardware registers (0x1000F520…) and a polled flag as volatile. **Likely original** | low | Add a one-line comment |
| game/gamman.cpp | — | 3283 | `asm("" ::: "memory")` barrier, no comment. **Forced** | medium | Comment; count in checker |
| unk/0020ED9C.cpp | — | 1158, 1235 | `asm("" : "+r"(result) : : "$7")` — clobber pin. **Forced** | medium | Same |
| mnu/MnuPBook.cpp | — | 779, 1037 | `asm("" : "+r"(temp_v0))` — register-keeping barrier. **Forced** | medium | Same |
| dog/dogactor.cpp | — | 3381, 3397 | `asm volatile("daddu $5, %0, $0" ...)` (real instruction, in TECH_DEBT) and a barrier. **Forced** | medium | Already tracked; add the TECH_DEBT reference on the line |
| mw/i3d.cpp | many | — | 232 of 233 `PS2_REG` pins have no comment. Many pin constants. Mostly **forced** (i3d is ee-gcc 3.2 -O2) | low each, medium as a pattern | One-line reason per pin, or a file-level comment explaining the 3.2 allocator pattern |
| unk/HfmMain.cpp | `func_00145020` | ~448-475 | Six pins on constants (`c7 $3`, `c32 $8`, three `$5`, `c14 $6`, `cD $7`). **Forced** | medium | Same; usually a sign the real code was a struct initializer or a loop |
| game/gamman.cpp | `func_001C651C` and others | 1238, 1250-1268 (+ 36 more) | 38 of 39 pins uncommented, several pin offsets (see 3.1). **Forced** | medium | Comment; remove when the typed form matches |
| unk/001BE2CC.cpp | `func_001BE564` | 284-352 | `register FileReadReq *r PS2_REG("$3")` with gotos, no comment. **Forced** | low | Comment |
| system/sysnowloading.cpp, game/gamstat.cpp, DwfMain, Eff0, MnuPBook, 00166AD0, 0020ED9C, gamsnd, FshMain, TskMsgMan, magscenefocus, mcdman | — | — | 26/26, 21/21, 19, 18, 17, 14, 12, 11/15, 9, 9, 7/12, 7/8 pins uncommented | low | Comment |
| mnu/mnusvld.cpp | — | 956-967 | `new_var`, `new_var2`, and `((MnuRpk *)((MnuRpk *) new_var))` double cast. **Forced** (permuter output) | medium | Rename to a meaningful name; drop the redundant cast if it still matches |
| mag/maglifefadekey.cpp | — | 86-91 | `MagFader *new_var; new_var = self;` — meaningless copy. **Forced** | low | Rename; try without |
| task/tsk_bg_load.cpp | — | 114-117, 148-165 | 11 `new_var` with m2c-style derefs. **Forced** | medium | Rename and type |
| mnu/MnuDiary.cpp | — | 1630, 1634 | `perm_e9/perm_e8` with `__typeof__(base + 0x1A6C0)`. **Forced** | medium | Real types |
| game/gamman.cpp, TskMsgMan, HfmMain | — | — | 26, 13, 7 locals named `dummy`/`unused`/`pad` (123 total). Mixed: some **likely original** (debug leftovers in SCE code are common), most **forced** | low | Comment the forced ones |
| game/gamtrg.cpp | `func_001D8DC4` | ~376-390 | Whole body is one comma expression inside an `if`. **Forced** | low | Rewrite as statements if it still matches; else comment |
| game/gamstat.cpp | — | — | 7 `do { } while (0)` blocks outside macros. **Forced** (scheduling) | low | Comment |
| unk/emy_main.cpp | — | — | 14 `(void)x;` statements (44 total). Mixed | low | Comment the ones that change codegen |

#### 3.5 Headers that contradict each other or the PC build

| File | Line | Problem | Sev. | Suggested fix |
|---|---|---|---|---|
| mag/magscene.h | members after `m_actor` | `// +0x…` comments are right on PS2 but every member after `DogActor m_actor[]` is +0x800 on PC (`m_unk29120` comment 0x29120, host 0x29920), because `sizeof(DogActor)` is 0x4E0 on host | high | Either accept a different PC layout (and ban hard-coded offsets everywhere, see 3.1) or add explicit PC padding; add `STATIC_ASSERT(sizeof(DogActor) == 0x4D0)` under `TARGET_PS2` and a host-side check |
| mag/magscene.h | 86-88 | `STATIC_ASSERT` for `MagUnk29890` (0x520) is gated `#ifdef TARGET_PS2`; on host it is 0x530 and nothing notices | medium | Add the PC size check too |
| mag/magsystem.h | — | 10 of 33 comments wrong on PC (`m_draw` 0x3A0 → 0x300, `m_scene` 0x12540 → 0x124A0, `m_pad_ref` 0x97A40 → 0x981E0). Cause: `sceGsDBuff` is 0x230 on PS2 and 0x190 on host because the SDK header uses `unsigned long` for 64-bit GS registers | high | Port-side `libgraph.h` shim with `u_long64`/`uint64_t`; size asserts |
| system/sysnowloading.h | — | 5 of 6 comments wrong on PC (`m_loadImage` 0x230 → 0x190), same cause | high | Same |
| dog/dogentity.h | "+0x94: vtable" | The old g++ 2.96 ABI puts the vptr after the members; host g++ puts it at 0. Every class derived from DogEntity has a different layout on PC | high | Known; this is why the hidden offsets in 3.1 cannot be "just wrong by a constant" — they must go |
| unk/001BE2CC.h vs utl/filereader.h | 9-30 vs 8-30 | Same struct, different member types and names (see 3.2) | high | One header |
| sound/sndman.h | `SndAdpcmCue` | Offset comments are relative to the enclosing `SndSlot` (+0x18), not to the struct they sit in | low | Make the comments struct-relative |
| tree-wide | — | No `STATIC_ASSERT(sizeof(...))` for `DogActor`, `MagScene`, `MagSystem`, `SysNowLoading`, `I3dDraw` (115 asserts repo-wide, none of these) | high | Add them; they are the root of most stride constants |

### 4. Patterns behind the findings

1. **The DogActor stride is the root of many hidden offsets.** `0x4D0` and `0x2920` appear because several files never include `dogactor.h`/`magscene.h` and build their own views instead (`GamTrgDogActor`, `TskEnemyTurnActor`, `DogActorStub`, `DogManStub`). Fixing the views fixes the offsets.
2. **Offsets moved into locals to dodge the checker shape.** `int off = 0x12540; p + off` (79 lines) is the same rule break as `p + 0x12540`, and in many cases it was probably needed to match the register allocation of the original typed access. The typed form `&sys->m_scene` usually generates the same code; where it does not, the comment should say so.
3. **Typed members exist but are not used.** `m_s2dMes` (+0x42BB0), `m_scene` (+0x12540), `m_unk837E0`, `m_unk2BD20`, `m_unk22540` are already named in headers, yet many files still add the raw offset.
4. **Declarations are per file, not per symbol.** The 294 conflicting declarations show the rule "one declaration per symbol" is not enforced. A single generated `include/game_symbols.h` (or per-module headers) would remove whole classes of the problems above at once.

### 5. Host layout evidence

Measured with `g++ -m32 -DTARGET_PC -fsyntax-only` and `offsetof`/`sizeof` probes:

| Item | PS2 (comment / assert) | PC host |
|---|---|---|
| `sizeof(DogActor)` | 0x4D0 | 0x4E0 |
| `offsetof(MagScene, m_actor)` | 0x2920 | 0x2920 |
| `offsetof(MagScene, m_unk29120)` | 0x29120 | 0x29920 |
| `sizeof(MagUnk29890)` | 0x520 | 0x530 |
| `sizeof(sceGsDBuff)` | 0x230 | 0x190 |
| `offsetof(MagSystem, m_scene)` | 0x12540 | 0x124A0 |
| `offsetof(MagSystem, m_draw)` | 0x3A0 | 0x300 |

Headers checked: 74, offset comments checked: 3,344. Real mismatches only in `magscene.h`, `magsystem.h`, `sysnowloading.h`. A few others could not be fully checked (template errors) and are listed in section 7.

### 6. Checker improvements

All rules below should run on the matched view (strip `NON_MATCHING` blocks as `rules_check.py` already does) and should **not** skip `#define` lines.

#### 6.1 Join statements before matching
Today each regex runs per line, so a cast split over two lines escapes. Join continuation lines up to `;` (keep the first line number) before matching. This alone catches the gamman.cpp 1238-1245 and TskMsgMan 1248-1251 shapes.

#### 6.2 New offset regexes (count into the existing "raw offsets" metric)
```python
HEX = r'0x[0-9A-Fa-f]+'
NUM = r'(?:0x[0-9A-Fa-f]+|\d+)'
OFFSET_RULES = [
    # ((T *)expr)[N]  — subscripted cast
    re.compile(r'\(\(\s*[\w\s]+\*+\s*\)\s*[^()]*?\)\s*\[\s*' + NUM + r'\s*\]'),
    # *(T *)((char *)call() + 0x..)  — call result + offset
    re.compile(r'\(\s*(?:char|u8|unsigned char)\s*\*\s*\)\s*\w+\s*\([^)]*\)\s*\+\s*' + NUM),
    # (char *)x + a * 0x4D0 / var + var + 0x..
    re.compile(r'\(\s*(?:char|u8|unsigned char)\s*\*\s*\)\s*[\w&.\->\[\]]+\s*\+\s*[^;]*?\*\s*' + HEX),
    # m2c double-paren deref: *((T *) (x + 0xC))
    re.compile(r'\*\s*\(\s*\(\s*[\w\s]+\*\s*\)\s*\(\s*\w+\s*\+\s*' + NUM + r'\s*\)\s*\)'),
    # decimal deref: *(int *)(arg0 + 4)
    re.compile(r'\*\s*\(\s*[\w\s]+\*\s*\)\s*\(\s*\w+\s*\+\s*\d+\s*\)'),
    # offsetof arithmetic outside STATIC_ASSERT
    re.compile(r'(?<!STATIC_ASSERT\()\+\s*offsetof\s*\('),
    # &member[a - b] blob slicing
    re.compile(r'&\s*[\w.\->]+->m_(?:unk|pad)\w*\s*\[\s*' + HEX + r'\s*-\s*' + HEX + r'\s*\]'),
    # member punned to another type: (T *)&x->m_unkNN / *(T *)&x->m_padNN
    re.compile(r'\(\s*\w+\s*\*\s*\)\s*&\s*[\w.]+(?:->|\.)m_(?:unk|pad)\w*'),
    # (T **)x->m_unkNN used as an array
    re.compile(r'\(\(\s*\w+\s*\*\*\s*\)\s*[\w.]+->m_\w+\s*\)\s*\['),
]
# Known strides that must never appear as literals in matched code
STRIDE = re.compile(r'\b(?:0x4D0|0x2920|0x12540|0x42BB0|0x520)\b')
```

#### 6.3 Type-aware rules (small state machine per function)
- **Byte-pointer variables:** record names declared as `char *x`, `u8 *x`, `unsigned char *x` (also parameters); flag `x + 0x..`, `x[0x..]`, `x + off` later in the same function. (Catches 123 lines today, e.g. maglifemenu 33, gamman 15.)
- **Offset constants in locals:** record `int|unsigned int|u32 NAME = 0x..;` with value ≥ 0x100; flag any later `+ NAME` or `+= NAME`. (79 lines.)
- **Integer holding a pointer:** flag `(int)ptr` or `(u32)ptr` assigned to a variable that is later dereferenced after a cast. (TskMsgMan 1248, gamman 1238.)

#### 6.4 Declaration rules
- **Variadic prototypes:** fail on `re.compile(r'\b\w+\s*\(\s*\.\.\.\s*\)\s*(?:asm\("[^"]*"\))?\s*;')` outside `NON_MATCHING`. Real variadic functions (`printf`-like) take at least one named parameter, so this has no false positives.
- **Conflicting declarations:** collect every `extern` declaration and prototype of `func_*`, `D_*`, and mangled names across `src/` and `include/`; normalise whitespace; fail when one symbol has more than one type. Baseline the current 294 in a TSV like `rules_check.tsv` and only allow the number to go down.
- **Local types:** fail on `re.compile(r'^\s*(?:struct|class|union)\s+\w+\s*(?::[^;{]*)?\{', re.M)` in `.cpp` files (baseline 462), and fail when the same type name is defined in two files.
- **`#define M2C_FIELD`:** flag the define itself (gamtrg.cpp:6, gamman.cpp:413).

#### 6.5 Compiler-trick rules
- `PS2_REG(` and `volatile` (outside headers for hardware registers) must have a `//` comment on the same line or the line before. Baseline 552 pins.
- `inline_asm_check.py`: count empty `asm("" ...)` and `asm volatile("" ...)` statements **that have operands or clobbers** as inline asm, not as allowed barriers. A plain `asm("":::"memory")` can stay allowed if it has a comment.
- Ban identifiers matching `\b(?:new_var\d*|perm_\w+)\b` and `__typeof__` in matched code.

#### 6.6 AST rules (clang, run inside `host_check.py`)
Using libclang or `clang-query` on the existing `TARGET_PC` translation units:
- `cStyleCastExpr(hasDestinationType(pointerType()), has(binaryOperator(hasOperatorName("+"), hasRHS(integerLiteral()))))` — any cast of `ptr + literal` to a pointer, regardless of line breaks or locals that are `const`.
- `arraySubscriptExpr(hasBase(ignoringParenImpCasts(cStyleCastExpr())))` — subscripted casts.
- `memberExpr(member(fieldDecl(matchesName("m_(pad|unk)"))))` under a `cStyleCastExpr` to a different record type — punned members.
- `callExpr(callee(functionDecl(isVariadic(), parameterCountIs(0))))` — calls through `(...)`.
- `binaryOperator(hasOperatorName("*"), hasEitherOperand(integerLiteral(equals(0x4D0))))` — known strides.

#### 6.7 Layout rule
Generate `offsetof` checks from every `// +0xNN` comment in headers (the script I used is ~150 lines of Python) and run them in two modes:
- `TARGET_PS2` semantics (ee-gcc or a 32-bit host with a PS2 ABI shim): comment must equal `offsetof`.
- `TARGET_PC`: report, and require every class with offset comments to have `STATIC_ASSERT(sizeof(T) == N)` for PS2 and a separate expected size for PC. Ungated asserts are better than the current `#ifdef TARGET_PS2` ones, because the PC build is where a wrong size hurts.

### 7. Open points

- `EffLight2.h` shows 2 of 156 offset comments off on host; not inspected.
- `dogmotionblend.h`, `gamlist.h`, `maglifepc.h` (member named `m_vptr`), `0020ED9C.h`, `Eff0.h` could only be partly checked because of template errors in the generated test files.
- `gamsnd.h` mismatches were parser false positives (several declarators on one line).
- The "likely original / forced" calls need a rebuild per site to confirm. The cheapest test: replace the trick with the plain form, rebuild, and diff; if bytes still match, the trick was not needed.

---

## 2. Task 2 — Engine research and naming

Repo: `notmanrivera/ruleofrose-decomp`, `main` at `3005fbff`, read only. Every line reference below is to that commit. Nothing here was pushed, and no game data (asm, ELF, assets) is quoted: evidence is cited by source file and line, and addresses come from `config/splits.tsv`, `symbols/` and the existing `src/` files.

### Summary

| Deliverable | Count | Confidence |
|---|---|---|
| unk/ files placed in subsystems | 62 of 62 | 10 subsystems |
| Path proposals (`config/splits_manual.tsv`) | 62 | 4 high, 32 medium, 26 low |
| Names for `Class__vfunc_NN` placeholders | 426 | 413 high, 13 medium |
| Names for `func_XXXXXXXX` functions | 108 | 69 high, 36 medium, 3 low |
| Field names (`m_unkXX`) | 24 | see table |

The biggest lever turned out to be the vtable slot meaning of each class family. Most placeholders survive because the base class slot is pure or unnamed, so once a family's slot order is proven from code, every subclass's `vfunc_NN` can be named at once. Section 2 proves the slot order for five class families plus four single classes; the 426 vfunc rows all follow from it, and each row was checked against its own body (for example: every proposed destructor tests `flags & 1` and calls delete, every `EmyOut::exec` returns a next-state int, every `pause` takes the bool argument).

All names are plain C++ (`Class::method`, `Class::~Class`), not mangled, as the task asked. One proposed name collides with the R33 inferred list (see Caveats, item 1). No proposed `func_` name duplicates an R33 name.

Files delivered alongside this report (same content as the TSV blocks below):
- `task2-symbols-vfunc.tsv`: 426 rows for `config/symbol_addrs_manual.txt` review
- `task2-symbols-func.tsv`: 108 rows for the same file
- `task2-splits.tsv`: 62 rows for `config/splits_manual.tsv`
- `task2-fields.tsv`: 24 field renames

### 1. Subsystem map

Link order runs by directory in this sequence: `bed, utl, dog, mag, emy, (eff?), (sct/wrd?), snd, msg, mcd, spr, mnu, game, task, system, sequence, debug`. The unk/ files sit inside that order, which is the strongest evidence for their directory. `001BE2CC` is the one exception: it sits between the mnu/ and game/ files, but `src/utl/filereader.h` and `src/utl/fntcanvas.h` already exist for its classes.

1. **Utilities and memory (utl/)**, 3 files: `001056E8` (heap, operator new/delete, frame counter), `00106658` (VU0 vector and angle math, i3d user wrappers, sound-id lookup), `001BE2CC` (FileReader, FileReadReq, date helper, FntCanvas).
2. **Dog engine actors (dog/)**, 1 file: `0010F3A4` (DogActor eye material and blinking).
3. **Mag life and scene layer (mag/)**, 5 files: `MagLifeBwnModeSit`, `0012CCAC`, `0013E2EC`, `00140030`, `MagLifeWindowDebug`.
4. **Enemies (emy/)**, 18 files: one to three per enemy kind (`HfmMain`, `BdsMain`, `BdlMain`, `BdlOutAtk`, `MrtMain`, `ClrMain`, `NorMain`, `NorOutAttack`, `GrgMain`, `FshMain`, `GotMain`, `PigMain`, `DwfMain`, `DwfOutAtkFar`, `DwfOutFort`), then the shared `EmyOut`, `00166AD0` and `001693A4` (EmyOut base, actor/bone helpers, EmyBrain, voice).
5. **Effects (eff/?)**, 6 files: `Eff0`, `EffBreath2Prim`, `EffFire1`, `EffLight2`, `EffMan`, `EffWater1`.
6. **World and scene data (wrd/? or game/?)**, 2 files: `SctLayer`, `WrdSrv`.
7. **Menus and sprites (spr/, mnu/)**, 6 files: `0018BD94`, `mnuBase`, `MnuPBook`, `MnuDiary`, `001A6830`, `001B64C4`.
8. **Game manager (game/)**, 2 files: `001D1BEC`, `001D3B44`.
9. **Tasks (task/)**, 13 files: `TskMtnMove`, `TskMsgMan`, `DisplayMessage`, `SeManager`, `VoiceManager`, `TskSnd`, `TskAttack`, `TskDamage`, `TskCamera`, `001FD424`, `TskEnemyMove`, `TskEnemyTurn`, `002039A4`.
10. **System, script VM and debug (system/, sequence/, debug/)**, 6 files: `002043DC`, `0020ED9C`, `002155F4`, `00215A30`, `00216690`, `EventTestTask`.

```mermaid
flowchart LR
  subgraph core[Engine core]
    utl[utl: heap, vu0 math, FileReader, FntCanvas]
    dog[dog: DogActor eye]
    sys[system: main, heap init]
    seq[sequence: ScrMan script VM]
  end
  subgraph gameplay[Gameplay]
    mag[mag: MagLifeBwn modes, scene helpers, window debug]
    emy[emy: 11 enemy kinds, EmyOut, EmyBrain]
    eff[eff: Eff0 family, EffMan]
    wrd[wrd: SctLayer, WrdSrv]
    gam[game: GamMan object access, per-frame update]
    tsk[task: CmnITask family, enemy move/turn/act]
  end
  subgraph ui[UI]
    spr[spr: Rpk sprite ops]
    mnu[mnu: mnuBase, PBook/Map, Diary, title/options, item]
  end
  dbg[debug: printf, ror_assert, EventTestTask]
  emy --> tsk
  emy --> eff
  emy --> dog
  tsk --> dog
  gam --> tsk
  gam --> wrd
  mag --> dog
  mnu --> spr
  seq --> gam
  sys --> utl
```

### 2. Vtable slot meaning per family (the proof behind the vfunc rows)

Slot numbers are the placeholder numbers (`vfunc_NN` = slot NN).

**CmnITask** (all `Tsk*`, `ScenePlay`, `EventTestTask`), from the header comment in `src/task/cmnitask.h:1-26` and exact linkonce symbols:

| Slot | Name | Proof |
|---|---|---|
| 1 | `get_task_type` | cmnitask.h comment; linkonce `get_task_type` methods |
| 2 | `pause(bool)` | exact `pause__8CmnITaskb` (0x0028A694) |
| 3 | `init` | cmnitask.h comment |
| 4 | `exec(int, int, void*)` | exact `exec__11PLScenePlayiiPv` |
| 5 | `term` | cmnitask.h comment |
| 6 | `~Class` | CmnITask has no dtor; subclasses add theirs at slot 6 (`& 1` then delete in every body) |

**EmyMain** (11 enemy kinds), from `src/emy/emy_main.cpp:121-155`, which calls slots 4, 5 and 6 each frame in that order:

| Slot | Name | Proof |
|---|---|---|
| 1 | `~Class` | `EmyMain__vfunc_01` (emy_main.cpp:809) frees brain and outs |
| 2 | `enterState` | sets `m_curOut = m_unk48[m_curState]`, calls the out's slot 2, refreshes the state-flag table (src/unk/MrtMain.cpp:169, PigMain.cpp:149) |
| 4 | `think` (medium) | picks `m_nextState` from conditions, gated by `m_unk28` (src/unk/MrtMain.cpp:46-48) |
| 5 | `updateState` | brain transition via `func_0016968C` (emy_main.cpp:896, PigMain.cpp:97) |
| 6 | `execState` | on a state change calls out slot 4 then self slot 2; then `m_nextState = out->slot3()` (MrtMain.cpp:160, PigMain.cpp:132) |
| 7 | not named | only some kinds have it (HfmMain returns 1, NorMain has a body); meaning unproven |

**EmyOut** (every `*Out*` state class): slot 1 = `~Class`, 2 = `enter`, 3 = `exec` (returns the next state, -1 = stay), 4 = `exit`. Checked on src/unk/NorOutAttack.cpp:203, 210, 237 and against the EmyMain call sites above.

**Eff0** (all `Eff*` classes), from `src/unk/Eff0.h:1-12`: dtor, `init` = 2, `term` = 3, `exec` = 4, `liveExec` = 5 (pure), `render`, `renderPreMain`, `renderMain` = 8, `createPacketEntry`, `setVisible` = 10 (medium), `liveActivateExec`, `updateZDepth`. Subclass inits call `Eff0__vfunc_02` (src/unk/Eff0.cpp:457, 621, 805, 1013). Slot 8 is proven by 18 sibling classes that have an exact `renderMain__<cls>PQ24Eff011RENDERPARAM...` symbol and by `Eff0::renderPreMain` calling slot 8.

**mnuBase** (`mnuBase`, `MnuPBook`, `MnuMap`, `MnuDiary`), from `src/unk/mnuBase.h:1-11`: 1 dtor, 2 `init`, 3 `term`, 4 `isInit`, 5 `exec`, 6 `draw`, 7 `setupTex` (medium), 8 `getType`, 9 `getFlags`, 10 `openRpk`, 11 `closeRpk`.

**Single classes**: slot 1 is the destructor for `DisplayMessage`, `SeManager`, `WrdSrv` and `GamMan` (each body tests `flags & 1` and deletes).

### 3. Proposed paths for the unk/ files

Format as requested: `file, proposed_path, evidence`; the confidence is the bracketed word at the start of the evidence. Directory guesses are much stronger than file names: the 72 names in `notes/source_files.txt` show the conventions (lowercase, `dir/name`, numeric suffix for continuation files such as `maglifepc2`, `magscene2`, `motnamecnv0`, and `tsk_<words>` under task/), and those conventions drive the file names below.

```tsv
file	proposed_path	evidence
unk/001056E8	utl/utlmisc2	[low] Sits between utl/utlmisc (utlIsTcc) and utl/utlfile; holds heapInit/heapAlloc/heapFree, global operator new/delete, countFrame (config/splits_manual.tsv:38). Directory utl is near-certain from its neighbours; the "2" suffix follows maglifepc2/magscene2. Alternative: these are the tail of utl/utlmisc
unk/00106658	utl/utlvu0	[low] Between utl/utlfind and dog/dogmotionblend; vector/angle math over sceVu0 (vecCross, vecDist, vecDirToRot), i3d user wrappers, sndConvertId (config/splits_manual.tsv:41). Directory utl from position; name is a guess (alternatives: utl/utlmath, tail of utl/utlfind)
unk/0010F3A4	dog/dogactor2	[medium] DogActor's eye methods (material "eye", blinking, fields +0x470..+0x494); its .rodata follows the 9DogEntity/8DogActor RTTI names and precedes "dog/dogcamera.cpp" (config/splits_manual.tsv:43,45). dog/ is certain; may also be dog/dogeye or simply the end of dog/dogactor
unk/MagLifeBwnModeSit	mag/maglifebwn2	[medium] MagLifeBwn setSitMode/setTargetPos (func_00125A20/func_00125A3C) plus MagLifeBwnMode{Fuse,Move,Null,Sit,Wait}; between mag/maglifebwn and mag/maglifebwnmode (config/splits_manual.tsv:76). Its .rodata starts right after MagLifeBwn's own type names. Alternative: head of mag/maglifebwnmode
unk/0012CCAC	mag/maglifepcbtl2	[low] One 260-byte function between mag/maglifepcbtl and mag/maglifepceff, cut "certain" by the generator (config/splits.tsv:45); no asm in the repo, so contents unchecked. A dog/dogmodel.h assert was noted in its .rodata during the earlier review
unk/0013E2EC	mag/magscenecamera2	[low] Angle helpers (limitAngle, vecPitch, vecYaw) plus MagScene state/flag access (includes mag/magscene.h, msg/msgman.h); between mag/magscenecamera and mag/magscenelight. Alternative: mag/magscene3 (magscene2 is already known)
unk/00140030	mag/magscenetenkyu2	[low] One 864-byte function between mag/magscenetenkyu and mag/magscenefocus, cut "certain" (config/splits.tsv:61); no asm in the repo; a bed/bedpfh.h reference was noted earlier. Only the mag/ directory is reliable
unk/MagLifeWindowDebug	mag/maglifewindowdebug	[high] Class MagLifeWindowDebug only: its RTTI 18MagLifeWindowDebug at 0x2EF238 and its ctor func_00144214 (config/splits_manual.tsv:79); mag/ classes map one class to one lowercase file (maglifewindow, maglifebwn)
unk/HfmMain	emy/emy_hfm	[medium] HfmMain and its Hfm outs; enemy classes all derive EmyMain/EmyOut (src/emy/emy.h). emy/ follows the only known name emy/emy_main.cpp; the emy_<kind> pattern is a guess
unk/BdsMain	emy/emy_bds	[medium] BdsMain and Bds outs (EmyMain/EmyOut subclasses); same reasoning as emy/emy_hfm
unk/BdlMain	emy/emy_bdl	[medium] BdlMain, BdlOutSearch/Stared/Walk; split from BdlOutAtk at a 16-aligned .rodata cut (config/splits_manual.tsv:81-82)
unk/BdlOutAtk	emy/emy_bdl2	[medium] BdlOutAtk/Win/Dead; a second file of the same enemy (config/splits_manual.tsv:82), named with the numeric continuation suffix seen in maglifepc2/maglifepc3
unk/MrtMain	emy/emy_mrt	[medium] MrtMain and Mrt outs; RTTI 7MrtMain starts its .rodata (config/splits_manual.tsv:83)
unk/ClrMain	emy/emy_clr	[medium] ClrMain and Clr outs (config/splits_manual.tsv:60)
unk/NorMain	emy/emy_nor	[medium] NorMain only; the Nor outs follow in unk/NorOutAttack
unk/NorOutAttack	emy/emy_nor2	[medium] NorOut* classes, second file after NorMain
unk/GrgMain	emy/emy_grg	[medium] GrgMain and Grg outs (config/splits_manual.tsv:64)
unk/FshMain	emy/emy_fsh	[medium] FshMain and Fsh outs
unk/GotMain	emy/emy_got	[medium] GotMain and Got outs (config/splits_manual.tsv:63)
unk/PigMain	emy/emy_pig	[medium] PigMain and Pig outs (config/splits_manual.tsv:65)
unk/DwfMain	emy/emy_dwf	[medium] DwfMain, DwfOut Appear/AtkNear/Disappear/Pickup/Serch/Wait/Walk (config/splits_manual.tsv:61)
unk/DwfOutAtkFar	emy/emy_dwf2	[medium] DwfOutAtkFar/Parts/Stared/Test/Win, second Dwf file
unk/DwfOutFort	emy/emy_dwf3	[medium] DwfOutFort/Dead/Irritate; split from DwfOutAtkFar at the 16-aligned 0x2F10C0 (config/splits_manual.tsv:84)
unk/EmyOut	emy/emy_main2	[medium] Starts right after emy/emy_main: EmyOut ctor func_00166A1C, dtor, EmyMain setters (setGroup, setThinkEnable, pause) and HP checks (src/unk/EmyOut.cpp:419-618). Alternative: emy/emy_out
unk/00166AD0	emy/emy_main3	[low] EmyOut/EmyMain helpers on actors and bones (cGetBone, bOffset, bSetYaw), effect/sound parameter setup using EmyMain fields (src/unk/00166AD0.cpp:202-380). Alternative: emy/emy_util
unk/001693A4	emy/emy_brain	[low] EmyBrain node methods (func_0016957C, func_0016968C used by every enemy's updateState) and EmyOut voice helpers (stopVoice func_0016947C, src/unk/001693A4.cpp:124). Last emy file before the effect classes
unk/Eff0	eff/eff0	[low] Eff0 base plus EffBg1, EffBlood*, EffBreath1. Effect classes are linked in alphabetical class order (Eff0 < Bg1 < Blood < Breath1 < Breath2 < CameraAnim1 < Dust2 < Fire ...), suggesting one file per alphabetical group. No eff/ path survives in strings; "data/eff/eff.bin" (EffMan) hints at the name. Could also live under emy/ or game/
unk/EffBreath2Prim	eff/effbreath2	[low] EffBreath2*, EffCameraAnim1; continues the alphabetical effect order (see eff/eff0)
unk/EffFire1	eff/efffire	[low] EffDust2, EffFire*, EffFog*; continues the alphabetical effect order
unk/EffLight2	eff/efflight	[low] EffFindItem1 (out of order), EffFoot*, EffGeneric1, EffLight1-3; owns 0x176694-0x176A33 (config/splits_manual.tsv:62,86)
unk/EffMan	eff/effman	[medium] EffMan manager: effect-name table, "data/eff/eff.bin", queue/find (config/splits_manual.tsv:87)
unk/EffWater1	eff/effwater	[low] EffCloud1, EffMuzzleFlash1, EffReload1, EffSteam*, EffWater1/3 - an alphabetical run of its own after EffMan
unk/SctLayer	wrd/sctlayer	[low] SctGroup/SctLayer/SctMap (relocate, clearGroupMarks, map ctor/release); includes unk/WrdSrv.h. Between the effects and snd/sndman; directory unknown (wrd/, game/ or scn/)
unk/WrdSrv	wrd/wrdsrv	[low] WrdSrv (world server: cell rects, sctCellHeight, WrdSrv__vfunc_01 dtor); paired with SctLayer
unk/0018BD94	spr/sprman2	[medium] MnuRpk-style sprite operations on m_sprTbl (src/unk/0018BD94.cpp:50-146, 330) between spr/sprman and spr/sprtexture. Alternative: spr/sprrpk
unk/mnuBase	mnu/mnubase	[high] mnuBase class and its RTTI 7mnuBase (linkonce __tf7mnuBase, config/splits_manual.tsv:77); first file of the mnu/ run that ends in mnu/mnuselect
unk/MnuPBook	mnu/mnupbook	[high] MnuPBook and MnuMap (picture-book and map screens), "ehon" textures; config/splits_manual.tsv:77
unk/MnuDiary	mnu/mnudiary	[high] MnuDiary class (vfuncs 01-07), includes bed/bedpad.h; between MnuPBook and mnu/mnuselect
unk/001A6830	mnu/mnutitle	[low] MnuTitle, MnuOpt, MnuBoard, MnuMovie, MnuNow, MnuItem per src/unk/001A6830.h; starts at 0x1A90EC after mnu/mnusvld (config/splits_manual.tsv:69). Probably several original files; mnu/mnutitle is a placeholder for the first
unk/001B64C4	mnu/mnuitem	[medium] Item-menu sub-screen (MnuItemView); data points into the previous mnu file's "board1_tcc" (config/splits_manual.tsv:88); right before mnu/mnuSelectLanguage
unk/001BE2CC	utl/filereader	[medium] Starts at __10FileReader (config/splits_manual.tsv:90): FileReader open/read/close, FileReadReq, fileExists, a date helper, then FntCanvas functions; src/utl/filereader.h and src/utl/fntcanvas.h already exist. Suggest a split into utl/filereader + utl/fntcanvas once a cut is found. GamMan__vfunc_01 at 0x1C0C8C at its end may belong to game/gamman
unk/001D1BEC	game/gamman2	[medium] GamMan object access (getACHRstat, getObjStat, hasACHR/hasFCHR, detachActor) right after game/gamman and before game/gamstat
unk/001D3B44	game/gamman3	[low] Called once per frame by GamMan (src/game/gamman.cpp:981, func_001D3B44(GamMan*)); includes game/gamtrg.h; split from 001D1BEC at jtbl_002FC100 (config/splits_manual.tsv:85)
unk/TskMtnMove	task/tsk_mtn_move	[medium] TskMtnMove/TskMtnMove2 (ctor loads _vt$10TskMtnMove, config/splits_manual.tsv:71); task/ files use the tsk_<words> form (tsk_scene, tsk_bg_load)
unk/TskMsgMan	task/tsk_msg_man	[medium] 17 Tsk* classes including TskMsgMan and TskMovePointPath (config/splits_manual.tsv:66). Likely more than one original file
unk/DisplayMessage	task/tsk_disp_msg	[low] DisplayMessage (line buffer, addLine/clearLines). Alternative: msg/
unk/SeManager	task/tsk_se	[low] SeManager (ctor, dtor) and DisplayMessage helpers (src/unk/SeManager.cpp:23-69). Alternative: snd/
unk/VoiceManager	task/tsk_voice	[low] VoiceManager, node lookup by name, GamSnd access; just before task/tsk_scene
unk/TskSnd	task/tsk_snd	[medium] TskSnd ctor sets _vt$6TskSnd; own RTTI "6TskSnd"+"8CmnITask" (config/splits_manual.tsv:93)
unk/TskAttack	task/tsk_attack	[medium] TskAttack ctor sets _vt$9TskAttack (config/splits_manual.tsv:94)
unk/TskDamage	task/tsk_damage	[medium] TskDamage ctor sets _vt$9TskDamage (config/splits_manual.tsv:95)
unk/TskCamera	task/tsk_camera	[medium] TskCamera ctor sets _vt$9TskCamera; "free mem..." helpers first (config/splits_manual.tsv:96)
unk/001FD424	task/tsk_enemy_act	[medium] Enemy attack/damage/dismemberment callbacks taking TskEnemyAct* (config/splits_manual.tsv:280)
unk/TskEnemyMove	task/tsk_enemy_move	[medium] TskEnemyMove methods 0x20067C-0x20313C (config/splits_manual.tsv:281)
unk/TskEnemyTurn	task/tsk_enemy_turn	[medium] TskEnemyTurn ctor and linkonce methods (config/splits_manual.tsv:74)
unk/002039A4	task/tsk_enemy_turn2	[low] TskEnemyTurn sound/target helpers, GamTaskBase timers, global init/shutdown (src/unk/002039A4.h:1-12). Mixed; the init/shutdown part may belong with 002043DC
unk/002043DC	system/sysmain	[low] main(), heapInit/heapAlloc/heapRealloc, SysNowLoading init/term; right before system/sysnowloading. Alternative: a top-level main.cpp
unk/0020ED9C	sequence/scrman	[low] Script VM and context manager (ScrMan, ScrCtx, src/unk/0020ED9C.h:1-20), right after sequence/sequence
unk/002155F4	debug/dbgprint	[low] scePrintf wrappers and format strings (src/unk/002155F4.cpp); between the script VM and debug/mimu_debug
unk/00215A30	debug/ror_assert	[low] ror_assert only (184 bytes, anchor); the debug/ files follow it
unk/00216690	debug/motnamecnv2	[low] Three small functions (40/40/72 bytes) between debug/motnamecnv and debug/naga_debug; no asm in the repo
unk/EventTestTask	debug/event_test	[low] EventTestTask (vfuncs 03/04/06, debug stubs, PC pos/rot getters) after debug/naga_debug; a test task. Alternative: task/tsk_event_test
```

### 4. Proposed function names

#### 4a. vfunc placeholders (426 rows)

These cover every `Class__vfunc_NN` in src/unk/ plus the CmnITask and EmyMain placeholders that remain in src/task/ and src/emy/. Evidence gives the body's file and line plus the family rule from section 2.

```tsv
address	current_name	proposed_name	confidence	evidence
0x0014529C	HfmMain__vfunc_01	HfmMain::~HfmMain	high	src/unk/HfmMain.cpp:535; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x001453C0	HfmMain__vfunc_04	HfmMain::think	medium	src/unk/HfmMain.cpp:567; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x00145560	HfmMain__vfunc_05	HfmMain::updateState	high	src/unk/HfmMain.cpp:613; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x00145604	HfmMain__vfunc_06	HfmMain::execState	high	src/unk/HfmMain.cpp:644; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x00145680	HfmMain__vfunc_02	HfmMain::enterState	high	src/unk/HfmMain.cpp:665; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x00145844	HfmOutWalk__vfunc_02	HfmOutWalk::enter	high	src/unk/HfmMain.cpp:754; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00145894	HfmOutWalk__vfunc_03	HfmOutWalk::exec	high	src/unk/HfmMain.cpp:763; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00145D28	HfmOutWalk__vfunc_04	HfmOutWalk::exit	high	src/unk/HfmMain.cpp:883; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00145D60	HfmOutSlap__vfunc_02	HfmOutSlap::enter	high	src/unk/HfmMain.cpp:896; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014635C	HfmOutSlap__vfunc_04	HfmOutSlap::exit	high	src/unk/HfmMain.cpp:911; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00146378	HfmOutBreak__vfunc_02	HfmOutBreak::enter	high	src/unk/HfmMain.cpp:916; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001463B8	HfmOutBreak__vfunc_03	HfmOutBreak::exec	high	src/unk/HfmMain.cpp:924; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00146460	HfmOutBreak__vfunc_04	HfmOutBreak::exit	high	src/unk/HfmMain.cpp:944; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014647C	HfmOutWalk2__vfunc_02	HfmOutWalk2::enter	high	src/unk/HfmMain.cpp:949; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001464CC	HfmOutWalk2__vfunc_03	HfmOutWalk2::exec	high	src/unk/HfmMain.cpp:958; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001469B0	HfmOutWalk2__vfunc_04	HfmOutWalk2::exit	high	src/unk/HfmMain.cpp:1092; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001469E8	HfmOutRide__vfunc_02	HfmOutRide::enter	high	src/unk/HfmMain.cpp:1105; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00146A20	HfmOutRide__vfunc_03	HfmOutRide::exec	high	src/unk/HfmMain.cpp:1112; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00146AB8	HfmOutRide__vfunc_04	HfmOutRide::exit	high	src/unk/HfmMain.cpp:1139; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00148D30	HfmOutDead__vfunc_02	HfmOutDead::enter	high	src/unk/HfmMain.cpp:1701; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00148E48	HfmOutDead__vfunc_03	HfmOutDead::exec	high	src/unk/HfmMain.cpp:1738; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00148E50	HfmOutDead__vfunc_04	HfmOutDead::exit	high	src/unk/HfmMain.cpp:1743; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00148E6C	HfmOutWin__vfunc_02	HfmOutWin::enter	high	src/unk/HfmMain.cpp:1748; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00148ED4	HfmOutWin__vfunc_03	HfmOutWin::exec	high	src/unk/HfmMain.cpp:1757; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00148F34	HfmOutWin__vfunc_04	HfmOutWin::exit	high	src/unk/HfmMain.cpp:1767; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00148F50	HfmOutBitten__vfunc_02	HfmOutBitten::enter	high	src/unk/HfmMain.cpp:1772; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00148F74	HfmOutBitten__vfunc_03	HfmOutBitten::exec	high	src/unk/HfmMain.cpp:1778; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00149168	HfmOutBitten__vfunc_04	HfmOutBitten::exit	high	src/unk/HfmMain.cpp:1820; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00149184	HfmOutCounter__vfunc_02	HfmOutCounter::enter	high	src/unk/HfmMain.cpp:1825; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001491EC	HfmOutCounter__vfunc_03	HfmOutCounter::exec	high	src/unk/HfmMain.cpp:1838; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001494AC	HfmOutCounter__vfunc_04	HfmOutCounter::exit	high	src/unk/HfmMain.cpp:1890; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001494C8	HfmOutTest__vfunc_02	HfmOutTest::enter	high	src/unk/HfmMain.cpp:1895; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00149EB0	BdsMain__vfunc_01	BdsMain::~BdsMain	high	src/unk/BdsMain.cpp:204; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x00149F10	BdsMain__vfunc_04	BdsMain::think	medium	src/unk/BdsMain.cpp:213; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x0014A034	BdsMain__vfunc_05	BdsMain::updateState	high	src/unk/BdsMain.cpp:258; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x0014A0DC	BdsMain__vfunc_06	BdsMain::execState	high	src/unk/BdsMain.cpp:285; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x0014A158	BdsMain__vfunc_02	BdsMain::enterState	high	src/unk/BdsMain.cpp:306; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0014A2CC	BdsOutWalk__vfunc_02	BdsOutWalk::enter	high	src/unk/BdsMain.cpp:363; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014A2F8	BdsOutWalk__vfunc_03	BdsOutWalk::exec	high	src/unk/BdsMain.cpp:378; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014A7F8	BdsOutWalk__vfunc_04	BdsOutWalk::exit	high	src/unk/BdsMain.cpp:452; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014A830	BdsOutStared__vfunc_02	BdsOutStared::enter	high	src/unk/BdsMain.cpp:465; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014A860	BdsOutStared__vfunc_03	BdsOutStared::exec	high	src/unk/BdsMain.cpp:474; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014A9CC	BdsOutStared__vfunc_04	BdsOutStared::exit	high	src/unk/BdsMain.cpp:519; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014AB38	BdsOutSearch__vfunc_02	BdsOutSearch::enter	high	src/unk/BdsMain.cpp:555; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014AB74	BdsOutSearch__vfunc_03	BdsOutSearch::exec	high	src/unk/BdsMain.cpp:561; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014AC24	BdsOutSearch__vfunc_04	BdsOutSearch::exit	high	src/unk/BdsMain.cpp:585; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014AC40	BdsOutAtk__vfunc_02	BdsOutAtk::enter	high	src/unk/BdsMain.cpp:590; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014B180	BdsOutAtk__vfunc_04	BdsOutAtk::exit	high	src/unk/BdsMain.cpp:603; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014B19C	BdsOutWin__vfunc_02	BdsOutWin::enter	high	src/unk/BdsMain.cpp:608; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014B1F4	BdsOutWin__vfunc_03	BdsOutWin::exec	high	src/unk/BdsMain.cpp:619; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014B25C	BdsOutWin__vfunc_04	BdsOutWin::exit	high	src/unk/BdsMain.cpp:628; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014B278	BdsOutDead__vfunc_02	BdsOutDead::enter	high	src/unk/BdsMain.cpp:633; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014B398	BdsOutDead__vfunc_03	BdsOutDead::exec	high	src/unk/BdsMain.cpp:669; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014B3A0	BdsOutDead__vfunc_04	BdsOutDead::exit	high	src/unk/BdsMain.cpp:674; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014B554	BdlMain__vfunc_01	BdlMain::~BdlMain	high	src/unk/BdlMain.cpp:169; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x0014B5B4	BdlMain__vfunc_04	BdlMain::think	medium	src/unk/BdlMain.cpp:178; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x0014B6D8	BdlMain__vfunc_05	BdlMain::updateState	high	src/unk/BdlMain.cpp:223; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x0014B780	BdlMain__vfunc_06	BdlMain::execState	high	src/unk/BdlMain.cpp:250; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x0014B7FC	BdlMain__vfunc_02	BdlMain::enterState	high	src/unk/BdlMain.cpp:271; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0014B974	BdlOutWalk__vfunc_02	BdlOutWalk::enter	high	src/unk/BdlMain.cpp:326; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014B9A0	BdlOutWalk__vfunc_03	BdlOutWalk::exec	high	src/unk/BdlMain.cpp:341; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014BEB4	BdlOutWalk__vfunc_04	BdlOutWalk::exit	high	src/unk/BdlMain.cpp:413; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014BEEC	BdlOutStared__vfunc_02	BdlOutStared::enter	high	src/unk/BdlMain.cpp:426; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014BF1C	BdlOutStared__vfunc_03	BdlOutStared::exec	high	src/unk/BdlMain.cpp:435; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014C088	BdlOutStared__vfunc_04	BdlOutStared::exit	high	src/unk/BdlMain.cpp:480; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014C1F4	BdlOutSearch__vfunc_02	BdlOutSearch::enter	high	src/unk/BdlMain.cpp:516; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014C230	BdlOutSearch__vfunc_03	BdlOutSearch::exec	high	src/unk/BdlMain.cpp:522; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014C2E0	BdlOutSearch__vfunc_04	BdlOutSearch::exit	high	src/unk/BdlMain.cpp:546; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014C2FC	BdlOutAtk__vfunc_02	BdlOutAtk::enter	high	src/unk/BdlOutAtk.cpp:52; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014CBB8	BdlOutAtk__vfunc_04	BdlOutAtk::exit	high	src/unk/BdlOutAtk.cpp:70; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014CBD4	BdlOutWin__vfunc_02	BdlOutWin::enter	high	src/unk/BdlOutAtk.cpp:75; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014CC2C	BdlOutWin__vfunc_03	BdlOutWin::exec	high	src/unk/BdlOutAtk.cpp:84; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014CC94	BdlOutWin__vfunc_04	BdlOutWin::exit	high	src/unk/BdlOutAtk.cpp:93; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014CDC0	BdlOutDead__vfunc_03	BdlOutDead::exec	high	src/unk/BdlOutAtk.cpp:128; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014CDC8	BdlOutDead__vfunc_04	BdlOutDead::exit	high	src/unk/BdlOutAtk.cpp:133; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014CEF8	MrtMain__vfunc_01	MrtMain::~MrtMain	high	src/unk/MrtMain.cpp:37; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x0014CF58	MrtMain__vfunc_04	MrtMain::think	medium	src/unk/MrtMain.cpp:46; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x0014D1C4	MrtMain__vfunc_06	MrtMain::execState	high	src/unk/MrtMain.cpp:160; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x0014D240	MrtMain__vfunc_02	MrtMain::enterState	high	src/unk/MrtMain.cpp:169; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0014D3CC	MrtOutYyy__vfunc_02	MrtOutYyy::enter	high	src/unk/MrtMain.cpp:256; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014D3F8	MrtOutYyy__vfunc_03	MrtOutYyy::exec	high	src/unk/MrtMain.cpp:262; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014D400	MrtOutYyy__vfunc_04	MrtOutYyy::exit	high	src/unk/MrtMain.cpp:267; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014D41C	MrtOutSerch__vfunc_02	MrtOutSerch::enter	high	src/unk/MrtMain.cpp:272; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014D4A4	MrtOutSerch__vfunc_03	MrtOutSerch::exec	high	src/unk/MrtMain.cpp:284; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014D500	MrtOutSerch__vfunc_04	MrtOutSerch::exit	high	src/unk/MrtMain.cpp:298; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014D614	MrtOutAtk__vfunc_02	MrtOutAtk::enter	high	src/unk/MrtMain.cpp:335; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014D65C	MrtOutAtk__vfunc_03	MrtOutAtk::exec	high	src/unk/MrtMain.cpp:370; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014DB88	MrtOutAtk__vfunc_04	MrtOutAtk::exit	high	src/unk/MrtMain.cpp:475; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014DBA4	MrtOutWin__vfunc_02	MrtOutWin::enter	high	src/unk/MrtMain.cpp:480; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014DBF4	MrtOutWin__vfunc_03	MrtOutWin::exec	high	src/unk/MrtMain.cpp:487; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014DC60	MrtOutWin__vfunc_04	MrtOutWin::exit	high	src/unk/MrtMain.cpp:496; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014DE54	ClrMain__vfunc_01	ClrMain::~ClrMain	high	src/unk/ClrMain.cpp:292; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x0014DEB4	ClrMain__vfunc_04	ClrMain::think	medium	src/unk/ClrMain.cpp:301; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x0014E16C	ClrMain__vfunc_06	ClrMain::execState	high	src/unk/ClrMain.cpp:409; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x0014E224	ClrMain__vfunc_02	ClrMain::enterState	high	src/unk/ClrMain.cpp:421; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0014E73C	ClrOutUp__vfunc_02	ClrOutUp::enter	high	src/unk/ClrMain.cpp:572; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014E750	ClrOutUp__vfunc_03	ClrOutUp::exec	high	src/unk/ClrMain.cpp:577; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014E834	ClrOutUp__vfunc_04	ClrOutUp::exit	high	src/unk/ClrMain.cpp:604; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014EB54	ClrOutDeathUp__vfunc_02	ClrOutDeathUp::enter	high	src/unk/ClrMain.cpp:611; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014EBCC	ClrOutDeathUp__vfunc_03	ClrOutDeathUp::exec	high	src/unk/ClrMain.cpp:629; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0014ECF4	ClrOutDeathUp__vfunc_04	ClrOutDeathUp::exit	high	src/unk/ClrMain.cpp:664; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014EE40	ClrOutMove__vfunc_02	ClrOutMove::enter	high	src/unk/ClrMain.cpp:703; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0014F220	ClrOutMove__vfunc_04	ClrOutMove::exit	high	src/unk/ClrMain.cpp:715; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0014F88C	ClrOutAtk__vfunc_02	ClrOutAtk::enter	high	src/unk/ClrMain.cpp:804; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00150A24	ClrOutAtk__vfunc_04	ClrOutAtk::exit	high	src/unk/ClrMain.cpp:877; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00150A40	ClrOutWin__vfunc_02	ClrOutWin::enter	high	src/unk/ClrMain.cpp:882; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00150A90	ClrOutWin__vfunc_03	ClrOutWin::exec	high	src/unk/ClrMain.cpp:889; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00150B08	ClrOutWin__vfunc_04	ClrOutWin::exit	high	src/unk/ClrMain.cpp:899; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00150DF8	NorMain__vfunc_01	NorMain::~NorMain	high	src/unk/NorMain.cpp:72; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x00150E58	NorMain__vfunc_04	NorMain::think	medium	src/unk/NorMain.cpp:81; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x0015102C	NorMain__vfunc_05	NorMain::updateState	high	src/unk/NorMain.cpp:125; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x001510DC	NorMain__vfunc_06	NorMain::execState	high	src/unk/NorMain.cpp:153; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x00151158	NorMain__vfunc_02	NorMain::enterState	high	src/unk/NorMain.cpp:162; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x00151674	NorOutAttack__vfunc_02	NorOutAttack::enter	high	src/unk/NorOutAttack.cpp:203; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001516AC	NorOutAttack__vfunc_03	NorOutAttack::exec	high	src/unk/NorOutAttack.cpp:210; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00151744	NorOutAttack__vfunc_04	NorOutAttack::exit	high	src/unk/NorOutAttack.cpp:237; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00153030	NorOutBitten__vfunc_02	NorOutBitten::enter	high	src/unk/NorOutAttack.cpp:851; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00153340	NorOutBitten__vfunc_04	NorOutBitten::exit	high	src/unk/NorOutAttack.cpp:926; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015335C	NorOutWalk__vfunc_02	NorOutWalk::enter	high	src/unk/NorOutAttack.cpp:931; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00153398	NorOutWalk__vfunc_03	NorOutWalk::exec	high	src/unk/NorOutAttack.cpp:953; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001536DC	NorOutWalk__vfunc_04	NorOutWalk::exit	high	src/unk/NorOutAttack.cpp:1092; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001536F8	NorOutDead__vfunc_02	NorOutDead::enter	high	src/unk/NorOutAttack.cpp:1097; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015373C	NorOutDead__vfunc_03	NorOutDead::exec	high	src/unk/NorOutAttack.cpp:1109; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00153744	NorOutDead__vfunc_04	NorOutDead::exit	high	src/unk/NorOutAttack.cpp:1114; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00153760	NorOutBrownEv__vfunc_02	NorOutBrownEv::enter	high	src/unk/NorOutAttack.cpp:1119; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001537A0	NorOutBrownEv__vfunc_03	NorOutBrownEv::exec	high	src/unk/NorOutAttack.cpp:1126; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001537FC	NorOutCounter__vfunc_02	NorOutCounter::enter	high	src/unk/NorOutAttack.cpp:1135; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00153B18	NorOutCounter__vfunc_04	NorOutCounter::exit	high	src/unk/NorOutAttack.cpp:1203; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00153B34	NorOutCoax__vfunc_02	NorOutCoax::enter	high	src/unk/NorOutAttack.cpp:1208; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00153B78	NorOutCoax__vfunc_03	NorOutCoax::exec	high	src/unk/NorOutAttack.cpp:1215; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00153D00	NorOutTest__vfunc_02	NorOutTest::enter	high	src/unk/NorOutAttack.cpp:1249; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00153D24	NorOutTest__vfunc_03	NorOutTest::exec	high	src/unk/NorOutAttack.cpp:1255; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00154030	GrgMain__vfunc_01	GrgMain::~GrgMain	high	src/unk/GrgMain.cpp:229; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x00154090	GrgMain__vfunc_04	GrgMain::think	medium	src/unk/GrgMain.cpp:238; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x00154208	GrgMain__vfunc_05	GrgMain::updateState	high	src/unk/GrgMain.cpp:280; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x00154270	GrgMain__vfunc_06	GrgMain::execState	high	src/unk/GrgMain.cpp:300; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x00154340	GrgMain__vfunc_02	GrgMain::enterState	high	src/unk/GrgMain.cpp:325; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x00154780	GrgOutCatch__vfunc_02	GrgOutCatch::enter	high	src/unk/GrgMain.cpp:485; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001547E8	GrgOutCatch__vfunc_03	GrgOutCatch::exec	high	src/unk/GrgMain.cpp:494; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00154A18	GrgOutCatch__vfunc_04	GrgOutCatch::exit	high	src/unk/GrgMain.cpp:551; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00154A34	GrgOutBitten__vfunc_02	GrgOutBitten::enter	high	src/unk/GrgMain.cpp:556; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00154A94	GrgOutBitten__vfunc_03	GrgOutBitten::exec	high	src/unk/GrgMain.cpp:568; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00154B44	GrgOutBitten__vfunc_04	GrgOutBitten::exit	high	src/unk/GrgMain.cpp:594; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00154B60	GrgOutDisappear__vfunc_02	GrgOutDisappear::enter	high	src/unk/GrgMain.cpp:599; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00154F1C	GrgOutDisappear__vfunc_04	GrgOutDisappear::exit	high	src/unk/GrgMain.cpp:707; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00154F54	GrgOutEvent__vfunc_02	GrgOutEvent::enter	high	src/unk/GrgMain.cpp:713; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00154F88	GrgOutEvent__vfunc_03	GrgOutEvent::exec	high	src/unk/GrgMain.cpp:719; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00154F90	GrgOutWalk__vfunc_02	GrgOutWalk::enter	high	src/unk/GrgMain.cpp:724; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00155BF8	GrgOutWalk__vfunc_04	GrgOutWalk::exit	high	src/unk/GrgMain.cpp:866; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00155C14	GrgOutTest__vfunc_02	GrgOutTest::enter	high	src/unk/GrgMain.cpp:871; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00155C2C	GrgOutTest__vfunc_03	GrgOutTest::exec	high	src/unk/GrgMain.cpp:877; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00155D54	FshMain__vfunc_01	FshMain::~FshMain	high	src/unk/FshMain.cpp:194; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x00155DB4	FshMain__vfunc_04	FshMain::think	medium	src/unk/FshMain.cpp:220; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x00156048	FshMain__vfunc_05	FshMain::updateState	high	src/unk/FshMain.cpp:298; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x00156140	FshMain__vfunc_06	FshMain::execState	high	src/unk/FshMain.cpp:349; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x001561BC	FshMain__vfunc_02	FshMain::enterState	high	src/unk/FshMain.cpp:366; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0015694C	FshOutDisappear__vfunc_02	FshOutDisappear::enter	high	src/unk/FshMain.cpp:595; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001569D8	FshOutDisappear__vfunc_04	FshOutDisappear::exit	high	src/unk/FshMain.cpp:606; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00156A5C	FshOutAppear__vfunc_02	FshOutAppear::enter	high	src/unk/FshMain.cpp:616; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00156B48	FshOutAtk__vfunc_02	FshOutAtk::enter	high	src/unk/FshMain.cpp:664; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001570E0	FshOutAtk__vfunc_04	FshOutAtk::exit	high	src/unk/FshMain.cpp:688; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001574E4	FshOutWait__vfunc_02	FshOutWait::enter	high	src/unk/FshMain.cpp:731; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015750C	FshOutWait__vfunc_03	FshOutWait::exec	high	src/unk/FshMain.cpp:737; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00157514	FshOutWalk__vfunc_02	FshOutWalk::enter	high	src/unk/FshMain.cpp:742; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x001577DC	FshOutWalk__vfunc_04	FshOutWalk::exit	high	src/unk/FshMain.cpp:751; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00157814	FshOutSerch__vfunc_02	FshOutSerch::enter	high	src/unk/FshMain.cpp:764; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00157864	FshOutSerch__vfunc_03	FshOutSerch::exec	high	src/unk/FshMain.cpp:771; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001578C4	FshOutSerch__vfunc_04	FshOutSerch::exit	high	src/unk/FshMain.cpp:790; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001578E0	FshOutRound__vfunc_02	FshOutRound::enter	high	src/unk/FshMain.cpp:795; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00157934	FshOutRound__vfunc_03	FshOutRound::exec	high	src/unk/FshMain.cpp:802; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001579B4	FshOutRound__vfunc_04	FshOutRound::exit	high	src/unk/FshMain.cpp:825; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001579D0	FshOutStared__vfunc_02	FshOutStared::enter	high	src/unk/FshMain.cpp:830; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00157B74	FshOutStared__vfunc_04	FshOutStared::exit	high	src/unk/FshMain.cpp:897; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00157B90	FshOutCollision__vfunc_02	FshOutCollision::enter	high	src/unk/FshMain.cpp:922; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00157DF8	FshOutCollision__vfunc_03	FshOutCollision::exec	high	src/unk/FshMain.cpp:939; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00157E48	FshOutWin__vfunc_02	FshOutWin::enter	high	src/unk/FshMain.cpp:949; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00157EB4	FshOutWin__vfunc_03	FshOutWin::exec	high	src/unk/FshMain.cpp:959; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00157F44	FshOutWin__vfunc_04	FshOutWin::exit	high	src/unk/FshMain.cpp:973; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00157F60	FshOutTest__vfunc_02	FshOutTest::enter	high	src/unk/FshMain.cpp:978; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00157F68	FshOutTest__vfunc_03	FshOutTest::exec	high	src/unk/FshMain.cpp:987; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001580B4	FshOutDead__vfunc_03	FshOutDead::exec	high	src/unk/FshMain.cpp:1045; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001581EC	FshOutDead__vfunc_04	FshOutDead::exit	high	src/unk/FshMain.cpp:1078; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00158798	GotMain__vfunc_01	GotMain::~GotMain	high	src/unk/GotMain.cpp:87; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x00158CA4	GotMain__vfunc_05	GotMain::updateState	high	src/unk/GotMain.cpp:98; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x00158D5C	GotMain__vfunc_06	GotMain::execState	high	src/unk/GotMain.cpp:132; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x00158DD8	GotMain__vfunc_02	GotMain::enterState	high	src/unk/GotMain.cpp:149; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0015A034	GotOutParts__vfunc_03	GotOutParts::exec	high	src/unk/GotMain.cpp:491; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015A03C	GotOutParts__vfunc_04	GotOutParts::exit	high	src/unk/GotMain.cpp:496; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015A058	GotOutTest__vfunc_02	GotOutTest::enter	high	src/unk/GotMain.cpp:501; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015A060	GotOutTest__vfunc_03	GotOutTest::exec	high	src/unk/GotMain.cpp:515; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015A580	PigMain__vfunc_01	PigMain::~PigMain	high	src/unk/PigMain.cpp:86; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x0015AA8C	PigMain__vfunc_05	PigMain::updateState	high	src/unk/PigMain.cpp:97; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x0015AB48	PigMain__vfunc_06	PigMain::execState	high	src/unk/PigMain.cpp:132; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x0015ABC4	PigMain__vfunc_02	PigMain::enterState	high	src/unk/PigMain.cpp:149; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0015BD58	PigOutParts__vfunc_02	PigOutParts::enter	high	src/unk/PigMain.cpp:404; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015BDBC	PigOutParts__vfunc_03	PigOutParts::exec	high	src/unk/PigMain.cpp:431; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015BDC4	PigOutParts__vfunc_04	PigOutParts::exit	high	src/unk/PigMain.cpp:436; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015BDE0	PigOutTackle__vfunc_02	PigOutTackle::enter	high	src/unk/PigMain.cpp:441; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015C164	PigOutTackle__vfunc_04	PigOutTackle::exit	high	src/unk/PigMain.cpp:452; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015C180	PigOutTest__vfunc_02	PigOutTest::enter	high	src/unk/PigMain.cpp:457; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015C188	PigOutTest__vfunc_03	PigOutTest::exec	high	src/unk/PigMain.cpp:471; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015C2A4	DwfMain__vfunc_01	DwfMain::~DwfMain	high	src/unk/DwfMain.cpp:190; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x0015C710	DwfMain__vfunc_04	DwfMain::think	medium	src/unk/DwfMain.cpp:341; EmyMain slot 4: per-frame AI decision, sets m_nextState when a state condition fires (called 1st in EmyManager loop emy_main.cpp:140-145)
0x0015CC84	DwfMain__vfunc_05	DwfMain::updateState	high	src/unk/DwfMain.cpp:541; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x0015CD30	DwfMain__vfunc_06	DwfMain::execState	high	src/unk/DwfMain.cpp:574; EmyMain slot 6: on state change calls out slot 4 (exit) + self slot 2 (enterState); m_nextState = out slot 3 (exec)
0x0015CDAC	DwfMain__vfunc_02	DwfMain::enterState	high	src/unk/DwfMain.cpp:583; EmyMain slot 2: m_curOut = m_unk48[m_curState], calls out slot 2 (enter), refreshes per-state flags
0x0015E214	DwfOutDisappear__vfunc_02	DwfOutDisappear::enter	high	src/unk/DwfMain.cpp:1208; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015E2A0	DwfOutDisappear__vfunc_04	DwfOutDisappear::exit	high	src/unk/DwfMain.cpp:1219; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015E324	DwfOutAppear__vfunc_02	DwfOutAppear::enter	high	src/unk/DwfMain.cpp:1229; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015E344	DwfOutAppear__vfunc_03	DwfOutAppear::exec	high	src/unk/DwfMain.cpp:1239; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015E4B0	DwfOutWait__vfunc_02	DwfOutWait::enter	high	src/unk/DwfMain.cpp:1267; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015E514	DwfOutWait__vfunc_03	DwfOutWait::exec	high	src/unk/DwfMain.cpp:1277; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015E51C	DwfOutWalk__vfunc_02	DwfOutWalk::enter	high	src/unk/DwfMain.cpp:1282; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015EA8C	DwfOutWalk__vfunc_04	DwfOutWalk::exit	high	src/unk/DwfMain.cpp:1317; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015EAC4	DwfOutSerch__vfunc_02	DwfOutSerch::enter	high	src/unk/DwfMain.cpp:1330; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015EB00	DwfOutSerch__vfunc_03	DwfOutSerch::exec	high	src/unk/DwfMain.cpp:1336; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0015EBA8	DwfOutSerch__vfunc_04	DwfOutSerch::exit	high	src/unk/DwfMain.cpp:1361; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015EBC4	DwfOutPickup__vfunc_02	DwfOutPickup::enter	high	src/unk/DwfMain.cpp:1366; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x0015EF78	DwfOutPickup__vfunc_04	DwfOutPickup::exit	high	src/unk/DwfMain.cpp:1391; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015EF94	DwfOutAtkNear__vfunc_04	DwfOutAtkNear::exit	high	src/unk/DwfMain.cpp:1396; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0015F2FC	DwfOutAtkNear__vfunc_03	DwfOutAtkNear::exec	high	src/unk/DwfMain.cpp:1403; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x0016097C	DwfOutAtkFar__vfunc_04	DwfOutAtkFar::exit	high	src/unk/DwfOutAtkFar.cpp:82; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00160A44	DwfOutStared__vfunc_02	DwfOutStared::enter	high	src/unk/DwfOutAtkFar.cpp:106; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00160C9C	DwfOutStared__vfunc_04	DwfOutStared::exit	high	src/unk/DwfOutAtkFar.cpp:202; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00160CB8	DwfOutWin__vfunc_02	DwfOutWin::enter	high	src/unk/DwfOutAtkFar.cpp:207; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00160D50	DwfOutWin__vfunc_03	DwfOutWin::exec	high	src/unk/DwfOutAtkFar.cpp:224; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00161160	DwfOutWin__vfunc_04	DwfOutWin::exit	high	src/unk/DwfOutAtkFar.cpp:262; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x001611E0	DwfOutParts__vfunc_03	DwfOutParts::exec	high	src/unk/DwfOutAtkFar.cpp:293; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x001611E8	DwfOutParts__vfunc_04	DwfOutParts::exit	high	src/unk/DwfOutAtkFar.cpp:298; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00161204	DwfOutTest__vfunc_02	DwfOutTest::enter	high	src/unk/DwfOutAtkFar.cpp:303; EmyOut slot 2 = enter (called from EmyMain::enterState on the new current out)
0x00161228	DwfOutTest__vfunc_03	DwfOutTest::exec	high	src/unk/DwfOutAtkFar.cpp:309; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00161A90	DwfOutFort__vfunc_04	DwfOutFort::exit	high	src/unk/DwfOutFort.cpp:86; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00161BD4	DwfOutIrritate__vfunc_03	DwfOutIrritate::exec	high	src/unk/DwfOutFort.cpp:132; EmyOut slot 3 = exec, returns next state id (-1 = stay); result stored in EmyMain::m_nextState
0x00161D8C	DwfOutIrritate__vfunc_04	DwfOutIrritate::exit	high	src/unk/DwfOutFort.cpp:181; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x00162630	DwfOutDead__vfunc_04	DwfOutDead::exit	high	src/unk/DwfOutFort.cpp:526; EmyOut slot 4 = exit (called from EmyMain::execState on the old out when the state changes)
0x0016275C	EmyManager__vfunc_04	EmyManager::exec	high	src/emy/emy_main.cpp:113; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x00164208	EmyMain__vfunc_01	EmyMain::~EmyMain	high	src/emy/emy_main.cpp:809; EmyMain slot 1 = dtor (EmyMain__vfunc_01 emy_main.cpp:809 frees brain and outs)
0x00164FC0	EmyMain__vfunc_05	EmyMain::updateState	high	src/emy/emy_main.cpp:896; EmyMain slot 5: applies m_nextState through the brain (func_0016968C), sets m_curState/m_stateChanged (EmyMain__vfunc_05 emy_main.cpp:896)
0x0016A9AC	Eff0__vfunc_02	Eff0::init	high	src/unk/Eff0.cpp:225; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016A9E0	Eff0__vfunc_03	Eff0::term	high	src/unk/Eff0.cpp:240; Eff0 slot 3 = term (called by every Eff dtor; clears flags, drops parent ref)
0x0016AA04	Eff0__vfunc_10	Eff0::setVisible	medium	src/unk/Eff0.cpp:252; Eff0 slot 10 = setVisible/activate (toggles flag 4, sets flag 8)
0x0016AA2C	Eff0__vfunc_04	Eff0::exec	high	src/unk/Eff0.cpp:260; Eff0 slot 4 = exec (delay countdown, calls slot 11 then slot 5)
0x0016B348	EffBg1__vfunc_05	EffBg1::liveExec	high	src/unk/Eff0.cpp:517; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016B668	EffBloodSpray1__vfunc_02	EffBloodSpray1::init	high	src/unk/Eff0.cpp:615; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016B978	EffBloodSpray1__vfunc_05	EffBloodSpray1::liveExec	high	src/unk/Eff0.cpp:674; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016BA7C	EffBloodSpray1__vfunc_08	EffBloodSpray1::renderMain	high	src/unk/Eff0.cpp:715; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0016BE70	EffBloodSpray2__vfunc_02	EffBloodSpray2::init	high	src/unk/Eff0.cpp:801; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016C258	EffBloodSpray2__vfunc_05	EffBloodSpray2::liveExec	high	src/unk/Eff0.cpp:873; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016C400	EffBloodSpray2__vfunc_08	EffBloodSpray2::renderMain	high	src/unk/Eff0.cpp:923; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0016C7C0	EffBloodStay1__vfunc_02	EffBloodStay1::init	high	src/unk/Eff0.cpp:1004; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016CA00	EffBloodStay1__vfunc_05	EffBloodStay1::liveExec	high	src/unk/Eff0.cpp:1060; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016CAC0	EffBloodStay1__vfunc_08	EffBloodStay1::renderMain	high	src/unk/Eff0.cpp:1089; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0016D01C	EffBloodStay2__vfunc_02	EffBloodStay2::init	high	src/unk/Eff0.cpp:1224; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016D0D0	EffBloodStay2__vfunc_05	EffBloodStay2::liveExec	high	src/unk/Eff0.cpp:1255; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016D4BC	EffBloodStay2__vfunc_08	EffBloodStay2::renderMain	high	src/unk/Eff0.cpp:1338; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0016D870	EffBloodStay3__vfunc_02	EffBloodStay3::init	high	src/unk/Eff0.cpp:1413; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016D8AC	EffBloodStay3__vfunc_05	EffBloodStay3::liveExec	high	src/unk/Eff0.cpp:1422; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016D9A8	EffBloodStay3Prim__vfunc_02	EffBloodStay3Prim::init	high	src/unk/Eff0.cpp:1448; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016DA30	EffBloodStay3Prim__vfunc_05	EffBloodStay3Prim::liveExec	high	src/unk/Eff0.cpp:1466; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016DA44	EffBloodStay3Prim__vfunc_08	EffBloodStay3Prim::renderMain	high	src/unk/Eff0.cpp:1478; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0016DCC8	EffBreath1__vfunc_02	EffBreath1::init	high	src/unk/Eff0.cpp:1614; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016DE40	EffBreath1__vfunc_05	EffBreath1::liveExec	high	src/unk/Eff0.cpp:1652; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016E6E4	EffBreath1Space__vfunc_02	EffBreath1Space::init	high	src/unk/Eff0.cpp:1834; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016E7CC	EffBreath1Space__vfunc_05	EffBreath1Space::liveExec	high	src/unk/Eff0.cpp:1871; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016EB00	EffBreath2__vfunc_02	EffBreath2::init	high	src/unk/EffBreath2Prim.cpp:82; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016EDC0	EffBreath2Prim__vfunc_02	EffBreath2Prim::init	high	src/unk/EffBreath2Prim.cpp:102; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016F380	EffBreath2Ground__vfunc_05	EffBreath2Ground::liveExec	high	src/unk/EffBreath2Prim.cpp:192; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0016F3C8	EffBreath2Ground__vfunc_08	EffBreath2Ground::renderMain	high	src/unk/EffBreath2Prim.cpp:206; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0016F71C	EffCameraAnim1__vfunc_02	EffCameraAnim1::init	high	src/unk/EffBreath2Prim.cpp:278; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0016FAA0	EffCameraAnim1__vfunc_05	EffCameraAnim1::liveExec	high	src/unk/EffBreath2Prim.cpp:310; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x001704A4	EffDust2__vfunc_02	EffDust2::init	high	src/unk/EffFire1.cpp:146; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00170594	EffDust2__vfunc_05	EffDust2::liveExec	high	src/unk/EffFire1.cpp:166; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0017093C	EffDust2Prim__vfunc_02	EffDust2Prim::init	high	src/unk/EffFire1.cpp:181; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x001709C8	EffDust2Prim__vfunc_05	EffDust2Prim::liveExec	high	src/unk/EffFire1.cpp:197; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00170CA4	EffFire1__vfunc_02	EffFire1::init	high	src/unk/EffFire1.cpp:214; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00170D44	EffFire1__vfunc_05	EffFire1::liveExec	high	src/unk/EffFire1.cpp:233; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x001712BC	EffFire1Ex__vfunc_02	EffFire1Ex::init	high	src/unk/EffFire1.cpp:296; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0017145C	EffFire2__vfunc_02	EffFire2::init	high	src/unk/EffFire1.cpp:355; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00171534	EffFire2__vfunc_05	EffFire2::liveExec	high	src/unk/EffFire1.cpp:379; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00171548	EffFire2__vfunc_08	EffFire2::renderMain	high	src/unk/EffFire1.cpp:386; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x001716BC	EffFog1__vfunc_02	EffFog1::init	high	src/unk/EffFire1.cpp:420; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x001717B8	EffFog1__vfunc_05	EffFog1::liveExec	high	src/unk/EffFire1.cpp:440; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00171BFC	EffFog2__vfunc_02	EffFog2::init	high	src/unk/EffFire1.cpp:459; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00172B30	EffFog3__vfunc_02	EffFog3::init	high	src/unk/EffFire1.cpp:722; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00172CB8	EffFog3__vfunc_05	EffFog3::liveExec	high	src/unk/EffFire1.cpp:745; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00172D98	EffFog3Dark__vfunc_02	EffFog3Dark::init	high	src/unk/EffFire1.cpp:777; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00172DE8	EffFog3WeakUp__vfunc_02	EffFog3WeakUp::init	high	src/unk/EffFire1.cpp:789; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00172E08	EffFog3WeakUp__vfunc_05	EffFog3WeakUp::liveExec	high	src/unk/EffFire1.cpp:795; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00172E4C	EffFoot1__vfunc_02	EffFoot1::init	high	src/unk/EffLight2.cpp:170; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00172F4C	EffFoot1__vfunc_05	EffFoot1::liveExec	high	src/unk/EffLight2.cpp:193; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x001731F0	EffFoot1Prim__vfunc_02	EffFoot1Prim::init	high	src/unk/EffLight2.cpp:241; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00173274	EffFoot1Prim__vfunc_05	EffFoot1Prim::liveExec	high	src/unk/EffLight2.cpp:258; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x001732D8	EffFoot1Prim__vfunc_08	EffFoot1Prim::renderMain	high	src/unk/EffLight2.cpp:271; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x00173630	EffFoot2__vfunc_02	EffFoot2::init	high	src/unk/EffLight2.cpp:368; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00173688	EffFoot2__vfunc_05	EffFoot2::liveExec	high	src/unk/EffLight2.cpp:382; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00173A90	EffFoot2Prim__vfunc_02	EffFoot2Prim::init	high	src/unk/EffLight2.cpp:462; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00173B2C	EffFoot2Prim__vfunc_05	EffFoot2Prim::liveExec	high	src/unk/EffLight2.cpp:478; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00173B68	EffFoot2Prim__vfunc_08	EffFoot2Prim::renderMain	high	src/unk/EffLight2.cpp:488; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x00174438	EffGeneric1__vfunc_05	EffGeneric1::liveExec	high	src/unk/EffLight2.cpp:592; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00174DD8	EffLight1__vfunc_02	EffLight1::init	high	src/unk/EffLight2.cpp:753; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00174E9C	EffLight1__vfunc_05	EffLight1::liveExec	high	src/unk/EffLight2.cpp:774; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00175170	EffLight2__vfunc_02	EffLight2::init	high	src/unk/EffLight2.cpp:841; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00175254	EffLight2__vfunc_05	EffLight2::liveExec	high	src/unk/EffLight2.cpp:868; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00175378	EffLight2__vfunc_08	EffLight2::renderMain	high	src/unk/EffLight2.cpp:891; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x00176694	EffFindItem1__vfunc_02	EffFindItem1::init	high	src/unk/EffLight2.cpp:1056; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00176700	EffFindItem1__vfunc_05	EffFindItem1::liveExec	high	src/unk/EffLight2.cpp:1071; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x001788EC	EffMuzzleFlash1__vfunc_02	EffMuzzleFlash1::init	high	src/unk/EffWater1.cpp:179; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00178AC0	EffMuzzleFlash1__vfunc_05	EffMuzzleFlash1::liveExec	high	src/unk/EffWater1.cpp:206; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00178C84	EffMuzzleFlash1__vfunc_08	EffMuzzleFlash1::renderMain	high	src/unk/EffWater1.cpp:242; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x001791AC	EffReload1__vfunc_02	EffReload1::init	high	src/unk/EffWater1.cpp:380; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00179324	EffReload1__vfunc_05	EffReload1::liveExec	high	src/unk/EffWater1.cpp:434; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00179428	EffSteam1__vfunc_02	EffSteam1::init	high	src/unk/EffWater1.cpp:458; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x001797D8	EffSteam1Prim__vfunc_02	EffSteam1Prim::init	high	src/unk/EffWater1.cpp:498; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x001798D8	EffSteam1Prim__vfunc_05	EffSteam1Prim::liveExec	high	src/unk/EffWater1.cpp:523; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00179B9C	EffSteam2__vfunc_02	EffSteam2::init	high	src/unk/EffWater1.cpp:607; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00179C30	EffSteam2__vfunc_05	EffSteam2::liveExec	high	src/unk/EffWater1.cpp:619; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x00179DFC	EffSteam2Prim__vfunc_02	EffSteam2Prim::init	high	src/unk/EffWater1.cpp:647; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x00179E70	EffSteam2Prim__vfunc_05	EffSteam2Prim::liveExec	high	src/unk/EffWater1.cpp:663; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0017A2FC	EffCloud1__vfunc_02	EffCloud1::init	high	src/unk/EffWater1.cpp:683; Eff0 slot 2 = init(Eff0Arg*) (Eff0.h vtable comment; Eff0__vfunc_02 copies kind/delay, refs parent)
0x0017A534	EffCloud1__vfunc_05	EffCloud1::liveExec	high	src/unk/EffWater1.cpp:734; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0017AC5C	EffWater1__vfunc_05	EffWater1::liveExec	high	src/unk/EffWater1.cpp:825; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0017B5E0	EffWater3__vfunc_05	EffWater3::liveExec	high	src/unk/EffWater1.cpp:981; Eff0 slot 5 = liveExec (pure in Eff0; called from Eff0::exec)
0x0017B6D4	EffWater3__vfunc_08	EffWater3::renderMain	high	src/unk/EffWater1.cpp:1013; Eff0 slot 8 = renderMain(RENDERPARAM*,packet,ctx): 18 siblings have exact renderMain__<cls>PQ24Eff011RENDERPARAM...; Eff0 renderPreMain calls slot 8
0x0017E564	WrdSrv__vfunc_01	WrdSrv::~WrdSrv	high	src/unk/WrdSrv.cpp:927; slot 1 = dtor
0x00192B3C	mnuBase__vfunc_01	mnuBase::~mnuBase	high	src/unk/mnuBase.cpp:885; mnuBase slot 1 = dtor (mnuBase.h vtable comment)
0x00192D60	mnuBase__vfunc_03	mnuBase::term	high	src/unk/mnuBase.cpp:962; mnuBase slot 3 = term (mnuBase.h vtable comment; MnuDiary dtor calls it)
0x00193140	mnuBase__vfunc_07	mnuBase::setupTex	medium	src/unk/mnuBase.cpp:1081; mnuBase slot 7 = setupTex (mnuBase.h vtable comment)
0x001938A8	mnuBase__vfunc_10	mnuBase::openRpk	high	src/unk/mnuBase.cpp:1252; mnuBase slot 10 = openRpk (mnuBase.h vtable comment)
0x00193920	mnuBase__vfunc_11	mnuBase::closeRpk	high	src/unk/mnuBase.cpp:1269; mnuBase slot 11 = closeRpk (mnuBase.h vtable comment)
0x00194858	MnuMap__vfunc_01	MnuMap::~MnuMap	high	src/unk/MnuPBook.cpp:792; mnuBase slot 1 = dtor (mnuBase.h vtable comment)
0x00194908	MnuMap__vfunc_02	MnuMap::init	high	src/unk/MnuPBook.cpp:812; mnuBase slot 2 = init (mnuBase.h vtable comment)
0x00194960	MnuMap__vfunc_03	MnuMap::term	high	src/unk/MnuPBook.cpp:820; mnuBase slot 3 = term (mnuBase.h vtable comment; MnuDiary dtor calls it)
0x00194FE4	MnuMap__vfunc_05	MnuMap::exec	high	src/unk/MnuPBook.cpp:1012; mnuBase slot 5 = exec (mnuBase.h vtable comment)
0x00196B2C	MnuPBook__vfunc_01	MnuPBook::~MnuPBook	high	src/unk/MnuPBook.cpp:1608; mnuBase slot 1 = dtor (mnuBase.h vtable comment)
0x00196BDC	MnuPBook__vfunc_02	MnuPBook::init	high	src/unk/MnuPBook.cpp:1643; mnuBase slot 2 = init (mnuBase.h vtable comment)
0x00196D98	MnuPBook__vfunc_03	MnuPBook::term	high	src/unk/MnuPBook.cpp:1667; mnuBase slot 3 = term (mnuBase.h vtable comment; MnuDiary dtor calls it)
0x001976B8	MnuPBook__vfunc_05	MnuPBook::exec	high	src/unk/MnuPBook.cpp:1946; mnuBase slot 5 = exec (mnuBase.h vtable comment)
0x00198290	MnuPBook__vfunc_07	MnuPBook::setupTex	medium	src/unk/MnuPBook.cpp:2290; mnuBase slot 7 = setupTex (mnuBase.h vtable comment)
0x001987B0	MnuDiary__vfunc_01	MnuDiary::~MnuDiary	high	src/unk/MnuDiary.cpp:246; mnuBase slot 1 = dtor (mnuBase.h vtable comment)
0x00198860	MnuDiary__vfunc_02	MnuDiary::init	high	src/unk/MnuDiary.cpp:268; mnuBase slot 2 = init (mnuBase.h vtable comment)
0x00198A38	MnuDiary__vfunc_03	MnuDiary::term	high	src/unk/MnuDiary.cpp:290; mnuBase slot 3 = term (mnuBase.h vtable comment; MnuDiary dtor calls it)
0x00199FCC	MnuDiary__vfunc_07	MnuDiary::setupTex	medium	src/unk/MnuDiary.cpp:873; mnuBase slot 7 = setupTex (mnuBase.h vtable comment)
0x001C0C8C	GamMan__vfunc_01	GamMan::~GamMan	high	src/unk/001BE2CC.cpp:1090; slot 1 = dtor
0x001E8408	TskMtnMove__vfunc_05	TskMtnMove::term	high	src/unk/TskMtnMove.cpp:29; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001E8410	TskMtnMove__vfunc_04	TskMtnMove::exec	high	src/unk/TskMtnMove.cpp:32; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001E8478	TskMtnMove__vfunc_02	TskMtnMove::pause	high	src/unk/TskMtnMove.cpp:37; CmnITask slot 2 = pause(bool) (exact linkonce pause__8CmnITaskb 0x0028A694)
0x001E9224	TskMtnMove2__vfunc_05	TskMtnMove2::term	high	src/unk/TskMtnMove.cpp:92; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001E922C	TskMtnMove2__vfunc_04	TskMtnMove2::exec	high	src/unk/TskMtnMove.cpp:95; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001E9294	TskMtnMove2__vfunc_02	TskMtnMove2::pause	high	src/unk/TskMtnMove.cpp:100; CmnITask slot 2 = pause(bool) (exact linkonce pause__8CmnITaskb 0x0028A694)
0x001E9C78	TskMoveTypeGen__vfunc_06	TskMoveTypeGen::~TskMoveTypeGen	high	src/unk/TskMsgMan.cpp:271; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001E9CAC	TskMoveTypeGen__vfunc_05	TskMoveTypeGen::term	high	src/unk/TskMsgMan.cpp:279; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EAE7C	TskMoveTypeGen__vfunc_04	TskMoveTypeGen::exec	high	src/unk/TskMsgMan.cpp:514; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001EB944	TskMoveTypeRound__vfunc_06	TskMoveTypeRound::~TskMoveTypeRound	high	src/unk/TskMsgMan.cpp:644; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EB978	TskMoveTypeRound__vfunc_05	TskMoveTypeRound::term	high	src/unk/TskMsgMan.cpp:652; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EC59C	TskMovePointPath__vfunc_06	TskMovePointPath::~TskMovePointPath	high	src/unk/TskMsgMan.cpp:1044; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EC5D0	TskMovePointPath__vfunc_05	TskMovePointPath::term	high	src/unk/TskMsgMan.cpp:1052; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EC5D8	TskMovePointPath__vfunc_04	TskMovePointPath::exec	high	src/unk/TskMsgMan.cpp:1055; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001ECBA4	TskMoveSectaFindPath__vfunc_06	TskMoveSectaFindPath::~TskMoveSectaFindPath	high	src/unk/TskMsgMan.cpp:1224; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001ECBD8	TskMoveSectaFindPath__vfunc_05	TskMoveSectaFindPath::term	high	src/unk/TskMsgMan.cpp:1232; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001ED100	TskMoveSectaFindPath__vfunc_04	TskMoveSectaFindPath::exec	high	src/unk/TskMsgMan.cpp:1379; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001EDD08	TskMoveSecta__vfunc_06	TskMoveSecta::~TskMoveSecta	high	src/unk/TskMsgMan.cpp:1546; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EDD3C	TskMoveSecta__vfunc_05	TskMoveSecta::term	high	src/unk/TskMsgMan.cpp:1554; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EE330	TskMoveAdj__vfunc_06	TskMoveAdj::~TskMoveAdj	high	src/unk/TskMsgMan.cpp:1745; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EE364	TskMoveAdj__vfunc_05	TskMoveAdj::term	high	src/unk/TskMsgMan.cpp:1753; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EE36C	TskMoveAdj__vfunc_04	TskMoveAdj::exec	high	src/unk/TskMsgMan.cpp:1761; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001EE6B0	TskRotAdj__vfunc_06	TskRotAdj::~TskRotAdj	high	src/unk/TskMsgMan.cpp:1845; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EE6E4	TskRotAdj__vfunc_05	TskRotAdj::term	high	src/unk/TskMsgMan.cpp:1853; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EE6EC	TskRotAdj__vfunc_04	TskRotAdj::exec	high	src/unk/TskMsgMan.cpp:1856; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001EEC08	TskMovePhysic__vfunc_06	TskMovePhysic::~TskMovePhysic	high	src/unk/TskMsgMan.cpp:1961; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EEC3C	TskMovePhysic__vfunc_05	TskMovePhysic::term	high	src/unk/TskMsgMan.cpp:1969; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001EF11C	TskMovePhysic__vfunc_04	TskMovePhysic::exec	high	src/unk/TskMsgMan.cpp:2133; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001EF414	TskAvoidMove__vfunc_06	TskAvoidMove::~TskAvoidMove	high	src/unk/TskMsgMan.cpp:2219; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001EF448	TskAvoidMove__vfunc_05	TskAvoidMove::term	high	src/unk/TskMsgMan.cpp:2227; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F0398	TskAvoidMove__vfunc_04	TskAvoidMove::exec	high	src/unk/TskMsgMan.cpp:2588; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F0868	TskChrRot__vfunc_06	TskChrRot::~TskChrRot	high	src/unk/TskMsgMan.cpp:2689; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F089C	TskChrRot__vfunc_05	TskChrRot::term	high	src/unk/TskMsgMan.cpp:2697; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F08A4	TskChrRot__vfunc_04	TskChrRot::exec	high	src/unk/TskMsgMan.cpp:2700; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F26E4	TskFrameFunc__vfunc_06	TskFrameFunc::~TskFrameFunc	high	src/unk/TskMsgMan.cpp:3109; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F2718	TskFrameFunc__vfunc_05	TskFrameFunc::term	high	src/unk/TskMsgMan.cpp:3117; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F2778	TskFrameFunc__vfunc_04	TskFrameFunc::exec	high	src/unk/TskMsgMan.cpp:3136; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F40C0	TskGenFrameFunc__vfunc_06	TskGenFrameFunc::~TskGenFrameFunc	high	src/unk/TskMsgMan.cpp:3925; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F40F4	TskGenFrameFunc__vfunc_04	TskGenFrameFunc::exec	high	src/unk/TskMsgMan.cpp:3933; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F41EC	TskSysFunc__vfunc_06	TskSysFunc::~TskSysFunc	high	src/unk/TskMsgMan.cpp:3964; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F4220	TskSysFunc__vfunc_05	TskSysFunc::term	high	src/unk/TskMsgMan.cpp:3972; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F425C	TskSysFunc__vfunc_04	TskSysFunc::exec	high	src/unk/TskMsgMan.cpp:3987; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F448C	TskMovie__vfunc_06	TskMovie::~TskMovie	high	src/unk/TskMsgMan.cpp:4045; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F44E8	TskMovie__vfunc_05	TskMovie::term	high	src/unk/TskMsgMan.cpp:4054; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F48A0	TskSeqEvent__vfunc_05	TskSeqEvent::term	high	src/unk/TskMsgMan.cpp:4163; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F48A8	TskSeqEvent__vfunc_04	TskSeqEvent::exec	high	src/unk/TskMsgMan.cpp:4166; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F4C74	TskMsgMan__vfunc_06	TskMsgMan::~TskMsgMan	high	src/unk/TskMsgMan.cpp:4277; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F4D14	TskMsgMan__vfunc_05	TskMsgMan::term	high	src/unk/TskMsgMan.cpp:4297; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F4D84	TskMsgMan__vfunc_02	TskMsgMan::pause	high	src/unk/TskMsgMan.cpp:4309; CmnITask slot 2 = pause(bool) (exact linkonce pause__8CmnITaskb 0x0028A694)
0x001F4F5C	TskMsgMan__vfunc_04	TskMsgMan::exec	high	src/unk/TskMsgMan.cpp:4320; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F52A8	TskAttach__vfunc_06	TskAttach::~TskAttach	high	src/unk/TskMsgMan.cpp:4413; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F52DC	TskAttach__vfunc_05	TskAttach::term	high	src/unk/TskMsgMan.cpp:4421; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F52E4	TskAttach__vfunc_04	TskAttach::exec	high	src/unk/TskMsgMan.cpp:4424; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F6C84	DisplayMessage__vfunc_01	DisplayMessage::~DisplayMessage	high	src/unk/DisplayMessage.cpp:418; slot 1 = dtor
0x001F6EF0	SeManager__vfunc_01	SeManager::~SeManager	high	src/unk/SeManager.cpp:102; slot 1 = dtor
0x001F7DC8	ScenePlay__vfunc_06	ScenePlay::~ScenePlay	high	src/task/tsk_scene.cpp:185; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F7E48	ScenePlay__vfunc_03	ScenePlay::init	high	src/task/tsk_scene.cpp:197; CmnITask slot 3 = init() (exact init__7TskTest, init__11PLScenePlay)
0x001F7E50	ScenePlay__vfunc_05	ScenePlay::term	high	src/task/tsk_scene.cpp:200; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F82E4	ScenePlay__vfunc_04	ScenePlay::exec	high	src/task/tsk_scene.cpp:298; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F8F84	PLScenePlay__vfunc_06	PLScenePlay::~PLScenePlay	high	src/task/tsk_scene.cpp:345; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x001F91DC	TskSnd__vfunc_04	TskSnd::exec	high	src/unk/TskSnd.cpp:74; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001F9244	TskSnd__vfunc_05	TskSnd::term	high	src/unk/TskSnd.cpp:79; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F9CE8	TskAttack__vfunc_05	TskAttack::term	high	src/unk/TskAttack.cpp:53; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001F9CF0	TskAttack__vfunc_04	TskAttack::exec	high	src/unk/TskAttack.cpp:57; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001FABD0	TskDamage__vfunc_05	TskDamage::term	high	src/unk/TskDamage.cpp:207; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001FABF8	TskDamage__vfunc_04	TskDamage::exec	high	src/unk/TskDamage.cpp:215; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001FC164	TskCamera__vfunc_03	TskCamera::init	high	src/unk/TskCamera.cpp:102; CmnITask slot 3 = init() (exact init__7TskTest, init__11PLScenePlay)
0x001FC16C	TskCamera__vfunc_05	TskCamera::term	high	src/unk/TskCamera.cpp:105; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x001FC174	TskCamera__vfunc_04	TskCamera::exec	high	src/unk/TskCamera.cpp:108; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x001FCE0C	TskBGLoad__vfunc_03	TskBGLoad::init	high	src/task/tsk_bg_load.cpp:169; CmnITask slot 3 = init() (exact init__7TskTest, init__11PLScenePlay)
0x001FCE1C	TskBGLoad__vfunc_04	TskBGLoad::exec	high	src/task/tsk_bg_load.cpp:175; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x0020067C	TskEnemyMove__vfunc_03	TskEnemyMove::init	high	src/unk/TskEnemyMove.cpp:7; CmnITask slot 3 = init() (exact init__7TskTest, init__11PLScenePlay)
0x00200684	TskEnemyMove__vfunc_05	TskEnemyMove::term	high	src/unk/TskEnemyMove.cpp:10; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x002008F0	TskEnemyMove__vfunc_04	TskEnemyMove::exec	high	src/unk/TskEnemyMove.cpp:89; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x00202EC8	TskEnemyMove__vfunc_02	TskEnemyMove::pause	high	src/unk/TskEnemyMove.cpp:788; CmnITask slot 2 = pause(bool) (exact linkonce pause__8CmnITaskb 0x0028A694)
0x00203468	TskEnemyTurn__vfunc_05	TskEnemyTurn::term	high	src/unk/TskEnemyTurn.cpp:76; CmnITask slot 5 = term() (exact term__9TskBGLoad, term__7TskTest)
0x00203494	TskEnemyTurn__vfunc_03	TskEnemyTurn::init	high	src/unk/TskEnemyTurn.cpp:84; CmnITask slot 3 = init() (exact init__7TskTest, init__11PLScenePlay)
0x002034D8	TskEnemyTurn__vfunc_06	TskEnemyTurn::~TskEnemyTurn	high	src/unk/TskEnemyTurn.cpp:99; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x002035D8	TskEnemyTurn__vfunc_04	TskEnemyTurn::exec	high	src/unk/TskEnemyTurn.cpp:128; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
0x0020395C	TskEnemyTurn__vfunc_02	TskEnemyTurn::pause	high	src/unk/TskEnemyTurn.cpp:229; CmnITask slot 2 = pause(bool) (exact linkonce pause__8CmnITaskb 0x0028A694)
0x002168BC	EventTestTask__vfunc_06	EventTestTask::~EventTestTask	high	src/unk/EventTestTask.cpp:70; CmnITask slot 6 = virtual dtor (exact _$_9TskLogger, _$_9TskBGLoad)
0x002168F0	EventTestTask__vfunc_03	EventTestTask::init	high	src/unk/EventTestTask.cpp:78; CmnITask slot 3 = init() (exact init__7TskTest, init__11PLScenePlay)
0x002168F8	EventTestTask__vfunc_04	EventTestTask::exec	high	src/unk/EventTestTask.cpp:81; CmnITask slot 4 = exec(int,int,void*) (exact exec__11PLScenePlayiiPv)
```

#### 4b. func_XXXXXXXX functions (108 rows)

Each row cites the defining file and line and the behaviour that justifies the name. Rows marked `medium` or `low` say what is still uncertain.

```tsv
address	current_name	proposed_name	confidence	evidence
0x00169538	func_00169538	EmyBrain::EmyBrain	high	src/unk/001693A4.cpp:149; EmyMain::createBrain (func_00164364, emy_main.cpp:845) news 0xA8 bytes and calls it with the owner; zeroes count +0x00 and 40 node slots +0x04..+0xA3, stores owner at +0xA4
0x0016957C	func_0016957C	EmyBrain::~EmyBrain	high	src/unk/001693A4.cpp:157; deleting dtor shape: frees the 40 node slots then __builtin_delete when flags & 1; called as func_0016957C(m_brain, 3) by EmyMain dtor (emy_main.cpp:820)
0x00169604	func_00169604	EmyBrain::getNode	high	src/unk/001693A4.cpp:169; returns slot[row] (+0x04 + row*4)
0x00169614	func_00169614	EmyBrain::setNode	high	src/unk/001693A4.cpp:175; stores node in slot[row] and increments count; createBrain calls it once per non-empty transition row (emy_main.cpp:884)
0x00169630	func_00169630	EmyBrain::removeNode	high	src/unk/001693A4.cpp:182; frees slot[row] (func_001D859C(p,3) = node deleting dtor), clears it, decrements count
0x0016947C	func_0016947C	EmyOut::stopVoice	medium	src/unk/001693A4.cpp:124; stops SndMan handle at EmyOut+0x2C (func_00180EA8), sets it to -1 and re-rolls +0x30 = rand(8,24) exactly as EmyOut ctor func_00166A1C initialises them
0x001694C4	func_001694C4	EmyOut::setVoiceWait	medium	src/unk/001693A4.cpp:132; plain setter of EmyOut+0x30 (the rand(8,24) wait the ctor and stopVoice set)
0x00169A14	func_00169A14	emyVecLength3	high	src/unk/001693A4.cpp:279; sqrtf(x*x+y*y+z*z); same body as vecLength3 used elsewhere, local copy
0x00166A1C	func_00166A1C	EmyOut::EmyOut	high	src/unk/EmyOut.cpp:609; sets _vt$6EmyOut, owner, sound handle -1, wait rand(8,24); emy.h header comment already calls it the EmyOut ctor
0x00166108	func_00166108	EmyMain::isHpBelowQuarter	high	src/unk/EmyOut.cpp:414; objStat hp < (ushort)m_unk1D8 >> 2; emy.h:89 documents m_unk1D8 low ushort = max HP; used as a state condition in PigMain.cpp:315
0x00166178	func_00166178	EmyMain::isHpBelowHalf	high	src/unk/EmyOut.cpp:424; objStat hp < max HP >> 1; PigMain.cpp:323
0x00166364	func_00166364	EmyMain::setGroup	medium	src/unk/EmyOut.cpp:484; sets m_unk1C8 and clears the three words after it; EmyManager loop (emy_main.cpp:126-131) indexes m_groups[m_unk1C8]
0x0016649C	func_0016649C	EmyMain::setThinkEnable	medium	src/unk/EmyOut.cpp:533; sets m_unk28; MrtMain::think (MrtMain.cpp:48) returns early while m_unk28 == 0; NorOutAttack::exit re-enables it with 1
0x001664A4	func_001664A4	EmyMain::pause	high	src/unk/EmyOut.cpp:538; sets objStat pause attr, then on==1 suspends m_unk1F0 (TskEnemyMove, func_00202F60) and m_unk1F8 (TskEnemyTurn, func_002039A4), else resumes both
0x00166048	func_00166048	EmyMain::isPlayerOrDogNear	medium	src/unk/EmyOut.cpp:406; func_00169BAC range test (60 units, full circle) against the PC oid and the dog oid, OR of the two
0x00166568	func_00166568	EmyMain::selectByVariant	medium	src/unk/EmyOut.cpp:564; returns tbl[m_unk06], where variant 2 means pick 0/1 at random (rand(0,99) < 50)
0x00166A0C	func_00166A0C	EmyMain::isFlag30Bit0	low	src/unk/EmyOut.cpp:601; returns m_flags30 & 1; meaning of bit 0 unknown, name kept literal
0x00165010	func_00165010	EmyMain::curOutFunc168478	low	src/unk/EmyOut.cpp:95; null-checked forward of m_curOut to func_00168478; name the callee first
0x002039A4	func_002039A4	TskEnemyTurn::suspend	high	src/unk/002039A4.cpp:8; m_paused = 1, stops its sound, freezes actor motion speed (1e-7); same body as TskEnemyMove suspend; header comment in 002039A4.cpp
0x00203A00	func_00203A00	TskEnemyTurn::resume	high	src/unk/002039A4.cpp:23; m_paused = 0, restores actor motion speed from m_mtnSpeed
0x00202F60	func_00202F60	TskEnemyMove::suspend	high	src/unk/TskEnemyMove.cpp:812; TskEnemyMove.cpp:812: m_paused = 1, stops sound, motion speed 1e-7; EmyMain::pause calls it on m_unk1F0
0x00202FBC	func_00202FBC	TskEnemyMove::resume	high	src/unk/TskEnemyMove.cpp:827; TskEnemyMove.cpp:827: m_paused = 0, restores m_work.m_mtnSpeed
0x00202F10	func_00202F10	TskEnemyMove::stop	medium	src/unk/TskEnemyMove.cpp:804; m_active = 0, stops sound handle, clears EmyManager flag for its oid (func_001640AC(...,0))
0x002034C0	func_002034C0	TskEnemyTurn::TskEnemyTurn	high	src/unk/TskEnemyTurn.cpp:92; sets vtbl_12TskEnemyTurn, clears m_actor/m_active
0x001F985C	func_001F985C	TskAttack::TskAttack	high	src/unk/TskAttack.cpp:31; sets vtbl_9TskAttack, clears PTMF, stores oid; splits_manual.tsv R16 row calls 0x1F985C the TskAttack ctor
0x001F9D90	func_001F9D90	TskAttack::create	medium	src/unk/TskAttack.cpp:70; news a TskAttack for an oid, constructs it and registers it with the task manager D_007A3D80 (func_001E71FC)
0x001F9D74	func_001F9D74	TskAttack::tickTimer	medium	src/unk/TskAttack.cpp:65; returns m_timer-- < 1
0x001F9E38	func_001F9E38	TskDamage::TskDamage	high	src/unk/TskDamage.cpp:70; sets vtbl_9TskDamage then tail-calls init helper; splits_manual R16 row
0x001F4088	func_001F4088	TskGenFrameFunc::TskGenFrameFunc	high	src/unk/TskMsgMan.cpp:3916; sets vtbl_TskGenFrameFunc and m_param; installs default PTMF when mode == 1
0x001EC6E8	func_001EC6E8	TskMovePointPath::nextPointOnce	medium	src/unk/TskMsgMan.cpp:1076; advances m_points by one (x,z) pair until m_unk18-1, returns 1 at the end
0x001EC72C	func_001EC72C	TskMovePointPath::nextPointLoop	medium	src/unk/TskMsgMan.cpp:1086; same, but wraps to the first point and never ends
0x001EC774	func_001EC774	TskMovePointPath::nextPointRandomN	medium	src/unk/TskMsgMan.cpp:1098; random point, at most m_unk18 times
0x001EC7E8	func_001EC7E8	TskMovePointPath::nextPointRandom	medium	src/unk/TskMsgMan.cpp:1109; random point forever
0x001E8F88	func_001E8F88	TskMtnMove::isMotionDone	medium	src/unk/TskMtnMove.cpp:80; returns DogActor::func_0010A834(chr) == 0 for its chrID
0x001FBBA4	func_001FBBA4	getFreeMem	high	src/unk/TskCamera.cpp:45; BedMemory::getInfo on the global heap, returns the first word
0x001FBBD0	func_001FBBD0	printFreeMem	high	src/unk/TskCamera.cpp:53; prints "free mem   max/total/size   = %d/%d" through func_00218470
0x00218470	func_00218470	dbgPrintf	high	src/unk/EventTestTask.cpp:869; empty varargs stub (only __builtin_next_arg); gamman.cpp:2633 etc. pass printf format strings
0x00218338	func_00218338	strToLower	high	src/unk/EventTestTask.cpp:812; copies src to dst with tolower
0x00218424	func_00218424	fmodf_	high	src/unk/EventTestTask.cpp:859; a - b * (int)(a / b)
0x00218450	func_00218450	fmodPi	medium	src/unk/EventTestTask.cpp:864; fmodf_(f, PI)
0x001F6C64	func_001F6C64	DisplayMessage::DisplayMessage	high	src/unk/DisplayMessage.cpp:410; sets _vt$14DisplayMessage, m_unk84 = -1, m_unk80 = m_unk88 = 0
0x001F6CEC	func_001F6CEC	DisplayMessage::reset	medium	src/unk/SeManager.cpp:20; same three fields as the ctor, then GamMan func_001CF95C
0x001F6D20	func_001F6D20	DisplayMessage::addLine	high	src/unk/SeManager.cpp:28; m_unk00[m_unk80++] = str (array of 0x20 char*)
0x001F6D84	func_001F6D84	DisplayMessage::clearLines	high	src/unk/SeManager.cpp:35; m_unk80 = 0
0x001F6EDC	func_001F6EDC	SeManager::SeManager	high	src/unk/SeManager.cpp:96; m_count = 0, sets _vt$9SeManager
0x001F6B28	func_001F6B28	vecMoveByYaw	high	src/unk/DisplayMessage.cpp:368; pos.x += sin(a)*d; pos.z += cos(a)*d
0x0016AD94	func_0016AD94	effRand	high	src/unk/Eff0.cpp:364; returns the next byte of a 256-entry random table (index wraps mod 256); used for random angles/scales in EffBreath2Prim.cpp:180-183, EffWater1.cpp:628
0x0016AF20	func_0016AF20	effApplyAmbient	high	src/unk/Eff0.cpp:421; multiplies an RGB by DogLightPool ambient 0
0x0016A8A4	func_0016A8A4	emyPlaySound	medium	src/unk/Eff0.cpp:194; gets the oid position, looks up a sound id via EmyManager (func_00163EA0) and plays it at that position (GamSnd func_001E4EBC); 001FD424.cpp calls it with (oid, 0xB)
0x0016AFCC	func_0016AFCC	EffBg1::EffBg1	high	src/unk/Eff0.cpp:429; placement-new EffGeneric1 then _vt$6EffBg1
0x0016B62C	func_0016B62C	EffBloodSpray1::EffBloodSpray1	high	src/unk/Eff0.cpp:599; Eff0 ctor (func_0016A914) + _vt$14EffBloodSpray1 + clears particles
0x0017A918	func_0017A918	EffWater1::EffWater1	high	src/unk/EffWater1.cpp:771; Eff0 ctor + m_modelBuf = 0 + _vt$9EffWater1
0x0016A914	func_0016A914	Eff0::Eff0	high	src/unk/Eff0.cpp:204; called first by every Eff* ctor above, before the subclass vtable store; Eff0.h names it
0x0016FE88	func_0016FE88	effWrapAngle	high	src/unk/EffBreath2Prim.cpp:424; wraps a float angle into [-PI, PI]; EffFire1.cpp:467,516
0x0016FC20	func_0016FC20	effVecLength3	high	src/unk/EffBreath2Prim.cpp:370; sqrtf(x*x+y*y+z*z)
0x001765E8	func_001765E8	EffLight3::applyAmbient	high	src/unk/EffLight2.cpp:1048; writes m_ambColor * scale into DogLightPool ambient 0
0x00176A3C	func_00176A3C	EffMan::EffMan	high	src/unk/EffMan.cpp:104; constructs FileReader at m_reader, clears scene, counters and tables; splits_manual R6 row
0x00176AA0	func_00176AA0	EffMan::~EffMan	high	src/unk/EffMan.cpp:117; func_00176C50, FileReader dtor, __builtin_delete when flags & 1
0x00177E04	func_00177E04	EffMan::pushQueue	high	src/unk/EffMan.cpp:376; m_queue[m_queueCount++] = id
0x00177E24	func_00177E24	EffMan::removeQueue	high	src/unk/EffMan.cpp:381; finds id in m_queue, memmove-removes it
0x00177E9C	func_00177E9C	EffMan::popQueue	high	src/unk/EffMan.cpp:392; removes and returns m_queue[0], -1 when empty
0x00178148	func_00178148	EffMan::findEntryByName	high	src/unk/EffMan.cpp:510; linear search of the 16 m_entries by name prefix
0x001781D0	func_001781D0	EffMan::findFreeEntry	high	src/unk/EffMan.cpp:522; first m_entries[i] with m_active == 0
0x001944D0	func_001944D0	pbookHeapCreate	high	src/unk/MnuPBook.cpp:635; allocates 0x100800 bytes from the global heap into D_0029BFB4 and sets up a 1 MB sub-heap header
0x00194548	func_00194548	pbookHeapDestroy	high	src/unk/MnuPBook.cpp:648; frees D_0029BFB4 and clears it
0x00196EA4	func_00196EA4	MnuPBook::loadEhonTextures	medium	src/unk/MnuPBook.cpp:1719; sets flag 2 and requests "ehonbg" and "ehontex01_tcc" through func_0019397C
0x0019226C	func_0019226C	S2dMan::S2dMan	high	src/unk/mnuBase.cpp:530; placement-new MnuRpk, m_active = 0, m_open = 0
0x001922A4	func_001922A4	S2dMan::~S2dMan	high	src/unk/mnuBase.cpp:539; deactivates, closes if open, ~MnuRpk, delete when flags & 1
0x00192318	func_00192318	S2dMan::open	high	src/unk/mnuBase.cpp:551; stores scene, sets up rpk, loads s2dman.rpk, m_open = 1
0x0019237C	func_0019237C	S2dMan::close	high	src/unk/mnuBase.cpp:562; if m_open: releases rpk, deactivates, m_open = 0
0x001923BC	func_001923BC	S2dMan::isOpen	high	src/unk/mnuBase.cpp:572; returns m_open
0x001923C4	func_001923C4	S2dMan::loadRpk	high	src/unk/mnuBase.cpp:588; synchronous load of "data/mnurpk/s2dman.rpk" (spins until func_0018FEBC != 0)
0x00192834	func_00192834	S2dMan::playMovie	high	src/unk/mnuBase.cpp:760; playMovieSized(path, 0x200, 0x180)
0x00192850	func_00192850	S2dMan::playMovieSized	high	src/unk/mnuBase.cpp:765; strcpy path into RxMpegPlayer buffer, then movieOpen (R33 0x0018154C)
0x001928D4	func_001928D4	S2dMan::startMovie	medium	src/unk/mnuBase.cpp:783; pauses scene (func_00132744) and calls movieStart (R33 0x00181644)
0x00192920	func_00192920	S2dMan::closeMovie	medium	src/unk/mnuBase.cpp:796; movieClose (R33 0x001816B0), resumes scene on success
0x00192F3C	func_00192F3C	MnuBase::restoreCamera	medium	src/unk/mnuBase.cpp:1020; restores m_savedFov and GamMan::popCameraSnapshot (R33 0x001C621C)
0x001BE338	func_001BE338	FileReader::open	medium	src/unk/001BE2CC.cpp:180; m_fd = rxFileOpen-like func_00243788(path, 0x8001)
0x001BE38C	func_001BE38C	FileReader::read	medium	src/unk/001BE2CC.cpp:191; returns -1 without an fd, else reads from m_fd
0x001BE414	func_001BE414	FileReader::close	medium	src/unk/001BE2CC.cpp:213; closes m_fd (func_001BE3C4) and resets it to -1
0x001BE84C	func_001BE84C	fileExists	high	src/unk/001BE2CC.cpp:389; opens path read-only, closes it, returns 1 on success
0x001BEEB4	func_001BEEB4	FntCanvas::clear	high	src/unk/001BE2CC.cpp:673; memset(m_buf, m_bgColor, m_bufSize)
0x001BEEEC	func_001BEEEC	FntCanvas::getCharWidth	medium	src/unk/001BE2CC.cpp:684; half m_cellW for half-width chars, else m_cellW
0x001BFFAC	func_001BFFAC	cmpU16	high	src/unk/001BE2CC.cpp:817; qsort-style compare of two unsigned shorts
0x001C0254	func_001C0254	FntCanvas::getGlyphWidth	medium	src/unk/001BE2CC.cpp:927; proportional width from m_metricTbl when enabled, else m_cellW
0x001C0298	func_001C0298	FntCanvas::isHalfWidth	high	src/unk/001BE2CC.cpp:937; 0x20-0x7F or 0xA0-0xDF (ASCII or half-width katakana)
0x001C02B8	func_001C02B8	FntCanvas::isSjisLead	high	src/unk/001BE2CC.cpp:945; high byte in 0x80-0x9F or 0xE0-0xEA
0x001D2B8C	func_001D2B8C	GamMan::getACHRstat	high	src/unk/001D1BEC.cpp:402; returns m_achrTbl[oid & 0x1FF]; declared returning ACHRstat* and used everywhere an ACHRstat is needed
0x001D2BA8	func_001D2BA8	GamMan::getObjStat	high	src/unk/001D1BEC.cpp:407; for oid kind 5 tries func_001D2D00 first, else m_fchrTbl[oid & 0x1FF]
0x001D2AAC	func_001D2AAC	GamMan::hasACHR	high	src/unk/001D1BEC.cpp:367; index < 0x80 and m_achrTbl[index] != 0
0x001D2ADC	func_001D2ADC	GamMan::hasFCHR	high	src/unk/001D1BEC.cpp:376; index in 1..0x27F and m_fchrTbl[index] != 0
0x001D1BEC	func_001D1BEC	GamMan::detachActor	medium	src/unk/001D1BEC.cpp:31; MagSystem::attachActor(chr, -1, 0) and clears the ACHR m_attachID
0x0017C814	func_0017C814	SctGroup::relocate	high	src/unk/WrdSrv.cpp:105; once (flag bit 0), turns m_cells offset into a pointer
0x0017DFA8	func_0017DFA8	SctLayer::clearGroupMarks	medium	src/unk/WrdSrv.cpp:775; clears bit 31 of every group flag
0x0017C0F0	func_0017C0F0	SctMap::SctMap	medium	src/unk/SctLayer.cpp:105; constructs the 4 SctLayer members (func_0017C58C) and clears flags/data
0x0017C2C0	func_0017C2C0	SctMap::release	medium	src/unk/SctLayer.cpp:154; releases 4 layers, frees m_data when owned (flag 2), clears
0x0017C3F0	func_0017C3F0	SctMap::calcSize	medium	src/unk/SctLayer.cpp:179; 0x20 header plus the size of every present layer
0x0013F444	func_0013F444	MagScene::isWindowOpen	high	src/unk/0013E2EC.cpp:220; returns m_window[no] != 0
0x00125A20	func_00125A20	MagLifeBwn::setSitMode	low	src/unk/MagLifeBwnModeSit.cpp:29; sets m_unkCD4 and marks m_unkCD8 dirty when it changes
0x00125A3C	func_00125A3C	MagLifeBwn::setTargetPos	high	src/unk/MagLifeBwnModeSit.cpp:37; copies a vec4 into m_targetPos and marks m_unkCD8 dirty when it changes
0x00144214	func_00144214	MagLifeWindowDebug::MagLifeWindowDebug	high	src/unk/MagLifeWindowDebug.cpp:103; calls the MagLifeWindow ctor func_001308BC (maglifewindow.h:101; class_hierarchy.txt:209-210) then stores _vt$18MagLifeWindowDebug; splits_manual R5 row
0x0020499C	func_0020499C	sysInitDevices	high	src/unk/002043DC.cpp:236; SndMan enable (R33 sndEnable 0x0017F164), sceDbcInit, scePad2Init, sceMcInit
0x002049D4	func_002049D4	sysTermDevices	high	src/unk/002043DC.cpp:245; sceMcEnd, scePad2End, sceDbcEnd (reverse of sysInitDevices)
0x0020483C	func_0020483C	sysTerm	medium	src/unk/002043DC.cpp:199; MagSystem::term then sysTermDevices
0x00145808	func_00145808	HfmMain::setWait	medium	src/unk/HfmMain.cpp:735; m_unk22C = n, m_unk230 = 0
0x001457F0	func_001457F0	HfmMain::tickWait	medium	src/unk/HfmMain.cpp:728; ++m_unk230 > m_unk22C
0x00145D44	func_00145D44	HfmOutWalk::setStep	medium	src/unk/HfmMain.cpp:888; m_unk04 = step and m_unk38 = 0 when the step changes
0x001469CC	func_001469CC	HfmOutWalk2::setStep	medium	src/unk/HfmMain.cpp:1097; same as HfmOutWalk::setStep
```

### 5. Proposed field names

Only fields whose use makes the meaning clear. Offsets are from the struct comments in the headers named in the evidence.

```tsv
struct	offset	current_field	proposed_field	confidence	evidence
EmyOut	0x00	m_unk00	m_id	high	src/emy/emy.h:104; EmyOut ctor func_00166A1C stores arg1 there (src/unk/EmyOut.cpp:610) and every caller passes the owner's m_id (src/unk/BdlMain.cpp:139, ClrMain.cpp:257)
EmyOut	0x04	m_unk04	m_step	medium	src/emy/emy.h:105; sub-step of the state: HfmOutWalk::setStep func_00145D44 (src/unk/HfmMain.cpp:888-893); BdsMain switches on it (src/unk/BdsMain.cpp:366,381)
EmyOut	0x08	m_unk08	m_objStat	high	src/emy/emy.h:106; ctor stores arg2 (src/unk/EmyOut.cpp:611), callers pass self->m_objStat (src/unk/BdlMain.cpp:139)
EmyOut	0x2C	m_unk2C	m_voiceHandle	medium	src/emy/emy.h:115; -1 in the ctor (src/unk/EmyOut.cpp:614); EmyOut::stopVoice func_0016947C passes +0x2C to SndMan stop func_00180EA8 and resets it to -1 (src/unk/001693A4.cpp:124-129)
EmyOut	0x30	m_unk30	m_voiceWait	medium	src/emy/emy.h:116; rand(8,0x18) in the ctor (src/unk/EmyOut.cpp:618) and in stopVoice (src/unk/001693A4.cpp:128); setter func_001694C4 (src/unk/001693A4.cpp:132)
EmyMain	0x06	m_unk06	m_variant	low	src/emy/emy.h:52; 0 in the ctor (src/emy/emy_main.cpp:797); used as a table index (src/unk/EmyOut.cpp:566) and passed to effect/sound params (src/unk/00166AD0.cpp:202,272,380)
EmyMain	0x28	m_unk28	m_thinkEnable	medium	src/emy/emy.h:62; 1 in the ctor (src/emy/emy_main.cpp:791); MrtMain::think returns early while it is 0 (src/unk/MrtMain.cpp:48); setter func_0016649C (src/unk/EmyOut.cpp:535)
EmyMain	0x48	m_unk48	m_outs	high	src/emy/emy.h:70; EmyOut* per state id, filled by each ctor (src/unk/MrtMain.cpp:16-31), deleted in the dtor loop (src/emy/emy_main.cpp:825)
EmyMain	0x1C8	m_unk1C8	m_groupNo	medium	src/emy/emy.h:84; set by EmyMain::setGroup (src/unk/EmyOut.cpp:486); passed to the group-manager call when pausing (src/unk/EmyOut.cpp:146); group loop in src/emy/emy_main.cpp:130
EmyMain	0x1D8	m_unk1D8	m_maxHp	high	src/emy/emy.h:89 (comment already says low ushort = max HP); filled from objStat attribute 0x1B (src/unk/EmyOut.cpp:143,162); isHpBelowQuarter/Half compare hp with it >>2 / >>1 (src/unk/EmyOut.cpp:419,429)
EmyMain	0x1F0	m_unk1F0	m_moveTask	high	src/emy/emy.h:94; EmyMain::pause hands it to TskEnemyMove resume/suspend func_00202FBC/func_00202F60 (src/unk/EmyOut.cpp:147,542)
EmyMain	0x1F8	m_unk1F8	m_turnTask	high	src/emy/emy.h:96; EmyMain::pause hands it to TskEnemyTurn resume/suspend func_00203A00/func_002039A4 (src/unk/EmyOut.cpp:148,543)
TskMovePointPath	0x0C	m_chrID	m_pathTop	high	src/unk/TskMsgMan.h:108; ctor stores the path pointer there (src/unk/TskMsgMan.cpp:997) and the point-pickers cast it to float* as the first (x,z) pair (src/unk/TskMsgMan.cpp:1016-1031); never used as a chr index in this class
TskMovePointPath	0x18	m_unk18	m_pointNum	high	src/unk/TskMsgMan.h:111; set in the ctor (src/unk/TskMsgMan.cpp:1000); rand() modulus and loop bound (src/unk/TskMsgMan.cpp:1026,1078,1088)
TskMovePointPath	0x1C	m_unk1C	m_pointIdx	high	src/unk/TskMsgMan.h:112; 0 in the ctor (src/unk/TskMsgMan.cpp:1003); post-incremented against m_pointNum-1 (src/unk/TskMsgMan.cpp:1079)
DisplayMessage	0x00	m_unk00	m_lines	high	src/unk/DisplayMessage.h:12; DisplayMessage::addLine func_001F6D20 stores a string at m_unk00[m_unk80] (src/unk/SeManager.cpp:28-32)
DisplayMessage	0x80	m_unk80	m_lineNum	high	src/unk/DisplayMessage.h:13; zeroed in the ctor (src/unk/SeManager.cpp:23) and clearLines; incremented by addLine (src/unk/SeManager.cpp:32)
HfmMain	0x22C	m_unk22C	m_waitLen	medium	src/unk/HfmMain.cpp:102; set by HfmMain::setWait func_00145808, compared in tickWait func_001457F0 (src/unk/HfmMain.cpp:728-733)
HfmMain	0x230	m_unk230	m_waitCnt	medium	src/unk/HfmMain.cpp:103; zeroed (src/unk/HfmMain.cpp:530) and incremented in tickWait (src/unk/HfmMain.cpp:730-731)
HfmOutWalk	0x38	m_unk38	m_stepTimer	medium	src/unk/HfmMain.cpp:110; zeroed whenever m_step changes (src/unk/HfmMain.cpp:892); the same subclass slot counts frames per step in BdsMain (src/unk/BdsMain.cpp:382,405,510)
MnuMap	0x12C	m_unk12C	m_animFrame	medium	src/unk/mnuBase.h:171; numerator of the ease 0.5-0.5*cos(pi*frame/len) (src/unk/MnuPBook.cpp:1535-1542); advanced at src/unk/MnuPBook.cpp:1032-1038
MnuMap	0x130	m_unk130	m_animLen	medium	src/unk/mnuBase.h:172; denominator of the same ease (src/unk/MnuPBook.cpp:1537); set with m_unk12C at src/unk/MnuPBook.cpp:890-891
MagLifeBwn	0xCD4	m_unkCD4	m_sitMode	low	src/mag/maglifebwn.h:77; written by func_00125A20, which raises the dirty flag on change (src/unk/MagLifeBwnModeSit.cpp:29-33); maglifebwnctrl tests ==0 / >0 (src/mag/maglifebwnctrl.cpp:284,287)
MagLifeBwn	0xCD8	m_unkCD8	m_dirty	high	src/mag/maglifebwn.h:78 (comment already says dirty flag); set on change (src/unk/MagLifeBwnModeSit.cpp:33,41), cleared at src/unk/MagLifeBwnModeSit.cpp:88
```

### 6. Caveats and findings

1. **R33 conflict on `TskMsgMan__vfunc_04` (0x001F4F5C).** `symbols/inferred_names.tsv:121` names it `update__10TskMsgMan` (medium). This report proposes `TskMsgMan::exec`, because slot 4 of every CmnITask subclass is `exec(int,int,void*)` (section 2). If the method really is `update`, TskMsgMan would need a different vtable layout from its siblings; worth one look before applying either name.
2. **Possible split boundary issue at 0x001308BC.** `config/splits.tsv:52` starts `mag/maglifetest` there with `likely` confidence, but `src/mag/maglifewindow.h:101` declares that address as the `MagLifeWindow()` constructor. A class's constructor normally lives in its own file, so `mag/maglifewindow` may run past 0x1308BC and `mag/maglifetest` start later.
3. **Unnamed slots.** EmyMain slot 7, `TskBGLoadArea`/`TskBGLoadMap` slot 7 and `X__vfunc_136` are left as they are: no body or caller proves their meaning.
4. **Four files with no started code** (`0012CCAC`, `00140030`, `00215A30`, `00216690`): the repo has no asm, so only their position is known and their paths are `low`.
5. **Effect and world directories.** No source path for the Eff and Sct/Wrd classes survives in any string, so `eff/` and `wrd/` are conventions, not evidence. The alphabetical class order inside the effect files (Eff0, Bg1, Blood, Breath1 | Breath2, CameraAnim1 | Dust2, Fire, Fog | FindItem1, Foot, Generic1, Light | EffMan | Cloud1, MuzzleFlash1, Reload1, Steam, Water) does suggest one original file per alphabetical group.
6. **Mixed files.** `001BE2CC` holds FileReader, a date helper and FntCanvas, with `GamMan__vfunc_01` at its very end (0x1C0C8C); `001A6830` holds six menu classes; `TskMsgMan` holds 17 task classes; `002039A4` mixes TskEnemyTurn helpers, GamTaskBase timers and global init/shutdown. Each is probably more than one original file.
7. **`think` (EmyMain slot 4) is medium.** The behaviour (choose next state, gated by a think flag) is clear; the original word could be `decide`, `ai` or similar.

### 7. How to apply, and next steps

1. Review `task2-symbols-vfunc.tsv` first: it is mechanical, high confidence, and renames 426 placeholders at once. Mangling follows the usual GCC 2 rules (destructors become `_$_<len><Class>`).
2. Apply `task2-symbols-func.tsv` rows marked `high`, then check `medium` rows against the bodies cited.
3. Apply field renames together with the headers they touch (`src/emy/emy.h`, `src/unk/TskMsgMan.h`, `src/unk/DisplayMessage.h`, `src/unk/HfmMain.cpp`, `src/unk/mnuBase.h`, `src/mag/maglifebwn.h`).
4. Use `task2-splits.tsv` for directory moves; keep the file-name part provisional where confidence is low.
5. Check caveats 1 and 2 before applying names near them.

---

## 3. Task 3 — Phase 3 plan: booting a NON_MATCHING build in PCSX2

Task 3 of "Encargos para Claude Duet". Written 2026-12-12 against
`notmanrivera/ruleofrose-decomp` `main` at `3005fbf` (2026-12-12 02:06 CST)
and `CryKitty/ruleofrose-decomp` at `d82465a` (2026-12-12 12:26 CST).
PCSX2 facts were checked against PCSX2's source at `cf68d51`
(2026-12-10) and the pcsx2-qt 2.6.3 man page.

Nothing here was built or run: there is no ELF, ISO or BIOS in this
environment, by design. Every statement is marked by where it comes from:

- **[repo]**: read in this repository's files (path given).
- **[fork]**: read in CryKitty's fork.
- **[splat]**: read in splat64 0.50.0's source (the version the README pins).
- **[pcsx2]**: read in PCSX2's source or man page.
- **[inferred]**: my reasoning, not checked. Each one is also an open
  question in section 8.

The fork is MIT with the same copyright line as this repo
("Rubén Rivera and the ruleofrose-decomp contributors"), so reusing its
code is legally fine; the sketches below still describe the technique in
new code rather than copying its blocks.

---

### 0. Summary

**Recommendation: do not start with the shiftable build.** Start with an
*overlay* build that leaves every original byte where it is, puts the
draft code after `.bss`, and redirects one function (then several) to it.
Prove the test harness and the PCSX2 runner on that, then attack the
shiftable build with a "shift-only" experiment (identical code, everything
moved by 128 bytes) before any draft goes in place.

Why this order:

1. The overlay keeps the address of every symbol, table and pointer the
   game has, so none of the shift risks (section 2) can bite. A crash in
   an overlay build is the draft's fault, or the harness's.
2. The shiftable build has at least nine separate ways to break before a
   single draft is compiled (section 2). Each needs its own audit; a
   shift-only build tests all of them at once without mixing in draft bugs.
3. The overlay is also the bisect tool you will need once the shiftable
   build works and something in it crashes.

Proposed build modes (all opt-in; the matching build and `build/ok` are
untouched):

| Mode | configure flag (proposed) | ninja target | What moves |
|---|---|---|---|
| matching | (none) | `build/ok` | nothing; SHA-1 checked |
| boot check | `--elf-only` (none needed) | `build/SLUS_214.48.elf` | nothing; tests the loader |
| harness overlay | `--nm-overlay ''` | `nm-overlay` | nothing in the image; harness after `.bss` |
| one draft | `--nm-overlay func_X` | `nm-overlay` | one function redirected to the overlay |
| several drafts | `--nm-overlay @list.txt` | `nm-overlay` | a set redirected; used for bisecting |
| shift-only | `--nm-shift --nm-pad text:FILE:0x80` | `nm-shift` | everything after FILE by 0x80, code identical |
| shifted drafts | `--nm-shift --nm FILE[:func]...` | `nm-shift` | drafts in place, the rest shifts |

Order of work (section 7 has the full list with exit criteria):
S1 boot the linked matching ELF with `-elf` → S2 harness-only overlay and
the scripted runner → S3 one small draft → S4 every draft that compiles, one
at a time, then bisected batches → S5 shift audit and shift-only builds →
S6 shifted drafts → S7 (optional) a patched ISO for other emulators or
hardware.

---

### 1. How the build works today (what the plan builds on)

- `tools/configure.py` **[repo]** writes `config/SLUS_214.48.yaml` from the
  ELF's section table, runs splat, post-processes `asm/`
  (`write_missing_rodata`, `align_jump_tables`, `jlabel_starts`,
  `align_auto`, `align_manual`), converts `mw/i3d`'s pieces to raw words
  (`write_asm_words`), writes `build/cpp_syms.ld` and `build.ninja`.
- Link command **[repo]**:
  `mips-linux-gnu-ld -EL -T build/SLUS_214.48.ld -T build/undefined_funcs_auto.txt -T build/undefined_syms_auto.txt -T build/cpp_syms.ld -T config/linker_extra.ld -Map ... -o $out`.
  Note there is no `$in`: the splat script names every object by path
  (`build/src/x.o(.text)`), so an extra object has to be named in the
  script or on the command line, which is what the fork does.
- splat's script **[splat]** (`segtypes/linker_entry.py`) is one output
  section `.main 0x100000 : AT(main_ROM_START) { ... }` plus `.main_bss
  (NOLOAD)`, with inputs laid out one after the other, then
  `/DISCARD/ : { *(*); }`. Only the segment start is pinned. **The script
  itself already lets code grow: a bigger object pushes everything after
  it.** The pins are elsewhere (section 2). The end of the segment is the
  symbol `main_VRAM_END` (`get_segment_vram_end`), which in the matching
  build must equal `0x00828E94`.
- Layout **[repo]** (`config/SLUS_214.48.yaml`, `notes/PROJECT_STATE.md`):
  `.text` from `0x100000`, linkonce inline methods as their own asm
  subsegments (1,449 `inline/` entries), `.vutext` at `0x291230` as a
  **`textbin`** (an opaque binary blob, 0x4180 bytes, VU microcode and 44
  `.DVP.overlay`s), `.ctors`/`.dtors`/`.eh_frame` as `data`, then `.data`,
  `.rodata`, `.gcc_except_table`, `.sbss` at `0x308000`, `.bss` from
  `0x308100` to `0x828E94` (~5.3 MB). Entry `0x100008`.
- NON_MATCHING drafts **[repo]**: 382 blocks of the form
  `// NON_MATCHING: ...` / `#ifdef NON_MATCHING` / draft / `#else` /
  `INCLUDE_ASM("asm/nonmatchings/<file>", <func>);` / `#endif`, in 73
  files; 108 of them in `mw/i3d.cpp`, 27 in `unk/TskMsgMan.cpp`, 17 in
  `game/gamman.cpp`. `tools/regalloc_triage.py` already has the regex for
  one block (`NM`, line 95), and `tools/cpp_perm.py` already splices one
  attempt in place of its `INCLUDE_ASM`.
- Every file with a draft still has an `INCLUDE_ASM`, so it is *partial*
  (`is_partial`), and **its `.data`/`.bss` stay in asm**; the C++ object
  only provides `.text` and `.rodata` **[repo]**. That matters for the
  overlay (section 4.3): a draft never owns mutable data.
- Heap **[repo]** (`src/unk/001056E8.cpp`, `heapInit`): the game's global
  heap takes as much as `malloc` will give between `_end` and
  `0x1FFEFF0 - _stack_size - 0x1000`, in 256-byte steps. So moving `_end`
  up by N bytes shrinks the heap by about N, and nothing breaks unless the
  game needs that last N (section 6).
- `main` **[repo]** (`src/unk/002043DC.cpp`) parses `argv`: `-m<N>` (or
  `-m N`) sets a value passed to `func_002046D4`, which calls
  `func_001C204C(&GamMan, N)` unless N is -1; the default is 99.
  `func_001C204C(GamMan *, int)` is also called with `m_chapter`
  (`game/gamman.cpp:3736`), so **`-m<N>` very likely boots straight into
  chapter N** [inferred]. It also sets `-l fre|ger` (language), copies
  `argv[0]` into a sound-manager name buffer with `strcpy`, and calls
  `rxSysAddExceptionHandler()`.
- The assert handler `ror_assert` (`0x215A30`) **[repo]** (`include/ror.h`)
  prints `Assertion Failed: %s(%d)   %s` and spins forever. That line in
  PCSX2's EE console log is a free, exact crash report (section 5.4).

---

### 2. What pins addresses today (the shift risks)

Each item is a way a shifted build can go wrong even with no draft in it.
Section 3.6 gives the tool that finds them.

| # | Pin | Where | Effect if code moves | Fix |
|---|---|---|---|---|
| P1 | `build/undefined_syms_auto.txt` and `undefined_funcs_auto.txt` define symbols as absolute addresses | splat output; fed from `symbols/symbol_addrs.txt` and `config/symbol_addrs_manual.txt` (`_end = 0x00828E94;`, `_stack_size`, `_ctype_` ...) | `_end` stays at the old end of `.bss`: crt0 clears too little, the heap starts inside moved `.bss` and corrupts it | Drop every pin that falls inside the image from a copy of those files; define `_end = main_VRAM_END;` |
| P2 | `build/cpp_syms.ld` | `write_cpp_syms` | Labels asm uses *inside* C++-compiled chunks are defined as their original addresses ("The build puts every byte where the game has it") | Define them relative to the chunk start, and check the chunk's bytes before the label did not change (3.4) |
| P3 | Words splat did not symbolize | `asm/data/*.s` (`.word 0x0030xxxx`), code `lui`/`addiu` pairs spimdisasm did not pair | Pointer keeps the old address | Audit (3.6); add symbols in `config/symbol_addrs_manual.txt` so splat names them; re-audit |
| P4 | `mw/i3d` asm pieces are **raw words** | `write_asm_words`, `-DINCLUDE_ASM_WORDS`; the docstring says "the object differs from one built from instructions only where the latter has relocations" | Every `jal`, `lui/addiu` in i3d's 79 % asm is a literal address: i3d calls and reads the *old* addresses | In NM modes compile i3d's pieces as instructions (no `-DINCLUDE_ASM_WORDS`); the padding the 3.2 assembler adds is harmless there (3.5) |
| P5 | `.vutext` is a `textbin` blob | yaml line 1804 | If the microcode packets contain DMA `ref`/`refe` tags or other EE addresses, they are not relocated | Audit the blob for words that look like image addresses (3.6); if any, pin `.vutext` (3.3) |
| P6 | Alignment reduced to the original packing | `ASM_ALIGN`, `chunk_align` (≤ 8), `--set-section-alignment` | An asm chunk that holds a 16/64/128-aligned DMA buffer lands misaligned after a growth that is not a multiple of its alignment | Grow in quanta of 0x80 (3.3) |
| P7 | Jump-table and rodata alignment fix-ups assume original starts | `align_jump_tables` (`.align 4` only when the file's `.rodata` starts at a multiple of 16), `align_auto` | Same as P6 for `.rodata` | Same quantum rule |
| P8 | C++ linkonce sections are discarded | `/DISCARD/ : { *(*); }`; asm copies in `asm/inline/` define the symbols | A draft that emits a **new** out-of-line inline method (not in the game) links to a discarded section: link error | Keep linkonce sections a draft emits that the game does not have (3.5) |
| P9 | `crt0`'s two uses of `_end` | the fork found 4 `%hi/%lo(_end)` in `asm/sdk/crt0.s` [fork]: BSS clear and heap base | In the overlay, the clear would zero the loaded overlay | Point the clear at `__ror_bss_end` (4.4) |
| P10 | `ASM_NOTHROW` is tied to `NON_MATCHING` | `include/ror.h` | `-DNON_MATCHING` changes matched callers too (`beql` vs `beq`), so a global `-DNON_MATCHING` changes more than the drafts | Splice drafts instead of defining `NON_MATCHING` (3.1) |
| P11 | Assert line numbers are positional | `tools/pad_asserts.py` pads with blank lines; 121 `#line` directives in `src/` | Splicing a draft (removing `#ifdef/#else/INCLUDE_ASM/#endif`) shifts every later `__LINE__` by ~4 | Line-preserving splice (3.1) |
| P12 | `.ctors`/`.dtors`, `.eh_frame`, `.gcc_except_table` are asm `data` | yaml 1945-1947, 2446 | If any pointer in them is a raw word (P3), global constructors call the old address before `main`; `.eh_frame` only matters if something throws (game is `-fno-exceptions`) | Covered by the P3 audit; check `.ctors` first, it runs at boot |

P3 and P5 cannot be sized from the repo (the asm is git-ignored, as it
should be); the audit tool has to run on Rubén's machine.

---

### 3. Part 1: the shiftable build (mode `--nm-shift`)

#### 3.1 Selecting drafts without changing anything else

Do not compile with `-DNON_MATCHING`: it also empties `ASM_NOTHROW`
(P10), and it switches on every draft in the file at once. Splice the
chosen drafts into a copy of the file, keeping every line in place (P11):

```python
# tools/nm_select.py (sketch)
"""Write build/nm/src/<file>.cpp with the chosen NON_MATCHING drafts in
place of their INCLUDE_ASM, keeping every line number (asserts!)."""
import re, sys
from pathlib import Path
import regalloc_triage           # its NM regex: (attempt body, function name)

ROOT = Path(__file__).resolve().parent.parent

def splice(name, funcs):
    """funcs: set of function names, or None for every draft in the file."""
    src = (ROOT / "src" / f"{name}.cpp").read_text()
    out, pos, chosen = [], 0, []
    for m in regalloc_triage.NM.finditer(src):
        fn = m.group(2)
        if funcs is not None and fn not in funcs:
            continue
        out.append(src[pos:m.start()])
        block = src[m.start():m.end()]
        body = m.group(1)
        # Keep the line count: the draft body, then blank lines where the
        # comment, #ifdef, #else, INCLUDE_ASM and #endif were.
        pad = block.count("\n") - body.count("\n")
        out.append(body + "\n" * pad)
        pos = m.end()
        chosen.append(fn)
    out.append(src[pos:])
    text = "".join(out)
    # A spliced function is now C++: drop ASM_NOTHROW from its own
    # declarations (same line, so no line moves).
    for fn in chosen:
        text = re.sub(rf"(\b{re.escape(fn)}\b[^;\n]*?)\s*ASM_NOTHROW\s*;", r"\1;", text)
    # __FILE__ must stay the original relative path ("game/gamman.cpp").
    text = f'#line 1 "{name}.cpp"\n' + text
    dst = ROOT / "build/nm/src" / f"{name}.cpp"
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text(text)
    return chosen
```

Notes:

- `#line 1 "x.cpp"` on the copy's first line makes the next line line 1,
  so `__LINE__` and `__FILE__` are what the original file gives.
- The copy lives in `build/nm/src/`, so `#include "x.h"` with quotes would
  search the copy's directory first. Add `-I<src/dir of the file>` ahead of
  `-I.` in the NM compile command. Check with `-H` on one file that every
  header resolves to `src/` or `include/`.
- A draft block can contain its own helper `#define M2C_FIELD` and alias
  declarations. Several drafts of one file spliced together can clash
  (two different prototypes for the same alias). That is why the census
  (3.7) compiles drafts **one at a time** first.
- A NON_MATCHING marker comment above the block is matched by the regex
  (`(?:^// NON_MATCHING[^\n]*\n)?`); the line count is still preserved
  because `pad` counts the whole block.

#### 3.2 configure.py: new mode, no change to the matching path

```python
# tools/configure.py (sketch of the additions)
ap.add_argument("--nm-shift", action="store_true",
                help="also write the shifted NON_MATCHING target (ninja nm-shift)")
ap.add_argument("--nm", action="append", default=[], metavar="FILE[:FUNC,...]",
                help="drafts to splice in --nm-shift (FILE alone = all drafts of FILE)")
ap.add_argument("--nm-pad", action="append", default=[], metavar="SEC:FILE:BYTES",
                help="shift-only test: add BYTES after FILE's chunk in SEC (text/rodata/data/bss)")

def write_nm_shift(n, objs, ld, selected, pads):
    """build/SLUS_214.48.nm.elf: drafts in place, everything after them moves."""
    nm_objs = dict()                      # matching object -> NM object
    for name, funcs in selected.items():
        nm_select.splice(name, funcs)
        o = f"build/nm/src/{name}.o"
        comp, flags = toolchain(name)
        cmd = f"ee-cc {comp} -I{Path(name).parent} {flags} -c ../build/nm/src/{name}.cpp -o ../{o}"
        n.build(o, "cc", f"build/nm/src/{name}.cpp", variables={"compile": cmd},
                implicit=cpp_dependencies(Path(f"{name}.cpp")))
        nm_objs[f"build/src/{name}.o"] = o
    for name in FILE_TOOLCHAIN:           # P4: i3d from instructions, relocatable
        o = f"build/nm/src/{name}.reloc.o"
        n.build(o, "cc", f"src/{name}.cpp", variables={"compile":
                f"ee-cc {FILE_TOOLCHAIN[name][0]} {FILE_TOOLCHAIN[name][1]} -c {name}.cpp -o ../{o}"})
        nm_objs.setdefault(f"build/src/{name}.o", o)
    script = nm_linker_script(ld, nm_objs, pads)          # 3.3
    (ROOT / "build/SLUS_214.48.nm.ld").write_text(script)
    write_nm_pins()                                       # 3.4 + P1
    elf = "build/SLUS_214.48.nm.elf"
    n.build(elf, "ld", [nm_objs.get(o, o) for o in objs],
            variables={"map": "SLUS_214.48.nm.map", "ld_script": "build/SLUS_214.48.nm.ld",
                       "pins": "-T build/nm/undefined_funcs.ld -T build/nm/undefined_syms.ld "
                               "-T build/nm/cpp_syms.ld"},
            implicit=["build/SLUS_214.48.nm.ld", "build/nm/cpp_syms.ld"])
    n.build("nm-shift", "phony", elf)
```

The `ld` rule needs the same small change the fork made: the script and
the pin files become variables (`$ld_script`, `$pins`), with today's
values as defaults so `build/ok` is byte-for-byte the same command.

#### 3.3 Linker script: grow in quanta of 0x80

The fix for P6/P7 and the general rule of the shifted build: **every
changed chunk keeps at least its original size, and grows by a multiple of
0x80**. Then every address after it is the original address plus k·0x80,
so every alignment up to 128 bytes that held in the game still holds
(qword DMA alignment, 64-byte cache lines, the 16-byte jump tables, and the
reduced `ASM_ALIGN` packing, which stays congruent).

The original size of each chunk comes from `config/splits.tsv` (next start
minus this start, per section column), so `configure.py` knows it.

```python
def nm_linker_script(ld, nm_objs, pads):
    """splat's script with NM objects swapped in and each changed chunk padded."""
    sizes = chunk_sizes()        # {(file, ".text"): bytes, ...} from load_splits()
    for old, new in nm_objs.items():
        name = old.removeprefix("build/src/").removesuffix(".o")
        for sec in (".text", ".rodata"):
            tag = f"__nm_{re.sub(r'[^A-Za-z0-9_]', '_', name)}_{sec[1:]}"
            orig = sizes.get((name, sec))
            if orig is None:
                continue
            # splat writes e.g. "build/src/game/gamman.o(.text);" (wildcard: ".text*")
            pat = re.compile(rf"^(\s*){re.escape(old)}\({re.escape(sec)}\*?\);$", re.M)
            ld = pat.sub(lambda m: (
                f"{m.group(1)}{tag}_start = .;\n"
                f"{m.group(1)}{new}({sec}*);\n"
                f"{m.group(1)}. = {tag}_start + 0x{orig:X}"
                f" + ALIGN(MAX(. - ({tag}_start + 0x{orig:X}), 0), 0x80);"), ld)
        ld = ld.replace(old + "(", new + "(")      # any other section of that object
    for sec, name, nbytes in pads:                 # shift-only experiments
        obj = asm_or_cpp_object(name, sec)         # e.g. build/asm/data/game/gamman.data.o
        ld = re.sub(rf"^(\s*{re.escape(obj)}\(\.{sec}\*?\);)$",
                    rf"\1\n    . += 0x{int(nbytes, 0):X};", ld, flags=re.M)
    # P8: out-of-line inline methods a draft emits that the game does not have.
    keep = new_linkonce_sections(nm_objs.values())  # 3.5
    tail = "".join(f"        {o}({s});\n" for o, s in keep)
    ld = ld.replace("/DISCARD/", f".nm_linkonce : {{\n{tail}    }}\n    /DISCARD/", 1) if keep else ld
    return ld
```

`ALIGN(exp, align)` and `MAX` are standard GNU ld expressions; `.` may be
assigned inside an output section as long as it only moves forward, which
the `MAX(..., 0)` guarantees.

`.nm_linkonce` after `.main_bss` would get its own `PT_LOAD` after the bss
and push `_end` (see P1 below, `_end = main_VRAM_END` would then be wrong).
Better: emit the kept linkonce sections at the end of the `.text` part of
`.main`, just before the first `.vutext`/`.data` input, also padded to a
0x80 quantum. Where exactly depends on the generated script; the first run
should print the 20 lines around that boundary.

If the P5 audit finds EE addresses inside `.vutext`, pin it: put
`. = MAX(., 0x00291230 + DELTA_TEXT);` ... no: simpler and safer, **keep
`.text` growth to zero before `.vutext`** in that case by moving all draft
code of the shifted build into the overlay (section 4) and only letting
`.rodata` and later sections move. Decide after the audit.

#### 3.4 Pins: `_end`, auto symbols, `cpp_syms.ld`

```python
IMAGE = (0x00100000, 0x00828E94)

def write_nm_pins():
    """Copies of splat's auto symbol files without pins inside the image,
    plus _end at the real end, plus cpp_syms relative to their chunk."""
    out = ROOT / "build/nm"; out.mkdir(parents=True, exist_ok=True)
    pinned = []
    for f in ("undefined_funcs_auto.txt", "undefined_syms_auto.txt"):
        keep = []
        for line in (ROOT / "build" / f).read_text().splitlines():
            m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
            if m and IMAGE[0] <= int(m.group(2), 16) <= IMAGE[1]:
                pinned.append((m.group(1), int(m.group(2), 16), f))
                continue          # defined by an object, or fixed below
            keep.append(line)
        (out / f.replace("_auto.txt", ".ld")).write_text("\n".join(keep) + "\n")
    names = {p[0] for p in pinned}
    extra = ["_end = main_VRAM_END;"]
    # Anything else pinned inside the image that no object defines is a P3-type
    # problem: list it and stop, unless it is a known linker symbol.
    unknown = sorted(names - {"_end"})
    if unknown:
        sys.exit("nm: absolute symbols inside the image with no object defining them: "
                 + ", ".join(unknown[:20]) + (" ..." if len(unknown) > 20 else ""))
    (out / "undefined_syms.ld").write_text((out / "undefined_syms.ld").read_text() + "\n".join(extra) + "\n")
```

The "stop on unknown pins" rule is deliberate: a pinned label inside the
image is either a symbol inside a blob (P5) or a mid-symbol reference, and
silently keeping its old address is exactly the bug class we are hunting.

Two linker assertions belong in the **matching** script too, as a guard
that the symbols mean what we think (GNU ld `ASSERT`, not the C macro):

```ld
/* config/linker_extra.ld (matching build): */
ASSERT(main_VRAM_END == 0x00828E94, "main_VRAM_END is not the original _end");
ASSERT(_end == main_VRAM_END, "_end and main_VRAM_END disagree");
```

If the first one fails in the matching build, the name of splat's end
symbol is different from what `[splat]` suggests and the NM `_end` line
must change.

**`cpp_syms.ld` (P2).** Instead of `D_X = 0xADDR;`, write
`D_X = __nm_<file>_<sec>_start + (ADDR - chunk_start);`. This is only right
if the draft did not change the bytes of that chunk before the label, so
check it after compiling:

```python
def check_chunk_prefix(name, sec, label_off, matching_o, nm_o):
    """The NM object's section must equal the matching one up to the label."""
    a = section_bytes(matching_o, sec)[:label_off]   # pyelftools; ignore relocated words
    b = section_bytes(nm_o, sec)[:label_off]
    if a != b:
        sys.exit(f"{name}: draft changes {sec} before a label asm uses at +0x{label_off:X}; "
                 "build this file without its drafts, or decompile the asm user")
```

GCC 2.96 places string literals and constants in `.rodata` in source order
of first use [inferred], so a draft that adds or drops a literal *before*
another function's label shifts the label; the check turns that into a
clear error instead of a wrong string pointer at run time.

#### 3.5 `mw/i3d` and linkonce sections

- **i3d (P4).** In NM modes compile `src/mw/i3d.cpp` with its own toolchain
  and *without* `-DINCLUDE_ASM_WORDS`, so its asm pieces are instructions
  with relocations. The configure docstring says the 3.2 assembler then
  pads EE short loops with nops (12.5 KB measured 2026-12-01). For a
  non-matching build that only costs size, and those nops are the EE
  short-loop erratum workaround, so behaviour should not change
  [inferred]. Two things to check in the first build: the `jlabel` →
  `glabel` fix (`jlabel_starts`) still applies, and every function in i3d
  stays 8-aligned (ee-gcc 3.2 `-O2` aligns them).
- **Linkonce (P8).** After compiling the NM objects, list their
  `.gnu.linkonce.*` sections with pyelftools and keep only those whose
  mangled name has no `inline/<name>` or `vtbl/<name>` subsegment in the
  yaml (`subsegment_name()` gives the mapping). Kept ones go into the
  output as in 3.3. Everything else stays discarded, as today, so the
  game's own copy is used.

```python
def new_linkonce_sections(nm_objs):
    have = {l.split(", ")[2].split("]")[0] for l in CONFIG.read_text().splitlines()
            if "inline/" in l or "vtbl/" in l}
    keep = []
    for o in nm_objs:
        with open(ROOT / o, "rb") as f:
            for s in ELFFile(f).iter_sections():
                if s.name.startswith(".gnu.linkonce."):
                    sub = subsegment_name(type("S", (), {"name": s.name})())
                    if sub not in have:
                        keep.append((o, s.name))
    return keep
```

- **libgcc helpers.** A draft can call a helper the game never linked
  (`__udivdi3`, `__fixunssfsi`...). Those show up as undefined symbols at
  link time. Link them from the toolchain's own `libgcc.a` into the NM
  ELF only, at the end of `.text` (quantum rule), and list them in the
  build log [inferred: the image has `sdk/libgcc/*`, so most helpers
  already exist under their names].

#### 3.6 The shift audit (P3, P5, P12): `tools/shift_audit.py`

Runs after a normal `configure.py`, reads only `asm/`, `build/` and the
map; writes nothing to the repo; prints counts and, with `--list`, every
hit. It is the gate for S5.

```python
#!/usr/bin/env python3
"""List what would keep its old address in a shifted build."""
import re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
LO, HI = 0x00100000, 0x00828E94

WORD = re.compile(r"^\s*(?:/\*.*?\*/\s*)?\.word\s+(0x[0-9A-Fa-f]+)\b", re.M)
LUI  = re.compile(r"\blui\s+\$\w+,\s*(0x[0-9A-Fa-f]+)\b")        # literal, not %hi(sym)

def scan_data(path):
    hits = []
    for m in WORD.finditer(path.read_text(errors="replace")):
        v = int(m.group(1), 16)
        if LO <= v < HI and v % 4 == 0:   # word-aligned image address: likely pointer
            hits.append(v)
    return hits

def scan_code(path):
    hits = []
    for m in LUI.finditer(path.read_text(errors="replace")):
        v = int(m.group(1), 16) << 16
        if LO <= v < HI + 0x10000:
            hits.append(v)
    return hits

def scan_blob(path, step=4):
    """.vutext: 32-bit words that equal an image address; DMA tag ADDR fields."""
    b = path.read_bytes(); out = []
    for i in range(0, len(b) - 3, step):
        v = int.from_bytes(b[i:i+4], "little")
        if LO <= v < HI and v % 16 == 0:
            out.append((i, v))
    return out

def main():
    data = {p: scan_data(p) for p in ROOT.glob("asm/data/**/*.s")}
    code = {p: scan_code(p) for p in ROOT.glob("asm/**/*.s") if "/data/" not in str(p)}
    blob = scan_blob(next(ROOT.glob("asm/**/vutext*.bin")))   # check splat's textbin path
    pins = [l for f in ("undefined_funcs_auto.txt", "undefined_syms_auto.txt")
            for l in (ROOT / "build" / f).read_text().splitlines()
            if re.search(r"=\s*0x00[1-8][0-9A-Fa-f]{5}\s*;", l)]
    print(f"data words that look like pointers: {sum(map(len, data.values()))} in "
          f"{sum(1 for v in data.values() if v)} files")
    print(f"literal lui of an image address:   {sum(map(len, code.values()))}")
    print(f".vutext words that are 16-aligned image addresses: {len(blob)}")
    print(f"auto-file pins inside the image:   {len(pins)}")
    print("ctors/dtors raw words:", [hex(v) for p, v in data.items() for v in v
                                     if p.name.startswith(("ctors", "dtors"))])
    ...
```

How to read the result:

- **Data words**: false positives are possible (a float or a colour that
  happens to fall in `0x00100000..0x00828E94`: floats there are tiny
  denormal-range values, so they are rare). Each real one gets a name in
  `config/symbol_addrs_manual.txt` (with a reason, as `CLAUDE.md`
  requires) so spimdisasm emits the symbol instead of the number; then
  re-split and re-audit. The matching SHA-1 cannot change from that.
- **Literal `lui`**: either an address split oddly (`lui` + `ori`, or a
  base register reused for several fields) or a constant. Each needs a
  look in Ghidra.
- **`.vutext`**: 16-aligned words equal to an image address are candidate
  DMA `ref` addresses. If there are any, see 3.3's last paragraph.
- **Auto pins**: should be only `_end` (handled). Anything else stops the
  NM build (3.4).

A dynamic test complements the static one (S5): the shift-only build.

#### 3.7 Draft census: which drafts even compile

Before any of this, know what you have:

```sh
# tools/nm_census.py (sketch): for every NM block, splice it alone, compile
# with the file's toolchain, link nothing; record ok / compile error /
# warnings, the function's size vs the original (from the map), and whether
# its object adds new linkonce sections or undefined helpers.
tools/dock python3 tools/nm_census.py > build/nm/census.tsv
```

Columns: `file  function  status  orig_size  draft_size  new_linkonce  new_undefined  note`.
The census also says how big the shifted build will grow, and which files
need the `cpp_syms` prefix check. It touches nothing in `src/`.

---

### 4. Part 2: single-function testing with the `ld --wrap` overlay

#### 4.1 What the fork does [fork]

`tools/configure.py` `write_overlay()` (lines 472-562):

1. Copies `asm/sdk/crt0.s` to `build/crt0.<target>.s` and changes only the
   **first** `%hi(_end)`/`%lo(_end)` pair (the BSS clear) to
   `__ror_bss_end`; it checks there are exactly four `_end` references,
   in the order hi, lo, hi, lo, and stops otherwise. The second pair (heap
   base, `SetupHeap(_end, ...)`) keeps `_end`.
2. Compiles each overlay source (e.g. `src/mnu/skipsplash.cpp`) with the
   game's compiler. The source puts its code in its own section with
   `__attribute__((section(".ror_<name>.text")))`, defines
   `__wrap_<hooked symbol>` and calls `__real_<hooked symbol>` to reach the
   original.
3. Writes a copy of the splat script with the overlay crt0 object swapped
   in, and inserts, just before `/DISCARD/`:
   `__ror_bss_end = 0x00828E94;` then for each overlay
   `.ror_X.text MAX(ALIGN(16), ALIGN(__ror_bss_end, 16)) : { *(.ror_X.text) }`
   and `.ror_X.data ALIGN(16) : { ... }`, then `__ror_X_end = ALIGN(16);`.
   Constants GCC put in plain `.rodata` are pulled in by naming the
   object (`obj(.rodata .rodata.*)`), because otherwise the catch-all
   discard eats them.
4. Links with `--wrap=<symbol>` for every hook, `--defsym=_end=__ror_X_end`
   (so the heap starts after the overlay) and the overlay objects on the
   command line, into `build/SLUS_214.48.<target>.elf`.
5. Where a hooked function is called from inside its own object, `--wrap`
   does nothing (GNU ld only rewrites *undefined* references). For
   `smooth-steps` the fork recompiles that caller (`mag/maglifepcmove`)
   with a define so the call goes through the wrapper. That is the
   technique's main limit, and the fork already ran into it.

#### 4.2 What changes for testing drafts

The fork's overlays *add* behaviour around an original function. For
drafts we want to *replace* one function by its draft, and be sure the
draft actually ran. Three additions:

1. The draft's object is the spliced file (3.1) compiled whole, then
   rewritten with `objcopy` so only the draft becomes the wrapper and
   everything else in it is inert.
2. A coverage counter proves the draft was called.
3. A trampoline closes `--wrap`'s same-object gap.

#### 4.3 Building the draft object

```sh
# for draft func_X of file game/gamman
python3 tools/nm_select.py game/gamman func_X               # build/nm/src/game/gamman.cpp
cd src && ee-cc ee-gcc2.96 -Igame $CFLAGS -c ../build/nm/src/game/gamman.cpp \
     -o ../build/nm/one/func_X.o && cd ..
mips-linux-gnu-strip build/nm/one/func_X.o -N dummy-symbol-name   # as the cc rule does
python3 tools/fix_hi16.py build/nm/one/func_X.o
mips-linux-gnu-objcopy \
    --redefine-sym func_X=__nm_func_X \
    --weaken \
    --rename-section .text=.ror_nm.text \
    --rename-section .rodata=.ror_nm.rodata \
    build/nm/one/func_X.o build/nm/one/func_X.nm.o
```

Why this works:

- `--weaken` makes every global this copy defines (the file's matched
  functions, its `INCLUDE_ASM` pieces, its `INCLUDE_RODATA` labels) weak.
  The base objects define the same names strongly, so every reference,
  including the draft's own calls to its neighbours, binds to the
  **game's** copy. The overlay's duplicates become dead bytes.
- Static (file-local) helpers are local symbols, so the draft calls the
  overlay's copy of them, which is the same matched or asm code. Fine for
  behaviour; their addresses differ, which matters only if code compares
  function pointers to them [inferred, rare].
- The file is partial (it has a draft), so its `.data`/`.bss` are asm in
  the base and the C++ only refers to them as `extern D_...` (1, "Every
  file with a draft"). The draft therefore writes the game's real
  variables, never an overlay copy. A function-local `static` in a draft
  would be the exception: the census (3.7) should flag any draft object
  with a non-empty `.data`/`.bss`.
- `__nm_func_X` is weak too but unique, so it resolves.
- New linkonce sections (P8) and libgcc helpers: same handling as 3.5,
  placed in `.ror_nm.text`.

Rather than `--rename-section`, the draft could carry
`__attribute__((section(...)))` like the fork's sources, but that means
editing `src/`; renaming at the object level keeps the draft text exactly
as committed.

#### 4.4 Linking: wrap, coverage counter, trampoline

Generated wrapper (one per redirected function), compiled with the game's
compiler and linked into the overlay:

```cpp
// build/nm/one/wrap_func_X.cpp (generated)
extern "C" int  __nm_func_X();                 // the draft, any signature:
                                               // we only jump to it
extern "C" unsigned ror_nm_calls[];            // in the harness (5.2)
extern "C" __attribute__((section(".ror_nm.text"))) void __wrap_func_X();
```

The wrapper must not disturb arguments or the return value, so write it
as asm rather than C++ (a C++ wrapper would need the exact prototype and
would add a frame):

```asm
# build/nm/one/wrap_func_X.s (generated)
    .set noreorder
    .section .ror_nm.text, "ax"
    .globl __wrap_func_X
__wrap_func_X:
    lui   $at, %hi(ror_nm_calls + 4*IDX)
    lw    $t9, %lo(ror_nm_calls + 4*IDX)($at)    # $t9 and $at are caller-saved scratch
    addiu $t9, $t9, 1
    j     __nm_func_X                             # tail jump: $ra still points at the caller
    sw    $t9, %lo(ror_nm_calls + 4*IDX)($at)     # delay slot
```

`$t9` is a caller-saved temporary, and at function entry nothing live is
in it under the EE ABI the game uses [inferred: EABI with o32-style
temporaries; `$t9` is free at entry because no call to the function uses
it as an argument register; check that no asm caller passes anything in
`$t9`/`$at`, which would be non-standard].

Linker script additions (copy of the splat script, as the fork does, but
with symbols instead of the hard-coded end):

```ld
    /* inserted before /DISCARD/ */
    __ror_bss_end = main_VRAM_END;
    ASSERT(__ror_bss_end == 0x00828E94, "overlay build moved the base image");
    .ror_nm.text MAX(ALIGN(0x80), ALIGN(__ror_bss_end, 0x80)) :
        { *(.ror_nm.text) *(.ror_nm.text.*) }
    .ror_nm.data ALIGN(0x80) :
        { *(.ror_nm.rodata) *(.ror_nm.data) *(.ror_nm.bss) }
    __ror_nm_end = ALIGN(0x80);
    ASSERT(__ror_nm_end <= __ror_bss_end + 0x40000, "overlay over its 256 KB reservation");
    __ror_heap_start = __ror_bss_end + 0x40000;
```

and the link line:

```
mips-linux-gnu-ld -EL -T build/SLUS_214.48.nmo.ld -T build/nm/undefined_funcs.ld
   -T build/nm/undefined_syms.ld -T build/cpp_syms.ld -T config/linker_extra.ld
   --wrap=func_X  build/nm/one/func_X.nm.o build/nm/one/wrap_func_X.o build/nm/harness.o
   -Map build/SLUS_214.48.nmo.map -o build/SLUS_214.48.nmo.elf
```

with `_end = __ror_heap_start;` written into `build/nm/undefined_syms.ld`
(the copy without the absolute `_end`, 3.4), instead of the fork's
`--defsym=_end=...`. The fork's way works because `--defsym` comes after
the `-T` files on its command line and the later assignment wins
[inferred from GNU ld's in-order processing]; removing the pin is less
fragile.

**Fixed reservation.** `_end` (the heap start) is set to `__ror_bss_end +
0x40000` whatever the overlay's real size. Then the baseline run (harness
only) and every draft run have the **same heap base**, so heap pointers in
RAM dumps are comparable (5.5). 256 KB is far more than one function;
`ASSERT` catches the day it is not.

**crt0.** Same change as the fork: the BSS clear stops at
`__ror_bss_end`, the heap starts at `_end`. Generate
`build/crt0.nm.s` from `asm/sdk/crt0.s` with the fork's hi/lo/hi/lo check.
When `sdk/crt0` is decompiled one day, this becomes two symbols in C.

**Trampoline (closes the `--wrap` gap).** `--wrap` misses: calls from the
function's own object (same asm file, or an `INCLUDE_ASM` neighbour in the
same partial C++ file), recursion, and any pointer to the function that
is a raw word (P3). vtable entries live in `asm/data/vtbl/*` objects, so
they are undefined references there and *are* wrapped [inferred from the
yaml's `vtbl/` subsegments]. To catch everything, overwrite the
function's first two instructions in the linked ELF with
`j __wrap_func_X; nop`:

```python
# tools/nm_trampoline.py (sketch)
import struct, sys
from elftools.elf.elffile import ELFFile

def patch(elf_path, func, target_sym):
    data = bytearray(open(elf_path, "rb").read())
    with open(elf_path, "rb") as f:
        elf = ELFFile(f)
        syms = {s.name: s["st_value"] for s in elf.get_section_by_name(".symtab").iter_symbols()}
        addr, target = syms[func], syms[target_sym]
        assert (addr >> 28) == (target >> 28), "j cannot reach: different 256 MB region"
        nxt = min(v for v in syms.values() if v > addr)
        assert nxt - addr >= 8, f"{func} is shorter than the trampoline"
        for seg in elf.iter_segments():
            if seg["p_type"] == "PT_LOAD" and seg["p_vaddr"] <= addr < seg["p_vaddr"] + seg["p_filesz"]:
                off = seg["p_offset"] + addr - seg["p_vaddr"]
                break
    j = 0x08000000 | ((target >> 2) & 0x03FFFFFF)
    struct.pack_into("<II", data, off, j, 0)      # j target ; nop
    open(elf_path, "wb").write(data)
    print(f"{func} @0x{addr:08X} -> {target_sym} @0x{target:08X}")
```

The wrapper then tail-jumps to the draft, and the draft's own recursive
calls already go to `__nm_func_X` (objcopy renamed every reference in its
object). Nothing jumps back into the patched original, except code that
branches into the middle of it (shared tails); `tools/wrap_audit.py`
below lists those too.

With the trampoline, `--wrap` is redundant for correctness. Keep it
anyway: it is the fork's tested path, and the difference between "wrap
only" and "wrap + trampoline" runs tells you whether same-object callers
matter for that function.

**Audit what `--wrap` would miss** (useful even without the trampoline):

```python
# tools/wrap_audit.py (sketch): references to FUNC that --wrap will not redirect
def audit(func, objs):
    for o in objs:
        with open(o, "rb") as f:
            elf = ELFFile(f); st = elf.get_section_by_name(".symtab")
            idx = [i for i, s in enumerate(st.iter_symbols()) if s.name == func]
            if not idx: continue
            defined_here = st.get_symbol(idx[0])["st_shndx"] != "SHN_UNDEF"
            if not defined_here: continue           # undefined ref: --wrap handles it
            for rel in elf.iter_sections():
                if rel["sh_type"] != "SHT_REL": continue
                for r in rel.iter_relocations():
                    if r["r_info_sym"] in idx:
                        kind = {4: "jal/j", 5: "hi16", 6: "lo16", 2: "word"}.get(r["r_info_type"], r["r_info_type"])
                        print(f"{o}: {rel.name}+0x{r['r_offset']:X} {kind} -> {func} (same object: not wrapped)")
```

#### 4.4b Verification of the overlay ELF itself

Before booting, check mechanically that the base image is the game:

```python
# tools/nm_imagecheck.py (sketch)
# objcopy -O binary of the overlay ELF, cut to [0x100000, 0x828E94) of loadable bytes,
# vs build/SLUS_214.48.rom: allowed differences are
#   - the 8 bytes at each trampolined function,
#   - the two crt0 words of the BSS-clear %hi/%lo,
#   - R_MIPS_26 / HI16 / LO16 / 32 sites that --wrap retargeted (from the map / relocs).
# Anything else is a build bug: stop.
```

#### 4.5 Several drafts at once and bisecting

`--nm-overlay @list.txt` does the same for N functions (one object per
file, all chosen drafts of that file spliced; one wrapper and counter
index per function). With the census list of every draft that compiles:

```python
# tools/nm_bisect.py (sketch)
def bisect(funcs, run):                    # run(list) -> "pass" | "fail"
    if run(funcs) == "pass":
        return []
    if len(funcs) == 1:
        return funcs
    a, b = funcs[:len(funcs)//2], funcs[len(funcs)//2:]
    bad = bisect(a, run) + bisect(b, run)
    return bad or funcs                    # only fails together: report the pair set
```

Each `run` is one configure-with-list + ninja + scripted boot (section 5).
Exclude functions whose coverage counter stays at 0 in the all-drafts run:
they were not exercised by that test route, so "pass" says nothing about
them. Report them separately as "not covered by route R".

---

### 5. Part 3: packaging and booting

#### 5.1 Boot the ELF directly (recommended for all testing)

PCSX2 can boot a loose ELF with the original disc image mounted
**[pcsx2]**:

```
pcsx2-qt -batch -fastboot -logfile build/nm/run/emulog.txt \
         -elf /abs/path/run/SLUS_214.48 -gameargs "-m3" -- /path/to/RuleOfRose.iso
```

What the source shows:

- `-elf` "Overrides the boot ELF with the specified filename"; the
  trailing path is the disc (`VMManager.cpp` sets the disc source from
  the filename and keeps `s_elf_override`), so `cdrom0:` reads (IOPRP300.IMG,
  `DATA\...`) come from the real ISO.
- With an ELF override, fast boot is forced, and the game's `argv[0]` is
  `host:<file name of the ELF>` (`R5900.cpp` line 675); `host:` is rooted
  at the ELF's directory (`Hle_SetHostRoot`).
- `-gameargs "<string>"` passes launch arguments after the ELF name
  (`eeloadHook2`), so `main` sees `argv[1] = "-m3"`.
- The serial still comes from the disc (SLUS-21448), so the GameDB
  entry's fixes apply; the CRC is the **ELF's** (`cdvdGetElfCRC`), so
  patches and cheats made for the retail CRC do not apply. That is what
  we want, but it also means the baseline run must use the same ELF-boot
  path (not the plain ISO boot) so both runs get the same settings.

Two consequences for the files we produce:

- Name the ELF `SLUS_214.48` (no extension is fine) in its own
  directory: `main` does `strcpy` of `argv[0]` into a buffer of unknown
  size in the sound manager (`unk/002043DC.cpp:155`). The retail
  `argv[0]` is about 21 characters (`cdrom0:\SLUS_214.48;1`); keep ours
  shorter (`host:SLUS_214.48` is 16) [inferred: buffer size unknown].
- Keep the ELF unstripped for PCSX2's debugger (`-debugger` "Open debugger
  and break on entry point"); the overlay functions then show with names
  [inferred: that the 2.x debugger imports ELF symbols].

#### 5.2 Is the linked ELF loadable? `tools/elf_check.py`

The matching build only ever checked the `objcopy -O binary` image, never
the ELF's headers. The loader needs the headers. Check, against the
retail ELF (read locally from `disc/SLUS_214.48`, never committed):

| Field | Expect | Why |
|---|---|---|
| `e_entry` | `0x100008` (`_start`) for matching and overlay; `_start`'s address in shifted builds | crt0 is the first object, so it should not move |
| `PT_LOAD` count and order | one for `.main` (+ `.main_bss` as `p_memsz > p_filesz`), one more for the overlay | PS2 loaders copy every `PT_LOAD` |
| `p_vaddr` of the first | `0x100000` | load address |
| `p_paddr` | equal to `p_vaddr` | splat writes `AT(main_ROM_START)` with `__romPos = 0`, so `ld` sets the LMA (`p_paddr`) to 0. PCSX2's loader probably uses `p_vaddr`, but nothing guarantees it [inferred]. In NM scripts, drop the `AT(...)` (a boot ELF has no ROM) |
| `p_filesz` / `p_memsz` | match section sizes; `p_memsz` end = `__ror_bss_end` (or shifted end) | crt0 clears `.bss`; the loader zero-fills `p_memsz - p_filesz` too |
| `p_offset % p_align == p_vaddr % p_align` | true | standard ELF rule |
| `e_flags`, `e_machine` | MIPS, compare with retail | some loaders check |
| no sections `.reginfo`, `.MIPS.abiflags`, `.pdr` loaded | `/DISCARD/` should eat them | a stray `PT_LOAD`/`PT_MIPS_*` header confuses old loaders |

```sh
mips-linux-gnu-readelf -lhW disc/SLUS_214.48           > build/nm/retail.hdr
mips-linux-gnu-readelf -lhW build/SLUS_214.48.nmo.elf  > build/nm/nmo.hdr
python3 tools/elf_check.py disc/SLUS_214.48 build/SLUS_214.48.nmo.elf
```

S1 (section 7) boots the *matching* linked ELF this way first: identical
image, new headers. If that boots, headers are fine; if not, it is the
headers and nothing else.

#### 5.3 Rebuilding a disc image (only for hardware or other emulators)

Not needed for PCSX2. If wanted later:

- Work on a **copy** of Rubén's own ISO, outside the repo. Never commit
  or upload it.
- Safest: patch the file in place. Find `SLUS_214.48`'s directory record
  (ISO 9660: primary volume descriptor at sector 16, root directory
  record at its offset 156, walk the directory), read its extent (LBA)
  and data length, check how many sectors are free before the next
  file's extent, write the new ELF there, and update the data length in
  both byte orders (both-endian 32-bit field at offset 10 of the
  record). Strip the ELF (`.symtab`, `.strtab`) first to save space; the
  retail ELF has no symbol table.
- If the new ELF does not fit: do not rebuild the whole ISO with
  generic tools without knowing how the game finds its files.
  `sysnowloading.cpp` opens `cdrom0:\DATA\CMNTEX\LOADING.BIN` by name,
  and the RX file layer gets `rxSysSetBootFileName("cdrom0:")`, so lookups
  look name-based [repo], but if any archive is read by LBA (a table of
  sectors) a rebuilt image moves files and breaks it [inferred]. Options:
  move only the ELF to the end of the image (new extent, update the
  record) or keep the ELF small.
- `SYSTEM.CNF` (`BOOT2 = cdrom0:\SLUS_214.48;1`) does not change if the name
  stays.
- The disc also has a UDF bridge [inferred: usual for PS2 DVDs]. The PS2
  and PCSX2 read ISO 9660, so a stale UDF size is harmless for them, but
  a tool that mounts via UDF will see the old size. Updating UDF means
  rewriting the File Entry's information length *and* its descriptor tag
  CRC and checksum.

```python
# tools/iso_patch.py (sketch; reads/writes only the copy given)
SECTOR = 2048
def find_record(iso, path=("SLUS_214.48;1",)):
    pvd = read(iso, 16 * SECTOR, SECTOR); assert pvd[1:6] == b"CD001"
    rec = pvd[156:156 + 34]
    lba, size = le32(rec, 2), le32(rec, 10)
    for name in path:
        for off, r in iter_records(iso, lba, size):
            if r.name.upper() == name.upper():
                return off, r.lba, r.size
    raise SystemExit("not found")

def patch(iso, elf):
    off, lba, size = find_record(iso)
    room = next_extent_after(iso, lba) - lba          # sectors until the next file
    new = open(elf, "rb").read()
    if (len(new) + SECTOR - 1) // SECTOR > room:
        raise SystemExit(f"ELF needs {len(new)} bytes, room for {room * SECTOR}")
    write(iso, lba * SECTOR, new + b"\0" * (-len(new) % SECTOR))
    write(iso, off + 10, struct.pack("<I", len(new)) + struct.pack(">I", len(new)))
```

#### 5.4 The test harness overlay (in-game side)

A small overlay source linked into every NM ELF (never into the matching
build), in the fork's style: its own section, `__wrap_` hooks.

```cpp
// src/test/nm_harness.cpp (proposed; built only by --nm-* modes)
#include "ror.h"
#define H __attribute__((section(".ror_nm.text")))

// Read by the runner through PINE at the address the map gives.
struct RorTestState {
    unsigned magic;          // 'RNMH' once main reached the loop
    unsigned frame;          // incremented once per main-loop iteration
    unsigned phase;          // 0 boot, 1 chapter started, 2 checkpoint reached
    unsigned chapter;        // GamMan::m_chapter when last seen
    unsigned nfuncs;         // number of redirected functions
};
extern "C" __attribute__((section(".ror_nm.data"))) RorTestState ror_test_state = { 0 };
extern "C" __attribute__((section(".ror_nm.data"))) unsigned ror_nm_calls[512] = { 0 };

// The main loop calls update__9MagSystem(&D_006E9840) once per iteration
// (unk/002043DC.cpp, func_00204864). Wrap it to count frames.
extern "C" void __real_update__9MagSystem(MagSystem *);
extern "C" H void __wrap_update__9MagSystem(MagSystem *s)
{
    ror_test_state.magic = 0x524E4D48;
    ror_test_state.frame++;
    __real_update__9MagSystem(s);
}
```

Notes:

- `update__9MagSystem` is called from `func_00204864`, which lives in
  `unk/002043DC`, a different object from `mag/magsystem`, so `--wrap`
  works for that call without a trampoline [inferred from the file split:
  check with `wrap_audit.py`].
- The checkpoint is best defined by game state the runner reads, not by
  the harness: e.g. "N frames after `GamMan::m_chapter` changed and the
  player object exists". Start with "frame ≥ F" and refine.
- **Input.** PINE has no pad commands **[pcsx2]** (opcodes 0x0-0xF: read,
  write, version, save/load state, title, ID, UUID, game version,
  status). Two ways to drive the game:
  1. `-gameargs "-m<N>"` to start in chapter N, then let it idle
     (cutscene or standing still). Cheapest; try first.
  2. A scripted pad: wrap the function that reads the pad
     (`bed/bedpad`, `0x101CCC`-`0x102488` reads the pad socket per
     `notes/PROJECT_STATE.md`; the fork hooks `MagLifePC__vfunc_16` for
     Jennifer's pad handling) and feed a table of `{frame, buttons}`.
     Deterministic and host-independent. Which function to wrap is an
     open question.
  PCSX2's input recordings would also work in principle, but they are
  driven from the GUI and replay by frame from power-on; a draft that
  changes timing can desync them [inferred].
- **Crash signals the harness gets for free:** the assert line
  (`Assertion Failed: file(line) expr`) in the EE console log, and
  whatever `rxSysAddExceptionHandler` prints on a CPU exception [inferred:
  the RX library's handler likely prints registers; check what it does
  with a deliberate bad pointer in a harness-only test].

#### 5.5 The runner: `tools/pcsx2_run.py`

Runs on the host (Linux, macOS or Windows), not in the docker image.
Inputs: the ELF, the ISO path (`ROR_ISO`, like other tools), the PCSX2
binary, the BIOS directory (Rubén's own dump; the runner never downloads
anything), a route (`chapter=3 frames=3600`), and a time-out.

Settings: a throw-away portable PCSX2 config per run (start `pcsx2-qt`
with `-portable` from a directory holding a generated `PCSX2.ini`),
with these keys **[pcsx2]** (`Pcsx2Config.cpp`, `VMManager.cpp`):

```ini
[EmuCore]
EnablePINE = true
PINESlot = 28011          ; use 28011 + worker index when running in parallel
EnableFastBoot = true
EnableCheats = false
EnablePatches = true      ; same value for baseline and draft runs
EnableGameFixes = true

[Logging]
EnableFileLogging = true
EnableEEConsole = true    ; the game's printf, ror_assert's message
EnableIOPConsole = true
EnableTimestamps = true
```

(The BIOS search directory key must also be set; copy it from Rubén's
normal config rather than guessing its name.)

PINE transport **[pcsx2]**: on Linux a Unix socket
`$XDG_RUNTIME_DIR/pcsx2.sock` (or `/tmp/pcsx2.sock`), with `.<slot>`
appended when the slot is not 28011; on Windows TCP `127.0.0.1:<slot>`.
Framing: request = `u32 total_size` then commands (`u8 opcode` + args,
little-endian); reply = `u32 total_size`, `u8 result` (0 OK, 0xFF fail),
then data. Several commands can go in one packet; replies are capped at
450,000 bytes.

```python
# tools/pcsx2_run.py (sketch)
import os, socket, struct, subprocess, sys, time, zipfile, glob, re
from elftools.elf.elffile import ELFFile

READ32, SAVESTATE, STATUS = 0x02, 0x09, 0x0F

class Pine:
    def __init__(self, slot=28011):
        if os.name == "nt":
            self.s = socket.create_connection(("127.0.0.1", slot))
        else:
            base = os.environ.get("XDG_RUNTIME_DIR", "/tmp")
            path = f"{base}/pcsx2.sock" + ("" if slot == 28011 else f".{slot}")
            self.s = socket.socket(socket.AF_UNIX); self.s.connect(path)
    def _call(self, body):
        self.s.sendall(struct.pack("<I", len(body) + 4) + body)
        n, = struct.unpack("<I", self._recv(4)); rest = self._recv(n - 4)
        if rest[0] != 0: raise IOError("PINE command failed")
        return rest[1:]
    def _recv(self, n):
        b = b""
        while len(b) < n:
            c = self.s.recv(n - len(b))
            if not c: raise IOError("PINE closed")
            b += c
        return b
    def read32(self, addr):  return struct.unpack("<I", self._call(struct.pack("<BI", READ32, addr)))[0]
    def read_block(self, addr, n):           # batched 32-bit reads
        out = b""
        for a in range(addr, addr + n, 4 * 4096):
            k = min(4096, (addr + n - a) // 4)
            body = b"".join(struct.pack("<BI", READ32, a + 4 * i) for i in range(k))
            out += self._call(body)
        return out
    def status(self):        return struct.unpack("<I", self._call(bytes([STATUS])))[0]  # 0 run, 1 pause, 2 off
    def save_state(self, slot): self._call(bytes([SAVESTATE, slot]))

def symbols(elf):
    with open(elf, "rb") as f:
        return {s.name: s["st_value"] for s in ELFFile(f).get_section_by_name(".symtab").iter_symbols()}

def run(pcsx2, cfgdir, elf, iso, gameargs, frames, timeout, stall=10):
    sym = symbols(elf); st = sym["ror_test_state"]; calls = sym["ror_nm_calls"]
    log = os.path.join(cfgdir, "emulog.txt")
    p = subprocess.Popen([pcsx2, "-portable", "-batch", "-nogui", "-fastboot", "-logfile", log,
                          "-elf", elf, "-gameargs", gameargs, "--", iso], cwd=cfgdir)
    t0 = time.time(); pine = None; last = (0, time.time())
    try:
        while True:
            if time.time() - t0 > timeout:            return verdict("timeout", log)
            if p.poll() is not None:                   return verdict("emulator exited", log)
            m = re.search(r"Assertion Failed: (\S+)\((\d+)\)\s+(.*)", tail(log))
            if m:                                      return verdict(f"assert {m[1]}:{m[2]} {m[3]}", log)
            try:
                pine = pine or Pine()
                if pine.read32(st) != 0x524E4D48:      # harness not running yet
                    time.sleep(0.5); continue
                frame = pine.read32(st + 4)
            except OSError:
                time.sleep(0.5); continue
            if frame != last[0]:
                last = (frame, time.time())
            elif time.time() - last[1] > stall:        return verdict(f"stalled at frame {frame}", log)
            if frame >= frames:
                pine.save_state(9)
                state = wait_for_new_file(os.path.join(cfgdir, "sstates", "*.09.p2s"), t0)
                cov = struct.unpack(f"<{n_funcs(sym)}I", pine.read_block(calls, 4 * n_funcs(sym)))
                return verdict("checkpoint", log, state=state, coverage=cov)
            time.sleep(0.25)
    finally:
        p.kill()
```

The save-state call is asynchronous (PINE queues it on the CPU thread
**[pcsx2]**), hence `wait_for_new_file`. The `.p2s` file is a zip with
`eeMemory.bin` (32 MB of EE RAM) and `Screenshot.png` **[pcsx2]**
(`SaveState.cpp`): both the memory and the picture come from one call,
taken at the same instant.

#### 5.6 Comparing against the original: `tools/nm_compare.py`

Baseline = the **harness-only overlay ELF** (same reservation, same heap
base, same PCSX2 settings, same route), not the retail ISO boot. Then
the only difference between baseline and test is the drafts.

1. **Noise mask first.** Run the baseline twice (or three times) on the
   same route and diff the two `eeMemory.bin`. Every byte that differs
   between two baseline runs is noise (timers, RNG, audio and DMA
   buffers, GS packets). Store the mask in `build/nm/noise-<route>.bin`.
   If the two baselines differ in more than, say, a few percent of
   `.data`/`.bss`, the route is not deterministic enough for byte
   comparison: fall back to observables (3).
2. **RAM diff outside the mask.** Report differing ranges, mapped to
   symbols with the map file (`D_0078...` → `GamMan` + offset via
   `symbols/*.tsv` and the headers' offset comments). Limit to
   `[0x295F00, 0x828E94)` (data, rodata, bss) plus the heap.
3. **Observables.** A small TSV, kept in the repo because it is our own
   data, not the game's: `symbol  offset  type  name` (e.g.
   `D_007812C0  0x21F50  i32  chapter`, player position, HP, the scene
   id). Compared with a tolerance per type (floats). This is what still
   works in shifted builds, where addresses differ: resolve the symbol
   through each build's own map.
4. **Screenshot.** Perceptual difference between the two `Screenshot.png`
   with a threshold; a human looks at both when it fails. Same GS
   renderer and resolution for every run.
5. **Coverage.** Every redirected function's counter must be > 0, or the
   verdict is "not exercised", never "pass".

Outputs (`build/nm/runs/<id>/`, git-ignored): `verdict.json`, log
excerpt, diff report, the two screenshots. **RAM dumps, savestates and
screenshots are game data: never commit or upload them.** Only the
verdict table (function, route, pass/fail/not exercised) can go in
`notes/`.

#### 5.7 Hot-patching savestates (optional, later)

A savestate taken with the *retail* or matching ELF contains the old code
in `eeMemory.bin`, so loading it under a draft ELF tests nothing: the
loaded RAM replaces our code. Never use retail states for draft tests.

An advanced option that would allow it: load a baseline state, then
write the draft and its trampoline into RAM with PINE `MsgWrite32`. That
needs free RAM that the heap does not own (the overlay region after
`.bss` *is* heap in a retail state), e.g. `0x00080000`-`0x000FFFFF`, the
area below the game's load address that game patches traditionally use
[inferred], and it needs PCSX2's recompiler to notice writes made through
PINE [inferred, unknown]. Both are open questions; only worth it if
reaching deep checkpoints by playing is too slow.

---

### 6. Risks, ranked by how likely they are to bite

| Rank | Risk | Mode | Likelihood | Detect | Mitigate |
|---|---|---|---|---|---|
| 1 | Unsymbolized pointers (P3), i3d raw words (P4), `.vutext` addresses (P5) | shift | high | `shift_audit.py`; shift-only builds (S5) | symbols in `symbol_addrs_manual.txt`; i3d from instructions; keep `.text` growth out of the way of `.vutext` |
| 2 | Drafts do not compile alone (helper defines, alias prototypes, `ASM_NOTHROW`, missing headers) | all | high (382 drafts written for scoring, not for linking) | census (3.7) | fix declarations as part of the readability debt; skip in bisect lists |
| 3 | "Pass" without the draft running (`--wrap` misses same-object callers; route never reaches the function) | overlay | high | coverage counters; `wrap_audit.py` | trampoline; more routes |
| 4 | Draft wrong in ways that do not show at the checkpoint | all | high | observables, longer routes | treat "pass" as evidence, never as matched; the byte match stays the only "done" |
| 5 | Route not deterministic (two baseline runs differ) | all | medium | noise mask size | observables instead of bytes; scripted pad instead of free play |
| 6 | Loader rejects the linked ELF (`p_paddr = 0`, extra headers) | all | medium | S1, `elf_check.py` | drop `AT()` in NM scripts; `/DISCARD/` stray sections |
| 7 | `cpp_syms` labels move (P2) | shift | medium | prefix check (3.4) | build that file without drafts |
| 8 | New linkonce/libgcc symbols at link (P8) | all | medium | link errors (loud) | 3.5 |
| 9 | Heap too small after `_end` moves | overlay, shift | low (heap takes all RAM above `_end`, 256 KB out of ~24 MB) | `heapInit`'s size vs baseline; out-of-memory asserts | smaller reservation |
| 10 | `argv[0]` overflow from a long ELF path | all | low | crash at boot with a long path only | name the ELF `SLUS_214.48` |
| 11 | Memory-card saves holding raw pointers | shift | low/unknown | load an old save in a shifted build | test early in S5 |
| 12 | PCSX2 behaviour changes between versions | all | low | pin the PCSX2 version in the runner's output | record `MsgVersion` in every verdict |

---

### 7. Step-by-step order, with exit criteria

Each step only starts when the previous one's criterion holds.

**S0. Prerequisites (Rubén's machine).** PCSX2 2.6.x installed; his own
BIOS dump configured; his ISO path in `ROR_ISO`; the matching build green
(`tools/dock ninja` → `build/ok`). Python on the host with pyelftools
(already in `tools/.venv`).

**S1. Boot the matching linked ELF.** Copy `build/SLUS_214.48.elf` to
`build/nm/run/SLUS_214.48` and boot it with `-elf ... -- ISO`. Run
`elf_check.py` against the retail ELF first.
*Exit:* reaches the title screen exactly as the ISO boot does. If not,
the problem is ELF headers or PCSX2's ELF path, nothing else.

**S2. Harness-only overlay + runner.** Implement `--nm-overlay ''`
(crt0 copy, script insertion, `_end` handling, harness, reservation),
`nm_imagecheck.py`, `elf_check.py`, `pcsx2_run.py`. Boot; the runner sees
the magic, counts frames, saves a state at frame F, extracts
`eeMemory.bin` and `Screenshot.png`. Run it three times on route
`-m<N>` and build the noise mask.
*Exit:* three runs, same verdict, noise mask small enough (decide the
threshold after seeing it); `-m<N>` either confirmed as a chapter
selector or ruled out.

**S3. One small draft.** Pick a draft that the census says compiles, is
short, differs in 2-3 instructions (e.g. one of the many
`// NON_MATCHING: 2/11 differ, 2 edits` blocks), and lives in code that
runs every frame on the route. Build with `--nm-overlay func_X`, with and
without the trampoline.
*Exit:* counter > 0, verdict "pass" against the baseline. Then a
deliberately broken copy of the same draft (e.g. return 0 early) must
give "fail": this proves the pipeline can see a bad draft.

**S4. All compiling drafts.** Census → list → one run per draft (overnight
batch), then one all-at-once run and bisect if it fails. Record
"pass / fail / not exercised" per function and route in
`notes/NM_RUNTIME.md` (verdicts only).
*Exit:* a table. Failing drafts are leads for the matchers: the draft is
wrong, not just non-matching.

**S5. Shift audit, then shift-only builds.** Run `shift_audit.py`; fix
symbol gaps until data/code/auto-pin counts are zero or explained. Then
`--nm-shift --nm-pad` with **no drafts**:
1. 0x80 bytes right after `sdk/crt0`'s text (everything moves);
2. after the last `.text` file (only `.vutext` and later move);
3. in `.rodata` only; 4. in `.data` only; 5. in `.bss` only;
6. 0x1000 instead of 0x80 (catches code that assumes small offsets);
7. an odd amount (0x84), expected to break alignment-sensitive code:
   tells you the quantum rule is needed.
Each must give the same verdict as the baseline on the routes from S2
(compare observables: addresses differ). When one fails, bisect the pad
position over file boundaries: the pin is between the last good and
first bad position.
*Exit:* 1-6 pass on all routes.

**S6. Shifted drafts.** `--nm-shift --nm FILE:func` for drafts that passed
in S4, one file at a time, then all.
*Exit:* same verdicts as S4. A difference between S4 and S6 for one
draft means a shift bug in that draft's file (P2, P7), not a draft bug.

**S7. Optional: ISO for hardware/other emulators.** `iso_patch.py` on a
copy; boot that copy in PCSX2 normally; then hardware if wanted.

What is most likely to break first: S1 headers (cheap to fix), S2 crt0
and `_end` handling, S5 item 1 (the full shift) because of P3/P4.

---

### 8. Open questions only testing can answer

1. Does PCSX2 load an ELF whose `PT_LOAD` has `p_paddr = 0` (splat's
   `AT(main_ROM_START)`), or must NM scripts drop `AT()`?
2. Is `main_VRAM_END` exactly `0x00828E94` in the matching link (the
   linker `ASSERT` in 3.4 answers it in one build)?
3. What else does `build/undefined_syms_auto.txt` pin inside the image,
   besides `_end`? (Count and names, from one configure run.)
4. How many unsymbolized pointer words and literal `lui`s does
   `shift_audit.py` find, and how many are real?
5. Does `.vutext` contain EE addresses (DMA `ref` tags)?
6. Does `mw/i3d` built from instructions with the 3.2 assembler (no
   words) still behave the same (S5 shift-only with i3d swapped, then the
   same without shift)?
7. Is `-m<N>` a chapter selector, and which N values are valid? What does
   the default 99 mean (title screen?)?
8. Does `-gameargs` reach `main`'s `argv` when booting with `-elf` and a
   disc, in the PCSX2 version Rubén uses?
9. How big is the `argv[0]` buffer `main` copies into
   (`getSndName(&D_007B2580)`)? Safe with `host:SLUS_214.48`?
10. What does `rxSysAddExceptionHandler` print on an exception, and does
    it reach PCSX2's EE console log? (Test with a harness that writes
    through a null pointer on frame 600.)
11. Is the game deterministic frame-for-frame on an idle route under the
    same settings? How large is the noise mask?
12. Which function reads the pad each frame (for a scripted-input
    harness): something in `bed/bedpad` (`0x101CCC`-`0x102488`) or the
    `MagLifePC__vfunc_16` handler the fork hooks?
13. Does `--wrap=update__9MagSystem` catch the main-loop call (different
    object), as `wrap_audit.py` should predict?
14. Do any drafts need libgcc helpers the game does not have, or define
    function-local statics (`.data`/`.bss` in a draft object)?
15. Does the 256 KB reservation after `.bss` cost the game anything (heap
    size printed or measured in `heapInit` baseline vs overlay)?
16. Do memory-card saves made with retail load correctly in a shifted
    build (do saves store raw pointers)?
17. Does PCSX2's EE recompiler see code written through PINE (only for
    the savestate hot-patch idea, 5.7)?
18. Is `0x00080000`-`0x000FFFFF` really unused at run time by this game
    (diff that range across a long session's savestates)?
19. Are `.ctors` entries symbolized? (Global constructors run before
    `main`; a raw word there crashes the shift-only build at boot.)
20. Do the fork's overlays and ours collide if both are ever wanted in
    one ELF (section names, the crt0 copy, the `_end` definition)? Worth
    one shared helper in `configure.py` instead of two code paths.

---

### 9. Files this plan would add or touch

All new tools are opt-in; the matching path keeps its exact command.

| File | New/changed | Purpose |
|---|---|---|
| `tools/configure.py` | changed | `--nm-overlay`, `--nm-shift`, `--nm`, `--nm-pad`; `ld` rule takes `$ld_script` and `$pins` with today's values as defaults |
| `config/linker_extra.ld` | changed | `ASSERT(main_VRAM_END == 0x00828E94 ...)`, `ASSERT(_end == main_VRAM_END ...)` |
| `tools/nm_select.py` | new | line-preserving draft splice, `ASM_NOTHROW` per function |
| `tools/nm_census.py` | new | which drafts compile, sizes, new linkonce/helpers |
| `tools/shift_audit.py` | new | P1/P3/P5/P12 report |
| `tools/wrap_audit.py` | new | references `--wrap` will miss |
| `tools/nm_trampoline.py` | new | `j __wrap_F; nop` patch |
| `tools/nm_imagecheck.py` | new | overlay ELF's base image == game except listed sites |
| `tools/elf_check.py` | new | loader-relevant header checks |
| `tools/pcsx2_run.py` | new | PINE runner with time-outs, assert and stall detection |
| `tools/nm_compare.py` | new | noise mask, RAM diff, observables, screenshot diff |
| `tools/nm_bisect.py` | new | bisect failing sets |
| `tools/iso_patch.py` | new, optional | in-place ELF replacement on an ISO copy |
| `src/test/nm_harness.cpp` | new | frame counter, coverage array, checkpoint state |
| `config/nm_observables.tsv` | new | our list of state to compare |
| `notes/NM_RUNTIME.md` | new | per-function runtime verdicts (no game data) |
| `tests/test_tools.py` | changed | cases for `nm_select` (line count kept, `ASM_NOTHROW` stripped only for the chosen function), `shift_audit` (synthetic asm), `nm_trampoline` (synthetic ELF), PINE framing (fake socket) |

`CLAUDE.md` asks that every checker change comes with a case in
`tests/test_tools.py`; the cases above need no game data, so they can
run in CI.

---

## 4. Task 4 — PC port plan (PS2 layer replacement)

Task 4 of "Encargos para Claude Duet". Repository `notmanrivera/ruleofrose-decomp`, branch `main` at `3005fbff` (2026-12-12 02:06 -0600). Everything below was measured on that commit, read-only. No game data is quoted or included.

**Reading guide.** Section 1 is the summary. Section 2 is the dependency inventory (Cover item 1) with the PC replacement for each (item 2). Section 3 is the host build (item 3), section 4 mixed mode (item 4), section 5 Vita (item 5). Section 6 is the roadmap: milestones, effort and blocking files. Section 7 re-checks the risks from the earlier review, and section 8 covers licensing. The appendix says how every number was produced.

---

### 1. Summary

1. **The port is closer to linking than the project's own checks suggest.**
   - With modern g++ at `-m32`, 124 of 129 source files compile to objects. Clang manages 123.
   - The earlier "13 of 128 fail" figure is stale.
   - Two of the five g++ failures are assembler errors (`sync.l; ei` and `.set noat`) that `tools/host_check.py` cannot see, because it only runs `-fsyntax-only`.
   - With six small fixes, all 129 files compile.
2. **The boot path to the main loop is already C under `-DNON_MATCHING`.** That path is `main` → `func_002046D4` → `func_00204864`, the frame loop.
   - In that path, only two GamMan functions are still asm-only: `func_001C1B48` (load the global script) and `func_001C204C` (load the chapter script).
   - One binding fix is also needed: `update__9MagSystem`.
   - A first window is therefore a link-and-stub job, not a decompilation job.
3. **Target ILP32 (32-bit) first.**
   - At `-m64`, 113 of 129 files fail.
   - The causes are 917 pointer-to-`int` cast sites in 62 files, plus 43 `STATIC_ASSERT` layout checks in 14 headers.
   - The game's script VM also stores host pointers in 32-bit registers.
   - x86 32-bit on Linux/Windows and the Vita (ARMv7, 32-bit) all share that model.
   - 64-bit is a later clean-up, not a first step.
4. **Load the data from the user's own ELF instead of decompiling it.**
   - The C++ references 3,244 distinct `D_XXXXXXXX` data symbols.
   - 1,002 of them are still unresolved at link time.
   - Map the game's EE RAM image at its original addresses, which lie in 0x00100000–0x02000000. Copy `.data` and `.rodata` from the user's own `SLUS_214.48`, and turn the `D_` symbols into absolute linker symbols. Pointers inside the data then stay valid without a relocation pass, except code pointers, which need a translation table.
5. **The VU0 problem is almost all inside i3d.**
   - Game code has one VU0 function (`game/gamman` `func_001CFCA8`) plus the `vftoi15` pair in `unk/001056E8`.
   - i3d has 121 hand-written functions (99 VU0, 8 MMI, 13 FPU-accumulator, 1 system). 27 of them already have a portable C body.
   - The SDK's and rx's hand-written code (257 functions) disappears, because those libraries are replaced wholesale on PC.
6. **Rendering is the critical path.** Use two renderers:
   - a low-level one for bring-up: a GS packet backend, with VU1 emulation only if needed
   - a native i3d renderer for the long term and for the Vita
   - The low-level one doubles as the correctness oracle for the native one.
7. **Effort**, for one experienced developer working full-time with AI agents. A part-time hobby pace is roughly ×2.5.

   | Milestone | Effort | Cumulative |
   |---|---|---|
   | First window | 4–8 weeks | 4–8 weeks |
   | First rendered frame | +4–10 weeks | 8–18 weeks |
   | Title screen | +6–14 weeks | 14–32 weeks |
   | Playable area | +20–45 weeks | 34–77 weeks (about 8–18 months) |

   Mixed mode (section 4) moves the title screen and playable area earlier, by trading decomp work for recompiled asm.

---

### 2. PS2 dependency inventory and PC replacements

#### 2.1 Scope and method

- **Files scanned:**
  - `src/`: 129 `.cpp` and 83 `.h` (no `.c`)
  - `include/`: `target.h`, `include_asm.h`, `ror.h`, and the 14 `include/sdk/*.h` headers
- **What is not in the repo:** there are no `rx/` or `sdk/` sources.
  - The rx sound and file driver (25 objects, 0x237D00–0x24B490) is reached only through its API.
  - The SDK (180 objects from 0x24B490) is reached through `include/sdk`.
  - On PC both are replaced, not ported.
- **Counts:** "hits" counts textual matches, including declarations. "Files" counts files with at least one hit. Every grep pattern is listed in appendix A.

#### 2.2 Inventory table

| # | Dependency | Hits / files | Where it concentrates | PC replacement |
|---|---|---|---|---|
| 1 | **VU0 macro code and hand-written EE code** | 1 game VU0 function; 2 `vftoi15` sites in `unk/001056E8`; i3d has 121 hand-written functions (99 vu0 / 6,178 instructions, 8 mmi, 13 fpacc, 1 system); `sceVu0*` 118 hits / 16 files | i3d; `unk/00106658` (24), `utl/utlbtl` (21), `unk/TskMsgMan` (18) for `sceVu0*` | A C `libvu0` (about 12 functions are used: Add/Sub/Scale vector, Inner/Outer product, Normalize, ApplyMatrix, Unit/RotX/Y/Z matrix). `#else` C bodies for the 94 i3d hand-written functions that lack one. 4-wide float SIMD (SSE / NEON) is optional |
| 2 | **128-bit `u_long128`** | 325 / 33 | `mw/i3d` 149, `unk/TskMsgMan` 30, `game/gamstat` 20, `game/gamtrg` 12, `mag/maglifebwnctrl` 12 | Already a 16-byte aligned struct under `TARGET_PC`. Fix the int-to-u_long128 assignments with `memset` or `= {}`, at 3 sites today (§3.1) |
| 3 | **`TARGET_PS2` / `TARGET_PC` guards** | 52 / 26 (44 are `#ifdef TARGET_PS2`) | `mw/i3d` 11, `mag/maglife*` | The convention works. Extend it to the two ungated asm macros (§3.1) |
| 4 | **Inline `asm(...)`** | 863 / 98 (836 are `asm("label")` symbol aliases, not code) | `unk/TskMsgMan` 166, `system/sysnowloading` 82, `unk/001B64C4` 63 | Aliases compile on x86/ARM. The 90 GCC2-mangled ones (29 files) break linking (row 20). Real instructions: 3 ungated sites (§3.1) |
| 5 | **`PS2_REG` register pins** | 1,148 / 59 | `mw/i3d` 591 | Already empty on PC. Nothing to do |
| 6 | **GS / GIF packets** | 410 / 12 | `mw/i3d` 235, `mw/i3ditem.h` 47, `mag/magsystem` 31, `system/sysnowloading` 17, `game/gamman` 9, `unk/002043DC` 9; the GS A+D writer `func_0021B550` has 120 call sites in 18 files | Phase 1: a GS packet backend (GIF tag parser, A+D register state, sprite/triangle/strip primitives, texture upload with CLUT and PSM conversion) on OpenGL 3.3 or Vulkan. Phase 2: a native i3d renderer (§6, M2 and M4) |
| 7 | **DMA / VIF** | 28 / 7 | `mag/magsystem` 6, `mw/i3d` 4, `snd/rxmpeg` 3, `system/sysnowloading` 2 | `sceDmaSend` on the GIF channel becomes "submit this packet chain to the renderer". `sceDmaSync` and `sceDmaReset` become no-ops. VIF1 chains go to the VU1 path (row 21) |
| 8 | **Hardware registers and scratchpad** | 9 real sites | DMA enable `0x1000F520/0x1000F590` and IPU `0x1000B400` in `snd/rxmpeg`; GS CSR `0x12000000` in `libgraph.h`; timer `T0_MODE/T0_COUNT` in `system/sysnowloading(.h)` and the main loop; scratchpad `0x70000000` in `mw/i3d` and `system/sysnowloading` | Macros over host variables. The timer becomes a host clock. Scratchpad becomes a 16 KiB static buffer (as long as no code relies on its fixed address being 0x70000000) |
| 9 | **IOP / SIF / boot** | 4 / 3 | `LoadExecPS2` and `sceDbc*` in `unk/002043DC` and `unk/002039A4`; `func_00241B20("IOPRP300.IMG")` in `main` | Stubs. `LoadExecPS2` (reboot or exit) becomes `exit()` |
| 10 | **rx sound** (`rxSnd*`) | 65 / 5 | `snd/sndman` 28, `snd/rxmpeg` 26, `game/gamsnd` 8, `mw/i3d` 2, `game/gamman` 1; plus 65 unnamed `func_` calls into the rx range from 6 files | **An rx-level HLE**: reimplement the rx API on SDL3 audio with a PS-ADPCM decoder (48 kHz streams), an XVAB bank and SE voice mixer, pitch/volume/pan, and a simple reverb. Never decompile the IOP driver (RXSNDDRV): the game only talks to it through this API |
| 11 | **rx system, thread, file and GS** | 70 / 8 | `snd/sndman` 26, `unk/001BE2CC` 20 (FileReader), `unk/002043DC` 8, `snd/rxmpeg` 6, `mag/magsystem` 5, `spr/sprtexture` 3 | `rxFile*` (open/read/seek/sync and the `Str*` streaming calls) map onto host files over an extracted disc directory. `rxGsVSync` and `rxThVSync` become the frame-pacing call. `rxThAddBgFunc` becomes a background job list run once per frame. `rxSysInit/Term/AddExceptionHandler/SetBootFileName` become stubs |
| 12 | **Memory card** (`sceMc*`) | 88 / 5 | `mcd/mcdman` 33 (plus 23 in its header), `include/sdk/libmc.h` 29 | A host save directory with one folder per PS2 save directory and byte-identical file contents. Implement the async model (`sceMcSync`, 19 sites) as "complete immediately". Optional import/export of PCSX2 `.ps2` cards |
| 13 | **Pad / vibration** | 21 / 5 | `bed/bedpad` 8 | SDL3 gamepad plus keyboard mapping into the `scePad2` button and analog layout; `sceVibSetActParam` becomes SDL rumble |
| 14 | **CD/DVD and file I/O** | 27 / 7 | `task/naga_chunk` 10 (dev path), `mag/magsystem` 4, `system/sysnowloading` 4, `unk/002039A4` 3; literals `cdrom0:` ×3, `host0:` ×1 | Path translation (`cdrom0:\X;1` becomes `<disc>/X`, with case folded and `;1` dropped) onto a directory the user extracts from their own disc. A first-run tool extracts the ISO. No data ships with the port |
| 15 | **Threads, semaphores, interrupts, vsync** | 40 / 9 | `mag/magsystem` 11 (vsync handler with `iSignalSema` and `ExitHandler`), `system/sysnowloading` 10, `snd/rxmpeg` 4, `game/gamman` 3 | One host thread with a cooperative model. The vsync "interrupt" becomes a callback the frame pacer calls. Semaphores become counters. `FlushCache`, `DIntr` and `EIntr` become no-ops. Movie decode and audio can use real threads behind the rx API |
| 16 | **MPEG / IPU movies** | 16 / 2 | `snd/rxmpeg` 14 | Replace the `sceMpeg` and IPU backend inside `snd/rxmpeg` with FFmpeg (libavcodec MPEG-2, linked dynamically to keep LGPL obligations simple). Demux the PSS container and decode its ADPCM audio track ourselves. Avoid libmpeg2 (GPL) |
| 17 | **RTC** | 1 / 1 | `mnu/mnusvld` (save timestamp) | Host local time |
| 18 | **i3d** (the 3D middleware, built with ee-gcc 3.2) | 1,009 references in 44 game files (types and `func_0021xxxx`–`func_0023xxxx` calls, declarations included); types 3,065 hits / 45 files | `unk/Eff0` 117, `mag/magscenefocus` 95, `unk/EffLight2` 74, `mag/magscenerender` 72, `unk/EffWater1` 72, `unk/mnuBase` 70, `unk/EffBreath2Prim` 66, `mag/maglifewindow` 41, `dog/dogmodel` 40 | i3d is itself C in this repo (`mw/i3d.cpp`, 248 asm functions left, 85 KB of 129 KB). Keep its scene graph, model, motion and collision code (portable C). Replace its packet and VU1 back end with a renderer (row 6, row 21) |
| 19 | **Sequence (event script) VM** | interpreter `func_00214C24` in `unk/0020ED9C` is C; VM setup `func_00213F48` has a NON_MATCHING C body | `unk/0020ED9C` (5 asm functions, 3.2 KB left) | Keep it: scripts are little-endian MIPS executed by the game's own C interpreter. It needs ILP32: it does `(int *)(long)pcInt` and keeps host buffer pointers in VM registers. The 512-entry native table (`D_002D90F8`) needs the code-pointer translation (§3.4) |
| 20 | **GCC2 C++ ABI residue** | GCC2-mangled `asm("…")` labels 90 / 29; `_vt$` / `m_vtbl` / `m_vtable` / `m_vptr` 547 / 65; `STATIC_ASSERT` 114 / 39 | Labels: `unk/TskMsgMan` 21, `unk/MagLifeBwnModeSit` 11. vtables: `unk/DwfMain` 49, `mag/maglifepcbtl` 42 | See §3.3: a generated alias table for labels, and hand-built vtables kept as they are |
| 21 | **VU1 microcode** (`.vutext`) | 29 MPG blocks / 16 KiB; 44 overlays; referenced through `D_002912B0`/`D_002947FF` and the upload `func_0021F0D8` | i3d only | Phase 1: none (2D bring-up), or a VU1 interpreter. Phase 2: shaders that do what the microprograms do (transform, skinning, 3 lights, vertex colour, fog) |
| 22 | **Raw field offsets** (`M2C_FIELD`, `(char *)p + 0x…`) | 1,351 / 44 | `unk/TskMsgMan` 594, `unk/WrdSrv` 201, `mnu/mnusvld` 187, `system/sysnowloading` 92, `game/gamtrg` 68 | Correct under ILP32 with the same packing. A 64-bit hazard only. Readability work for later |
| 23 | **Data still in asm** (`D_XXXXXXXX`) | 8,704 / 132; 3,244 distinct symbols | `unk/TskMsgMan` 634, `msg/msgman` 553, `unk/0020ED9C` 459, `unk/001A6830` 422 | Load from the user's ELF (§3.4) |
| 24 | **Debug and assert** | `ror_assert` 207, `scePrintf` 10 | the `mag/` files | `stderr` logging. Make asserts non-fatal in release builds |

#### 2.3 What is not a dependency

These look PS2-specific but are already portable on the host:

- `PS2_REG`, the `INCLUDE_ASM` and `INCLUDE_RODATA` macros (they become `extern int ror_include_asm_unused`)
- `debug/naga_debug`'s `nop` loops
- `mcd/mcdman`'s empty `__asm__("" ::: "memory")` barriers
- the `asm("nop")` lines in `unk/0020ED9C`

The ignusloki Mac port (private, used with permission and noted in the repo) already confirmed that `bed/bedpfh` and the `dog/dogactor` pose code run on arm64. The `TARGET_PC` branch in `dog/dogactor.cpp:3378` is its fix.

---

### 3. From `host_check.py` to a linkable executable

#### 3.1 Step 1: make every file compile, at assembly level too

`host_check.py` runs each file with `-fsyntax-only` and compares the error count with `config/host_check.tsv`. That misses errors that only appear when the assembler runs. A full `-c` compile on `main` gives:

| File | Problem | Fix |
|---|---|---|
| `include/sdk/eekernel.h:20` | `ExitHandler()` expands to `sync.l; ei` with no guard. Used in `mag/magsystem.cpp:79` (`vsyncHandler`) | `#ifdef TARGET_PS2 … #else #define ExitHandler() ((void)0)` |
| `src/unk/0020ED9C.cpp:77` | `RESET_AT_STATE` expands to `.set noat/.set noreorder` with no guard. Used at lines 482, 655 and 772 | Guard it. The PC branch becomes a dummy `extern` declaration |
| `src/mag/maglifepc.cpp:585` | top-level `__asm__(".section .rodata\n .align 3 …")`; x86 gas reads `.align 3` as bytes and rejects it | Wrap it in `#ifdef TARGET_PS2` |
| `src/bed/bedsubmode.cpp:46` | `m_stack[i] = 0;` assigns an int to `u_long128` | `memset` |
| `src/bed/bedmemory.cpp:407` | `ASSERT(m_buffer > 0)` compares a pointer with 0 | `!= 0` |
| `src/mag/maglifepc.cpp:117, :1735` | `*(u_long128 *)&… = 0` | `memset` |
| `src/unk/EventTestTask.cpp:871` | `__builtin_next_arg` (clang only) | Use `va_list` under `TARGET_PC` |

With these fixes (tested in a scratch copy, not in the repo), all 129 files compile with g++ `-m32 -O0`.

**Recommendation:** change host_check, or add a `host_build.py` beside it, so that it runs `-c` and the assembler. Then this class of error is caught in CI.

#### 3.2 Step 2: the link surface

Linking the 129 objects as one 32-bit program leaves **1,693 undefined symbols**:

| Group | Count | How it gets resolved |
|---|---|---|
| Data still in asm: `.rodata` 547, `.data` 332, `.bss` 118, other 5 | 1,002 | ELF data loader (§3.4) |
| Game functions still asm-only | 156 + 34 other | Generated logging stubs first, then decomp or recomp (§4) |
| Unknown or Itanium-only names (ctors and dtors of asm-only classes, MagSystem statics, `_ZTV10MagLifePos`) | 60 | Stubs and statics defined in a `pc/` file |
| Binding: GCC2-mangled asm labels that point at functions defined in C++ | 57 | Alias table (§3.3) |
| Binding: the same function declared `extern "C"` in one place and C++ in another (mostly i3d `func_0021xxxx`, `I3rRoot__CheckIdString`) | 99 | Header clean-up: one declaration per function, in `mw/i3d.h` |
| i3d functions referenced with C++ mangling | 93 | Same clean-up, then i3d's own asm list |
| rx API | 65 | `pc/rx/` (§2.2 rows 10 and 11) |
| SDK API | 122 | `pc/sdk/` (§3.5) |
| linkonce, `__stack_chk_fail_local`, `stdout` | 4 | Build flags (`-fno-stack-protector`) and libc |

The asm functions that game code calls most often are in:

| File | Calls |
|---|---|
| `game/gamman` | 30 |
| `mag/magsystem` (labels) | 18 |
| `unk/001A6830` | 18 |
| `dog/dogactor` | 11 |
| `game/gamtrg` | 9 |
| `msg/msgman` | 8 |
| `mag/magscene2` | 7 |
| `snd/rxmpeg` | 7 |
| `bed/bedmemory` | 6 |
| `mnu/mnudlg` | 6 |

**Stub generator.** Write `tools/pc_stubs.py`. It reads `nm -u` of the objects and writes `build/pc/stubs.c`:

- Each missing function becomes a stub that logs its name the first time it is called and returns 0.
- A per-symbol table lets a real implementation, or a recompiled body, replace the stub without changing anything else.

This is the usual way to reach a main loop early: the log of first calls shows which stub to replace next.

#### 3.3 Step 3: GCC2 ABI residue

There are three separate issues.

1. **Labels.** Asm-alias declarations such as `extern "C" void X(...) asm("attachActor__9MagSystemiii")` name the GCC2 symbol, but the C++ definition on PC gets the Itanium name (`_ZN9MagSystem11attachActorEiii`).
   - Generate `build/pc/gcc2_alias.S` (or `--defsym` lines). Map each GCC2 name to the Itanium name of the same function, found by demangling both sides.
   - There are 57 such links today; 38 alias lines (19 files) declare them.
   - Better long-term: a macro `GCC2_LABEL(gcc2, plain)` that expands to the label only on PS2.
2. **vptr position.** GCC2 places the vptr after the first polymorphic class's members (for example GamMan at +0x22AB4, `tsk_scene` at +0x9C, MagLife at +0x14). Itanium places it at +0.
   - Most decompiled classes avoid the problem by declaring an explicit `void *m_vtbl` and calling through hand-built tables (547 vtable-related hits).
   - **Keep that convention in every class whose layout matters**: anything saved to disc or memory card, read from data files, or checked by `STATIC_ASSERT`.
   - Do not convert those classes to C++ `virtual`.
3. **GCC2 vtable entries** are `{short delta; short index; void *pfn}` (8 bytes). Under ILP32 the tables the decomp builds by hand are binary-compatible with the game's `.data`. This is one more reason for ILP32.

#### 3.4 Step 4: data from the user's own ELF

The game's `.data`, `.rodata` and `.bss` hold 3,244 symbols the C++ uses. Decompiling them all into C initialisers is slow, and it is exactly where 64-bit and endianness bugs hide. Instead:

1. **Reserve the PS2 address range.** At start-up, reserve **0x00100000–0x02000000** at those exact addresses:
   - `mmap(MAP_FIXED_NOREPLACE)` on Linux
   - `VirtualAlloc` on Windows
   - a fixed heap block on the Vita
2. **Copy in the data.** Verify the user's `SLUS_214.48` (sha1 `f9abd6dc53070750dfcae3b44184fb9852e603fb`, as in `.recomp.json`). Copy its `.data` (0x295F00) and `.rodata` (0x2E5300) there, and zero `.bss` (0x308100–0x828E94).
3. **Link `D_` symbols as absolute addresses** (`--defsym D_006E9840=0x006E9840`). C++ accesses then land in the loaded image, and **pointers stored inside `.data` stay valid** with no relocation pass.
4. **Translate code pointers.** Vtables, the 512 script natives, callback tables and `INCLUDE_RODATA` jump tables point at MIPS addresses. Two ways to handle them:
   - **(a) Relocate at load time.** Build a list of pointer words using the BUILDS.md "pointer detection" idea (diff the US and demo/JP builds, plus splat's relocation info). Rewrite each one to its host function through an address-to-host table generated from `symbol_addrs` and `def`.
   - **(b) Leave them as guest addresses.** Have every indirect call go through `ror_call(addr)`, which looks up the host function.
   - (a) is faster at run time. (b) is simpler and catches unknown pointers with a clear log line. **Start with (b), and move hot paths to (a).**
5. **Put the game heap inside the range.** `heapInit` and BedMemory get their block from the reserved range, so every game pointer stays below 32 MiB.

**Platform notes.**
- On Windows the default executable base (0x00400000) overlaps the range. Link with a high image base (for example `-Wl,--image-base=0x40000000` with MinGW, `/BASE` with MSVC).
- MSVC cannot compile the GCC `asm("label")` aliases, so build with MinGW-w64 or clang.
- On 64-bit macOS the low 4 GiB is `__PAGEZERO`. Fixed low mappings need a small `-pagezero_size`. I have not verified that this is allowed on current arm64 macOS; treat it as a risk.

**Legal note.** No game bytes ship. The executable reads the user's own disc and ELF, as the recomps do.

#### 3.5 Step 5: the SDK shim (`pc/sdk/`)

122 SDK functions are called. They group into:

| Group | Functions | PC implementation |
|---|---|---|
| kernel | CreateSema, DeleteSema, WaitSema, PollSema, iSignalSema, DIntr, EIntr, FlushCache, LoadExecPS2, SetDebugHandler | counters and no-ops, `exit` |
| libc and math | malloc/free, `mem*`, `str*`, printf family, sin/cos/sqrtf, asinf/atanf/tanf, modff, rand, bsearch, atoi, strtol, strlwr, strcasecmp, fflush | host libc. `rand` must reproduce the PS2 libc generator if any gameplay depends on its sequence |
| sceDma | GetChan, Reset, Send, Sync | submit to the renderer |
| sceGs | ResetGraph, ResetPath, SetDefDBuff, PutDrawEnv, SwapDBuff, SyncPath, SyncV, SyncVCallback, SetHalfOffset, ExecLoadImage, ExecStoreImage, SetDefLoadImage, SetDefStoreImage | renderer front end |
| sceIpu / sceMpeg | RestartDMA, StopDMA, Init, Reset, Delete, GetPicture | FFmpeg backend |
| file | sceOpen, sceRead, sceWrite, sceLseek, sceClose | host files |
| sceMc | 19 functions | save directory |
| scePad2 / sceVib | Init, End, CreateSocket, DeleteSocket, Read, GetState, SetActParam | SDL3 gamepad |
| misc | sceDbcInit/End, sceScfGetLocalTimefromRTC, scePrintf | stubs, time, logging |
| sceVu0 | Add/Sub/Scale vector, Inner/Outer product, Normalize, ApplyMatrix, Unit/Rot matrices, sceVpu0Reset | C `libvu0` |

A few unnamed SDK calls (`func_0025D770`, `func_0025D7D0`, `func_0026CAD0`, and others) need to be named from `symbols/sce_symbols.tsv` first.

#### 3.6 What to stub first to reach the main loop

From `unk/002043DC.cpp`, the boot path is:

1. `main`
   1. `func_002043DC` (argument parsing)
   2. IOPRP load and `rxSysSetBootFileName`
   3. `rxSysInit`
   4. `heapInit` and the allocator hooks
   5. `func_002046D4`:
      - SDK init: sndman, sceDbc, scePad2, sceMc
      - GS init `func_0020491C`
      - `MagSystem` init
      - `SysNowLoading`
      - load the global script `func_001C1B48` (asm)
      - load the chapter script `func_001C204C` (asm)
      - set the display to 448 lines
2. `func_00204864`, the frame loop:
   - task scheduler `func_00204014`
   - script VM tick `func_0020F98C`
   - `GamMan` pre-update `func_001C526C`
   - task update `func_001E7A20`
   - `update__9MagSystem` (binding issue)
   - `GamMan` post-update `func_001C53D8`

Under `-DNON_MATCHING`, every function in that list is C except the two GamMan script loaders and the `update__9MagSystem` label. For the first window, stub in this order:

1. rx: `rxSysInit/Term/SetBootFileName/AddExceptionHandler`, `func_00241B20` (IOPRP), `rxGsVSync` (as the frame pacer), and the rest returning 0.
2. SDK: sceGs into a renderer that only clears the screen and presents; sceDma into a sink; sceMc and scePad2 into the SDL versions (or "no card, no buttons").
3. `T0_MODE`/`T0_COUNT` into a host timer.
4. The two script loaders: stub them to "no script" at first. Then decompile them, or take them from recomp: they are the first real blockers on the way to M3.

---

### 4. Mixed mode: running while functions are still asm

About 520 KB of game code is still asm-only. That is 1,147,560 − 623,544 = 524,016 unmatched bytes by the README's count; per-file sizes estimated from the 2026-12-07 `report.json` give about 520–600 KB across 87 started files. In addition, seven files are not started: `unk/0012CCAC`, `mag/maglifepcmsg`, `unk/00140030`, `snd/unitque`, `unk/00215A30`, `debug/mimu_debug` and `unk/00216690`.

**Pace.** The README went from 49.76 % on 2026-11-30 to 54.34 % on 2026-12-12. That is about 0.38 percentage points a day, and slowing (0.30 over the last three days). Without mixed mode, closing the gap would take at least four months, and longer for the hard tail (i3d's 108 NON_MATCHING blocks and the hand-written functions, which never match by design).

#### Option A: wait for the decomp

- **Pros:** one code base and one language; no MIPS on the host; simplest licensing.
- **Cons:** M3 and M4 wait on whole files (table in §6). `NON_MATCHING` bodies count, but they are verified only by `oracle.py` or play-testing, not by bytes.

#### Option B: hybrid, with static recompilation of the leftovers (recommended for M3 and later)

This is the N64Recomp idea, which the repo already prepares for with `tools/export_recomp.py` (8,963 functions with exact boundaries).

1. **Recompile** the game's MIPS to C with one function per guest function. The function map comes from the matching build, so names and boundaries are exact.
2. **Link the decomp's C++ functions in place of their recompiled twins.** Each decompiled function replaces the recompiled one with the same address. The recompiled code calls decompiled code through the same address table (§3.4 (b)), and decompiled code calls a recompiled leftover through a generated stub that marshals arguments into a guest CPU context.
3. **Share one memory image.** Recompiled code addresses guest memory through `base + addr`. If the base is 0 (identity mapping at 0x00100000, §3.4), the decomp's native pointers and the recompiled code's guest addresses are the same numbers. That only works in ILP32, or with the low 4 GiB mapped. This is the strongest single argument for the identity-mapped data image.
4. **Shrink the recompiled set** file by file as the decomp completes. Each swap is testable by comparing frames and RAM against the all-recompiled build.

**Which recompiler:**

| Recompiler | Licence | Notes |
|---|---|---|
| `rule-of-rose-recomp` (ptfpinho23, v0.1.5, accepts SLUS-21448) | **MIT** (per `notes/research/R29-recomp.md`) | Its runtime has a software and Vulkan GS, a VU interpreter, an SPU2 mixer that speaks the rx driver protocol, and IOP HLE. Because it is MIT, the port can reuse code with attribution. Before copying anything, check its `LICENSE` and every vendored dependency |
| `PS2Recomp` (ran-j) | **GPL-3.0** | `export_recomp.py` targets it. Running it on your own copy is fine, but linking its runtime or generated code into the port makes the port GPL. Use only as a reference or a test harness, never in the shipped binary, unless the project decides to become GPL |
| RoR-Port (RaikoDenpa), RozuRecomp | GPL-3.0 / GPL | Reference only (their results show chapters 1–2 are playable through recomp) |

**Recommendation.**
- Do M1 and M2 on decomp code only. The boot path is already C, and it forces the host scaffolding to be right.
- From M3 on, add the hybrid. Use an MIT recompiler, or write a small one. A MIPS-III subset recompiler without the VU paths is a few thousand lines, because the hand-written VU code lives in i3d, which gets a native renderer anyway.
- Target "zero recompiled functions" by M4 plus polish.

#### Option C: run the original MIPS in an interpreter (unicorn or a custom one)

`oracle.py` already loads the game image into unicorn. That is fine for testing and too slow and fragile for play. Not recommended for the port.

---

### 5. Vita constraints to respect now

| Constraint | Fact | What to do in the decomp today |
|---|---|---|
| **CPU** | ARMv7, 32-bit, 4 cores at 333–444 MHz (500 with an overclock plugin); no SSE | ILP32 is native, so §3.4 works unchanged. Keep VU0 replacement code plain C over `float[4]`, NEON-friendly but not NEON-only. No reliance on x86 behaviour (unaligned access, `long double`, `char` signedness: ARM `char` is unsigned, so build with `-fsigned-char` on all targets to match EE gcc) |
| **Memory** | 512 MB RAM total; the Reddit guide in `notes/research` cites 381 MiB usable with DMR. 128 MB VRAM on the GPU (112 MiB usable per the guide) | The game's 32 MiB image is fine. Budget the renderer: decoded textures in GPU memory, not duplicated in RAM. Stream `MAPUNIT.BIN` and `CHARA.RPK` rooms as the PS2 does; never load whole archives (600 MB and 523 MB) |
| **GPU** | PowerVR SGX543MP4+, tile-based, via sceGxm or vitaGL (OpenGL ES 2-like); shader compiler needs `libshacccg.suprx` from the console | **No GS emulation on the Vita.** Plan for the native i3d renderer (M4 phase 2). Write shaders in GLSL ES 1.0-compatible form. Keep render targets few: GS post-effects (grain, fog, blur, the 512×448 double buffer) become 1–2 full-screen passes |
| **VU1** | 44 overlays, 16 KiB of microcode | Port the 44 microprograms' *behaviour* to vertex shaders (skinning, 3 lights, vertex colour, fog), not an interpreter. Document each overlay's input layout as i3d is decompiled; that is the Vita's blocking work |
| **Video** | Hardware H.264 and AAC decode | Transcode the 41 PSS movies (MPEG-2) at install time on the user's PC, or decode MPEG-2 in software (likely too slow at 480p on the Vita's CPU). Keep rxmpeg's backend swappable |
| **Audio** | Under 1 ms per frame (from the guide) | The rx HLE mixer should be fixed-point or SIMD-friendly. PS-ADPCM decode is cheap |
| **Frame rate** | The USA build draws at 30 fps (MagSystem `m_v_rate`) | Keep the game logic tied to its vsync count; interpolate only in the renderer if ever needed |
| **Toolchain** | VitaSDK gcc (C++ ≤ 17), newlib | Keep `-std=gnu++98`-clean code, no host-only headers in game files, no exceptions or RTTI dependence (the project already uses `-fno-exceptions`) |

---

### 6. Roadmap: milestones, effort and blocking files

#### 6.1 Assumptions behind the estimates

- One experienced C++ and graphics developer who knows the PS2 well, full-time, using AI agents for the mechanical parts (stubs, aliases, header clean-up, shader translation drafts). A part-time hobby pace is about ×2.5. Two developers do not halve it: the renderer is one serial critical path.
- The user supplies the disc and ELF. The extraction tool is part of M1.
- Ranges cover the known unknowns: how much the GS backend must emulate for the 2D screens, how many i3d functions need native rewrites, and how much mixed mode is used.
- The decomp keeps progressing in parallel; the estimates do not count that work. The blocking-file tables say what must be decompiled or recompiled.
- "asm" figures per file are functions/bytes still `INCLUDE_ASM` at `3005fbff`, with sizes from the 2026-12-07 `report.json` (sizes are approximate where a function changed since).

#### 6.2 M0: host link (part of M1)

| Step | Effort |
|---|---|
| Fix the 6–7 compile blockers (§3.1); host_check to `-c` | 1–3 days |
| `pc/` tree, CMake or ninja host target, `-m32`, `-fsigned-char`, `-fno-strict-aliasing`, `-fno-stack-protector` | 2–4 days |
| Alias table for GCC2 labels; one-declaration clean-up of `mw/i3d.h` | 3–7 days |
| Stub generator and first-call logging | 2–4 days |
| ELF data loader at fixed addresses; guest-to-host call table | 1–2 weeks |
| **Total** | **2–4 weeks** |

#### 6.3 M1: first window

**Done when** an SDL3 window opens, `main` runs init, and `func_00204864` loops at 30 Hz for minutes without crashing, with input polled, the disc directory read, and the screen cleared each frame.

**Work** (beyond M0):
- SDL3 window, timer and frame pacer driving the vsync callback
- `rxFile` and `sceOpen` over the extracted disc, plus an extraction tool
- pad
- save directory
- stubs for everything else

**Effort:** 2–4 weeks after M0 (**4–8 weeks cumulative**).

**Blocking files:**

| File | State | What blocks |
|---|---|---|
| `unk/002043DC` | 2 asm functions / 804 B; `main` is C under NON_MATCHING | Nothing, if NON_MATCHING is used |
| `mag/magsystem` | fully matched | `ExitHandler` fix; 18 GCC2 label references (alias table) |
| `bed/bedmemory`, `bed/bedsubmode`, `mag/maglifepc` | compile fixes only | §3.1 |
| `unk/0020ED9C` | 5 asm / 3.2 KB | `RESET_AT_STATE` fix; VM setup needs NON_MATCHING |
| `game/gamman` | 53 asm / 37 KB | `func_001C1B48` and `func_001C204C` (script loaders); stub them for M1 |
| `system/sysnowloading` | 15 asm / 24 KB | stub its draw at M1; it shows at M2 |

#### 6.4 M2: first rendered frame

**Done when** the loading screen ("now loading"), or the first 2D logo or fade frame, appears as on PCSX2. Compare against a PCSX2 GS dump of the same frame.

**Work:**
- GS packet backend: GIF tag parsing, A+D register state, the PRIM types the 2D screens use, alpha blending and test, texture upload with PSMT4/PSMT8 CLUTs and swizzle, 512×448 to window scaling with the half-pixel offset
- `sceGsSwapDBuff` presenting the frame
- texture cache keyed on TBP/CBP

**Effort:** 4–10 weeks after M1 (**8–18 cumulative**). The low end applies if only sprites are needed. The high end applies if the first frame already goes through i3d's packet lists with VU1 (`func_0021F0D8` uploads).

**Blocking files:**

| File | State | Why |
|---|---|---|
| `system/sysnowloading` | 15 asm / 24,460 B, 9 NON_MATCHING | draws the loading screen; also touches the timer registers and the scratchpad (§2.2 row 8) |
| `spr/sprtexture` | 4 asm / 3,540 B | texture load path |
| `spr/sprman` | 2 asm / 240 B | sprite manager |
| `mw/i3d` packet layer | `func_0021B550` and its packet helpers (`I3dPacket*`) | GS A+D writes used everywhere |
| `mag/magsystem` | matched | double buffer and draw environment |

#### 6.5 M3: title screen

**Done when** the intro movie plays, then the title menu with music and SE, and the options and language screens are navigable. The memory-card check passes with the host save directory.

**Work:**
- FFmpeg PSS backend in `rxmpeg`
- rx sound HLE: ADPCM streams, SE banks, master volume, reverb as a stub
- font and message drawing
- menu input
- save-directory UI flow

**Effort:** 6–14 weeks after M2 (**14–32 cumulative**). With mixed mode, the asm leftovers in the table below run from recompiled code, and the effort sits near the low end.

**Blocking files:**

| File | asm left | Role |
|---|---|---|
| `unk/001A6830` | 29 functions / 44,928 B | **MnuTitle and MnuOpt** (title and options menus). The single biggest M3 blocker |
| `mnu/mnudlg` | 12 / 14,216 B | dialogs |
| `mnu/mnusvld` | 15 / 12,948 B | save and load screen (memory-card check) |
| `unk/mnuBase` | 2 / 484 B | menu base class (70 i3d references) |
| `mcd/mcdman` | 1 / 572 B | memory card |
| `snd/rxmpeg` | 11 / 3,816 B | movie player |
| `snd/sndman` | 6 / 2,368 B | sound manager |
| `game/gamsnd` | 11 / 11,200 B | game sound tables |
| `msg/msgman` | 12 / 4,852 B | message and text system |
| `unk/TskMsgMan` | 31 / 30,280 B | task classes that drive messages and menus |
| `unk/001BE2CC` | 8 / 6,736 B | FileReader and font canvas |
| `system/sysnowloading` | (from M2) | |
| `game/gamman` | 53 / 37,116 B | at least the script loaders and the title-flow states |
| `mnu/mnuSelectLanguage`, `mnu/mnuselect` | 0 | ready |

#### 6.6 M4: playable area

**Done when** a new game reaches the first controllable room. Jennifer walks with correct collision and camera, Brown follows, a door or trigger works, a script event runs, and the game saves and loads.

**Work:**
- **3D rendering.** Phase 1 (fast, PC only): run i3d's packet path and either a VU1 interpreter or the MIT recomp's VU and GS code, if its licence check passes. Phase 2 (needed for the Vita and for quality): a native i3d draw path, replacing the "draw model" entry `func_0021FE68` and its callers with GL or Vulkan draws and porting the 44 VU1 overlays to shaders (skinning, 3 lights, vertex colours, fog). Post-effects as full-screen passes. Widescreen through the camera builder at `0x226C58` (scale the frustum before it, as `rule-of-rose-recomp` does).
- **Gameplay systems:** room streaming from MAPUNIT and CHARA, collision (`I3cQuery`), the sequence VM's natives, dog AI, triggers, saves.

**Effort:** 20–45 weeks after M3 (**34–77 cumulative, about 8–18 months**). Phase 1 alone is about 8–15 weeks of that. Mixed mode removes most of the "decompile gameplay files" share but not the renderer.

**Blocking files** (asm left in the started files that the first room needs):

| File | asm left | Role |
|---|---|---|
| `mw/i3d` | 248 / 85,112 B, 108 NON_MATCHING; 94 hand-written without C bodies | renderer, models, motion, collision |
| `game/gamman` | 53 / 37,116 B | game manager (rooms, chapter flow) |
| `game/gamtrg` | 21 / 19,416 B | triggers |
| `game/gamstat` | 4 / 7,528 B | game state |
| `unk/001B64C4` | 11 / 29,048 B | item menu |
| `unk/MnuDiary`, `unk/MnuPBook` | 18 / 25,124 B; 9 / 7,964 B | diary and picture book (needed to play, not to walk) |
| `mag/magscene`, `magscene2`, `magscenerender`, `magscenecamera` | 3 / 3,104; 5 / 9,164; 7 / 8,384; 3 / 3,012 B | scene, render and camera |
| `mag/maglifepcmove` | 9 / 9,096 B | Jennifer's movement |
| `mag/maglifebwn`, `mag/maglifebwnctrl` | 8 / 6,888; 8 / 10,988 B | Brown and Brown's control |
| `unk/0020ED9C`, `sequence/sequence` | 5 / 3,204; 3 / 3,380 B | script VM and natives |
| `task/tsk_scene`, `task/tsk_bg_load` | 4 / 4,468; 3 / 904 B | scene task, background loading |
| `utl/utlgame` | 5 / 2,824 B | game utilities |
| `unk/EffLight2`, `unk/EffFire1` (plus `unk/Eff0`, `unk/EffWater1`, `unk/EffMan`) | 7,896 B; 6,568 B | effects (can be stubbed for "playable", not for "correct") |
| `mag/magloader` | 1 / 528 B | loader |
| `dog/dogactor`, `dog/dogmodel`, `mag/maglifepc`, `mag/maglife`, `mag/maglifeman` | 0 | ready |

#### 6.7 Summary of estimates

| Milestone | Incremental | Cumulative | Biggest risk |
|---|---|---|---|
| M1 first window | 4–8 w (incl. M0) | 4–8 w | the data loader and code-pointer translation |
| M2 first rendered frame | 4–10 w | 8–18 w | how much of i3d's packet and VU1 path the 2D screens use |
| M3 title screen | 6–14 w | 14–32 w | `unk/001A6830` (MnuTitle); PSS demux; rx HLE fidelity |
| M4 playable area | 20–45 w | 34–77 w | VU1 to shaders; i3d's 248 asm functions; gameplay files without mixed mode |

---

### 7. The earlier review's risks, re-checked on `3005fbff`

| Risk (earlier thread) | Status now | Evidence |
|---|---|---|
| "13 of 128 files do not compile with modern g++/clang" | **Stale.** 5 of 129 fail with g++, 6 with clang (EventTestTask is clang-only). Two of them (magsystem, 0020ED9C) fail only when assembling, so host_check reports them as passing. All 129 compile with the fixes in §3.1 | full `-c` compile, both compilers |
| 32-bit pointer arithmetic such as `(int)obj + 0x58` breaks on 64-bit | **Confirmed and measured.** At `-m64`, 113 of 129 files fail: 917 distinct pointer-to-int cast sites in 62 files (986 `T*`→`int`, 22 `T*`→`unsigned int`), 43 `STATIC_ASSERT` sites in 14 headers, and the script VM's `(int *)(long)pcInt`. Worst files: `system/sysnowloading` 175, `unk/TskMsgMan` 148, `game/gamman` 121, `unk/MnuPBook` 99, `unk/MnuDiary` 65 | `-m64` compile with g++ and clang |
| 128-bit `lq` and VU0/COP0 code | **Smaller than it looked for the port.** `u_long128` is already a struct on PC (325 hits / 33 files; 3 assignment sites to fix). Game code has 1 VU0 function plus the `vftoi15` pair. Hand-written code is concentrated in i3d (121 functions, 27 already with C bodies). The SDK's and rx's 257 hand-written functions vanish with those libraries | `config/impossible.tsv`, greps |
| Weak `oracle.py` | **Not re-tested here** (Tasks 1 and 3 cover it). For the port it matters as the way to trust NON_MATCHING bodies: it runs both versions in unicorn, but stubs calls (they return 0) and marks MMI, `lq/sq` and VU0 functions "unsupported", which are the functions the port most needs checked. The hybrid build (§4) gives a stronger check: swap one function and compare frames and RAM against the all-recompiled build | `tools/oracle.py` docstring |

---

### 8. Licensing

- The decomp is MIT. Everything in `pc/` should be MIT too.
- **Reusable with attribution:** `rule-of-rose-recomp` (MIT per the repo's notes). Verify its `LICENSE` and every vendored dependency before copying a single file, and keep its copyright notice.
- **Cite only, never copy:**
  - PS2Recomp (GPL-3.0; its runtime and function database). `export_recomp.py` writing *our* map in its format is fine.
  - RoR-Port (GPL-3.0) and RozuRecomp (GPL).
  - The wagrenier ports (RosePan, MioPan, ReiPan, YamiPan). Per the repo's notes RosePan has no licence file, so all rights are reserved.
- **Libraries:** SDL3 (zlib), FFmpeg (LGPL if built without GPL parts; link dynamically), vitaGL (MIT), VitaSDK (mixed, permissive for the SDK itself). Avoid libmpeg2 (GPL) and vkvita (GPL-3.0).
- **Game data:** none in the repo or the binaries. The executable loads the user's own `SLUS_214.48` and disc, checked by hash.

---

### Appendix A: how the numbers were produced

- **Clone:** read-only at `3005fbff`. Fixes were tested only in a scratch copy.
- **Compile:** each `src/**/*.cpp` with `-std=gnu++98 -fno-exceptions -DTARGET_PC -DNON_MATCHING -DAVOID_UB -I. -I../include -O0 -c`, for `-m32` and `-m64`, g++ 12 and clang. The container lacked 32-bit glibc headers, and installing `g++-multilib` was not allowed, so `-m32` used `-idirafter /usr/include/x86_64-linux-gnu` and an empty `gnu/stubs-32.h`. That is a close stand-in for the project's `ror-host` Docker image, not that image itself.
- **Link surface:** `nm` over the 129 `-m32` objects from the scratch copy. Undefined minus defined gives 1,693. Each symbol was classified by address range (from `config/splits.tsv`), naming scheme and section.
- **Inventory:** regular expressions over `src/` and `include/`:
  - `sceVu0\w+|sceVpu0\w+`
  - `\bu_long128\b`
  - `#if(n?def)?.*TARGET_(PS2|PC)`
  - `(__asm__|asm)\s*(volatile)?\s*\(`
  - `PS2_REG\(`
  - `sceGs\w+|SCE_GS_\w+|GIF_\w+|GS_[A-Z]\w+|I3dPacket\w*`
  - `sceDma\w+|DMA_\w+|VIF\w*|0x1000[8-F]\w{3}`
  - `sceSif|sceSd|LoadExecPS2|sceDbc`
  - `rxSnd\w+`
  - `rx(Sys|Th|File|Gs)\w*`
  - `sceMc\w+`
  - `scePad2?\w+|sceVib\w+`
  - `sceCd\w+|sce(Open|Read|Write|Close|Lseek)|cdrom0:|host0:`
  - semaphore, interrupt and vsync names
  - `sceMpeg|sceIpu|.PSS`
  - `I3[dDrmc][A-Z_]\w*`
  - `asm("…(__N|_$_|_vt$|__tf|__ti)`
  - `m_vtbl|m_vtable|m_vptr|_vt$`
  - `STATIC_ASSERT\(`
  - `D_[0-9A-F]{8}`
  - `M2C_FIELD|(char *)x + 0x`
  - `func_002[1-4]xxxx` calls classified by i3d or rx range

  The generic "hardware address" pattern over-counted, because `0x10000000` is mostly GIF tag and flag constants. The nine real register sites were checked by hand (row 8).
- **asm left per file:** `INCLUDE_ASM` names in each file at `3005fbff`, sized with the function sizes in `report.json` from commit `d6a4e8da` (2026-12-07), the last one committed.
- **Pace:** README percentages at the last commit of 2026-11-20, 11-25, 11-30, 12-03, 12-06, 12-09 and 12-12 (28.07, 45.10, 49.76, 50.41, 52.50, 54.04, 54.34 %). The task brief's 54.91 % is a different measure than the README's byte count.
- **Not done:** no run of the game, of PCSX2, or of any recompiler, and no use of game data. Boot-path statements come from reading `unk/002043DC.cpp`. Claims about `rule-of-rose-recomp`, RoR-Port and RosePan come from the repo's research notes, not from reading those projects.
