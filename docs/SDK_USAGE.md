# Sony SDK usage in Rule of Rose

Generated from `asm/**/*.s` and `config/splits.tsv` with `tools/sdk_usage.py --md`.

- **direct**: SDK functions called (`jal`, tail-call `j`), having their address taken (`%hi`/`%lo`), or referenced in data (`.word`) from game code, `mw/i3d`, or `rx/` (excluding `libgcc`'s own `.gnu.linkonce` C++ ABI classes and `.eh_frame` unwind metadata).
- **sdk_only**: SDK functions not called directly from outside the SDK, but reachable in the call graph starting from the **direct** set (including through SDK dispatch/callback tables in `data/sdk/`).
- **nobody**: SDK functions not reachable from the **direct** set.

## Per-library summary

| library | functions | direct | sdk_only | nobody | bytes | direct bytes | sdk_only bytes | nobody bytes |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| crt0 | 4 | 1 | 0 | 3 | 596 | 8 | 0 | 588 |
| libc | 108 | 27 | 65 | 16 | 35,044 | 5,096 | 28,456 | 1,492 |
| libcdvd | 32 | 11 | 12 | 9 | 7,532 | 3,140 | 2,572 | 1,820 |
| libdbc | 19 | 2 | 8 | 9 | 4,648 | 744 | 1,812 | 2,092 |
| libdev | 45 | 4 | 0 | 41 | 4,296 | 112 | 0 | 4,184 |
| libdma | 19 | 4 | 5 | 10 | 2,084 | 420 | 828 | 836 |
| libgcc | 142 | 13 | 30 | 99 | 29,756 | 1,780 | 10,332 | 17,644 |
| libgraph | 21 | 16 | 5 | 0 | 7,788 | 6,668 | 1,120 | 0 |
| libipu | 7 | 2 | 5 | 0 | 1,584 | 564 | 1,020 | 0 |
| libkernl | 348 | 50 | 133 | 165 | 50,420 | 8,540 | 19,284 | 22,596 |
| libm | 36 | 13 | 23 | 0 | 18,860 | 2,076 | 16,784 | 0 |
| libmc | 26 | 19 | 4 | 3 | 6,140 | 4,964 | 416 | 760 |
| libmpeg | 125 | 9 | 94 | 22 | 41,820 | 1,388 | 38,996 | 1,436 |
| libpad2 | 15 | 6 | 6 | 3 | 2,200 | 1,048 | 672 | 480 |
| libscf | 21 | 1 | 13 | 7 | 1,740 | 72 | 1,208 | 460 |
| libvib | 2 | 1 | 0 | 1 | 364 | 236 | 0 | 128 |
| libvu0 | 42 | 13 | 1 | 28 | 3,316 | 892 | 116 | 2,308 |
| **total** | **1,012** | **192** | **404** | **416** | **218,188** | **37,748** | **123,616** | **56,824** |

## Libraries

### `crt0`
`rx/rxdebug` takes the address of `func_00100248` (which tail-calls `libkernl`'s `Exit`, used when hooking/redirecting exit in `rxSysExit`). `_start` (576 B) is the ELF entry point (`0x100008`), so nothing in `asm/` calls it and it appears under `nobody`; at boot it clears BSS, calls `_InitSys`, `FlushCache`, `atexit`, and `main`, then tail-calls `exit`. On PC and PS Vita, `crt0` is replaced by the host C/C++ runtime entry point (e.g. `port/src/host/main.cpp` on PC) and `Exit` maps to host process exit.

### `libc`
Used broadly across game code, `mw/i3d`, and `rx/` (27 direct functions, 682 call sites): memory/string manipulation (`memset` at 171 sites across 56 files, `strlen`, `strcpy`, `memcpy`, `strcmp`, `strncpy`, `strstr`, `memmove`, `memcmp`, `strncmp`, `strcasecmp`, `strrchr`, `strchr`, `strlwr`, `strncasecmp`), formatting and number parsing (`sprintf` in `unk/EventTestTask`, `unk/MnuDiary`, `unk/MnuPBook`, `mnu/mnusvld`, `msg/msgman`, etc.; `snprintf` in `sequence/sequence`, `game/gamman`, `game/gamsnd`, `task/tsk_scene`, `mnu/mnusvld`; `vsprintf` in `mw/i3d`, `rx/rxsys`; `atoi`; `strtol` in `msg/msgman`; `func_00278288` in `mag/magscenefocus`, which tail-calls `strtod`), RNG (`rand` in `unk/TskMsgMan`, `system/sysnowloading`, `mag/maglifetest`, `unk/DisplayMessage`, `unk/Eff0`), binary search (`bsearch` in `unk/001BE2CC`), `malloc`/`free` (`unk/001056E8`, `bed/bedmemory` backing the game's `BedMemory` heap), `exit` (`rx/rxsys`), and `fflush` (`mw/i3d`). On PC and PS Vita, the host C library replaces these directly, with small shims for PS2 newlib functions missing on the host (such as `strlwr` in `port/src/sdk/misc.cpp`).

### `libcdvd`
Called only by the RX library (`rx/filecdrom` and `rx/rxsys`), never directly by game code or `mw/i3d`: `rx/rxsys` calls `sceCdInit`, `sceCdMmode`, and `sceCdGetDiskType`; `rx/filecdrom` calls `sceCdMmode`, `sceCdGetDiskType`, `sceCdGetError`, `sceCdDiskReady`, `sceCdRead`, `sceCdReadClock`, `sceCdReadDvdDualInfo`, `sceCdStatus`, `sceCdSync`, and `sceCdTrayReq`. On PC and PS Vita, disc reads map to host file access against the extracted files or disc ISO (`port/src/sdk/libcdvd.cpp` + `port/src/host/vfs.cpp` on PC; `sceIoOpen`/`sceIoRead` or VFS on PS Vita), `sceCdReadClock` maps to the host RTC, and drive/tray status checks become stubs.

### `libdbc`
Only `sceDbcInit` and `sceDbcEnd` are called, once each in `unk/002043DC` during startup (`func_002046D4`) and shutdown (`func_0020483C`). Internal device-bus setup/teardown is unknown from game calls alone (handled beneath `libpad2` and `libmc`), and on PC and PS Vita `sceDbcInit`/`sceDbcEnd` become no-op stubs.

### `libdev`
Only the four unit resets (`sceDevVif0Reset`, `sceDevVif1Reset`, `sceDevVu0Reset`, `sceDevVu1Reset`) are called, 3 times each in `rx/rxsys` and `unk/002043DC`; all other 41 `devvu0`/`devvu1`/`devvif*` routines are unreached. On PC and PS Vita, these become no-op stubs or hooks into the replacement GPU/renderer reset (`notes/LIBVU0_PORT.md`).

### `libdma`
Used by `mw/i3d`, `mag/magsystem`, `rx/rxsys`, `rx/rxthsync`, `system/sysnowloading`, and `unk/002043DC` (`sceDmaReset`, `sceDmaGetChan`, `sceDmaSend`, `sceDmaSync`) to initialize DMA channels (VIF1 in `MagSystem`), submit GIF/VIF packet lists, and wait for transfers. On PC and PS Vita, DMA submission is replaced alongside `mw/i3d` by native rendering (OpenGL / `vitaGL`), with `sceDma*` stubbed (`port/src/sdk/libdma.cpp`).

### `libgcc`
Compiler support routines reached from game code, `mw/i3d`, and `rx/`: software `double` arithmetic/conversions (`fptodp` 403 sites, `dpcmp` 401, `dptofp` 363, `dpadd` 184, `dpsub` 177, `dpdiv` 6, `dpmul` 6, `dptoli` 1; heaviest in `unk/TskMsgMan`, `unk/TskEnemyMove`, `unk/EventTestTask`, `unk/TskMtnMove`, `game/gamman`), 64-bit multiplication (`__muldi3` in `utl/utlbtl`), static constructor/destructor driver (`__main` in `unk/002043DC`), C++ RTTI helpers (`__rtti_si` and `__rtti_user` in `inline/__tf*`), and `__pure_virtual` (in `data/vtbl/_vt_*` for `Eff0`, `EmyMain`, `EmyOut`, `MagLife0`, `mnuBase`). The 99 unreached functions are mostly unused C++ exception-handling code (`_eh`, `frame-dwarf2`, `exception`, `tinfo`). On PC and PS Vita, the target compiler and C++ runtime provide all of these natively.

### `libgraph`
Used for display setup, frame swap/vsync, texture uploads, and framebuffer readback (`mag/magsystem`, `system/sysnowloading`, `unk/002043DC`, `game/gamman`, `mag/magscene2`, `mw/i3d`, `rx/rxdebug`, `rx/rxgsvs`): `sceGsResetGraph`, `sceGsResetPath`, `sceGsSetDefDBuff`, `sceGsPutDrawEnv`, `sceGsSwapDBuff`, `sceGsSyncPath` (23 sites), `sceGsSyncV`, `sceGsSyncVCallback`, `sceGsGetGParam`, `sceGsSetDefDispEnv`, `sceGsPutDispEnv`, `sceGsSetDefLoadImage`, `sceGsExecLoadImage`, `sceGsSetDefStoreImage`, `sceGsExecStoreImage` (screenshots in `MagSystem`), and `sceGsSetHalfOffset`. On PC and PS Vita, this is replaced by the native graphics/windowing backend (SDL3 + OpenGL on PC as started in `port/src/sdk/libgraph.cpp`, `vitaGL` + `SceDisplay` on PS Vita).

### `libipu`
Only `sceIpuStopDMA` and `sceIpuRestartDMA` are called directly, once each in `snd/rxmpeg` alongside `libmpeg` during movie playback. On PC and PS Vita, hardware IPU DMA is removed when `libmpeg` is replaced by software/native video decoding.

### `libkernl`
Called across `rx/` (`rx/rxsys`, `rx/rxthsys`, `rx/rxfile`, `rx/filecdrom`, `rx/filereq`, `rx/rpcclient`, `rx/rxfilesif`, `rx/sndiop`, `rx/sndspu`, `rx/rxgsvs`, `rx/rxdebug`, `rx/rxthsync`) and game code (`mag/magsystem`, `system/sysnowloading`, `unk/002043DC`, `unk/002039A4`, `task/naga_chunk`, `game/gamman`, `unk/TskMsgMan`, `unk/002155F4`, `debug/naga_debug`, `mw/i3d`). Covers interrupt disable/enable (`DIntr`/`EIntr` in `rx/`), cache flushing (`FlushCache`, 44 sites), semaphores (`CreateSema`/`DeleteSema`/`WaitSema`/`PollSema`/`iSignalSema` in `MagSystem` vsync and `rx/`), threads and alarms (`StartThread`, `DeleteThread`, `SuspendThread`, `TerminateThread`, `ChangeThreadPriority`, `ReferThreadStatus`, `ReferSemaStatus`, `ReleaseAlarm`, and unnamed syscall stubs `func_0025D5C0`..`func_0025E300` whose exact roles are unknown where unnamed), SIF RPC / IOP module loading (`sceSifInitRpc`, `sceSifBindRpc`, `sceSifCallRpc`, `sceSifCheckStatRpc`, `sceSifInitIopHeap`, `sceSifLoadModule`, `sceSifRebootIop`, `sceSifSyncIop`, `sceSifExitCmd`, `sceSifDmaStat`, `sceSifGetOtherData`, all in `rx/`), host/debug file I/O (`sceOpen`, `sceClose`, `sceRead`, `sceWrite`, `sceLseek`, `sceIoctl`, `sceFsReset`), `scePrintf`, `SetDebugHandler`, `VSync`, and `LoadExecPS2`. (`_InitSys` and 34 boot-init functions are called by `crt0`'s `_start` and therefore sit in `nobody`.) On PC and PS Vita, threads/semaphores map to host OS primitives (`std::thread`/mutexes or `sceKernel*` on Vita; `port/src/sdk/kernel.cpp`), `DIntr`/`EIntr`/`FlushCache` become mutexes or no-ops, `sceOpen`..`sceClose` and `scePrintf` map to host VFS/logging (`port/src/sdk/sif.cpp`), and SIF/IOP RPC calls disappear once `rx/` audio and file I/O are replaced by native audio and VFS.

### `libm`
Used for single-precision math across game code and `mw/i3d` (`sinf` 133 sites, `cosf` 110, `sqrtf` 54, `func_0026CB00` [`__ieee754_atan2f`] 35, `func_0026CAD0` [`__ieee754_acosf`] 18, `modff` 11, `tanf` 5, `asinf` 4, `atanf` 3, `func_0026CB30` [`__ieee754_powf`] 2, `func_0026CB18` [`__ieee754_fmodf`] 1) plus double-precision `sin` and `cos` (1 site each in `unk/Eff0`). On PC and PS Vita, standard `<math.h>` / `<cmath>` provides every function directly.

### `libmc`
`unk/002043DC` calls `sceMcInit` and `sceMcEnd` at startup/shutdown, and `mcd/mcdman` (`McdMan`) calls all 17 card operations (`sceMcSync` at 15 sites, `sceMcDelete` at 2 sites, plus `sceMcGetInfo`, `sceMcGetDir`, `sceMcOpen`, `sceMcRead`, `sceMcWrite`, `sceMcClose`, `sceMcSeek`, `sceMcFlush`, `sceMcMkdir`, `sceMcChdir`, `sceMcFormat`, `sceMcUnformat`, `sceMcGetEntSpace`, `sceMcRename`, `sceMcGetSlotMax`) for saving, loading, and `icon.sys`/icon handling. On PC and PS Vita, this maps to host save-directory file I/O (SDL pref path / `std::filesystem` on PC; `savedata0:` / `sceAppUtilSaveData*` or `ux0:data/` on PS Vita) with `McdMan` metadata/sync emulation.

### `libmpeg`
Called exclusively by `snd/rxmpeg` (`RxMpegPlayer`, 9 direct functions: `sceMpegInit`, `sceMpegCreate`, `sceMpegDelete`, `sceMpegReset`, `sceMpegSetBuffType`, `sceMpegAddStrCallback`, `sceMpegAddCallback`, `sceMpegDemuxPss`, `sceMpegGetPicture`) to demux and decode `MOVIE/*.PSS` MPEG-2 cutscenes (`notes/PROJECT_STATE.md`). On PC and PS Vita, `.PSS` playback is replaced by native decoding (FFmpeg/libmpeg2 on PC; `sceAvPlayer` with H.264/MP4 transcodes on PS Vita, per `notes/PROJECT_STATE.md`).

### `libpad2`
`unk/002043DC` calls `scePad2Init` and `scePad2End`, and `bed/bedpad` (`BedPad`) calls `scePad2CreateSocket`, `scePad2DeleteSocket`, `scePad2GetState`, and `scePad2Read` to poll controller buttons and analog sticks. On PC, this maps to SDL gamepad / keyboard input (`port/src/sdk/libpad.cpp`); on PS Vita, to `sceCtrlPeekBufferPositive` (`SceCtrlData`).

### `libscf`
Only `sceScfGetLocalTimefromRTC` is called, once in `mnu/mnusvld`, to read the console real-time clock for save files. On PC and PS Vita, this maps to the host RTC (`localtime`/`time` on PC; `sceRtcGetCurrentClockLocalTime` on PS Vita).

### `libvib`
Only `sceVibSetActParam` is called, once in `bed/bedpad` (`BedPad::vibrate`), to drive controller vibration actuators. On PC, this maps to SDL gamepad rumble (`SDL_RumbleGamepad`); on PS Vita, it becomes a no-op stub (or `sceCtrlSetActuator` if supporting an external controller on PSTV).

### `libvu0`
13 routines are called directly from game code (`unk/00106658`, `utl/utlbtl`, `unk/TskCamera`, `unk/TskMsgMan`, `unk/TskMtnMove`, `task/tsk_scene`, `system/sysnowloading`, `mag/magsystem`, `mag/maglife`, `game/gamman`, `game/gamtrg`, `unk/DisplayMessage`, `unk/00166AD0`, `unk/001693A4`) and `mw/i3d` (`sceVu0AddVector` 30 sites, `sceVu0SubVector` 17, `sceVu0Normalize` 12, `sceVu0InnerProduct` 11, `sceVu0ApplyMatrix` 7, `sceVu0ScaleVectorXYZ` 6, `sceVu0UnitMatrix` 6, `sceVu0RotMatrixY` 5, `sceVu0ScaleVector` 3, `sceVu0OuterProduct` 2, `sceVu0RotMatrixX` 2, `sceVu0RotMatrixZ` 2, `sceVpu0Reset` 1), with `_sceVu0ecossin` called internally by the rotation routines. On PC and PS Vita, these are replaced by portable C++ float vector/matrix math (`src/port/libvu0.cpp` already covers 36 `libvu0` routines and stubs `sceVpu0Reset` as a no-op).
