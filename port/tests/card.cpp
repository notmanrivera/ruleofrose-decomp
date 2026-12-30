// Lists of the GS's commands drawn twice, by the processor (host/gs.cpp's
// software) and by the graphics card (host/gsgl.h's functions: OpenGL on a PC, the
// chip on a PS Vita), and compared. The lists are made up here from fixed seeds;
// nothing is the game's.
//   card [NAME ...] [--pictures DIR]     a line per list, and "all: right" or how many are not
//   card ways                            only how long some ways to put a film's picture into a texture take
//   card ... --without N                 without these rules of host/gsgl_alpha.h: the lists alpha-* must fail on a Vita
// A line has: the pixels of the frame that differ at all, by more than 2 and by
// more than 8 of 255, the largest difference, and the depths that are off by more
// than a thousandth of all there are: these triangles are steep.
// On a Vita it is a package of its own (rorcard.vpk): it writes ux0:data/ruleofrose/card.txt,
// shows each list on the screen, and needs no disc. ux0:data/ruleofrose/card-options.txt may have the words above.
#include "arith.h"

#include "enhance.h"
#include "host/gs.h"
#include "host/gsgl.h"
#include "host/gsgl_alpha.h"
#include "host/picture.h"
#include "host/runtime.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <algorithm>
#include <chrono>
#include <string>
#include <vector>

#ifdef __vita__
#include <psp2/ctrl.h>
#include <psp2/kernel/dmac.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/power.h>
#endif

RorEnhance g_enhance;
static FILE *g_report;

static void tell(const char *fmt, ...)
{
    va_list a;
    for (FILE *to : {stdout, g_report})
        if (to) {
            va_start(a, fmt);
            vfprintf(to, fmt, a);
            va_end(a);
            fputc('\n', to);
            fflush(to);
        }
}
namespace ror {
Options g_opt;
void log(const char *fmt, ...)
{
    char line[512];
    va_list a;
    va_start(a, fmt);
    vsnprintf(line, sizeof line, fmt, a);
    va_end(a);
    if (!strstr(line, "the original resolution"))       // twice for each list
        tell("[ror] %s", line);
}
void finish(int code, const char *why)
{
    tell("%s", why);
    exit(code);
}
}  // namespace ror
using namespace ror;

// ------------------------------------------------------------ the GS's memory here

enum { CT32 = 0x00, CT24 = 0x01, CT16 = 0x02, T8 = 0x13, T4 = 0x14, Z24 = 0x31, Z16S = 0x3A };
enum { W = 512, H = 448 };
enum { FRAME = 0, DEPTH = 0xE00, SMALL = 0x1C00, TEXTURES = 0x2000, PALETTES = 0x3F00 };    // in blocks of 256 bytes

static uint64_t two(uint32_t a, uint32_t b) { return a | (uint64_t)b << 32; }

static void put_image(uint32_t bp, uint32_t bw, int psm, int w, int h, const void *data, uint32_t bytes)
{
    gs_write(0x50, (uint64_t)bp << 32 | (uint64_t)bw << 48 | (uint64_t)psm << 56);
    gs_write(0x51, 0);
    gs_write(0x52, two((uint32_t)w, (uint32_t)h));
    gs_write(0x53, 0);
    gs_image((const uint64_t *)data, (bytes + 7) / 8);
}
static void get_image(uint32_t bp, uint32_t bw, int psm, int w, int h, void *out, uint32_t bytes)
{
    gs_write(0x50, bp | (uint64_t)bw << 16 | (uint64_t)psm << 24);
    gs_write(0x51, 0);
    gs_write(0x52, two((uint32_t)w, (uint32_t)h));
    gs_write(0x53, 1);
    gs_read_image(out, bytes);
}

// 0: 128 x 128, 8 bits: bricks. 1: 64 x 64, 4 bits: leaves, half of it clear.
// 2: 128 x 128, 32 bits: smooth. 3: 64 x 64, 32 bits: noise. 4: 256 x 256, 8 bits: noise in large spots.
struct Picture { uint32_t bp, bw; int psm, log2; uint32_t palette; };
static const Picture kPictures[] = {
    {TEXTURES, 2, T8, 7, PALETTES}, {TEXTURES + 0x40, 2, T4, 6, PALETTES + 4}, {TEXTURES + 0x100, 2, CT32, 7, 0},
    {TEXTURES + 0x200, 1, CT32, 6, 0}, {TEXTURES + 0x300, 4, T8, 8, PALETTES + 8}};

static void textures()
{
    static std::vector<uint32_t> words(256 * 256);
    uint8_t *b = (uint8_t *)words.data();
    for (int y = 0; y < 128; y++)
        for (int x = 0; x < 128; x++) {
            const int row = y / 16, at = (x + (row & 1) * 16) % 32;
            b[y * 128 + x] = (uint8_t)(y % 16 < 2 || at < 2 ? 3 : 40 + (row * 7 + (x + (row & 1) * 16) / 32 * 13) % 64 + (x * y) % 9);
        }
    put_image(kPictures[0].bp, 2, T8, 128, 128, b, 128 * 128);
    for (int y = 0; y < 64; y++)
        for (int x = 0; x < 64; x += 2) {
            const auto leaf = [&](int u) { const int d = (u % 16 - 8) * (u % 16 - 8) + (y % 16 - 8) * (y % 16 - 8); return d < 40 ? 1 + d / 4 : 0; };
            b[y * 32 + x / 2] = (uint8_t)(leaf(x) | leaf(x + 1) << 4);
        }
    put_image(kPictures[1].bp, 2, T4, 64, 64, b, 32 * 64);
    for (uint32_t y = 0; y < 128; y++)
        for (uint32_t x = 0; x < 128; x++)
            words[y * 128 + x] = x * 2 | y * 2 << 8 | (255 - x - y / 2) << 16 | (x + y) / 2 << 24;
    put_image(kPictures[2].bp, 2, CT32, 128, 128, words.data(), 128 * 128 * 4);
    Random r(4);
    for (int k = 0; k < 64 * 64; k++)
        words[(size_t)k] = r.bits();
    put_image(kPictures[3].bp, 1, CT32, 64, 64, words.data(), 64 * 64 * 4);
    for (int y = 0; y < 256; y++)
        for (int x = 0; x < 256; x++)
            b[y * 256 + x] = (uint8_t)(128 + 60 * sinf((float)x * 0.07f) * cosf((float)y * 0.05f) + (float)r.below(24));
    put_image(kPictures[4].bp, 4, T8, 256, 256, b, 256 * 256);
    for (int p = 0; p < 3; p++) {
        for (uint32_t k = 0; k < 256; k++) {
            const uint32_t i = (k & 0xE7) | (k & 8) << 1 | (k & 16) >> 1;      // the order palettes have in memory
            const uint32_t c = p == 1 ? (i ? 0x80000000 | (40 + i * 15) | (90 + i * 10) << 8 | 30 << 16 : 0x00203010)
                             : p == 0 ? 0x80000000 | std::min(255u, i * 2 + 40) | (i + 30) << 8 | (i / 2 + 20) << 16
                                      : (i / 2) << 24 | i | i << 8 | (255 - i / 2) << 16;
            words[k] = c;
        }
        if (p == 1)
            put_image(kPictures[1].palette, 1, CT32, 8, 2, words.data(), 64);
        else
            put_image(kPictures[p == 0 ? 0 : 4].palette, 1, CT32, 16, 16, words.data(), 1024);
    }
}

static GsPicture shown(int slot = -1, uint32_t frame = FRAME)
{
    GsPicture p;
    p.dispfb = (frame >> 5) | 8 << 9;
    p.display = (uint64_t)(W - 1) << 32 | (uint64_t)(H - 1) << 44;
    p.slot = slot;
    gs_picture(p);
    return p;
}

// ------------------------------------------------------------ one draw

struct Kind {                   // the registers, as the GS has them
    int picture = -1;           // of kPictures; -1: none, -2: `tex0`
    uint64_t tex0 = 0;
    int tfx = 0, tcc = 1;
    bool filter = false, uv = false, fog = false, gouraud = true;
    int wms = 0, wmt = 0, minu = 0, maxu = 0, minv = 0, maxv = 0;
    int blend = -1;             // A B C D as digits, such as 0101; -1: none
    int fix = 128;
    int atst = 1, aref = 0, afail = 0;
    int ztst = 1;
    bool zwrite = false;
    bool date = false, datm = false, pabe = false, fba = false;
    uint32_t mask = 0;
    uint32_t frame = FRAME, frame_psm = CT32;
    int bw = 8, depth_psm = Z24;
    int x0 = 0, y0 = 0, x1 = W - 1, y1 = H - 1;
    uint32_t fogcol = 0x604830;
    uint32_t most = 255;        // of the corners' alpha: 128 is one, and the game stays below it
};
struct Corner { float x, y; uint32_t z; float u, v, q; uint32_t rgba; int fog; };   // u, v in texels

static int g_su, g_sv;          // the texture's size

static void use(const Kind &k, int prim)
{
    gs_write(0x4C, (k.frame >> 5) | (uint64_t)k.bw << 16 | (uint64_t)k.frame_psm << 24 | (uint64_t)k.mask << 32);
    gs_write(0x4E, (DEPTH >> 5) | (uint64_t)(k.depth_psm & 15) << 24 | (uint64_t)!k.zwrite << 32);
    gs_write(0x40, (uint32_t)k.x0 | (uint64_t)k.x1 << 16 | (uint64_t)k.y0 << 32 | (uint64_t)k.y1 << 48);
    gs_write(0x18, two(1024 * 16, 1024 * 16));
    gs_write(0x3B, two(0x80, 0x80));
    gs_write(0x3D, k.fogcol);
    gs_write(0x46, 1);
    gs_write(0x49, k.pabe);
    gs_write(0x4A, k.fba);
    if (k.blend >= 0)
        gs_write(0x42, (uint64_t)(k.blend / 1000 | k.blend / 100 % 10 << 2 | k.blend / 10 % 10 << 4 | k.blend % 10 << 6) | (uint64_t)k.fix << 32);
    gs_write(0x47, (uint64_t)((k.atst != 1) | k.atst << 1 | k.aref << 4 | k.afail << 12 | (int)k.date << 14 | (int)k.datm << 15 | 1 << 16 | k.ztst << 17));
    if (k.picture != -1) {
        uint64_t tex0 = k.tex0;
        if (k.picture >= 0) {
            const Picture &p = kPictures[k.picture];
            tex0 = p.bp | (uint64_t)p.bw << 14 | (uint64_t)p.psm << 20 | (uint64_t)p.log2 << 26 | (uint64_t)p.log2 << 30
                 | (uint64_t)p.palette << 37 | (uint64_t)1 << 61;
        }
        g_su = 1 << (tex0 >> 26 & 15);
        g_sv = 1 << (tex0 >> 30 & 15);
        gs_write(0x06, tex0 | (uint64_t)k.tcc << 34 | (uint64_t)k.tfx << 35);
        gs_write(0x14, 1 | (uint64_t)k.filter << 5 | (uint64_t)k.filter << 6);
        gs_write(0x08, (uint64_t)k.wms | (uint64_t)k.wmt << 2 | (uint64_t)k.minu << 4 | (uint64_t)k.maxu << 14 | (uint64_t)k.minv << 24 | (uint64_t)k.maxv << 34);
    }
    gs_write(0x00, (uint64_t)(prim | (int)k.gouraud << 3 | (k.picture != -1) << 4 | (int)k.fog << 5 | (k.blend >= 0) << 6 | (int)k.uv << 8));
}
static void corner(const Kind &k, const Corner &c)
{
    if (k.uv) {
        gs_write(0x03, (uint64_t)(int)(c.u * 16) | (uint64_t)(int)(c.v * 16) << 16);
    } else {
        float st[2] = {c.u / (float)g_su * c.q, c.v / (float)g_sv * c.q};
        uint64_t both;
        memcpy(&both, st, 8);
        gs_write(0x02, both);
    }
    uint32_t q;
    memcpy(&q, &c.q, 4);
    gs_write(0x01, two(c.rgba, q));
    gs_write(0x0A, (uint64_t)c.fog << 56);
    const uint32_t x = (uint32_t)(1024 * 16 + (int)floorf(c.x * 16)), y = (uint32_t)(1024 * 16 + (int)floorf(c.y * 16));
    gs_write(0x05, two(x | y << 16, c.z));
}
static void shape(const Kind &k, int prim, const Corner *c, int n)
{
    use(k, prim);
    for (int i = 0; i < n; i++)
        corner(k, c[i]);
}
// Strips and fans as they come in the GIF's packets, all their corners at once (gs_corners). `skips`: a bit for each corner
// that ends no triangle.
static void packed(const Kind &k, int prim, const Corner *c, uint32_t n, uint32_t skips)
{
    use(k, prim);
    std::vector<uint32_t> p;
    for (uint32_t i = 0; i < n; i++) {
        const float st[3] = {c[i].u / (float)g_su * c[i].q, c[i].v / (float)g_sv * c[i].q, c[i].q};
        uint32_t w[16] = {0, 0, 0, (uint32_t)c[i].fog << 4};
        memcpy(w + 4, st, 12);
        for (int b = 0; b < 4; b++)
            w[8 + b] = c[i].rgba >> 8 * b & 255;
        w[12] = (uint32_t)(1024 * 16 + (int)floorf(c[i].x * 16));
        w[13] = (uint32_t)(1024 * 16 + (int)floorf(c[i].y * 16));
        w[14] = c[i].z;
        w[15] = (skips >> i & 1) << 15;
        p.insert(p.end(), w, w + 16);
    }
    if (gs_corners(p.data(), n, 4, true, false))
        return;
    for (uint32_t i = 0; i < n; i++) {
        gs_write(0x02, two(p[16 * i + 4], p[16 * i + 5]));
        gs_write(0x01, two(c[i].rgba, p[16 * i + 6]));
        gs_write(0x0A, (uint64_t)c[i].fog << 56);
        gs_write(skips >> i & 1 ? 0x0D : 0x05, two(p[16 * i + 12] | p[16 * i + 13] << 16, c[i].z));
    }
}
static void rectangle(const Kind &k, float x0, float y0, float x1, float y1, uint32_t rgba, uint32_t z = 0, float u1 = 0, float v1 = 0)
{
    const Corner c[2] = {{x0, y0, z, 0, 0, 1, rgba, 255}, {x1, y1, z, u1, v1, 1, rgba, 255}};
    shape(k, 6, c, 2);
}

// The frame and the depth before each list: a smooth ground with an alpha of its own.
static void ground(int depth_psm = Z24)
{
    Kind k;
    k.depth_psm = depth_psm;
    k.zwrite = true;
    k.mask = 0;
    const Corner c[4] = {{0, 0, 0, 0, 0, 1, 0x20402010, 0}, {W, 0, 0, 0, 0, 1, 0x60105090, 0}, {0, H, 0, 0, 0, 1, 0xA0808020, 0}, {W, H, 0, 0, 0, 1, 0xF0C0A0B0, 0}};
    shape(k, 4, c, 4);
}

static Corner any(Random &r, float size, float x, float y, const Kind &k)
{
    Corner c;
    c.x = x + ((float)r.below(4096) / 4096.0f - 0.5f) * size;
    c.y = y + ((float)r.below(4096) / 4096.0f - 0.5f) * size;
    c.z = r.below(k.depth_psm == Z16S ? 65536 : 1 << 24);
    c.q = 0.3f + (float)r.below(1000) / 700.0f;
    c.u = (float)r.below(4096) / 16.0f;
    c.v = (float)r.below(4096) / 16.0f;
    c.rgba = r.bits();
    c.rgba = (c.rgba & 0xFFFFFF) | (c.rgba >> 24) * (k.most + 1) / 256 << 24;
    c.fog = (int)r.below(256);
    return c;
}
// `count` triangles of one kind anywhere, some of them large.
static void triangles(const Kind &k, uint32_t seed, int count)
{
    Random r(seed);
    for (int n = 0; n < count; n++) {
        const float x = (float)r.below(W), y = (float)r.below(H), size = n % 4 ? 120.0f : 500.0f;
        Corner c[3];
        for (Corner &p : c)
            p = any(r, size, x, y, k);
        shape(k, 3, c, 3);
    }
}
static void sprites(const Kind &k, uint32_t seed, int count)
{
    Random r(seed);
    for (int n = 0; n < count; n++) {
        const float x = (float)r.below(W), y = (float)r.below(H);
        Corner c[2] = {any(r, 160, x, y, k), any(r, 160, x, y, k)};
        c[1].q = c[0].q = 1;
        shape(k, 6, c, 2);
    }
}

// ------------------------------------------------------------ the lists

static void list_flat() { Kind k; k.gouraud = false; ground(); triangles(k, 11, 60); }
static void list_gouraud() { Kind k; ground(); triangles(k, 12, 60); }
static void list_sprites() { Kind k; ground(); sprites(k, 13, 80); }
static void list_lines()
{
    Kind k;
    ground();
    Random r(14);
    for (int n = 0; n < 80; n++) {
        const Corner c[2] = {any(r, 300, (float)r.below(W), (float)r.below(H), k), any(r, 300, (float)r.below(W), (float)r.below(H), k)};
        shape(k, 1, c, 2);
    }
}
static void list_masks()
{
    ground();
    static const uint32_t masks[] = {0xFF000000, 0x00FFFFFF, 0x000000FF, 0xFF00FF00, 0};
    for (int n = 0; n < 5; n++) {
        Kind k;
        k.mask = masks[n];
        triangles(k, 15 + (uint32_t)n, 12);
        k.mask = 0;
        k.frame_psm = CT24;
        triangles(k, 25 + (uint32_t)n, 4);
    }
}
static void list_scissor()
{
    ground();
    Random r(16);
    for (int n = 0; n < 12; n++) {
        Kind k;
        k.x0 = (int)r.below(300); k.x1 = k.x0 + (int)r.below(200);
        k.y0 = (int)r.below(300); k.y1 = k.y0 + (int)r.below(140);
        k.gouraud = n & 1;
        triangles(k, 160 + (uint32_t)n, 8);
        sprites(k, 260 + (uint32_t)n, 4);
    }
}
static void depths(int psm)
{
    ground(psm);
    for (int n = 0; n < 6; n++) {
        Kind k;
        k.depth_psm = psm;
        k.ztst = n == 3 ? 3 : n == 5 ? 1 : 2;
        k.zwrite = n != 2;
        triangles(k, 170 + (uint32_t)n, 12);
    }
}
static void list_depth() { depths(Z24); }
static void list_depth16() { depths(Z16S); }
static void same_plane(bool writes)     // the same wall twice, cut otherwise: decals, light over a floor
{
    ground(Z16S);
    Random r(18);
    for (int n = 0; n < 14; n++) {
        Kind k;
        k.depth_psm = Z16S;
        k.ztst = 2;
        k.zwrite = true;
        k.gouraud = false;
        const float x0 = (float)r.below(300), y0 = (float)r.below(250), w = 100 + (float)r.below(150), h = 80 + (float)r.below(110);
        const float z0 = 4000 + (float)r.below(30000), dx = (float)r.below(40), dy = (float)r.below(40);     // whole steps, so that the two have the same depths
        const auto at = [&](float x, float y, uint32_t c) {
            return Corner{x, y, (uint32_t)(z0 + (x - x0) * dx + (y - y0) * dy), 0, 0, 1, c, 0};
        };
        const uint32_t a = r.bits() | 0x80000000, b = r.bits() | 0x80000000;
        const Corner wall[4] = {at(x0, y0, a), at(x0 + w, y0, a), at(x0, y0 + h, a), at(x0 + w, y0 + h, a)};
        shape(k, 4, wall, 4);
        k.zwrite = writes;
        const Corner decal[3] = {at(x0 + 10, y0 + 8, b), at(x0 + w - 7, y0 + 21, b), at(x0 + floorf(w * 0.4f), y0 + h - 6, b)};
        shape(k, 3, decal, 3);
    }
}

static void list_same_plane() { same_plane(true); }
static void list_laid_on() { same_plane(false); }

static Kind textured(int picture, bool filter)
{
    Kind k;
    k.picture = picture;
    k.filter = filter;
    return k;
}
static void list_nearest()
{
    ground();
    for (int n = 0; n < 5; n++) {
        Kind k = textured(n, false);
        k.uv = n & 1;
        triangles(k, 200 + (uint32_t)n, 10);
        sprites(k, 210 + (uint32_t)n, 6);
    }
}
static void list_filter()
{
    ground();
    for (int n = 0; n < 5; n++) {
        Kind k = textured(n, true);
        k.uv = n & 1;
        triangles(k, 220 + (uint32_t)n, 10);
        sprites(k, 230 + (uint32_t)n, 6);
    }
}
static void list_functions()        // TFX and TCC
{
    ground();
    for (int n = 0; n < 8; n++) {
        Kind k = textured(n % 2 ? 2 : 4, false);
        k.tfx = n / 2;
        k.tcc = n < 4 ? n % 2 : 1 - n % 2;
        triangles(k, 240 + (uint32_t)n, 8);
    }
}
static void wraps(bool filter)
{
    ground();
    for (int n = 0; n < 9; n++) {
        Kind k = textured(n % 3 ? 2 : 0, filter);
        k.wms = n % 4;
        k.wmt = n / 2 % 4;
        k.minu = k.wms == 3 ? 31 : 20; k.maxu = k.wms == 3 ? 64 : 90;       // region repeat: a mask and what is added
        k.minv = k.wmt == 3 ? 15 : 9; k.maxv = k.wmt == 3 ? 32 : 77;
        triangles(k, 250 + (uint32_t)n, 8);
    }
}
static void list_wrap() { wraps(false); }
static void list_wrap_filter() { wraps(true); }
static void list_fog()
{
    ground();
    Kind k;
    k.fog = true;
    triangles(k, 270, 20);
    k = textured(0, true);
    k.fog = true;
    k.fogcol = 0x90A0B0;
    triangles(k, 271, 20);
}
static void strips(const Kind &k, uint32_t seed, int count)
{
    Random r(seed);
    for (int n = 0; n < count; n++) {
        Corner c[24];
        const uint32_t many = 3 + r.below(22), skips = 3 | (n % 3 ? r.bits() & r.bits() : 0);
        float x = (float)r.below(W), y = (float)r.below(H);
        for (Corner &p : c) {
            p = any(r, 110, x, y, k);
            x += (float)r.below(40) - 12;
            y += (float)r.below(30) - 14;
        }
        packed(k, n % 5 == 4 ? 5 : 4, c, many, skips);
    }
}
static void list_strips()
{
    ground();
    Kind k;
    k.ztst = 2;
    k.zwrite = true;
    strips(k, 280, 12);
    k.gouraud = false;
    strips(k, 281, 12);
    k = textured(0, true);
    k.fog = true;
    strips(k, 282, 12);
    k.x0 = 37; k.y0 = 51; k.x1 = 401; k.y1 = 333;               // cut by the scissor
    strips(k, 283, 12);
    k = textured(1, true);
    k.blend = 101;
    k.most = 128;
    strips(k, 284, 12);
    Random r(285);
    k = textured(0, false);
    for (int n = 0; n < 40; n++)                                // and among others in one draw
        if (n % 3) {
            Corner c[3];
            for (Corner &p : c)
                p = any(r, 90, 200, 200, k);
            shape(k, 3, c, 3);
        } else {
            strips(k, 286 + (uint32_t)n, 1);
        }
}
static void list_alpha_test()
{
    ground();
    for (int n = 0; n < 16; n++) {
        Kind k = textured(n % 2 ? 1 : 4, n % 3 == 0);
        k.atst = n % 8;
        k.aref = 40 + n * 4;
        k.afail = n / 4;
        k.ztst = 2;
        k.zwrite = true;
        triangles(k, 280 + (uint32_t)n, 5);
    }
}

// Every kind of alpha test, and what fails it, over textures that are all of one alpha, of two, or of many, with
// corners of one alpha or several, and blended or not: what gl_less takes out must not show.
static void list_tests()
{
    ground();
    Random r(610);
    for (int n = 0; n < 240; n++) {
        static const int pictures[] = {0, 1, 1, 4, 2, -1}, alphas[] = {128, 128, 128, 64, 0, 200, 255}, refs[] = {0, 1, 64, 127, 128, 129, 200, 255};
        static const int blends[] = {-1, 101, 101, 101, 121, 201, 2001}, fixes[] = {128, 0, 40};
        Kind k = textured(pictures[r.below(6)], r.below(3) == 0);
        k.uv = true;
        k.gouraud = r.below(3) == 0;
        k.atst = (int)r.below(8);
        k.afail = (int)r.below(4);
        k.aref = refs[r.below(8)];
        k.blend = blends[r.below(7)];
        k.fix = fixes[r.below(3)];
        k.tfx = r.below(4) ? 0 : (int)r.below(4);
        if (k.tfx == 2 && k.blend >= 0 && k.blend != 121)        // it adds two: over 128
            k.tfx = 3;
        k.tcc = r.below(4) != 0;
        k.ztst = r.below(4) ? 2 : 1;
        k.zwrite = r.below(3) != 0;
        k.mask = r.below(4) ? 0 : r.below(2) ? 0xFF000000 : 0x00FFFFFF;
        const float x = (float)r.below(W - 100), y = (float)r.below(H - 100), w = (float)(20 + r.below(120)), h = (float)(20 + r.below(120));
        const uint32_t z = r.below(1 << 24), alpha = (uint32_t)alphas[k.blend < 0 || k.blend == 121 ? r.below(7) : r.below(5)];
        Corner c[4];
        for (int m = 0; m < 4; m++) {
            c[m] = any(r, 0, x, y, k);
            c[m].x = x + (m & 1 ? w : 0);
            c[m].y = y + (m & 2 ? h : 0);
            const float in = k.filter ? 0.71875f : 0.5f;                     // no whole numbers: which texel it is, is not what is tried here
            c[m].u = in + (m & 1 ? w : 0);
            c[m].v = in + (m & 2 ? h : 0);
            c[m].z = z;
            c[m].q = 1;
            if (k.blend == 101 || k.blend == 201 || k.blend == 2001)      // over 128: list_over_one
                c[m].rgba = (c[m].rgba & 0xFFFFFF) | (c[m].rgba >> 25) << 24;
            if (!k.gouraud || r.below(2))
                c[m].rgba = (c[m].rgba & 0xFFFFFF) | alpha << 24;
        }
        shape(k, 4, c, 4);
    }
}

static void blends(const int *modes, int count, uint32_t seed, uint32_t most = 128)
{
    ground();
    for (int n = 0; n < count; n++) {
        Kind k = textured(n % 2 ? 4 : -1, true);
        k.blend = modes[n];
        k.most = most;
        k.fix = 30 + n * 37 % 90;
        k.mask = n % 3 == 1 ? 0xFF000000 : 0;
        k.ztst = n % 3 == 2 ? 2 : 1;
        k.zwrite = n % 5 == 2;
        triangles(k, seed + (uint32_t)n, 6);
        sprites(k, seed + 100 + (uint32_t)n, 3);
    }
}
// (A - B) * C + D: 0 the source, 1 the picture, 2 nothing; C: 0 its alpha, 1 the picture's, 2 FIX.
static void list_glass() { static const int m[] = {101, 121, 201, 221, 2001, 101, 2021}; blends(m, 7, 300); }
static void list_glow() { static const int m[] = {201, 221, 202, 222, 1202, 1222, 2101}; blends(m, 7, 320); }
static void list_dark() { static const int m[] = {2001, 2021, 1200, 1220, 2101, 2121, 1001, 1020}; blends(m, 8, 340); }
static void list_over_one() { static const int m[] = {101, 201, 2001, 1200, 202, 1202}; blends(m, 6, 350, 255); }     // factors above 128
static void list_picture_alpha() { static const int m[] = {111, 211, 2011, 1010, 212}; blends(m, 5, 360); }
static void list_tests_of_the_picture()
{
    ground();
    for (int n = 0; n < 6; n++) {
        Kind k;
        k.date = n < 4;
        k.datm = n & 1;
        k.pabe = n >= 3;
        k.fba = n == 5 || n == 1;
        k.blend = n >= 2 ? 101 : -1;
        triangles(k, 380 + (uint32_t)n, 5);
    }
}
static void list_targets()          // the focus: the picture into a small one, and back over it
{
    ground();
    triangles(textured(0, true), 400, 20);
    for (int n = 0; n < 3; n++) {
        Kind k;
        k.frame = SMALL;
        k.bw = 4;
        k.x1 = k.y1 = 255;
        k.picture = -2;
        k.tex0 = FRAME | (uint64_t)8 << 14 | (uint64_t)CT24 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
        k.filter = true;
        k.wms = k.wmt = 1;
        rectangle(k, 0, 0, 256, 256, 0x80808080, 0, 512, 448);
        k = Kind();
        k.picture = -2;
        k.tex0 = SMALL | (uint64_t)4 << 14 | (uint64_t)CT32 << 20 | (uint64_t)8 << 26 | (uint64_t)8 << 30;
        k.filter = true;
        k.wms = k.wmt = 1;
        k.blend = 101;
        rectangle(k, 100 + (float)n * 40, 40, 420, 400 - (float)n * 30, 0x40808080, 0, 256, 256);
    }
}
static void list_itself()           // a target read while it is drawn
{
    ground();
    triangles(textured(2, false), 410, 20);
    Kind k;
    k.picture = -2;
    k.tex0 = FRAME | (uint64_t)8 << 14 | (uint64_t)CT32 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
    k.wms = k.wmt = 1;
    rectangle(k, 0, 0, W, H, 0x80FFFFFF, 0, 500, 440);
}
static void list_by_hand()          // transfers between draws: in, and out and in again elsewhere
{
    ground();
    triangles(textured(0, true), 420, 16);
    static std::vector<uint32_t> part(128 * 96);
    get_image(FRAME, 8, CT32, 128, 96, part.data(), 128 * 96 * 4);
    for (uint32_t &p : part)
        p ^= 0x00FFFFFF;
    put_image(FRAME, 8, CT32, 128, 96, part.data(), 128 * 96 * 4);
    Kind k;
    k.blend = 101;
    k.most = 128;
    triangles(k, 421, 16);
}
static void list_sixteen()          // what the card leaves to the processor, in the middle of the rest
{
    ground();
    triangles(textured(0, true), 430, 12);
    Kind k;
    k.mask = 0x00000F0F;
    triangles(k, 431, 6);
    triangles(textured(4, true), 432, 12);
}

// The same state again and again, and between two of them what makes it another draw after all: a new
// palette or new texels in the same place, a palette that something else has loaded, an area to draw in.
static void list_again()
{
    ground();
    Random r(77);
    uint32_t words[256];
    for (uint32_t &w : words)
        w = 0x80406080;
    put_image(kPictures[0].palette, 1, CT32, 16, 16, words, 1024);
    put_image(kPictures[1].palette, 1, CT32, 8, 2, words + 1, 64);
    int picture = 0;
    for (int n = 0; n < 160; n++) {
        const uint32_t what = r.below(8);
        if (what == 0)
            picture = (int)r.below(3);
        if (what == 1 || what == 2) {           // colours, or leaves
            const uint32_t all = what == 1 ? r.bits() | 0x80000000 : r.below(16) * 0x11111111;
            for (uint32_t &w : words)           // all alike: which texel a pixel takes is not what is tried here
                w = all;
            if (what == 1)
                put_image(kPictures[picture & 1].palette, 1, CT32, picture & 1 ? 8 : 16, picture & 1 ? 2 : 16, words, picture & 1 ? 64 : 1024);
            else
                put_image(kPictures[1].bp, 2, T4, 64, 32, words, 1024);
        }
        if (what == 3) {                        // the other context loads the other palette
            const Picture &p = kPictures[picture ^ 1];
            gs_write(0x07, p.bp | (uint64_t)p.bw << 14 | (uint64_t)p.psm << 20 | (uint64_t)p.log2 << 26 | (uint64_t)p.log2 << 30 | (uint64_t)p.palette << 37 | (uint64_t)1 << 61);
        }
        Kind k = textured(picture, false);
        if (what == 4)
            k.x1 = 100 + (int)r.below(400);
        if (r.below(2))
            gs_write(0x3F, 0);
        triangles(k, 700 + (uint32_t)n, 1 + (int)r.below(3));
    }
    // A texture that takes the palette that is there, whoever loaded it.
    const auto tex0 = [](int n, uint64_t load) {
        const Picture &p = kPictures[n];
        return p.bp | (uint64_t)p.bw << 14 | (uint64_t)p.psm << 20 | (uint64_t)p.log2 << 26 | (uint64_t)p.log2 << 30 | (uint64_t)p.palette << 37 | load << 61;
    };
    Kind k = textured(-2, false);
    k.tex0 = tex0(0, 0);
    for (int n = 0; n < 6; n++) {
        gs_write(n & 1 ? 0x07 : 0x06, tex0(n & 1, 1));
        triangles(k, 900 + (uint32_t)n, 3);
    }
    textures();
}

// A room with a camera, as a game draws one: floor, walls, crates, leaves, a
// shadow, a glow, fog, and a darker frame around it.
static void list_room()
{
    static const int psm = Z16S;
    ground(psm);
    const float angle = 0.35f, cs = cosf(angle), sn = sinf(angle);
    const auto at = [&](float x, float y, float z, float u, float v, uint32_t c) {
        const float rx = x * cs - z * sn, rz = x * sn + z * cs + 420, w = 1.0f / rz;
        Corner o;
        o.x = W / 2 + rx * 400 * w;
        o.y = H / 2 - 40 + (y + 60) * 400 * w;
        o.z = (uint32_t)std::max(0.0f, std::min(65535.0f, 6000000.0f * w));
        o.q = w * 100;
        o.u = u;
        o.v = v;
        o.rgba = c;
        o.fog = (int)std::max(0.0f, std::min(255.0f, 330 - rz * 0.35f));
        return o;
    };
    Kind k = textured(0, true);
    k.depth_psm = psm;
    k.ztst = 2;
    k.zwrite = true;
    k.fog = true;
    k.atst = 6;
    k.blend = 101;
    // Three sides in small squares, lit from the middle.
    const auto light = [](float x, float y, float z) {
        const float d = 1 / (1 + (x * x + y * y + z * z) * 0.00002f);
        const uint32_t l = (uint32_t)(30 + 110 * d);
        return 0x80000000 | l | l * 9 / 10 << 8 | l * 7 / 10 << 16;
    };
    for (int a = -6; a < 6; a++)
        for (int b = -5; b < 6; b++) {
            const float s = 50;
            Corner f[4], w[4], v[4];
            for (int n = 0; n < 4; n++) {
                const float p = (float)(a + (n & 1)) * s, q = (float)(b + (n >> 1)) * s;
                f[n] = at(p, 60, q, p, q, light(p, 60, q));
                w[n] = at(p, 60 - (q + 250) * 0.6f, 300, p, q, light(p, q - 60, 300));
                v[n] = at(-300, 60 - (q + 250) * 0.6f, p, p, q, light(-300, q - 60, p));
            }
            shape(k, 4, f, 4);
            shape(k, 4, w, 4);
            shape(k, 4, v, 4);
        }
    Random r(500);
    k.picture = 4;
    for (int n = 0; n < 10; n++) {      // crates
        const float x = (float)r.below(400) - 200, z = (float)r.below(400) - 200, s = 15 + (float)r.below(30);
        for (int side = 0; side < 5; side++) {
            Corner c[4];
            for (int m = 0; m < 4; m++) {
                const float p = m & 1 ? s : -s, q = m >> 1 ? s : -s;
                c[m] = side == 0 ? at(x + p, 60 - 2 * s, z + q, (p + s) * 2, (q + s) * 2, 0x80909090)
                     : side < 3 ? at(x + p, 60 - s + q, z + (side == 1 ? s : -s), (p + s) * 2, (q + s) * 2, 0x80606870)
                                : at(x + (side == 3 ? s : -s), 60 - s + q, z + p, (p + s) * 2, (q + s) * 2, 0x80788060);
            }
            shape(k, 4, c, 4);
        }
    }
    k.picture = 1;                      // leaves: cut out, both sides
    k.aref = 64;
    for (int n = 0; n < 12; n++) {
        const float x = (float)r.below(500) - 250, z = (float)r.below(500) - 250;
        const Corner c[4] = {at(x - 40, -40, z, 0, 0, 0x80808080), at(x + 40, -40, z + 20, 64, 0, 0x80808080), at(x - 40, 60, z, 0, 64, 0x80505050),
                             at(x + 40, 60, z + 20, 64, 64, 0x80505050)};
        shape(k, 4, c, 4);
    }
    k = textured(4, true);              // a shadow on the floor, in its plane
    k.depth_psm = psm;
    k.ztst = 2;
    k.blend = 2001;
    k.aref = 0;
    const Corner s[4] = {at(-90, 60, -70, 0, 0, 0x60FFFFFF), at(60, 60, -90, 255, 0, 0x60FFFFFF), at(-70, 60, 60, 0, 255, 0x60FFFFFF), at(80, 60, 40, 255, 255, 0x60FFFFFF)};
    shape(k, 4, s, 4);
    k.blend = 201;                      // a glow
    const Corner l = at(40, -60, 0, 0, 0, 0);
    Corner g[2] = {l, l};
    g[0].x -= 60; g[0].y -= 60; g[1].x += 60; g[1].y += 60;
    g[0].u = g[0].v = 0; g[1].u = g[1].v = 255;
    g[0].rgba = g[1].rgba = 0x50A0C0FF;
    g[0].q = g[1].q = 1;
    shape(k, 6, g, 2);
    k = Kind();                         // the frame
    k.blend = 101;
    rectangle(k, 0, 0, W, 40, 0x60000000);
    rectangle(k, 0, H - 40, W, H, 0x60000000);
}

// A film as the game shows one: the frame and its depth cleared, the film's picture put in by a
// transfer, darkened by a black one with an alpha, then the frame laid on itself a little brighter.
static void film(bool sent)
{
    static std::vector<uint32_t> words(16 * 336);
    std::shared_ptr<FilmPicture> known;         // `sent`: the port knows whose the columns are (picture.h), and each picture comes twice
    for (int again = 0; again < 7; again++) {
        const uint32_t frame = again & 1 ? SMALL : FRAME;
        Kind k;
        k.zwrite = true;
        k.depth_psm = Z16S;         // the depths below are beyond it, as in the game
        k.frame = frame;
        k.gouraud = false;
        rectangle(k, 0, 0, W, H, 0);
        if (sent && again % 2 == 0) {
            static uint32_t number = 0;
            known = std::make_shared<FilmPicture>();    // the last one still waits in memory, and goes with that
            known->shape(W / 16, 336, ++number);
            for (uint32_t c = 0; c < W * 336; c++) {
                const uint32_t x = c / (16 * 336) * 16 + c % 16, y = c / 16 % 336;
                known->pixels[c] = 0x80000000 | (x + (uint32_t)again * 40) / 4 % 128 | (y / 2) << 8 | ((x + y) / 8 & 127) << 16;
            }
        }
        for (uint32_t x = 0; x < W && sent; x += 16) {
            const PictureRef column(known, &known->columns[x / 16]);
            gs_write(0x50, (uint64_t)(frame + 512) << 32 | (uint64_t)8 << 48 | (uint64_t)CT32 << 56);       // 64 rows down
            gs_write(0x51, (uint64_t)x << 32);
            gs_write(0x52, two(16, 336));
            gs_write(0x53, 0);
            gs_image((const uint64_t *)column->data(), 16 * 336 * 4 / 8, &column);
        }
        for (uint32_t x = 0; x < W && !sent; x += 16) {     // in columns, as the film's decoder gives it
            for (uint32_t y = 0; y < 336; y++)
                for (uint32_t c = 0; c < 16; c++)
                    words[y * 16 + c] = 0x80000000 | (x + c) / 4 | (y / 2) << 8 | ((x + c + y) / 8 & 127) << 16;
            gs_write(0x50, (uint64_t)frame << 32 | (uint64_t)8 << 48 | (uint64_t)CT32 << 56);
            gs_write(0x51, (uint64_t)x << 32 | (uint64_t)56 << 48);
            gs_write(0x52, two(16, 336));
            gs_write(0x53, 0);
            gs_image((const uint64_t *)words.data(), 16 * 336 * 4 / 8);
        }
        k.ztst = 2;
        k.atst = 6;
        k.blend = 101;
        rectangle(k, 0, 0, W, H, 0x40000000, 524288);
        k.picture = -2;
        k.tex0 = frame | (uint64_t)8 << 14 | (uint64_t)CT32 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
        k.filter = k.uv = true;
        const Corner c[2] = {{0, 0, 524288, 0.5f, 0.4375f, 1, 0x80989898, 255}, {W, H, 524288, 512.5f, 448.4375f, 1, 0x80989898, 255}};
        shape(k, 6, c, 2);
        shown(again % 4, frame);
    }
}

static void list_film() { film(false); }
static void list_film_sent() { film(true); }

// Parts of a picture that come from memory while the card has the rest: whether each is
// where it belongs, and whether what is around it is still the card's.
static void list_film_parts()
{
    static std::vector<uint32_t> words(W * H);
    const auto put = [](int x0, int y0, int w, int h, uint32_t tint, uint32_t bp = FRAME, uint32_t bw = 8) {
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                words[(size_t)(y * w + x)] = 0x80000000 | tint | (uint32_t)((x + x0) / 2) | (uint32_t)((y + y0) / 2) << 8;
        gs_write(0x50, (uint64_t)bp << 32 | (uint64_t)bw << 48 | (uint64_t)CT32 << 56);
        gs_write(0x51, (uint64_t)x0 << 32 | (uint64_t)y0 << 48);
        gs_write(0x52, two((uint32_t)w, (uint32_t)h));
        gs_write(0x53, 0);
        gs_image((const uint64_t *)words.data(), (uint32_t)(w * h / 2));
    };
    Kind thin;
    thin.blend = 101;
    thin.most = 60;
    ground();
    triangles(Kind(), 91, 20);
    put(40, 10, 100, 60, 0x400000);             // one, then a draw over it
    triangles(thin, 92, 6);
    put(150, 10, 32, 60, 0x600000);             // three that join, across and down, and one inside them
    put(182, 10, 34, 60, 0x700000);
    put(150, 70, 66, 20, 0x800000);
    put(160, 20, 8, 8, 0xFF0000);
    triangles(thin, 93, 6);
    put(240, 16, 64, 64, 0x300000);             // two that do not
    put(320, 100, 64, 64, 0x500000);
    triangles(thin, 94, 6);
    put(0, 0, 128, 100, 0x200000, FRAME + 8 * 32 * 6);      // from a later row of pages on: row 192
    sprites(thin, 95, 4);
    put(2, 300, 60, 30, 0x900000);              // memory is asked for the whole at once
    get_image(FRAME, 8, CT32, W, 330, words.data(), W * 330 * 4);
    put(200, 200, 64, 64, 0xA00000);            // half of a picture of another width, in the same place
    put(64, 40, 64, 8, 0xB00000, FRAME, 4);
    triangles(thin, 96, 4);
    put(400, 300, 50, 50, 0xC00000);            // a transfer from it, and the frame as a texture
    Kind k = textured(-2, true);
    k.tex0 = FRAME | (uint64_t)8 << 14 | (uint64_t)CT32 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
    k.uv = true;
    k.frame = SMALL;
    rectangle(k, 0, 0, W, H, 0x80808080, 0, W, H);
    put(300, 380, 100, 40, 0xD00000);           // the window asks
    shown(0);
    put(420, 380, 60, 40, 0xE00000);            // and the list ends
}

// The game's film grain: noise, laid on thinly four times. What each rounds the wrong way adds up.
static void list_grain()
{
    ground();
    Kind k = textured(3, true);
    k.uv = true;
    k.fix = 15;
    k.atst = 0;                         // as the game has it: none passes, and what fails writes all but the depth
    k.afail = 1;
    for (int n = 0; n < 4; n++) {
        k.blend = n & 1 ? 1021 : 121;
        const float u = (float)(n * 7 % 60), v = (float)(n * 11 % 60);
        const Corner c[2] = {{0, 0, 0, u, v, 1, 0x3F202020, 255}, {W, H, 0, u + 150, v + 170, 1, 0x3F202020, 255}};
        shape(k, 6, c, 2);
    }
}

// Depths beyond the largest one a buffer of 16 bits holds: they count as that one.
static void list_beyond()
{
    ground(Z16S);
    for (const bool write : {true, false}) {
        Kind k = textured(0, true);
        k.depth_psm = Z16S;
        k.ztst = 2;
        k.zwrite = write;
        Random r(write ? 450 : 451);
        for (int n = 0; n < 60; n++) {
            const float x = (float)r.below(W), y = (float)r.below(H);
            Corner c[3];
            for (Corner &one : c) {
                one = any(r, 200, x, y, k);
                one.z = n % 3 ? r.below(1 << 17) : 60000 + r.below(1 << 20);
            }
            shape(k, 3, c, 3);
        }
    }
}

// A target is read (by a draw on itself), drawn again, and then read elsewhere: what came last must be there.
static void list_seen_again()
{
    ground();
    Kind k;
    k.frame = SMALL;
    k.gouraud = false;
    k.zwrite = true;
    rectangle(k, 0, 0, W, H, 0x80402010);
    for (int n = 0; n < 3; n++) {
        Kind i;
        i.picture = -2;
        i.tex0 = SMALL | (uint64_t)8 << 14 | (uint64_t)CT32 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
        i.frame = SMALL;
        i.uv = true;
        const Corner c[2] = {{0, 0, 0, 0, 0, 1, 0x80A0A0A0, 255}, {W, H, 0, W, H, 1, 0x80A0A0A0, 255}};
        shape(i, 6, c, 2);                  // brighter
        k.blend = 101;
        rectangle(k, 40 + (float)n * 100, 60, 120 + (float)n * 100, 300, 0x60F0C020);
        i.frame = FRAME;                    // and seen
        const Corner d[2] = {{0, (float)n * 140, 0, 0, 0, 1, 0x80808080, 255}, {W, (float)n * 140 + 130, 0, W, H, 1, 0x80808080, 255}};
        shape(i, 6, d, 2);
    }
}

// On a Vita a glass takes a pass of its own for the alpha it leaves, and that goes when nobody
// reads it before it is written again (host/gsgl_alpha.h). Here somebody does, in each way
// there is, and then all of it is written again: only the colours tell.
static void glass(uint32_t frame, uint32_t seed, int depth_psm = Z24, uint32_t most = 128)
{
    Kind k;
    k.depth_psm = depth_psm;
    k.frame = frame;
    k.gouraud = false;
    rectangle(k, 0, 0, W, H, 0x20304050);
    k.fix = 80;
    k.gouraud = true;
    Random r(seed);
    for (int n = 0; n < 24; n++) {
        const float x = (float)r.below(W), y = (float)r.below(H);
        Corner c[3];
        for (Corner &p : c) {
            p = any(r, 300, x, y, k);
            p.rgba = (p.rgba & 0xFFFFFF) | r.below(1 + (n & 1 ? most : 128)) << 24;
        }
        k.blend = n & 1 ? 121 : 101;
        shape(k, 3, c, 3);
    }
}
static void new_alpha(uint32_t frame, float x1 = W, float y1 = H)
{
    Kind k;
    k.frame = frame;
    k.gouraud = false;
    k.mask = 0x00FFFFFF;
    rectangle(k, 0, 0, x1, y1, 0x50000000);
}
static uint64_t picture_at(uint32_t bp) { return bp | (uint64_t)8 << 14 | (uint64_t)CT32 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30; }
static void list_alpha_factor()
{
    glass(FRAME, 470);
    Kind k;
    k.blend = 111;
    rectangle(k, 0, 0, W, H, 0x80F02060);
    new_alpha(FRAME);
}
static void list_alpha_date()
{
    glass(FRAME, 471, Z24, 255);
    Kind k;
    k.date = k.datm = true;
    k.mask = 0xFF000000;
    rectangle(k, 0, 0, W, H, 0x80F02060);
    new_alpha(FRAME);
}
static void list_alpha_texture()        // of another target, and by the alpha test
{
    ground();
    for (int n = 0; n < 2; n++) {
        glass(SMALL, 472 + (uint32_t)n);
        Kind k;
        k.picture = -2;
        k.tex0 = picture_at(SMALL);
        k.uv = true;
        k.gouraud = false;
        k.mask = 0xFF000000;
        if (n) {
            k.atst = 5;
            k.aref = 64;
        } else {
            k.blend = 101;
        }
        rectangle(k, n ? 260.0f : 0.0f, 0, n ? 510.0f : 250.0f, H, 0x80808080, 0, 250, H);
        new_alpha(SMALL);
    }
}
static void list_alpha_itself()
{
    glass(FRAME, 474);
    Kind k;
    k.picture = -2;
    k.tex0 = picture_at(FRAME);
    k.uv = true;
    k.gouraud = false;
    k.blend = 101;
    rectangle(k, 0, 0, W, H, 0x80208040, 0, W, H);
    new_alpha(FRAME);
}
static void list_alpha_memory()         // the processor takes it, and shows it elsewhere
{
    static std::vector<uint32_t> taken(W * H);
    ground();
    glass(SMALL, 475);
    get_image(SMALL, 8, CT32, W, 200, taken.data(), W * 200 * 4);
    new_alpha(SMALL);
    for (size_t k = 0; k < W * 200; k++)
        taken[k] = 0x80000000 | (taken[k] >> 24) * 0x010101;
    put_image(FRAME, 8, CT32, W, 200, taken.data(), W * 200 * 4);
}
// Written again, but not all of it: what is left has the glass's. Nor by what stays behind something.
static void list_alpha_part() { glass(FRAME, 476); new_alpha(FRAME, 300); }
static void list_alpha_behind()
{
    ground();                           // the depth has to be with the card before
    glass(FRAME, 477);
    Kind k;
    k.zwrite = true;
    k.mask = 0xFFFFFFFF;
    rectangle(k, 0, 0, W, H, 0, 100);
    rectangle(k, 100, 100, 400, 300, 0, 5000);
    k.zwrite = false;
    k.mask = 0x00FFFFFF;
    k.ztst = 2;
    rectangle(k, 0, 0, W, H, 0x50000000, 1000);
}
static void list_alpha_tested()         // nor by leaves
{
    glass(FRAME, 478);
    Kind k;
    k.picture = 1;
    k.atst = 6;
    k.mask = 0x00FFFFFF;
    k.uv = true;
    k.gouraud = false;
    rectangle(k, 0, 0, W, H, 0x50808080, 0, W, H);
}
// And here nobody does: as a picture of the game's ends, with the grain, in strips and at a
// depth beyond the largest. Every pass before those can go.
static void list_alpha_nobody()
{
    ground(Z16S);                       // it brings the depth to the card, which is one of the things that settle it
    glass(FRAME, 479, Z16S);
    Kind k;
    k.depth_psm = Z16S;
    k.picture = -2;
    k.tex0 = picture_at(FRAME);
    k.tcc = 0;                          // its colours only
    k.uv = true;
    k.gouraud = false;
    k.mask = 0xFF000000;
    rectangle(k, 100, 100, 300, 300, 0x80606060, 0, 200, 200);
    k = Kind();
    k.gouraud = false;
    k.ztst = 2;
    k.depth_psm = Z16S;
    k.blend = 121;
    k.fix = 15;
    k.atst = 0;
    k.afail = 1;
    use(k, 6);
    for (int x = 0; x < W; x += 64) {
        corner(k, {(float)x, 0, 524288, 0, 0, 1, 0x3F202020, 255});
        corner(k, {(float)x + 64, H, 524288, 0, 0, 1, 0x3F202020, 255});
    }
}

// The kinds of draws that the game's hill gave a Vita's chip the most work with (notes/VITA_GXM.md), over and over, for the
// instructions that `card` counts at its end. `picture`: 0 has no hole and no glass, 1 has holes, 4 is glass all over.
static void hill(int picture)
{
    ground(Z16S);
    const auto wall = [](Kind k, int count, uint32_t colour) {
        k.depth_psm = Z16S;
        k.ztst = 2;
        k.zwrite = true;
        const int aref = k.aref;
        for (int n = 0; n < count; n++) {
            k.aref = aref + (n & 1);    // a draw each: of one draw with two halves all of the first comes before the second, in the GS triangle by triangle
            const float x = (float)(n * 37 % 200), y = (float)(n * 23 % 100), q0 = 0.6f + (float)(n % 5) * 0.1f, q1 = q0 + 0.2f;
            const uint32_t z = 9000 + (uint32_t)n * 97;
            const int w = (1 << kPictures[k.picture].log2) - 1;
            Corner c[4] = {{x, y, z, 0.25f, 0.25f, q0, colour, 200}, {x + 300, y, z, (float)w, 0.25f, q0, colour + 0x000808, 220},
                           {x, y + 300, z + 50, 0.25f, (float)w, q1, colour + 0x080000, 140}, {x + 300, y + 300, z + 50, (float)w, (float)w, q1, colour, 180}};
            shape(k, 4, c, 4);
        }
    };
    Kind k = textured(picture, true);
    k.blend = 101;
    k.fog = true;
    k.atst = 5;
    k.aref = 64;
    k.afail = 1;
    wall(k, 10, 0x80605040);        // quick, fog, alpha test (AFAIL)
    k.filter = false;
    wall(k, 5, 0x80506050);         // and nearest
    k.filter = true;
    k.fog = false;
    k.wms = k.wmt = 2;              // a region
    k.minu = k.minv = 8;
    k.maxu = k.maxv = 40;
    wall(k, 3, 0x80505060);
    k = textured(picture, true);
    k.blend = 101;
    k.tcc = 0;                      // no alpha of its own
    k.atst = 6;
    k.fog = true;
    wall(k, 2, 0x80706050);
    k.fog = false;
    wall(k, 2, 0x40706050);
    k = Kind();                     // the picture laid over itself: a small target, and back over the whole
    k.frame = SMALL;
    k.picture = -2;
    k.tex0 = FRAME | (uint64_t)8 << 14 | (uint64_t)CT24 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
    k.filter = true;
    rectangle(k, 0, 0, W, H, 0x80808080, 0, W, H);
    k.frame = FRAME;
    k.tex0 = SMALL | (uint64_t)8 << 14 | (uint64_t)CT24 << 20 | (uint64_t)9 << 26 | (uint64_t)9 << 30;
    k.blend = 101;
    k.atst = 6;
    rectangle(k, 0, 0, W, 240, 0x40808080, 0, 511, 239);
}
static void list_hill() { hill(0); }
static void list_hill_holes() { hill(1); }
static void list_hill_glass() { hill(4); }

// A palette in a place that a target covers, below what is drawn of it at first; a texture of these colours is known by the
// palette's name, so its load still waits when the target is drawn over the palette, and the next one that uses the colours
// loads none. The load that waits must have what was there before, and no target needs to come back into memory for that.
static unsigned g_brought_back;
static void list_palette_under()
{
    enum { PALETTE = SMALL + 4 * 4 * 32 };          // row 128 of 256
    ground();
    const Picture &p = kPictures[0];
    const uint64_t tex0 = p.bp | (uint64_t)p.bw << 14 | (uint64_t)p.psm << 20 | (uint64_t)p.log2 << 26 | (uint64_t)p.log2 << 30 | (uint64_t)PALETTE << 37;
    Kind target;
    target.frame = SMALL;
    target.bw = 4;
    target.x1 = target.y1 = 255;
    rectangle(target, 0, 0, 256, 256, 0x80000000);
    Random r(78);
    unsigned before = 0;
    g_brought_back = 0;
    for (int n = 0; n < 6; n++) {
        uint32_t words[256];
        for (uint32_t &w : words)
            w = r.bits() | 0x80000000;
        put_image(PALETTE, 1, CT32, 16, 16, words, 1024);
        before = gl_counts().stores;
        const float x = 20 + (float)n * 80;
        Kind k = textured(-2, false);
        for (int twice = 0; twice < 2; twice++) {                       // the first gives the palette its name
            k.tex0 = tex0 | (uint64_t)1 << 61;
            rectangle(k, x, 20 + 80 * (float)twice, x + 64, 84 + 80 * (float)twice, 0x80808080, 0, 128, 128);
        }
        target.y1 = 63;
        rectangle(target, 0, 0, 256, 64, 0x80204060);                   // the target is drawn, but not there
        if (n & 1) {
            target.y1 = 255;
            rectangle(target, 0, 128, 256, 256, 0x800000FF);            // and now there
        }
        k.tex0 = tex0;                                                  // it loads nothing
        rectangle(k, x, 220, x + 64, 284, 0x80808080, 0, 128, 128);
        g_brought_back += gl_counts().stores - before;
    }
    textures();
}

struct List {
    const char *name;
    void (*draw)();
    int depth_psm;
    // What may differ by more than 2, in thousandths of the frame's pixels, with
    // the filter of the GS and with the card's own.
    int bound, bound_fast;
};
// Half as much again as what OpenGL (Mesa's llvmpipe) and Vita3K gave on 2026-12-28.
static const List kLists[] = {
    {"flat", list_flat, Z24, 3, 3}, {"gouraud", list_gouraud, Z24, 3, 3}, {"sprites", list_sprites, Z24, 0, 0},
    {"lines", list_lines, Z24, 0, 0}, {"masks", list_masks, Z24, 3, 3}, {"scissor", list_scissor, Z24, 3, 3},
    {"depth", list_depth, Z24, 11, 11}, {"depth16", list_depth16, Z16S, 11, 11}, {"same-plane", list_same_plane, Z16S, 3, 3},
    {"laid-on", list_laid_on, Z16S, 3, 3},
    {"nearest", list_nearest, Z24, 42, 42}, {"filter", list_filter, Z24, 180, 240}, {"functions", list_functions, Z24, 20, 20},
    {"wrap", list_wrap, Z24, 20, 20}, {"wrap-filter", list_wrap_filter, Z24, 20, 24}, {"fog", list_fog, Z24, 24, 24}, {"strips", list_strips, Z24, 10, 45},
    {"alpha-test", list_alpha_test, Z24, 32, 36}, {"tests", list_tests, Z24, 20, 33}, {"glass", list_glass, Z24, 16, 16}, {"glow", list_glow, Z24, 5, 5},
    {"dark", list_dark, Z24, 24, 54}, {"over-one", list_over_one, Z24, 60, 160}, {"picture-alpha", list_picture_alpha, Z24, 6, 6},
    {"picture-tests", list_tests_of_the_picture, Z24, 5, 5}, {"targets", list_targets, Z24, 90, 200}, {"itself", list_itself, Z24, 20, 20},
    {"grain", list_grain, Z24, 140, 460}, {"film", list_film, Z16S, 24, 24}, {"film-sent", list_film_sent, Z16S, 24, 24}, {"film-parts", list_film_parts, Z24, 6, 6}, {"beyond", list_beyond, Z16S, 130, 175}, {"seen-again", list_seen_again, Z24, 5, 5},
    {"alpha-factor", list_alpha_factor, Z24, 3, 3}, {"alpha-date", list_alpha_date, Z24, 3, 3}, {"alpha-texture", list_alpha_texture, Z24, 6, 6},
    {"alpha-itself", list_alpha_itself, Z24, 7, 7}, {"alpha-memory", list_alpha_memory, Z24, 3, 3}, {"alpha-part", list_alpha_part, Z24, 3, 3},
    {"alpha-behind", list_alpha_behind, Z24, 3, 3}, {"alpha-tested", list_alpha_tested, Z24, 3, 3}, {"alpha-nobody", list_alpha_nobody, Z16S, 3, 3},
    {"by-hand", list_by_hand, Z24, 24, 35}, {"again", list_again, Z24, 8, 18}, {"palette-under", list_palette_under, Z24, 3, 3}, {"left-over", list_sixteen, Z24, 26, 40}, {"room", list_room, Z16S, 48, 80},
    {"hill", list_hill, Z16S, 20, 80}, {"hill-holes", list_hill_holes, Z16S, 20, 160}, {"hill-glass", list_hill_glass, Z16S, 20, 80}};

// ------------------------------------------------------------ comparing

struct Result { std::vector<uint32_t> frame = std::vector<uint32_t>(W * H), depth = std::vector<uint32_t>(W * H); double ms = 0; };
static void run(const List &l, Result &out)
{
    gs_reset();
    shown();                        // the option may have changed
    textures();
    const auto start = std::chrono::steady_clock::now();
    l.draw();
    shown();                        // waits for all of it
    out.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    get_image(FRAME, 8, CT32, W, H, out.frame.data(), W * H * 4);
    if (l.depth_psm == Z16S) {
        std::vector<uint16_t> half(W * H);
        get_image(DEPTH, 8, Z16S, W, H, half.data(), W * H * 2);
        for (int k = 0; k < W * H; k++)
            out.depth[(size_t)k] = half[(size_t)k];
    } else {
        std::vector<uint8_t> three(W * H * 3);
        get_image(DEPTH, 8, l.depth_psm, W, H, three.data(), W * H * 3);
        for (size_t k = 0; k < W * H; k++)
            out.depth[k] = three[3 * k] | (uint32_t)three[3 * k + 1] << 8 | (uint32_t)three[3 * k + 2] << 16;
    }
}
// How long it takes to put a film's picture, 32 columns of 16 x 336, into a texture, in some ways. The processor reads that
// memory very slowly and writes it as it can, which only a console tells. Each must leave the same there; false: one has not.
enum { ACROSS = W / 16, HIGH = 336 };
static void sixteen(uint32_t *to, const uint32_t *from)
{
#ifdef __ARM_NEON
    __builtin_prefetch(from + 64);
    __builtin_prefetch(from + 72);
    const uint32x4_t p0 = vld1q_u32(from), p1 = vld1q_u32(from + 4), p2 = vld1q_u32(from + 8), p3 = vld1q_u32(from + 12);
    vst1q_u32(to, p0);
    vst1q_u32(to + 4, p1);
    vst1q_u32(to + 8, p2);
    vst1q_u32(to + 12, p3);
#else
    memcpy(to, from, 64);
#endif
}
static void by_rows(uint32_t *to, const uint32_t *columns, int first, int last)
{
    for (int y = first; y < last; y++)
        for (int c = 0; c < ACROSS; c++, to += 16)
            sixteen(to, columns + 16 * (c * HIGH + y));
}
static void in_order(uint32_t *to, const uint32_t *from, size_t words)
{
    for (size_t k = 0; k < words; k += 16)
        sixteen(to + k, from + k);
}
static bool ways_to_texture(const char *name, uint32_t *to)
{
    enum { PICTURES = 4, TIMES = 12, SIZE = W * HIGH };         // more than the caches hold, as in a film
    static std::vector<uint32_t> pictures(PICTURES * SIZE), rows(SIZE + 16), want(SIZE);
    uint32_t *const ready = (uint32_t *)(((uintptr_t)rows.data() + 63) & ~(uintptr_t)63);
    alignas(64) static uint32_t strip[8 * W];
    Random r(7);
    for (uint32_t &p : pictures)
        p = r.bits();
    const auto now = [] { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); };
    static const char *const kWays[] = {"columns", "rows", "8 rows at a time", "rows elsewhere", "and the DMA"};
    std::string line;
    bool right = true;
    for (int way = 0; way < 5; way++) {
#ifndef __vita__
        if (way == 4)
            break;
#endif
        double least = 1e9, all = 0;
        for (int n = 0; n < TIMES; n++) {
            const uint32_t *const from = &pictures[(size_t)(n % PICTURES) * SIZE];
            if (way == 4)
                by_rows(ready, from, 0, HIGH);
            const double start = now();
            if (way == 0)
                film_rows(to, W, from, ACROSS, HIGH);
            else if (way == 1)
                by_rows(to, from, 0, HIGH);
            else if (way == 2)
                for (int y = 0; y < HIGH; y += 8) {
                    by_rows(strip, from, y, y + 8);
                    in_order(to + y * W, strip, 8 * W);
                }
            else if (way == 3)
                by_rows(ready, from, 0, HIGH);
#ifdef __vita__
            else
                right &= sceDmacMemcpy(to, ready, SIZE * 4) >= 0;
#endif
            const double ms = now() - start;
            least = std::min(least, ms);
            all += ms;
        }
        by_rows(want.data(), &pictures[(size_t)((TIMES - 1) % PICTURES) * SIZE], 0, HIGH);
        const bool same = !memcmp(way == 3 ? ready : to, want.data(), SIZE * 4);
        right &= same;
        char part[96];
        snprintf(part, sizeof part, "%s%s %.2f (least %.2f)%s", way ? ", " : "", kWays[way], all / TIMES, least, same ? "" : " WRONG");
        line += part;
        memset(to, 0, SIZE * 4);
    }
    tell("ms to put a film's picture into %s: %s", name, line.c_str());
    return right;
}
static bool ways_to_texture()
{
#ifdef __vita__
    static const struct { const char *name; SceKernelMemBlockType type; } kinds[] = {
        {"the chip's memory", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW}, {"the console's, uncached", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE}};
    bool right = true;
    for (const auto &k : kinds) {
        const SceUID id = sceKernelAllocMemBlock("ways", k.type, 1 << 20, nullptr);
        void *at = nullptr;
        if (id < 0 || sceKernelGetMemBlockBase(id, &at) < 0) {
            tell("no room for %s: %08X", k.name, (unsigned)id);
            continue;
        }
        right &= ways_to_texture(k.name, (uint32_t *)at);
        sceKernelFreeMemBlock(id);
    }
    return right;
#else
    static std::vector<uint32_t> at(W * HIGH);
    return ways_to_texture("ordinary memory", at.data());
#endif
}

static void write_bmp(const std::string &path, const std::vector<uint32_t> &p, bool alpha)
{
    FILE *f = fopen(path.c_str(), "wb");
    if (!f) {
        tell("cannot write %s", path.c_str());
        return;
    }
    uint8_t head[54] = {'B', 'M'};
    const uint32_t size = 54 + W * H * 3, info[] = {40, W, H, 1 | 24 << 16};
    memcpy(head + 2, &size, 4);
    head[10] = 54;
    memcpy(head + 14, info, 16);
    fwrite(head, 1, 54, f);
    for (int y = H - 1; y >= 0; y--)
        for (int x = 0; x < W; x++) {
            const uint32_t c = p[(size_t)y * W + (size_t)x];
            const uint8_t bgr[3] = {(uint8_t)(alpha ? c >> 24 : c >> 16), (uint8_t)(alpha ? c >> 24 : c >> 8), (uint8_t)(alpha ? c >> 24 : c)};
            fwrite(bgr, 1, 3, f);
        }
    fclose(f);
}

int main(int argc, char **argv)
{
    std::vector<std::string> only, words(argv + std::min(argc, 1), argv + argc);
    std::string pictures;
#ifdef __vita__
    words.clear();
    if (FILE *f = fopen("ux0:data/ruleofrose/card-options.txt", "r")) {
        char word[80];
        while (fscanf(f, "%79s", word) == 1)
            words.push_back(word);
        fclose(f);
    }
#endif
    for (size_t k = 0; k < words.size(); k++) {
        if (words[k] == "--pictures" && k + 1 < words.size())
            pictures = words[++k];
        else if (words[k] == "--without" && k + 1 < words.size())
            g_alpha_without = (unsigned)atoi(words[++k].c_str());
        else
            only.push_back(words[k]);
    }
#ifdef __vita__
    scePowerSetArmClockFrequency(444);
    mkdir("ux0:data", 0777);
    mkdir("ux0:data/ruleofrose", 0777);
    pictures = "ux0:data/ruleofrose/card";
    g_report = fopen("ux0:data/ruleofrose/card.txt", "w");
#endif
    if (!pictures.empty())
#ifdef _WIN32
        mkdir(pictures.c_str());
#else
        mkdir(pictures.c_str(), 0777);
#endif
    g_enhance.bright = 1;
    int wrong = 0;
    tell("made %s %s", __DATE__, __TIME__);
    if ((only.empty() || std::find(only.begin(), only.end(), "ways") != only.end()) && !ways_to_texture())     // before the chip has its memory
        wrong++;
    gl_prepare();
    for (int exact = 0; exact < 2; exact++) {
#ifndef __vita__
        if (!exact)             // OpenGL has only that one
            continue;
#endif
        tell("%-16s differ    > 2    > 8  most  alpha>2  depths   ms: processor, card", exact ? "exact filter" : "the card's filter");
        for (const List &l : kLists) {
            if (!only.empty() && std::find(only.begin(), only.end(), l.name) == only.end())
                continue;
            static Result soft, hard;
            g_enhance.card = 0;
            run(l, soft);
            g_enhance.card = exact ? 2.0f : 1.0f;
            const GlCounts before = gl_counts();
            run(l, hard);
            const GlCounts after = gl_counts();
            if (!strcmp(l.name, "alpha-nobody") && (after.alphas == before.alphas || after.alphas - before.alphas != after.spared - before.spared + 1)) {
                tell("alpha-nobody: %u passes for the alpha, %u for nothing; all but the last should be", after.alphas - before.alphas, after.spared - before.spared);
                wrong++;
            }
            // What a film's picture covers is not brought back first: only what is compared here is.
            if ((!strcmp(l.name, "film") || !strcmp(l.name, "film-sent")) && after.stores - before.stores > 2) {
                tell("film: %u stores", after.stores - before.stores);
                wrong++;
            }
            if (!strcmp(l.name, "palette-under") && g_brought_back) {
                tell("palette-under: %u stores", g_brought_back);
                wrong++;
            }
            if (!g_card_draws) {
                tell("the card does not draw");
                return 1;
            }
#ifdef __vita__
            static int slot;            // and on the screen, as the game's window does it
            const GsPicture seen = shown(slot);
            if (seen.card) {
                gl_wait_shown(slot);
                gl_present(slot);
            }
            slot = (slot + 1) % 4;
#endif
            // A PS Vita's chip is told only what is new to it (gsgxm.cpp). Told everything for each draw it must draw the same, to the bit.
            if (after.memory_most) {
                static Result told;
                g_chip_all_again = true;
                run(l, told);
                g_chip_all_again = false;
                int other = 0;
                for (size_t k = 0; k < W * H; k++)
                    other += told.frame[k] != hard.frame[k] || told.depth[k] != hard.depth[k];
                if (other) {
                    tell("%s: %d pixels are others when the chip is told everything again", l.name, other);
                    wrong++;
                }
            }
            int any = 0, two = 0, eight = 0, most = 0, alpha = 0, depth = 0;
            for (size_t k = 0; k < W * H; k++) {
                const uint32_t a = soft.frame[k], b = hard.frame[k];
                int d = 0;
                for (int s = 0; s < 24; s += 8)
                    d = std::max(d, abs((int)(a >> s & 255) - (int)(b >> s & 255)));
                any += d != 0;
                two += d > 2;
                eight += d > 8;
                most = std::max(most, d);
                alpha += abs((int)(a >> 24) - (int)(b >> 24)) > 2;
                depth += abs((int)soft.depth[k] - (int)hard.depth[k]) > (l.depth_psm == Z16S ? 1 << 6 : 1 << 14);
            }
            int bound = exact ? l.bound : l.bound_fast;
            // Little is left but what a blend rounds, and a texel or an edge here and there.
            if (exact)
                bound = std::min(bound, !strcmp(l.name, "over-one") || !strcmp(l.name, "grain") ? 40 : 20);
            const bool right = std::max({two, alpha, depth}) * 1000 <= bound * W * H;
            wrong += !right;
            tell("%-16s %6d %6d %6d  %4d   %6d  %6d   %5.1f %5.1f%s", l.name, any, two, eight, most, alpha, depth, soft.ms, hard.ms, right ? "" : "   <- more than expected");
            if (!pictures.empty()) {
                const std::string at = pictures + "/" + l.name + (exact ? "-exact" : "");
                write_bmp(at + "-soft.bmp", soft.frame, false);
                write_bmp(at + "-card.bmp", hard.frame, false);
            }
        }
    }
    const GlCounts n = gl_counts();
    tell("%u draws, %u passes, %u scenes, %u copies, %u textures, %u loads, %u stores, %u reads, %u thousand pixels", n.draws, n.passes, n.scenes, n.copies,
         n.textures, n.loads, n.stores, n.reads, n.pixels / 100);
    tell("%u passes%s for the alpha alone, %u of them for nothing%s", n.alphas, n.memory_most ? "" : " on a PS Vita", n.spared, n.memory_most ? ": left out" : "");
    tell("%.1f million instructions%s for the pixels", n.work / 1000.0, n.memory_most ? "" : " on a PS Vita, without the alpha's own passes,");
    if (n.memory_most)
        tell("ms: orders %u, textures and loads %u, stores and reads %u, of these %u waiting; memory %u of %u MB", n.drawing / 1000, n.loading / 1000, n.storing / 1000,
             n.waited / 1000, n.memory >> 10, n.memory_most >> 10);
    if (n.memory_most) {                        // half of them it was told on purpose
        tell("the chip was told %u settings, and had %u already", n.told, n.known);
        if (only.empty() && n.known < n.told / 3) {
            tell("that is less than it should have");
            wrong++;
        }
    }
    if (wrong)
        tell("all: %d not as expected", wrong);
    else
        tell("all: right");
#ifdef __vita__
    if (g_report)
        fclose(g_report);
#endif
    return wrong != 0;
}
