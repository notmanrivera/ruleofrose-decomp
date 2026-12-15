# Task 23: where the original .cpp files start (TU boundaries)

Duet research note, 2026-12-15. Measured on GitHub main `e2d222c7`; a rerun on
`6dd4ef5e` gives the same TSVs.
Tools: `tools/tu_bounds.py` (scores every `config/splits.tsv` cut) and
`tools/tu_nothrow.py` (pairs of functions that g++'s nothrow test ties to one
file, in a fixed order). Data: `task23-boundaries.tsv`, `task23-suspects.tsv`,
`task23-nothrow.tsv` next to this note.

## Question

`config/splits.tsv` comes from `tools/split_files.py`: assert paths, .rodata
order, duplicate strings, constructors, class families, data ownership, plus
the hand rows of `config/splits_manual.tsv`. 62 of the 135 game cuts are
`manual`. Which ee-gcc 2.96 behaviours leave a mark at a translation-unit
(TU) boundary, how good is each mark, and which cuts do the marks argue
against?

There is no game ELF in this environment. Matched code compiles
byte-identical, so our own objects stand in for the game where a file is
compiled; everything that needs original bytes is a command for Claude Code
at the end.

## Compiler facts (each checked by compiling small files with ee-gcc 2.96, `-Os -G0 -fno-exceptions`)

1. `.text` is 4-aligned and functions are packed: no padding mark in .text.
2. Strings are 8-aligned, merged only inside one TU, emitted at first use, in
   function order.
3. Every .rodata item is at most 8-aligned except jump tables (16) and data
   that asks for 16 (`aligned(16)`, 128-bit vectors).
4. File-scope `const` arrays (static or not) are emitted at the END of the
   TU's .rodata ("tail tables"); function-local `static const` sits at its
   function.
5. A TU that has a jump table starts its .rodata at a multiple of 16 (the
   section takes the strongest alignment inside it).
6. Unused statics are dropped; a `static inline` that is not inlined is
   emitted at the END of the TU's .text; a non-static inline is linkonce.
7. Nothrow: a call to a function DEFINED EARLIER in the same TU is treated as
   nothrow whatever its body; any other callee may throw unless declared
   `throw()`. This changes codegen (branch-likely, delay slots), which is why
   the repo has `throw()` / `ASM_NOTHROW` declarations for callees that live
   in a not-yet-matched part or in another file.
8. Identical function bodies are no TU mark: 288 same-file vs 1534
   cross-file identical pairs among the compiled functions.
9. The vtables of these classes are linkonce (`symbol_addrs`
   provenance=linkonce), so where a vtable sits says nothing; who STORES it
   (constructors, destructors) does.

## Fingerprints and how good they are

Measured on the stub build (`tu_bounds.py --stub`): every game .cpp compiled,
INCLUDE_ASM pieces replaced by size-exact stubs, addresses checked against the
symbol names (4705 functions, 4200 with compiled bodies, 135 cuts). "Truth"
is splits.tsv where the file is fully matched (46 files).

| mark | what it needs | result |
|---|---|---|
| ro_cross (references into the other side's .rodata) | compiled code, exact .rodata | 0 false flags on matched files after replacing the first "prefix max" rule (119 false flags). 5 flags remain: 3 explained (gamstat/001D3B44 "conflict", gamtrg D_002FC418, documented), 2 new (below). |
| pad16 (>= 8 zero bytes before a 16-aligned string) | real .rodata bytes | rule proven on compiled files; 0 hits in stub mode because the stub files have no exact .rodata. Needs the real-ELF run. |
| jt_align (a TU with jump tables starts .rodata at 16) | real .rodata | already used by R2/R5/R6; used here to test the naga_debug/EventTestTask cut. |
| calls (call distance) | compiled code | P(same file \| distance d): d=1 .997, 2 .973, 3 .967, 4 .908, 5 .991, 6 .930, 7 .934, 8-15 .886, 16-31 .709, 32-63 .459, >=64 .032. As a gap classifier AUC 0.625; `call_E <= 0` flags 1310 gaps with precision 0.039 and recall 0.421. Weak alone; used only as "short crossing calls". |
| ctor (who stores a vtable) | compiled code + ghidra classes | 104 of 109 compiled vtable-storing functions sit in the file with the class's methods. The 5 others: NorMain's constructor storing its NorOut* members' vtables (class "vtable-members", kept out of verdicts), and the 3 mag suspects below, plus the pcbtl one fixed in this task. |
| throw (throw() on another file's function) | src/ text | strong when the files are next door (callee earlier in the same original TU); far files (8 to 55 files apart) show the repo also uses throw() for header-declared library-style callees, so not conclusive alone. |
| nothrow pairs (`tu_nothrow.py`) | compiler only | 4496 function bodies probed (498 skipped: did not compile once moved, or the moved copy could not be identified). 39 dependencies, all inside one file today: each says "caller and callee are in one TU, callee first", so no cut can go between them. Long ones: dogactor 0x108660..0x10E5C0, gamman 0x1CBB80..0x1D10D0, mcdman 0x187C4C..0x18B2BC, 001A6830 0x1AF1D4..0x1B1BA0, 0020ED9C 0x20FF34..0x214C24. |
| tags (assert paths) | symbols/function_sources.tsv | window for each cut; 53 cuts have a window, 6 are tight; no tight window has short crossing calls. |

`tu_nothrow.py` method: for a candidate callee defined in file F, move its
definition to the end of F (behind `#line 1 "tu_nothrow_moved"`, a prototype
kept for free functions), recompile, compare every function's masked bytes and
sorted relocations. A caller that changes depended on the callee being
earlier in the TU. Inserting a probe instead does not work: the nothrow test
depends on definition order, not on the body.

## Results

### Fixed in this task (commit "splits: mag/maglifepcbtl starts at 0x12BC20", needs build check)

`mag/maglifepcbtl` started at 0x12B870. Three marks say 0x12B870..0x12BC1F
belong to `mag/maglifebwnctrl`:

- 0x12BA80 is MagLifeBwnCtrl's constructor (stores its vtable); its methods
  are in maglifebwnctrl.
- nothrow pair: maglifebwnctrl's func_0012B19C calls func_0012B870 and needed
  `throw()` on it while they were in different files; with both in one file
  the throw() declaration is not needed and the bytes stay identical.
- the assert window is 0x12B7CC..0x12BC20.

No .rodata/.data in the moved range. Whole-tree compare in both modes
(normal and `-DNON_MATCHING`): 87 objects, 0 differ; .rodata/.data/.bss bytes
and the defined/undefined symbol sets unchanged. `rules_check.py`: none worse.

### Strong suspect, not changed: debug/naga_debug + EventTestTask are one TU

- EventTestTask's func_00216828 loads D_00301AF8, an empty string literal at
  0x301AF8, right after naga_debug's last string "debug/naga_debug.cpp"
  (0x301AE0, ends 0x301AF5, 8-aligned next slot 0x301AF8).
- String literals cannot be referenced across TUs (fact 2).
- EventTestTask has jump tables, so as a TU of its own it would start .rodata
  at 0x301B00 (fact 5); splits_manual row 67 puts it there and calls
  0x301AF8 "padding", but code uses it.
- EventTestTask calls nagaLoadFile (0x216768).

Verdict: the two are very likely one file (EventTestTask code at the end of
naga_debug.cpp). Not changed because it moves .rodata ownership; confirm with
the real-ELF checks below first.

### Likely suspects (constructor outside its class's file)

| constructor | stores | today in | class's methods in | assert window | proposal |
|---|---|---|---|---|---|
| 0x12F298 | MagLifeFadeKeyHole | maglifefadekey | maglifewindow (0x12F84C, 0x12F95C) | 0x12F790..0x12FCA8 | cut 0x12F7F4 should move back to <= 0x12F298 or the KeyHole methods forward; the window allows a cut around 0x12FC80 only if the ctor moves too. Open. |
| 0x1308BC | MagLifeWindow (+MagLifePos) | maglifetest (first function) | maglifewindow | 0x13086C..0x130EE8 | maglifetest should start after 0x1308BC's function (ronda-1 open point "corte mag/maglifetest en 0x1308BC"). |
| 0x13114C | MagLifeTest (calls 0x11A888) | magscene (first function) | maglifetest | 0x130EE8..0x1311F4 | magscene may start at 0x131184. |

No .rodata and no nothrow pair here, so the compiler cannot settle them; they
rest on the constructor rule (104/109).

### Weaker suspects

- Eff0 + EffBreath2Prim: EffBreath2Prim declares Eff0's 0x16AE00 throw(), and
  both use D_002F2200 (EffVec4A8: Eff0 line 1699 and
  EffBreath2Ground::renderMain 0x16F3C8). Maybe one TU; the tail-table layout
  0x2F2200..0x2F2350 in the real ELF decides it.
- 001D3B44 declares throw() on 0x1D1C80/0x1D1D5C/0x1D2B8C (001D1BEC, next
  door) but also on 0x1CFBE4 (gamman, 2 files away): header throw() possible.
  R6 already says the 001D3B44 start is in (0x1D27DC, 0x1D3B44].
- 001B64C4 declares 0x1AF5E0/0x1B1B34 (001A6830) throw(): open.
- Short crossing calls only (<= 4 functions): dogactor|0010F3A4,
  maglifebwn|MagLifeBwnModeSit, EmyOut|00166AD0, 001693A4|Eff0,
  EffBreath2Prim|EffFire1, EffWater1|SctLayer (4 calls), SctLayer|WrdSrv,
  sprtexture|mnuBase, mnuselect|mnudlg, mnudlg|mnusvld (2), gamtrg|gamsnd,
  SeManager|VoiceManager, VoiceManager|tsk_scene. Worth a look when those
  files are worked on; not evidence by themselves.

## What did not work

- Duplicate code as a TU mark (fact 8).
- The call-graph alone (AUC 0.63).
- pad16 in stub mode (needs exact .rodata).
- A probe-injection nothrow test (order, not body, decides).

## Commands for the real ELF (Claude Code)

See the task 23 report for the exact list; in short: `tu_bounds.py` in build
mode, `tu_nothrow.py --all`, and byte dumps of 0x301AC0..0x301B10 and
0x2F2200..0x2F2350.
