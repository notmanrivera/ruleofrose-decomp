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
enum { CHIP_READS = 1, CHIP_FBA = 2, CHIP_FUNCTION = 4, CHIP_NO_ALPHA = 8, CHIP_REGION = 16, CHIP_TEST = 32, CHIP_FAILS = 64, CHIP_COLOURS = 128,
       CHIP_NEAREST = 256, CHIP_TWO_FILTERS = 512, CHIP_WRAPS = 1024, CHIP_CLEAR = 2048, CHIP_WHYS = 12 };
struct ChipLook {
    ChipAxis u = {}, v = {};
    int out = 0, tex = 0;           // the programs' own numbers: see gs_f.cg
    bool linear = false, both = false, clear = false;
    bool region = false;            // it keeps to a part of the texture, which the chip does not by itself
    bool fast = false, lean = false;
    unsigned why = 0;
};
// `wide` and `high`: the texture's own size, a target's too (`target`). `exact`: --improve card=2.
inline ChipLook chip_look(const GlState &s, const GlVertices &all, float wide, float high, bool target, bool exact)
{
    ChipLook l;
    if (s.texture >= 0) {
        const int tw = 1 << s.tw, th = 1 << s.th;
        l.u = chip_axis(s.wms, tw, s.minu, s.maxu, wide == (float)tw && !target);
        l.v = chip_axis(s.wmt, th, s.minv, s.maxv, high == (float)th && !target);
        l.linear = s.mag_linear;
        if (s.mag_linear != s.min_linear) {
            if (!s.lcm)
                l.both = true;
            else if (s.k > 0)
                l.linear = s.min_linear;
        }
        l.clear = s.alpha24 >= 0 && s.aem;
        l.region = (!l.u.repeats && (l.u.lo > 0 || l.u.hi < wide - 1)) || (!l.v.repeats && (l.v.lo > 0 || l.v.hi < high - 1));
        l.tex = l.both || l.clear ? 4 : !l.linear ? 2 : !exact && l.u.chip && l.v.chip ? 1 : 3;
        if (s.times)
            l.tex = 1;
    }
    // 0: blended by one factor; 1: the picture's factor is in alpha; 2: the program reads the picture.
    const bool reads = gl_chip_reads(s);
    l.out = reads ? 2 : s.abe && (s.a == 1) != (s.b == 1) ? 1 : 0;
    l.fast = l.tex == 1 && l.out < 2 && !s.fba;
    // The shortest: a test that is only "not less than", and nothing out of the ordinary.
    // Without a texture only one colour that covers all, for the GS rounds those between corners down.
    const auto one_colour = [&] {
        return std::all_of(all.begin(), all.end(), [&](const GlVertex &c) { return !memcmp(c.c, all[0].c, sizeof c.c); });
    };
    l.why = (reads ? CHIP_READS : 0) | (s.fba ? CHIP_FBA : 0) | (s.atst != 1 && s.atst != 5 && s.atst != 6 ? CHIP_TEST : 0) | (s.atst != 1 && s.afail ? CHIP_FAILS : 0);
    if (!l.tex)
        l.why |= s.abe || s.fge || !one_colour() ? CHIP_COLOURS : 0;
    else
        l.why |= (s.tfx ? CHIP_FUNCTION : 0) | (!s.tcc || s.alpha24 >= 0 ? CHIP_NO_ALPHA : 0) | (l.region ? CHIP_REGION : 0) | (l.tex == 2 ? CHIP_NEAREST : 0)
            | (l.tex == 4 && l.both ? CHIP_TWO_FILTERS : 0) | (l.tex == 4 && !l.both ? CHIP_CLEAR : 0) | (l.tex == 3 ? CHIP_WRAPS : 0);
    l.lean = !l.why;
    return l;
}

// Is a texture laid so that s (or t: axis 1) is a whole 16th of a texel at every pixel, as where a
// picture goes over another pixel by pixel? What a chip or a card makes of a whole number may be a little
// less, and then the texel is the one before. Half a step more settles it, and changes nothing that is
// right. Elsewhere a whole number is a rare thing and gets a little.
inline bool chip_on_steps(const GlVertex *v, size_t many, int axis, float size)
{
    const auto whole = [](float a) { return fabsf(a * 16 - floorf(a * 16 + 0.5f)) < 1.0f / 256; };
    for (size_t k = 0; k + 2 < many; k += 3) {
        const GlVertex &a = v[k], &b = v[k + 1], &c = v[k + 2];
        if (a.q != b.q || a.q != c.q || !(a.q > 0))
            return false;
        const float x1 = b.x - a.x, y1 = b.y - a.y, x2 = c.x - a.x, y2 = c.y - a.y, all = x1 * y2 - x2 * y1;
        if (all == 0)
            continue;
        const float each = size / a.q, from = (axis ? a.t : a.s) * each, d1 = (axis ? b.t : b.s) * each - from, d2 = (axis ? c.t : c.s) * each - from;
        const float across = (d1 * y2 - d2 * y1) / all, down = (d2 * x1 - d1 * x2) / all;
        if (!whole(across) || !whole(down) || !whole(from - across * a.x - down * a.y))
            return false;
    }
    return true;
}

// Has each triangle one q? Then s and t can be divided before the chip has them.
inline bool chip_ahead(const GlVertices &v)
{
    for (size_t k = 0; k + 2 < v.size(); k += 3)
        if (!(v[k].q == v[k + 1].q && v[k].q == v[k + 2].q && v[k].q > 0))
            return false;
    return true;
}

// One pass of `area` tens of pixels in the table of programs. `reads`: gs_lean's last index.
inline void chip_count(GlCounts &c, const ChipLook &l, int out, bool fog, bool test, int reads, bool alone, unsigned area)
{
    const unsigned family = l.lean ? 0 : l.fast ? 1 : 2, last = l.lean ? (unsigned)reads : (unsigned)l.tex;
    const unsigned steps = l.lean ? kLeanSteps[out][fog][test][last] : l.fast ? kFastSteps[out][fog][test] : kPixelSteps[out][fog][test][last];
    const unsigned look = 1 | family << 1 | (unsigned)out << 3 | (unsigned)fog << 5 | (unsigned)test << 6 | last << 7 | (unsigned)alone << 10 | l.why << 11;
    int k = 0;
    while (k < GlCounts::PROGRAMS - 1 && c.programs[k].look && c.programs[k].look != look)
        k++;
    if (k < GlCounts::PROGRAMS - 1)
        c.programs[k].look = look;
    c.programs[k].passes++;
    c.programs[k].pixels += area;
    c.programs[k].work += area * steps / 100;
    c.work += area * steps / 100;
}

}  // namespace ror

#endif
