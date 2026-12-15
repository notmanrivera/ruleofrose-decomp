# Triborg: a permuter guided by the shapes catalog (2026-12-15)

Triborg = `tools/shape_perm.py` (with `tools/shape_perm_queue.py` for the
near-miss queue and `tools/shape_perm_bench.py` for measuring). Compared
here with Cyrax = `tools/permute.py` and Smoke = cpp_permuter via
`tools/cpp_perm.py` (R23, R28). Sektor (`tools/perm_official.py`) is retired
and was not measured.

## Summary

- On 115 functions that were matched in this repo's history, with the fix
  undone (start 1 to 12 edits off) and 400 compiles each, Triborg recovered
  the exact match for **30**, Cyrax for **19** (either of two seeds; 18 and
  17 per seed), Smoke for **17**. All three together: 41.
- On the 58 functions I never looked at while writing the moves (held-out,
  see "Honesty" below): Triborg 12, Cyrax 9, Smoke 8; together 19.
- Triborg needs fewer compiles when it finds one: median 12 (Cyrax 29 and
  17 for the two seeds, Smoke 43).
- 12 of Triborg's 30 finds change a callee's declaration (return type or
  `throw()`), which Smoke cannot do and Cyrax only does for `throw()` in
  the .cpp. 4 rewrite a `T *self` function as a member function.
- The ablations split the credit: without the declaration moves Triborg
  recovers 19; without the shapes guide it still recovers 31 but needs
  more compiles (within 50 compiles: 21 instead of 27). The move set finds
  more; the guide finds it sooner.
- Smoke finds 8 that neither of the others finds (statement moves over a
  distance, a local inlined into two calls, a different pinning of floats).
  The permuters are complementary: run Triborg first and Smoke on what it
  leaves.

## How it works

`tools/shape_perm.py <file> <function>` starts from the function's
NON_MATCHING attempt (or `build/work`'s best version when there is one) and
searches for the exact match:

1. **Moves.** 40 body move generators and 4 declaration moves, in 16
   families. Body moves include 25 of Cyrax's 26 rewrites (imported from
   `tools/permute.py`, not copied; its `nothrows` is replaced by the
   declaration move) and new ones: goto-shaped loops, ternary/if forms,
   zero tests, bool locals, tail calls, undoing a CSE, caching a global's
   address, moving an initialiser, local and parameter types, `const`
   removal, case order, a stored constant from a pinned register
   (`register int perm_kN PS2_REG("$r") = K;`, and a float version), and a
   free function taking `T *self` rewritten as a constructor or method of
   `struct perm_M_<fn> : T` with the function's asm label. Declaration
   moves edit every declaration site of a callee, in the .cpp and in any
   header it includes: `throw()`/ASM_NOTHROW on or off, return type (void,
   int, long long, narrower), one parameter's type, and "every callee whose
   result goes unused returns void" as one move (m2c drafts declare them
   all int).
2. **Guide.** Each new best is diffed against the target and read with
   `tools/shapes.py` (task 21). Each shape has an affinity for each move
   family (`AFFINITY`, from the catalog's "Fix" lines and R23's dataset,
   by hand). A `-g` compile of the same code (checked identical) maps the
   differing instructions to source lines; moves touching those lines get
   a bonus.
3. **Search.** Best-first: priority = parent's edits + 1 per move since the
   last gain − the move's bonus. Neutral and slightly worse children are
   expanded too (fixes of two changes that only help together); children
   are deduped by source and by compiled function. One compile in four
   goes to the start's own single moves, so an early small gain does not
   hide the start's other moves (greedy lock-in; this was how Cyrax's
   restarts beat it on two functions).
4. **Lines.** Moves that add or remove lines get `#line` directives before
   each ASSERT and after the function, so `__LINE__` stays the build's.
5. **Result.** Only an exact match counts. With the game backend the match
   is confirmed by match.py's compare (bytes and relocations); the source
   goes to `build/work/<file>/<fn>.shape.cpp` and every changed file as
   `build/work/<file>/<fn>.shape.patch`. Nothing in `src/` is changed by
   `shape_perm.py` itself.

Header moves compile one at a time against the match server (its mirror of
the headers is synced before and after), body moves in parallel.

## The bench

`tools/shape_perm_bench.py list` finds every commit `<file>: <function>`
that turned a NON_MATCHING attempt into a definition: 175 in history at
e2d222c7. For each, the parent's tree (src/, include/) with the attempt
spliced in is the start, and the commit's own compile of the function is
the target: a matched function compiles to the game's bytes, so no game
data is needed. 115 of the 175 start between 1 and 12 edits off (13 start
at 0, 33 above 12, 14 do not compile or have no attempt). Edits are
work.py's measure (instruction differences after normalising labels and
jump tables).

Every permuter gets the same start, the same target and 400 compiles. "Found"
means the exact function (edits 0). Compiles count everything the search
compiles, Triborg's `-g` line-map compiles included; Smoke's count includes
candidates that did not compile. Cyrax runs as its policy in the same
harness (`CyraxSearch`: all single rewrites, then random chains of 1 to 3,
reset to the best after 300 without gain), without the weights Cyrax learns
in `build/workers/cyrax-stats.tsv`, which this checkout does not have.
Smoke is the real cpp_permuter (CriminalRETeam/cpp_permuter at 59a4fea,
built here) with `tools/cpp_perm.py`'s pass weights and its object scorer
`tools/cpp_perm_score.py`; its best output is then scored like the others.
INCLUDE_ASM files are empty stubs in this harness (no game asm here), which
only removes the other functions from the object.

### Honesty

I added moves after looking at failures, so the numbers are split:

- **dev** (53 pairs, commit hash starting 0-7): I looked at failures here
  and added `const_pins` (from 177ee7276a), `float_const_pins` (15fa5d91bd),
  `unused_results` (2e86eed7fb) and the root share (4cf3d00961).
- **held-out** (58 pairs, 8-f, minus the 4 below): not looked at before the
  final run.
- **seen** (4 pairs): `member_fns` came from 12bb0a7d6f (dev) and four
  failures I had looked at before defining the split (ba769044cd,
  bb237e1738, cec648837e, ea71cea89a). Triborg finds 3 of them; they are
  in "all" but not in "held-out".

## Results (budget 400 compiles, starts 1-12 edits)

| | all 115 | dev 53 | held-out 58 | median compiles to find |
|---|---|---|---|---|
| Triborg | **30** | 15 | **12** | 12 |
| Triborg, first version (no const/float pins, unused results, root share) | 26 | 11 | 12 | 14 |
| Cyrax, seed 0 | 18 | 10 | 8 | 29 |
| Cyrax, seed 1 | 17 | 9 | 8 | 17 |
| Cyrax, either seed | 19 | 10 | 9 | |
| Smoke | 17 | 9 | 8 | 43 |
| any of them | 41 | 19 | 19 | |

Total edits left over the 115 (from 544 at the start): Triborg 345, Smoke
407, Cyrax 419 and 424.

By distance at the start (pairs; Triborg / Cyrax either seed / Smoke):

| start edits | pairs | Triborg | Cyrax | Smoke |
|---|---|---|---|---|
| 1-2 | 37 | 13 | 7 | 2 |
| 3-5 | 37 | 7 | 4 | 5 |
| 6-8 | 22 | 7 | 5 | 8 |
| 9-12 | 19 | 3 | 3 | 2 |

### Ablations: what the guide and the declaration moves are worth

Same bench, Triborg with parts switched off (`--policy noguide`: moves by
family prior only, no shapes and no line map; `--policy nodecl`: no
declaration or header moves):

| | recovered | dev | held-out | median compiles | total edits left |
|---|---|---|---|---|---|
| Triborg | 30 | 15 | 12 | 12 | 345 |
| without the guide | 31 | 15 | 13 | 17 | 342 |
| without declaration moves | 19 | 10 | 6 | 12 | 366 |

Recovered within a smaller budget (all 115):

| compiles | 25 | 50 | 100 | 200 | 400 |
|---|---|---|---|---|---|
| Triborg | 22 | 27 | 30 | 30 | 30 |
| without the guide | 19 | 21 | 29 | 30 | 31 |
| without declaration moves | 15 | 16 | 18 | 18 | 19 |
| Cyrax seed 0 / seed 1 | 9 / 9 | 11 / 12 | 15 / 15 | 18 / 17 | 18 / 17 |
| Smoke | 6 | 12 | 14 | 14 | 17 |

So the shapes guide does not find more matches at 400 compiles; it finds
them sooner (on the 30 both versions recover: 607 compiles in all instead
of 1000, median 12 instead of 17; at 50 compiles 27 against 21). What
finds more is the move set: without the declaration and header moves
Triborg drops to 19, Cyrax's level, losing all 12 of its declaration
finds. The one function the unguided and no-declaration runs recover and
the full one does not (af96429902) is the pin chain Cyrax also finds.

### What found what

Triborg's 30 finds by the moves of the match: return type of a callee 7
(one with an early return), `throw()` on a callee 5 (one with an inlined
call), register pins 6 (one with a swap), early/shared returns 5, member
rewrite 4, statement order 2, a temporary 1.

- **Only Triborg (13):** 7 return-type changes on callees (two of them
  "void on every unused result", one with an early return), which Cyrax
  and Smoke cannot express; the 4 member rewrites; a pinned constant
  (177ee7276a); an undone CSE (79695a667f).
- **Triborg and Cyrax, not Smoke (9):** among them the four `throw()`
  fixes Cyrax also finds, which take Cyrax 5 to 123 compiles and Triborg 4
  to 12; pins; shared returns.
- **Triborg and Smoke, not Cyrax (1):** an initialiser moved (811f662ac1).
- **Only Cyrax (2):** af96429902 (a pin chain in 41 and 57 compiles) and
  c4d7f1ebaf (`extracts` in 117, seed 0 only). Both are moves Triborg has;
  its order did not reach that combination in 400 compiles. Cyrax's random
  chains are a different sample of the same space.
- **Only Smoke (8):** 286b41ac18 (a local used twice inlined into both
  calls), 7d78b8cfe3 (nine stores reordered at a distance), 32dc612a2d (a
  float parameter copied into a pinned local: Smoke found its own
  arrangement), 775b427d9c, and four held-out ones. Smoke's `move_stmt`,
  `inline_local` and `reuse_local` reach further than Triborg's adjacent
  swaps.
- **Smoke and Cyrax, not Triborg (1):** ddb975ca58.

### What none of them finds (74 of 115)

From the dev failures I read: string or rodata changes with the fix (an
ASSERT message changed: 12e58171ef, 18fe85c97e), a do/while(0) grouping
(191e1eb80e), large rewrites (33145598e6), assignment used as an
expression with a cast (28e85b7859), address arithmetic instead of
`&a[i]` (4888d71b40), a goto into a loop's test with a bool flag
(3e56ec9aad), a pinned `$3` with a ternary turned into an if
(2f48666912). Most need two or three coordinated changes of kinds no
permuter has.

## Verdict

Triborg finds more of the history's matches than Cyrax or Smoke, with
fewer compiles. The gain in matches comes from moves the others cannot
write (declarations and the member/constructor form, which the catalog and
R23 pointed at); the shapes guide itself only makes the search faster,
which is worth having on the real queue but is not a new capability. It is not a replacement for Smoke, which finds a different 8. The
held-out gain over Cyrax is smaller (12 vs 9) than on the dev half
(15 vs 10), as expected after tuning on dev. The bench's target is our own
compile, so what the game backend adds (relocations, real __FILE__ data)
is not measured here; the queue run on the real near misses is the test
that counts.

Next steps that the bench points at: a long-distance statement move (Smoke's
`move_stmt`), inlining a local into all its uses, and running the queue's
leftovers through Smoke with Triborg's best as the base.

## Reproduce

```sh
tools/.venv/Scripts/python.exe tools/shape_perm_bench.py list > pairs.tsv
tools/.venv/Scripts/python.exe tools/shape_perm_bench.py prepare pairs.tsv --out build/sp_bench
tools/.venv/Scripts/python.exe tools/shape_perm_bench.py run build/sp_bench --policy shape --policy cyrax --budget 400 --out r400.jsonl
CPP_PERMUTER=build/cpp_permuter/cpp_permuter.bin tools/.venv/Scripts/python.exe tools/shape_perm_bench.py run build/sp_bench --policy smoke --budget 400 --out r400.jsonl
```

The local backend needs `ee-cc` (docker/ee-cc) on PATH: on Windows, run
the bench inside the build container. It took about 3 hours on 4 cores for
all policies.

## Game backend fix (2026-12-15, on main b67e0939)

The first real run (`tools/shape_perm.py unk/0020ED9C func_002107AC`)
stopped at the first compile: the game backend had never run, because the
bench drives the local backend only. An audit of the whole game path
against match.py's own `--diff` report (match.compare run with its ROM,
link map and object swapped for toy compiles) found three differences
from what the bench fed in, all fixed:

- the key of a variant hashed `Insn.full()` tuples (the crash);
- past the game's size match.py prints the next function's code in the
  game column, which read as part of the game listing;
- our calls carry relocation labels (names) and the game's addresses, so
  every call read as a wrong callee and as a hot line.

The start is now the closest of work.py's best file, its scratch file and
the attempt in src/ (a stale or broken best was the start before).
`tests/test_tools.py` drives `GameTarget.evaluate` with three reports
match.py wrote; all fail on b67e0939.

To check the game path end to end without the ELF, the 30 bench pairs
Triborg solved were rerun through `GameTarget` with a stand-in game: the
after-tree compile, linked at a fixed address, its undefined symbols given
addresses, the asm/nonmatchings file disassembled from it. All 30 reached
MATCH; after `git apply` of Triborg's patch the function matched in all 30
and the whole object in 28 (the other two historic commits also moved
data into C, so .rodata differs; that part is not Triborg's).
