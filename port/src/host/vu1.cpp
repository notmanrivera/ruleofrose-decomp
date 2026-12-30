// The routines of i3d's VU1 program that the game asks for, in C++: what they
// compute is in notes/VU1.md. They read and write VU1's memory as the program
// does and give the same bits, so a list of routines can begin here and go on
// in the interpreter (vu.cpp) at the first routine that is not here. A build
// with -DROR_VU_CHECK=ON runs both and compares.
#include "gs.h"
#include "runtime.h"
#include "simd.h"
#include "spent.h"
#include "vu.h"

#include <math.h>
#include <string.h>

#include <algorithm>
#include <utility>
#include <vector>

namespace ror {

namespace {

// Places in VU1's memory, in quadwords.
enum {
    POSITION = 476, NORMAL = 556, PLACED = 636, LIGHT = 716, TEXTURE = 796,
    TO_WORLD = 978, TO_MODEL = 982, NORMAL_TO_WORLD = 986, DIRECTION_TO_MODEL = 989,
    TO_SCREEN = 994, TO_CLIP = 998, SPHERE = 1010, VERTICES = 1011, TAG = 1012,
    COLOUR_FACTOR = 1013, LIGHT_ADDED = 1014, SHINE = 1015, FOG = 1016, STRIP = 1018, PACKETS = 1023,
};

struct List {
    Vu &v;
    uint32_t at;                                    // the next quadword to read
    uint32_t entry_y;                               // the second number of the routine's entry
    VuReg &mem(uint32_t q) const { return ((VuReg *)v.mem)[q & v.mem_mask]; }
    uint32_t whole(uint32_t q, int k) const { return mem(q).u[k] & 0xFFFF; }
    // The vertices the routines work on. The program's loops test at their
    // end and are begun before: they need this many.
    uint32_t first() const { return whole(VERTICES, 0); }
    uint32_t count() const { return whole(VERTICES, 3); }
    // For who runs a program before its turn: each routine says what it reads and then what it writes, all that it may.
    void reads(uint32_t q, uint32_t n, unsigned what = VuTrack::ALL) const
    {
        if (v.track)
            what == VuTrack::ALL ? v.track->reads_all(q, n) : v.track->reads(q, n, what);
    }
    void writes(uint32_t q, uint32_t n, unsigned what = VuTrack::ALL) const
    {
        if (v.track)
            what == VuTrack::ALL ? v.track->writes_all(q, n) : v.track->writes(q, n, what);
    }
    void adds(uint32_t q, uint32_t n) const
    {
        reads(q, n);
        writes(q, n);
    }
    void sent(SentPart part, uint32_t VuTrack::*mine, uint32_t n) const
    {
        if (v.track)
            v.track->*mine += n;
        else
            ror::sent(part, n);
    }
};

// ---- the unit's arithmetic (see VuFast in vu.cpp)

inline __m128 clamp(__m128 v)
{
    const __m128i x = _mm_castps_si128(v), magnitude = _mm_set1_epi32(0x7FFFFFFF);
    return _mm_castsi128_ps(
        _mm_or_si128(_mm_andnot_si128(magnitude, x), _mm_min_epi32(_mm_and_si128(x, magnitude), _mm_set1_epi32(0x7F7FFFFF))));
}
inline __m128 get(const VuReg &r) { return clamp(_mm_loadu_ps(r.f)); }
inline void put(VuReg &r, __m128 v) { _mm_storeu_ps(r.f, v); }
inline __m128 xyz_mask() { return _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0)); }
inline void put_xyz(VuReg &r, __m128 v) { put(r, _mm_blendv_ps(_mm_loadu_ps(r.f), v, xyz_mask())); }
inline __m128 all(float f) { return _mm_set1_ps(f); }
inline __m128 add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
inline __m128 mul(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
// MAX and MINI take the second of two equal ones, and never flush a denormal.
inline __m128 most(__m128 a, __m128 b) { return _mm_blendv_ps(b, a, _mm_cmpgt_ps(a, b)); }
inline __m128 least(__m128 a, __m128 b) { return _mm_blendv_ps(b, a, _mm_cmplt_ps(a, b)); }
inline __m128 whole(__m128 v, float scale)
{
    const __m128 x = mul(clamp(v), all(scale));
    return _mm_xor_ps(_mm_castsi128_ps(_mm_cvttps_epi32(x)), _mm_cmpge_ps(x, all(2147483648.0f)));
}
inline float divide(float a, float b)
{
    if (b == 0.0f)
        return signbit(a) != signbit(b) ? -ps2_float(INFINITY) : ps2_float(INFINITY);
    return ps2_float(a / b);
}
// One by v, where most v are not zero.
inline float one_by(float v) { return __builtin_expect(v == 0.0f, 0) ? divide(1.0f, v) : 1.0f / v; }
inline float one_by_root(float v) { return divide(1.0f, sqrtf(fabsf(ps2_float(v)))); }

struct Columns {
    __m128 c[4];
    explicit Columns(const VuReg *m, int n = 4)
    {
        for (int k = 0; k < 4; k++)
            c[k] = k < n ? get(m[k]) : _mm_setzero_ps();
    }
    __m128 direction(__m128 v) const    // x, y and z of it
    {
        return add(add(mul(c[0], _mm_shuffle_ps(v, v, 0x00)), mul(c[1], _mm_shuffle_ps(v, v, 0x55))),
                   mul(c[2], _mm_shuffle_ps(v, v, 0xAA)));
    }
    __m128 place(__m128 v) const { return add(direction(v), mul(c[3], _mm_shuffle_ps(v, v, 0xFF))); }
    __m128 place1(__m128 v) const { return add(direction(v), c[3]); }           // w is one
};
inline float sum(__m128 v)              // x + y + z
{
    alignas(16) float f[4];
    _mm_store_ps(f, v);
    return f[0] + f[1] + f[2];
}
inline float over(float v, float least) { return v > least ? v : least; }
inline float under(float v, float most) { return v < most ? v : most; }

// ---- the same loops for a processor that does floats one by one (simd.h): plain
// floats, and the whole numbers four at a time in a pass of their own, for on a
// Cortex-A9 a value that goes from one to the other costs more than its sum. They
// do without clamp(): only where every number is one, and nothing they write is
// read again. Anything else goes by the loops above and below.
#ifdef ROR_ONE_BY_ONE
enum { ONE_BY_ONE = 1 };
#else
enum { ONE_BY_ONE = 0 };
#endif
// The longest of them are written for its registers.
#if defined(ROR_ONE_BY_ONE) && defined(__arm__) && defined(__ARM_NEON)
#define ROR_VFP
#endif

#if defined(__ARM_NEON)
typedef uint32x4_t Top;
inline Top top_of(Top t, const VuReg &r) { return vmaxq_u32(t, vshlq_n_u32(vld1q_u32(r.u), 1)); }
inline bool numbers(Top t)
{
    const uint32x2_t two = vmax_u32(vget_low_u32(t), vget_high_u32(t));
    return vget_lane_u32(vpmax_u32(two, two), 0) < 0xFF000000u;
}
inline Top no_top() { return vdupq_n_u32(0); }
#else
typedef uint32_t Top;
inline Top top_of(Top t, const VuReg &r)
{
    for (int k = 0; k < 4; k++)
        t = r.u[k] << 1 > t ? r.u[k] << 1 : t;
    return t;
}
inline bool numbers(Top t) { return t < 0xFF000000u; }
inline Top no_top() { return 0; }
#endif
inline Top top_of(Top t, const VuReg *r, uint32_t n)
{
    for (uint32_t i = 0; i < n; i++)
        t = top_of(t, r[i]);
    return t;
}

struct Matrix {
    float m[16];
    explicit Matrix(const Columns &from) { memcpy(m, from.c, sizeof m); }
};
#ifdef ROR_VFP
// turn_all() for four lanes, two vertices at a time: on a Cortex-A9 a sum of products waits eight cycles for the one before it,
// which are the eight of two vertices, and the compiler has not enough registers for that. `n` is even.
template <int W, bool ADDS> inline void turn_pairs(VuReg *to, const VuReg *from, uint32_t n, const float *m)
{
    const float *old = to->f;
    __asm__ volatile(
        ".syntax unified\n"
        "vldmia %[m], {d0-d7}\n"
        "1:\n"
        "vldmia %[from]!, {d8-d11}\n"
        "subs %[n], %[n], #2\n"
        "vmul.f32 s24, s0, s16\nvmul.f32 s25, s1, s16\nvmul.f32 s26, s2, s16\nvmul.f32 s27, s3, s16\n"
        "vmul.f32 s28, s0, s20\nvmul.f32 s29, s1, s20\nvmul.f32 s30, s2, s20\nvmul.f32 s31, s3, s20\n"
        "vmla.f32 s24, s4, s17\nvmla.f32 s25, s5, s17\nvmla.f32 s26, s6, s17\nvmla.f32 s27, s7, s17\n"
        "vmla.f32 s28, s4, s21\nvmla.f32 s29, s5, s21\nvmla.f32 s30, s6, s21\nvmla.f32 s31, s7, s21\n"
        "vmla.f32 s24, s8, s18\nvmla.f32 s25, s9, s18\nvmla.f32 s26, s10, s18\nvmla.f32 s27, s11, s18\n"
        "vmla.f32 s28, s8, s22\nvmla.f32 s29, s9, s22\nvmla.f32 s30, s10, s22\nvmla.f32 s31, s11, s22\n"
        ".if %c[w] == 1\n"
        "vadd.f32 s24, s24, s12\nvadd.f32 s25, s25, s13\nvadd.f32 s26, s26, s14\nvadd.f32 s27, s27, s15\n"
        "vadd.f32 s28, s28, s12\nvadd.f32 s29, s29, s13\nvadd.f32 s30, s30, s14\nvadd.f32 s31, s31, s15\n"
        ".endif\n"
        ".if %c[w] == 2\n"
        "vmla.f32 s24, s12, s19\nvmla.f32 s25, s13, s19\nvmla.f32 s26, s14, s19\nvmla.f32 s27, s15, s19\n"
        "vmla.f32 s28, s12, s23\nvmla.f32 s29, s13, s23\nvmla.f32 s30, s14, s23\nvmla.f32 s31, s15, s23\n"
        ".endif\n"
        ".if %c[adds]\n"
        "vldmia %[old]!, {d8-d11}\n"
        "vadd.f32 s24, s24, s16\nvadd.f32 s25, s25, s17\nvadd.f32 s26, s26, s18\nvadd.f32 s27, s27, s19\n"
        "vadd.f32 s28, s28, s20\nvadd.f32 s29, s29, s21\nvadd.f32 s30, s30, s22\nvadd.f32 s31, s31, s23\n"
        ".endif\n"
        "vstmia %[to]!, {d12-d15}\n"
        "bne 1b\n"
        : [to] "+r"(to), [from] "+r"(from), [n] "+r"(n), [old] "+r"(old)
        : [m] "r"(m), [w] "i"(W), [adds] "i"(ADDS ? 1 : 0)
        : "cc", "memory", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15");
}
#endif
// to = m * from. W: 0, without the last column; 1, with it as it is; 2, times w.
// ADDS: to what is there.
template <int W, int LANES, bool ADDS = false> inline void turn_all(VuReg *to, const VuReg *from, uint32_t n, const Matrix &by)
{
    const float *const m = by.m;
#ifdef ROR_VFP
    if (LANES == 4) {
        if (n & ~1u)
            turn_pairs<W, ADDS>(to, from, n & ~1u, m);
        if (n & 1) {
            alignas(16) VuReg one[2] = {from[n - 1], from[n - 1]}, two[2];
            if (ADDS)
                two[0] = two[1] = to[n - 1];
            turn_pairs<W, ADDS>(two, one, 2, m);
            to[n - 1] = two[0];
        }
        return;
    }
#endif
    const float a0 = m[0], a1 = m[1], a2 = m[2], a3 = m[3], b0 = m[4], b1 = m[5], b2 = m[6], b3 = m[7], c0 = m[8], c1 = m[9],
                c2 = m[10], c3 = m[11], d0 = m[12], d1 = m[13], d2 = m[14], d3 = m[15];
    for (uint32_t i = 0; i < n; i++) {
        const float x = from[i].f[0], y = from[i].f[1], z = from[i].f[2], w = W == 2 ? from[i].f[3] : 0.0f;
        float r0 = a0 * x, r1 = a1 * x, r2 = a2 * x, r3 = LANES == 4 ? a3 * x : 0.0f;
        r0 += b0 * y, r1 += b1 * y, r2 += b2 * y;
        if (LANES == 4)
            r3 += b3 * y;
        r0 += c0 * z, r1 += c1 * z, r2 += c2 * z;
        if (LANES == 4)
            r3 += c3 * z;
        if (W == 1) {
            r0 += d0, r1 += d1, r2 += d2;
            if (LANES == 4)
                r3 += d3;
        } else if (W == 2) {
            r0 += d0 * w, r1 += d1 * w, r2 += d2 * w;
            if (LANES == 4)
                r3 += d3 * w;
        }
        if (ADDS)
            r0 += to[i].f[0], r1 += to[i].f[1], r2 += to[i].f[2], r3 += to[i].f[3];
        to[i].f[0] = r0, to[i].f[1] = r1, to[i].f[2] = r2;
        if (LANES == 4)
            to[i].f[3] = r3;
    }
}

// ---- the routines; false: not with these numbers, let the program do it

bool copy(List &l)                      // 190: values to VU1's memory, up to entry_y
{
    uint32_t to = l.mem(l.at - 1).u[2] & 0xFFFF;
    if (l.v.track) {
        const uint32_t n = ((l.entry_y - to - 1) & 0xFFFF) + 1;
        if (n > 1024) {
            l.v.track->lost = true;             // over itself: it says nothing of the next
            return true;
        }
        if ((to + n <= l.at && l.at + n <= 1024) || (l.at + n <= to && to + n <= 1024)) {
            l.reads(l.at, n);
            l.writes(to, n);
        } else {
            for (uint32_t k = 0; k < n; k++) {  // one after the other, for one may be another's value
                l.reads(l.at + k, 1);
                l.writes(to + k, 1);
            }
        }
    }
    l.v.shown.written(to & 1023, ((l.entry_y - to - 1) & 0xFFFF) + 1);
    do
        l.mem(to) = l.mem(l.at++);
    while ((to = (to + 1) & 0xFFFF) != l.entry_y);
    return true;
}

bool positions(List &l)                 // 015
{
    const uint32_t n = l.count(), i0 = l.first();
    l.sent(SENT_PLACED, &VuTrack::placed, n);
    if (!n)
        return false;
    l.reads(VERTICES, 1);
    l.reads(l.mem(VERTICES).u[1] & 0x8000 ? TO_CLIP : TO_SCREEN, 4);
    l.reads(TO_WORLD, 4);
    l.reads(POSITION + i0, n);
    l.writes(LIGHT + i0, n);
    l.writes(PLACED + i0, n);
    l.v.shown.stale = true;
    const Columns view(&l.mem(l.mem(VERTICES).u[1] & 0x8000 ? TO_CLIP : TO_SCREEN));
    const VuReg *const world = &l.mem(TO_WORLD);
    Columns m(world, 0);
    for (int k = 0; k < 3; k++)
        m.c[k] = view.direction(get(world[k]));
    m.c[3] = view.place(get(world[3]));
    if (ONE_BY_ONE && i0 + n <= 80 && numbers(top_of(no_top(), &l.mem(POSITION + i0), n))) {
        memset(&l.mem(LIGHT + i0), 0, n * sizeof(VuReg));
        turn_all<2, 4>(&l.mem(PLACED + i0), &l.mem(POSITION + i0), n, Matrix(m));
        return true;
    }
    for (uint32_t i = 0; i < n; i++) {
        const __m128 p = get(l.mem(POSITION + i0 + i));
        put(l.mem(LIGHT + i0 + i), _mm_setzero_ps());
        put(l.mem(PLACED + i0 + i), m.place(p));
    }
    return true;
}

bool no_light(List &l)                  // 15E: one more than there are
{
    l.reads(VERTICES, 1);
    l.writes(LIGHT + l.first(), l.count() + 1);
    l.v.shown.stale = true;
    for (uint32_t i = 0; i <= l.count(); i++)
        put(l.mem(LIGHT + l.first() + i), _mm_setzero_ps());
    return true;
}

// A light of `values` quadwords in the list, over all the vertices.
inline void lit(List &l, uint32_t n, uint32_t values, bool places)
{
    l.sent(SENT_LIT, &VuTrack::lit, n);
    if (!n)
        return;
    l.reads(VERTICES, 1);
    l.reads(l.at, values);
    l.reads(NORMAL + l.first(), n);
    if (places)
        l.reads(POSITION + l.first(), n);
    l.adds(LIGHT + l.first(), n);
    l.v.shown.stale = true;
}
inline void add_light(VuReg &to, __m128 light) { put(to, add(get(to), light)); }

// Whether the loops above may take the light's vertices as they are.
inline bool plain_vertices(List &l, bool normals, bool places = false)
{
    const uint32_t n = l.count(), i0 = l.first();
    if (i0 + n > 80)
        return false;
    Top top = top_of(no_top(), &l.mem(LIGHT + i0), n);
    if (normals)
        top = top_of(top, &l.mem(NORMAL + i0), n);
    if (places)
        top = top_of(top, &l.mem(POSITION + i0), n);
    return numbers(top);
}

template <bool SHINES> bool directional(List &l)        // 039, 066: four at once
{
    const uint32_t n = l.count(), i0 = l.first();
    lit(l, n, 7, false);
    if (!n)
        return false;
    l.reads(NORMAL_TO_WORLD, 3);
    l.reads(SHINE, 1);
    const Columns lights(&l.mem(l.at), 3), colours(&l.mem(l.at + 3));
    Columns m(nullptr, 0);
    for (int k = 0; k < 3; k++)
        m.c[k] = lights.direction(get(l.mem(NORMAL_TO_WORLD + k)));
    const VuReg &p = l.mem(SHINE);
    if (ONE_BY_ONE && plain_vertices(l, true)) {
        alignas(16) VuReg s[80];
        VuReg *const light = &l.mem(LIGHT + i0);
        turn_all<0, 4>(s, &l.mem(NORMAL + i0), n, Matrix(m));
        if (SHINES) {
            const float a = ps2_float(p.f[0]), b = ps2_float(p.f[1]), c = ps2_float(p.f[2]), e = ps2_float(p.f[3]);
            for (uint32_t i = 0; i < n; i++) {      // four at once, each step waits for the one before
                const float r = s[i].f[0], t = s[i].f[1], u = s[i].f[2], v = s[i].f[3];
                const float r2 = r * r, t2 = t * t, u2 = u * u, v2 = v * v;
                const float r4 = r2 * r2, t4 = t2 * t2, u4 = u2 * u2, v4 = v2 * v2;
                const float r8 = r4 * r4, t8 = t4 * t4, u8 = u4 * u4, v8 = v4 * v4;
                const float r1 = r * a, t1 = t * a, u1 = u * a, v1 = v * a;
                const float r3 = r1 + r2 * b, t3 = t1 + t2 * b, u3 = u1 + u2 * b, v3 = v1 + v2 * b;
                const float r5 = r3 + r4 * c, t5 = t3 + t4 * c, u5 = u3 + u4 * c, v5 = v3 + v4 * c;
                s[i].f[0] = r5 + r8 * e, s[i].f[1] = t5 + t8 * e, s[i].f[2] = u5 + u8 * e, s[i].f[3] = v5 + v8 * e;
            }
        }
        for (uint32_t i = 0; i < n; i++)
            _mm_store_si128((__m128i *)s[i].u, _mm_max_epi32(_mm_load_si128((__m128i *)s[i].u), _mm_setzero_si128()));
        turn_all<2, 4, true>(light, s, n, Matrix(colours));
        l.at += 7;
        return true;
    }
    const __m128 zero = _mm_setzero_ps(), a = all(ps2_float(p.f[0])), b = all(ps2_float(p.f[1])),
                 c = all(ps2_float(p.f[2])), e = all(ps2_float(p.f[3]));
    for (uint32_t i = 0; i < n; i++) {
        __m128 s = m.direction(get(l.mem(NORMAL + i0 + i)));
        if (SHINES) {
            const __m128 s2 = mul(s, s), s4 = mul(s2, s2), s8 = mul(s4, s4);
            s = add(add(add(mul(s, a), mul(s2, b)), mul(s4, c)), mul(s8, e));
        }
        add_light(l.mem(LIGHT + i0 + i), colours.place(most(s, zero)));
    }
    l.at += 7;
    return true;
}

// Two vertices side by side: a Cortex-A9 waits five cycles for a sum that the next one needs, and has the other vertex's to
// do meanwhile. Of an odd number the last is done with whatever comes after it.
struct Two {
    float a, b;
    explicit Two(float v) : a(v), b(v) {}
    Two(float one, float other) : a(one), b(other) {}
    Two(const VuReg *v, int k) : a(v[0].f[k]), b(v[1].f[k]) {}
    void to(VuReg *v, int k) const { v[0].f[k] = a, v[1].f[k] = b; }
};
inline Two operator+(Two x, Two y) { return {x.a + y.a, x.b + y.b}; }
inline Two operator-(Two x, Two y) { return {x.a - y.a, x.b - y.b}; }
inline Two operator*(Two x, Two y) { return {x.a * y.a, x.b * y.b}; }
inline Two one_by_root(Two v)               // of sums of squares
{
    const float a = sqrtf(v.a), b = sqrtf(v.b);
    return {one_by(a), one_by(b)};
}
// Each number within two others, by the bits: `least` 0, or the least whole number for no limit; `most` a float that is not
// negative.
inline void no_less_no_more(VuReg *v, uint32_t n, __m128i least, __m128i most)
{
    for (uint32_t i = 0; i < n; i++)
        _mm_store_si128((__m128i *)v[i].u, _mm_min_epi32(_mm_max_epi32(_mm_load_si128((__m128i *)v[i].u), least), most));
}
template <class By> inline void shine(VuReg *light, uint32_t n, const float *c, const By &by)
{
    for (uint32_t i = 0; i < n; i++) {
        const float v = by(i);
        light[i].f[0] += c[0] * v, light[i].f[1] += c[1] * v, light[i].f[2] += c[2] * v, light[i].f[3] += c[3] * v;
    }
}

bool point(List &l)                     // 0C8
{
    const uint32_t n = l.count(), i0 = l.first();
    lit(l, n, 2, true);
    if (!n)
        return false;
    l.reads(TO_MODEL, 4);
    const __m128 from = Columns(&l.mem(TO_MODEL)).place1(get(l.mem(l.at))), colour = get(l.mem(l.at + 1));
    if (ONE_BY_ONE && plain_vertices(l, true, true)) {
        alignas(16) float f[4], c[4];
        _mm_store_ps(f, from);
        _mm_store_ps(c, colour);
        const VuReg *const at = &l.mem(POSITION + i0), *const normal = &l.mem(NORMAL + i0);
        alignas(16) VuReg s[80];
        for (uint32_t i = 0; i < n; i += 2) {
            const VuReg *const a = at + i, *const b = normal + i;
            const Two x = Two(f[0]) - Two(a, 0), y = Two(f[1]) - Two(a, 1), z = Two(f[2]) - Two(a, 2);
            const Two q = one_by_root(x * x + y * y + z * z);
            (x * Two(b, 0) + y * Two(b, 1) + z * Two(b, 2)).to(s + i, 0);
            (q * q).to(s + i, 1);
        }
        no_less_no_more(s, n, _mm_setr_epi32(0, INT32_MIN, 0, 0), _mm_set1_epi32(INT32_MAX));
        shine(&l.mem(LIGHT + i0), n, c, [&](uint32_t i) { return s[i].f[1] * s[i].f[0]; });
        l.at += 2;
        return true;
    }
    for (uint32_t i = 0; i < n; i++) {
        const __m128 d = _mm_sub_ps(from, get(l.mem(POSITION + i0 + i)));
        const float s = over(sum(mul(d, get(l.mem(NORMAL + i0 + i)))), 0.0f), q = one_by_root(sum(mul(d, d)));
        add_light(l.mem(LIGHT + i0 + i), mul(colour, all(q * q * s)));
    }
    l.at += 2;
    return true;
}

bool spot(List &l)                      // 19A
{
    const uint32_t n = l.count(), i0 = l.first();
    lit(l, n, 4, true);
    if (!n)
        return false;
    l.reads(DIRECTION_TO_MODEL, 3);
    l.reads(TO_MODEL + 3, 1);
    l.reads(SPHERE, 1);
    const Columns turn(&l.mem(DIRECTION_TO_MODEL), 3);
    const __m128 from = add(turn.direction(get(l.mem(l.at))), get(l.mem(TO_MODEL + 3))), colour = get(l.mem(l.at + 1)),
                 axis = turn.direction(_mm_sub_ps(_mm_setzero_ps(), get(l.mem(l.at + 2)))), sphere = get(l.mem(SPHERE));
    alignas(16) float cone[4], ball[4];
    _mm_store_ps(cone, get(l.mem(l.at + 3)));
    _mm_store_ps(ball, sphere);
    l.at += 4;
    // The model's sphere against a cone moved back so far that it touches it.
    const __m128 back = _mm_sub_ps(from, _mm_sub_ps(sphere, mul(axis, all(ball[3] * cone[3]))));
    const float along = sum(mul(back, axis));
    if (signbit(along) || signbit(along * along - sum(mul(back, back)) * cone[2]))
        return true;
    if (ONE_BY_ONE && plain_vertices(l, true, true)) {
        alignas(16) float f[4], c[4], a[4];
        _mm_store_ps(f, from);
        _mm_store_ps(c, colour);
        _mm_store_ps(a, axis);
        const VuReg *const at = &l.mem(POSITION + i0), *const normal = &l.mem(NORMAL + i0);
        alignas(16) VuReg s[80];
        for (uint32_t i = 0; i < n; i += 2) {
            const VuReg *const p = at + i, *const b = normal + i;
            const Two x = Two(f[0]) - Two(p, 0), y = Two(f[1]) - Two(p, 1), z = Two(f[2]) - Two(p, 2);
            const Two q = one_by_root(x * x + y * y + z * z), x1 = x * q, y1 = y * q, z1 = z * q;
            ((x1 * Two(a[0]) + y1 * Two(a[1]) + z1 * Two(a[2]) - Two(cone[0])) * Two(cone[1])).to(s + i, 0);
            (x1 * Two(b, 0) + y1 * Two(b, 1) + z1 * Two(b, 2)).to(s + i, 1);
            q.to(s + i, 2);
        }
        no_less_no_more(s, n, _mm_setr_epi32(0, 0, INT32_MIN, 0), _mm_setr_epi32(0x3F800000, 0x3F800000, INT32_MAX, 0));    // 0 to 1
        shine(&l.mem(LIGHT + i0), n, c, [&](uint32_t i) { return s[i].f[2] * (s[i].f[0] * s[i].f[1]); });
        return true;
    }
    for (uint32_t i = 0; i < n; i++) {
        const __m128 d = _mm_sub_ps(from, get(l.mem(POSITION + i0 + i)));
        const float q = one_by_root(sum(mul(d, d)));
        const __m128 unit = mul(d, all(q));
        const float inside = under(over((sum(mul(unit, axis)) - cone[0]) * cone[1], 0.0f), 1.0f),
                    s = under(over(sum(mul(unit, get(l.mem(NORMAL + i0 + i)))), 0.0f), 1.0f);
        add_light(l.mem(LIGHT + i0 + i), mul(colour, all(q * (inside * s))));
    }
    return true;
}

bool texture_from_position(List &l)     // 321
{
    const uint32_t n = l.count(), i0 = l.first();
    if (!n)
        return false;
    l.reads(VERTICES, 1);
    l.reads(l.entry_y, 4);
    l.reads(TO_WORLD, 4);
    l.reads(POSITION + i0, n);
    l.writes(TEXTURE + i0, n, VuTrack::XYZ);
    l.v.shown.written((TEXTURE + i0) & 1023, n);
    const Columns texture(&l.mem(l.entry_y));
    Columns m(nullptr, 0);
    for (int k = 0; k < 4; k++)
        m.c[k] = texture.place(get(l.mem(TO_WORLD + k)));
    if (ONE_BY_ONE && i0 + n <= 80 && numbers(top_of(no_top(), &l.mem(POSITION + i0), n))) {
        turn_all<1, 3>(&l.mem(TEXTURE + i0), &l.mem(POSITION + i0), n, Matrix(m));
        return true;
    }
    for (uint32_t i = 0; i < n; i++)
        put_xyz(l.mem(TEXTURE + i0 + i), m.place1(get(l.mem(POSITION + i0 + i))));
    return true;
}

bool texture_by_matrix(List &l)         // 389: the strip's own places
{
    const uint32_t n = l.whole(STRIP, 3), places = l.whole(STRIP, 0) + l.v.top;
    if (!n)
        return false;
    l.reads(STRIP, 1);
    l.reads(l.at, 4);
    l.adds(places, n);
    l.v.shown.written(places & 1023, n);
    const Columns m(&l.mem(l.at));
    l.at += 4;
    if (ONE_BY_ONE && (places & 1023) + n <= 1024 && l.v.mem_mask == 1023 && numbers(top_of(no_top(), &l.mem(places), n))) {
        turn_all<1, 4>(&l.mem(places), &l.mem(places), n, Matrix(m));
        return true;
    }
    for (uint32_t i = 0; i < n; i++)
        put(l.mem(places + i), m.place1(get(l.mem(places + i))));
    return true;
}

// The vertices that the `n` corners at `indices` are of: from the first of them to the last, the ones between as well.
inline void reads_corners(List &l, uint32_t indices, uint32_t n, bool light, bool texture)
{
    if (!l.v.track)
        return;
    l.reads(indices, n);
    uint32_t least = 1023, most = 0;
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t i = l.mem(indices + j).u[0] & 1023;
        least = std::min(least, i);
        most = std::max(most, i);
    }
    l.reads(PLACED + least, most - least + 1);
    if (light)
        l.reads(LIGHT + least, most - least + 1);
    if (texture)
        l.reads(TEXTURE + least, most - least + 1, VuTrack::XYZ);
}

// 168: marks the triangles of the strip that show their back (or their front,
// by the sign of the entry's second number). The program also reads the two
// quadwords after the strip's corners, for it marks a corner with what it found
// two before: what it makes of them marks nobody. They hold anything (in a full
// strip, its first texture places), so they are left alone here.
// Whether each three corners go round one way, 0x80, or the other, 0: `n` triangles.
inline void turns(uint8_t *turned, const VuReg **corner, uint32_t n)
{
#ifdef ROR_VFP
    // Four at a time, for the reason that turn_pairs() has two; of the last four some may be for nobody.
    for (uint32_t k = n; k & 3; k++)
        corner[k + 2] = corner[0];
    if (!n)
        return;
    const VuReg *a, *b, *c, *d;
    __asm__ volatile(
        ".syntax unified\n"
        "ldr %[a], [%[corner]], #4\nldr %[b], [%[corner]], #4\n"
        "vldr d4, [%[a]]\nvldr s16, [%[a], #12]\n"
        "vldr d5, [%[b]]\nvldr s17, [%[b], #12]\n"
        "1:\n"                                     // six corners: x and y in d0 to d5, w in s12 to s17
        "ldr %[a], [%[corner]], #4\nldr %[b], [%[corner]], #4\n"
        "vmov d0, d4\nvmov d1, d5\nvmov d6, d8\n"
        "ldr %[c], [%[corner]], #4\nldr %[d], [%[corner]], #4\n"
        "vldr d2, [%[a]]\nvldr s14, [%[a], #12]\n"
        "vldr d3, [%[b]]\nvldr s15, [%[b], #12]\n"
        "vldr d4, [%[c]]\nvldr s16, [%[c], #12]\n"
        "vldr d5, [%[d]]\nvldr s17, [%[d], #12]\n"
        // the first two corners' cross product
        "vmul.f32 s18, s1, s13\nvmul.f32 s22, s12, s2\nvmul.f32 s26, s0, s3\n"
        "vmul.f32 s19, s3, s14\nvmul.f32 s23, s13, s4\nvmul.f32 s27, s2, s5\n"
        "vmul.f32 s20, s5, s15\nvmul.f32 s24, s14, s6\nvmul.f32 s28, s4, s7\n"
        "vmul.f32 s21, s7, s16\nvmul.f32 s25, s15, s8\nvmul.f32 s29, s6, s9\n"
        "vmls.f32 s18, s3, s12\nvmls.f32 s22, s13, s0\nvmls.f32 s26, s2, s1\n"
        "vmls.f32 s19, s5, s13\nvmls.f32 s23, s14, s2\nvmls.f32 s27, s4, s3\n"
        "vmls.f32 s20, s7, s14\nvmls.f32 s24, s15, s4\nvmls.f32 s28, s6, s5\n"
        "vmls.f32 s21, s9, s15\nvmls.f32 s25, s16, s6\nvmls.f32 s29, s8, s7\n"
        // by the third
        "vmul.f32 s18, s18, s4\nvmul.f32 s19, s19, s6\nvmul.f32 s20, s20, s8\nvmul.f32 s21, s21, s10\n"
        "vmla.f32 s18, s22, s5\nvmla.f32 s19, s23, s7\nvmla.f32 s20, s24, s9\nvmla.f32 s21, s25, s11\n"
        "vmla.f32 s18, s26, s14\nvmla.f32 s19, s27, s15\nvmla.f32 s20, s28, s16\nvmla.f32 s21, s29, s17\n"
        "subs %[n], %[n], #4\n"
        "vmov d22, d9\nvmov d23, d10\n"
        "vshr.u32 q11, q11, #31\n"
        "vshl.i32 q11, q11, #7\n"
        "vmovn.i32 d22, q11\n"
        "vmovn.i16 d22, q11\n"
        "vst1.32 {d22[0]}, [%[turned]]!\n"
        "bgt 1b\n"
        : [corner] "+r"(corner), [turned] "+r"(turned), [n] "+r"(n), [a] "=&r"(a), [b] "=&r"(b), [c] "=&r"(c), [d] "=&r"(d)
        :
        : "cc", "memory", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "q11");
#else
    for (uint32_t k = 0; k < n; k++) {
        const float *const a = corner[k]->f, *const b = corner[k + 1]->f, *const c = corner[k + 2]->f;
        VuReg s;
        s.f[0] = (a[1] * b[3] - b[1] * a[3]) * c[0] + (a[3] * b[0] - b[3] * a[0]) * c[1] + (a[0] * b[1] - b[0] * a[1]) * c[3];
        turned[k] = s.u[0] >> 31 << 7;
    }
#endif
}

bool turned_away(List &l)
{
    const uint32_t n = l.whole(STRIP, 3), strip = l.whole(STRIP, 2) + l.v.top;
    if (!n)
        return false;
    l.reads(STRIP, 1);
    l.reads(strip, n);
    l.writes(strip, n);
    l.v.shown.written(strip & 1023, n);
    const float side = ps2_float(l.mem(l.at - 1).f[1]);
    enum { MOST = 64 };
    if (ONE_BY_ONE && n >= 2 && n <= MOST && strip + n <= 1024 && l.v.mem_mask == 1023 && (strip >= PLACED + 80 || strip + n <= PLACED)) {
        VuReg *const index = &l.mem(strip);
        const VuReg *const placed = &l.mem(PLACED);
        const VuReg *corner[MOST + 4];
        uint32_t last = 0;
        for (uint32_t j = 0; j < n; j++) {
            const uint32_t i = index[j].u[0] & 1023;
            last = std::max(last, i);
            corner[j] = placed + i;
        }
        VuShown &shown = l.v.shown;
        shown.begin();
        if (last < 80 && last >= shown.placed) {        // of all there are, for the strips to come
            uint32_t end = std::max(last + 1, std::min(l.count(), 80u));
            l.reads(VERTICES, 1);
            l.reads(PLACED, end);
            if (!numbers(top_of(no_top(), placed, end)))
                end = numbers(top_of(no_top(), placed, last + 1)) ? last + 1 : 0;
            shown.placed = end;
        }
        if (last < shown.placed) {
            const uint32_t other = signbit(side) ? 0x80 : 0;
            uint8_t turned[MOST + 8];               // the triangle that ends at each corner
            turned[0] = turned[1] = (uint8_t)other;
            turns(turned + 2, corner, n - 2);
            for (uint32_t j = 0; j < n; j++) {
                const uint32_t mark = (0x7FFF + (turned[j] ^ other) + (index[j].u[1] & 0xFFFF)) & 0x8000;
                index[j].u[0] = (index[j].u[0] & 0xFFFF) | mark;
            }
            return true;
        }
    }
    reads_corners(l, strip, n, false, false);
    const auto corner = [&](uint32_t j) {           // x, y and w
        const __m128 p = get(l.mem(PLACED + l.whole(strip + j, 0)));
        return _mm_shuffle_ps(p, p, _MM_SHUFFLE(3, 3, 1, 0));
    };
    const auto turn = [](__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 0, 2, 1)); };
    const auto turn2 = [](__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 1, 0, 2)); };
    __m128 a = corner(0), b = n > 1 ? corner(1) : a;
    uint32_t away[2] = {0, 0};                      // the triangles that end at this vertex and the next
    for (uint32_t j = 0; j < n; j++) {
        VuReg &index = l.mem(strip + j);
        const uint32_t mark = (0x7FFF + away[0] + (index.u[1] & 0xFFFF)) & 0x8000;
        away[0] = away[1];
        if (j + 2 >= n) {
            index.u[0] = (index.u[0] & 0xFFFF) | mark;
            continue;
        }
        const __m128 c = corner(j + 2);
        const __m128 cross = _mm_sub_ps(mul(turn(a), turn2(b)), mul(turn(b), turn2(a)));
        away[1] = signbit(sum(mul(cross, c)) * side) ? 0x80 : 0;
        index.u[0] = (index.u[0] & 0xFFFF) | mark;
        a = b;
        b = c;
    }
    return true;
}

// Which sides of the view a corner is out of, as CLIP gives them: x > w, x < -w,
// then y and z.
inline unsigned outside(__m128 p)
{
    alignas(16) float f[4];
    _mm_store_ps(f, p);
    const float w = fabsf(f[3]);
    unsigned bits = 0;
    for (int k = 0; k < 3; k++)
        bits |= (f[k] > w ? 1u : 0u) << 2 * k | (f[k] < -w ? 2u : 0u) << 2 * k;
    return bits;
}

#ifndef ROR_ONE_BY_ONE
inline __m128i ror_whole_within(__m128 v, __m128 low, __m128 high, int bits)        // simd.h has it for the others
{
    const __m128 x = mul(least(most(v, low), high), all((float)(1 << bits)));
    return _mm_castps_si128(_mm_xor_ps(_mm_castsi128_ps(_mm_cvttps_epi32(x)), _mm_cmpge_ps(x, all(2147483648.0f))));
}
#endif
// What the whole numbers are kept within: none and full a colour, low and high a
// place with the fog beside it, least and most anything.
struct Limits {
    __m128 none = _mm_setzero_ps(), full = all(255.0f), least = all(-ps2_float(INFINITY)), most = all(ps2_float(INFINITY)),
           low = _mm_blendv_ps(none, least, xyz_mask()), high = _mm_blendv_ps(full, most, xyz_mask());
};
// outside() by the bits: floats without their sign are in the order of their
// bits, and no denormal is more than another.
inline unsigned outside_bits(const VuReg &p)
{
    const uint32_t w = std::max(p.u[3] & 0x7FFFFFFF, 0x007FFFFFu);
    unsigned bits = 0;
    for (int k = 0; k < 3; k++)
        if ((p.u[k] & 0x7FFFFFFF) > w)
            bits |= (p.u[k] >> 31 ? 2u : 1u) << 2 * k;
    return bits;
}

// A strip with corners outside the view: TO_CLIP has made the positions, and
// the two rows after it lead from there to the screen.
// What the program sends to wait for the packet before: a tag with nothing after it.
inline void empty_packet(List &l)
{
    if (!l.v.track)
        return;
    l.reads(PACKETS, 1);
    l.v.track->lost |= (l.mem(PACKETS).u[0] & 0xFFFF) != 0x8000;
}

struct Cutter {
    enum { PACKET = 876, CORNERS = 918, OTHER = 948, KEPT = 1020 };      // places in memory
    struct Corner { __m128 place, colour, texture; };
    List &l;
    __m128 scale, offset;
    float fog, fog_by;

    explicit Cutter(List &list)
        : l(list), scale(get(l.mem(TO_CLIP + 4))), offset(get(l.mem(TO_CLIP + 5))), fog(ps2_float(l.mem(FOG).f[2])),
          fog_by(ps2_float(l.mem(FOG).f[3]))
    {
    }
    __m128 on_screen(__m128 p) const { return add(mul(scale, p), mul(offset, _mm_shuffle_ps(p, p, 0xFF))); }
    static float w(__m128 v) { return _mm_shuffle_ps(v, v, 0xFF)[0]; }
    float fog_at(float q) const { return under(over(fog + fog_by * q, 0.0f), 255.0f); }
    Corner corner(uint32_t at) const { return {get(l.mem(at)), get(l.mem(at + 1)), get(l.mem(at + 2))}; }
    void keep(uint32_t &at, const Corner &c)
    {
        put(l.mem(at++), c.place);
        put(l.mem(at++), c.colour);
        put(l.mem(at++), c.texture);
    }
    // Where the side between two corners crosses a plane of the view.
    Corner crossing(const Corner &a, const Corner &b, int axis, float side)
    {
        alignas(16) float p[4], q[4];
        _mm_store_ps(p, a.place);
        _mm_store_ps(q, b.place);
        const float da = p[axis] - p[3] * side, db = q[axis] - q[3] * side;
        const __m128 of_a = all(fabsf(db)), of_b = all(fabsf(da)), by = all(fabsf(divide(1.0f, db - da)));
        const auto between = [&](__m128 x, __m128 y) { return mul(add(mul(x, of_a), mul(y, of_b)), by); };
        const VuReg tag = l.mem(TAG);
        for (int k = 1; k < 4; k++)
            l.mem(PACKET).u[k] = tag.u[k];
        return {between(a.place, b.place), add(between(a.colour, b.colour), all(0.001f)), between(a.texture, b.texture)};
    }
    void begin_fan(uint32_t n)
    {
        if (l.v.track) {                            // a triangle that no plane cuts goes with the tag of the one before
            for (int k = 1; k < 4; k++)
                l.v.track->lost |= l.mem(PACKET).u[k] == VuTrack::NOTHING;
            empty_packet(l);
        }
        l.mem(PACKET).u[0] = (n + 0x8000) & 0xFFFF;
        l.v.xgkick(l.v, PACKETS);
    }
#ifdef ROR_ONE_BY_ONE
    // cut() for corners that are all numbers, float by float.
    void cut_one_by_one()
    {
        VuReg *in = &l.mem(CORNERS), *out = &l.mem(OTHER);
        uint8_t sides[2][12], *in_side = sides[0], *out_side = sides[1];
        uint32_t n = 3;
        for (int k = 0; k < 4; k++)
            in_side[k] = (uint8_t)outside_bits(in[3 * k]);
        const auto as_zero = [](VuReg &to, const VuReg &from) {         // from + 0: a -0 and a denormal are 0
            const __m128i v = _mm_loadu_si128((const __m128i *)from.u);
            _mm_storeu_si128((__m128i *)to.u, ror_no_denormals(v));
        };
        VuReg &head = l.mem(PACKET);
        const VuReg tag = l.mem(TAG);
        unsigned any = in_side[0] | in_side[1] | in_side[2];
        // What a plane does that nobody is out of: a copy with its zeros made 0; once that is
        // done, a mere copy; and once both places hold the same, nothing.
        enum { ANY, ZEROS, SAME } state = ANY;
        for (const Plane &plane : kPlanes) {
            VuReg *to = out;
            if (!(any & plane.bit)) {
                if (state == ANY) {
                    to[0] = in[0];
                    to[1] = in[1];
                    for (uint32_t k = 2; k < 3 * n; k++)
                        as_zero(to[k], in[k]);
                    for (uint32_t k = 0; k < 3; k++)
                        to[3 * n + k] = to[k];
                } else if (state == ZEROS) {
                    for (uint32_t k = 0; k < 3 * n + 3; k++)
                        to[k] = in[k];
                }
                state = state == ANY ? ZEROS : SAME;
                std::swap(in, out);
                memcpy(out_side, in_side, sizeof sides[0]);
                std::swap(in_side, out_side);
                continue;
            }
            state = ANY;
            any = 0;
            uint32_t kept = 0;
            const auto keep_corner = [&](uint32_t k) {
                const VuReg *const c = in + 3 * k;
                if (k) {
                    as_zero(to[0], c[0]);
                    as_zero(to[1], c[1]);
                } else {
                    to[0] = c[0];
                    to[1] = c[1];
                }
                as_zero(to[2], c[2]);
                any |= out_side[kept++] = in_side[k];
                to += 3;
            };
            for (uint32_t k = 1; k <= n; k++) {
                const bool a_out = in_side[k - 1] & plane.bit;
                if (!a_out)
                    keep_corner(k - 1);
                if (a_out == !!(in_side[k] & plane.bit))
                    continue;
                const VuReg *const a = in + 3 * (k - 1), *const b = a + 3;
                const float da = a[0].f[plane.axis] - a[0].f[3] * plane.side, db = b[0].f[plane.axis] - b[0].f[3] * plane.side,
                            of_a = fabsf(db), of_b = fabsf(da), by = fabsf(one_by(db - da));
                for (int r = 0; r < 3; r++) {
                    const float x = (a[r].f[0] * of_a + b[r].f[0] * of_b) * by, y = (a[r].f[1] * of_a + b[r].f[1] * of_b) * by,
                                z = (a[r].f[2] * of_a + b[r].f[2] * of_b) * by, w = (a[r].f[3] * of_a + b[r].f[3] * of_b) * by;
                    if (r == 1)
                        to[1].f[0] = x + 0.001f, to[1].f[1] = y + 0.001f, to[1].f[2] = z + 0.001f, to[1].f[3] = w + 0.001f;
                    else
                        to[r].f[0] = x, to[r].f[1] = y, to[r].f[2] = z, to[r].f[3] = w;
                }
                for (int t = 1; t < 4; t++)
                    head.u[t] = tag.u[t];
                any |= out_side[kept++] = (uint8_t)outside_bits(to[0]);
                to += 3;
            }
            if (!kept)
                return;
            to[0] = out[0];
            to[1] = out[1];
            to[2] = out[2];
            out_side[kept] = out_side[0];
            n = kept;
            std::swap(in, out);
            std::swap(in_side, out_side);
        }
        begin_fan(n);
        alignas(16) float s[4], o[4];
        _mm_store_ps(s, scale);
        _mm_store_ps(o, offset);
        const float fog_ = fog, by_ = fog_by;
        const Limits limits;
        for (uint32_t k = 0; k < n; k++) {
            const VuReg *const c = in + 3 * k;
            VuReg *const to = &head + 1 + 4 * k;
            const float w = c[0].f[3], q = one_by(s[3] * w + o[3] * w), x = (s[0] * c[0].f[0] + o[0] * w) * q,
                        y = (s[1] * c[0].f[1] + o[1] * w) * q, z = (s[2] * c[0].f[2] + o[2] * w) * q,
                        z3 = (s[3] * w + o[3] * w) * q, f = fog_ + by_ * q;
            alignas(16) VuReg place, fogged;
            place.f[0] = x, place.f[1] = y, place.f[2] = z, place.f[3] = z3;
            fogged.f[0] = fogged.f[1] = fogged.f[2] = 0.0f, fogged.f[3] = f;
            to[1].f[0] = c[2].f[0] * q, to[1].f[1] = c[2].f[1] * q, to[1].f[2] = c[2].f[2] * q, to[1].f[3] = c[2].f[3];
            _mm_store_si128((__m128i *)fogged.u, ror_whole_within(_mm_load_ps(fogged.f), limits.low, limits.high, 4));
            _mm_storeu_si128((__m128i *)to[2].u, ror_whole_within(_mm_loadu_ps(c[1].f), limits.least, limits.most, 0));
            _mm_storeu_si128((__m128i *)to[3].u, ror_whole_within(_mm_load_ps(place.f), limits.least, limits.most, 4));
            to[0].u[3] = fogged.u[3];
        }
        l.v.xgkick(l.v, PACKET);
    }
#endif
    // The part of a triangle (its corners at `in`, the first again at the
    // end) inside each plane in turn, sent as a fan.
    struct Plane { int axis; float side; unsigned bit; };
    static constexpr Plane kPlanes[6] = {{2, -1.0f, 32}, {2, 1.0f, 16}, {0, -1.0f, 2}, {0, 1.0f, 1}, {1, -1.0f, 8}, {1, 1.0f, 4}};
    void cut()
    {
        uint32_t in = CORNERS, out = OTHER, n = 3;
        const __m128 zero = _mm_setzero_ps();
        for (const Plane &plane : kPlanes) {
            uint32_t to = out, kept = 0;
            Corner a = corner(in);
            a.texture = add(a.texture, zero);       // which makes a -0 0
            bool a_out = outside(a.place) & plane.bit;
            for (uint32_t k = 1; k <= n; k++) {
                const Corner b = corner(in + 3 * k);
                const bool b_out = outside(b.place) & plane.bit;
                if (!a_out) {
                    keep(to, a);
                    kept++;
                }
                if (a_out != b_out) {
                    keep(to, crossing(a, b, plane.axis, plane.side));
                    kept++;
                }
                a = {add(b.place, zero), add(b.colour, zero), add(b.texture, zero)};
                a_out = b_out;
            }
            if (!kept)
                return;
            keep(to, corner(out));
            n = kept;
            std::swap(in, out);
        }
        begin_fan(n);
        for (uint32_t k = 0; k < n; k++) {
            const Corner c = corner(in + 3 * k);
            const __m128 place = on_screen(c.place);
            const float q = divide(1.0f, w(place));
            VuReg *const to = &l.mem(PACKET + 1 + 4 * k);
            alignas(16) VuReg f;
            put(f, whole(all(fog_at(q)), 16.0f));
            to[0].u[3] = f.u[3];
            put(to[1], _mm_blendv_ps(c.texture, mul(c.texture, all(q)), xyz_mask()));
            put(to[2], whole(c.colour, 1.0f));
            put(to[3], whole(mul(place, all(q)), 16.0f));
        }
        l.v.xgkick(l.v, PACKET);
    }
};

// What a strip with corners outside the view does at corner j, the third of a triangle
// that has some; c gives a corner by its distance back from j.
template <bool MADE, bool PLAIN, class Corners>
void across(List &l, Cutter &cutter, const unsigned *out, uint32_t left, uint32_t at, uint32_t index, uint32_t back, const Corners &c)
{
    const unsigned beyond = out[0] & out[1] & out[2];
    if (l.v.track)
        l.v.track->cutter = true;
    if (beyond == 1)                        // the last test's branch stores this on its way out
        l.mem(Cutter::KEPT + 2).u[0] = left;
    if (beyond)
        return;
    l.sent(SENT_CUT, &VuTrack::cut, 1);
    // The program keeps its registers here.
    const uint32_t kept[10] = {left, at, index, (uint32_t)(out[0] != 0) + (out[1] != 0) + (out[2] != 0), out[1] != 0,
                               out[2] != 0, 0x7FFF, MADE ? 0x4E4u : 0x49Fu, l.at & 0xFFFF, back};
    for (int k = 0; k < 4; k++) {
        l.mem(Cutter::KEPT + 2).u[k] = kept[k];
        l.mem(Cutter::KEPT + 1).u[k] = kept[4 + k];
    }
    l.mem(Cutter::KEPT).u[0] = kept[8];
    l.mem(Cutter::KEPT).u[1] = kept[9];
    const Cutter::Corner last[3] = {c(2), c(1), c(0)};
    const bool flat = l.mem(TAG).u[1] & 1;
    uint32_t in = Cutter::CORNERS;
    for (const int k : {0, 1, 2, 0}) {
        Cutter::Corner corner = last[k];
        if (flat)
            corner.colour = last[2].colour;
        cutter.keep(in, corner);
    }
#ifdef ROR_ONE_BY_ONE
    if (PLAIN)
        return cutter.cut_one_by_one();
#endif
    cutter.cut();
}

#ifdef ROR_ONE_BY_ONE
// The numbers of a strip where the loops below may read them.
struct Plain {
    const VuReg *index, *placed, *light, *colour, *texture;
    VuReg *packet;
};
template <bool MADE> bool plain_strip(List &l, Plain &p, uint32_t n, uint32_t to, uint32_t places, uint32_t colours, uint32_t indices)
{
    const uint32_t end = to + 1 + 4 * n;
    if (n > 128 || l.v.mem_mask != 1023 || end > 1024 || places + n > 1024 || colours + n > 1024 || indices + n > 1024)
        return false;
    const auto apart = [&](uint32_t from, uint32_t many) { return from + many <= to || from >= end; };
    p.index = &l.mem(indices);
    uint32_t most = 0;
    for (uint32_t j = 0; j < n; j++)
        most = std::max(most, p.index[j].u[0] & 1023);  // the flag above is another's
    if (most >= 80 || !apart(PLACED, 80) || !apart(LIGHT, 80) || !apart(places, n) || !apart(colours, n) || !apart(indices, n) ||
        (MADE && !apart(TEXTURE, 80)))
        return false;
    p.placed = &l.mem(PLACED);
    p.light = &l.mem(LIGHT);
    p.colour = &l.mem(colours);
    p.texture = &l.mem(MADE ? (uint32_t)TEXTURE : places);
    p.packet = &l.mem(to) + 1;
    const Top top = top_of(top_of(top_of(no_top(), p.placed, most + 1), p.light, most + 1), p.colour, n);
    return numbers(top_of(top, p.texture, MADE ? most + 1 : n));
}
// strip_cut(): each corner as in strip(), and then the triangles to cut.
template <bool MADE, class Corners>
bool strip_cut_one_by_one(List &l, Cutter &cutter, const Corners &corner, uint32_t n, uint32_t to, uint32_t places, uint32_t colours,
                          uint32_t indices, uint32_t back)
{
    enum { WRITTEN = Cutter::PACKET };              // from here on the cutter writes
    Plain p;
    if (to + 1 + 4 * n > WRITTEN || places + n > WRITTEN || colours + n > WRITTEN || indices + n > WRITTEN ||
        !plain_strip<MADE>(l, p, n, to, places, colours, indices))
        return false;
    alignas(16) float by[4], added[4], scale[4], offset[4];
    _mm_store_ps(by, get(l.mem(COLOUR_FACTOR)));
    _mm_store_ps(added, get(l.mem(LIGHT_ADDED)));
    _mm_store_ps(scale, cutter.scale);
    _mm_store_ps(offset, cutter.offset);
    uint8_t out[128];
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t i = p.index[j].u[0] & 1023;
        const VuReg *const at = p.placed + i, *const s = p.light + i, *const c = p.colour + j, *const t = p.texture + (MADE ? i : j);
        VuReg *const o = p.packet + 4 * j;
        out[j] = (uint8_t)outside_bits(*at);
        const float pw = at->f[3];
        const float x = scale[0] * at->f[0] + offset[0] * pw, y = scale[1] * at->f[1] + offset[1] * pw,
                    z = scale[2] * at->f[2] + offset[2] * pw, q = one_by(scale[3] * pw + offset[3] * pw);
        const float o0 = c->f[0] * by[0], o1 = c->f[1] * by[1], o2 = c->f[2] * by[2], o3 = c->f[3] * by[3];
        const float r = added[0] * o0 + s->f[0] * o0, g = added[1] * o1 + s->f[1] * o1, b = added[2] * o2 + s->f[2] * o2,
                    a = added[3] * o3 + s->f[3] * o3;
        const float u = t->f[0] * q, v = t->f[1] * q, k = t->f[2] * q, x1 = x * q, y1 = y * q, z1 = z * q,
                    f = cutter.fog + cutter.fog_by * q;
        o[1].f[0] = u, o[1].f[1] = v, o[1].f[2] = k;
        o[2].f[0] = r, o[2].f[1] = g, o[2].f[2] = b, o[2].f[3] = a;
        o[3].f[0] = x1, o[3].f[1] = y1, o[3].f[2] = z1, o[3].f[3] = f;
    }
    const Limits limits;
    for (uint32_t j = 0; j < n; j++) {
        VuReg *const o = p.packet + 4 * j;
        const uint32_t index = p.index[j].u[0] & 0xFFFF;
        const bool cuts = j >= 2 && (out[j] | out[j - 1] | out[j - 2]);
        const __m128i rgba = ror_whole_within(_mm_loadu_ps(o[2].f), limits.none, limits.full, 0),
                      place = _mm_add_epi32(ror_whole_within(_mm_loadu_ps(o[3].f), limits.low, limits.high, 4),
                                            _mm_setr_epi32(0, 0, 0, index & 0x8000 || cuts ? 0x8000 : 0));
        _mm_storeu_si128((__m128i *)o[2].u, rgba);
        _mm_storeu_si128((__m128i *)o[0].u, place);
        _mm_storeu_si128((__m128i *)o[3].u, place);
        if (cuts && !(index & 0x8000)) {
            const unsigned three[3] = {out[j - 2], out[j - 1], out[j]};
            across<MADE, true>(l, cutter, three, n - j, to + 1 + 4 * j, index, back, [&](uint32_t before) { return corner(j - before); });
        }
    }
    return true;
}
#endif

// From whole numbers: a place with the fog beside it, and a colour.
inline void put_place(VuShown::Vertex &to, __m128i place)
{
#ifdef __ARM_NEON
    const uint32x4_t p = (uint32x4_t)place;
    vst1_u32(&to.z, vtrn_u32(vget_high_u32(p), vreinterpret_u32_u16(vmovn_u32(p))).val[0]);
    vst1q_lane_u32(&to.fog, p, 3);
#else
    VuReg p;
    _mm_storeu_si128((__m128i *)p.u, place);
    to.z = p.u[2];
    to.xy = (p.u[0] & 0xFFFF) | p.u[1] << 16;
    to.fog = p.u[3];
#endif
}
inline void put_colour(uint32_t *to, __m128i rgba)
{
#ifdef __ARM_NEON
    const uint16x4_t narrow = vmovn_u32((uint32x4_t)rgba);
    vst1_lane_u32(to, vreinterpret_u32_u8(vmovn_u16(vcombine_u16(narrow, narrow))), 0);
#else
    VuReg c;
    _mm_storeu_si128((__m128i *)c.u, rgba);
    *to = (c.u[0] & 255) | (c.u[1] & 255) << 8 | (c.u[2] & 255) << 16 | c.u[3] << 24;
#endif
}
inline void unseen(SentCorner &c)
{
#ifdef __ARM_NEON
    const uint32x4_t none = vdupq_n_u32(0);
    vst1q_u32((uint32_t *)c.stq, none);
    vst1q_u32((uint32_t *)&c.x, vsetq_lane_u32(0x80000000, none, 1));
#else
    c = SentCorner{{0, 0, 0}, 0, 0, 0, 0, 0x8000, 0, 0};
#endif
}
// Whether some are not as one.
#ifdef __ARM_NEON
typedef uint32x4_t Other;
inline Other no_other() { return vdupq_n_u32(0); }
inline Other other_than(Other o, const VuReg &a, const VuReg &b) { return vorrq_u32(o, veorq_u32(vld1q_u32(a.u), vld1q_u32(b.u))); }
inline bool others(Other o) { return vget_lane_u64(vreinterpret_u64_u32(vqmovn_u64(vreinterpretq_u64_u32(o))), 0) != 0; }
#else
typedef uint32_t Other;
inline Other no_other() { return 0; }
inline Other other_than(Other o, const VuReg &a, const VuReg &b)
{
    for (int k = 0; k < 4; k++)
        o |= a.u[k] ^ b.u[k];
    return o;
}
inline bool others(Other o) { return o != 0; }
#endif

// The colour of a corner before it is a whole number: its vertex's light and its own colour.
template <bool CUTS> struct Lit {
    float by[4], added[4];
    explicit Lit(List &l)
    {
        const __m128 factor = get(l.mem(COLOUR_FACTOR)), more = get(l.mem(LIGHT_ADDED));
        _mm_storeu_ps(by, factor);
        _mm_storeu_ps(added, CUTS ? more : mul(more, factor));
    }
    void make(VuReg *to, const VuReg *s, const VuReg &c) const          // of two vertices
    {
        const Two c0(c.f[0]), c1(c.f[1]), c2(c.f[2]), c3(c.f[3]), s0(s, 0), s1(s, 1), s2(s, 2), s3(s, 3);
        Two r = s0, g = s1, b = s2, a = s3;
        if (CUTS) {
            const Two o0 = c0 * Two(by[0]), o1 = c1 * Two(by[1]), o2 = c2 * Two(by[2]), o3 = c3 * Two(by[3]);
            r = Two(added[0]) * o0 + s0 * o0, g = Two(added[1]) * o1 + s1 * o1, b = Two(added[2]) * o2 + s2 * o2, a = Two(added[3]) * o3 + s3 * o3;
        } else {
            r = s0 * Two(by[0]) + Two(added[0]), g = s1 * Two(by[1]) + Two(added[1]), b = s2 * Two(by[2]) + Two(added[2]), a = s3 * Two(by[3]) + Two(added[3]);
            r = r * c0, g = g * c1, b = b * c2, a = a * c3;
        }
        r.to(to, 0), g.to(to, 1), b.to(to, 2), a.to(to, 3);
    }
    void make(float *to, const VuReg &s, const VuReg &c) const
    {
        const float s0 = s.f[0], s1 = s.f[1], s2 = s.f[2], s3 = s.f[3], c0 = c.f[0], c1 = c.f[1], c2 = c.f[2], c3 = c.f[3];
        float r, g, b, a;
        if (CUTS) {
            const float o0 = c0 * by[0], o1 = c1 * by[1], o2 = c2 * by[2], o3 = c3 * by[3];
            r = added[0] * o0 + s0 * o0, g = added[1] * o1 + s1 * o1, b = added[2] * o2 + s2 * o2, a = added[3] * o3 + s3 * o3;
        } else {
            r = s0 * by[0] + added[0], g = s1 * by[1] + added[1], b = s2 * by[2] + added[2], a = s3 * by[3] + added[3];
            r = r * c0, g = g * c1, b = b * c2, a = a * c3;
        }
        to[0] = r, to[1] = g, to[2] = b, to[3] = a;
    }
};

#ifdef ROR_VFP
// light_vertices() for `n` vertices, an even number: more + light * by, times `with` if there is one, as bytes.
inline void light_pairs(uint32_t *rgba, const VuReg *light, uint32_t n, const float *by, const float *more, const float *with)
{
    const uint32_t step = sizeof(VuShown::Vertex);
    __asm__ volatile(
        ".syntax unified\n"
        "vldmia %[by], {d0-d1}\n"
        "vldmia %[more], {d2-d3}\n"
        "cmp %[with], #0\n"
        "it ne\n"
        "vldmiane %[with], {d4-d5}\n"
        "vmov.i32 q8, #0\n"
        "vmov.i32 q9, #0x43000000\n"
        "vorr.i32 q9, #0x007F0000\n"               // 255.0f
        "1:\n"
        "vldmia %[light]!, {d6-d9}\n"
        "vorr q5, q1, q1\n"
        "vorr q6, q1, q1\n"
        "vmla.f32 s20, s0, s12\nvmla.f32 s21, s1, s13\nvmla.f32 s22, s2, s14\nvmla.f32 s23, s3, s15\n"
        "vmla.f32 s24, s0, s16\nvmla.f32 s25, s1, s17\nvmla.f32 s26, s2, s18\nvmla.f32 s27, s3, s19\n"
        "beq 2f\n"
        "vmul.f32 s20, s20, s8\nvmul.f32 s21, s21, s9\nvmul.f32 s22, s22, s10\nvmul.f32 s23, s23, s11\n"
        "vmul.f32 s24, s24, s8\nvmul.f32 s25, s25, s9\nvmul.f32 s26, s26, s10\nvmul.f32 s27, s27, s11\n"
        "2:\n"
        "vmax.f32 q10, q5, q8\nvmax.f32 q11, q6, q8\n"
        "sub %[n], %[n], #2\n"
        "vmin.f32 q10, q10, q9\nvmin.f32 q11, q11, q9\n"
        "teq %[n], #0\n"
        "vcvt.s32.f32 q10, q10\nvcvt.s32.f32 q11, q11\n"
        "vmovn.i32 d20, q10\nvmovn.i32 d21, q11\n"
        "vmovn.i16 d20, q10\n"
        "vst1.32 {d20[0]}, [%[rgba]], %[step]\n"
        "vst1.32 {d20[1]}, [%[rgba]], %[step]\n"
        "beq 3f\n"
        "cmp %[with], #0\n"
        "b 1b\n"
        "3:\n"
        : [rgba] "+r"(rgba), [light] "+r"(light), [n] "+r"(n)
        : [by] "r"(by), [more] "r"(more), [with] "r"(with), [step] "r"(step)
        : "cc", "memory", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "q8", "q9", "q10", "q11");
}
// show_vertices() without CUTS for `n` vertices, an even number. It reads two more. 1 / 0 is infinity here, and the unit's most.
inline void show_pairs(VuShown::Vertex *to, const VuReg *at, uint32_t n, const float *fog, const Limits &limits)
{
    float *q = &to->q;
    __asm__ volatile(
        ".syntax unified\n"
        "vldmia %[fog], {d0-d1}\n"                 // fog, by, 1
        "vldmia %[low], {d16-d17}\nvldmia %[high], {d18-d19}\n"
        "vldmia %[least], {d26-d27}\nvldmia %[most], {d28-d29}\n"
        "vldmia %[at]!, {d4-d7}\n"
        "vdiv.f32 s16, s2, s11\nvdiv.f32 s17, s2, s15\n"
        "1:\n"
        "vldmia %[at]!, {d12-d15}\n"
        "vdiv.f32 s18, s2, s27\nvdiv.f32 s19, s2, s31\n"      // while the two before are made
        "vmax.f32 d8, d8, d26\n"
        "subs %[n], %[n], #2\n"
        "vmin.f32 d8, d8, d28\n"
        "vmov.f32 s11, s0\nvmov.f32 s15, s0\n"
        "vmul.f32 s8, s8, s16\nvmul.f32 s9, s9, s16\nvmul.f32 s10, s10, s16\nvmla.f32 s11, s1, s16\n"
        "vmul.f32 s12, s12, s17\nvmul.f32 s13, s13, s17\nvmul.f32 s14, s14, s17\nvmla.f32 s15, s1, s17\n"
        "vst1.32 {d8[0]}, [%[q]]\nadd %[q], %[q], #32\n"
        "vst1.32 {d8[1]}, [%[q]]\nadd %[q], %[q], #32\n"
        "vmax.f32 q10, q2, q8\nvmax.f32 q11, q3, q8\n"
        "vmin.f32 q10, q10, q9\nvmin.f32 q11, q11, q9\n"
        "vcvt.s32.f32 q10, q10, #4\nvcvt.s32.f32 q11, q11, #4\n"
        "vorr q2, q6, q6\nvorr q3, q7, q7\nvorr d8, d9, d9\n"
        "vmovn.i32 d24, q10\nvmovn.i32 d25, q11\n"            // x with y, z with fog
        "vtrn.32 d21, d24\nvtrn.32 d23, d25\n"                // z, x with y; fog
        "vst1.32 {d21}, [%[to]]!\nvst1.32 {d24[0]}, [%[to]]\nadd %[to], %[to], #24\n"
        "vst1.32 {d23}, [%[to]]!\nvst1.32 {d25[0]}, [%[to]]\nadd %[to], %[to], #24\n"
        "bne 1b\n"
        : [to] "+r"(to), [at] "+r"(at), [n] "+r"(n), [q] "+r"(q)
        : [fog] "r"(fog), [low] "r"(&limits.low), [high] "r"(&limits.high), [least] "r"(&limits.least), [most] "r"(&limits.most)
        : "cc", "memory", "d0", "d1", "d4", "d5", "d6", "d7", "d8", "d9", "d12", "d13", "d14", "d15", "q8", "q9", "q10", "q11", "q12", "q13", "q14");
}
#endif

// Works out the model's vertices up to `end`, or to the first that is not all numbers: 1 / w, the place on the screen, the fog.
template <bool CUTS> void show_vertices(List &l, VuShown &shown, uint32_t end)
{
    enum { MANY = 16 };
    const VuReg *const placed = &l.mem(PLACED), *const light = &l.mem(LIGHT);
    alignas(16) float scale[4] = {}, offset[4] = {};
    alignas(16) VuReg made[MANY];
    if (CUTS) {
        _mm_store_ps(scale, get(l.mem(TO_CLIP + 4)));
        _mm_store_ps(offset, get(l.mem(TO_CLIP + 5)));
    }
    const float fog = ps2_float(l.mem(FOG).f[2]), fog_by = ps2_float(l.mem(FOG).f[3]);
    const float sx = scale[0], sy = scale[1], sz = scale[2], sw = scale[3], ox = offset[0], oy = offset[1], oz = offset[2], ow = offset[3];
    l.reads(VERTICES, 1);                           // `end` is of it
    l.reads(PLACED + shown.known, end - shown.known);
    l.reads(LIGHT + shown.known, end - shown.known);
    // One that is not a number makes what comes of it none either: the unit rounds towards zero, so nothing else does.
    Top top = top_of(top_of(no_top(), placed + shown.known, end - shown.known), light + shown.known, end - shown.known);
    if (!numbers(top)) {
        shown.numbers = false;
        for (end = shown.known; numbers(top_of(top_of(no_top(), placed[end]), light[end]));)
            end++;
    }
    const Limits limits;
#ifdef ROR_VFP
    if (!CUTS && shown.known < end) {
        const float values[4] = {fog, fog_by, 1, 0};
        show_pairs(shown.vertex + shown.known, placed + shown.known, (end - shown.known + 1) & ~1u, values, limits);
        shown.known = end;
    }
#endif
    while (shown.known < end) {
        const uint32_t some = std::min(end - shown.known, (uint32_t)MANY);
        const VuReg *const at = placed + shown.known;
        VuShown::Vertex *const to = shown.vertex + shown.known;
        // A division takes as long as the rest: two begin while the two vertices before them are made.
        const auto one_by_w = [&](const VuReg *v) {
            const Two w(v, 3), by = CUTS ? Two(sw) * w + Two(ow) * w : w;
            return Two(one_by(by.a), one_by(by.b));
        };
        Two next = one_by_w(at);
        for (uint32_t k = 0; k < some; k += 2) {    // after an odd one whatever comes, for nobody
            const Two q = next, x(at + k, 0), y(at + k, 1), z(at + k, 2);
            if (k + 2 < some)
                next = one_by_w(at + k + 2);
            Two x1 = x, y1 = y, z1 = z;
            if (CUTS) {
                const Two w(at + k, 3);
                x1 = Two(sx) * x + Two(ox) * w, y1 = Two(sy) * y + Two(oy) * w, z1 = Two(sz) * z + Two(oz) * w;
            }
            (x1 * q).to(made + k, 0), (y1 * q).to(made + k, 1), (z1 * q).to(made + k, 2);
            (Two(fog_by) * q + Two(fog)).to(made + k, 3);
            to[k].q = q.a, to[k + 1].q = q.b;
        }
        for (uint32_t k = 0; k < some; k++) {
            put_place(to[k], ror_whole_within(_mm_load_ps(made[k].f), limits.low, limits.high, 4));
            if (CUTS)
                to[k].outside = outside_bits(at[k]);
        }
        shown.known += some;
    }
    shown.lit = false;
}
template <bool CUTS> void light_vertices(List &l, VuShown &shown, const VuReg &colour)
{
    enum { MANY = 16 };
    const VuReg *const light = &l.mem(LIGHT);
    const Lit<CUTS> lit(l);
    memcpy(shown.colour, colour.u, 16);
    shown.lit = true;
    if (!shown.known)
        return;
#ifdef ROR_VFP
    float with[4], more[4];
    for (int k = 0; k < 4; k++) {
        with[k] = CUTS ? colour.f[k] * lit.by[k] : colour.f[k];
        more[k] = CUTS ? lit.added[k] * with[k] : lit.added[k];
    }
    return light_pairs(&shown.vertex->rgba, light, (shown.known + 1) & ~1u, CUTS ? with : lit.by, more, CUTS ? nullptr : with);
#endif
    const Limits limits;
    alignas(16) VuReg made[MANY];
    for (uint32_t i = 0; i < shown.known; i += MANY) {
        const uint32_t some = std::min(shown.known - i, (uint32_t)MANY);
        for (uint32_t k = 0; k < some; k += 2)      // after an odd one whatever comes, for nobody
            lit.make(made + k, light + i + k, colour);
        for (uint32_t k = 0; k < some; k++)
            put_colour(&shown.vertex[i + k].rgba, ror_whole_within(_mm_load_ps(made[k].f), limits.none, limits.full, 0));
    }
}

// A strip that goes to the GS's thread at once, its packet not made in memory: strip_one_by_one() and strip_cut_one_by_one(),
// and what gif.cpp takes of the packet. Only the corners of triangles that show are made; the others of a model's back, or
// beside the view, are marked and no more. CUTS: with corners outside the view, but no triangle to cut. False: not this one.
template <bool MADE, bool CUTS> bool strip_sent(List &l, uint32_t n, uint32_t to, uint32_t places, uint32_t colours, uint32_t indices)
{
    enum { MOST = 32 };                             // i3d has 20 at most
    const uint32_t end = to + 1 + 4 * n;            // of the packet, which the program makes while it reads
    const auto apart = [&](uint32_t from, uint32_t many) { return from + many <= to || from >= end; };
    if (!l.v.strip || n < 3 || n > MOST || l.v.mem_mask != 1023 || end > (CUTS ? (uint32_t)Cutter::PACKET : 1024u) || places + n > 1024
        || colours + n > 1024 || indices + n > 1024 || !apart(PLACED, 80) || !apart(LIGHT, 80) || !apart(places, n) || !apart(colours, n)
        || !apart(indices, n) || (MADE && !apart(TEXTURE, 80)))
        return false;
    const VuReg *const index = &l.mem(indices), *const light = &l.mem(LIGHT), *const colour = &l.mem(colours),
                *const texture = &l.mem(MADE ? (uint32_t)TEXTURE : places);
    // Are all of them numbers? And have all corners one colour, as nearly all of a model's do? The answers are for later: they
    // take a while from NEON.
    Top top = no_top();
    Other other = no_other();
    for (uint32_t j = 0; j < n; j++) {
        other = other_than(other, colour[j], colour[0]);
        if (!MADE)
            top = top_of(top, texture[j]);
    }
    uint32_t most = 0, shows = 0;                   // the triangles that do, each by its last corner
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t word = index[j].u[0];
        most = std::max(most, word & 1023);         // the flag above is another's
        shows |= (~word >> 15 & 1) << j;
    }
    const uint32_t first = shows & 3;               // the first two corners end none, but may be marked
    shows &= ~3u;
    if (most >= 80)
        return false;
    VuShown &shown = l.v.shown;
    shown.begin();
    if (shown.cuts != CUTS) {
        shown.cuts = CUTS;
        shown.lit = false;
        shown.numbers = true;
        shown.known = 0;
    }
    if (most >= shown.known) {
        if (shown.numbers)
            show_vertices<CUTS>(l, shown, std::max(most + 1, std::min(l.count(), 80u)));
        if (most >= shown.known)
            return false;
    }
    if (CUTS)
        for (uint32_t left = shows; left; left &= left - 1) {
            const uint32_t j = (uint32_t)__builtin_ctz(left);
            const uint32_t a = shown.vertex[index[j].u[0] & 1023].outside, b = shown.vertex[index[j - 1].u[0] & 1023].outside,
                           c = shown.vertex[index[j - 2].u[0] & 1023].outside;
            if (a | b | c) {
                if (!(a & b & c))
                    return false;                   // to be cut
                shows &= ~(1u << j);
            }
        }
    const bool one_colour = !others(other);
    top = one_colour ? top_of(top, colour[0]) : top_of(top, colour, n);
    if (!numbers(MADE ? top_of(top, texture, most + 1) : top))
        return false;
    uint32_t tag[4];
    memcpy(tag, l.mem(TAG).u, 16);
    tag[0] = (uint32_t)(int32_t)(int16_t)(n + 0x8000);
    tag[1] = l.mem(l.at).u[1];
    // The corners that are made: those of a triangle that shows, and the last two, which are what the strip leaves behind. Where
    // none shows only the last three are sent, for three are a strip.
    const uint32_t all = ~0u >> (32 - n);
    uint32_t need = shows | shows >> 1 | shows >> 2 | 3u << (n - 2);
    if ((tag[1] >> 14 & 15) != 9)
        need = all;                                 // it goes on with one before
    const uint32_t from = shows || need == all ? 0 : n - 3;
    SentCorner *const sent = l.v.strip(l.v, tag, n - from, n - (uint32_t)__builtin_popcount(need));
    if (!sent)
        return false;
    // The vertices' colours with the one that all corners have. If it changes from strip to strip, only what each strip needs.
    bool lit = one_colour && shown.lit && !memcmp(shown.colour, colour[0].u, 16);
    if (one_colour && !lit) {
        if (!shown.lit || !memcmp(shown.wanted, colour[0].u, 16)) {
            light_vertices<CUTS>(l, shown, colour[0]);
            lit = true;
        }
        memcpy(shown.wanted, colour[0].u, 16);
    }
    for (uint32_t left = need; left; left &= left - 1) {
        const uint32_t j = (uint32_t)__builtin_ctz(left), word = index[j].u[0];
        const VuShown::Vertex &v = shown.vertex[word & 1023];
        const VuReg &map = texture[MADE ? word & 1023 : j];
        SentCorner &o = sent[j - from];
        const float q = v.q, s = map.f[0] * q, t = map.f[1] * q, k = map.f[2] * q;
        const uint32_t z = v.z, xy = v.xy, rgba = v.rgba;
        uint32_t last = v.fog, flags = word;
        if (CUTS)
            flags = last += (shows | first) >> j & 1 ? 0 : 0x8000;
        o.stq[0] = s, o.stq[1] = t, o.stq[2] = k;
        o.z = z;
        o.x = (uint16_t)xy, o.y = (uint16_t)(xy >> 16);
        o.none = 0, o.flags = (uint16_t)flags;
        o.rgba = rgba;
        o.fog = last;
    }
    if (!lit) {
        const Lit<CUTS> light_of(l);
        const Limits limits;
        alignas(16) float made[MOST][4];
        for (uint32_t left = need; left; left &= left - 1) {
            const uint32_t j = (uint32_t)__builtin_ctz(left);
            light_of.make(made[j], light[index[j].u[0] & 1023], colour[j]);
        }
        for (uint32_t left = need; left; left &= left - 1) {
            const uint32_t j = (uint32_t)__builtin_ctz(left);
            put_colour(&sent[j - from].rgba, ror_whole_within(_mm_load_ps(made[j]), limits.none, limits.full, 0));
        }
    }
    for (uint32_t left = all & ~need & ~0u << from; left; left &= left - 1)     // of no triangle that shows
        unseen(sent[(uint32_t)__builtin_ctz(left) - from]);
    for (uint32_t k = 0; k < n; k++)                // the next strip goes there
        fetch_to_write(sent + n + k);
    FloatMode::again();
    return true;
}

// All that a strip reads, and its packet: of the first quadword of a corner it writes w alone unless it cuts, of the
// second all but w. SENT at once, it writes none of it.
template <bool MADE>
void strip_reads(List &l, uint32_t n, uint32_t to, uint32_t places, uint32_t colours, uint32_t indices, bool cuts, bool sent = false)
{
    if (!l.v.track)
        return;
    const auto bit = [](uint32_t q) { return 1u << (q & 31); };
    static_assert((TO_CLIP + 4) / 32 == 31, "all of these are of the last 32");
    l.v.track->reads_some(31, bit(VERTICES) | bit(STRIP) | bit(PACKETS) | bit(TAG) | bit(COLOUR_FACTOR) | bit(LIGHT_ADDED) | bit(FOG) | (cuts ? bit(TO_CLIP + 4) | bit(TO_CLIP + 5) : 0));
    l.reads(l.at, 1);
    l.reads(colours, n);
    if (!MADE)
        l.reads(places, n);
    if (sent && !MADE)
        l.reads(indices, n);                        // the vertices are show_vertices()'s
    else
        reads_corners(l, indices, n, true, MADE);
    l.writes(PACKETS, 1);
    if (sent)
        return;
    l.writes(to, 1);
    for (uint32_t j = 0; j < n; j++) {
        l.writes(to + 1 + 4 * j, 1, cuts ? VuTrack::ALL : VuTrack::W);
        l.writes(to + 2 + 4 * j, 1, VuTrack::XYZ);
        l.writes(to + 3 + 4 * j, 2);
    }
}

inline void turn_packets(List &l, uint32_t to)
{
    VuReg &packets = l.mem(PACKETS);
    packets.u[2] = packets.u[3] & 0xFFFF;
    packets.u[3] = to;
}

template <bool MADE> bool strip_cut(List &l, uint32_t back)
{
    const uint32_t n = l.whole(STRIP, 3), top = l.v.top, to = l.whole(PACKETS, 2);
    if (!n)
        return false;
    const uint32_t places = l.whole(STRIP, 0) + top, colours = l.whole(STRIP, 1) + top, indices = l.whole(STRIP, 2) + top;
    if (strip_sent<MADE, true>(l, n, to, places, colours, indices)) {
        l.sent(SENT_CORNERS, &VuTrack::corners, n);
        l.sent(SENT_CORNERS_NEAR, &VuTrack::near_edge, n);
        strip_reads<MADE>(l, n, to, places, colours, indices, true, true);
        l.at++;
        turn_packets(l, to);
        return true;
    }
    strip_reads<MADE>(l, n, to, places, colours, indices, true);
    l.v.shown.written(to & 1023, 1 + 4 * n);
    const __m128 zero = _mm_setzero_ps(), full = all(255.0f), factor = get(l.mem(COLOUR_FACTOR)), added = get(l.mem(LIGHT_ADDED));
    VuReg tag = l.mem(TAG);
    tag.u[0] = (uint32_t)(int32_t)(int16_t)(n + 0x8000);
    tag.u[1] = l.mem(l.at++).u[1];
    l.mem(to) = tag;
    Cutter cutter(l);
    const auto corner = [&](uint32_t j) -> Cutter::Corner {
        const uint32_t i = l.whole(indices + j, 0) & 0x7FFF;
        const __m128 own = mul(get(l.mem(colours + j)), factor);
        return {get(l.mem(PLACED + i)), most(least(add(mul(added, own), mul(get(l.mem(LIGHT + i)), own)), full), zero),
                _mm_blendv_ps(all(2048.0f), get(l.mem(MADE ? TEXTURE + i : places + j)), xyz_mask())};
    };
    bool done = false;
#ifdef ROR_ONE_BY_ONE
    done = strip_cut_one_by_one<MADE>(l, cutter, corner, n, to, places, colours, indices, back);
#endif
    l.sent(SENT_CORNERS, &VuTrack::corners, n);
    l.sent(SENT_CORNERS_NEAR, &VuTrack::near_edge, n);
    if (!done)
        l.sent(SENT_CORNERS_SLOW, &VuTrack::slow, n);
    Cutter::Corner last[3] = {};                    // this corner and the two before
    unsigned out[3] = {0, 0, 0};
    for (uint32_t j = 0; j < n && !done; j++) {
        const uint32_t index = l.whole(indices + j, 0);
        last[0] = last[1];
        last[1] = last[2];
        out[0] = out[1];
        out[1] = out[2];
        last[2] = corner(j);
        out[2] = outside(last[2].place);
        const uint32_t at = to + 1 + 4 * j;
        bool draws = !(index & 0x8000);
        if (draws && j >= 2 && (out[0] | out[1] | out[2])) {
            draws = false;
            across<MADE, false>(l, cutter, out, n - j, at, index, back, [&](int before) { return last[2 - before]; });
        }
        const __m128 place = cutter.on_screen(last[2].place);
        const float q = divide(1.0f, Cutter::w(place));
        const __m128 done = whole(_mm_blendv_ps(all(cutter.fog_at(q) + (draws ? 0.0f : 2048.0f)), mul(place, all(q)), xyz_mask()), 16.0f);
        put(l.mem(at), done);
        put_xyz(l.mem(at + 1), mul(last[2].texture, all(q)));
        put(l.mem(at + 2), whole(last[2].colour, 1.0f));
        put(l.mem(at + 3), done);
    }
    turn_packets(l, to);
    l.v.xgkick(l.v, to);
    return true;
}

#ifdef ROR_ONE_BY_ONE
// The corners of strip() one by one: first the floats, left where the packet
// will be, then the whole numbers of all of them.
template <bool MADE> bool strip_one_by_one(List &l, uint32_t n, uint32_t to, uint32_t places, uint32_t colours, uint32_t indices)
{
    Plain p;
    if (!plain_strip<MADE>(l, p, n, to, places, colours, indices))
        return false;
    alignas(16) float by[4], added[4];
    _mm_store_ps(by, get(l.mem(COLOUR_FACTOR)));
    _mm_store_ps(added, mul(get(l.mem(LIGHT_ADDED)), get(l.mem(COLOUR_FACTOR))));
    const float fog = ps2_float(l.mem(FOG).f[2]), fog_by = ps2_float(l.mem(FOG).f[3]);
    const float by0 = by[0], by1 = by[1], by2 = by[2], by3 = by[3], a0 = added[0], a1 = added[1], a2 = added[2], a3 = added[3];
    // A division takes as long as the rest of a corner: each begins while the
    // corner before it is made.
    const auto by_w = [&](uint32_t j) { return one_by(p.placed[p.index[j].u[0] & 1023].f[3]); };
    float next = by_w(0);
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t i = p.index[j].u[0] & 1023;
        const VuReg *const at = p.placed + i, *const s = p.light + i, *const c = p.colour + j, *const t = p.texture + (MADE ? i : j);
        VuReg *const out = p.packet + 4 * j;
        const float q = next;
        if (j + 1 < n)
            next = by_w(j + 1);
        const float s0 = s->f[0], s1 = s->f[1], s2 = s->f[2], s3 = s->f[3], c0 = c->f[0], c1 = c->f[1], c2 = c->f[2], c3 = c->f[3];
        const float r = s0 * by0 + a0, g = s1 * by1 + a1, b = s2 * by2 + a2, a = s3 * by3 + a3;
        const float t0 = t->f[0], t1 = t->f[1], t2 = t->f[2], x = at->f[0], y = at->f[1], z = at->f[2];
        const float r1 = r * c0, g1 = g * c1, b1 = b * c2, a4 = a * c3;
        const float u = t0 * q, v = t1 * q, k = t2 * q, x1 = x * q, y1 = y * q, z1 = z * q, f = fog_by * q + fog;
        out[1].f[0] = u, out[1].f[1] = v, out[1].f[2] = k;
        out[2].f[0] = r1, out[2].f[1] = g1, out[2].f[2] = b1, out[2].f[3] = a4;
        out[3].f[0] = x1, out[3].f[1] = y1, out[3].f[2] = z1, out[3].f[3] = f;
    }
    const Limits limits;
    for (uint32_t j = 0; j < n; j++) {
        VuReg *const out = p.packet + 4 * j;
        const __m128i rgba = ror_whole_within(_mm_loadu_ps(out[2].f), limits.none, limits.full, 0),
                      place = ror_whole_within(_mm_loadu_ps(out[3].f), limits.low, limits.high, 4);
        _mm_storeu_si128((__m128i *)out[2].u, rgba);
        _mm_storeu_si128((__m128i *)out[3].u, place);
        out[0].u[3] = out[3].u[3];
        out[3].u[3] = p.index[j].u[0] & 0xFFFF;
    }
    return true;
}
#endif

// 3DC, 3DE: the strip as a packet for the GS, with the strip's texture places
// or with those the routines made.
template <bool MADE> bool strip(List &l, uint32_t back)
{
    if (l.mem(VERTICES).u[1] & 0x8000)
        return strip_cut<MADE>(l, back);
    const uint32_t n = l.whole(STRIP, 3), top = l.v.top, to = l.whole(PACKETS, 2);
    if (n < 3)
        return false;
    const uint32_t places = l.whole(STRIP, 0) + top, colours = l.whole(STRIP, 1) + top, indices = l.whole(STRIP, 2) + top;
    if (strip_sent<MADE, false>(l, n, to, places, colours, indices)) {
        l.sent(SENT_CORNERS, &VuTrack::corners, n);
        strip_reads<MADE>(l, n, to, places, colours, indices, false, true);
        l.at++;
        turn_packets(l, to);
        return true;
    }
    strip_reads<MADE>(l, n, to, places, colours, indices, false);
    l.v.shown.written(to & 1023, 1 + 4 * n);
    const __m128 zero = _mm_setzero_ps(), full = all(255.0f), factor = get(l.mem(COLOUR_FACTOR)),
                 added = mul(get(l.mem(LIGHT_ADDED)), factor);
    const float fog = ps2_float(l.mem(FOG).f[2]), fog_by = ps2_float(l.mem(FOG).f[3]);
    bool done = false;
#ifdef ROR_ONE_BY_ONE
    done = strip_one_by_one<MADE>(l, n, to, places, colours, indices);
#endif
    l.sent(SENT_CORNERS, &VuTrack::corners, n);
    if (!done)
        l.sent(SENT_CORNERS_SLOW, &VuTrack::slow, n);
    for (uint32_t j = 0; j < n && !done; j++) {
        VuReg *const out[4] = {&l.mem(to + 1 + 4 * j), &l.mem(to + 2 + 4 * j), &l.mem(to + 3 + 4 * j), &l.mem(to + 4 + 4 * j)};
        const uint32_t i = l.whole(indices + j, 0);
        const VuReg &placed = l.mem(PLACED + i);
        const float q = divide(1.0f, ps2_float(placed.f[3]));
        const __m128 light = add(mul(get(l.mem(LIGHT + i)), factor), added);
        const __m128 colour = least(most(mul(get(l.mem(colours + j)), light), zero), full);
        const float f = under(over(fog + fog_by * q, 0.0f), 255.0f);
        const __m128 texture = mul(get(l.mem(MADE ? TEXTURE + i : places + j)), all(q));
        alignas(16) VuReg place;
        put(place, whole(_mm_blendv_ps(all(f), mul(get(placed), all(q)), xyz_mask()), 16.0f));
        out[0]->u[3] = place.u[3];
        put_xyz(*out[1], texture);
        put(*out[2], whole(colour, 1.0f));
        place.u[3] = i;
        *out[3] = place;
    }
    VuReg tag = l.mem(TAG);
    tag.u[0] = (uint32_t)(int32_t)(int16_t)(n + 0x8000);
    tag.u[1] = l.mem(l.at++).u[1];
    l.mem(to) = tag;
    turn_packets(l, to);
    l.v.xgkick(l.v, to);
    return true;
}

bool send_ready(List &l)                // 011: a packet in the list, entry_y quadwords
{
    l.reads(l.at, l.entry_y);
    l.v.xgkick(l.v, l.at);
    l.at += l.entry_y;
    return true;
}

bool routine(List &l, uint32_t place, uint32_t back)
{
    switch (place) {
    case 0x00A:
        empty_packet(l);
        l.v.xgkick(l.v, PACKETS);
        return true;
    case 0x00E: l.at = l.entry_y; return true;      // the list goes on elsewhere
    case 0x011: return send_ready(l);
    case 0x015: return positions(l);
    case 0x039: return directional<false>(l);
    case 0x066: return directional<true>(l);
    case 0x0C8: return point(l);
    case 0x15E: return no_light(l);
    case 0x168: return turned_away(l);
    case 0x190: return copy(l);
    case 0x19A: return spot(l);
    case 0x321: return texture_from_position(l);
    case 0x389: return texture_by_matrix(l);
    case 0x3DC: return strip<false>(l, back);
    case 0x3DE: return strip<true>(l, back);
    }
    return false;
}

bool g_new_code, g_known;

// Whether the program in VU1 is i3d's, by the instructions of the routines above.
bool known(const Vu &v)
{
    if (g_new_code) {
        uint32_t sum = 2166136261u;
        for (uint32_t k = 0; k < 0x476 * 8; k++)
            sum = (sum ^ v.micro[k]) * 16777619u;
        g_new_code = false;
        g_known = sum == 0x9EE9EBC0;
        if (!g_known)
            log("VU1: a program that is not the game's (%08X)", sum);
    }
    return g_known;
}

// `pc` 1: all the routines of the list at TOP. 8: the first alone.
bool run_routines(Vu &v, uint32_t pc)
{
    const uint32_t back = pc == 1 ? 5 : 0;          // where the program's routines return to
    List l{v, v.top, 0};
    v.next_pc = 2;
    do {
        l.reads(l.at, 1);
        const uint32_t place = l.mem(l.at).u[0] & v.micro_mask;
        l.entry_y = l.whole(l.at, 1);
        l.at = (l.at + 1) & 0xFFFF;
        if (!place)
            return true;
        const uint32_t before = l.at;
        if (!routine(l, place, back)) {
            if (v.track) {
                v.track->lost = true;
                return false;
            }
            sent(SENT_INTERPRETED, 1);
            static bool told[2048];
            if (!told[place & 2047]) {
                told[place & 2047] = true;
                log("VU1: routine %03X is the interpreter's", place);
            }
            v.vi[2] = (uint16_t)l.entry_y;
            v.vi[12] = v.top;
            v.vi[13] = (uint16_t)before;
            v.vi[15] = (uint16_t)back;
            v.shown.stale = true;
            return v.run(place);
        }
        l.at &= 0xFFFF;
    } while (back && !(v.track && v.track->lost));
    return true;
}

// Only what a list copies, and the places of the packets.
bool replay(Vu &v, uint32_t pc)
{
    List l{v, v.top, 0};
    for (int n = 0; n < 64; n++) {
        const uint32_t place = l.mem(l.at).u[0] & v.micro_mask;
        l.entry_y = l.whole(l.at, 1);
        l.at = (l.at + 1) & 0xFFFF;
        switch (place) {
        case 0: return true;
        case 0x00E: l.at = l.entry_y; break;
        case 0x011: l.at += l.entry_y; break;
        case 0x00A: case 0x015: case 0x15E: case 0x168: case 0x321: break;
        case 0x039: case 0x066: l.at += 7; break;
        case 0x0C8: l.at += 2; break;
        case 0x19A: case 0x389: l.at += 4; break;
        case 0x190:
            if (((l.entry_y - l.mem(l.at - 1).u[2] - 1) & 0xFFFF) >= 1024)
                return false;
            copy(l);
            break;
        case 0x3DC: case 0x3DE: {
            VuReg &packets = l.mem(PACKETS);
            std::swap(packets.u[2], packets.u[3]);
            packets.u[2] &= 0xFFFF;
            packets.u[3] &= 0xFFFF;
            l.at++;
            break;
        }
        default: return false;
        }
        l.at &= 0xFFFF;
        if (pc == 8)
            return true;
    }
    return false;
}
bool run_list(Vu &v, uint32_t pc)
{
    if (v.track) {                                  // before its turn: by these routines or not at all
        v.track->lost |= pc != 1 && pc != 8;
        return !v.track->lost && run_routines(v, pc);
    }
    if ((pc != 1 && pc != 8) || !known(v))
        return v.shown.stale = true, v.run(pc);
    return run_routines(v, pc);
}

}  // namespace

void vu1_new_code() { g_new_code = true; }
bool vu1_known(const Vu &v) { return known(v); }
void vu1_trust()                            // for tests, which have not the program
{
    g_new_code = false;
    g_known = true;
}
bool vu1_replay(Vu &v, uint32_t pc) { return (pc == 1 || pc == 8) && replay(v, pc); }
#ifdef ROR_VU_CHECK
bool vu1_routines(Vu &v, uint32_t pc) { return v.shown.stale = true, run_routines(v, pc); }       // tests/arith_vu1.cpp
#endif

#if !defined(ROR_VU_CHECK) && !defined(ROR_VU1_CHECK)
bool vu1_run(Vu &v, uint32_t pc) { return run_list(v, pc); }
#else
// Both the C++ and the program itself, and compared: each packet when it is sent, and at the end all of
// the memory and next_pc.
//
// At a kick the rest of the memory may differ, in one way: strip_cut_one_by_one() has all of a strip's
// corners half made while it sends the triangles it cuts; the program makes one corner after another. The
// GS gets nothing of that yet, for xgkick copies the packet it is given and no more, and the strip goes out
// when it is done. So a word that differs at a kick has to be in a packet that is sent later in the same
// program (and compared then). Anywhere else it counts as different.
struct Kick {
    uint32_t at, size;              // in quadwords
    std::vector<uint32_t> mem;
    std::vector<uint32_t> odd;      // the words outside the packet that differ
};
static std::vector<Kick> g_kicks;
static std::vector<Kick> *g_first;  // the C++'s, while the program runs
static bool g_wrong;

static uint32_t packet_size(const uint32_t *mem, uint32_t at)       // up to the tag that says it is the last
{
    uint32_t n = 0;
    for (bool last = false; !last && n < 1024;) {
        const uint32_t *const tag = mem + 4 * ((at + n) & 1023);
        const uint32_t loops = tag[0] & 0x7FFF, form = tag[1] >> 26 & 3, regs = tag[1] >> 28 ? tag[1] >> 28 : 16;
        last = tag[0] & 0x8000;
        n += 1 + (form == 0 ? loops * regs : form == 1 ? (loops * regs + 1) / 2 : loops);
    }
    return std::min(n, 1024u);
}
static void kicked(Vu &v, uint32_t quadword)
{
    const uint32_t *const mem = (const uint32_t *)v.mem;
    Kick k = {quadword & 1023, packet_size(mem, quadword), {mem, mem + 4096}, {}};
    if (g_first) {
        if (g_kicks.size() >= g_first->size()) {
            g_wrong = true;
            return;
        }
        const Kick &other = (*g_first)[g_kicks.size()];
        g_wrong |= other.at != k.at || other.size != k.size;
        for (uint32_t w = 0; w < 4096; w++)
            if (other.mem[w] != k.mem[w]) {
                if (((w / 4 - k.at) & 1023) < k.size)
                    g_wrong = true;
                else
                    k.odd.push_back(w);
            }
    }
    g_kicks.push_back(std::move(k));
}
// Every word that differed at a kick was sent later. `begun`: how many kicks had one.
static bool all_sent_later(unsigned long &begun)
{
    bool all = true;
    for (size_t n = 0; n < g_kicks.size(); n++) {
        begun += !g_kicks[n].odd.empty();
        for (const uint32_t w : g_kicks[n].odd)
            all &= std::any_of(g_kicks.begin() + (long)n + 1, g_kicks.end(), [&](const Kick &k) { return ((w / 4 - k.at) & 1023) < k.size; });
    }
    return all;
}
bool vu1_run(Vu &v, uint32_t pc)
{
    alignas(16) static uint8_t mem[0x4000], before[0x4000];
    static Vu mine;
    static int told;
    static unsigned long programs, different, begun;
    static std::vector<Kick> first;
    static decltype(v.xgkick) then;
    mine = v;
    mine.mem = mem;
    mine.shown.stale = true;
    mine.xgkick = kicked;
    memcpy(mem, v.mem, sizeof mem);
    memcpy(before, v.mem, sizeof before);
    g_first = nullptr;
    g_kicks.clear();
    run_list(mine, pc);
    first.swap(g_kicks);
    g_kicks.clear();
    g_first = &first;
    g_wrong = false;
    then = v.xgkick;
    v.xgkick = [](Vu &u, uint32_t q) { kicked(u, q); then(u, q); };
    const bool ok = v.run(pc);
    v.xgkick = then;
    programs++;
    const bool later = all_sent_later(begun);
    if (memcmp(mem, v.mem, sizeof mem) || g_wrong || !later || first.size() != g_kicks.size() || mine.next_pc != v.next_pc) {
        different++;
        if (told++ < 12) {
            uint32_t at = 0;
            while (at < 0x1000 && ((uint32_t *)mem)[at] == ((uint32_t *)v.mem)[at])
                at++;
            const uint32_t *list = (uint32_t *)before + 4 * v.top;
            log("VU1 check: %03X, list %X %X %X..., %u and %u sent%s%s, first difference at the end at %u.%u: %08X, should be %08X", pc, list[0], list[1], list[2],
                (unsigned)first.size(), (unsigned)g_kicks.size(), g_wrong ? ", not the same" : "", later ? "" : ", at a kick what is never sent differs",
                at / 4, at % 4, at < 0x1000 ? ((uint32_t *)mem)[at] : 0, at < 0x1000 ? ((uint32_t *)v.mem)[at] : 0);
        }
    }
    if (programs % 100000 == 0)
        log("VU1 check: %lu programs, %lu different; %lu kicks while a strip sent later was half made", programs, different, begun);
    return ok;
}
#endif

}  // namespace ror
