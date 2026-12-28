// Target-dependent basics for the Rule of Rose decomp, included by ror.h and
// include_asm.h (so by every source file).
#ifndef ROR_TARGET_H
#define ROR_TARGET_H

// Target. The matching build is for the PS2 (the default); tools/host_check.py
// compiles every file again with a modern g++ for a 32-bit PC and defines
// TARGET_PC, as the PC and Vita ports will. PS2-only code goes under
// #ifdef TARGET_PS2 with a portable #else (docs/DECOMPILING.md, "Portability").
#ifndef TARGET_PC
#define TARGET_PS2 1
#endif

// EE 128-bit integer (Sony SDK name). Copies of it compile to lq/sq; on a PC
// it is 16 aligned bytes, so copies work (arithmetic on it does not).
#ifdef TARGET_PS2
typedef unsigned int u_long128 __attribute__((mode(TI)));
#else
typedef struct { unsigned int w[4]; } __attribute__((aligned(16))) u_long128;
#endif

// EE 64-bit integers (the names are ours, after u_long128). On the EE `long`
// is 64 bits and 8-aligned, and so is `long long`. A 32-bit PC has a 32-bit
// `long`, and the i386 ABI gives `long long` only 4-byte alignment inside a
// struct, so a member that holds an EE long is a long64 or u_long64: 8 bytes,
// 8-aligned on both, so the struct keeps the PS2's layout
// (tools/layout_check.py). In a bitfield too: `u_long64 FBP:9;` packs into
// 64-bit units on both. On the PS2 they are macros, not typedefs, so ee-gcc
// reads exactly the `long` it read before; two new typedefs in this header
// were enough to crash ee-gcc 2.96 on task/tsk_scene.cpp.
#ifdef TARGET_PS2
#define long64 long
#define u_long64 unsigned long
#else
typedef long long long64 __attribute__((aligned(8)));
typedef unsigned long long u_long64 __attribute__((aligned(8)));
#endif

// The vtable pointer. g++ 2.96 puts it in the class that introduces virtual
// functions, after that class's own data members (GamMan +0x22AB4, ObjStat
// +0x258, DogEntity +0x94); every modern compiler (the Itanium C++ ABI) puts
// it first, at +0x00, so that class's members are 4 bytes further on a PC
// (-m32). Offsets in derived classes, and sizes, can still be the PS2's:
// - ROR_VPTR_PAD(n): the size of a pad array that starts the class and is
//   never used, n on the PS2 and n - 4 on a PC, so the vptr takes its first
//   4 bytes and every member after it keeps its PS2 offset
//   (tools/layout_check.py expects the +4 only before such a pad).
// - ROR_PC_TAIL(name, n): n bytes at the end of such a class, only on a PC.
//   The Itanium ABI puts a derived class's first member in the tail padding
//   of a non-POD base (g++ 2.96 never does); ending the base's data where
//   2.96's ends (after its vptr) keeps the derived members where they are.
#ifdef TARGET_PS2
#define ROR_VPTR_PAD(n) (n)
#define ROR_PC_TAIL(name, n)
#else
#define ROR_VPTR_PAD(n) ((n) - 4)
#define ROR_PC_TAIL(name, n) unsigned char name[n];
#endif

// A register hint that only the PS2 build needs to match:
//   register int i PS2_REG("$5") = 0;
#ifdef TARGET_PS2
#define PS2_REG(r) asm(r)
#else
#define PS2_REG(r)
#endif

// A shift count that can be 32 or more. The EE's sllv, srlv and srav look at
// its low 5 bits only, and so does x86, so the game never bothers to mask it;
// ARM looks at 8, and nothing is left of the number.
#ifdef __arm__
#define SHIFT_COUNT(n) ((n) & 31)
#else
#define SHIFT_COUNT(n) (n)
#endif

// Compile-time checks of recovered layouts (C++98 has no static_assert):
//   STATIC_ASSERT(sizeof(GamMan) == 0x22AC0, GamMan_size);
#define STATIC_ASSERT(cond, name) typedef char ror_static_assert_##name[(cond) ? 1 : -1]

// Code only the PS2 build has (asm directives, EE-only builtins), kept on
// the line it had so the asserts' __LINE__ do not move. On a PC it becomes a
// declaration, which is valid both at file scope and inside a function and
// takes the line's ';', as INCLUDE_ASM does:
//   PS2_ONLY(__asm__(".section .rodata\n    .align 3\n    .word 0, 0"));
#ifdef TARGET_PS2
#define PS2_ONLY(x) x
#else
#define PS2_ONLY(x) extern int ror_ps2_only_unused
#endif

// A zero u_long128. The EE type is an integer, so the PS2 build keeps the
// plain `= 0` it matched with; on a PC it is a struct, and needs a value of
// its own type:  m_stack[i] = U128_ZERO;
#ifdef TARGET_PS2
#define U128_ZERO 0
#else
static inline u_long128 ror_u128_zero() { u_long128 z = {{0, 0, 0, 0}}; return z; }
#define U128_ZERO ror_u128_zero()
#endif

// g++ 2.96's global operator new and operator delete, which compiled code
// calls by these names. ee-gcc 2.96 declares them itself, so the PS2 build
// must not: a redeclaration (extern "C" void *__builtin_new(...)) changes
// the built-in declaration so that the compiler's garbage collector later
// follows a bad pointer in it, and cc1plus dies with "Internal error:
// Segmentation fault" in whichever function happens to trigger a
// collection, often far from the cause (adding any declaration anywhere in
// the file moves the crash or makes it appear). Other compilers need them.
#if defined(TARGET_PC) && defined(__cplusplus)
extern "C" void *__builtin_new(unsigned int);
extern "C" void __builtin_delete(void *);
#endif

#define UNUSED __attribute__((unused))
#define ALIGNED(n) __attribute__((aligned(n)))

// An address as a number to be divided or rounded. On the PS2 (and in today's
// PC builds) they are all below 0x80000000 and the sign does not matter; with
// ROR_GUEST_MOVED (-DROR_GUEST_AT, port/CMakeLists.txt) they may not be, and
// `int` would round the other way. A macro: the PS2's compiler sees `int`.
#ifdef ROR_GUEST_MOVED
#define ADDRESS_INT unsigned int
extern "C" unsigned char ror_guest_ram[];     // where the PS2's 0x00100000 lies
#else
#define ADDRESS_INT int
#endif

// The EE's own fixed places: its registers (timers, DMA, IPU), the GS's and the
// scratchpad. EE_REGISTER and GS_REGISTER take the PS2's address. Nothing but a
// PS2 has them there, so with ROR_GUEST_MOVED they are arrays of the port's
// (port/src/host/guest_memory.cpp). Macros again: the PS2's compiler sees the number.
#ifdef ROR_GUEST_MOVED
extern "C" unsigned char ror_ee_registers[], ror_gs_registers[], ror_scratchpad[];
#define EE_REGISTER(address) (ror_ee_registers + ((address) - 0x10000000))
#define GS_REGISTER(address) (ror_gs_registers + ((address) - 0x12000000))
#define SCRATCHPAD ror_scratchpad
#else
#define EE_REGISTER(address) address
#define GS_REGISTER(address) address
#define SCRATCHPAD 0x70000000
#endif

#endif
