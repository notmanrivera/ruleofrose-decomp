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
for program in arith arith-plain; do
    ${ROR_RUN:-} "$dir/$program" --sums >"$got.all" || { echo "arith: $program failed"; exit 1; }
    grep -v 'libm\.' "$got.all" >"$got"
    [ "${2:-}" = --write ] && [ $program = arith ] && cp "$got" "$want"
    diff "$want" "$got" || { echo "arith: $program differs (<: arith.sums, >: here)"; bad=1; }
done
[ $bad = 0 ] && echo "arith: OK, $(wc -l <"$got") groups"
exit $bad
