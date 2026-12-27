// Project-wide definitions for the Rule of Rose decomp.
//
// Names here are ours unless noted: the original headers are lost, so
// types and helpers are reconstructed from how the binary uses them.
#ifndef ROR_H
#define ROR_H

#include "target.h"   // TARGET_PS2/TARGET_PC, u_long128, PS2_REG, STATIC_ASSERT

// The game's assert handler at 0x00215A30 prints
// "Assertion Failed: %s(%d)   %s\n" and spins. Its real name is unknown.
extern "C" void ror_assert(const char *file, int line, const char *expr);
extern "C" int ror_memory_more(void);          // for heapInit (port/src/sdk/misc.cpp)
extern "C" unsigned char *ror_packets(unsigned char *own, int *size);  // for MagSystem (the same)

// Original assert strings are "<file>(<line>) <expression>", so the macro
// passes __FILE__ and __LINE__; sources compile from src/ so __FILE__ is
// the original relative path, e.g. "bed/bedsubmode.cpp".
#define ASSERT(e) ((e) ? (void)0 : ror_assert(ASSERT_FILE, __LINE__, #e))

// In a partial file the __FILE__ string can still be an INCLUDE_RODATA
// (asm functions use it too): name it before including this header, e.g.
//   #define ASSERT_FILE D_002E56C8
// and drop both once the last function using it is C++.
#ifndef ASSERT_FILE
#define ASSERT_FILE __FILE__
#endif

// Also for partial files: an ASSERT whose expression string is shared with
// asm functions, so it is an INCLUDE_RODATA symbol too. Back to ASSERT once
// the file has no asm left.
#define ASSERT_S(e, str) ((e) ? (void)0 : ror_assert(ASSERT_FILE, __LINE__, str))

// An assert comparing a pointer with 0 by `>` (`ASSERT(m_buffer > 0)`): g++
// 2.96 accepted it, modern C++ compilers reject it. The PS2 build keeps the
// original expression; a PC tests `!= 0`. The assert text is the same.
#ifdef TARGET_PS2
#define ASSERT_PTR_GT0(p) ASSERT(p > 0)
#else
#define ASSERT_PTR_GT0(p) ((p) != 0 ? (void)0 : ror_assert(ASSERT_FILE, __LINE__, #p " > 0"))
#endif

// Also for partial files: with -fno-exceptions, g++ 2.96 knows that a
// function it has already compiled in the file cannot throw, and a later
// call to it can compile differently (a beql instead of a beq in
// DogActor::vfunc12). An INCLUDE_ASM function is never compiled, so its
// declaration ends in ASM_NOTHROW while its callers are C++ and it is not.
#ifdef NON_MATCHING
#define ASM_NOTHROW
#else
#define ASM_NOTHROW throw()
#endif

#endif
