# Sony's libraries: compiler and flags

The SDK 3.0 archives linked into the game (`sdk/lib*`; version strings
`PsIIlib<name>3000`) are C, compiled by Sony once and not by the game's team.

**All of them: `ee-gcc2.9-991111-01-dtls13010`, `-O2 -G0`, C** (`SCE_SDK_COMPILER`,
`SCE_SDK_FLAGS` and `SCE_SDK_DIRS` in `tools/configure.py`).

How it was found: a few small functions of each library, written from the
machine code and compiled with each EE compiler of the image. "Exact" means
identical bytes with the relocated fields masked; whole files are then checked
by `tools/match.py` and the full build.

| library | functions of the first test | exact |
|---|---|---|
| libvib | the whole library | 2 of 2 |
| libdma | the whole library | 19 of 19 |
| libgraph | sceGsGetGParam, sceGsPutDispEnv, sceGsSyncV, sceGszbufaddr, sceGsPutDrawEnv | 5 of 5 |
| libcdvd | sceCdGetDiskType, sceCdSearchFile, sceCdChgSys | 3 of 3 |
| libmc | mceSifRpcEndFunc, sceMcEnd | 2 of 2 |
| libpad2 | scePad2End | 1 of 1 |
| libscf | tobcd | 1 of 1 |
| libipu | setD3_CHCR, sceIpuSync | 2 of 2 |
| libdbc | sceDbcEnd | 1 of 1 |
| libmpeg | func_0024FD18, func_0024FD30, func_0024FDC0, func_0024FDD8, _ErrMessage, sceMpegAddBs | 6 of 6 |

What tells the compilers apart, with the same sources:

- `ee-gcc2.96` (the game's own) and `ee-gcc3.2`: 1 of 3 in libcdvd, 0 of 2 in
  libipu and libmc; they are out.
- `-O1` and `-Os`: lose sceIpuSync, sceMpegAddBs and others; `-O2` is the one.
- `ee-gcc2.9-991111`, `-991111a` and `-991111-01` give the same bytes as
  `-dtls13010` in these functions. The last one is kept because libvib had
  already been matched with it; `ee-gcc2.9-990721` loses setD3_CHCR.

## What stays in assembly

The brief's rule: `syscall`, COP0 and VU0 macro mode are Sony's inline
assembly and stay `INCLUDE_ASM`. Besides libvu0 and libkernl:

- libgraph: `_GetGsDxDyOffset` (syscall), sceGsResetPath, sceGsSyncPath
  (`cfc2`/`ctc2`), and four functions that end in a bare `sync`, which no C
  gives: sceGsSetDefDrawEnv, sceGsSetDefClear, sceGsSetDefStoreImage,
  sceGsSetDefLoadImage.
- libdev: all of devvu0 and most of devvu1 (`cfc2`/`ctc2`/`vcallmsr`), and the
  `lq`/`sq` transfers written by hand.
- libcdvd, libmpeg: functions that call a callback with its own `$gp` or keep
  the caller's (`move $gp`): sceCdPOffCallback, _sceCd_cbLoop, _sceCd_Poff_Intr;
  _decodeOrSkipFrame, _decodeOrSkipField, sceMpegAddCallback,
  _sceMpegDispatchMpegCallback, _sceMpegDispatchMpegCbNodata,
  sceMpegDemuxPssRing, sceMpegAddStrCallback.
- libmpeg: _sendDataToIPU and dmaRefImage (`sync`), and the motion compensation
  itself (_copyRefImage, _copyAddRefImage, `_rix_*`, `_ri0_*`: MMI). The two
  first read a 16-byte constant that lies among their instructions, so the
  object's .text is aligned to 16.

## What the machine code shows of the sources

- The version strings (`PsIIlib<name>  3000`) are the first thing in .data of
  one object of each library: 16 characters without a final zero.
- Objects are aligned in .text to 8, in .data and .bss to what they hold: 16 for
  what goes by DMA, 64 for what the IOP writes (a cache line). The linker's
  zeros between them are `tools/match.py`'s `link_fill`.
- libmpeg reads the program stream with one inline function for "give me n bits"
  (`_get` of `pack.cpp`); it is expanded some forty times in `_PES_packet`.
