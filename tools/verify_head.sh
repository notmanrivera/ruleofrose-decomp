#!/bin/sh
# The checks tools/merge_worker.sh runs, for commits made or cherry-picked by
# hand in the main checkout (a hand merge once skipped rules_check and then
# blocked every later merge).
#
#   tools/verify_head.sh                # the commits not yet on origin/main
#   tools/verify_head.sh <rev-range>    # e.g. HEAD~2..HEAD
#   tools/verify_head.sh --no-build ... # skip the full build
#
# For the range: configure when config/ or a split/symbol file changed;
# match.py on every touched .cpp and on every .cpp that includes a touched
# header, directly or through other headers; rules_check and host_check on
# those files; then the full build must leave build/ok. Prints what failed
# and exits 1; changes nothing in git.
set -u
cd "$(dirname "$0")/.."
PY=tools/.venv/Scripts/python.exe; [ -x "$PY" ] || PY=tools/.venv/bin/python
BUILD=1; [ "${1:-}" = "--no-build" ] && { BUILD=""; shift; }
RANGE=${1:-origin/main..HEAD}
TOUCHED=$(git diff --name-only "$RANGE") || { echo "bad range $RANGE"; exit 2; }
[ -n "$TOUCHED" ] || { echo "nothing in $RANGE"; exit 0; }
FAIL=0
if echo "$TOUCHED" | grep -qE '^(config/|symbols/|tools/configure\.py|tools/split_files\.py)'; then
  echo "configure (config/ changed)"
  sh tools/dock python3 tools/configure.py >/dev/null 2>&1 || { echo "  configure FAILED"; exit 1; }
fi
HDRS=$(echo "$TOUCHED" | grep -E '^(src|include)/.*\.h$' || true)
# shellcheck disable=SC2086
USERS=$( [ -z "$HDRS" ] || "$PY" tools/includers_check.py --list $HDRS )
FILES=$( { echo "$TOUCHED" | grep '^src/.*\.cpp$'; echo "$USERS"; } | sed '/^$/d; s|^src/||; s|\.cpp$||' | sort -u)
"$PY" tools/match.py --server start >/dev/null 2>&1 || true
for f in $FILES; do
  r=$("$PY" tools/match.py "$f" 2>&1 | tail -1)
  case $r in OK*) ;; *) echo "  $f: $r"; FAIL=1 ;; esac
done
echo "match.py: $(echo "$FILES" | grep -c .) files"
if [ -n "$FILES" ]; then
  # shellcheck disable=SC2086
  "$PY" tools/rules_check.py $FILES $HDRS >/tmp/vh_rules.$$ 2>&1 || { grep WORSE /tmp/vh_rules.$$; FAIL=1; }
  tail -1 /tmp/vh_rules.$$
  # shellcheck disable=SC2086
  "$PY" tools/host_check.py $FILES >/tmp/vh_host.$$ 2>&1 || { grep -i worse /tmp/vh_host.$$; FAIL=1; }
  tail -1 /tmp/vh_host.$$
  rm -f /tmp/vh_rules.$$ /tmp/vh_host.$$
fi
if [ -n "$BUILD" ] && [ "$FAIL" = 0 ]; then
  rm -f build/ok
  if sh tools/dock ninja >build/verify_head.log 2>&1 && [ -e build/ok ]; then
    echo "full build: build/ok"
  else
    echo "full build FAILED (build/verify_head.log)"; FAIL=1
  fi
fi
[ "$FAIL" = 0 ] && echo "verify_head: OK" || echo "verify_head: FAILED"
exit $FAIL
