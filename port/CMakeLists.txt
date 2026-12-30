# The PC port, milestone 1 of the PC port plan (notes/research/duet-2026-12/report.md, task 4):
# the game's C++ (src/, all 129 files) compiled for 32-bit x86 (or ARM) and linked into
# rorpc, with stubs for everything still in assembly and for the PS2 SDK.
# The PS2 build (tools/configure.py, ninja) does not read this directory.
#
#   cmake -S port -B build/port -G Ninja -DCMAKE_TOOLCHAIN_FILE=$PWD/port/cmake/linux-i686.cmake
#   cmake --build build/port
#   build/port/rorpc --iso <your disc image>
#
# See port/README.md.
cmake_minimum_required(VERSION 3.20)
project(rorpc C CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "The port is 32-bit (the game's pointers are 4 bytes): configure with "
        "-DCMAKE_TOOLCHAIN_FILE=port/cmake/linux-i686.cmake, port/cmake/mingw-i686.cmake or port/cmake/linux-armhf.cmake")
endif()
if(MSVC)
    message(FATAL_ERROR "MSVC cannot compile the game's sources (GCC asm labels, GNU C++98 "
        "extensions): use MinGW-w64 (port/cmake/mingw-i686.cmake, or MSYS2's mingw32 shell)")
endif()
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    # -O0: the decompiled code is not yet free of undefined behaviour.
    set(CMAKE_BUILD_TYPE Debug)
endif()
# On a PS Vita all but that code is optimised, SDL too, which there draws with the processor.
# As an option, for it to reach a build directory that is there already.
if(VITA)
    add_compile_options(-O2 -fno-strict-aliasing)
endif()

# x86, or the ARMv7-A of the PS Vita (port/cmake/linux-armhf.cmake).
set(ROR_ARM FALSE)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^arm")
    set(ROR_ARM TRUE)
endif()

set(ROR_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(ROR_GEN ${CMAKE_CURRENT_BINARY_DIR}/gen)
find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)

# ---------------------------------------------------------------- SDL3
set(ROR_SDL3 "auto" CACHE STRING "Where SDL3 comes from: auto (installed, else fetched), system, fetch")
set_property(CACHE ROR_SDL3 PROPERTY STRINGS auto system fetch)
if(NOT ROR_SDL3 STREQUAL "fetch")
    find_package(SDL3 3.2 CONFIG QUIET)
    if(NOT SDL3_FOUND AND ROR_SDL3 STREQUAL "system")
        message(FATAL_ERROR "SDL3 not found (ROR_SDL3=system): set SDL3_DIR, or use -DROR_SDL3=fetch")
    endif()
endif()
if(NOT SDL3_FOUND)
    # Pinned release, built static for this target (zlib license).
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
    set(SDL_AUDIO ON CACHE BOOL "" FORCE)
    set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
    set(SDL_GPU OFF CACHE BOOL "" FORCE)
    set(SDL_DIALOG ON CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3
        URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
        URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(SDL3)
    message(STATUS "SDL3: 3.4.22, built here (static)")
else()
    message(STATUS "SDL3: ${SDL3_VERSION} from ${SDL3_DIR}")
endif()
if(TARGET SDL3::SDL3-static AND NOT TARGET SDL3::SDL3)
    set(ROR_SDL3_TARGET SDL3::SDL3-static)
else()
    set(ROR_SDL3_TARGET SDL3::SDL3)
endif()

# Not position independent: the game's data are absolute symbols at the PS2
# addresses, and the executable must stay out of the PS2's address range.
set(ROR_NO_PIE)
if(NOT WIN32)
    set(ROR_NO_PIE -fno-pie)
endif()
# MinGW lays bitfields out the MSVC way by default (-mms-bitfields): the GS
# registers' u_long64 bitfields (include/sdk/libgraph.h) then take more room
# and sceGsDBuff, MagSystem ... fail their size asserts. Use GCC's own layout,
# the one the PS2 and Linux builds have.
if(MINGW)
    list(APPEND ROR_NO_PIE -mno-ms-bitfields)
endif()

# What the sources take for granted and ARM's compilers do otherwise: `char`
# has a sign, an enum takes 4 bytes, a product and a sum round twice. The tables
# are for the crash reports: C code has none on ARM.
set(ROR_ARM_OPTIONS)
if(ROR_ARM)
    set(ROR_ARM_OPTIONS -fsigned-char -fno-short-enums -ffp-contract=off -funwind-tables)
endif()

# The PS2's memory at another place than the PS2's, as on a system that does not
# let a program choose (a PS Vita). The names of the game's data become places in
# it, and the pointers inside the game's data are corrected when it is loaded
# (guest_pointers_install). Empty: at 0x00100000, as ever.
set(ROR_GUEST_AT "" CACHE STRING "Where the PS2's 0x00100000 lies: an address such as 0x41200000, or `program`: an array of the program's")
set(ROR_PROGRAM_AT "" CACHE STRING "Linux: where the program itself starts, such as 0x81000000, or `any`: where the system puts it (x86)")
set(ROR_PLACE)
if(ROR_PROGRAM_AT STREQUAL "any")
    # The loader corrects the program's addresses, in its code too, as a Vita's does.
    set(ROR_PLACE -pie -Wl,-z,notext)
elseif(ROR_PROGRAM_AT)
    set(ROR_PLACE -no-pie -Wl,-Ttext-segment=${ROR_PROGRAM_AT})
endif()
set(ROR_MOVED_DEFINITIONS)
set(ROR_MOVED)
if(ROR_GUEST_AT)
    if(WIN32)
        message(FATAL_ERROR "ROR_GUEST_AT is for Linux: on Windows the program itself lies at the PS2's addresses (tools/pe_script.py)")
    endif()
    list(APPEND ROR_MOVED_DEFINITIONS ROR_GUEST_MOVED)
    set(ROR_MOVED --moved)
    if(ROR_GUEST_AT STREQUAL "program")
        list(APPEND ROR_MOVED_DEFINITIONS ROR_GUEST_IN_PROGRAM)
    elseif(ROR_GUEST_AT MATCHES "^0x[0-9A-Fa-f]+$")
        list(APPEND ROR_MOVED --ram-at ${ROR_GUEST_AT})
    else()
        message(FATAL_ERROR "ROR_GUEST_AT: an address (0x...) or `program`, not `${ROR_GUEST_AT}`")
    endif()
endif()

# 64 MB more than the PS2 has, for --improve models. Without them the program
# asks for 31 MB in place of 95.
option(ROR_MORE_MEMORY "Room for --improve models (64 MB)" ON)
if(NOT ROR_MORE_MEMORY)
    list(APPEND ROR_MOVED_DEFINITIONS ROR_NO_MORE_MEMORY)
endif()

# ---------------------------------------------------------------- the game
# The same sources and options as tools/host_check.py (TARGET_PC,
# NON_MATCHING, AVOID_UB), compiled for real. -ffunction-sections lets
# gen_link.py see which function calls which (boot_path.md).
file(GLOB_RECURSE ROR_GAME_SOURCES CONFIGURE_DEPENDS ${ROR_ROOT}/src/*.cpp)
# src/sdk (Sony's libraries, newlib among them) is PS2 only: the host's C
# library and port/src/sdk stand in for it. host_check.py skips it too.
list(FILTER ROR_GAME_SOURCES EXCLUDE REGEX "/src/sdk/")
# So is src/rx (the RX library: sound, files, threads, notes/RX.md): it drives
# the IOP, and port/src/sdk/rx*.cpp have the host's versions.
list(FILTER ROR_GAME_SOURCES EXCLUDE REGEX "/src/rx/")
# What the PS2 compiler generated and src/ leaves to the ELF.
list(APPEND ROR_GAME_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/game/linkonce.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/i3d/i3dvu.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/enhance.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/map.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/goal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/film.cpp ${CMAKE_CURRENT_SOURCE_DIR}/src/game/dev.cpp ${CMAKE_CURRENT_SOURCE_DIR}/src/game/hide.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/dress.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/photo.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/captions.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/wide.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/find.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/saves.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/keycaps.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game/letters.cpp)
list(LENGTH ROR_GAME_SOURCES ROR_GAME_COUNT)
add_library(ror_game OBJECT ${ROR_GAME_SOURCES})
target_include_directories(ror_game PRIVATE ${ROR_ROOT}/src ${ROR_ROOT}/include ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(ror_game PRIVATE TARGET_PC NON_MATCHING AVOID_UB ROR_ENHANCE ${ROR_MOVED_DEFINITIONS})
# Aligned functions: a pointer to member with bit 0 set is a virtual one on x86,
# and the game takes such pointers to functions its sources define as extern "C".
target_compile_options(ror_game PRIVATE
    -falign-functions=16
    # Methods take `this` on the stack, as the extern "C" functions that
    # stand for some of them do.
    $<$<BOOL:${WIN32}>:-mabi=sysv>
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++98>
    -fno-exceptions -fno-strict-aliasing -fno-stack-protector ${ROR_NO_PIE}
    -ffunction-sections -fdata-sections -w
    # Ubuntu's gcc turns snprintf into __snprintf_chk when it optimises, which
    # is not among the game's functions.
    -U_FORTIFY_SOURCE
    # Paths in __FILE__ and the debug info relative to src/, as on the PS2.
    -ffile-prefix-map=${ROR_ROOT}/src/=
    ${ROR_ARM_OPTIONS})
# The PS2 rounds every result to a float. The x87 keeps 64 bits between one
# operation and the next, so `a * b + c * d` often ends one bit away; SSE rounds
# each time, as ARM's VFP does. -mtune is what makes it safe: for a Pentium Pro
# GCC copies structs through the plain registers, as without SSE. For a newer
# processor it takes 16 bytes at once, from a multiple of 16, and the game's
# are not all at one (i3dCopyMatrixRowsCopy). tools/aligned_moves.py checks that there
# are none, so any stack will do for the game's code, too.
option(ROR_GAME_SSE "x86: the game's floats in SSE, rounded after each operation (changes the pictures a little)" OFF)
if(ROR_GAME_SSE AND NOT ROR_ARM)
    target_compile_options(ror_game PRIVATE -msse2 -mfpmath=sse -mtune=i686 -fno-tree-vectorize)
endif()
# With it, towards zero and with denormals as zero, as the PS2's own unit does
# (tools/zero_calls.py; README.md says what it leaves out).
option(ROR_GAME_ZERO "On x86 with ROR_GAME_SSE: the game's floats round towards zero" OFF)
if(ROR_GAME_ZERO)
    if(NOT ROR_ARM AND NOT ROR_GAME_SSE)
        message(FATAL_ERROR "On x86 ROR_GAME_ZERO needs ROR_GAME_SSE=ON")
    endif()
    list(APPEND ROR_MOVED_DEFINITIONS ROR_GAME_ZERO)
endif()
set(ROR_GAME_OPT "" CACHE STRING "Flags after the others for the game's own code, such as -O1")
target_compile_options(ror_game PRIVATE $<$<BOOL:${VITA}>:-O0> ${ROR_GAME_OPT})
# The two files of it where a PS Vita spends its time. The others wait: all of it at -O1 stops at
# the first room. Not on x86, whose old unit rounds elsewhere then; with ROR_GAME_SSE it does not.
option(ROR_GAME_QUICK "Optimise src/mw/i3d.cpp and src/mag/magscenerender.cpp" ${ROR_ARM})
if(ROR_GAME_QUICK)
    set_source_files_properties(${ROR_ROOT}/src/mw/i3d.cpp ${ROR_ROOT}/src/mag/magscenerender.cpp
        PROPERTIES COMPILE_OPTIONS "-O1;-fno-strict-aliasing;-ffp-contract=off")
endif()
# The PS2's asinf, acosf, atanf, atan2f and tanf (src/sdk/ps2math.c) for the game's code,
# in place of the C library's: newlib's source, with its two options for the EE's floats
# as tools/configure.py has them. In SSE on x86 whatever the game's own code uses, so
# that every system gives the same. The PS2's compiler cut every constant towards zero:
# tools/cut_constants.py writes them so in a copy, and -frounding-math leaves what is
# worked out from constants alone (pi + tiny) to the program, which cuts too.
set(ROR_NEWLIB ${ROR_ROOT}/src/third_party/newlib)
set(ROR_PS2_MATH src/sdk/ps2math.c)
foreach(ROR_FILE math/ef_acos math/ef_asin math/ef_atan2 math/ef_sqrt math/ef_rem_pio2 math/kf_rem_pio2 math/kf_tan
        math/sf_atan math/sf_tan math/sf_floor common/sf_scalbn common/sf_copysign)
    get_filename_component(ROR_NAME ${ROR_FILE} NAME)
    add_custom_command(OUTPUT ${ROR_GEN}/ps2math/${ROR_NAME}.c
        COMMAND ${CMAKE_COMMAND} -E make_directory ${ROR_GEN}/ps2math
        COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/tools/cut_constants.py ${ROR_NEWLIB}/libm/${ROR_FILE}.c
            ${ROR_GEN}/ps2math/${ROR_NAME}.c
        DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tools/cut_constants.py ${ROR_NEWLIB}/libm/${ROR_FILE}.c VERBATIM)
    list(APPEND ROR_PS2_MATH ${ROR_GEN}/ps2math/${ROR_NAME}.c)
endforeach()
add_library(ror_ps2_math OBJECT ${ROR_PS2_MATH})
# But 1 - 1e-30 and 1 + 1e-30 in its square root the PS2's compiler worked out in more
# bits, where both are 1: so its root is the nearest float, not one cut off.
set_source_files_properties(${ROR_GEN}/ps2math/ef_sqrt.c PROPERTIES COMPILE_OPTIONS -fno-rounding-math)
target_include_directories(ror_ps2_math PRIVATE ${ROR_NEWLIB}/gcc ${ROR_NEWLIB}/libc/include ${ROR_NEWLIB}/libm/common)
target_compile_definitions(ror_ps2_math PRIVATE _FLT_LARGEST_EXPONENT_IS_NORMAL _FLT_NO_DENORMALS
    __ieee754_acosf=ror_ps2_e_acosf __ieee754_asinf=ror_ps2_e_asinf __ieee754_atan2f=ror_ps2_e_atan2f __ieee754_sqrtf=ror_ps2_e_sqrtf
    __ieee754_rem_pio2f=ror_ps2_e_rem_pio2f __kernel_rem_pio2f=ror_ps2_k_rem_pio2f __kernel_tanf=ror_ps2_k_tanf
    atanf=ror_ps2_atanf tanf=ror_ps2_tanf floorf=ror_ps2_floorf scalbnf=ror_ps2_scalbnf copysignf=ror_ps2_copysignf)
target_compile_options(ror_ps2_math PRIVATE -O2 -w -frounding-math -ffp-contract=off -fno-strict-aliasing -fno-stack-protector ${ROR_NO_PIE} ${ROR_ARM_OPTIONS})
if(NOT ROR_ARM)
    target_compile_options(ror_ps2_math PRIVATE -msse2 -mfpmath=sse -mtune=i686)
endif()
# The game's calls get their names in tools/game_symbols.syms.
# To tell whether a fault comes from a draft of i3d that does not match yet.
option(ROR_I3D_FROM_ELF "Run i3d functions without matching C from the ELF, not from their drafts" OFF)
if(ROR_I3D_FROM_ELF)
    set_source_files_properties(${ROR_ROOT}/src/mw/i3d.cpp PROPERTIES COMPILE_OPTIONS -UNON_MATCHING)
endif()
# For --sample where the system does not let one thread look at another (src/host/sampler.cpp).
option(ROR_CALLS "The game's functions say when they begin and end: slower, for --sample" OFF)
if(ROR_CALLS)
    target_compile_options(ror_game PRIVATE -finstrument-functions)
endif()
# The game's main, renamed: the port's main (port/src/host/main.cpp) calls it.
set_source_files_properties(${ROR_ROOT}/src/unk/002043DC.cpp PROPERTIES
    COMPILE_DEFINITIONS main=ror_game_main)

# ---------------------------------------------------------------- the runtime
# What draws with the graphics card (host/gsgl.h).
set(ROR_CARD src/host/gsgl.cpp src/host/gsgl_queue.cpp)
if(VITA)
    set(ROR_CARD src/host/gsgxm.cpp)
endif()
add_library(ror_runtime OBJECT
    src/host/crash.cpp
    src/host/ee.cpp
    src/host/enhance.cpp
    src/host/input.cpp
    src/host/dma.cpp
    src/host/gif.cpp
    src/host/gs.cpp
    ${ROR_CARD}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/host/smooth.cpp
    src/host/room.cpp
    src/host/sampler.cpp
    src/host/stage.cpp
    src/host/start.cpp
    src/host/tour.cpp
    src/host/guest_memory.cpp
    src/host/keep.cpp
    src/host/main.cpp
    src/host/options.cpp
    src/host/language.cpp src/host/keywords.cpp src/host/sharptext.cpp src/host/newtex.cpp src/host/gallery.cpp src/host/feats.cpp
    src/host/launcher.cpp src/host/chalk.cpp
    src/host/sha1.cpp
    src/host/stubs.cpp
    src/host/vfs.cpp
    src/host/video.cpp
    src/host/vu.cpp
    src/host/vu1.cpp
    src/host/film.cpp
    src/host/mpeg2.cpp
    src/sdk/kernel.cpp
    src/sdk/libcdvd.cpp
    src/sdk/libdma.cpp
    src/sdk/libmpeg.cpp
    src/sdk/rxsnd.cpp
    src/sdk/rxsndse.cpp
    src/sdk/rxsys.cpp
    src/sdk/libgraph.cpp
    src/sdk/libmc.cpp
    src/sdk/libpad.cpp
    src/sdk/misc.cpp
    src/sdk/rxfile.cpp
    src/sdk/sif.cpp)
target_compile_features(ror_runtime PRIVATE cxx_std_17)
target_include_directories(ror_runtime PRIVATE ${ROR_ROOT}/include ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(ror_runtime PRIVATE TARGET_PC ${ROR_MOVED_DEFINITIONS})
target_compile_options(ror_runtime PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_NO_PIE} ${ROR_ARM_OPTIONS})
if(WIN32)
    # Windows only promises stacks aligned to 4 bytes; SSE needs 16.
    target_compile_options(ror_runtime PRIVATE -mstackrealign)
endif()
# The PS2's float arithmetic needs SSE (its rounding mode, no x87 precision).
# ARM's VFP has both; -frounding-math keeps GCC from turning conversions into
# NEON's, which always round to the nearest (host/simd.h).
set(ROR_FLOAT_OPTIONS "-msse4.1;-mfpmath=sse")
if(ROR_ARM)
    # Without the vectors GCC makes of floats side by side: it packs them on the
    # stack, one at a time, and a Cortex-A9 waits when it reads them back as one.
    set(ROR_FLOAT_OPTIONS "-frounding-math;-fno-tree-slp-vectorize")
endif()
set_source_files_properties(src/host/dma.cpp src/host/ee.cpp src/host/film.cpp src/host/gif.cpp src/host/gs.cpp src/host/mpeg2.cpp
    src/host/vu.cpp src/host/vu1.cpp src/host/chalk.cpp src/host/smooth.cpp src/host/stage.cpp src/host/gsgl.cpp src/host/gsgl_queue.cpp
    src/host/gsgxm.cpp src/host/newtex.cpp PROPERTIES
    COMPILE_OPTIONS "${ROR_FLOAT_OPTIONS};-O2;-fno-math-errno;-fno-trapping-math")
# i3d's portable routines are the game's sources, but do the vector unit's
# arithmetic: the same floats, and optimised in every build. Their data need not
# be at a multiple of 16 (see ROR_GAME_SSE).
set(ROR_I3DVU_OPTIONS "-O2;-fno-math-errno;-fno-trapping-math")
if(ROR_ARM)
    list(APPEND ROR_I3DVU_OPTIONS -frounding-math)
else()
    list(APPEND ROR_I3DVU_OPTIONS -msse2 -mfpmath=sse -mtune=i686 -fno-tree-vectorize)
    if(WIN32)
        list(APPEND ROR_I3DVU_OPTIONS -mstackrealign)
    endif()
endif()
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/src/i3d/i3dvu.cpp PROPERTIES
    COMPILE_OPTIONS "${ROR_I3DVU_OPTIONS}")
if(ROR_CALLS)
    target_compile_definitions(ror_runtime PRIVATE ROR_CALLS)
endif()
option(ROR_VU_CHECK "Compare every vector unit program with the plain interpreter (slow)" OFF)
if(ROR_VU_CHECK)
    target_compile_definitions(ror_runtime PRIVATE ROR_VU_CHECK)
endif()
# The disc image is over 2 GB; a 32-bit off_t cannot reach its end.
target_compile_definitions(ror_runtime PRIVATE _FILE_OFFSET_BITS=64)
target_link_libraries(ror_runtime PRIVATE ${ROR_SDL3_TARGET})
if(WIN32)
    # C99 printf (%zu, %lld) instead of msvcrt's.
    target_compile_definitions(ror_runtime PRIVATE __USE_MINGW_ANSI_STDIO=1)
endif()

# ---------------------------------------------------------------- the link
# gen_link.py reads both sets of objects and writes stubs for whatever is
# still undefined, absolute symbols for the game's data, and two reports
# (missing.tsv, boot_path.md). See its docstring.
set(ROR_LEADING_UNDERSCORE)
if(WIN32)
    set(ROR_LEADING_UNDERSCORE --leading-underscore)
endif()
get_filename_component(ROR_BINDIR ${CMAKE_CXX_COMPILER} DIRECTORY)
string(REGEX REPLACE "g\\+\\+(-[0-9.]+)?$" "" ROR_TOOL_PREFIX ${CMAKE_CXX_COMPILER})
string(REGEX REPLACE "clang\\+\\+(-[0-9.]+)?$" "" ROR_TOOL_PREFIX ${ROR_TOOL_PREFIX})
# How the generated C passes arguments (gen_link.py).
set(ROR_ABI)
if(ROR_ARM)
    set(ROR_ABI --aapcs)
endif()
find_program(ROR_NM NAMES ${CMAKE_NM} ${ROR_TOOL_PREFIX}nm nm REQUIRED)
find_program(ROR_OBJDUMP NAMES ${CMAKE_OBJDUMP} ${ROR_TOOL_PREFIX}objdump objdump REQUIRED)
find_program(ROR_CXXFILT NAMES ${ROR_TOOL_PREFIX}c++filt c++filt REQUIRED)

# The game defines the global operator new and delete (its own heap, on
# top of BedMemory), which would also serve libstdc++, SDL's C++ users and
# the runtime before the game's heapInit. So the game's objects are linked
# into one relocatable object first, where those four are renamed for the
# game's code alone (port/tools/game_symbols.syms).
set(ROR_SYM_PREFIX "")
if(WIN32)
    set(ROR_SYM_PREFIX "_")
endif()
find_program(ROR_OBJCOPY NAMES ${CMAKE_OBJCOPY} ${ROR_TOOL_PREFIX}objcopy objcopy REQUIRED)
file(READ ${CMAKE_CURRENT_SOURCE_DIR}/tools/game_symbols.syms ROR_SYMS)
string(REGEX REPLACE "(^|\n)([^#\n][^ \n]*) ([^\n]+)" "\\1${ROR_SYM_PREFIX}\\2 ${ROR_SYM_PREFIX}\\3" ROR_SYMS "${ROR_SYMS}")
file(WRITE ${ROR_GEN}/game_symbols.syms "${ROR_SYMS}")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS tools/game_symbols.syms)
set(ROR_M32 -m32)
if(ROR_ARM)
    set(ROR_M32)
endif()
file(GENERATE OUTPUT ${ROR_GEN}/game_objects.rsp
    CONTENT "$<JOIN:$<TARGET_OBJECTS:ror_game>,\n>\n")
add_custom_command(OUTPUT ${ROR_GEN}/game.o
    COMMAND ${CMAKE_CXX_COMPILER} ${CMAKE_CXX_COMPILER_ARG1} ${ROR_M32} -r -nostdlib
        -o ${ROR_GEN}/game.o @${ROR_GEN}/game_objects.rsp
    COMMAND ${ROR_OBJCOPY} --redefine-syms=${ROR_GEN}/game_symbols.syms ${ROR_GEN}/game.o
    DEPENDS $<TARGET_OBJECTS:ror_game> ${ROR_GEN}/game_objects.rsp ${ROR_GEN}/game_symbols.syms
    COMMENT "game.o: the 129 game objects, with the game's operator new renamed"
    VERBATIM)

file(GENERATE OUTPUT ${ROR_GEN}/runtime_objects.txt
    CONTENT "$<JOIN:$<TARGET_OBJECTS:ror_runtime>,\n>\n")
set(ROR_GEN_OUTPUTS ${ROR_GEN}/ror_stubs.c ${ROR_GEN}/ror_guest_names.c ${ROR_GEN}/ror_guest.ld
    ${ROR_GEN}/missing.tsv ${ROR_GEN}/boot_path.md)
set(ROR_GEN_SOURCES ${ROR_GEN}/ror_stubs.c ${ROR_GEN}/ror_guest_names.c)
if(ROR_MOVED)
    list(APPEND ROR_GEN_OUTPUTS ${ROR_GEN}/ror_guest_pointers.c)
    list(APPEND ROR_GEN_SOURCES ${ROR_GEN}/ror_guest_pointers.c)
endif()
add_custom_command(OUTPUT ${ROR_GEN_OUTPUTS}
    COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_link.py
        --nm ${ROR_NM} --objdump ${ROR_OBJDUMP} --cxxfilt ${ROR_CXXFILT}
        --out-dir ${ROR_GEN} ${ROR_LEADING_UNDERSCORE} ${ROR_ABI} ${ROR_MOVED}
        --game-objects 1 --objects-from ${ROR_GEN}/runtime_objects.txt ${ROR_GEN}/game.o
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_link.py ${ROR_ROOT}/tools/ror_symbols.py
        ${ROR_ROOT}/symbols/symbol_addrs.txt ${ROR_ROOT}/config/symbol_addrs_manual.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/data/guest_pointers.tsv ${CMAKE_CURRENT_SOURCE_DIR}/data/guest_pointers_settled.tsv
        ${ROR_ROOT}/config/splits.tsv ${ROR_GEN}/runtime_objects.txt ${ROR_GEN}/game.o
        $<TARGET_OBJECTS:ror_runtime>
    COMMENT "gen_link.py: stubs and guest symbols for what the C code does not define"
    VERBATIM)

set(ROR_GAME_LINKED ${ROR_GEN}/game.o)
if(ROR_GAME_ZERO)
    set(ROR_GAME_LINKED ${ROR_GEN}/game_zero.o)
    set(ROR_ZERO_FOR)
    if(ROR_ARM)
        set(ROR_ZERO_FOR --arm)
    elseif(WIN32)
        set(ROR_ZERO_FOR --leading-underscore)
    endif()
    add_custom_command(OUTPUT ${ROR_GEN}/game_zero.o ${ROR_GEN}/zero_calls.c
        COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/tools/zero_calls.py ${ROR_GEN}/game.o ${ROR_GEN}
            --objdump ${ROR_OBJDUMP} ${ROR_ZERO_FOR}
        COMMAND ${ROR_OBJCOPY} --redefine-syms=${ROR_GEN}/zero_calls.syms ${ROR_GEN}/game.o ${ROR_GEN}/game_zero.o
        DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tools/zero_calls.py ${ROR_GEN}/game.o ${ROR_GEN}/ror_stubs.c ${ROR_GEN}/ror_guest.ld VERBATIM)
    list(APPEND ROR_GEN_SOURCES ${ROR_GEN}/zero_calls.c)
endif()
set_source_files_properties(${ROR_GAME_LINKED} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
add_executable(rorpc
    ${ROR_GAME_LINKED} $<TARGET_OBJECTS:ror_runtime> $<TARGET_OBJECTS:ror_ps2_math>
    ${ROR_GEN_SOURCES})
set_source_files_properties(${ROR_GEN_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-w;-fno-stack-protector;${ROR_ARM_OPTIONS};$<$<BOOL:${WIN32}>:-mabi=sysv>")
target_include_directories(rorpc PRIVATE src/host)
target_compile_options(rorpc PRIVATE ${ROR_NO_PIE})
target_link_libraries(rorpc PRIVATE ${ROR_SDL3_TARGET})
# The guest symbols, as an implicit linker script.
target_link_options(rorpc PRIVATE ${ROR_GEN}/ror_guest.ld)
set_property(TARGET rorpc APPEND PROPERTY LINK_DEPENDS ${ROR_GEN}/ror_guest.ld)
if(WIN32)
    # The program itself takes the PS2's addresses, not relocated (pe_script.py).
    execute_process(COMMAND ${CMAKE_CXX_COMPILER} -print-prog-name=ld OUTPUT_VARIABLE ROR_LD
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    execute_process(COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/pe_script.py
        ${ROR_LD} ${CMAKE_CURRENT_BINARY_DIR}/pe.ld RESULT_VARIABLE ROR_PE_SCRIPT)
    if(ROR_PE_SCRIPT)
        message(FATAL_ERROR "pe_script.py failed")
    endif()
    # The icon and the manifest; no console window when it is double-clicked.
    enable_language(RC)
    target_sources(rorpc PRIVATE res/rorpc.rc)
    set_property(SOURCE res/rorpc.rc APPEND PROPERTY OBJECT_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/res/rorpc.ico;${CMAKE_CURRENT_SOURCE_DIR}/res/rorpc.manifest")
    set_target_properties(rorpc PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_options(rorpc PRIVATE -Wl,--image-base=0x00100000 -Wl,--disable-dynamicbase
        -Wl,-T,${CMAKE_CURRENT_BINARY_DIR}/pe.ld
        -Wl,--stack,0x800000 -static -static-libgcc -static-libstdc++)
elseif(VITA)
    # All of pthread: libstdc++ only asks whether its functions are there (weak
    # names), and a static library gives none for that. std::thread then throws,
    # and mutexes and condition variables do nothing, without a word at link time.
    target_link_libraries(rorpc PRIVATE -Wl,--whole-archive pthread -Wl,--no-whole-archive m)
    # rorpc.vpk, the package to install: the program as the system wants it, its
    # name and an icon of our own. Nothing of the game's is in it; the player puts
    # a disc's image in ux0:data/ruleofrose (notes/VITA_TEST.md). "Safe" (no
    # UNSAFE below) is enough for that folder. No MEMSIZE and no ATTRIBUTE2 in
    # param.sfo: the usual 256 MB will do (notes/VITA.md, section 1).
    include($ENV{VITASDK}/share/vita.cmake)
    # vita-elf-create puts its tables between the code and the data, which start on 64 KB: by
    # chance the gap was too small once (3,512 bytes, 2026-12-28). This keeps one always.
    target_link_options(rorpc PRIVATE -Wl,--defsym=__sce_headroom=0x10000)
    set(ROR_VITA_ID "RORP00001" CACHE STRING "The package's title id: four letters and five digits")
    add_custom_command(OUTPUT ${ROR_GEN}/icon0.png
        COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/tools/vita_icon.py ${ROR_GEN}/icon0.png
        DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tools/vita_icon.py VERBATIM)
    # The names for --sample: what the program itself has of them.
    add_custom_command(OUTPUT ${ROR_GEN}/functions.txt
        COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/tools/function_names.py ${ROR_NM} $<TARGET_FILE:rorpc> ${ROR_GEN}/functions.txt
        DEPENDS rorpc ${CMAKE_CURRENT_SOURCE_DIR}/tools/function_names.py VERBATIM)
    target_link_libraries(rorpc PRIVATE SceKernelThreadMgr_stub SceLibKernel_stub)
    vita_create_self(eboot.bin rorpc)
    vita_create_vpk(rorpc.vpk ${ROR_VITA_ID} eboot.bin VERSION 01.00 NAME "Rule of Rose (port)"
        FILE ${ROR_GEN}/icon0.png sce_sys/icon0.png
        FILE ${ROR_GEN}/functions.txt functions.txt)
else()
    # -rdynamic: names in the crash report's backtrace.
    target_link_options(rorpc PRIVATE -rdynamic)
    if(ROR_PLACE)
        target_link_options(rorpc PRIVATE ${ROR_PLACE})
    else()
        target_link_options(rorpc PRIVATE -no-pie)
    endif()
    if(ROR_ARM AND NOT ROR_PLACE)
        # x86 programs start at 0x08048000; ARM's at 0x10000, in the way of the
        # PS2's memory (PS2_RAM and PS2_RAM_END, host/runtime.h).
        target_link_options(rorpc PRIVATE -Wl,-Ttext-segment=0x08000000)
    endif()
    target_link_libraries(rorpc PRIVATE m)
endif()

# ---------------------------------------------------------------- tests
# `cmake --build DIR --target arith arith-plain`, then tests/arith.sh DIR: the
# runtime's arithmetic, printed, to compare between processors. arith-plain has
# host/simd.h's own operations where there is SSE too.
find_package(Threads REQUIRED)
set(ROR_TESTS arith)
if(NOT WIN32 AND NOT VITA)      # <windows.h> brings the compiler's SSE header along
    list(APPEND ROR_TESTS arith-plain)
endif()
foreach(ROR_TEST ${ROR_TESTS})
    add_executable(${ROR_TEST} EXCLUDE_FROM_ALL tests/arith.cpp tests/arith_ee.cpp tests/arith_vif.cpp tests/arith_film.cpp tests/arith_vu1.cpp tests/arith_skin.cpp tests/no_gl.cpp
        src/host/dma.cpp src/host/vu.cpp src/host/vu1.cpp src/host/gs.cpp src/host/stage.cpp $<TARGET_OBJECTS:ror_ps2_math>)
    target_compile_features(${ROR_TEST} PRIVATE cxx_std_17)
    target_include_directories(${ROR_TEST} PRIVATE ${ROR_ROOT}/include src src/host)
    target_compile_definitions(${ROR_TEST} PRIVATE TARGET_PC ROR_VU_CHECK)
    target_compile_options(${ROR_TEST} PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_ARM_OPTIONS}
        ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
    target_link_libraries(${ROR_TEST} PRIVATE Threads::Threads m)
    if(ROR_NO_PIE AND NOT WIN32)    # ror_ps2_math is built for a fixed address
        target_link_options(${ROR_TEST} PRIVATE -no-pie)
    endif()
endforeach()
if(TARGET arith-plain)
    target_compile_definitions(arith-plain PRIVATE ROR_PLAIN_SIMD)
endif()
# On a Vita: rorarith.vpk, a package to install that compares by itself. All of
# pthread, as for rorpc above: without it the first std::thread stops the program.
if(VITA)
    target_link_options(arith PRIVATE -Wl,--defsym=__sce_headroom=0x10000)    # as rorpc
    target_link_libraries(arith PRIVATE -Wl,--whole-archive pthread -Wl,--no-whole-archive SceCtrl_stub SceDisplay_stub ScePower_stub
        -Wl,--wrap=malloc,--wrap=free,--wrap=memcpy,--wrap=__errno,--wrap=__emutls_get_address)      # see tests/arith.cpp
    vita_create_self(arith.bin arith)
    vita_create_vpk(rorarith.vpk RORP00003 arith.bin VERSION 01.00 NAME "Rule of Rose (port): arithmetic test"
        FILE ${ROR_GEN}/icon0.png sce_sys/icon0.png
        FILE ${CMAKE_CURRENT_SOURCE_DIR}/tests/arith.sums arith.sums)
endif()

# `cmake --build DIR --target card && DIR/card`: lists of GS commands drawn by the
# processor and by the graphics card, and compared (tests/card.cpp). On a Vita
# the target is rorcard.vpk, a package to install: it needs no disc.
set(ROR_CARD_SOURCES tests/card.cpp tests/no_gl.cpp src/host/gs.cpp ${ROR_CARD})
if(NOT VITA)
    list(APPEND ROR_CARD_SOURCES src/host/stage.cpp)
endif()
add_executable(card EXCLUDE_FROM_ALL ${ROR_CARD_SOURCES})
target_compile_features(card PRIVATE cxx_std_17)
target_include_directories(card PRIVATE ${ROR_ROOT}/include src src/host tests)
target_compile_definitions(card PRIVATE TARGET_PC ROR_TEST_CARD)
target_compile_options(card PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_ARM_OPTIONS}
    ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
target_link_libraries(card PRIVATE ${ROR_SDL3_TARGET} Threads::Threads m)
if(WIN32)
    target_link_options(card PRIVATE -static -static-libgcc -static-libstdc++)
    target_link_libraries(card PRIVATE -Wl,--whole-archive -lwinpthread -Wl,--no-whole-archive)
endif()
if(VITA)
    target_link_options(card PRIVATE -Wl,--defsym=__sce_headroom=0x10000)    # as rorpc
    target_link_libraries(card PRIVATE -Wl,--whole-archive pthread -Wl,--no-whole-archive SceKernelDmacMgr_stub)
    vita_create_self(card.bin card)
    vita_create_vpk(rorcard.vpk RORP00002 card.bin VERSION 01.00 NAME "Rule of Rose (port): drawing test"
        FILE ${ROR_GEN}/icon0.png sce_sys/icon0.png)
endif()

# `cmake --build DIR --target ahead && DIR/ahead`: VU1's programs done before their turn by another processor
# (tests/ahead.cpp). On a Vita the target is rorahead.vpk, a package to install: it needs no disc.
if(NOT WIN32)
    add_executable(ahead EXCLUDE_FROM_ALL tests/ahead.cpp tests/no_gl.cpp src/host/dma.cpp src/host/vu.cpp src/host/vu1.cpp src/host/gs.cpp src/host/stage.cpp)
    target_compile_features(ahead PRIVATE cxx_std_17)
    target_include_directories(ahead PRIVATE ${ROR_ROOT}/include src src/host)
    target_compile_definitions(ahead PRIVATE TARGET_PC)
    target_compile_options(ahead PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_ARM_OPTIONS} ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
    target_link_libraries(ahead PRIVATE Threads::Threads m)
    if(VITA)
        target_link_options(ahead PRIVATE -Wl,--defsym=__sce_headroom=0x10000)    # as rorpc
        target_link_libraries(ahead PRIVATE -Wl,--whole-archive pthread -Wl,--no-whole-archive ScePower_stub)
        vita_create_self(ahead.bin ahead)
        vita_create_vpk(rorahead.vpk RORP00004 ahead.bin VERSION 01.00 NAME "Rule of Rose (port): VU1 test"
            FILE ${ROR_GEN}/icon0.png sce_sys/icon0.png)
    endif()
endif()

# `cmake --build DIR --target chain && DIR/chain`: what copying a chain costs, and with what (tests/chain.cpp). On a Vita the
# target is rorchain.vpk, a package to install: it needs no disc.
if(NOT WIN32)
    add_executable(chain EXCLUDE_FROM_ALL tests/chain.cpp src/host/dma.cpp src/host/stage.cpp)
    target_compile_features(chain PRIVATE cxx_std_17)
    target_include_directories(chain PRIVATE ${ROR_ROOT}/include src src/host)
    target_compile_definitions(chain PRIVATE TARGET_PC ROR_GUEST_MOVED ROR_GUEST_IN_PROGRAM)     # its memory is an array of the test's
    target_compile_options(chain PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_ARM_OPTIONS} ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
    target_link_libraries(chain PRIVATE Threads::Threads m)
    if(VITA)
        target_link_options(chain PRIVATE -Wl,--defsym=__sce_headroom=0x10000)    # as rorpc
        target_link_libraries(chain PRIVATE -Wl,--whole-archive pthread -Wl,--no-whole-archive ScePower_stub)
        vita_create_self(chain.bin chain)
        vita_create_vpk(rorchain.vpk RORP00005 chain.bin VERSION 01.00 NAME "Rule of Rose (port): chain test"
            FILE ${ROR_GEN}/icon0.png sce_sys/icon0.png)
    endif()
endif()

# `cmake --build DIR --target batch && DIR/batch`: what the GS's thread takes for a picture, and for what (tests/batch.cpp). On a Vita the
# target is rorbatch.vpk, a package to install: it needs no disc, and draws with the console's chip. Elsewhere there is a stand-in for the
# chip's library, if vitasdk's headers are there to compile gsgxm.cpp with; then `orders` also says whether a change of gs.cpp or gsgxm.cpp
# gives the chip the same as before (tests/orders.cpp).
if(NOT WIN32)
    set(ROR_GXM_HEADERS "$ENV{VITASDK}/arm-vita-eabi/include" CACHE PATH "vitasdk's headers, for a PC's tests of gsgxm.cpp")
    set(ROR_BATCH_CARD)
    if(VITA)
        set(ROR_BATCH_CARD tests/chip_apart.cpp src/host/gsgxm.cpp)
    elseif(EXISTS ${ROR_GXM_HEADERS}/psp2/gxm.h)
        set(ROR_BATCH_CARD tests/chip_apart.cpp src/host/gsgxm.cpp)
        # These alone, not the C library's beside them.
        file(MAKE_DIRECTORY ${ROR_GEN}/gxm_headers)
        foreach(ROR_NAME psp2 psp2common vitasdk)
            file(CREATE_LINK ${ROR_GXM_HEADERS}/${ROR_NAME} ${ROR_GEN}/gxm_headers/${ROR_NAME} SYMBOLIC)
        endforeach()
    endif()
    add_executable(batch EXCLUDE_FROM_ALL tests/batch.cpp tests/no_gl.cpp src/host/dma.cpp src/host/vu.cpp src/host/vu1.cpp src/host/gs.cpp src/host/stage.cpp
        ${ROR_BATCH_CARD})
    set(ROR_BATCHES batch)
    if(ROR_BATCH_CARD AND NOT VITA)
        add_executable(orders EXCLUDE_FROM_ALL tests/orders.cpp tests/no_gl.cpp src/host/gs.cpp src/host/stage.cpp ${ROR_BATCH_CARD})
        list(APPEND ROR_BATCHES orders)
    endif()
    foreach(ROR_TEST ${ROR_BATCHES})
        target_compile_features(${ROR_TEST} PRIVATE cxx_std_17)
        target_include_directories(${ROR_TEST} PRIVATE ${ROR_ROOT}/include src src/host tests)
        target_compile_definitions(${ROR_TEST} PRIVATE TARGET_PC)
        if(ROR_BATCH_CARD)
            target_compile_definitions(${ROR_TEST} PRIVATE ROR_BATCH_CHIP ROR_TEST_CARD)
        endif()
        if(ROR_BATCH_CARD AND NOT VITA)
            target_include_directories(${ROR_TEST} SYSTEM PRIVATE ${ROR_GEN}/gxm_headers)
        endif()
        target_compile_options(${ROR_TEST} PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_ARM_OPTIONS} ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
        target_link_libraries(${ROR_TEST} PRIVATE Threads::Threads m)
    endforeach()
    if(VITA)
        # The chip's functions for a draw, by way of the test.
        file(READ tests/chip_apart.cpp ROR_WRAPS)
        string(REGEX MATCHALL "(__real_|X\\()sceGxm[A-Za-z]+" ROR_WRAPS "${ROR_WRAPS}")
        list(TRANSFORM ROR_WRAPS REPLACE ".*(sceGxm[A-Za-z]+)" "-Wl,--wrap=\\1")
        list(REMOVE_DUPLICATES ROR_WRAPS)
        target_link_options(batch PRIVATE -Wl,--defsym=__sce_headroom=0x10000 ${ROR_WRAPS})    # as rorpc
        target_link_libraries(batch PRIVATE -Wl,--whole-archive pthread -Wl,--no-whole-archive SceGxm_stub SceDisplay_stub ScePower_stub)
        vita_create_self(batch.bin batch)
        vita_create_vpk(rorbatch.vpk RORP00006 batch.bin VERSION 01.00 NAME "Rule of Rose (port): GS thread test"
            FILE ${ROR_GEN}/icon0.png sce_sys/icon0.png)
    endif()
endif()

# `cmake --build DIR --target sent && DIR/sent`: the pictures that the game sends by
# reference, drawn as if each had been copied (tests/sent.cpp).
if(NOT WIN32 AND NOT VITA AND NOT ROR_MOVED)
    add_executable(sent EXCLUDE_FROM_ALL tests/sent.cpp src/host/smooth.cpp src/host/dma.cpp src/host/vu.cpp src/host/vu1.cpp src/host/gs.cpp src/host/stage.cpp)
    target_compile_features(sent PRIVATE cxx_std_17)
    target_include_directories(sent PRIVATE ${ROR_ROOT}/include src src/host)
    target_compile_definitions(sent PRIVATE TARGET_PC)
    target_compile_options(sent PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_NO_PIE} ${ROR_ARM_OPTIONS}
        ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
    target_link_options(sent PRIVATE -no-pie)
    if(ROR_ARM)
        target_link_options(sent PRIVATE -Wl,-Ttext-segment=0x08000000)
    endif()
    target_link_libraries(sent PRIVATE Threads::Threads m)
endif()

# `cmake --build DIR --target stick && DIR/stick`: a trembling left stick must not stop her (tests/stick.cpp).
if(NOT WIN32 AND NOT VITA)
    add_executable(stick EXCLUDE_FROM_ALL tests/stick.cpp)
    target_compile_features(stick PRIVATE cxx_std_17)
    target_compile_options(stick PRIVATE -Wall -Wextra)
endif()

# `cmake --build DIR --target film && DIR/film`: the films' pictures by one, two and three threads (tests/film.cpp).
if(NOT WIN32 AND NOT VITA)
    add_executable(film EXCLUDE_FROM_ALL tests/film.cpp src/host/film.cpp src/host/stage.cpp)
    target_compile_features(film PRIVATE cxx_std_17)
    target_include_directories(film PRIVATE ${ROR_ROOT}/include src src/host)
    target_compile_definitions(film PRIVATE TARGET_PC)
    target_compile_options(film PRIVATE -Wall -Wextra -Wno-unused-parameter ${ROR_ARM_OPTIONS} ${ROR_FLOAT_OPTIONS} -O2 -fno-math-errno -fno-trapping-math)
    target_link_libraries(film PRIVATE Threads::Threads m)
endif()

# `cmake --build DIR --target guest && DIR/guest`: the pointers in the PS2's data,
# the bridge and the DMA, with that memory where this build has it (ROR_GUEST_AT)
# and an ELF made up by the test.
if(NOT WIN32)
    if(ROR_MOVED)
        set(ROR_TEST_LD "D_00296000 = ror_guest_ram + 0x196000;\n")
        if(ROR_GUEST_AT STREQUAL "program")
            string(PREPEND ROR_TEST_LD "LD_FEATURE(\"SANE_EXPR\")\n")
        else()
            string(PREPEND ROR_TEST_LD "ror_guest_ram = ${ROR_GUEST_AT};\n")
        endif()
    else()
        set(ROR_TEST_LD "D_00296000 = 0x00296000;\n")
    endif()
    file(CONFIGURE OUTPUT ${ROR_GEN}/guest_test.ld CONTENT "${ROR_TEST_LD}")
    add_executable(guest EXCLUDE_FROM_ALL tests/guest.cpp tests/guest_gif.cpp tests/no_gl.cpp
        src/host/guest_memory.cpp src/host/crash.cpp src/host/dma.cpp src/host/ee.cpp src/host/vu.cpp src/host/vu1.cpp src/host/gs.cpp src/host/stage.cpp src/host/sha1.cpp
        $<TARGET_OBJECTS:ror_ps2_math>)
    target_compile_features(guest PRIVATE cxx_std_17)
    target_include_directories(guest PRIVATE ${ROR_ROOT}/include src src/host)
    target_compile_definitions(guest PRIVATE TARGET_PC ${ROR_MOVED_DEFINITIONS})
    target_compile_options(guest PRIVATE -Wall -Wextra -Wno-unused-parameter -falign-functions=16 ${ROR_NO_PIE}
        ${ROR_ARM_OPTIONS} ${ROR_FLOAT_OPTIONS} -fno-math-errno -fno-trapping-math)
    target_link_options(guest PRIVATE ${ROR_GEN}/guest_test.ld)
    set_property(TARGET guest APPEND PROPERTY LINK_DEPENDS ${ROR_GEN}/guest_test.ld)
    if(ROR_PLACE)
        target_link_options(guest PRIVATE ${ROR_PLACE})
    else()
        target_link_options(guest PRIVATE -no-pie)
    endif()
    if(ROR_ARM AND NOT ROR_PLACE)
        target_link_options(guest PRIVATE -Wl,-Ttext-segment=0x08000000)
    endif()
    target_link_libraries(guest PRIVATE Threads::Threads m)
endif()

# `cmake --build DIR --target disc disc-sce`, then DIR/disc and DIR/disc-sce: the
# disc's image past 2 and 4 GB; the second with the calls of a PS Vita.
if(NOT WIN32)
    foreach(ROR_TEST disc disc-sce)
        add_executable(${ROR_TEST} EXCLUDE_FROM_ALL tests/disc.cpp src/host/vfs.cpp)
        target_compile_features(${ROR_TEST} PRIVATE cxx_std_17)
        target_include_directories(${ROR_TEST} PRIVATE ${ROR_ROOT}/include src src/host)
        target_compile_definitions(${ROR_TEST} PRIVATE TARGET_PC _FILE_OFFSET_BITS=64)
        target_compile_options(${ROR_TEST} PRIVATE -Wall -Wextra ${ROR_ARM_OPTIONS})
    endforeach()
    target_compile_definitions(disc-sce PRIVATE ROR_TEST_SCE_IO)
endif()
