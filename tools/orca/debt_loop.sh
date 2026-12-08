#!/bin/sh
# Readability debt on autopilot: one file's alias declarations per round,
# for a cheap worker (OpenCode on the free DeepSeek Flash did unk/MnuPBook
# 148 -> 7 and unk/MnuDiary 127 -> 2 on 2026-12-01).
#
#   nohup sh tools/orca/debt_loop.sh opencode >> build/workers/opencode-debt.log 2>&1 &
#   sh tools/orca/debt_loop.sh opencode --dry-run      # which file and the brief
#
# Each round: merge the worker's last result (tools/merge_worker.sh, which
# verifies everything), log before/after alias counts in
# build/workers/debt.tsv, pick the file with the most alias declarations in
# config/rules_check.tsv that no worker holds (FILE= in build/workers/*.env),
# that is not mw/ and was not tried in the last 7 days, start a fresh agent
# session (/new), send docs/briefs/debt-aliases.txt filled in, and wait
# (tools/orca/watch_agent.sh). On a usage limit it waits for the reset the
# screen gives (tools/orca/screen.py wait), up to 8 h; any other stop ends
# the loop (the panel and tick.py show it).
set -eu
MAIN="$(cd "$(git -C "$(dirname "$0")" rev-parse --path-format=absolute --git-common-dir)/.." && pwd)"
cd "$MAIN"
NAME=$1; DRY=""; [ "${2:-}" = "--dry-run" ] && DRY=1
PY="$MAIN/tools/.venv/Scripts/python.exe"; [ -x "$PY" ] || PY="$MAIN/tools/.venv/bin/python"
ST=build/workers; ENV="$ST/$NAME.env"; LOG="$ST/debt.tsv"
[ -e "$LOG" ] || printf 'time\tworker\tfile\taliases_before\taliases_after\n' > "$LOG"
handle() { sed -n "s/^HANDLE='\(.*\)'$/\1/p" "$ENV"; }
busy() { sed -n "s/^BUSY='\(.*\)'$/\1/p" "$ENV"; }
aliases() { "$PY" tools/rules_check.py "$1" 2>/dev/null | sed -n 's/.* \([0-9][0-9]*\) alias declarations.*/\1/p' | tail -1; }

pick() {
  # files a worker holds (FILE=) or reserves for its header tasks (AVOID=)
  held=$( { sed -n "s/^FILE='\(.*\)'$/\1/p" "$ST"/*.env; sed -n "s/^AVOID='\(.*\)'$/\1/p" "$ST"/*.env | tr ',' '\n'; } 2>/dev/null | sort -u)
  recent=$(awk -F'\t' -v t="$(date -d '7 days ago' '+%F' 2>/dev/null || echo 0000)" 'NR>1 && $1 >= t {print $3}' "$LOG")
  grep -v '^#' config/rules_check.tsv | sort -t"$(printf '\t')" -k3 -n -r | while IFS="$(printf '\t')" read -r f _ a; do
    [ "${a:-0}" -ge 5 ] || continue   # 15 until 2026-12-07: none left
    case $f in mw/*) continue ;; esac
    # ee-gcc 2.96 crashes on these with some aliases replaced (docs/DECOMPILING.md)
    case $f in game/gamtrg|unk/EffFire1|unk/MnuDiary|unk/MnuPBook|task/tsk_scene) continue ;; esac
    printf '%s\n' "$held" | grep -qxF "$f" && continue
    printf '%s\n' "$recent" | grep -qxF "$f" && continue
    echo "$f $a"; break
  done
}

# A worker still on a task when the loop starts: wait for its report first
# (a /new would throw its work away).
if [ -z "$DRY" ]; then
  scr=$(orca terminal read --terminal "$(handle)" --screen --json 2>/dev/null |
        "$PY" -c "import sys,json; print('\n'.join(json.load(sys.stdin)['result']['terminal']['tail'][-12:]))" 2>/dev/null || true)
  if printf '%s' "$scr" | grep -qE "$(busy)"; then
    echo "$(date '+%F %H:%M') $NAME is busy: waiting for its report first"
    sh tools/orca/watch_agent.sh "$(handle)" "$(busy)" | head -1 || true
  fi
fi

while :; do
  # 1. The last round's result.
  last=$(awk -F'\t' 'NR>1 && $5=="" {f=$3} END {print f}' "$LOG")
  if [ -z "$DRY" ] && [ -n "$last" ]; then
    out=$(sh tools/merge_worker.sh "$NAME" 2>&1) || true
    echo "$out" | tail -3
    after=$(aliases "$last"); after=${after:-?}
    "$PY" - "$LOG" "$last" "$after" <<'EOF'
import sys
p, f, a = sys.argv[1:]
rows = open(p, encoding="utf-8").read().splitlines()
for i in range(len(rows) - 1, 0, -1):
    c = rows[i].split("\t")
    if c[2] == f and (len(c) < 5 or c[4] == ""):
        rows[i] = "\t".join(c[:4] + [a]); break
open(p, "w", encoding="utf-8", newline="\n").write("\n".join(rows) + "\n")
EOF
    echo "$(date '+%F %H:%M') $last: aliases now $after"
  fi
  # Never past uncommitted work: on 2026-12-01 the free limit cut a run
  # before its commit, and a /new would have thrown 98 removed aliases away.
  # Since 2026-12-07 it no longer stops there (OpenCode's quota ran out mid
  # function and the loop sat stopped for hours): work whose files all still
  # match and add no debt is committed for it; anything else is kept as a
  # patch under build/workers/ and the worktree cleaned, so nothing is lost.
  WT="$(dirname "$MAIN")/ror-wt-$NAME"
  if [ -z "$DRY" ] && [ -n "$(git -C "$WT" status --porcelain -- src config 2>/dev/null)" ]; then
    files=$(git -C "$WT" status --porcelain -- src | awk '{print $2}' | grep '\.cpp$' | sed 's|^src/||; s|\.cpp$||')
    good=1
    for f in $files; do
      (cd "$WT" && "$PY" tools/match.py "$f" 2>/dev/null | tail -1 | grep -q '^OK:') || good=
    done
    # shellcheck disable=SC2086
    [ -n "$good" ] && [ -n "$files" ] && (cd "$WT" && "$PY" tools/rules_check.py $files >/dev/null 2>&1) || good=
    if [ -n "$good" ]; then
      git -C "$WT" add -A -- src config && git -C "$WT" commit -q -m "$(echo $files | tr ' ' ','): work left uncommitted, saved by debt_loop (matches, no new debt)" \
        && echo "$(date '+%F %H:%M') uncommitted work in ror-wt-$NAME verified and committed for it"
    else
      p="$MAIN/build/workers/$NAME-wip-$(date +%Y%m%d-%H%M).patch"
      git -C "$WT" diff -- src config > "$p"
      git -C "$WT" checkout -q -- src config && git -C "$WT" clean -fdq -- src
      echo "$(date '+%F %H:%M') uncommitted work in ror-wt-$NAME did not verify: kept as $(basename "$p"), worktree cleaned"
    fi
  fi
  # A usage limit on screen (the free models' daily one): wait for its reset.
  if [ -z "$DRY" ]; then
    secs=$(orca terminal read --terminal "$(handle)" --screen --json 2>/dev/null | "$PY" tools/orca/screen.py wait || true)
    case $secs in
      # a cheap loop with no hurry: the free models' daily limit (up to a day) is waited out
      long*) secs=${secs#long }
             [ "$secs" -lt 86400 ] || { echo "$(date '+%F %H:%M') usage limit for over a day; loop stopped"; exit 3; }
             echo "$(date '+%F %H:%M') usage limit on screen; waiting $((secs / 3600)) h"; sleep "$secs" ;;
      [0-9]*) echo "$(date '+%F %H:%M') usage limit on screen; waiting $((secs / 60)) min"; sleep "$secs" ;;
    esac
  fi
  # 2. The next file.
  next=$(pick); [ -n "$next" ] || { echo "$(date '+%F %H:%M') nothing left to give"; exit 0; }
  file=${next% *}; count=${next#* }
  brief=$(sed -e "s|{NAME}|$NAME|g" -e "s|{FILE}|$file|g" -e "s|{ALIASES}|$count|g" docs/briefs/debt-aliases.txt | tr -d '\n')
  if [ -n "$DRY" ]; then echo "next: $file ($count aliases)"; echo "$brief"; exit 0; fi
  H=$(handle)
  MSYS_NO_PATHCONV=1 sh tools/orca/send_brief.sh "$H" "/new" >/dev/null 2>&1 || true
  sleep 5
  sh tools/orca/send_brief.sh "$H" "$brief" >/dev/null || { echo "brief not sent (terminal $H)"; exit 1; }
  printf '%s\t%s\t%s\t%s\t\n' "$(date '+%F %H:%M')" "$NAME" "$file" "$count" >> "$LOG"
  echo "$(date '+%F %H:%M') $NAME -> $file ($count aliases)"
  # 3. Wait for the report.
  set +e; out=$(sh tools/orca/watch_agent.sh "$H" "$(busy)"); code=$?; set -e
  echo "$out" | head -1
  if [ $code -eq 3 ]; then
    secs=$(orca terminal read --terminal "$H" --screen --json 2>/dev/null | "$PY" tools/orca/screen.py wait)
    case $secs in ''|long*) echo "$(date '+%F %H:%M') out of quota (no reset within 8 h on screen); loop stopped"; exit 3 ;; esac
    echo "$(date '+%F %H:%M') out of quota; waiting $((secs / 60)) min"; sleep "$secs"
  elif [ $code -ne 0 ]; then
    echo "$(date '+%F %H:%M') worker stopped ($code); loop stopped"; exit $code
  fi
done
