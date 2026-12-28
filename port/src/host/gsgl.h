// The GS's drawing done by the graphics card, for `--improve resolution=N`
// (N times the original picture each way). This half knows OpenGL 3.3 (gsgl.cpp)
// or a PS Vita's graphics chip (gsgxm.cpp), and
// nothing of the GS's memory; gs.cpp decides what goes in which target and
// texture, and draws by itself what this cannot.
#ifndef ROR_GSGL_H
#define ROR_GSGL_H

#include <stdint.h>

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
void gl_free(int image);
// A target from and to the original's size. Depths are floats, z / zmax + 1.
void gl_load(int target, int w, int h, const void *pixels);
void gl_store(int target, int w, int h, void *pixels);
void gl_draw(const GlState &s, const std::vector<GlVertex> &triangles);
// Shade where things meet, over what `target` has now. A depth of `depth`
// (0 to 65535) is zero + slope / distance; `across`: a pixel's width by its height.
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

// What was asked of the card since the last time, for start.cpp's line of each minute.
enum { GL_END_TARGET, GL_END_DEPTH, GL_END_TEXTURE, GL_END_COPY, GL_END_LOAD, GL_END_STORE, GL_END_READ, GL_END_SHOW, GL_END_ROOM, GL_ENDS };
struct GlCounts {
    unsigned pictures = 0, draws = 0, passes = 0, vertices = 0;
    unsigned textures = 0, texels = 0, copies = 0, loads = 0, stores = 0, reads = 0;
    unsigned scenes = 0, ended[GL_ENDS] = {};   // and why each ended
    unsigned waited = 0;                        // for the card, in microseconds
};
GlCounts gl_counts();                           // on the thread that draws

}  // namespace ror

#endif
