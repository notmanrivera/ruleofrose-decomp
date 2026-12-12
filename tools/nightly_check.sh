#!/bin/sh
# From scratch, the way a new checkout or a fresh configure would build: in a
# spare worktree, the current pr-merge, asm/ and build/ deleted, configure,
# full build. Catches what an incremental build hides (2026-11-29: a fresh
# configure left unk/EventTestTask's D_00301AF8 undefined and the build
# failed only at the next merge).
#
#   tools/nightly_check.sh [worktree]     # default ../ror-wt-oc2 (unused)
#
# Log: build/workers/nightly.log (one line per run; the bars show the last).
set -u
cd "$(dirname "$0")/.."
MAIN=$(pwd)
WT=${1:-$(dirname "$MAIN")/ror-wt-oc2}
LOG=$MAIN/build/workers/nightly.log
[ -d "$WT" ] || { echo "no worktree $WT"; exit 2; }
st=$(date +%s)
cd "$WT" || exit 2
if [ -n "$(git status --porcelain --untracked-files=no)" ]; then
  echo "$(date '+%F %H:%M') nightly: $WT has uncommitted changes, skipped" | tee -a "$LOG"; exit 1
fi
# -B moves the branch: refuse when it holds commits pr-merge lacks (they
# would be orphaned), and name one when HEAD is detached (2026-12-11 review).
br=$(git branch --show-current); [ -n "$br" ] || br=wt/nightly
if [ -n "$(git log --oneline pr-merge..HEAD 2>/dev/null)" ]; then
  echo "$(date '+%F %H:%M') nightly: $WT has commits not on pr-merge, skipped" | tee -a "$LOG"; exit 1
fi
git checkout -q -B "$br" pr-merge || exit 1
[ -e disc/SLUS_214.48 ] || { mkdir -p disc; cp "$MAIN/disc/SLUS_214.48" disc/; }
rm -rf asm build
if ! sh tools/dock python3 tools/configure.py >/dev/null 2>&1; then
  r="configure FAILED"
elif ! sh tools/dock ninja >"$MAIN/build/workers/nightly-build.log" 2>&1 || [ ! -e build/ok ]; then
  r="full build FAILED ($(grep -m1 -E 'undefined reference|error:|FAILED' "$MAIN/build/workers/nightly-build.log" | cut -c1-120))"
else
  r="OK (build/ok from scratch)"
fi
echo "$(date '+%F %H:%M') nightly at $(git rev-parse --short HEAD): $r, $(( ($(date +%s) - st) / 60 )) min" | tee -a "$LOG"
case $r in OK*) exit 0 ;; *) exit 1 ;; esac
