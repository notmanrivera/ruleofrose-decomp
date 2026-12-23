// A stop the game's programmers wrote by hand after a fatal message: `break 0`,
// which traps into the debugger. No C++ gives a bare break, so it was inline
// asm in the original too.
//
// Accepted inline asm (owner's decision, 2026-12-23; CLAUDE.md) for this kind
// of emergency stop only. tools/inline_asm_check.py lets exactly this
// instruction through, and only from this header.
#ifndef DEBUG_BREAK_H
#define DEBUG_BREAK_H

#include "target.h"
#ifndef TARGET_PS2
#include <stdlib.h>
#endif

static inline void debugBreak()
{
#ifdef TARGET_PS2
    asm volatile("break 0");
#else
    abort();
#endif
}

#endif
