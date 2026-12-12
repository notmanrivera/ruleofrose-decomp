#!/bin/sh
# Publish report.json (tools/objdiff_report.sh) on the `progress` branch,
# outside main's history: one parentless commit, replaced on every publish, so
# the 1.5 MB report no longer grows the repository with each update (external
# review, 2026-12-11). .github/workflows/progress.yml uploads it from there.
#
#   sh tools/objdiff_report.sh && sh tools/publish_report.sh [--push]
set -eu
cd "$(dirname "$0")/.."
[ -f report.json ] || { echo "no report.json: run sh tools/objdiff_report.sh first"; exit 1; }
blob=$(git hash-object -w report.json)
wf=$(git hash-object -w .github/workflows/progress.yml)
wfdir=$(printf '100644 blob %s\tprogress.yml\n' "$wf" | git mktree)
gh=$(printf '040000 tree %s\tworkflows\n' "$wfdir" | git mktree)
tree=$(printf '040000 tree %s\t.github\n100644 blob %s\treport.json\n' "$gh" "$blob" | git mktree)
commit=$(git commit-tree "$tree" -m "report.json for main $(git rev-parse --short HEAD)")
git update-ref refs/heads/progress "$commit"
echo "progress -> $(git rev-parse --short "$commit") (report.json of main $(git rev-parse --short HEAD))"
if [ "${1:-}" = "--push" ]; then
  git push -f origin progress
fi
