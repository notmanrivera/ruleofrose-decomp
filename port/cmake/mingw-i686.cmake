# 32-bit Windows with MinGW-w64 (i686-w64-mingw32), from Linux or from MSYS2's
# mingw32 environment (there the compilers are plain gcc/g++ and this file is
# not needed). MSVC cannot build the game objects: they use GCC's
# __asm__("label") names for the functions still in assembly.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)
set(ROR_MINGW_PREFIX i686-w64-mingw32 CACHE STRING "MinGW-w64 tool prefix")
# The runtime uses std::thread and std::mutex, so it needs the "posix"
# thread model (winpthreads). Debian and Ubuntu ship both and default to
# "win32"; MSYS2's compilers are "posix" already.
find_program(ROR_MINGW_GXX_POSIX ${ROR_MINGW_PREFIX}-g++-posix)
if(ROR_MINGW_GXX_POSIX)
  set(CMAKE_C_COMPILER ${ROR_MINGW_PREFIX}-gcc-posix)
  set(CMAKE_CXX_COMPILER ${ROR_MINGW_PREFIX}-g++-posix)
else()
  set(CMAKE_C_COMPILER ${ROR_MINGW_PREFIX}-gcc)
  set(CMAKE_CXX_COMPILER ${ROR_MINGW_PREFIX}-g++)
endif()
set(CMAKE_RC_COMPILER ${ROR_MINGW_PREFIX}-windres)
set(CMAKE_FIND_ROOT_PATH /usr/${ROR_MINGW_PREFIX})
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
