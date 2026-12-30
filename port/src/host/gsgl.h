// The GS's drawing done by the graphics card, for `--improve resolution=N`
// (N times the original picture each way). This half knows OpenGL 3.3 (gsgl.cpp)
// or a PS Vita's graphics chip (gsgxm.cpp), and
// nothing of the GS's memory; gs.cpp decides what goes in which target and
// texture, and draws by itself what this cannot.
#ifndef ROR_GSGL_H
#define ROR_GSGL_H

#include "raw.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <memory>
#include <utility>
#include <vector>

#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

namespace ror {

// A film's picture in rows, `to` in whatever memory: each column's 16 pixels at once, and the columns one after the
// other, for that is how they lie and a Cortex-A9 fetches nothing ahead by itself.
inline void film_rows(uint32_t *to, size_t stride, const uint32_t *columns, int across, int h)
{
    const uint32_t *from = columns;
    for (int c = 0; c < across; c++) {
        uint32_t *row = to + 16 * (size_t)c;
        for (int y = 0; y < h; y++, from += 16, row += stride) {
#ifdef __ARM_NEON
            __builtin_prefetch(from + 64);
            __builtin_prefetch(from + 72);
            const uint32x4_t p0 = vld1q_u32(from), p1 = vld1q_u32(from + 4), p2 = vld1q_u32(from + 8), p3 = vld1q_u32(from + 12);
            vst1q_u32(row, p0);
            vst1q_u32(row + 4, p1);
            vst1q_u32(row + 8, p2);
            vst1q_u32(row + 12, p3);
#else
            memcpy(row, from, 64);
#endif
        }
    }
}

struct GlVertex {
    float x, y, z;
    float s, t, q;
    float c[4];
    float fog;
};
typedef Raw<GlVertex> GlVertices;
// The least and the most x, y and z, and of the colours.
struct GlBounds {
    float low[4] = {1e9f, 1e9f, 1e10f, 0}, high[4] = {-1e9f, -1e9f, -1, 0};
    float dark[4] = {1e9f, 1e9f, 1e9f, 1e9f}, light[4] = {-1e9f, -1e9f, -1e9f, -1e9f};
    bool one_rgb() const { return dark[0] == light[0] && dark[1] == light[1] && dark[2] == light[2]; }
    bool one_colour() const { return one_rgb() && dark[3] == light[3]; }
};
// Triangles, each three of `index`. In a strip two of a triangle's corners are the next one's too: here
// they are once, so there is a third as much to write, to look at and to send. Every corner is some triangle's.
struct GlTriangles {
    GlVertices corners;
    Raw<uint16_t> index;
    GlBounds bounds;                            // of all corners, if `bounded`: whoever made them has seen to it
    bool bounded = false;
    enum { MOST = 65536 };                      // corners that an index can tell apart
    bool empty() const { return index.empty(); }
    size_t size() const { return index.size(); }
    const GlVertex &operator[](size_t k) const { return corners[index[k]]; }
    void clear()
    {
        corners.clear();
        index.clear();
        bounded = false;
    }
    void push_back(const GlVertex &v)
    {
        index.push_back((uint16_t)corners.size());
        corners.push_back(v);
        bounded = false;
    }
};
struct GlPart {                                 // so many triangles of a longer list
    const GlVertex *from;
    size_t many;
    size_t size() const { return many; }
    const GlVertex &operator[](size_t k) const { return from[k]; }
};
// What follows takes either of the two: GlVertices are triangles one after the other. Each corner, in any order:
inline const GlVertices &gl_each(const GlVertices &v) { return v; }
inline const GlVertices &gl_each(const GlTriangles &v) { return v.corners; }
struct GlState {
    int times = 0;                              // not 0: a restored texture, so many times larger
    int target = -1, depth = -1;                // images; depth may be none
    int texture = -1;                           // an image, or none
    bool texture_scaled = false;                // it is a target or a page of text, N times larger
    int x0, y0, x1, y1;                         // scissor, inclusive
    int ztst = 1;
    bool zwrite = false;
    bool cut_out = false;                       // grass, leaves, bars: no shade in corners from them
    float zmax = 65535;
    bool write_rgb[3] = {true, true, true}, write_a = true;
    int tfx = 0, wms = 0, wmt = 0, minu = 0, maxu = 0, minv = 0, maxv = 0, tw = 0, th = 0;
    bool tcc = false, fst = false, mag_linear = false, min_linear = false, lcm = true;
    float k = 0, l = 1;
    int alpha24 = -1;                           // the texture has none: this one
    bool aem = false;
    bool fge = false;
    uint32_t fogcol = 0;
    int atst = 1, aref = 0, afail = 0;
    bool abe = false, fba = false;
    int a = 0, b = 0, c = 0, d = 0, fix = 0;
    bool pabe = false, date = false, datm = false, dest24 = false;
    // Blending the card's own blender cannot do reads the picture: then every
    // primitive is a draw of its own.
    bool reads_picture() const;
};

void gl_prepare();              // the window and the context: the main thread's
bool gl_start();                // on the thread that draws; false: no OpenGL 3.3
void gl_lost();                 // gl_start fails from now on
void gl_scale(int n);           // forgets every image
int gl_target(int w, int h, bool depth);
int gl_texture(int w, int h, const uint32_t *pixels, bool restored = false);     // restored: with smaller copies, for far away
// The same from indices and their 256 colours. A PS Vita's chip keeps them so, a quarter of the room.
int gl_texture(int w, int h, const uint8_t *indices, const uint32_t *palette);
void gl_free(int image);
// A target from and to the original's size. Depths are floats, z / zmax + 1.
// Colours can also be loaded in a part of it, from x, y on.
void gl_load(int target, int w, int h, const void *pixels, int x = 0, int y = 0);
// The same from a film's picture (picture.h): `across` columns of 16 pixels, one after the other. The same `number`
// is the same picture.
void gl_load_film(int target, int across, int h, const uint32_t *columns, unsigned number, int x, int y);
void gl_store(int target, int w, int h, void *pixels);
void gl_draw(const GlState &s, const GlTriangles &triangles);
// Shade where things meet, over what `target` has now. A depth of `depth`
// (0 to 65535) is zero + slope / distance; `across`: a pixel's width by its height.
// Film grain over a part of it: `level` is the game's strength, `number` which grain, `across` how much wider than high a dot shows.
void gl_grain(int target, int x, int y, int w, int h, float across, float level, unsigned number);
void gl_corners(int target, int depth, int rows, float zero, float slope, float across, float strength);
// In its own pixels; `scene`: with the remaster's colours and dark edges.
void gl_read(int target, int x, int y, int w, int h, uint32_t *pixels, bool scene);

// A part of a target in a texture the window's renderer can use (`slot` 0 to
// 5), made brighter as the option says. 0: they share nothing.
unsigned gl_show(int target, int x, int y, int w, int h, int slot, bool scene);
// In the window's own context: what it draws next waits until that is drawn.
void gl_wait_shown(int slot);
#ifdef __vita__
inline unsigned gl_shown(int, unsigned card) { return card; }
inline void gl_then(void (*what)(void *), void *arg) { what(arg); }
inline void gl_settle() {}
#else
// OpenGL runs in a thread of its own (gsgl_queue.cpp), and what it was asked for is done
// later. `what` is called there when all before it is; gl_shown says there what a slot's
// texture is called, for what gl_show gave. gl_settle waits for all.
unsigned gl_shown(int slot, unsigned card);
void gl_then(void (*what)(void *), void *arg);
void gl_settle();
inline std::atomic<int64_t> g_gl_time;          // that it took, in the steady clock's own unit
#endif

// On a PS Vita (gsgxm.cpp) a slot is a whole screen, and this puts it on the display.
bool gl_present(int slot);
uint32_t *gl_slot_pixels(int slot);             // 960 x 544, slow to read

// What the card was asked for since the start: start.cpp's line of each minute. A
// scene is what a PS Vita's chip draws in one go (notes/VITA_GXM.md, chapter 5); in
// OpenGL they are counted as that chip would need them.
enum { GL_END_TARGET, GL_END_DEPTH, GL_END_TEXTURE, GL_END_COPY, GL_END_LOAD, GL_END_STORE, GL_END_READ, GL_END_SHOW, GL_END_ROOM, GL_ENDS };
// Why a draw reads what is under it: blending, as A * 27 + B * 9 + C * 3 + D of (A - B) * C + D; else these.
enum { GL_READ_DATE = 81, GL_READ_PABE, GL_READ_ITSELF, GL_READS };
struct GlCounts {
    unsigned pictures = 0, shows = 0;           // with something new in them; put on the screen: most of the game's are twice
    unsigned draws = 0, passes = 0, vertices = 0;
    unsigned textures = 0, texels = 0, copies = 0, loads = 0, stores = 0, reads = 0;
    unsigned scenes = 0, ended[GL_ENDS] = {};   // and why each ended
    unsigned pixels = 0;                        // in tens: the triangles' areas, once for each pass
    unsigned read_by[GL_READS] = {};            // draws that read the picture, by why
    unsigned alphas = 0, spared = 0;            // passes a PS Vita's chip needs for nothing but alpha, and those of them that nobody would read
    unsigned work = 0;                          // instructions for all those pixels on that chip, in thousands
    // The rest on a Vita only, times in microseconds.
    unsigned drawing = 0, loading = 0, storing = 0;     // the processor's own, in gl_draw; gl_texture and gl_load; gl_store and gl_read
    unsigned waited = 0;                        // by the thread that draws, of those
    unsigned shown = 0;                         // by the window, for a picture to be finished
    unsigned waits = 0, looks = 0;              // how many of both, and how often they looked whether the chip is done
    unsigned alike = 0;                         // draws that differ from the one before in their triangles alone
    unsigned told = 0, known = 0;               // settings of the chip that were given, and that it had already
    unsigned late = 0, lates = 0;               // from the last order of a picture to its end, now and then
    unsigned memory = 0, memory_most = 0;       // KB taken, and all there is
    // Draws with an alpha test, and their pixels in tens: by what it keeps when it fails (AFAIL), and what was left of it (gl_less).
    enum { TEST_DRAWS_NOTHING, TEST_GONE, TEST_NOBODY_SEES, TEST_STAYS, TESTS };
    struct Test { unsigned draws = 0, pixels = 0; } tests[4][TESTS];
    // The passes by the program of the chip's that draws them (gsgl_chip.h), and what a Vita would take in OpenGL.
    enum { PROGRAMS = 64 };
    struct Program { unsigned look = 0, passes = 0, pixels = 0, work = 0; } programs[PROGRAMS];    // as kinds; work in thousands of instructions
    void show()
    {
        shows++;
        if (draws + loads != at_show)
            pictures++;
        at_show = draws + loads;
    }
    unsigned at_show = 0;
    // The same pixels by what draws them (gl_kind); the last takes those that find no room.
    enum { KINDS = 48 };
    struct Kind { unsigned look = 0, draws = 0, pixels = 0; } kinds[KINDS];     // look: 0 is nobody; pixels in tens
};
// What a draw is like, for that table: bits of the first enum, and the blending from the bit after them.
enum { GL_KIND_ANY = 1, GL_KIND_SCREEN = 2, GL_KIND_TEXTURE = 4, GL_KIND_TARGET = 8, GL_KIND_FOG = 16, GL_KIND_TEST = 32, GL_KIND_BEHIND = 64,
       GL_KIND_DEPTH = 128, GL_KIND_SMALL = 256, GL_KIND_BLEND = 512 };
inline void gl_kind(GlCounts &c, const GlState &s, size_t corners, unsigned area, bool from_target, int target_width)
{
    const bool screen = corners <= 6 && area >= 10000;          // a sprite or two over 100000 pixels
    const unsigned look = GL_KIND_ANY | (screen ? GL_KIND_SCREEN : 0) | (s.texture >= 0 ? from_target ? GL_KIND_TARGET : GL_KIND_TEXTURE : 0)
        | (s.fge ? GL_KIND_FOG : 0) | (s.atst > 1 ? GL_KIND_TEST : 0) | (s.depth >= 0 && s.ztst > 1 ? GL_KIND_BEHIND : 0)
        | (s.depth >= 0 && s.zwrite ? GL_KIND_DEPTH : 0) | (target_width < 512 ? GL_KIND_SMALL : 0)
        | (s.abe ? 1 + (unsigned)(s.a * 27 + s.b * 9 + s.c * 3 + s.d) : 0) * GL_KIND_BLEND;
    int k = 0;
    while (k < GlCounts::KINDS - 1 && c.kinds[k].look && c.kinds[k].look != look)
        k++;
    c.kinds[k].draws++;
    c.kinds[k].pixels += area;
    if (k < GlCounts::KINDS - 1)
        c.kinds[k].look = look;
}
// The numbers as they are now, a word at a time: one thread writes them, any may read.
GlCounts gl_counts();
// On a PS Vita: the chip is told everything for each draw, known or not. For tests/card.cpp, which asks whether that is the same.
inline bool g_chip_all_again;
// Will anybody read them? They take a look at every corner that OpenGL draws. Off in a game on a PC without ROR_PULSE.
inline std::atomic<bool> g_gl_looked_at{true};
inline GlBounds gl_bounds(const GlVertex *v, size_t many)
{
    GlBounds b;
#ifdef __ARM_NEON
    float32x4_t low = vld1q_f32(b.low), high = vld1q_f32(b.high), dark = vld1q_f32(b.dark), light = vld1q_f32(b.light);
    for (const GlVertex *p = v, *const end = v + many; p != end; p++) {
        const float32x4_t at = vld1q_f32(&p->x), c = vld1q_f32(p->c);
        low = vminq_f32(low, at);
        high = vmaxq_f32(high, at);
        dark = vminq_f32(dark, c);
        light = vmaxq_f32(light, c);
    }
    vst1q_f32(b.low, low);
    vst1q_f32(b.high, high);
    vst1q_f32(b.dark, dark);
    vst1q_f32(b.light, light);
#else
    for (const GlVertex *p = v, *const end = v + many; p != end; p++) {
        for (int k = 0; k < 3; k++) {
            b.low[k] = std::min(b.low[k], (&p->x)[k]);
            b.high[k] = std::max(b.high[k], (&p->x)[k]);
        }
        for (int k = 0; k < 4; k++) {
            b.dark[k] = std::min(b.dark[k], p->c[k]);
            b.light[k] = std::max(b.light[k], p->c[k]);
        }
    }
#endif
    return b;
}
inline GlBounds gl_bounds(const GlVertices &v) { return gl_bounds(v.data(), v.size()); }
inline GlBounds gl_bounds(const GlTriangles &v) { return v.bounded ? v.bounds : gl_bounds(v.corners.data(), v.corners.size()); }
// Of those; -1: it does not read.
inline int gl_read_reason(const GlState &s)
{
    return s.texture == s.target ? GL_READ_ITSELF : !s.reads_picture() ? -1 : s.date ? GL_READ_DATE : s.pabe ? GL_READ_PABE
        : s.a * 27 + s.b * 9 + s.c * 3 + s.d;
}
// Tens of pixels, about: a triangle the scissor cuts counts whole up to its rectangle there.
template <class V> inline unsigned gl_area(const V &v, const GlState &s)
{
    float sum = 0;
#ifdef __ARM_NEON
    const float32x2_t least = {(float)s.x0, (float)s.y0}, most = {(float)s.x1 + 1, (float)s.y1 + 1}, zero = vdup_n_f32(0);
    float32x2_t all = zero;
    for (size_t k = 0; k + 2 < v.size(); k += 3) {
        const float32x2_t a = vld1_f32(&v[k].x), b = vld1_f32(&v[k + 1].x), c = vld1_f32(&v[k + 2].x);
        const float32x2_t size = vmax_f32(zero, vsub_f32(vmin_f32(most, vmax_f32(a, vmax_f32(b, c))), vmax_f32(least, vmin_f32(a, vmin_f32(b, c)))));
        const float32x2_t p = vsub_f32(b, a), q = vmul_f32(p, vrev64_f32(vsub_f32(c, a)));
        all = vadd_f32(all, vmin_f32(vmul_f32(size, vrev64_f32(size)), vmul_n_f32(vabs_f32(vsub_f32(q, vrev64_f32(q))), 0.5f)));
    }
    sum = vget_lane_f32(all, 0);
    return (unsigned)(sum / 10 + 0.5f);
#endif
    const float x0 = (float)s.x0, y0 = (float)s.y0, x1 = (float)s.x1 + 1, y1 = (float)s.y1 + 1;
    for (size_t k = 0; k + 2 < v.size(); k += 3) {
        const GlVertex &a = v[k], &b = v[k + 1], &c = v[k + 2];
        const float w = std::min(x1, std::max(a.x, std::max(b.x, c.x))) - std::max(x0, std::min(a.x, std::min(b.x, c.x)));
        const float h = std::min(y1, std::max(a.y, std::max(b.y, c.y))) - std::max(y0, std::min(a.y, std::min(b.y, c.y)));
        if (w > 0 && h > 0)
            sum += std::min(w * h, fabsf((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y)) / 2);
    }
    return (unsigned)(sum / 10 + 0.5f);
}

}  // namespace ror

#endif
