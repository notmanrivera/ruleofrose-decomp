// The routines of i3d's VU1 program that the game asks for, in C++: what they
// compute is in notes/VU1.md. They read and write VU1's memory as the program
// does and give the same bits, so a list of routines can begin here and go on
// in the interpreter (vu.cpp) at the first routine that is not here. A build
// with -DROR_VU_CHECK=ON runs both and compares.
#include "runtime.h"
#include "simd.h"
#include "vu.h"

#include <math.h>
#include <string.h>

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

// ---- the routines; false: not with these numbers, let the program do it

bool copy(List &l)                      // 190: values to VU1's memory, up to entry_y
{
    uint32_t to = l.mem(l.at - 1).u[2] & 0xFFFF;
    do
        l.mem(to) = l.mem(l.at++);
    while ((to = (to + 1) & 0xFFFF) != l.entry_y);
    return true;
}

bool positions(List &l)                 // 015
{
    const uint32_t n = l.count(), i0 = l.first();
    if (!n)
        return false;
    const Columns view(&l.mem(l.mem(VERTICES).u[1] & 0x8000 ? TO_CLIP : TO_SCREEN));
    const VuReg *const world = &l.mem(TO_WORLD);
    Columns m(world, 0);
    for (int k = 0; k < 3; k++)
        m.c[k] = view.direction(get(world[k]));
    m.c[3] = view.place(get(world[3]));
    for (uint32_t i = 0; i < n; i++) {
        const __m128 p = get(l.mem(POSITION + i0 + i));
        put(l.mem(LIGHT + i0 + i), _mm_setzero_ps());
        put(l.mem(PLACED + i0 + i), m.place(p));
    }
    return true;
}

bool no_light(List &l)                  // 15E: one more than there are
{
    for (uint32_t i = 0; i <= l.count(); i++)
        put(l.mem(LIGHT + l.first() + i), _mm_setzero_ps());
    return true;
}

inline void add_light(VuReg &to, __m128 light) { put(to, add(get(to), light)); }

template <bool SHINES> bool directional(List &l)        // 039, 066: four at once
{
    const uint32_t n = l.count(), i0 = l.first();
    if (!n)
        return false;
    const Columns lights(&l.mem(l.at), 3), colours(&l.mem(l.at + 3));
    Columns m(nullptr, 0);
    for (int k = 0; k < 3; k++)
        m.c[k] = lights.direction(get(l.mem(NORMAL_TO_WORLD + k)));
    const VuReg &p = l.mem(SHINE);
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

bool point(List &l)                     // 0C8
{
    const uint32_t n = l.count(), i0 = l.first();
    if (!n)
        return false;
    const __m128 from = Columns(&l.mem(TO_MODEL)).place1(get(l.mem(l.at))), colour = get(l.mem(l.at + 1));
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
    if (!n)
        return false;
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
    const Columns texture(&l.mem(l.entry_y));
    Columns m(nullptr, 0);
    for (int k = 0; k < 4; k++)
        m.c[k] = texture.place(get(l.mem(TO_WORLD + k)));
    for (uint32_t i = 0; i < n; i++)
        put_xyz(l.mem(TEXTURE + i0 + i), m.place1(get(l.mem(POSITION + i0 + i))));
    return true;
}

bool texture_by_matrix(List &l)         // 389: the strip's own places
{
    const uint32_t n = l.whole(STRIP, 3), places = l.whole(STRIP, 0) + l.v.top;
    if (!n)
        return false;
    const Columns m(&l.mem(l.at));
    l.at += 4;
    for (uint32_t i = 0; i < n; i++)
        put(l.mem(places + i), m.place1(get(l.mem(places + i))));
    return true;
}

// 168: marks the triangles of the strip that show their back (or their front,
// by the sign of the entry's second number).
bool turned_away(List &l)
{
    const uint32_t n = l.whole(STRIP, 3), strip = l.whole(STRIP, 2) + l.v.top;
    if (!n)
        return false;
    const float side = ps2_float(l.mem(l.at - 1).f[1]);
    const auto corner = [&](uint32_t j) {           // x, y and w
        const __m128 p = get(l.mem(PLACED + l.whole(strip + j, 0)));
        return _mm_shuffle_ps(p, p, _MM_SHUFFLE(3, 3, 1, 0));
    };
    const auto turn = [](__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 0, 2, 1)); };
    const auto turn2 = [](__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 1, 0, 2)); };
    __m128 a = corner(0), b = corner(1);
    uint32_t away[2] = {0, 0};                      // the triangles that end at this vertex and the next
    for (uint32_t j = 0; j < n; j++) {
        VuReg &index = l.mem(strip + j);
        const __m128 c = corner(j + 2);
        const uint32_t mark = (0x7FFF + away[0] + (index.u[1] & 0xFFFF)) & 0x8000;
        away[0] = away[1];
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

// A strip with corners outside the view: TO_CLIP has made the positions, and
// the two rows after it lead from there to the screen.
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
    // The part of a triangle (its corners at `in`, the first again at the
    // end) inside each plane in turn, sent as a fan.
    void cut()
    {
        static const struct { int axis; float side; unsigned bit; } planes[6] = {
            {2, -1.0f, 32}, {2, 1.0f, 16}, {0, -1.0f, 2}, {0, 1.0f, 1}, {1, -1.0f, 8}, {1, 1.0f, 4}};
        uint32_t in = CORNERS, out = OTHER, n = 3;
        const __m128 zero = _mm_setzero_ps();
        for (const auto &plane : planes) {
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
        l.mem(PACKET).u[0] = (n + 0x8000) & 0xFFFF;
        l.v.xgkick(l.v, PACKETS);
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

template <bool MADE> bool strip_cut(List &l, uint32_t back)
{
    const uint32_t n = l.whole(STRIP, 3), top = l.v.top, to = l.whole(PACKETS, 2);
    if (!n)
        return false;
    const uint32_t places = l.whole(STRIP, 0) + top, colours = l.whole(STRIP, 1) + top, indices = l.whole(STRIP, 2) + top;
    const __m128 zero = _mm_setzero_ps(), full = all(255.0f), factor = get(l.mem(COLOUR_FACTOR)), added = get(l.mem(LIGHT_ADDED));
    VuReg tag = l.mem(TAG);
    tag.u[0] = (uint32_t)(int32_t)(int16_t)(n + 0x8000);
    tag.u[1] = l.mem(l.at++).u[1];
    l.mem(to) = tag;
    Cutter cutter(l);
    Cutter::Corner last[3] = {};                    // this corner and the two before
    unsigned out[3] = {0, 0, 0};
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t index = l.whole(indices + j, 0), i = index & 0x7FFF;
        const __m128 own = mul(get(l.mem(colours + j)), factor);
        last[0] = last[1];
        last[1] = last[2];
        out[0] = out[1];
        out[1] = out[2];
        last[2].place = get(l.mem(PLACED + i));
        last[2].colour = most(least(add(mul(added, own), mul(get(l.mem(LIGHT + i)), own)), full), zero);
        last[2].texture = _mm_blendv_ps(all(2048.0f), get(l.mem(MADE ? TEXTURE + i : places + j)), xyz_mask());
        out[2] = outside(last[2].place);
        const uint32_t at = to + 1 + 4 * j;
        bool draws = !(index & 0x8000);
        if (draws && j >= 2 && (out[0] | out[1] | out[2])) {
            draws = false;
            const unsigned beyond = out[0] & out[1] & out[2];
            if (beyond == 1)                        // the last test's branch stores this on its way out
                l.mem(Cutter::KEPT + 2).u[0] = n - j;
            if (!beyond) {
                // The program keeps its registers here.
                const uint32_t kept[10] = {n - j, at, index, (uint32_t)(out[0] != 0) + (out[1] != 0) + (out[2] != 0), out[1] != 0,
                                           out[2] != 0, 0x7FFF, MADE ? 0x4E4u : 0x49Fu, l.at & 0xFFFF, back};
                for (int k = 0; k < 4; k++) {
                    l.mem(Cutter::KEPT + 2).u[k] = kept[k];
                    l.mem(Cutter::KEPT + 1).u[k] = kept[4 + k];
                }
                l.mem(Cutter::KEPT).u[0] = kept[8];
                l.mem(Cutter::KEPT).u[1] = kept[9];
                const bool flat = l.mem(TAG).u[1] & 1;
                uint32_t in = Cutter::CORNERS;
                for (const int k : {0, 1, 2, 0}) {
                    Cutter::Corner c = last[k];
                    if (flat)
                        c.colour = last[2].colour;
                    cutter.keep(in, c);
                }
                cutter.cut();
            }
        }
        const __m128 place = cutter.on_screen(last[2].place);
        const float q = divide(1.0f, Cutter::w(place));
        const __m128 done = whole(_mm_blendv_ps(all(cutter.fog_at(q) + (draws ? 0.0f : 2048.0f)), mul(place, all(q)), xyz_mask()), 16.0f);
        put(l.mem(at), done);
        put_xyz(l.mem(at + 1), mul(last[2].texture, all(q)));
        put(l.mem(at + 2), whole(last[2].colour, 1.0f));
        put(l.mem(at + 3), done);
    }
    VuReg &packets = l.mem(PACKETS);
    packets.u[2] = packets.u[3] & 0xFFFF;
    packets.u[3] = to;
    l.v.xgkick(l.v, to);
    return true;
}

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
    const __m128 zero = _mm_setzero_ps(), full = all(255.0f), factor = get(l.mem(COLOUR_FACTOR)),
                 added = mul(get(l.mem(LIGHT_ADDED)), factor);
    const float fog = ps2_float(l.mem(FOG).f[2]), fog_by = ps2_float(l.mem(FOG).f[3]);
    for (uint32_t j = 0; j < n; j++) {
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
    VuReg &packets = l.mem(PACKETS);
    packets.u[2] = packets.u[3] & 0xFFFF;
    packets.u[3] = to;
    l.v.xgkick(l.v, to);
    return true;
}

bool send_ready(List &l)                // 011: a packet in the list, entry_y quadwords
{
    l.v.xgkick(l.v, l.at);
    l.at += l.entry_y;
    return true;
}

bool routine(List &l, uint32_t place, uint32_t back)
{
    switch (place) {
    case 0x00A: l.v.xgkick(l.v, PACKETS); return true;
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
bool run_list(Vu &v, uint32_t pc)
{
    if ((pc != 1 && pc != 8) || !known(v))
        return v.run(pc);
    const uint32_t back = pc == 1 ? 5 : 0;          // where the program's routines return to
    List l{v, v.top, 0};
    v.next_pc = 2;
    do {
        const uint32_t place = l.mem(l.at).u[0] & v.micro_mask;
        l.entry_y = l.whole(l.at, 1);
        l.at = (l.at + 1) & 0xFFFF;
        if (!place)
            return true;
        const uint32_t before = l.at;
        if (!routine(l, place, back)) {
            v.vi[2] = (uint16_t)l.entry_y;
            v.vi[12] = v.top;
            v.vi[13] = (uint16_t)before;
            v.vi[15] = (uint16_t)back;
            return v.run(place);
        }
        l.at &= 0xFFFF;
    } while (back);
    return true;
}

}  // namespace

void vu1_new_code() { g_new_code = true; }

#if !defined(ROR_VU_CHECK) && !defined(ROR_VU1_CHECK)
bool vu1_run(Vu &v, uint32_t pc) { return run_list(v, pc); }
#else
// Both, and what each leaves in memory and sends.
static std::vector<uint32_t> g_sent;
static void sent(Vu &v, uint32_t quadword)
{
    uint32_t sum = 2166136261u;
    for (uint32_t k = 0; k < 4 * (v.mem_mask + 1); k++)
        sum = (sum ^ ((uint32_t *)v.mem)[k]) * 16777619u;
    g_sent.push_back(quadword & v.mem_mask);
    g_sent.push_back(sum);
}
bool vu1_run(Vu &v, uint32_t pc)
{
    alignas(16) static uint8_t mem[0x4000];
    static Vu mine;
    static int told;
    static unsigned long programs, different;
    mine = v;
    mine.mem = mem;
    mine.xgkick = sent;
    memcpy(mem, v.mem, sizeof mem);
    g_sent.clear();
    run_list(mine, pc);
    static std::vector<uint32_t> first;
    first = g_sent;
    g_sent.clear();
    const auto real = v.xgkick;
    static decltype(v.xgkick) then;
    then = real;
    v.xgkick = [](Vu &u, uint32_t q) { sent(u, q); then(u, q); };
    alignas(16) static uint8_t before[0x4000];
    memcpy(before, v.mem, sizeof before);
    const bool ok = v.run(pc);
    v.xgkick = real;
    programs++;
    if (memcmp(mem, v.mem, sizeof mem) || first != g_sent || mine.next_pc != v.next_pc) {
        different++;
        if (told++ < 12) {
            uint32_t at = 0;
            while (at < 0x1000 && ((uint32_t *)mem)[at] == ((uint32_t *)v.mem)[at])
                at++;
            const uint32_t *list = (uint32_t *)before + 4 * v.top;
            log("VU1 check: %03X, list %X %X %X..., %u and %u sent, first difference at %u.%u: %08X, should be %08X", pc, list[0], list[1], list[2],
                (unsigned)first.size() / 2, (unsigned)g_sent.size() / 2, at / 4, at % 4, at < 0x1000 ? ((uint32_t *)mem)[at] : 0,
                at < 0x1000 ? ((uint32_t *)v.mem)[at] : 0);
        }
    }
    if (programs % 100000 == 0)
        log("VU1 check: %lu programs, %lu different", programs, different);
    return ok;
}
#endif

}  // namespace ror
