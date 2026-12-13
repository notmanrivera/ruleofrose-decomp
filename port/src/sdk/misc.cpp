// The rest of what the port provides by hand: the engine's vsync calls
// (frame boundaries), the debug console, ASSERT, GCC 2's operator new and
// what the PS2's newlib has and a PC's libc may not.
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
    video_frame("rxGsVSync");
    return (int)(g_vsyncs & 1);
}

void rxThVSync(int)
{
    ROR_SDK("rx");
    video_frame("rxThVSync");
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

// GCC 2's operator new and delete, called by name from some files.
void *__builtin_new(unsigned int size)
{
    return malloc(size ? size : 1);
}

void __builtin_delete(void *p)
{
    free(p);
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
