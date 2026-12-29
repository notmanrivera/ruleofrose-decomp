// The GS's drawing done by the graphics card, for `--improve resolution=N`
// (N times the original picture each way). This half knows OpenGL 3.3 (gsgl.cpp)
// or a PS Vita's graphics chip (gsgxm.cpp), and
// nothing of the GS's memory; gs.cpp decides what goes in which target and
// texture, and draws by itself what this cannot.
#ifndef ROR_GSGL_H
#define ROR_GSGL_H

#include <math.h>
#include <stdint.h>

#include <algorithm>
#include <vector>

namespace ror {

struct GlVertex {
    float x, y, z;
    float s, t, q;
    float c[4];
    float fog;
};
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
void gl_store(int target, int w, int h, void *pixels);
void gl_draw(const GlState &s, const std::vector<GlVertex> &triangles);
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
    // The rest on a Vita only, times in microseconds.
    unsigned drawing = 0, loading = 0, storing = 0;     // the processor's own, in gl_draw; gl_texture and gl_load; gl_store and gl_read
    unsigned work = 0;                          // instructions for all those pixels, in thousands
    unsigned waited = 0;                        // by the thread that draws, of those
    unsigned shown = 0;                         // by the window, for a picture to be finished
    unsigned late = 0, lates = 0;               // from the last order of a picture to its end, now and then
    unsigned memory = 0, memory_most = 0;       // KB taken, and all there is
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
// Of those; -1: it does not read.
inline int gl_read_reason(const GlState &s)
{
    return s.texture == s.target ? GL_READ_ITSELF : !s.reads_picture() ? -1 : s.date ? GL_READ_DATE : s.pabe ? GL_READ_PABE
        : s.a * 27 + s.b * 9 + s.c * 3 + s.d;
}
// Tens of pixels, about: a triangle the scissor cuts counts whole up to its rectangle there.
inline unsigned gl_area(const std::vector<GlVertex> &v, const GlState &s)
{
    float sum = 0;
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
