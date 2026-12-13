# Worker cheat sheet

Short on purpose: read this, not the long references. Search
`docs/EE_GCC_TECHNIQUES.md` (compiler behaviour) and `docs/DECOMPILING.md`
section 3 (cases from this project) for a specific problem; do not read them
whole. Compiler: ee-gcc 2.96, `-Os -G0 -fno-exceptions -fno-strict-aliasing`.

## Commands (PowerShell, from your worktree root)

```
$py = "..\ruleofrose-decomp-main\tools\.venv\Scripts\python.exe"
& $py tools\match.py --server start          # once per session
& $py tools\attempt.py <file> <func>         # each check: 1 summary line + short diff; refuses repeats; STOP
& $py tools\work.py <file> <func> --full     # the whole diff, only when you need it
& $py tools\work.py <file> <func> --done     # only on MATCH of the function AND the object
& $py tools\work.py <file> <func> --keep     # keep your best try as NON_MATCHING
& $py tools\match.py <file>                  # whole object: "OK: object matches" required
& $py tools\regalloc.py <file> <func> --nm   # register priorities (regs-only near misses)
& $py tools\rules_check.py <file>            # must say "none worse"
& $py tools\includers_check.py                 # changed a header? every file including it must match
& $py tools\host_check.py <file>             # must not say WORSE (code stays valid for a PC)
sh tools/dock ninja                          # full build; build/ok must exist after it
```

Never `work.py --watch`. Do not read `src/<file>.cpp` whole: work.py's
scratch file holds the draft, the twin, the earlier attempt and the class
layout; grep the file for names. When work.py prints `twin:`, start from it.

## Rules the merge enforces

- Typed members, never offsets: `p->m_radius`, not `M2C_FIELD(p, int *, 0x58)`
  or `*(int *)((char *)p + 0x58)`. A missing field: add `int m_unk58;` to the
  class header.
- One declaration per symbol, under its own name with real types:
  `extern "C" int func_001E7D7C(MnuStock *, int);`, never `X_... asm("name")`
  aliases. A library function comes from its header.
- No inline asm with instructions; register hints only as `PS2_REG("$5")`;
  128-bit copies as `*(u_long128 *)dst = *(u_long128 *)src`.
- No fake matches: no `volatile` to force a load, dummy locals, `x + 0`,
  layout views of a class that has a header.
- `operator delete(p)`, not a hand-written `__builtin_delete` declaration
  (it crashes the compiler in large files).
- A header you change: every file that includes it, directly or through
  other headers, must still match (the merge checks them all).

## Commits

One commit per finished function, a second line saying why:

```
git commit -m "<file>: <func>" -m "Technique: <the change that closed the last difference>"
git commit -m "<file>: <func> (NON_MATCHING)" -m "Blocker: <kind>: <what still differs>"
```

`<kind>` is one of `sched` (instruction order), `regs` (register choice),
`bnel` (branch-likely vs plain branch), `hi16` (a `%hi` address hoisted or
not), `align` (the function matches, only the `.rodata` alignment differs),
`size` (instructions missing or extra), `other`. With `align`, say which
`D_` label needs it: the coordinator finishes those.

## What closes near misses here (from the Technique lines, 10 days)

1. Statement order: write stores and reads in the order the asm does them,
   even backwards; a constructor stores its vtable first, then fields by offset.
2. Inline helper: a sequence repeated across a class family's functions is
   the family's inline helper (`NorAnimDone`, `getGamSnd`, `getSctMap`,
   `ABS_F(wrap_angle(...))`). **When a helper closes a function, put it in
   the class's header** (not in the .cpp), so the next worker finds it
   instead of rediscovering it (`getGamSnd` was found three times, `getSctMap`
   four). Grep the headers for an existing one before writing your own.
3. Loop shape: a natural `for (i = 0; i < n; i++)` lets gcc make its own
   down-counter; hand-written `do`/`while` with `p++` rarely matches.
4. Switch shape: one `switch` with each case written out (identical bodies
   merge), cases in address order, an explicit `default:`; about 5 cases make
   a jump table.
5. Early return / shared exit: `if (x) return;` instead of nesting the rest;
   a shared `return K;` reached by `b` is `goto fail; ... fail: return K;`.
6. Branch-likely: a `bnel/beql` the source lacks often comes from a call
   that may throw: `ASM_NOTHROW` on the callee, a local `bool`, or inverting
   the `if`. Two failure exits that return the same value should reach the
   **same** `return` (one shared exit, or a `goto` to it): GCC then emits a
   plain `bne` with the comparison in the delay slot (unk/001BE2CC
   func_001BEDC0, after three models had failed it).
   Delay slots of calls: the store that fills a `jal`'s delay slot is the
   one written right before the call among a group of stores; load
   constants in the order of the registers they end in, then group the
   stores (mnu/mnuselect func_001A06E8).
7. `addu` operand order: declare a global table with its real shape
   (`D_x[][3]`), use the named member and `sizeof`/`offsetof` for strides,
   or a pointer local to the owning object.
8. First draft from the twin: try the matched sibling's C++ before anything.
9. Register-only near misses: `regalloc.py --nm`, then which value is a named
   local, the order temporaries are first written, or a `PS2_REG` pin.

## When you are stuck

- 4 checks in a row that do not lower the edits: change approach or move on.
- Diff only in registers: item 9. Only in order: item 1. Instructions missing
  or extra: an inline helper, a call's return type, a missing cast or a
  `char`/`short` width.
- Skip after the brief's number of tries; `--keep` the best one that
  compiled and commit it with its `Blocker:` line.
- If unsure about a rule, stop and write the question in your report.

Never push. Never commit `asm/`, `build/`, `disc/` or `.s` files.

<!-- techniques:begin (tools/techniques.py --refresh-docs) -->
### Last 14 days, all files (662 matches; regenerated nightly):
- first draft / twin (134): e.g. "Adapted the matching packet twin and wrote UV before color so GCC allocated the expected registers"
- width / type (102): e.g. "Typed both sprite index arrays and expressed the second rotation as consecutive assignments in each direction."
- statement order (87): e.g. "Widened the pad reads before the bit tests and loaded the vsync rate before taking its destination address."
- other (65): e.g. "Passed the game manager address directly and pinned the scene argument to reproduce the fade-call setup."
- loop shape (64): e.g. "Kept the packed pixel row calculation in the loop and ordered the coordinate loads to match."
- inline helper (58): e.g. "typed Arg223558 packet + i3d render helpers with <= 0.0f fade clamp and m_unkB4 < m_unkBC load order."
Still blocking: sched 119, regs 45, bnel 21, size 18.
<!-- techniques:end -->
