#!/bin/sh
# The PS2's memory at one place after another (-DROR_GUEST_AT): at each, the
# made-up ELF's test (tests/guest.cpp) and the smoke test. A build directory
# that is configured already; only the link changes between addresses.
#   cmake -S port -B build/port-moved -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/linux-i686.cmake \
#       -DROR_GUEST_AT=0x41230000
#   port/tests/places.sh build/port-moved
#   ROR_RUN="qemu-arm -L /usr/arm-linux-gnueabihf" port/tests/places.sh build/port-arm-moved
# With places of your own: places.sh DIR "0x84000000" "program any"
# (`any`: x86 only, the system chooses, differently at each start)
set -u
dir=${1:?usage: places.sh BUILD_DIR [PLACE...]}
shift
[ $# -gt 0 ] || set -- 0x00100000 0x41230000 0x81230000 "program 0x81000000"
port=$(cd "$(dirname "$0")/.." && pwd)
bad=0
for place; do
    program=${place#* }
    [ "$program" = "$place" ] && program=
    echo "== $place"
    cmake -S "$port" -B "$dir" "-DROR_GUEST_AT=${place%% *}" "-DROR_PROGRAM_AT=$program" >"$dir/places.log" 2>&1 &&
        cmake --build "$dir" --target rorpc guest >>"$dir/places.log" 2>&1 ||
        { tail -20 "$dir/places.log"; exit 1; }
    ${ROR_RUN:-} "$dir/guest" "$dir/guest-test.elf" >"$dir/guest.log" 2>&1 || bad=1
    grep -E "is at|WRONG|finish|guest: OK" "$dir/guest.log" || { tail -5 "$dir/guest.log"; bad=1; }
    "$port/tools/smoke.sh" "$dir/rorpc" "$dir/smoke.log" || bad=1
done
exit $bad
