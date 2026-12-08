#!/bin/sh
# One short round with a strong model whose quota lasts minutes (Antigravity's
# Claude / GPT models, 2026-12-07): the N closest near misses that
# tools/oracle.py already found to behave like the game's code (logic right,
# only codegen left), then the worker's terminal goes back to its own model.
#
#   sh tools/orca/strong_shot.sh fable "Claude Opus" [n]     # n = 3
#
# Steps: switch the worker's Antigravity session to <model> (switch_model.sh),
# send make_brief.py's near brief (--oracle-same), wait for the worker
# (watch_agent.sh; a usage limit ends the round), merge its commits
# (merge_worker.sh: every file must still match, full build), switch back to
# the worker's PRIMARY model. Log: build/workers/strong-shot.log.
set -u
NAME=$1; MODEL=$2; N=${3:-3}
MAIN="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$MAIN" || exit 1
PY="$MAIN/tools/.venv/Scripts/python.exe"; [ -x "$PY" ] || PY="$MAIN/tools/.venv/bin/python"
ENV="build/workers/$NAME.env"
val() { sed -n "s/^$1='\(.*\)'$/\1/p" "$ENV"; }
log() { echo "$(date '+%F %H:%M') $NAME/$MODEL: $*" | tee -a build/workers/strong-shot.log; }

prim=$(val PRIMARY)
if ! MSYS_NO_PATHCONV=1 sh tools/orca/switch_model.sh "$NAME" "$MODEL" high >/dev/null 2>&1; then
  log "model not available in this session; nothing sent"; exit 1
fi
H=$(val HANDLE); B=$(val BUSY); [ -n "$B" ] || B="esc to cancel"
brief=$("$PY" tools/orca/make_brief.py near --worker "$NAME" --n "$N" --oracle-same --max-edits 40 | tail -1)
[ -n "$brief" ] || { log "no near miss fits"; exit 1; }
sh tools/orca/send_brief.sh "$H" "$brief" >/dev/null || { log "brief not sent"; exit 1; }
log "sent: $(echo "$brief" | sed -n 's/.*Functions: \(.*\)\. Commands.*/\1/p' | cut -c1-200)"
sleep 120
sh tools/orca/watch_agent.sh "$H" "$B" >/dev/null; code=$?
log "worker stopped (watch_agent $code: 3 = usage limit)"
while [ -e build/workers/merge.lock ]; do sleep 15; done
sh tools/merge_worker.sh "$NAME" 2>&1 | tail -2 | tee -a build/workers/strong-shot.log
[ -n "$prim" ] && MSYS_NO_PATHCONV=1 sh tools/orca/switch_model.sh "$NAME" "$prim" high >/dev/null 2>&1
log "back to ${prim:-its model}"
