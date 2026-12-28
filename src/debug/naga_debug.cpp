// debug/naga_debug.cpp: a debug file loader and its assert handler copy.
//
// Matching decompilation. The alloc call must stay on line 111 (0x6F): the
// original __LINE__ is compiled into the code. Names are ours.

#include "bed/bedmemory.h"
#include "utl/filereader.h"

extern BedMemory g_bedMemory;        // the global heap

extern "C" int scePrintf(const char *theFormat, ...);   // SDK printf
extern "C" int fileGetSize(const char *theName);

// 0x00216728: this file's own copy of the assert handler (ror_assert at
// 0x00215A30 is another copy). Never returns.
static void assertFail(const char *theFile, int theLine, const char *theExpr)
{
    scePrintf("Assertion Failed: %s(%d)   %s\n", theFile, theLine, theExpr);
    for (;;) {
        __asm__ volatile("nop");
        __asm__ volatile("nop");
        __asm__ volatile("nop");
        __asm__ volatile("nop");
        __asm__ volatile("nop");
    }
}

// 0x00216768: reads the whole file theName into a new block of the global
// heap and returns it.
void *nagaLoadFile(const char *theName)
{
    FileReader reader;
    int size = fileGetSize(theName);













































































    void *p = g_bedMemory.alloc(size, __FILE__, __LINE__, 0, 2);
    FileReadReq req;
    req.init();
    req.m_unk08 = 1;
    req.m_name = theName;
    req.m_seekMode = 0;
    req.m_offset = 0;
    req.m_buf = p;
    req.m_size = size;
    req.m_closeOnEnd = 1;
    reader.beginRead(&req, 0);
    return p;
}
