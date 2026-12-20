# Boot test of NON_MATCHING drafts (phase 3)

`tools/nm_boot.py` (2026-12-13): every `#ifdef NON_MATCHING` draft replaces its
original function in the matching ELF (`tools/nm_overlay.py`: drafts after
`.bss`, the original entry jumps to a call-counting stub), in batches of 40;
PCSX2 boots each batch to the end of the intro movie. Failing batches are
split until each breaking draft is alone. Only the boot to the title screen
is covered: a draft that is never called there says nothing yet.

381 drafts: 15 breaks-boot, 311 not-run, 55 ran-ok.

- `ran-ok`: called at least once, the boot still reaches the title. Not proof
  of correctness (only that it does not crash or hang there).
- `breaks-boot`: alone, it makes the game crash or hang before the intro ends.
  Fix these first: the draft is wrong.
- `not-run`: never called before the title screen.

**2026-12-13, harness bug: rerun the breaks-boot drafts.** Until the fix in
`tools/nm_overlay.py` (`weaken_globals`), a draft's call to another function of
its own file (C++ or INCLUDE_ASM) went to `.nm_dummy` at 0x04000000, which is
never loaded: ee-gcc 2.96's assembler writes such a call against the callee's
section, not its name, so it never reached the game's copy. All 15 drafts
below make such calls (`main`: `func_002043DC`, its first one), so their
result says nothing about the drafts yet. `ran-ok` and `not-run` still hold;
a `ran-ok` draft with such a call never reached it at boot.

## Drafts that break the boot

| file | function |
|---|---|
| `game/gamman` | `func_001D1410` |
| `game/gamsnd` | `func_001E1FA4` |
| `game/gamsnd` | `func_001E6734` |
| `game/gamsnd` | `func_001E7A20` |
| `game/gamtrg` | `func_001D9908` |
| `mag/maglifetest` | `MagLifeNoise__vfunc_06` |
| `mag/magscene` | `func_001327DC__8MagSceneP6BedPadT1` |
| `spr/sprtexture` | `func_0018FEBC` |
| `spr/sprtexture` | `func_00190618` |
| `unk/001A6830` | `func_001A92A0` |
| `unk/001BE2CC` | `func_001BEBEC` |
| `unk/002043DC` | `main` |
| `unk/0020ED9C` | `func_0020F4FC` |
| `unk/0020ED9C` | `func_0020F98C` |
| `unk/EffMan` | `func_0017820C` |

## Drafts that run at boot without breaking it

| file | function | calls |
|---|---|---|
| `game/gamman` | `func_001C1B48` | 1 |
| `game/gamman` | `func_001C845C` | 2 |
| `game/gamman` | `func_001C9C1C` | 16 |
| `game/gamtrg` | `func_001D8F04` | 4116 |
| `mag/maglifefadekey` | `MagLifeFader__vfunc_02` | 2133 |
| `mag/maglifepcbtl` | `func_0012BA80` | 1 |
| `mag/maglifetest` | `func_00130DA4` | 1 |
| `mag/magscene` | `func_00131840__8MagScene` | 1 |
| `mag/magscenecamera` | `func_0013CAF0__8MagSceneii` | 2 |
| `mag/magscenerender` | `func_0013B2AC` | 2165 |
| `mag/magscenerender` | `func_0013B650` | 2 |
| `mcd/mcdman` | `func_00187788` | 7 |
| `mw/i3d` | `I3rRoot__CheckIdString` | 8672 |
| `mw/i3d` | `func_00218D40` | 90 |
| `mw/i3d` | `func_00218E10` | 44 |
| `mw/i3d` | `func_00218FA8` | 4 |
| `mw/i3d` | `func_0021A270` | 2177 |
| `mw/i3d` | `func_0021A5B0` | 3 |
| `mw/i3d` | `func_0021A828` | 4 |
| `mw/i3d` | `func_0021AF50` | 4 |
| `mw/i3d` | `func_0021B110` | 17428 |
| `mw/i3d` | `func_0021B320` | 36618 |
| `mw/i3d` | `func_0021B550` | 112801 |
| `mw/i3d` | `func_0021B5A0` | 2178 |
| `mw/i3d` | `func_0021C140` | 316 |
| `mw/i3d` | `func_0021C1A0` | 2435 |
| `mw/i3d` | `func_0021C8C8` | 2752 |
| `mw/i3d` | `func_0021F0D8` | 1 |
| `mw/i3d` | `func_0021F200` | 4338 |
| `mw/i3d` | `func_0021F250` | 2169 |
| `mw/i3d` | `func_0021F6A0` | 2169 |
| `mw/i3d` | `func_0021F900` | 1 |
| `mw/i3d` | `func_00223C10` | 38590 |
| `mw/i3d` | `func_00223D48` | 4344 |
| `mw/i3d` | `func_00224798` | 2175 |
| `mw/i3d` | `func_00224878` | 25706 |
| `mw/i3d` | `func_002248C0` | 60118 |
| `mw/i3d` | `func_00224AD8` | 25490 |
| `mw/i3d` | `func_00224ED0` | 88 |
| `mw/i3d` | `func_00226060` | 1507 |
| `mw/i3d` | `func_002261B8` | 2026 |
| `mw/i3d` | `func_002289F8` | 2 |
| `mw/i3d` | `func_00228C38` | 8240 |
| `mw/i3d` | `func_00230160` | 152 |
| `mw/i3d` | `func_00236A68` | 8272 |
| `mw/i3d` | `func_00236AF0` | 66240 |
| `mw/i3d` | `func_00236B38` | 74520 |
| `spr/sprman` | `func_0018BB8C` | 18 |
| `spr/sprtexture` | `func_0018FBB0` | 10 |
| `system/sysnowloading` | `func_00205570` | 2166 |
| `system/sysnowloading` | `func_00208640` | 2 |
| `unk/0018BD94` | `func_0018D1E8` | 73905 |
| `unk/0018BD94` | `func_0018D640` | 77325 |
| `unk/0018BD94` | `func_0018DAFC` | 77361 |
| `unk/0020ED9C` | `func_00213F48` | 2 |

Rerun: `ROR_ISO=<your disc image> tools/.venv/Scripts/python.exe tools/nm_boot.py [files]`
(needs PCSX2 with EnablePINE; results in `build/nm/boot.tsv`).

## 2026-12-20 rerun of the 15 `breaks-boot` drafts

After the `weaken_globals` fix in `tools/nm_overlay.py`, the same 15 drafts
were rerun against the matching ELF with the USA disc image. The harness
alone booted to the intro end, and the 15-draft overlay batch also booted
through the intro (no crash, base and batch boots ok): **13 ran-ok, 2
not-run** at the title screen (`spr/sprtexture func_00190618` and
`unk/0020ED9C func_0020F4FC`, both 0 calls). The 13 called drafts cover the
previous 15 with counters from 1 to 14,449 calls. No draft still breaks the
boot. Results are in the local `build/nm/boot.tsv`.
