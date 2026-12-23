// The SDK's sceVu0CopyVector as the game's code has it inlined: one lq/sq
// pair through $6. The SDK header writes it as inline asm, so no C++ gives
// these instructions; the volatile asm also orders the code around it.
//
// Accepted inline asm (owner's decision, 2026-12-22; CLAUDE.md; the only
// other is include/debug_break.h). tools/inline_asm_check.py lets exactly this pair
// through, and only from this header. The PC build copies in plain C++.
#ifndef SDK_VU0COPY_H
#define SDK_VU0COPY_H

static inline void vu0CopyVector(float *dst, const float *src)
{
#ifdef TARGET_PS2
    asm volatile("lq $6, 0(%1)\n\tsq $6, 0(%0)" : : "r"(dst), "r"(src) : "$6", "memory");
#else
    float x = src[0], y = src[1], z = src[2], w = src[3];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    dst[3] = w;
#endif
}

#endif
