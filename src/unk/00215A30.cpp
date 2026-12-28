// unk/00215A30.cpp: the assert handler, and a debug print that lost its
// output.
#include "ror.h"

extern "C" int scePrintf(const char *, ...);
extern "C" char *mimuFloatToStr(char *theValStr, float theVal, int theDigit);

#ifndef TARGET_PC  // the PC port has its own: it logs and goes on (port/src/sdk/misc.cpp)
extern "C" void ror_assert(const char *file, int line, const char *expr)
{
    scePrintf("Assertion Failed: %s(%d)   %s\n", file, line, expr);
    for (;;) {
    }
}
#endif

// Formats a 4x4 matrix row by row; nothing prints it any more.
extern "C" void mimuPrintMatrix(float (*theMat)[4])
{
    for (int i = 0; i < 4; i++) {
        char x[0x100];
        char y[0x100];
        char z[0x100];
        char w[0x100];
        mimuFloatToStr(x, theMat[i][0], 3);
        mimuFloatToStr(y, theMat[i][1], 3);
        mimuFloatToStr(z, theMat[i][2], 3);
        mimuFloatToStr(w, theMat[i][3], 3);
    }
}
