// Four values at a time. On x86 this is the compiler's own SSE4.1 header; on
// any other processor, the same operations under the same names, only those
// that vu.cpp, vu1.cpp, gif.cpp and gs.cpp use, written with GCC's vector types and giving the
// same bits (tests/arith.cpp, which can have them on x86 too: ROR_PLAIN_SIMD).
//
// On ARM the compiler does the whole numbers with NEON and the floats one by
// one with the VFP, and that is on purpose: NEON's floats always round to the
// nearest and always flush denormals, whatever FloatMode asks, and it divides
// only by approximation. -frounding-math (CMakeLists.txt) keeps the compiler
// from using NEON for the conversions, which it would do otherwise.
#ifndef ROR_SIMD_H
#define ROR_SIMD_H

#if (defined(__i386__) || defined(__x86_64__)) && !defined(ROR_PLAIN_SIMD)
#include <smmintrin.h>
#else
#define ROR_ONE_BY_ONE              // floats: vu1.cpp has loops for that

#include <stdint.h>
#include <string.h>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

typedef float __m128 __attribute__((vector_size(16), may_alias));
typedef double __m128d __attribute__((vector_size(16), may_alias));
typedef long long __m128i __attribute__((vector_size(16), may_alias));

namespace ror_simd {
typedef int32_t I4 __attribute__((vector_size(16), may_alias));
typedef uint32_t U4 __attribute__((vector_size(16), may_alias));
typedef int16_t I8 __attribute__((vector_size(16), may_alias));
typedef uint16_t U8 __attribute__((vector_size(16), may_alias));
typedef uint8_t B16 __attribute__((vector_size(16), may_alias));
typedef uint64_t U2 __attribute__((vector_size(16), may_alias));

// SSE's float to int: 0x80000000 for what does not fit, and for a NaN.
static inline int32_t whole(float v) { return v >= -2147483648.0f && v < 2147483648.0f ? (int32_t)v : INT32_MIN; }
static inline int32_t whole(double v) { return v > -2147483649.0 && v < 2147483648.0 ? (int32_t)v : INT32_MIN; }

// Not floorf(): it looks at the bits, so a negative denormal gives -1 also
// while denormals count as zero.
static inline float down(float v)
{
    if (!(v > -8388608.0f && v < 8388608.0f))
        return v;                       // whole already, or a NaN
    const float t = (float)(int32_t)v;
    return __builtin_copysignf(t > v ? t - 1.0f : t, v);
}
static inline double down(double v)
{
    if (!(v > -4503599627370496.0 && v < 4503599627370496.0))
        return v;
    const double t = (double)(int64_t)v;
    return __builtin_copysign(t > v ? t - 1.0 : t, v);
}
}  // namespace ror_simd

#define ROR_SIMD static inline __attribute__((always_inline))
#define ROR_AS(T, v) ((ror_simd::T)(v))

// ---- in and out of memory
ROR_SIMD __m128 _mm_loadu_ps(const float *p) { __m128 v; memcpy(&v, p, 16); return v; }
ROR_SIMD __m128 _mm_load_ps(const float *p) { return _mm_loadu_ps(p); }
ROR_SIMD __m128i _mm_loadu_si128(const __m128i *p) { __m128i v; memcpy(&v, (const void *)p, 16); return v; }
ROR_SIMD __m128i _mm_load_si128(const __m128i *p) { return _mm_loadu_si128(p); }
ROR_SIMD void _mm_storeu_ps(float *p, __m128 v) { memcpy(p, &v, 16); }
ROR_SIMD void _mm_store_ps(float *p, __m128 v) { memcpy(p, &v, 16); }
ROR_SIMD void _mm_storeu_si128(__m128i *p, __m128i v) { memcpy((void *)p, &v, 16); }
ROR_SIMD void _mm_store_si128(__m128i *p, __m128i v) { memcpy((void *)p, &v, 16); }

// ---- made of numbers
ROR_SIMD __m128 _mm_setzero_ps() { return (__m128){0, 0, 0, 0}; }
ROR_SIMD __m128 _mm_set1_ps(float v) { return (__m128){v, v, v, v}; }
ROR_SIMD __m128 _mm_setr_ps(float a, float b, float c, float d) { return (__m128){a, b, c, d}; }
ROR_SIMD __m128d _mm_setzero_pd() { return (__m128d){0, 0}; }
ROR_SIMD __m128d _mm_set1_pd(double v) { return (__m128d){v, v}; }
ROR_SIMD __m128d _mm_setr_pd(double a, double b) { return (__m128d){a, b}; }
ROR_SIMD __m128i _mm_setzero_si128() { return (__m128i){0, 0}; }
ROR_SIMD __m128i _mm_set1_epi64x(long long v) { return (__m128i){v, v}; }
ROR_SIMD __m128i _mm_set1_epi32(int v) { return (__m128i)(ror_simd::I4){v, v, v, v}; }
ROR_SIMD __m128i _mm_setr_epi32(int a, int b, int c, int d) { return (__m128i)(ror_simd::I4){a, b, c, d}; }
ROR_SIMD __m128i _mm_set1_epi16(short v) { return (__m128i)(ror_simd::I8){v, v, v, v, v, v, v, v}; }

// ---- the same bits
ROR_SIMD __m128 _mm_castsi128_ps(__m128i v) { return (__m128)v; }
ROR_SIMD __m128i _mm_castps_si128(__m128 v) { return (__m128i)v; }
ROR_SIMD __m128i _mm_and_si128(__m128i a, __m128i b) { return a & b; }
ROR_SIMD __m128i _mm_or_si128(__m128i a, __m128i b) { return a | b; }
ROR_SIMD __m128i _mm_xor_si128(__m128i a, __m128i b) { return a ^ b; }
ROR_SIMD __m128i _mm_andnot_si128(__m128i a, __m128i b) { return ~a & b; }
ROR_SIMD __m128 _mm_and_ps(__m128 a, __m128 b) { return (__m128)((__m128i)a & (__m128i)b); }
ROR_SIMD __m128 _mm_xor_ps(__m128 a, __m128 b) { return (__m128)((__m128i)a ^ (__m128i)b); }
// Those of `b` where the mask's top bit is set, those of `a` elsewhere.
ROR_SIMD __m128 _mm_blendv_ps(__m128 a, __m128 b, __m128 mask)
{
    const __m128i m = (__m128i)(ROR_AS(I4, mask) >> 31);
    return (__m128)((~m & (__m128i)a) | (m & (__m128i)b));
}
ROR_SIMD __m128i _mm_blendv_epi8(__m128i a, __m128i b, __m128i mask)
{
    typedef int8_t C16 __attribute__((vector_size(16), may_alias));
    const __m128i m = (__m128i)((C16)mask >> 7);
    return (~m & a) | (m & b);
}

// ---- floats
ROR_SIMD __m128 _mm_add_ps(__m128 a, __m128 b) { return a + b; }
ROR_SIMD __m128 _mm_sub_ps(__m128 a, __m128 b) { return a - b; }
ROR_SIMD __m128 _mm_mul_ps(__m128 a, __m128 b) { return a * b; }
ROR_SIMD __m128 _mm_div_ps(__m128 a, __m128 b) { return a / b; }
ROR_SIMD __m128d _mm_add_pd(__m128d a, __m128d b) { return a + b; }
ROR_SIMD __m128d _mm_sub_pd(__m128d a, __m128d b) { return a - b; }
ROR_SIMD __m128d _mm_mul_pd(__m128d a, __m128d b) { return a * b; }
// The second of the two when they are equal or one is a NaN, as SSE's. (SSE
// also turns a denormal into zero while FloatMode lives; these do not, and
// their one user, sample4 in gs.cpp, rounds the result down to a whole.)
#define ROR_PICK(n, op) \
    for (int k = 0; k < n; k++) \
        a[k] = a[k] op b[k] ? a[k] : b[k]; \
    return a
ROR_SIMD __m128 _mm_min_ps(__m128 a, __m128 b) { ROR_PICK(4, <); }
ROR_SIMD __m128 _mm_max_ps(__m128 a, __m128 b) { ROR_PICK(4, >); }
ROR_SIMD __m128d _mm_min_pd(__m128d a, __m128d b) { ROR_PICK(2, <); }
ROR_SIMD __m128d _mm_max_pd(__m128d a, __m128d b) { ROR_PICK(2, >); }
#undef ROR_PICK
#define ROR_COMPARE(op) \
    return (__m128)(ror_simd::I4){-(a[0] op b[0]), -(a[1] op b[1]), -(a[2] op b[2]), -(a[3] op b[3])}
ROR_SIMD __m128 _mm_cmpgt_ps(__m128 a, __m128 b) { ROR_COMPARE(>); }
ROR_SIMD __m128 _mm_cmpge_ps(__m128 a, __m128 b) { ROR_COMPARE(>=); }
ROR_SIMD __m128 _mm_cmplt_ps(__m128 a, __m128 b) { ROR_COMPARE(<); }
ROR_SIMD __m128 _mm_cmpneq_ps(__m128 a, __m128 b) { ROR_COMPARE(!=); }
#undef ROR_COMPARE
ROR_SIMD __m128 _mm_floor_ps(__m128 v)
{
    using ror_simd::down;
    return (__m128){down(v[0]), down(v[1]), down(v[2]), down(v[3])};
}
ROR_SIMD __m128d _mm_floor_pd(__m128d v) { return (__m128d){ror_simd::down(v[0]), ror_simd::down(v[1])}; }
ROR_SIMD __m128i _mm_cvttps_epi32(__m128 v)
{
    using ror_simd::whole;
    return _mm_setr_epi32(whole(v[0]), whole(v[1]), whole(v[2]), whole(v[3]));
}
ROR_SIMD __m128i _mm_cvttpd_epi32(__m128d v) { return _mm_setr_epi32(ror_simd::whole(v[0]), ror_simd::whole(v[1]), 0, 0); }
ROR_SIMD __m128 _mm_cvtepi32_ps(__m128i v)
{
    const ror_simd::I4 i = ROR_AS(I4, v);
    return (__m128){(float)i[0], (float)i[1], (float)i[2], (float)i[3]};
}
ROR_SIMD int _mm_movemask_ps(__m128 v)
{
    const ror_simd::U4 u = ROR_AS(U4, v) >> 31;
    return (int)(u[0] | u[1] << 1 | u[2] << 2 | u[3] << 3);
}

// To whole numbers with `bits` more below the point, cut and not rounded, each
// first kept from `low` to `high`; what does not fit is the last that does. No
// NaNs. NEON's own conversion always cuts, so here it can do all four at once.
ROR_SIMD __m128i ror_whole_within(__m128 v, __m128 low, __m128 high, const int bits)
{
#ifdef __ARM_NEON
    const float32x4_t x = vminq_f32(vmaxq_f32((float32x4_t)v, (float32x4_t)low), (float32x4_t)high);
    return (__m128i)(bits ? vcvtq_n_s32_f32(x, bits ? bits : 1) : vcvtq_s32_f32(x));
#else
    ror_simd::I4 r;
    for (int k = 0; k < 4; k++) {
        const float x = v[k] > low[k] ? v[k] : low[k], y = (x < high[k] ? x : high[k]) * (float)(1 << bits);
        r[k] = y >= 2147483648.0f ? INT32_MAX : ror_simd::whole(y);
    }
    return (__m128i)r;
#endif
}

// The bits of floats, but 0 for a denormal and for -0.
ROR_SIMD __m128i ror_no_denormals(__m128i v)
{
    return v & (__m128i)((ROR_AS(U4, v) << 1) > (ror_simd::U4){0x00FFFFFF, 0x00FFFFFF, 0x00FFFFFF, 0x00FFFFFF});
}

// ---- whole numbers
ROR_SIMD __m128i _mm_add_epi32(__m128i a, __m128i b) { return (__m128i)(ROR_AS(U4, a) + ROR_AS(U4, b)); }
ROR_SIMD __m128i _mm_add_epi16(__m128i a, __m128i b) { return (__m128i)(ROR_AS(U8, a) + ROR_AS(U8, b)); }
ROR_SIMD __m128i _mm_sub_epi16(__m128i a, __m128i b) { return (__m128i)(ROR_AS(U8, a) - ROR_AS(U8, b)); }
ROR_SIMD __m128i _mm_mullo_epi16(__m128i a, __m128i b) { return (__m128i)(ROR_AS(U8, a) * ROR_AS(U8, b)); }
ROR_SIMD __m128i _mm_mulhi_epi16(__m128i a, __m128i b)
{
    const ror_simd::I8 x = ROR_AS(I8, a), y = ROR_AS(I8, b);
    ror_simd::I8 r;
    for (int k = 0; k < 8; k++)
        r[k] = (int16_t)(x[k] * y[k] >> 16);
    return (__m128i)r;
}
#define ROR_CHOOSE(T, op) \
    const ror_simd::T x = ROR_AS(T, a), y = ROR_AS(T, b); \
    const __m128i m = (__m128i)(x op y); \
    return (m & a) | (~m & b)
#ifdef __ARM_NEON                       // which the compiler makes three operations of
ROR_SIMD __m128i _mm_min_epi32(__m128i a, __m128i b) { return (__m128i)vminq_s32((int32x4_t)a, (int32x4_t)b); }
ROR_SIMD __m128i _mm_max_epi32(__m128i a, __m128i b) { return (__m128i)vmaxq_s32((int32x4_t)a, (int32x4_t)b); }
ROR_SIMD __m128i _mm_min_epi16(__m128i a, __m128i b) { return (__m128i)vminq_s16((int16x8_t)a, (int16x8_t)b); }
ROR_SIMD __m128i _mm_max_epi16(__m128i a, __m128i b) { return (__m128i)vmaxq_s16((int16x8_t)a, (int16x8_t)b); }
ROR_SIMD __m128i _mm_min_epu16(__m128i a, __m128i b) { return (__m128i)vminq_u16((uint16x8_t)a, (uint16x8_t)b); }
#else
ROR_SIMD __m128i _mm_min_epi32(__m128i a, __m128i b) { ROR_CHOOSE(I4, <); }
ROR_SIMD __m128i _mm_max_epi32(__m128i a, __m128i b) { ROR_CHOOSE(I4, >); }
ROR_SIMD __m128i _mm_min_epi16(__m128i a, __m128i b) { ROR_CHOOSE(I8, <); }
ROR_SIMD __m128i _mm_max_epi16(__m128i a, __m128i b) { ROR_CHOOSE(I8, >); }
ROR_SIMD __m128i _mm_min_epu16(__m128i a, __m128i b) { ROR_CHOOSE(U8, <); }
#endif
#undef ROR_CHOOSE
ROR_SIMD __m128i _mm_cmpgt_epi32(__m128i a, __m128i b) { return (__m128i)(ROR_AS(I4, a) > ROR_AS(I4, b)); }
ROR_SIMD __m128i _mm_cmpgt_epi8(__m128i a, __m128i b)
{
    typedef int8_t C16 __attribute__((vector_size(16), may_alias));
    return (__m128i)((C16)a > (C16)b);
}
ROR_SIMD __m128i _mm_cmpeq_epi32(__m128i a, __m128i b) { return (__m128i)(ROR_AS(I4, a) == ROR_AS(I4, b)); }
// By a constant smaller than the element, always.
ROR_SIMD __m128i _mm_slli_epi32(__m128i v, int n) { return (__m128i)(ROR_AS(U4, v) << n); }
ROR_SIMD __m128i _mm_srai_epi32(__m128i v, int n) { return (__m128i)(ROR_AS(I4, v) >> n); }
ROR_SIMD __m128i _mm_slli_epi16(__m128i v, int n) { return (__m128i)(ROR_AS(U8, v) << n); }
ROR_SIMD __m128i _mm_srai_epi16(__m128i v, int n) { return (__m128i)(ROR_AS(I8, v) >> n); }
ROR_SIMD __m128i _mm_srli_epi16(__m128i v, int n) { return (__m128i)(ROR_AS(U8, v) >> n); }
ROR_SIMD __m128i _mm_srli_epi64(__m128i v, int n) { return (__m128i)(ROR_AS(U2, v) >> n); }

// ---- other places
ROR_SIMD __m128i _mm_unpacklo_epi8(__m128i a, __m128i b)
{
    return (__m128i)__builtin_shuffle(ROR_AS(B16, a), ROR_AS(B16, b),
                                      (ror_simd::B16){0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23});
}
ROR_SIMD __m128i _mm_unpackhi_epi8(__m128i a, __m128i b)
{
    return (__m128i)__builtin_shuffle(ROR_AS(B16, a), ROR_AS(B16, b),
                                      (ror_simd::B16){8, 24, 9, 25, 10, 26, 11, 27, 12, 28, 13, 29, 14, 30, 15, 31});
}
ROR_SIMD __m128i _mm_unpacklo_epi16(__m128i a, __m128i b)
{
    return (__m128i)__builtin_shuffle(ROR_AS(U8, a), ROR_AS(U8, b), (ror_simd::U8){0, 8, 1, 9, 2, 10, 3, 11});
}
ROR_SIMD __m128i _mm_unpacklo_epi32(__m128i a, __m128i b)
{
    return (__m128i)__builtin_shuffle(ROR_AS(U4, a), ROR_AS(U4, b), (ror_simd::U4){0, 4, 1, 5});
}
ROR_SIMD __m128i _mm_unpackhi_epi32(__m128i a, __m128i b)
{
    return (__m128i)__builtin_shuffle(ROR_AS(U4, a), ROR_AS(U4, b), (ror_simd::U4){2, 6, 3, 7});
}
#ifdef __ARM_NEON                       // of two of these side by side the compiler makes table look-ups
ROR_SIMD __m128i _mm_unpacklo_epi64(__m128i a, __m128i b) { return (__m128i)vcombine_s64(vget_low_s64((int64x2_t)a), vget_low_s64((int64x2_t)b)); }
ROR_SIMD __m128i _mm_unpackhi_epi64(__m128i a, __m128i b) { return (__m128i)vcombine_s64(vget_high_s64((int64x2_t)a), vget_high_s64((int64x2_t)b)); }
#else
ROR_SIMD __m128i _mm_unpacklo_epi64(__m128i a, __m128i b) { return (__m128i){a[0], b[0]}; }
ROR_SIMD __m128i _mm_unpackhi_epi64(__m128i a, __m128i b) { return (__m128i){a[1], b[1]}; }
#endif
ROR_SIMD __m128i _mm_cvtepu8_epi32(__m128i v)
{
    const ror_simd::B16 b = ROR_AS(B16, v);
    return _mm_setr_epi32(b[0], b[1], b[2], b[3]);
}
// Signed 16-bit numbers to bytes: 0 for less, 255 for more.
ROR_SIMD __m128i _mm_packus_epi16(__m128i a, __m128i b)
{
    const __m128i zero = _mm_setzero_si128(), most = _mm_set1_epi16(255);
    a = _mm_min_epi16(_mm_max_epi16(a, zero), most);
    b = _mm_min_epi16(_mm_max_epi16(b, zero), most);
    return (__m128i)__builtin_shuffle(ROR_AS(B16, a), ROR_AS(B16, b),
                                      (ror_simd::B16){0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30});
}
// `how` is a constant with two bits for each place.
#define _MM_SHUFFLE(d, c, b, a) ((d) << 6 | (c) << 4 | (b) << 2 | (a))
ROR_SIMD __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned how)
{
    const ror_simd::U4 from = {how & 3, how >> 2 & 3, 4 + (how >> 4 & 3), 4 + (how >> 6 & 3)};
    return (__m128)__builtin_shuffle(ROR_AS(U4, a), ROR_AS(U4, b), from);
}
ROR_SIMD __m128i _mm_shuffle_epi32(__m128i v, unsigned how)
{
    return (__m128i)__builtin_shuffle(ROR_AS(U4, v), (ror_simd::U4){how & 3, how >> 2 & 3, how >> 4 & 3, how >> 6 & 3});
}
ROR_SIMD __m128i _mm_shufflelo_epi16(__m128i v, unsigned how)
{
    const ror_simd::U8 from = {(uint16_t)(how & 3), (uint16_t)(how >> 2 & 3), (uint16_t)(how >> 4 & 3),
                               (uint16_t)(how >> 6 & 3), 4, 5, 6, 7};
    return (__m128i)__builtin_shuffle(ROR_AS(U8, v), from);
}
ROR_SIMD __m128i _mm_shufflehi_epi16(__m128i v, unsigned how)
{
    const ror_simd::U8 from = {0, 1, 2, 3, (uint16_t)(4 + (how & 3)), (uint16_t)(4 + (how >> 2 & 3)),
                               (uint16_t)(4 + (how >> 4 & 3)), (uint16_t)(4 + (how >> 6 & 3))};
    return (__m128i)__builtin_shuffle(ROR_AS(U8, v), from);
}

#if defined(__i386__) || defined(__x86_64__)     // ROR_PLAIN_SIMD: FloatMode still sets SSE
ROR_SIMD unsigned _mm_getcsr() { unsigned v; __asm__ __volatile__("stmxcsr %0" : "=m"(v)); return v; }
ROR_SIMD void _mm_setcsr(unsigned v) { __asm__ __volatile__("ldmxcsr %0" : : "m"(v)); }
#endif

#undef ROR_AS
#undef ROR_SIMD
#endif

#endif
