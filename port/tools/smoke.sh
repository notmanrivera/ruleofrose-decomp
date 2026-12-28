#!/bin/sh
# Smoke test of the PC build, with no game data (CI): the binary must set
# up guest memory and SDL, call the game's main and exit with a known code.
# How far init gets is reported, not checked: it moves as code is decompiled.
#   port/tools/smoke.sh build/port/rorpc [log]
# ROR_RUN is put before the program, to run one of another processor:
#   ROR_RUN="qemu-arm -L /usr/arm-linux-gnueabihf" port/tools/smoke.sh build/port-arm/rorpc
set -u
exe=${1:?usage: smoke.sh path/to/rorpc [log]}
log=${2:-rorpc-smoke.log}
SDL_VIDEODRIVER=dummy ${ROR_RUN:-} "$exe" --headless --frames 120 --timeout 10 --quiet-stubs --log "$log" \
    >/dev/null 2>&1
code=$?
echo "rorpc exit code: $code"
grep -E '^\[ror\] (exit|summary)' "$log" || true
case $code in
    0|3|4|7|8) ;;   # frames done, crash, hang, main returned, assert: all are reports
    *) echo "smoke: unexpected exit code $code (2 usage, 5 stub, 6 setup)"; tail -40 "$log"; exit 1 ;;
esac
grep -q "calling the game's main" "$log" || { echo "smoke: the game's main was not reached"; tail -40 "$log"; exit 1; }
echo "smoke: OK"
