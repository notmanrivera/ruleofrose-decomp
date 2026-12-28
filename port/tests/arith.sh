#!/bin/sh
# The runtime's arithmetic on this processor against what every other one gives
# (tests/arith.cpp, arith.sums):
#   cmake --build build/port --target arith arith-plain
#   port/tests/arith.sh build/port            # --write: what it gives now becomes arith.sums
#   ROR_RUN="qemu-arm -L /usr/arm-linux-gnueabihf" port/tests/arith.sh build/port-arm
# A line that differs names the instruction. To see its values, compare what
# `arith` prints without --sums on the two machines.
# Left out: what the C library works out, whose last bit is the system's.
set -u
dir=${1:?usage: arith.sh BUILD_DIR [--write]}
want=$(dirname "$0")/arith.sums
got=$dir/arith.sums
bad=0
# On GitHub also as a note of the run: its log needs an account.
tell()
{
    echo "arith: $1"
    [ -z "${GITHUB_ACTIONS:-}" ] || echo "::error::arith on $(grep -m1 "model name" /proc/cpuinfo): $1" | tr '\n' ' '
    echo
}
for program in arith arith-plain; do
    ${ROR_RUN:-} "$dir/$program" --sums >"$got.all" 2>"$got.err"
    code=$?
    [ $code = 0 ] || { tell "$program failed, exit code $code: $(tail -n 3 "$got.err")"; exit 1; }
    grep -v 'libm\.' "$got.all" >"$got"
    [ "${2:-}" = --write ] && [ $program = arith ] && cp "$got" "$want"
    diff "$want" "$got" >"$got.diff" ||
        { cat "$got.diff"; tell "$program differs (<: arith.sums, >: here): $(head -n 12 "$got.diff")"; bad=1; }
done
[ $bad = 0 ] && echo "arith: OK, $(wc -l <"$got") groups"
exit $bad
