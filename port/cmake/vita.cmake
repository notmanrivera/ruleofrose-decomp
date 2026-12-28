# PS Vita, with vitasdk (https://vitasdk.org; VITASDK says where it is). It
# compiles and links; it cannot start yet (notes/VITA.md):
#   cmake -S port -B build/port-vita -G Ninja -DROR_SDL3=fetch -DROR_GUEST_AT=program \
#       -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/vita.cmake
#   cmake --build build/port-vita --target ror_game ror_runtime
# The flags are for SDL and for the port alike: vitasdk's compiler makes an enum
# as small as its values allow, and structs of SDL's have enums in them. It also
# makes Thumb code; ARM code is what the tests under qemu run (linux-armhf.cmake).
set(ROR_VITA_FLAGS "-fno-short-enums -marm -mtune=cortex-a9 -mfpu=neon -mfloat-abi=hard")
# Before vitasdk's own file, which would leave them empty and define DEBUG.
set(CMAKE_C_FLAGS "${ROR_VITA_FLAGS}" CACHE STRING "c flags")
set(CMAKE_CXX_FLAGS "${ROR_VITA_FLAGS}" CACHE STRING "c++ flags")
set(CMAKE_C_FLAGS_DEBUG "-O0 -g" CACHE STRING "c Debug flags")
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g" CACHE STRING "c++ Debug flags")
if(NOT DEFINED ENV{VITASDK})
    set(ENV{VITASDK} /usr/local/vitasdk)
endif()
include($ENV{VITASDK}/share/vita.toolchain.cmake)
