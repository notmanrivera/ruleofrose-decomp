#!/bin/sh
# Take a worker's verified commits into the main checkout's branch.
#
#   tools/merge_worker.sh <name>          # worktree ../ror-wt-<name>, branch wt/<name>
#   tools/merge_worker.sh <name> --check  # verify only, change nothing
#   tools/merge_worker.sh <name> --defer  # full build after returning (see 3)
#
# 1. Lists the worker's commits not yet in the current branch (by patch, so
#    commits already cherry-picked are skipped) and refuses any that touch
#    something other than src/**.cpp, src/**.h, include/**.h, docs/**.md,
#    config/rules_check.tsv (whose baselines may only go down) or
#    config/symbol_addrs_manual.txt (renames: the asm is split again, see 3);
#    a header change also checks every .cpp that includes it.
#    Commits that add inline assembly statements with instructions in them
#    are refused too: a function must be C++ to count. Empty barriers
#    (asm volatile("" ::: "memory")), register hints (register int x
#    asm("$6")) and symbol aliases (... asm("D_002B8DE8")) are fine.
# 2. Runs tools/match.py on every touched file (here, with this checkout's
#    compile server), on the file as committed (a worker's uncommitted edits are not what is
#    merged); all must report a matching object (functions left as
#    INCLUDE_ASM or NON_MATCHING are fine, a mismatching compiled function
#    is not).
# 3. Cherry-picks them, checks the touched files with tools/rules_check.py
#    (no new raw offsets, bad declarations or permuter leftovers in matched code) and tools/host_check.py
#    (no file may have more errors for a PC compiler than its baseline),
#    runs the full build and requires build/ok; on any
#    failure the branch goes back to where it was.
#    With --defer the build runs in the background after the reset (it keeps
#    the merge lock, so the next merge waits for it): the worker gets its next
#    batch at once instead of after the build. match.py already passed, so the
#    build rarely fails; when it does, build/workers/BUILD_FAILED says so,
#    tools/orca/next_batch.sh stops every worker and this script refuses to
#    merge (--check still runs) until it is dealt with.
# 4. Resets the worker's branch to the result (only if its tree is clean),
#    and prints the progress before and after.
set -eu
MAIN="$(cd "$(git -C "$(dirname "$0")" rev-parse --path-format=absolute --git-common-dir)/.." && pwd)"
[ $# -ge 1 ] || { sed -n '4,5p' "$0" | sed 's/^# *//'; exit 2; }
NAME="$1"; shift; CHECK=""; DEFER=""
for a in "$@"; do case $a in --check) CHECK=--check ;; --defer) DEFER=1 ;; *) echo "unknown option $a"; exit 2 ;; esac; done
WT="$(dirname "$MAIN")/ror-wt-$NAME"
PY="$MAIN/tools/.venv/Scripts/python.exe"
[ -x "$PY" ] || PY="$MAIN/tools/.venv/bin/python"
[ -d "$WT" ] || { echo "no worktree $WT"; exit 1; }
cd "$MAIN"
# Only paths that change what the build or the checks see: an edit to notes/,
# docs/ or a tool the build does not run is no reason to stop every merge.
dirty() { [ -n "$(git status --porcelain --untracked-files=no -- src include config symbols \
  tools/configure.py tools/split_files.py tools/match.py tools/rules_check.py tools/host_check.py \
  tools/layout_check.py tools/includers_check.py docker)" ]; }
# The coordinator may be editing the main checkout (better in a worktree of
# its own): wait up to an hour for it to commit instead of failing the loop.
if [ "$CHECK" != "--check" ] && dirty; then
  echo "$MAIN has uncommitted changes: waiting for them to be committed"
  i=0; while dirty; do i=$((i + 1)); [ $i -le 120 ] || { echo "still uncommitted after an hour"; exit 1; }; sleep 30; done
fi
if [ "$CHECK" != "--check" ]; then
  # One merge+build at a time: two at once share build/, and a failing one's
  # reset would drop the other's cherry-picks. The lock says who holds it.
  L="$MAIN/build/workers/merge.lock"; mkdir -p "$MAIN/build/workers"
  i=0
  until mkdir "$L" 2>/dev/null; do
    i=$((i + 1))
    [ $i -ne 60 ] || echo "waiting 10 min for the merge lock: $(cat "$L/owner" 2>/dev/null || echo '?')"
    # A holder that no longer runs (its loop was killed mid-build) left it.
    owner=$(cat "$L/owner" 2>/dev/null || true)
    pid=$(echo "$owner" | sed -n 's/.* pid \([0-9]*\) .*/\1/p')
    if [ -n "$pid" ] && ! ps -p "$pid" >/dev/null 2>&1; then
      # Two waiters can both see the dead holder: rename (atomic) instead of
      # rm -rf, and put the lock back if what moved is no longer the dead
      # holder's (the other waiter already took it) (2026-12-11 review).
      if mv "$L" "$L.stale.$$" 2>/dev/null; then
        if [ "$(cat "$L.stale.$$/owner" 2>/dev/null || true)" = "$owner" ]; then
          echo "stale merge lock ($owner): removed"; rm -rf "$L.stale.$$"
        else
          mv "$L.stale.$$" "$L" 2>/dev/null || rm -rf "$L.stale.$$"
        fi
      fi
      continue
    fi
    [ $i -le 360 ] || { echo "merge lock held for an hour ($(cat "$L/owner" 2>/dev/null)); remove $L if stale"; exit 1; }
    sleep 10
  done
  echo "$NAME pid $$ since $(date '+%F %T')" > "$L/owner"
  trap 'rm -rf "$L"' EXIT INT TERM
  # A deferred build that failed (see 3) left its merge on the branch: no
  # merge on top of it until someone has looked (the file is checked with the
  # lock held, so a deferred build still running is waited for first).
  if [ -e "$MAIN/build/workers/BUILD_FAILED" ]; then
    echo "refusing: a deferred build failed and nobody has dealt with it yet:"
    cat "$MAIN/build/workers/BUILD_FAILED"
    echo "fix the branch, then remove build/workers/BUILD_FAILED"
    exit 1
  fi
fi
BRANCH="$(git branch --show-current)"
[ "$CHECK" = "--check" ] || ! dirty || { echo "$MAIN has uncommitted changes"; exit 1; }

# matched bytes of all code (game + middleware + sdk: mw/i3d counts too), and the game's %
progress() { "$PY" tools/progress.py | sed -n 2,4p | awk '{b = $5; gsub(",", "", b); s += b; if (NR == 1) p = $8} END {print s, "B,", p}'; }

# Unmerged commits, oldest first.
COMMITS="$(git cherry "$BRANCH" "wt/$NAME" | sed -n 's/^+ //p')"
# A commit merged before with its config/rules_check.tsv hunk resolved (see
# the cherry-pick below) has another patch id, so git cherry lists it again
# and re-picking it conflicts (2026-12-06, OpenCode's debt commits). Drop a
# commit when every file it touches, rules_check.tsv aside, is already as
# it left it on the target branch.
# Also a commit whose subject ("<file>: <func>") the target branch already has
# since the worker's branch left it: a run of commits on one file merged that
# way (Neon's G30) fails the file test for all but its last one.
kept=""
since="$(git merge-base "$BRANCH" "wt/$NAME" 2>/dev/null)"
onbranch="$( [ -n "$since" ] && git log --format=%s "$since..$BRANCH" || true)"
for c in $COMMITS; do
  files="$(git show --name-only --format= "$c" | grep -vxF 'config/rules_check.tsv' || true)"
  subj="$(git log -1 --format=%s "$c")"
  # shellcheck disable=SC2086
  if [ -n "$files" ] && git diff --quiet "$c" "$BRANCH" -- $files 2>/dev/null; then
    echo "  $subj: already on $BRANCH; skipped"
  elif printf '%s\n' "$onbranch" | grep -qxF "$subj"; then
    # Skipped on its subject alone: a second try at a function with the same
    # subject would be lost here without a word (2026-12-11 review), so it is
    # logged where the coordinator looks.
    echo "  $subj: a commit with this subject is already on $BRANCH; skipped (logged)"
    echo "$(date '+%F %T') $NAME $(git rev-parse --short "$c") $subj" >> "$MAIN/build/workers/skipped-by-subject.log"
  else
    kept="$kept $c"
  fi
done
COMMITS="${kept# }"
if [ -z "$COMMITS" ]; then
  echo "wt/$NAME: nothing new"
else
  BAD="$(for c in $COMMITS; do git show --name-only --format= "$c"; done | sort -u | grep -vE '^src/.*\.(cpp|h)$|^include/.*\.h$|^docs/.*\.md$|^config/rules_check\.tsv$|^config/symbol_addrs_manual\.txt$' || true)"
  [ -z "$BAD" ] || { echo "refusing: commits touch files outside src/*.cpp, src/*.h and include/*.h:"; echo "$BAD"; exit 1; }
  ASM="$(for c in $COMMITS; do git show --format= "$c"; done | grep -E '^\+([^"]*[;{])?[[:space:]]*(__asm__|asm)([[:space:]]+(volatile|goto)|__volatile__)*[[:space:]]*\([[:space:]]*"[^"]' || true)"
  [ -z "$ASM" ] || { echo "refusing: commits add inline assembly:"; echo "$ASM" | head -5; exit 1; }
  # A header (a member named where padding was) can change any file that
  # includes it, directly or through other headers (8f5757a: a new include
  # in mag/magscene.h reached msg/msgman via mag/magsystem.h): those are
  # checked too.
  TOUCHED="$(for c in $COMMITS; do git show --name-only --format= "$c"; done | sort -u)"
  # tools/includers_check.py --list: the include graph every checker shares
  # ("..." and <...>, relative includes too; grep for '#include "h"' missed
  # <sdk/string.h> in mnu/mnusvld and "sndman.h" in snd/sndman).
  HDRS="$(echo "$TOUCHED" | grep -E '^(src|include)/.*\.h$' || true)"
  # shellcheck disable=SC2086
  USERS="$( [ -z "$HDRS" ] || "$PY" tools/includers_check.py --list $HDRS )"
  FILES="$( { echo "$TOUCHED" | grep '\.cpp$'; echo "$USERS"; } | sed '/^$/d; s|^src/||; s|\.cpp$||' | sort -u)"
  echo "wt/$NAME: $(echo "$COMMITS" | wc -l | tr -d ' ') commits on: $(echo $FILES)"

  # Checked with this checkout's compile server on each file as it will be
  # merged: the commits cherry-picked onto this branch (which may have moved
  # file boundaries since the worker started), not the worker's branch tip.
  verify() {   # $1: git revision whose src/ is checked
    FAIL=0
    # a server that did not come up made every file look like a MISMATCH
    "$PY" tools/match.py --server start >/dev/null 2>&1 ||
      "$PY" tools/match.py --server start >/dev/null 2>&1 ||
      { echo "the compile server (tools/match.py --server start) did not start: nothing verified"; exit 1; }
    for f in $FILES; do
      src="build/merge-verify/$f.cpp"; mkdir -p "$(dirname "$src")"
      git show "$1:src/$f.cpp" > "$src"
      if out="$("$PY" tools/match.py "$f" --src "$src" 2>&1)"; then
        echo "  $f: $(echo "$out" | tail -1)"
      else
        FAIL=1; echo "  $f: MISMATCH"; echo "$out" | grep -vE ' (MATCH|asm)$' | tail -15
      fi
    done
  }
  if [ "$CHECK" = "--check" ]; then
    verify "wt/$NAME"; [ "$FAIL" = 0 ] || { echo "not merged"; exit 1; }; exit 0
  fi

  # Undo only the cherry-picks: --keep leaves unrelated uncommitted edits (a
  # note, a doc) alone; a hard reset is the fallback when they overlap.
  # Who made each merged commit, for tools/techniques.py (stats.tsv cannot
  # tell once worker branches are reset to the merged result).
  note_merged() {
    m=$(sed -n "s/^MODEL='\(.*\)'/\1/p" "build/workers/$NAME.env" 2>/dev/null | sed 's/^auto · //')
    for c in $(git rev-list "$BEFORE..HEAD"); do
      git notes --ref=worker add -f -m "$NAME ${m:-?}" "$c" 2>/dev/null || true
    done
  }
  # Lower the merged files' baselines in config/rules_check.tsv to what they
  # are now (a merge never raises one: rules_check refused that above), so no
  # slack is left for a later change to spend unnoticed; committed at once,
  # since an uncommitted config/ change would stall the next merge.
  tighten() {
    # shellcheck disable=SC2086
    "$PY" tools/rules_check.py --update $FILES >/dev/null 2>&1 || return 0
    if ! git diff --quiet -- config/rules_check.tsv; then
      git commit -q -m "rules_check: baselines of $NAME's merged files down to their counts" -- config/rules_check.tsv         && echo "rules_check baselines tightened"
    fi
  }
  # --keep refuses when an uncommitted edit in the main checkout clashes with
  # the merge; save that edit before --hard would drop it (2026-12-11 review).
  undo_merge() {
    if git reset -q --keep "$BEFORE" 2>/dev/null; then
      reconf_after_undo
      return 0
    fi
    keep="$MAIN/build/workers/undo-saved-$(date +%Y%m%d-%H%M%S).patch"
    git diff HEAD > "$keep" 2>/dev/null || true
    [ -s "$keep" ] && echo "uncommitted edits saved to $keep before the reset" || rm -f "$keep"
    git reset -q --hard "$BEFORE"
    reconf_after_undo
  }
  # Under set -e a failing configure.py as the last command of an || list
  # would end the script here, silently, before the caller says why it
  # undid the merge (2026-12-13 audit): say so and let the caller go on.
  reconf_after_undo() {
    [ -n "$SYMCHG" ] || return 0
    tools/dock python3 tools/configure.py >/dev/null 2>&1 ||
      echo "configure.py failed again after the undo: run tools/dock python3 tools/configure.py by hand"
  }
  BEFORE="$(git rev-parse HEAD)"; P0="$(progress)"; SYMCHG=""
  # What main already breaks in these files (an outside change left a file
  # over its baseline): the rules gate below refuses only what the merge
  # adds, so one bad file on main does not stall every worker touching it
  # (2026-12-15: task 23's split move left maglifebwnctrl over its baseline
  # and both loops stopped on it). The "(through ...)" part is dropped: it
  # names whichever touched file led to the row.
  # shellcheck disable=SC2086
  PREWORSE="$("$PY" tools/rules_check.py $FILES $HDRS 2>&1 | grep '^WORSE' | sed 's/ (through [^)]*)//' || true)"
  # shellcheck disable=SC2086
  # --empty=drop: a function another route (twin sweep, permuter) already
  # matched leaves the worker's commit empty
  # A conflict only in config/rules_check.tsv (two workers paying debt in
  # files on adjacent lines: Neon's 001D1BEC next to OpenCode's 001BE2CC,
  # 2026-12-06) is resolved, not refused: keep this branch's table, set the
  # rows of the commit's own files to their counts now (rules_check.py
  # --update; verify() checks none got worse), and go on.
  if ! git cherry-pick --empty=drop $COMMITS >/dev/null 2>&1; then
    while :; do
      cf="$(git diff --name-only --diff-filter=U)"
      [ "$cf" = "config/rules_check.tsv" ] || { git cherry-pick --abort; echo "cherry-pick failed (${cf:-?}); nothing merged"; exit 1; }
      git checkout -q --ours config/rules_check.tsv
      own="$(git diff --cached --name-only -- 'src/*.cpp' | sed 's|^src/||; s|\.cpp$||')"
      # shellcheck disable=SC2086
      [ -z "$own" ] || "$PY" tools/rules_check.py --update $own >/dev/null
      git add config/rules_check.tsv
      echo "  rules_check.tsv conflict resolved (rows of: ${own:-none})"
      GIT_EDITOR=true git cherry-pick --continue >/dev/null 2>&1 && break
      # the next commit of the batch may conflict the same way
      [ -n "$(git diff --name-only --diff-filter=U)" ] || { git cherry-pick --abort; echo "cherry-pick failed; nothing merged"; exit 1; }
    done
  fi
  # Renames (config/symbol_addrs_manual.txt, e.g. Duet's names applied
  # 2026-12-13): the asm must be split again under the new names before any
  # check, and again after an undo.
  SYMCHG=""
  if ! git diff --quiet "$BEFORE" HEAD -- config/symbol_addrs_manual.txt; then
    SYMCHG=1
    tools/dock python3 tools/configure.py >/dev/null 2>&1 ||
      { undo_merge; echo "configure.py failed with the new symbol names; not merged"; exit 1; }
    echo "  symbol names changed: reconfigured"
  fi
  verify HEAD
  [ "$FAIL" = 0 ] || { undo_merge; echo "not merged"; exit 1; }
  # Still valid C++ for a PC (tools/host_check.py): no file may get worse
  # than its baseline in config/host_check.tsv, and every offset comment the
  # files see must hold on a PC (tools/layout_check.py, run by host_check).
  # shellcheck disable=SC2086
  if ! hc=$("$PY" tools/host_check.py $FILES 2>&1); then
    undo_merge
    echo "refusing: the host check (modern g++ and clang++ for a PC) got worse:"; echo "$hc" | grep -v "^host check:" | head -12
    exit 1
  fi
  # Inline asm in the compiled code (tools/inline_asm_check.py): the text
  # filter above misses some spellings; the -S output does not.
  # shellcheck disable=SC2086
  if ! ia=$("$PY" tools/inline_asm_check.py $FILES 2>&1); then
    undo_merge
    echo "refusing: inline assembly in the compiled code:"; echo "$ia" | grep -v "^inline asm check:" | head -6
    exit 1
  fi
  # A worker may lower its files' baselines (rules_check.py --update after
  # paying debt down) but never raise one or add a row.
  if ! git diff --quiet "$BEFORE" HEAD -- config/rules_check.tsv; then
    up="$(git show "$BEFORE:config/rules_check.tsv" | awk -F'	' 'NR==FNR {o[$1]=$2" "$3" "$4; next}
      /^#/ {next} !($1 in o) {print "new row: " $0; next}
      {split(o[$1], v, " "); if ($2+0 > v[1]+0 || $3+0 > v[2]+0 || $4+0 > v[3]+0)
        print "raised: " $1 " " o[$1] " -> " $2 " " $3 " " $4+0}' - config/rules_check.tsv)"
    if [ -n "$up" ]; then
      undo_merge
      echo "refusing: config/rules_check.tsv baselines raised or added:"; echo "$up" | head -12
      exit 1
    fi
  fi
  # Readability rules (CLAUDE.md): no file may get more raw offsets, bad
  # declarations or permuter leftovers in matched code than its baseline in
  # config/rules_check.tsv.
  # shellcheck disable=SC2086
  # The touched headers too: a changed prototype can make another file's
  # declaration of the symbol disagree (rules_check.py checks those files).
  oc="$("$PY" tools/rules_check.py $FILES $HDRS 2>&1 || true)"
  newworse="$(echo "$oc" | grep '^WORSE' | sed 's/ (through [^)]*)//' | grep -vxF -e "${PREWORSE:-@@none@@}" || true)"
  if [ -n "$PREWORSE" ]; then
    echo "note: main is already over its rules_check baseline (not this merge's doing):"; echo "$PREWORSE" | head -4
  fi
  echo "$oc" | grep -q "^rules check:" || newworse="${newworse:-rules_check.py did not finish: $(echo "$oc" | tail -1)}"
  if [ -n "$newworse" ]; then
    oc="$newworse"
    undo_merge
    echo "refusing: new raw offsets, bad declarations or permuter leftovers in matched code (CLAUDE.md, tools/rules_check.py):"; echo "$oc" | head -12
    exit 1
  fi
  # A file the merge completed (its last INCLUDE_ASM gone) gets its .data and
  # .bss from the C object now: configure.py must say so before the full
  # build, or the linker drops the object's .data and its references break
  # (Neon's unk/DisplayMessage, 2026-12-06: "defined in discarded section
  # .data"). The regenerated yaml is its own commit, undone with the merge.
  # With --defer too: its background build needs the same yaml (2026-12-13
  # audit: a file completed through --defer broke the deferred build).
  RECONF=""
  for f in $FILES; do
    src="src/$f.cpp"
    [ -f "$src" ] || continue
    grep -qE '^[[:space:]]*INCLUDE_(ASM|RODATA)\(' "$src" && continue
    if grep -qE "(, (data|bss), $f\]|type: bss, .*name: $f \})" config/SLUS_214.48.yaml; then RECONF="$RECONF $f"; fi
  done
  if [ -n "$RECONF" ]; then
    if tools/dock python3 tools/configure.py >/dev/null 2>&1 && ! git diff --quiet -- config/SLUS_214.48.yaml; then
      git add config/SLUS_214.48.yaml
      git commit -q -m "config: .data/.bss from C for completed$RECONF" -m "Regenerated by tools/configure.py (merge_worker.sh): no INCLUDE_ASM left in them."
      echo "reconfigured: .data/.bss now from C for$RECONF"
    fi
  fi
  if [ -n "$DEFER" ]; then
    note_merged
    echo "merged range: $BEFORE..$(git rev-parse HEAD)"
    echo "merged (full build in the background); progress $P0 -> $(progress)"
    tighten
  else
    rm -f build/ok
    if ! tools/dock ninja >build/ninja-merge.log 2>&1 || [ ! -e build/ok ]; then
      undo_merge
      [ -z "$RECONF" ] || tools/dock python3 tools/configure.py >/dev/null 2>&1 ||
        echo "configure.py failed again after the undo: run tools/dock python3 tools/configure.py by hand"
      echo "full build failed (build/ninja-merge.log); merge undone"; exit 1
    fi
    note_merged
    echo "merged range: $BEFORE..$(git rev-parse HEAD)"
    echo "merged, build/ok; progress $P0 -> $(progress)"
    tighten
  fi
fi

[ "$CHECK" = "--check" ] && exit 0
# Reset only when nothing would be lost: a clean tree and no commit that
# arrived while this ran.
if [ -n "$(git cherry "$BRANCH" "wt/$NAME" | grep '^+' || true)" ]; then
  echo "wt/$NAME has commits made meanwhile; left as is (run again)"
elif [ -z "$(git -C "$WT" status --porcelain --untracked-files=no)" ]; then
  OLDWT="$(git -C "$WT" rev-parse HEAD)"
  git -C "$WT" reset -q --hard "$BRANCH"
  echo "wt/$NAME reset to $BRANCH"
  # New file boundaries or alignment (config/) need the worktree's asm/ and
  # build.ninja made again, or its next match.py compares the wrong ranges.
  # tools/dock mounts the repo it sits in: run the worktree's own copy, not $MAIN's.
  if ! git diff --quiet "$OLDWT" "$BRANCH" -- config/splits.tsv config/splits_manual.tsv \
       config/rodata_align_manual.tsv config/symbol_addrs_manual.txt tools/configure.py tools/split_files.py; then
    (cd "$WT" && sh tools/dock python3 tools/configure.py >/dev/null 2>&1) &&
      echo "wt/$NAME reconfigured (config/ changed)" || echo "wt/$NAME: configure failed"
  fi
else
  echo "wt/$NAME has uncommitted work; left as is"
fi

# The deferred build, holding the lock until it ends.
if [ -n "$DEFER" ] && [ -n "$COMMITS" ]; then
  trap - EXIT INT TERM
  (
    rm -f build/ok
    if ! tools/dock ninja >build/ninja-merge.log 2>&1 || [ ! -e build/ok ]; then
      echo "$(date '+%F %T') after merging wt/$NAME ($BEFORE..$(git rev-parse --short HEAD)): full build failed, see build/ninja-merge.log"         > build/workers/BUILD_FAILED
    fi
    rm -rf "$L"
  ) </dev/null >/dev/null 2>&1 &
  echo "$NAME pid $! since $(date '+%F %T') (deferred build)" > "$L/owner"
fi

# New twins: a merged function may be the twin of pending ones, which
# tools/orca/twin_sweep.sh fills with no model (in the background; not
# after its own merges). At most once an hour: 3 twins in 166 sweeps did not
# pay for a sweep, and its merge, after every merge (system review B1 #7).
TS=build/workers/twin-sweep.last
if [ -n "$COMMITS" ] && [ "$NAME" != twin ] && [ -d "$(dirname "$MAIN")/ror-wt-twin" ] &&
   { [ ! -e "$TS" ] || [ $(( $(date +%s) - $(cat "$TS" 2>/dev/null || echo 0) )) -ge 3600 ]; }; then
  date +%s > "$TS"
  nohup sh tools/orca/twin_sweep.sh </dev/null >/dev/null 2>&1 &
fi
