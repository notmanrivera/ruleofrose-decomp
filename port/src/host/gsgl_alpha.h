// Which draws' alpha nobody reads before it is written again. A PS Vita's chip blends
// with the alpha that a shader gives, so a glass (`(Cs - Cd) * F + Cd`) takes a second
// pass for the alpha that the GS leaves in the picture: nearly half of the game's
// passes. What comes later says whether it was for anything: so the draws are kept
// until something looks at the picture, and gone through from the last to the first.
// Whatever is not certain keeps its pass. (gsgxm.cpp leaves the passes out; gsgl.cpp,
// which needs none, only counts.)
// And what each draw can do without, whatever comes later (gl_less): for both.
#ifndef ROR_GSGL_ALPHA_H
#define ROR_GSGL_ALPHA_H

#include "gsgl.h"

namespace ror {

// The rules, to try the test without one (tests/card.cpp, --without).
enum { GL_ALPHA_FACTOR = 1, GL_ALPHA_DATE = 2, GL_ALPHA_TEXTURE = 4, GL_ALPHA_OUTSIDE = 8, GL_ALPHA_WHOLE = 16, GL_ALPHA_LEFT = 32, GL_ALPHA_LESS = 64 };
inline unsigned g_alpha_without = 0;

struct AlphaRect {                      // pixels, the ends included
    int x0 = 0, y0 = 0, x1 = -1, y1 = -1;
    bool none() const { return x0 > x1 || y0 > y1; }
    bool holds(const AlphaRect &r) const { return r.x0 >= x0 && r.y0 >= y0 && r.x1 <= x1 && r.y1 <= y1; }
    // Together with `r`, if the two are one rectangle.
    bool join(const AlphaRect &r)
    {
        if (r.none() || holds(r))
            return true;
        const bool rows = r.y0 == y0 && r.y1 == y1 && r.x0 <= x1 + 1 && x0 <= r.x1 + 1, columns = r.x0 == x0 && r.x1 == x1 && r.y0 <= y1 + 1 && y0 <= r.y1 + 1;
        if (!none() && !rows && !columns && !r.holds(*this))
            return false;
        *this = none() ? r : AlphaRect{std::min(x0, r.x0), std::min(y0, r.y0), std::max(x1, r.x1), std::max(y1, r.y1)};
        return true;
    }
};

struct AlphaDraw {
    int target = -1, texture = -1;      // the texture: only if its alpha is used
    bool looks = false;                 // it reads the alpha under it
    int twice = 0;                      // its passes for nothing but alpha
    bool spare = false;                 // the answer: those can go
    AlphaRect in, whole;                // where it may write; where it surely writes the alpha of every pixel
};

// Whether a PS Vita's chip has to read the picture for a draw, which its blending cannot do (gsgxm.cpp).
inline bool gl_chip_reads(const GlState &s)
{
    if (s.date)
        return true;
    if (!s.abe)
        return false;
    if (s.pabe || (s.c == 1 && !s.dest24))
        return true;
    const int on = (s.a == 0) - (s.b == 0), od = (s.a == 1) - (s.b == 1);
    if (s.c == 2 && s.fix > 128 && (od || on < 0))
        return true;
    // The chip adds two products, or takes ours from the picture's.
    return (od > 0 && s.d == 1) || (od < 0 && s.d != 1) || (on < 0 && od < 0);
}

// `(Cd - Cs) * F + Cd` with a number for F is Cd - Cs * F / (1 + F), and that times 1 + F: two blendings that the chip has,
// where reading the picture is a copy of it and a scene. The second must find what the first left: so one sprite, no depth written.
inline bool gl_chip_lifts(const GlState &s, size_t corners)
{
    return s.abe && s.a == 1 && s.b == 0 && s.c == 2 && s.d == 1 && s.fix <= 128 && !s.pabe && !s.date && !s.zwrite && s.atst == 1 && corners == 6 && s.texture != s.target;
}

// What passes the alpha test writes alpha; what fails it.
inline bool gl_alpha_pass(const GlState &s) { return s.write_a && s.atst != 0; }
inline bool gl_alpha_fail(const GlState &s) { return s.write_a && s.atst != 1 && s.afail == 1; }
// How many passes for nothing but the alpha the chip needs: one for each of the two, when the
// picture's factor is F or 1 - F, which is what the first pass puts in alpha.
inline int gl_alpha_twice(const GlState &s)
{
    if (!s.abe || gl_chip_reads(s) || (s.a == 1) == (s.b == 1) || !(s.write_rgb[0] || s.write_rgb[1] || s.write_rgb[2]))
        return 0;
    return gl_alpha_pass(s) + gl_alpha_fail(s);
}

inline AlphaDraw gl_alpha_draw(const GlState &s, const GlVertices &v, int w, int h, const GlBounds &b)
{
    AlphaDraw d;
    d.target = s.target;
    d.twice = gl_alpha_twice(s);
    d.looks = (s.date && !(g_alpha_without & GL_ALPHA_DATE)) || (s.abe && s.c == 1 && !s.dest24 && !(g_alpha_without & GL_ALPHA_FACTOR));
    const bool alpha_matters = s.write_a || s.pabe || s.atst > 1 || (s.abe && s.c == 0);
    if (s.tcc && s.alpha24 < 0 && alpha_matters && !(g_alpha_without & GL_ALPHA_TEXTURE))
        d.texture = s.texture;
    const AlphaRect all = {std::max(0, s.x0), std::max(0, s.y0), std::min(w - 1, s.x1), std::min(h - 1, s.y1)};
    const auto within = [&](float a, float b, float c, float e) {
        const auto whole = [](float f) { return (int)std::min(1e6f, std::max(-1e6f, f)); };
        return AlphaRect{std::max(all.x0, whole(a)), std::max(all.y0, whole(b)), std::min(all.x1, whole(c)), std::min(all.y1, whole(e))};
    };
    d.in = within(floorf(b.low[0]), floorf(b.low[1]), ceilf(b.high[0]), ceilf(b.high[1]));
    // Every pixel, whatever is there: no test, or a depth that nothing is in front of.
    const bool always = !s.date && (s.atst == 1 || (s.atst == 0 && s.afail == 1))
        && (s.depth < 0 || s.ztst == 1 || (s.ztst == 2 && !s.zwrite && b.low[2] >= s.zmax));
    // Sprites, as gs.cpp gives them: two triangles each. In strips they are one.
    if ((!always && !(g_alpha_without & GL_ALPHA_WHOLE)) || !s.write_a || v.size() % 6 || v.size() > 6 * 64)
        return d;
    for (size_t k = 0; k < v.size(); k += 6) {
        const GlVertex &a = v[k], &e = v[k + 4];
        const GlVertex want[6] = {a, v[k + 1], v[k + 2], v[k + 1], e, v[k + 2]};
        bool sprite = v[k + 1].x == e.x && v[k + 1].y == a.y && v[k + 2].x == a.x && v[k + 2].y == e.y;
        for (int c = 0; c < 6; c++)
            sprite &= v[k + (size_t)c].x == want[c].x && v[k + (size_t)c].y == want[c].y;
        // A pixel is in if its corner is, less 0.03 (gsgl.cpp's kVertex).
        if (!sprite || !d.whole.join(within(ceilf(std::min(a.x, e.x)), ceilf(std::min(a.y, e.y)), ceilf(std::max(a.x, e.x) - 0.04f) - 1, ceilf(std::max(a.y, e.y) - 0.04f) - 1))) {
            d.whole = {};
            break;
        }
    }
    return d;
}

// Which alphas a texture has: a bit for each.
struct AlphaSet {
    uint32_t has[8] = {};
    uint8_t low = 255, high = 0;
    void add(unsigned a)
    {
        has[a >> 5] |= 1u << (a & 31);
        low = std::min(low, (uint8_t)a);
        high = std::max(high, (uint8_t)a);
    }
    bool any(int from, int to) const            // is there one from `from` to `to`?
    {
        for (int k = std::max(from, (int)low); k <= std::min(to, (int)high); k++)
            if (has[k >> 5] >> (k & 31) & 1)
                return true;
        return false;
    }
};
inline AlphaSet alphas_of(const uint32_t *pixels, size_t count)
{
    bool there[256] = {};
    for (size_t k = 0; k < count; k++)
        there[pixels[k] >> 24] = true;
    AlphaSet s;
    for (unsigned a = 0; a < 256; a++)
        if (there[a])
            s.add(a);
    return s;
}
inline AlphaSet alphas_of(const uint8_t *indices, const uint32_t *palette, size_t count)
{
    bool there[256] = {};
    for (size_t k = 0; k < count; k++)
        there[indices[k]] = true;
    AlphaSet s;
    for (unsigned k = 0; k < 256; k++)
        if (there[k])
            s.add(palette[k] >> 24);
    return s;
}

// The alphas that a draw's pixels can have, as its tests and its blending see them. Never too few:
// between the corners, and where a filter mixes texels, all from the least to the most.
class DrawAlphas {
    const AlphaSet *set = nullptr;              // one alpha for all corners, one texel for each pixel: these alone
    int factor = 128, low = 0, high = 255;
public:
    // `texture`: null is not known (a target).
    DrawAlphas(const GlState &s, const GlVertex *v, size_t many, const AlphaSet *texture)
    {
        const bool textured = s.texture >= 0;
        int least = 255, most = 0;
        if (!textured || !s.tcc || s.tfx == 0 || s.tfx == 2)
            for (size_t k = 0; k < many; k++) {
                const int a = (int)std::min(255.0f, std::max(0.0f, v[k].c[3] + 0.01f));
                least = std::min(least, a);
                most = std::max(most, a);
            }
        if (!textured || !s.tcc) {
            low = least;
            high = most;
            return;
        }
        static const AlphaSet every = [] { AlphaSet a; for (unsigned k = 0; k < 256; k++) a.add(k); return a; }();
        const bool filtered = s.mag_linear || s.min_linear || s.times;
        int t0 = s.alpha24, t1 = s.alpha24;
        if (s.alpha24 < 0) {
            if (!texture)
                texture = &every;
            t0 = texture->low;
            t1 = texture->high;
        } else if (s.aem) {
            t0 = 0;
        }
        if (s.tfx == 0) {
            low = std::min(255, t0 * least >> 7);
            high = std::min(255, t1 * most >> 7);
        } else if (s.tfx == 2) {
            low = std::min(255, t0 + least);
            high = std::min(255, t1 + most);
        } else {
            low = t0;
            high = t1;
        }
        if (s.alpha24 < 0 && !filtered && s.tfx != 2 && (s.tfx != 0 || least == most)) {
            set = texture;
            factor = s.tfx == 0 ? least : 128;
        }
    }
    bool any(int from, int to) const
    {
        from = std::max(from, low);
        to = std::min(to, high);
        if (from > to || !set || !factor)       // times 0 all are 0: `low` and `high` say so
            return from <= to;
        return set->any((from * 128 + factor - 1) / factor, to == 255 ? 255 : std::min(255, ((to + 1) * 128 - 1) / factor));
    }
    // Is there one that passes the test, or that does not, among those from `least` on?
    bool passes(const GlState &s, bool fails, int least = 0) const
    {
        const auto within = [&](int from, int to) { return any(std::max(from, least), to); };
        const int r = s.aref;
        switch (s.atst) {
        case 0: return fails && within(0, 255);
        case 1: return !fails && within(0, 255);
        case 2: return fails ? within(r, 255) : within(0, r - 1);
        case 3: return fails ? within(r + 1, 255) : within(0, r);
        case 4: return fails ? within(0, r - 1) || within(r + 1, 255) : within(r, r);
        case 5: return fails ? within(0, r - 1) : within(r, 255);
        case 6: return fails ? within(0, r) : within(r + 1, 255);
        }
        return fails ? within(r, r) : within(0, r - 1) || within(r + 1, 255);
    }
};

// Takes out of a draw what can make no difference in it, so that it is the same picture with less to do:
// an alpha test that all of it passes, or nothing; a second half that writes the same, or that nobody sees;
// blending that only covers. False: it draws nothing. `faint`: what fails the test changes no colour, for it is
// blended with an alpha of 0; its alpha still counts. `over`: it may be blended with an alpha of more than one.
// `glass`: the texture has alphas well between none and one.
struct GlLess { bool faint = false, over = true, glass = false; };
inline bool gl_less(GlState &s, const GlVertex *v, size_t many, const AlphaSet *texture, GlLess &less)
{
    less = {};
    if (g_alpha_without & GL_ALPHA_LESS)
        return true;
    const bool deep = s.depth >= 0;
    s.zwrite = s.zwrite && deep;
    const DrawAlphas alphas(s, v, many, texture);
    const auto rgb = [&] { return s.write_rgb[0] || s.write_rgb[1] || s.write_rgb[2]; };
    const auto no_rgb = [&] { s.write_rgb[0] = s.write_rgb[1] = s.write_rgb[2] = false; };
    if (s.atst != 1 && !alphas.passes(s, false)) {          // nothing passes: all is as what fails is
        switch (s.afail) {
        case 0: return false;
        case 1: s.zwrite = false; break;
        case 2: no_rgb(); s.write_a = false; break;
        case 3: s.write_a = s.zwrite = false; break;
        }
        s.atst = 1;
    } else if (s.atst != 1 && !alphas.passes(s, true)) {
        s.atst = 1;
    }
    // Of one kind of blending only: it leaves what is there, `+ Cd`, times nothing.
    const bool keeps = s.abe && s.d == 1 && !s.pabe && !s.date;
    if (keeps && ((s.c == 0 && !alphas.any(1, 255)) || (s.c == 2 && s.fix == 0)))
        no_rgb();
    if (s.atst != 1 && s.afail) {
        if ((s.afail == 1 && !s.zwrite) || (s.afail == 2 && !rgb() && !s.write_a) || (s.afail == 3 && !s.write_a && !s.zwrite))
            s.atst = 1;
        else if (s.afail != 2 && keeps && s.c == 0 && !alphas.passes(s, true, 1)) {
            if (s.write_a && s.afail == 1)
                less.faint = true;
            else
                s.afail = 0;
        }
    }
    if (s.atst == 1)
        s.afail = 0;
    // (Cs - Cd) * 1 + Cd.
    if (s.abe && !s.pabe && s.a == 0 && s.b == 1 && s.d == 1 && (s.c == 0 ? !alphas.any(0, 127) && !alphas.any(129, 255) : s.c == 2 && s.fix == 128))
        s.abe = false;
    if (!rgb())
        s.fge = s.abe = s.pabe = false;
    less.over = s.abe && s.c == 0 && alphas.any(129, 255);
    less.glass = s.tcc && s.alpha24 < 0 && texture && texture->any(16, 112);
    return rgb() || s.write_a || s.zwrite;
}

// What gl_less made of a test: `was` before it, `s` after, `any` its answer.
inline void gl_count_test(GlCounts &c, const GlState &was, const GlState &s, bool any, const GlLess &less, unsigned area)
{
    if (was.atst == 1)
        return;
    const int what = !any ? GlCounts::TEST_DRAWS_NOTHING : s.atst == 1 ? GlCounts::TEST_GONE : was.afail && (less.faint || !s.afail) ? GlCounts::TEST_NOBODY_SEES : GlCounts::TEST_STAYS;
    c.tests[was.afail & 3][what].draws++;
    c.tests[was.afail & 3][what].pixels += area;
}

// `draws` in their order, and then something that may read any picture. `each` gives a
// draw's AlphaDraw.
template<class T, class Each> void gl_alpha_plan(std::vector<T> &draws, Each each)
{
    struct Written { int target; AlphaRect again; };        // written again later, before it is read
    static std::vector<Written> later;       // one thread draws
    later.clear();
    const auto of = [&](int target) -> AlphaRect & {
        for (Written &w : later)
            if (w.target == target)
                return w.again;
        later.push_back(Written{target, (g_alpha_without & GL_ALPHA_LEFT) ? AlphaRect{0, 0, 1 << 20, 1 << 20} : AlphaRect{}});
        return later.back().again;
    };
    for (size_t k = draws.size(); k-- > 0;) {
        AlphaDraw &d = each(draws[k]);
        AlphaRect &again = of(d.target);
        d.spare = d.twice && !again.none() && (again.holds(d.in) || g_alpha_without & GL_ALPHA_OUTSIDE);
        if (!d.whole.none() && !again.join(d.whole)) {
            const auto size = [](const AlphaRect &r) { return (int64_t)(r.x1 - r.x0 + 1) * (r.y1 - r.y0 + 1); };
            if (size(d.whole) > size(again))
                again = d.whole;
        }
        // What it reads was there before it wrote.
        if (d.looks)
            again = {};
        if (d.texture >= 0)
            of(d.texture) = {};
    }
}

}  // namespace ror

#endif
