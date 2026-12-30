// The rest of what the port provides by hand: the engine's vsync calls
// (frame boundaries), the debug console, ASSERT, GCC 2's operator new and
// what the PS2's newlib has and a PC's libc may not.
#include "../enhance.h"
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace ror;

extern "C" {

// rx (the engine's runtime layer) waits for the vsync here.
int rxGsVSync(int)
{
    ROR_SDK("rx");
    vsync("rxGsVSync");
    return (int)(g_vsyncs & 1);
}

void rxThVSync(int)
{
    ROR_SDK("rx");
    vsync("rxThVSync");
}

int scePrintf(const char *fmt, ...)
{
    ROR_SDK("libc");
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    size_t len = strlen(buf);
    while (len && buf[len - 1] == '\n')
        buf[--len] = 0;
    log("scePrintf: %s", buf);
    tour_told(buf);
    return n;
}

// The game's ASSERT (include/ror.h): on the PS2 it stops in the debugger.
void ror_assert(const char *file, int line, const char *expr)
{
    ROR_SDK("game");
    static int count;
    if (count++ < 50)
        log("ASSERT failed: %s:%d: %s", file ? file : "?", line, expr ? expr : "?");
    if (g_opt.assert_abort)
        finish(EXIT_ASSERT, "--assert-abort");
}

// Larger models need more memory than the PS2 has. Without them the heap is as
// large as there, so that what fits and what does not stays the same.
const uint32_t MORE_PACKETS = 0x1000000;

int ror_memory_more(void)
{
    // heapInit takes the end of the PS2's memory, a number, less the place of
    // _end, which is ours: the distance between the two memories makes it right.
    return (g_enhance.models != 0.0f ? 0x4000000 - MORE_PACKETS : 0) + guest_distance();
}

// The buffer for the drawing packets, in two halves, one a frame. The library
// fills each from both ends and never looks whether they meet: larger models
// need a larger one, which is the end of the memory they get.
unsigned char *ror_packets(unsigned char *own, int *size)
{
    if (g_enhance.models == 0.0f)
        return own;
    *size = MORE_PACKETS;
    return guest_at(PS2_RAM_END - MORE_PACKETS);
}

// The PS2's own rand (newlib's, src/sdk/libc/rand.cpp): 31 bits, which the game
// divides by 2147483520.0f. Windows' has 15, so there each such number was
// almost zero, and drops thrown in all directions went the same way.
static unsigned long long g_random = 1;

void ror_game_srand(unsigned int seed) { g_random = seed; }

int ror_game_rand(void)
{
    g_random = g_random * 6364136223846793005ULL + 1;
    return (int)(g_random >> 32 & 0x7FFFFFFF);
}

// malloc and free as the game's code sees them. It only takes one block, for
// its own heap (heapInit, src/unk/001056E8.cpp), which has to be in the PS2's
// RAM: scripts are MIPS code that the game loads into it and interprets
// (vmRun), and their jumps reach only the low 256 MB.
static uint32_t g_guest_heap_top = 0x00828EA0;      // after the ELF's _end; the PS2's address

void *ror_game_malloc(size_t size)
{
    size = (size + 15) & ~(size_t)15;
    if (size > PS2_RAM_END - g_guest_heap_top)
        return nullptr;
    void *p = guest_at(g_guest_heap_top);
    g_guest_heap_top += size;
    return p;
}

// Blocks are freed in the reverse order, or not at all.
void ror_game_free(void *p)
{
    if (p)
        g_guest_heap_top = guest_ps2(p);
}

// GCC 2's operator new and delete, called by name from some files: the
// game's own (src/unk/001056E8.cpp, renamed by tools/game_symbols.syms), so
// that what one allocates the other can free.
void *ror_game_operator_new(size_t size);
void ror_game_operator_delete(void *p);

void *__builtin_new(unsigned int size)
{
    return ror_game_operator_new(size);
}

void __builtin_delete(void *p)
{
    ror_game_operator_delete(p);
}

#ifndef _WIN32
// newlib's strlwr (Windows' C runtime has its own).
char *strlwr(char *s)
{
    for (char *p = s; *p; p++)
        *p = (char)tolower((unsigned char)*p);
    return s;
}
#endif

}  // extern "C"
