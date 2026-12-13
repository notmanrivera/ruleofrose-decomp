# Applying Duet's proposed names (brief for a worker)

Source: `notes/research/duet-2026-12/task2-symbols-vfunc.tsv` (426 rows) and
`task2-symbols-func.tsv` (108), evidence in `report.md` section 2 (vtable slot
meaning per class family) and 4. Unreviewed proposals: check each body before
renaming.

Order: vfunc rows with confidence `high` first, one source file per commit,
then func_ rows `high`, then `medium` only where the cited body agrees.

Per file:
1. Rename the placeholder in C++ to the proposed method, the way already-named
   methods are written in this repo (member function of the class in its
   header, GCC2 mangled name; destructors `_$_<len><Class>`), following
   docs/DECOMPILING.md (mangled names, section near "GCC2-mangled").
2. Put the mangled name at the address in `config/symbol_addrs_manual.txt`
   (replacing the placeholder entry if any), comment `// name: Duet 2026-12 (slot N of <family>)`.
3. Update every caller and declaration (one declaration per symbol).
4. `tools/configure.py`, full build: build/ok must stay; then
   `tools/rules_check.py` and `tools/host_check.py` (no worse).
5. Commit `<file>: names from Duet's vtable map (N methods)`.

Settled 2026-12-13: `TskMsgMan__vfunc_04` is `exec(int, int, void *)`, like
every CmnITask slot 4 (exact linkonce `exec__11PLScenePlayiiPv`): rename it.

Skip for now (open questions): anything in `mag/maglifetest` / `mag/maglifewindow` near 0x1308BC,
EmyMain slot 7, TskBGLoadArea/TskBGLoadMap slot 7, `X__vfunc_136`.
A row whose body disagrees with the proposal: leave it, list it in the commit
message as `Rejected: <address> <reason>`.
Report `tools/named_progress.py` before and after.

The 0x1308BC boundary stays: MagLifeWindow's virtuals are all inline
(linkonce vtable, processPad, __tf), so the out-of-line constructor can sit in
any file that uses it; nothing places it in maglifewindow.
