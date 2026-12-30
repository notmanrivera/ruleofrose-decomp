// Which of its programs a PS Vita's chip takes for a draw (gxm/shaders.h), and why not a shorter one.
// gsgxm.cpp goes by this; in OpenGL it is only counted, so that a PC can say what a Vita would do.
#ifndef ROR_GSGL_CHIP_H
#define ROR_GSGL_CHIP_H

#include "gsgl.h"
#include "gsgl_alpha.h"
#include "gxm/steps.h"

#include <math.h>
#include <string.h>

#include <algorithm>

namespace ror {

struct ChipAxis { float period, turns, lo, hi, add; bool chip, repeats, odd; };

// How one coordinate wraps, as the shader works it out. `chip`: its own filter can do it; `odd`: only nearly.
inline ChipAxis chip_axis(int mode, int size, int lo, int hi, bool whole)
{
    switch (mode) {
    case 0:
        return {(float)size, 1.0f / (float)size, 0, (float)(size - 1), 0, whole, true, false};
    case 1:
        return {0, 0, 0, (float)(size - 1), 0, true, false, false};
    case 2:
        return {0, 0, (float)std::min(lo, size - 1), (float)std::min(hi, size - 1), 0, true, false, false};
    }
    return {(float)(lo + 1), 1.0f / (float)(lo + 1), 0, (float)lo, (float)hi, false, false, (lo & (lo + 1)) || (lo & hi)};
}

// Why not the shortest: bits, and their names in start.cpp.
enum { CHIP_READS = 1, CHIP_FBA = 2, CHIP_FUNCTION = 4, CHIP_TEST = 8, CHIP_COLOURS = 16, CHIP_NEAREST = 32, CHIP_TWO_FILTERS = 64, CHIP_WRAPS = 128,
       CHIP_CLEAR = 256, CHIP_WHYS = 9 };

// Is a texture laid so that s (or t: axis 1) is a whole part of a texel at every pixel (`parts` of them, 16 as a
// rule, and `beside` more), as where a picture goes over another pixel by pixel? What a chip or a card makes of a whole number may be a little
// less, and then the texel is the one before. Half a step more settles it, and changes nothing that is
// right. Elsewhere a whole number is a rare thing and gets a little.
template <class V> inline bool chip_on_steps(const V &v, int axis, float size, float parts = 16, float beside = 0)
{
    const auto whole = [&](float a) { return fabsf(a * parts - floorf(a * parts + 0.5f)) < parts / 4096; };
    for (size_t k = 0; k + 2 < v.size(); k += 3) {
        const GlVertex &a = v[k], &b = v[k + 1], &c = v[k + 2];
        if (a.q != b.q || a.q != c.q || !(a.q > 0))
            return false;
        const float x1 = b.x - a.x, y1 = b.y - a.y, x2 = c.x - a.x, y2 = c.y - a.y, all = x1 * y2 - x2 * y1;
        if (all == 0)
            continue;
        const float each = size / a.q, from = (axis ? a.t : a.s) * each, d1 = (axis ? b.t : b.s) * each - from, d2 = (axis ? c.t : c.s) * each - from;
        const float across = (d1 * y2 - d2 * y1) / all, down = (d2 * x1 - d1 * x2) / all;
        if (!whole(across) || !whole(down) || !whole(from - across * a.x - down * a.y - beside))
            return false;
    }
    return true;
}

// Do all pixels keep to the texels from `lo` to `hi` along one axis, with those next to them that a filter
// takes? Then nothing has to hold them there. `size`: of the texture, for s and t are parts of it.
template <class V> inline bool chip_keeps_in(const V &all, int axis, float size, float lo, float hi, bool linear)
{
    const float in = linear ? 0.5f : 0.0f;
    for (const GlVertex &c : gl_each(all)) {
        const float at = (axis ? c.t : c.s) * size;
        if (!(c.q > 0) || at < (lo + in) * c.q || at > (hi + 1 - in) * c.q)
            return false;
    }
    return true;
}

struct ChipLook {
    ChipAxis u = {}, v = {};
    int out = 0, tex = 0;           // the programs' own numbers: see gs_f.cg
    bool linear = false, both = false, clear = false;
    bool region = false;            // it keeps to a part of the texture, which the chip does not by itself
    bool fast = false, lean = false;
    bool flat = false;              // lean, of one colour: all is worked out before
    bool lifts = false;             // gl_chip_lifts, and both are lean
    bool given = false;             // lean, and what it is mixed by is known before: so no part of the program
    unsigned why = 0;
};
// `wide` and `high`: the texture's own size, a target's too. `repeats`: the chip can by itself. `exact`: --improve card=2. `over`: GlLess's.
template <class V> inline ChipLook chip_look(const GlState &s, const V &all, const GlBounds &b, float wide, float high, bool repeats, bool exact, bool over)
{
    ChipLook l;
    if (s.texture >= 0) {
        const int tw = 1 << s.tw, th = 1 << s.th;
        l.u = chip_axis(s.wms, tw, s.minu, s.maxu, wide == (float)tw && repeats);
        l.v = chip_axis(s.wmt, th, s.minv, s.maxv, high == (float)th && repeats);
        l.linear = s.mag_linear;
        if (s.mag_linear != s.min_linear) {
            if (!s.lcm)
                l.both = true;
            else if (s.k > 0)
                l.linear = s.min_linear;
        }
        l.clear = s.alpha24 >= 0 && s.aem && (s.write_a || s.pabe || s.atst > 1 || (s.abe && s.c == 0));
        // Each pixel in the middle of a texel: a filter would mix nothing in.
        if (!exact && l.linear && !l.both && !l.clear && chip_on_steps(all, 0, s.fst ? 1.0f : (float)tw, 1, 0.5f)
            && chip_on_steps(all, 1, s.fst ? 1.0f : (float)th, 1, 0.5f))
            l.linear = false;
        for (int axis = 0; axis < 2 && !exact; axis++) {
            ChipAxis &a = axis ? l.v : l.u;
            const int size = axis ? th : tw;
            const float own = axis ? high : wide;
            const auto keeps_in = [&](float lo, float hi) { return chip_keeps_in(all, axis, s.fst ? 1.0f : (float)size, lo, hi, l.linear || l.both); };
            if (a.repeats && !a.chip && keeps_in(0, std::min((float)size, own) - 1))
                a = {0, 0, 0, own - 1, 0, true, false, false};
            else if (a.chip && !a.repeats && (a.lo > 0 || a.hi < own - 1) && keeps_in(a.lo, a.hi))
                a.lo = 0, a.hi = own - 1;
        }
        l.region = (!l.u.repeats && (l.u.lo > 0 || l.u.hi < wide - 1)) || (!l.v.repeats && (l.v.lo > 0 || l.v.hi < high - 1));
        l.tex = l.both || l.clear ? 4 : !exact && l.u.chip && l.v.chip ? 1 : !l.linear ? 2 : 3;
        if (s.times)
            l.tex = 1;
    }
    // 0: blended by one factor; 1: the picture's factor is in alpha; 2: the program reads the picture.
    const bool mild = b.light[0] <= 128 && b.light[1] <= 128 && b.light[2] <= 128;
    l.lifts = !exact && l.tex == 1 && !s.tfx && !s.fba && mild && gl_chip_lifts(s, all.size());
    const bool reads = gl_chip_reads(s) && !l.lifts;
    l.out = reads ? 2 : s.abe && !l.lifts && (s.a == 1) != (s.b == 1) ? 1 : 0;
    l.fast = l.tex == 1 && l.out < 2 && !s.fba;
    // The shortest: a test that is only "not less than" or "less than", and nothing out of the ordinary.
    // Without a texture only one colour that covers all, for the GS rounds those between corners down.
    l.why = (reads ? CHIP_READS : 0) | (s.fba ? CHIP_FBA : 0) | (s.atst == 0 || s.atst == 4 || s.atst == 7 ? CHIP_TEST : 0);
    if (!l.tex)
        l.why |= s.fge || !b.one_colour() ? CHIP_COLOURS : 0;
    else
        l.why |= (s.tfx ? CHIP_FUNCTION : 0) | (l.tex == 2 ? CHIP_NEAREST : 0)
            | (l.tex == 4 && l.both ? CHIP_TWO_FILTERS : 0) | (l.tex == 4 && !l.both ? CHIP_CLEAR : 0) | (l.tex == 3 ? CHIP_WRAPS : 0);
    l.lean = !l.why;
    l.flat = l.lean && !l.tex && s.atst == 1;
    // The factor is a number: then it can be in the corners' colours, but for a colour that comes to more than one, which is held
    // there before it is mixed. Or it is our alpha: then the chip multiplies by it as it does for the picture's.
    const bool number = s.abe && s.c == 2 && s.atst == 1 && (!s.fge || (l.out == 0 && s.fix <= 128)), alpha = s.abe && s.c == 0 && s.a == 0 && s.b == 1 && s.d == 1 && !over;
    l.given = l.flat || (l.lean && l.tex && !exact && (alpha || (number && mild)));
    return l;
}
// The number of a lean program's test (KILL): for the half that passes, or the other.
inline int chip_kill(int atst, bool fails) { return atst == 1 ? 0 : (atst >= 5) != fails ? 1 : 2; }
// And of its texture (TEX). `ahead`: chip_ahead.
inline int chip_reads(const ChipLook &l, bool ahead) { return !l.tex ? 0 : (l.region ? 3 : 1) + ahead; }

// Has each triangle one q? Then s and t can be divided before the chip has them.
template <class V> inline bool chip_ahead(const V &v)
{
    for (size_t k = 0; k + 2 < v.size(); k += 3)
        if (!(v[k].q == v[k + 1].q && v[k].q == v[k + 2].q && v[k].q > 0))
            return false;
    return true;
}

// Where one pass is counted in the table of programs, and `steps`, the instructions of its program. `out`, `test` and `reads`: the
// indices of the program's table.
inline int chip_find(GlCounts &c, const ChipLook &l, int out, bool fog, int test, int reads, bool alone, unsigned &steps)
{
    const unsigned family = l.lean ? 0 : l.fast ? 1 : 2, last = l.lean ? (unsigned)reads : (unsigned)l.tex;
    steps = l.lean ? kLeanSteps[out][fog][test][last] : l.fast ? kFastSteps[out][fog][test != 0] : kPixelSteps[out][fog][test != 0][last];
    const unsigned look = 1 | family << 1 | (unsigned)out << 3 | (unsigned)fog << 5 | (unsigned)(test != 0) << 6 | last << 7 | (unsigned)alone << 10 | l.why << 11;
    int k = 0;
    while (k < GlCounts::PROGRAMS - 1 && c.programs[k].look && c.programs[k].look != look)
        k++;
    if (k < GlCounts::PROGRAMS - 1)
        c.programs[k].look = look;
    return k;
}
// One pass of `area` tens of pixels there.
inline void chip_add(GlCounts &c, int k, unsigned steps, unsigned area)
{
    c.programs[k].passes++;
    c.programs[k].pixels += area;
    c.programs[k].work += area * steps / 100;
    c.work += area * steps / 100;
}
inline void chip_count(GlCounts &c, const ChipLook &l, int out, bool fog, int test, int reads, bool alone, unsigned area)
{
    unsigned steps;
    const int k = chip_find(c, l, out, fog, test, reads, alone, steps);
    chip_add(c, k, steps, area);
}

// What makes the second blending of chip_look's `lifts`.
inline ChipLook chip_flat()
{
    ChipLook l;
    l.lean = l.flat = l.given = true;
    return l;
}

}  // namespace ror

#endif
