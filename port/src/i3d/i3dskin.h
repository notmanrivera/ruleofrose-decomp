// What is worth its own loops of the vector unit's arithmetic: bodies bent by their bones, and products of matrices. In a file
// of their own for tests/arith_skin.cpp, which compares them on every processor.
#ifndef ROR_I3DSKIN_H
#define ROR_I3DSKIN_H

#ifdef __ARM_NEON
#include <arm_neon.h>
#endif
#ifndef __arm__
#include <xmmintrin.h>     // the unit's rounding mode only
#endif
#include <string.h>

typedef float I3dVector[4];
typedef float I3dMatrix[4][4];

union I3dFloat {
    float value;
    unsigned int bits;
};

// The host's unit as the PS2's: it truncates, and denormals are zero. An
// overflow gives the greatest number, so only what comes from memory can be
// infinite. What runs in it is a function of its own, so that no operation
// moves out.
struct VuFloatMode {
#ifdef __arm__
    unsigned int old;
    VuFloatMode() : old(__builtin_arm_get_fpscr()) { __builtin_arm_set_fpscr((old & ~0x02C00000u) | 0x01C00000u); }
    ~VuFloatMode() { __builtin_arm_set_fpscr(old); }
#else
    unsigned int old;
    VuFloatMode() : old(_mm_getcsr()) { _mm_setcsr(0xFFC0); }
    ~VuFloatMode() { _mm_setcsr(old); }
#endif
};

// While a VuFloatMode lives, after a line of the cache was asked for: in the emulator Vita3K a thread comes back from there
// with the usual rounding (host/vu.h: FloatMode::again).
static inline void vuFloatAgain()
{
#ifdef __arm__
    __builtin_arm_set_fpscr((__builtin_arm_get_fpscr() & ~0x02C00000u) | 0x01C00000u);
#endif
}

static inline float vuFinite(float value)
{
    I3dFloat x;
    x.value = value;
    if ((x.bits & 0x7F800000u) == 0x7F800000u)
        x.bits = (x.bits & 0x80000000u) | 0x7F7FFFFFu;
    return x.value;
}

// The same of so many vectors at once. As whole numbers: to look at one float after
// the other takes each out of the ARM's float unit and back, longer than the sums do.
static inline void vuFiniteVectors(I3dVector *out, const I3dVector *in, unsigned int count)
{
#ifdef __ARM_NEON
    const uint32x4_t infinite = vdupq_n_u32(0x7F800000u), sign = vdupq_n_u32(0x80000000u);
    const uint32x4_t greatest = vdupq_n_u32(0x7F7FFFFFu);
    for (unsigned int i = 0; i < count; ++i) {
        const uint32x4_t x = vreinterpretq_u32_f32(vld1q_f32(in[i]));
        const uint32x4_t over = vceqq_u32(vandq_u32(x, infinite), infinite);
        vst1q_f32(out[i], vreinterpretq_f32_u32(vbslq_u32(over, vbslq_u32(sign, x, greatest), x)));
    }
#else
    for (unsigned int i = 0; i < count; ++i)
        for (int lane = 0; lane < 4; ++lane)
            out[i][lane] = vuFinite(in[i][lane]);
#endif
}

#if defined(__arm__) && defined(__ARM_NEON)
#define ROR_I3D_VFP
// result = a times each row of b. The products and sums of the loop below, in its order, two rows at a time: see skinPairs().
static inline void productPairs(I3dMatrix result, const I3dMatrix a, const I3dMatrix b)
{
    int count = 4;
    __asm__ volatile(
        ".syntax unified\n"
        "vldmia %[a], {d0-d7}\n"
        "1:\n"
        "vldmia %[b]!, {d8-d11}\n"
        "subs %[count], %[count], #2\n"
        "vmul.f32 s24, s0, s16\nvmul.f32 s25, s1, s16\nvmul.f32 s26, s2, s16\nvmul.f32 s27, s3, s16\n"
        "vmul.f32 s28, s0, s20\nvmul.f32 s29, s1, s20\nvmul.f32 s30, s2, s20\nvmul.f32 s31, s3, s20\n"
        "vmla.f32 s24, s4, s17\nvmla.f32 s25, s5, s17\nvmla.f32 s26, s6, s17\nvmla.f32 s27, s7, s17\n"
        "vmla.f32 s28, s4, s21\nvmla.f32 s29, s5, s21\nvmla.f32 s30, s6, s21\nvmla.f32 s31, s7, s21\n"
        "vmla.f32 s24, s8, s18\nvmla.f32 s25, s9, s18\nvmla.f32 s26, s10, s18\nvmla.f32 s27, s11, s18\n"
        "vmla.f32 s28, s8, s22\nvmla.f32 s29, s9, s22\nvmla.f32 s30, s10, s22\nvmla.f32 s31, s11, s22\n"
        "vmla.f32 s24, s12, s19\nvmla.f32 s25, s13, s19\nvmla.f32 s26, s14, s19\nvmla.f32 s27, s15, s19\n"
        "vmla.f32 s28, s12, s23\nvmla.f32 s29, s13, s23\nvmla.f32 s30, s14, s23\nvmla.f32 s31, s15, s23\n"
        "vstmia %[result]!, {d12-d15}\n"
        "bne 1b\n"
        : [result] "+r"(result), [b] "+r"(b), [count] "+r"(count)
        : [a] "r"(a)
        : "cc", "memory", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15");
}
#endif

// In VuFloatMode. The sums are in the unit's order.
static __attribute__((noinline)) void productInMode(I3dMatrix out, const I3dMatrix first, const I3dMatrix second)
{
    I3dMatrix a, b, result;
    vuFiniteVectors(a, first, 4);
    vuFiniteVectors(b, second, 4);
#ifdef ROR_I3D_VFP
    productPairs(result, a, b);
#else
    for (int row = 0; row < 4; ++row) {
        float x = b[row][0], y = b[row][1], z = b[row][2], w = b[row][3];
        for (int lane = 0; lane < 4; ++lane)
            result[row][lane] = a[0][lane] * x + a[1][lane] * y + a[2][lane] * z + a[3][lane] * w;
    }
#endif
    memcpy(out, result, sizeof result);
}

// Skinning. The program keeps its vertices in the scratchpad, and three of them
// in the unit's registers: a vertex's sum is read before the one two places
// back is written, so a vertex that comes again too soon loses an addition.
struct SkinPad {
    I3dVector positions[128], normals[128], skinnedPositions[128], skinnedNormals[128];
};

struct SkinInfluence {
    unsigned int offset;            // of the vertex, in bytes
    float weight;
};

struct SkinPart {
    const SkinInfluence *influences;
    unsigned short matrix;
    unsigned char count;            // with two more at the end that only fill the registers
};

// Whether each sum can go to its place at once: no vertex comes again before its sum is written, one or two places later. And no
// weight is infinite.
static inline bool skinPlain(const SkinInfluence *influence, int count)
{
    unsigned int before = ~0u, last = ~0u, again = 0;
    for (int i = 0; i < count; ++i) {
#ifdef __arm__
        if ((i & 3) == 0)                   // what comes next is far away, and a Cortex-A9 fetches nothing by itself
            __builtin_prefetch(influence + i + 16);
#endif
        I3dFloat weight;
        weight.value = influence[i].weight;
        unsigned int now = influence[i].offset / sizeof(I3dVector);
        again |= (now == last) | (now == before) | ((weight.bits & 0x7F800000u) == 0x7F800000u);
        before = last;
        last = now;
    }
    return !again;
}

#if defined(__arm__) && defined(__ARM_NEON)
// Two influences at a time: a sum of products waits eight cycles for the one before it on a Cortex-A9, and the eight sums of
// two vertices fill that time. That takes all 32 registers of the float unit, so it is written by hand. `count` is even, and
// neither of two vertices side by side is the other. The products and sums are those of the loop in skinPart(), in its order.
template <int ROWS> static inline void skinPairs(const float *in, float *out, const SkinInfluence *influence, int count, const I3dMatrix matrix)
{
    const float *in0, *in1;
    float *out0, *out1;
    __asm__ volatile(
        ".syntax unified\n"
        "vldmia %[matrix], {d0-d7}\n"
        "1:\n"
        "ldr %[in0], [%[influence]]\n"              // where a vertex is, in bytes, and its weight
        "ldr %[in1], [%[influence], #8]\n"
        "vldr s24, [%[influence], #4]\n"
        "bic %[out0], %[in0], #15\n"
        "bic %[out1], %[in1], #15\n"
        "vldr s25, [%[influence], #12]\n"
        "add %[in0], %[in], %[out0]\n"
        "add %[in1], %[in], %[out1]\n"
        "vldmia %[in0], {d8-d9}\n"
        "add %[out0], %[out], %[out0]\n"
        "add %[out1], %[out], %[out1]\n"
        "vldmia %[in1], {d10-d11}\n"
        "add %[influence], %[influence], #16\n"
        "subs %[count], %[count], #2\n"
        "vmul.f32 s16, s16, s24\nvmul.f32 s20, s20, s25\n"
        "vmul.f32 s17, s17, s24\nvmul.f32 s21, s21, s25\n"
        "vmul.f32 s18, s18, s24\nvmul.f32 s22, s22, s25\n"
        ".if %c[rows] == 4\n"
        "vmul.f32 s19, s19, s24\nvmul.f32 s23, s23, s25\n"
        ".endif\n"
        "vmul.f32 s24, s0, s16\nvmul.f32 s25, s1, s16\nvmul.f32 s26, s2, s16\nvmul.f32 s27, s3, s16\n"
        "vmul.f32 s28, s0, s20\nvmul.f32 s29, s1, s20\nvmul.f32 s30, s2, s20\nvmul.f32 s31, s3, s20\n"
        "vmla.f32 s24, s4, s17\nvmla.f32 s25, s5, s17\nvmla.f32 s26, s6, s17\nvmla.f32 s27, s7, s17\n"
        "vmla.f32 s28, s4, s21\nvmla.f32 s29, s5, s21\nvmla.f32 s30, s6, s21\nvmla.f32 s31, s7, s21\n"
        "vmla.f32 s24, s8, s18\nvmla.f32 s25, s9, s18\nvmla.f32 s26, s10, s18\nvmla.f32 s27, s11, s18\n"
        "vmla.f32 s28, s8, s22\nvmla.f32 s29, s9, s22\nvmla.f32 s30, s10, s22\nvmla.f32 s31, s11, s22\n"
        ".if %c[rows] == 4\n"
        "vmla.f32 s24, s12, s19\nvmla.f32 s25, s13, s19\nvmla.f32 s26, s14, s19\nvmla.f32 s27, s15, s19\n"
        "vmla.f32 s28, s12, s23\nvmla.f32 s29, s13, s23\nvmla.f32 s30, s14, s23\nvmla.f32 s31, s15, s23\n"
        ".endif\n"
        "vldmia %[out0], {d8-d9}\n"
        "vldmia %[out1], {d10-d11}\n"
        "vadd.f32 s24, s24, s16\nvadd.f32 s25, s25, s17\nvadd.f32 s26, s26, s18\nvadd.f32 s27, s27, s19\n"
        "vadd.f32 s28, s28, s20\nvadd.f32 s29, s29, s21\nvadd.f32 s30, s30, s22\nvadd.f32 s31, s31, s23\n"
        "vstmia %[out0], {d12-d13}\n"
        "vstmia %[out1], {d14-d15}\n"
        "bgt 1b\n"
        : [influence] "+r"(influence), [count] "+r"(count), [in0] "=&r"(in0), [in1] "=&r"(in1), [out0] "=&r"(out0), [out1] "=&r"(out1)
        : [in] "r"(in), [out] "r"(out), [matrix] "r"(matrix), [rows] "i"(ROWS)
        : "cc", "memory", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15");
}
#endif

// In VuFloatMode. `finite`: nothing in the pad's two sources is infinite.
static __attribute__((noinline)) void skinPart(SkinPad *pad, const SkinInfluence *influence, int count, const I3dMatrix position,
                                               const I3dMatrix normal, bool finite)
{
    struct Sum {
        float *position, *normal;
        I3dVector newPosition, newNormal;
    } sums[2];
    I3dMatrix p, n;

    const bool plain = finite && skinPlain(influence, count);
    vuFloatAgain();
    vuFiniteVectors(p, position, 4);
    vuFiniteVectors(n, normal, 4);
    if (plain) {
#ifdef ROR_I3D_VFP
        if (count >= 2) {
            skinPairs<4>(pad->positions[0], pad->skinnedPositions[0], influence, count & ~1, p);
            skinPairs<3>(pad->normals[0], pad->skinnedNormals[0], influence, count & ~1, n);
            influence += count & ~1;
            count &= 1;
        }
#endif
        for (int i = 0; i < count; ++i, ++influence) {
            unsigned int vertex = influence->offset / sizeof(I3dVector);
            float weight = influence->weight;
            const float *in = pad->positions[vertex];
            float x = in[0] * weight, y = in[1] * weight, z = in[2] * weight, w = in[3] * weight;
            in = pad->normals[vertex];
            float nx = in[0] * weight, ny = in[1] * weight, nz = in[2] * weight;
            float *toPosition = pad->skinnedPositions[vertex], *toNormal = pad->skinnedNormals[vertex];
            for (int lane = 0; lane < 4; ++lane) {
                toPosition[lane] = p[0][lane] * x + p[1][lane] * y + p[2][lane] * z + p[3][lane] * w + toPosition[lane];
                toNormal[lane] = n[0][lane] * nx + n[1][lane] * ny + n[2][lane] * nz + toNormal[lane];
            }
        }
        return;
    }
    for (int i = 0; i < count; ++i, ++influence) {
        unsigned int vertex = influence->offset / sizeof(I3dVector);
        float weight = vuFinite(influence->weight);
        const float *in = pad->positions[vertex];
        float x = vuFinite(in[0]) * weight, y = vuFinite(in[1]) * weight;
        float z = vuFinite(in[2]) * weight, w = vuFinite(in[3]) * weight;
        in = pad->normals[vertex];
        float nx = vuFinite(in[0]) * weight, ny = vuFinite(in[1]) * weight, nz = vuFinite(in[2]) * weight;
        float *toPosition = pad->skinnedPositions[vertex], *toNormal = pad->skinnedNormals[vertex];
        I3dVector newPosition, newNormal;

        for (int lane = 0; lane < 4; ++lane) {
            newPosition[lane] = p[0][lane] * x + p[1][lane] * y + p[2][lane] * z + p[3][lane] * w + toPosition[lane];
            newNormal[lane] = n[0][lane] * nx + n[1][lane] * ny + n[2][lane] * nz + toNormal[lane];
        }
        Sum &sum = sums[i & 1];
        if (i >= 2) {
            memcpy(sum.position, sum.newPosition, sizeof(I3dVector));
            memcpy(sum.normal, sum.newNormal, sizeof(I3dVector));
        }
        sum.position = toPosition;
        sum.normal = toNormal;
        memcpy(sum.newPosition, newPosition, sizeof(I3dVector));
        memcpy(sum.newNormal, newNormal, sizeof(I3dVector));
    }
    for (int i = count < 2 ? 0 : count - 2; i < count; ++i) {
        memcpy(sums[i & 1].position, sums[i & 1].newPosition, sizeof(I3dVector));
        memcpy(sums[i & 1].normal, sums[i & 1].newNormal, sizeof(I3dVector));
    }
}


#endif
