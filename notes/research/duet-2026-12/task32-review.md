# Task 32 addendum: near misses, the merge path, and the guides

The ideas are ranked by expected gain. They come from `notes/HARD.md` at `e3f313a4` (297 functions: 129 `sched`, 47 `regs`, 25 `size`, 19 `bnel` blockers), `tools/shape_perm.py` and `tools/permute.py`, and from the merge and rename work in tasks 25-32. ee-gcc 3.2 isn't in this container, so the `mw/i3d` points are untested hypotheses with the experiment that would settle each one.

## 1. Closest NON_MATCHING attempts

### The pattern worth most: 11 i3d functions, one blocker, 2 edits each

The functions are `func_00223A68`, `00223B88`, `00223C10`, `00223CC0`, `00224878`, `002248C0`, `00224900`, `00224948`, `00224998`, `002249E0` and `00224AD8`. All have the same blocker: "count load precedes the tail store". Each appends a command and then does `tail->m_next = cmd; state->m_tail = cmd; state->m_unk24++`. Our build loads `m_unk24` before the two stores, and the game loads it after them.

- **What it suggests.** In the game, the count load had to wait for one of the stores, so gcc could not tell the two apart.
- **Already ruled out.** The drafts already do every access through `__builtin_memcpy` (`func_00224878`), so "make the store char-typed" didn't change the schedule.
- **Cheap diagnostics on one function, in order:**
  1. Compile with `-fno-strict-aliasing`. i3d builds with `-O2` and no such flag, so type-based aliasing is on. If the load moves after the stores, the original's field types conflict. Then retype `m_next`, `m_tail` or `m_unk24` (for example the SCE habit of `u_int` for pointers in packet structs) and drop the flag.
  2. If (1) changes nothing, compile with `-fno-schedule-insns2`. If the order then matches, it is the second scheduler, and source order or base expressions are the lever.
  3. Reach the count through a different base than the tail, for example `draw->m_unkE0->m_unk24` or a second `I3dPacketState *` read from the draw. gcc can't prove two different bases apart, so the load stays after the stores.
- **Why it ranks first.** One fix probably lands all 11, and likely the other "sched" i3d rows that have a store and a load next to each other (`func_0021A558`, `0021B5A0`, `0021E690`).

### Game code (ee-gcc 2.96), closest first

| edits | function | blocker | what to try |
|---:|---|---|---|
| 1 | `unk/0020ED9C` `func_002107AC` | `arg0<<2` CSE'd across the `arg1 != 1` branches | `break_cse_index` exists. Recompute the shift in each branch from a copy declared inside it (`int k = arg0;`), or write it as `arg0 * 4` in one branch only. |
| 2 | `game/gamman` `func_001C6C38` | `flags & 0x2000` in `$v1`, not `$v0` | A `regs` pin on the tested temp. Also try `(flags >> 13) & 1` and a `bool` local (both families exist). |
| 2 | `game/gamman` `func_001CB520`, `func_001CB57C` | the quadword is loaded before the destination address is formed | Form the destination pointer in a local before the load (`u_long128 *dst = &...; *dst = *src;`). This is the "address-form" pattern below. |
| 2 | `mag/maglifebwnctrl` `func_0012AB20` | exact size and relocations, two stores swapped | `rotate_stores` or `permute_stores3` on the last two writes. Writing them through a struct copy may also do it. |
| 2 | `mag/maglifemenusp` `processPad__19MagLifeMenuSpecial2RC6BedPad` | `mfhi`/`negu` for the middle digit in `a3`, not `a1` | The draft pins `$7`/`$8`/`$6`. Drop the `$7` pin and compute the digits in the order hundreds, units, tens. |
| 2 | `mnu/mnudlg` `func_001A2B14` | `addiu step=1` and `lw *cursor` swapped | Put the step constant in a local declared before the cursor read (`name_constants`, `init_moves`). |
| 2 | `msg/msgman` `func_00184F2C` | second-byte load after the pointer advance (offset −1) | Read both bytes before `p++` (`c0 = p[0]; c1 = p[1]; p += 2;`), or the reverse: `*p++` twice. |
| 2 | `unk/Eff0` `func_0016E438`, `func_0016E92C` (5 edits) | `addiu 0x80` vs `addu` order on `m_points[index]` | Address-form pattern (below). |
| 2 | `unk/FshMain` `func_00156620` | a word store and a byte store swapped | `rotate_stores`. Writing the byte first through a `char *` alias may also do it. |
| 2 | `unk/GrgMain` `func_00153E40` | `sb m_unk234=1` placement | Same as above. |
| 2 | `unk/MnuPBook` `func_00193A1C`, `func_00195A34` | matrix pointer store and buffer address; `count - 2` before the `count > 0` test | Address-form pattern. For the second, write `int n = count - 2;` before the `if`. |
| 3 | `snd/sndman` `func_0017FA90` (and `func_0017FAC4`, 6) | game is 4 to 8 bytes larger: redundant `daddu x,y,zero` in the `beqz` delay slot | A 64-bit copy: ee-gcc 2.96 emits `daddu ,,zero` to move a `long`/`u_long`/`long long` value. Make the copied local `unsigned long` (64-bit on EE) or pass it through `u_long128`/`u_long`. That is a "widen temp" move, which Triborg lacks. |
| 3 | `unk/mnuBase` `func_00191DC8` | `D_0029BB70[arg1]` `hi16` load before the `jal` | Load the entry into a local before the call (`global_ptrs` exists). Try `extern ... D_0029BB70[]` vs a pointer declaration. |
| 3 | `unk/TskDamage` `func_001FAE14`, `unk/ClrMain` `func_0014F360` | `v1`/`v0`, `s1` allocation | A `pin`, then `uncse`. |
| 4 | `game/gamtrg` `func_001D9908` | two stores ahead of the run of stores | `move_stmts` on the last two. |
| 4 | `mag/maglifetest` `MagLifeNoise__vfunc_06` | zero stores after the `q` stores | `init_moves`. Sektor already reached 20, so `build/perm_off/.../output-20-1` is the start. |
| 5 | `mag/maglifefadekey` `MagLifeFader__vfunc_02` | next/−1 constants swapped | `const_pins`. Sektor reached 25. |
| 9-12 | `mnu/mnusvld` `func_001A5584`, `game/gamman` `func_001C65E8` | `&arg0->m_max[1]` built as `addiu 0x24` vs `addiu+addu`; `D_006FE6A0[idx]` base+offset folded once | Address-form pattern. |

### Repeating pattern, and a new Triborg family: address forms

At least 8 game rows above come down to the order in which ee-gcc builds `base + offsetof(member) + index * size`:
- `Eff0` `func_0016E438` and `func_0016E92C`
- `EffBg1__vfunc_02`
- `BdsMain` `func_0014A450`
- `gamman` `func_001CB520`, `func_001CB57C` and `func_001C65E8`
- `mnusvld` `func_001A5584`

`permute.py`'s `subscripts` only swaps `A[B]` and `*(A + B)`, and `break_cse_index` only casts the index. Neither reorders the offset and the index. Proposed family `addr_forms` (category `expr`, affinity 3 with `S-addu-order`, 1.5 with `S-store-order`). For each `X->m[i]` or `&X->m[i]` it would generate:
- `(&X->m[0])[i]`
- `*(T *)((char *)X + offsetof(S, m) + i * sizeof(T))`
- `*(T *)((char *)X + i * sizeof(T) + offsetof(S, m))`
- `T *m = X->m;` hoisted before its first use, with `m[i]` in place

and for a global array `D[i].f`, `(&D[0] + i)->f` and `(&D[i])->f`.

## 2. The merge path

1. **Union merge for the symbol list.** `config/symbol_addrs_manual.txt` is append-only, but two series appending at its end conflict on every cherry-pick and `git am`. `merge_worker.sh` resolves only `rules_check.tsv` and aborts on this. Add `config/symbol_addrs_manual.txt merge=union` to `.gitattributes`. Have `configure.py` (or `rules_check.py`) refuse a duplicate address or name, the one thing union can get wrong.
2. **A rename check tool.** A rename-only series can be checked without a full build per commit: build the base `.s` once in both modes, apply the address-keyed rename map (old `symbol_addrs` vs new) to them, and compare with each commit's `.s`. Here a whole-tree build of both modes takes about 17 s, and each commit's comparison about a minute. It caught a rename that made g++ emit a linkonce copy of an inline constructor (`__14MagLifeBwnCtrl`) before any build ran.

   A `tools/rename_check.py BASE..HEAD` in the repo would let workers and CC do the same.
3. **Patches that carry their base.** Deliver patches with `git format-patch --base=<commit>` and apply them with `git am -3`. When main moves between delivery and merge (it did for steps 8 and 9), `-3` falls back to a three-way merge on `rules_check.tsv` and the symbol list instead of rejecting the whole series.
4. **host_check without docker.** `host_check.py` and `layout_check.py` call `docker run ... ror-host`. In a container that already has `g++ -m32`/`clang++`, a `--local` flag (or `ROR_NO_DOCKER=1`) that runs the same script without docker would let every worker run the same check CC runs. A small `docker` shim does that here today.
5. **Duplicate declarations of renamed functions.** When a function is renamed, every `extern` declaration of it across files moves too. `rules_check` counts a type mismatch between them as debt. `merge_worker.sh` could run `rules_check` on every file that names a renamed symbol, not only on the touched ones, so a stale declaration in an untouched file is caught at merge.

## 3. Gaps in docs/DECOMPILING.md and AGENTS.md

1. **"4. Name it" has no evidence rules.** It says where names go, not when a name is allowed. Add the ladder used in tasks 31-32:
   - a `linkonce` or other exact symbol
   - an assert or debug string
   - the same vtable slot as an already-named base slot, with the same signature (note that ee-gcc vtables have 8-byte entries after an 8-byte head)
   - a constructor that takes only `this` and stores its own class's `_vt$`
   - a one-line wrapper of a named function

   Then: put the evidence in the commit message, and mark names that are ours (`// name: <who> <date>`).
2. **Recipes that hit every renamer:**
   - An `extern "C"` definition is renamed by giving it the mangled name directly (`processPad__15MagLifeMenuItemRC6BedPad`). A `BedPad *` parameter stands for `const BedPad &`, which is passed the same way.
   - A C++ constructor bound with `asm("func_...")` loses the label when its class name is the game's. It keeps a label (with the new name) when the source struct has another name (`MagMenuSp1`, `mnuBase`).
   - Don't give an `extern "C"` function the mangled name of an inline constructor the same file uses (`new (self) X()`): g++ then emits a linkonce copy.
   - Hand-written destructors stay `X__vfunc_01` unless an alias is acceptable, because `rules_check` counts `asm()` aliases.
3. **How to verify a rename-only series** (section 2.2 above), so nobody needs a full build per rename.
4. **AGENTS.md:**
   - One line that names need evidence and the commit says which.
   - One line that `INCLUDE_ASM` renames need a reconfigure (already in DECOMPILING §4, but workers read AGENTS.md first).
   - A pointer to `notes/HARD.md`'s blocker classes and to the Triborg families that fit each class (the `AFFINITY` table in `tools/shape_perm.py`), so workers start from the right moves.
5. **i3d's flags and their consequence.** `mw/i3d` is C on ee-gcc 3.2 `-O2` with strict aliasing on. That makes field types part of what the schedule depends on, unlike the game's C++ with `-fno-strict-aliasing`. One sentence in DECOMPILING's toolchain section would point i3d workers at types, not only statement order.
