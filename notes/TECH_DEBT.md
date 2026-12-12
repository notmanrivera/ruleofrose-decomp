# Technical debt

Things that match byte for byte but should be tidied, or attempts to pick
up again. Regenerate the lists rather than trusting them:

```sh
grep -rn "// NON_MATCHING" src             # attempts kept under #ifdef NON_MATCHING
tools/.venv/bin/python tools/backlog.py --file <file> --max 999 --nonmatching
grep -rlE 'X_[A-Za-z_0-9]+\(.*asm\("' src   # call aliases
```

## NON_MATCHING attempts

About 50 functions keep a close attempt under `#ifdef NON_MATCHING`
(`grep` above), most noted "close, not identical yet". Ones with a measured
gap, from the 2026-11-12 worker run:

| File | Function | Gap |
|---|---|---|
| mag/maglifepc3 | func_0011DC64 | 11 of 55 instructions |
| mag/maglifepc3 | func_0011DD40 | 19 of 46 instructions |
| mag/maglifepcbtl | func_0012CA28 | 3 of 31 instructions |
| mag/maglifepc | pad handler | 56 of 181 instructions |

`mag/maglifepc2` `func_0011D1CC` matched on 2026-12-02 (Neon, G27) once
`maglifepc.h` was complete.

## ee-gcc 2.96 ICE: named fields in `MagScene` (task/tsk_scene)

Giving some `MagScene` blocks real typed members in `mag/magscene.h` makes
ee-gcc 2.96 crash (internal compiler error / segfault) while compiling
`task/tsk_scene.cpp` (seen around line 349), although the layout is the same.
Workarounds kept on purpose, both matching:

- `MagScene::m_unk853BC` stays `int[0x1C]` (+0x853BC..+0x8542B, the focus
  state); `mag/magscenefocus.h` gives the helpers that read it (G28).
- `MagScene::m_unk85498` stays `unsigned char[0x48]`, read as
  `((int *)m_scene->m_unk85498)[3]` in `mag/maglife.cpp` (G26): its one
  remaining raw offset.

Before naming either, compile `task/tsk_scene` (`tools/includers_check.py`
on `mag/magscene.h`); a likely trigger is a struct member whose size or
alignment changes how gcc 2.96 lays out the 0x85xxx-offset accesses there.

## `X_` call aliases

`extern "C" ... X_func_NNNNNNNN(...) asm("func_NNNNNNNN");` lets a file call
a function whose prototype elsewhere in the file (or a header) has another
signature, or whose real signature is unknown. They are debt, not a
convention: CLAUDE.md asks for one declaration per symbol under its own name,
and `tools/rules_check.py` counts them per file (`config/rules_check.tsv`;
a merge may never raise a file's count). Replace an alias with the real
declaration once the callee's signature is known; the bytes do not change.

## Missing `return` on purpose

`utl/utlgame` `func_0010254C` and `func_001027D4` are declared `int` but
end without a `return`: that is what stops gcc from turning the last call
into a tail call, as the game has it. The compiler warns; leave them.

## Header declarations proposed by workers

Kept local to their `.cpp` until someone checks them against every caller:

- `src/game/gamman.h`: `extern "C" void func_001D05F4(GamMan *theGamMan, DogVector *theOut, int theA);`
- utl/utlgame: `extern "C" void func_00102AB8(DogVector *theOut, int theA);`

## Inline asm in matched code (`tools/inline_asm_check.py`)

`config/inline_asm.tsv` lists the files whose compiled code still has asm
statements; merges refuse more. Allowed, as the original source had them:
`mag/magsystem` (the SDK's `ExitHandler()`, `sync.l; ei`), the assert
handlers' `nop` loops in `debug/naga_debug` and `unk/0020ED9C`. Not allowed,
to fix: `dog/dogactor` `DogActor::func_0010DF54` matches only through
`asm volatile("daddu $5, %0, $0")` setting `$a1` by hand. Turning it into
`INCLUDE_ASM` needs the file made partial (its asm reads `.rodata` the C
emits: `__FILE__`, float constants), so it stays counted until C sets `$a1`
(2026-12-12). `unk/001056E8`'s two VU0 functions went back to `INCLUDE_ASM`
(R34), with a portable version for the ports.
