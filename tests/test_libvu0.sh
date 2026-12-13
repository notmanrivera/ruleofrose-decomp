#!/bin/sh
# Build and run tests/test_libvu0.cpp (the portable libvu0, src/port/) with
# g++ and clang++, in IEEE and in VU rounding (ROR_VU0_ROUND_TO_ZERO), for
# the ports' 32-bit target. Needs a host compiler with -m32 (the ror-host
# image, docker/host/, has both):
#
#   docker run --rm --platform linux/amd64 -v "$PWD:/work" ror-host sh tests/test_libvu0.sh
set -e
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
for cc in g++ clang++; do
    for mode in "" -DROR_VU0_ROUND_TO_ZERO; do
        echo "$cc -m32 ${mode:-(IEEE rounding)}"
        $cc -m32 -msse2 -mfpmath=sse -ffp-contract=off -std=gnu++98 -Wall -DTARGET_PC $mode -Iinclude \
            src/port/libvu0.cpp tests/test_libvu0.cpp -o "$out/test" -lm
        "$out/test"
    done
done
