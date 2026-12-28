# 32-bit ARM Linux (ARMv7-A, NEON, hard float) from another machine: the
# processor of the PS Vita, with an operating system that can run the port's
# tests. The program runs under qemu-arm (qemu-user):
#   apt-get install g++-arm-linux-gnueabihf qemu-user
#   cmake -S port -B build/port-arm -G Ninja -DROR_SDL3=fetch -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/linux-armhf.cmake
#   cmake --build build/port-arm
#   ROR_RUN="qemu-arm -L /usr/arm-linux-gnueabihf" port/tools/smoke.sh build/port-arm/rorpc
# -DROR_ARM_MODE=thumb builds Thumb-2 code instead of ARM code.
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR armv7l)
set(ROR_ARM_PREFIX arm-linux-gnueabihf CACHE STRING "Cross tools' prefix")
set(ROR_ARM_MODE arm CACHE STRING "Instruction set: arm or thumb")
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES ROR_ARM_PREFIX ROR_ARM_MODE)
set(CMAKE_C_COMPILER ${ROR_ARM_PREFIX}-gcc)
set(CMAKE_CXX_COMPILER ${ROR_ARM_PREFIX}-g++)
# -mfpu=neon, not neon-vfpv4: the Cortex-A9 has no fused multiply-add.
set(ROR_ARM_FLAGS "-march=armv7-a -mtune=cortex-a9 -mfpu=neon -mfloat-abi=hard -m${ROR_ARM_MODE}")
set(CMAKE_C_FLAGS_INIT "${ROR_ARM_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "${ROR_ARM_FLAGS}")
set(CMAKE_FIND_ROOT_PATH /usr/${ROR_ARM_PREFIX})
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
# SDL3 without the machine's own X11 or Wayland: its dummy and offscreen
# drivers are what the tests use.
set(ENV{PKG_CONFIG_LIBDIR} "/usr/lib/${ROR_ARM_PREFIX}/pkgconfig:/usr/${ROR_ARM_PREFIX}/lib/pkgconfig")
set(SDL_UNIX_CONSOLE_BUILD ON CACHE BOOL "")
