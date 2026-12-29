// Which draws' alpha nobody reads before it is written again. A PS Vita's chip blends
// with the alpha that a shader gives, so a glass (`(Cs - Cd) * F + Cd`) takes a second
// pass for the alpha that the GS leaves in the picture: nearly half of the game's
// passes. What comes later says whether it was for anything: so the draws are kept
// until something looks at the picture, and gone through from the last to the first.
// Whatever is not certain keeps its pass. (gsgxm.cpp leaves the passes out; gsgl.cpp,
// which needs none, only counts.)
#ifndef ROR_GSGL_ALPHA_H
#define ROR_GSGL_ALPHA_H

#include "gsgl.h"

namespace ror {

// The rules, to try the test without one (tests/card.cpp, --without).
enum { GL_ALPHA_FACTOR = 1, GL_ALPHA_DATE = 2, GL_ALPHA_TEXTURE = 4, GL_ALPHA_OUTSIDE = 8, GL_ALPHA_WHOLE = 16, GL_ALPHA_LEFT = 32 };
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

inline AlphaDraw gl_alpha_draw(const GlState &s, const std::vector<GlVertex> &v, int w, int h)
{
    AlphaDraw d;
    d.target = s.target;
    d.twice = gl_alpha_twice(s);
    d.looks = (s.date && !(g_alpha_without & GL_ALPHA_DATE)) || (s.abe && s.c == 1 && !s.dest24 && !(g_alpha_without & GL_ALPHA_FACTOR));
    const bool alpha_matters = s.write_a || s.pabe || s.atst > 1 || (s.abe && s.c == 0);
    if (s.tcc && s.alpha24 < 0 && alpha_matters && !(g_alpha_without & GL_ALPHA_TEXTURE))
        d.texture = s.texture;
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    for (const GlVertex &p : v) {
        x0 = std::min(x0, p.x);
        x1 = std::max(x1, p.x);
        y0 = std::min(y0, p.y);
        y1 = std::max(y1, p.y);
    }
    const AlphaRect all = {std::max(0, s.x0), std::max(0, s.y0), std::min(w - 1, s.x1), std::min(h - 1, s.y1)};
    const auto within = [&](float a, float b, float c, float e) {
        const auto whole = [](float f) { return (int)std::min(1e6f, std::max(-1e6f, f)); };
        return AlphaRect{std::max(all.x0, whole(a)), std::max(all.y0, whole(b)), std::min(all.x1, whole(c)), std::min(all.y1, whole(e))};
    };
    d.in = within(floorf(x0), floorf(y0), ceilf(x1), ceilf(y1));
    // Every pixel, whatever is there: no test, or a depth that nothing is in front of.
    const bool always = !s.date && (s.atst == 1 || (s.atst == 0 && s.afail == 1))
        && (s.depth < 0 || s.ztst == 1 || (s.ztst == 2 && !s.zwrite && std::all_of(v.begin(), v.end(), [&](const GlVertex &p) { return p.z >= s.zmax; })));
    // Sprites, as gs.cpp gives them: two triangles each. In strips they are one.
    if ((!always && !(g_alpha_without & GL_ALPHA_WHOLE)) || !s.write_a || v.size() % 6 || v.size() > 6 * 64)
        return d;
    for (size_t k = 0; k < v.size(); k += 6) {
        const GlVertex &a = v[k], &b = v[k + 4];
        const GlVertex want[6] = {a, v[k + 1], v[k + 2], v[k + 1], b, v[k + 2]};
        bool sprite = v[k + 1].x == b.x && v[k + 1].y == a.y && v[k + 2].x == a.x && v[k + 2].y == b.y;
        for (int c = 0; c < 6; c++)
            sprite &= v[k + (size_t)c].x == want[c].x && v[k + (size_t)c].y == want[c].y;
        // A pixel is in if its corner is, less 0.03 (gsgl.cpp's kVertex).
        if (!sprite || !d.whole.join(within(ceilf(std::min(a.x, b.x)), ceilf(std::min(a.y, b.y)), ceilf(std::max(a.x, b.x) - 0.04f) - 1, ceilf(std::max(a.y, b.y) - 0.04f) - 1))) {
            d.whole = {};
            break;
        }
    }
    return d;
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
