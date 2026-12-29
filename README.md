# Rule of Rose — decompilation

A full decompilation of *Rule of Rose* (PlayStation 2, NTSC-U **SLUS-214.48**) into
C++ source, as the basis for a faithful native port (PC first, then PS Vita).

**This repository contains no game code or assets.** Everyone works from files
extracted from their own disc; `disc/`, the generated `asm/`, `assets/`,
`build/` and the Ghidra project are git-ignored.

## Status

The matching build works: splitting the ELF with splat into one file per
original source file and rebuilding it reproduces the game's load image
byte for byte (SHA-1 checked), now with decompiled C++ files linked in.
How to decompile a file: [docs/DECOMPILING.md](docs/DECOMPILING.md). See [notes/PROJECT_STATE.md](notes/PROJECT_STATE.md) for
findings and the roadmap.

| | |
|---|---|
| Matching build | ✅ SHA-1 `fa157dc8…1997` of the load image, with C++ linked in |
| Which figure | The headline is **bytes of game code** below. `report.json` (objdiff) also gives 67 % of *functions* of all code: small functions match first, so counts read higher than bytes |
| Decompiled | 1,147,204 of 1,147,496 bytes of game code (99.97%), byte for byte, in 139 of 139 game files (the rest of their functions still asm); 130 of them also pass a modern 32-bit g++ and clang++, with the PS2 struct layout (`tools/layout_check.py`: 4,713 offset comments checked) (`tools/host_check.py`) for the ports; `tools/progress.py` |
| File split | 341 files ([config/splits.tsv](config/splits.tsv)): 135 game files, the engine middleware (`mw/i3d`, SCE Japan's i3d graphics package; Sony's RX library as its 25 original files in `rx/`, names from a debug build hidden on Arc the Lad's disc) and the SDK split into 180 of its original objects from Suikoden Tactics' linker map (`sdk/<lib>/<object>`); `.text`, `.rodata`, `.data` and `.bss` each split per file |
| Compiler | **ee-gcc 2.96 (SCE), `-Os -G0 -fno-exceptions -fno-strict-aliasing`** for the game ([details](matching/compiler_id/README.md)); the `mw/i3d` library is C built with **ee-gcc 3.2 `-O2`** and that toolchain's own assembler, its asm pieces as raw words (`FILE_TOOLCHAIN` in `tools/configure.py`, `tools/asm_words.py`); Sony's RX library (`rx/`) is C built with ee-gcc 2.96 `-O2` ([notes/RX.md](notes/RX.md)): 75.50 % of the middleware matched so far (92.21 % without the VU0/COP0 code no C produces, `notes/IMPOSSIBLE.md`); Sony's SDK libraries (`sdk/`) are C built with ee-gcc 2.9-991111-01 `-O2` ([notes/SDK_LIBS.md](notes/SDK_LIBS.md)): 40.88 % of the SDK's code matched |
| Functions found by Ghidra | 7,230 |
| Functions with their original name | 1,733 exact (`.gnu.linkonce`) + 111 inferred from vtable overrides + 648 SDK/libc/libgcc functions by signature + 512 from other games' symbol tables, matched byte for byte (`tools/donor_symbols.py`): PoPoLoCrois, Arc the Lad's 2002 debug build (Sony's RX library), Suikoden Tactics, Uo, Ka 2, Driver: Parallel Lines, Chicken Little, Fatal Frame II, Full Spectrum Warrior and TOCA 3 (SN `.sndata`, `tools/sndata.py`), Arc the Lad: End of Darkness; `tools/disc_scan.py` checks a disc |
| Readable by name | 95.8 % of the matched game bytes are in functions with a real name; the rest are still `func_XXXXXXXX` (1.1 %) or `Class::vfunc_NN` (3.1 %) (`tools/named_progress.py`) |
| Native port | runs the whole game on Windows and Linux from your own disc, with optional improvements that are off by default ([port/README.md](port/README.md)): among them a remaster whose textures and models each player makes from their own disc with `port/tools/`; none are in this repository |
| Drafts in the real game | `tools/nm_overlay.py` boots NON_MATCHING drafts in PCSX2 (drafts after `.bss`, original entry jumps to them); 2026-12-13 run of all drafts, booted to the end of the intro: 55 ran without breaking the boot, 15 break it, 311 are not called before the title screen (`tools/nm_boot.py`, list in `notes/BOOT_TEST.md`) |
| Readability debt | matched code still has 12 raw-offset field accesses, 6 bad declarations and 0 permuter leftovers (counted more strictly since 2026-12-13: statement by statement, more offset forms, the PS2 layout strides, `(...)` prototypes and declarations that disagree across files); `tools/rules_check.py` lets them only go down, `tools/retype.py` pays offsets down where the header has the member |
| Virtual methods tied to a class only | 651 (`Class::vfunc_NN`) |
| Parameter types applied | 1,267 functions (demangler validated against Ghidra's GCC2 one: 1,160/1,160 equivalent) |
| C++ classes / vtables | 289 / 284, hierarchy in [notes/class_hierarchy.txt](notes/class_hierarchy.txt) |
| Functions tied to an original source file | 529, over 72 files ([notes/object_layout.txt](notes/object_layout.txt)) |

## How this is made

Most of the code is written by AI agents (Claude Code as coordinator; Codex,
Gemini through Antigravity and OpenCode as workers, `AGENTS.md`), each in
its own git worktree. Nothing an agent says counts: a function is matched
only when `tools/match.py` finds identical bytes and relocations, and
`tools/merge_worker.sh` re-checks every merged commit (the file and every
file including a touched header, the readability rules, a modern g++ and
clang++, then the full build's SHA-1) before it reaches `main`. Which
worker and model made each merged commit is in `refs/notes/worker`
(`git fetch origin refs/notes/worker:refs/notes/worker`, then
`git log --notes=worker`). The owner decides what is worked on and runs the
matching build with the ELF from the owner's own disc; GitHub runs only the
checks that need no game data
(`.github/workflows/checks.yml`). The scripts that drive the agents' terminals
are kept out of this repository.

## Setup

Requirements: Docker (Apple Silicon: enable Rosetta emulation in Docker
Desktop), Python 3, Ghidra 12.1.4 + JDK 21, and the
[ghidra-emotionengine-reloaded](https://github.com/chaoticgd/ghidra-emotionengine-reloaded)
extension (it handles EE-specific instructions such as MMI and VU0 macro mode).

Copy `SLUS_214.48` from your disc into `disc/` first.

### Matching build

Everything runs inside the shared `ror-build` image (all EE-GCC 2.9x builds,
binutils, splat), through `tools/dock`:

```bash
docker build --platform linux/amd64 -t ror-build docker/
tools/dock python3 tools/configure.py   # extract the target image, split with splat, write build.ninja
tools/dock ninja                        # assemble/compile, link, verify SHA-1 (creates build/ok)
```

The first build takes a few minutes under emulation; later builds only redo
what changed.

To re-derive symbols and file boundaries (after a build, since they read
`asm/` and the linker map):

```bash
python3 tools/sce_symbols.py                     # SDK names by signature
python3 tools/ror_symbols.py                     # all symbols
tools/.venv/bin/python tools/split_files.py      # config/splits.tsv
tools/dock python3 tools/configure.py && tools/dock ninja
```

 When the SHA-1 doesn't
match, `tools/.venv/bin/python tools/first_diff.py` lists the differing
regions and the symbols they fall in.

### Host tools

```bash
python3 -m venv tools/.venv
tools/.venv/bin/pip install -r requirements.txt
```

### Ghidra

```bash
brew install ghidra            # pulls openjdk@21 too
```

The extension has no release for Ghidra 12.1.4 yet (v2.1.37 stops at 12.1.3),
so build it against your install:

```bash
git clone --branch v2.1.37 https://github.com/chaoticgd/ghidra-emotionengine-reloaded.git
cd ghidra-emotionengine-reloaded
export GHIDRA_INSTALL_DIR=/opt/homebrew/opt/ghidra/libexec
export JAVA_HOME=/opt/homebrew/opt/openjdk@21/libexec/openjdk.jdk/Contents/Home
$GHIDRA_INSTALL_DIR/support/gradle/gradlew buildExtension -x test
unzip dist/*.zip -d ~/Library/ghidra/ghidra_12.1.4_PUBLIC/Extensions/
```

Then build the project:

```bash
tools/ghidra_setup.sh
```

That regenerates `symbols/`, imports the ELF as `r5900:LE:32:default` into
`ghidra/RuleOfRose.gpr`, applies the recovered symbols, runs auto-analysis and
tags functions with their source files (about a minute). Open the project with
`ghidraRun`.

## Layout

| Path | Contents |
|---|---|
| `tools/configure.py` | Generates `config/SLUS_214.48.yaml` from the ELF, runs splat, writes `build.ninja` |
| `tools/dock` | Runs a command inside the `ror-build` image |
| `tools/first_diff.py` | Where the built image differs from the original, by symbol |
| `tools/match.py` | Compiles one `src/` file and compares each function and data section with the game |
| `tools/progress.py` | Decompilation progress by files and bytes (also without hand-written VU0/COP0 code) |
| `tools/progress_map.py` | The same figures as a treemap page (`build/progress_map.html`): a cell per function, a block per file |
| `tools/attempt.py` | One compact try at a function for agents: a try budget, repeated code refused, a short diff |
| `tools/impossible.py` | Functions no C produces (VU0 macro, COP0): `notes/IMPOSSIBLE.md`, skipped by the queues |
| `tools/hard.py` | `notes/HARD.md`: functions that stopped workers, closest first |
| `tools/health.py` | Per-file health of the tools (m2c drafts, auto_m2c builds, Sektor preparation), in the panel |
| `tools/m2c_ctx.py` | A typed m2c context per file from its headers: drafts with `p->m_field` instead of offsets |
| `tools/includers_check.py` | Before a commit: every file including a changed header still matches |
| `tools/neighbors.py` | Matched functions alike (not identical) to a pending one: their C++ goes into the scratch file as a hint |
| `tools/router.py` | Difficulty of each pending function from our own outcomes (held-out AUC 0.77); `backlog.py --tier` |
| `tools/shape_perm.py` | Triborg, the shape-guided permuter: the moves `tools/shapes.py` points at for a near miss, callee declarations and headers included, in a best-first search (`shape_perm_queue.py` runs it over the near misses, `shape_perm_bench.py` replays matches from history) |
| `tools/oracle.py` | Does a near miss behave like the game? Both run in an emulated MIPS64 on the same random inputs |
| `src/`, `include/ror.h` | Decompiled C++ (compiled from `src/` so `__FILE__` matches) and shared definitions |
| `tools/split_files.py` | Infers where each original file starts in `.text`/`.rodata` → `config/splits.tsv` |
| `tools/sce_symbols.py` | Names SDK functions with PS2Recomp's signature database (downloaded to `build/cache`, GPL, not committed) |
| `tools/export_recomp.py` | Function map (8,963 functions from the matching ELF, real names where known) and config for the PS2Recomp static recompiler, into `build/recomp/` |
| `tools/host_check.py` | Checks every source with a modern g++ and clang++ for a 32-bit PC (`TARGET_PC`), against `config/host_check.tsv` |
| `tools/layout_check.py` | Checks every `// +0xNN` offset comment on a member against the offset g++ and clang++ `-m32` give it (`--ps2`: ee-gcc 2.96), so a PC layout drift fails CI |
| `config/` | splat config (generated), `splits.tsv` (generated file boundaries), `splits_manual.tsv` (hand-made boundaries/names with evidence), manual symbol overrides, extra linker script |
| `docker/` | Shared build image: all EE-GCC 2.9x builds, binutils, splat; `ee-cc` compiler front end |
| `include/` | splat's assembler macros and `INCLUDE_ASM` header |
| `tools/ror_symbols.py` | Extracts symbols from the ELF: GCC2 demangling, RTTI hierarchy, vtable name propagation, source-path strings |
| `tools/ghidra_setup.sh` | One-shot headless Ghidra project build |
| `ghidra_scripts/ImportRoRSymbols.java` | Applies `symbols/ghidra_symbols.tsv` (classes, names, parameter types with explicit `this`, typed vtables); never overwrites names or signatures set by hand |
| `ghidra_scripts/TagSourceFiles.java` | Tags functions that reference assert source paths; writes `symbols/function_sources.tsv` |
| `tools/disasm.py` | R5900 disassembly of any function by name or address (GNU as syntax, for decomp.me) |
| `tools/compiler_id.py` | Compiles the test kit with every compiler/flag set and scores it against the game |
| `matching/compiler_id/` | Compiler-identification kit and result |
| `symbols/ghidra_symbols.tsv` | All recovered symbols, with provenance |
| `symbols/symbol_addrs.txt` | Same, in splat format (GCC2-mangled names) |
| `symbols/sce_symbols.tsv` | SDK functions matched by signature (address, library, name, size) |
| `notes/` | Findings, class hierarchy, object-file order |

## Symbol provenance

- `linkonce` — exact original (mangled) name from the ELF section table.
- `vtable-override` — a slot overriding a named slot in a parent or child
  class, so it has the same method name; its mangled name is derived from
  the overridden method's. Very reliable, not guaranteed: check the
  signature when decompiling.
- `vtable-slot` — unnamed virtual method; only the class is known.
- `shared-stub` — a function used at several vtable slot indexes
  (`__pure_virtual`); excluded from name propagation.
- `rtti-helper` — libgcc `__rtti_*` helpers, identified by how `__tf`
  functions call them.
- `sce-sdb` — SDK, libc or libgcc function whose masked bytes match a
  signature in PS2Recomp's database.

## License

Our own work in this repository (source code, tools, notes and derived
symbol data) is under the [MIT License](LICENSE). It covers nothing of the
game itself: Rule of Rose and its code, data and assets belong to their
owners, and none of them is in this repository (each contributor extracts
the executable from their own disc).

`src/third_party/newlib/` holds original newlib source files, each under its
own permissive licence (`COPYING.NEWLIB` there): the SDK's C and maths
libraries were built from them.
