// The Graphics Synthesizer (see gs.h). Written from the GS's documented
// registers and memory layout; it favours being right over being fast.
#include "gs.h"

#include <math.h>
#include <string.h>

#include <algorithm>

namespace ror {

enum {
    PSMCT32 = 0x00, PSMCT24 = 0x01, PSMCT16 = 0x02, PSMCT16S = 0x0A, PSMT8 = 0x13, PSMT4 = 0x14,
    PSMT8H = 0x1B, PSMT4HL = 0x24, PSMT4HH = 0x2C, PSMZ32 = 0x30, PSMZ24 = 0x31, PSMZ16 = 0x32, PSMZ16S = 0x3A
};

static const uint32_t kWords = 1024 * 1024;     // 4 MB
alignas(16) static uint32_t g_mem[kWords];

// ------------------------------------------------------------ memory layout
// Memory is pages of 32 blocks of 256 bytes. Which block and which place in
// it a pixel has depends on the format.

static uint8_t g_block32[4][8], g_block16[8][4], g_block16s[8][4];
static uint8_t g_col32[8][8], g_col16[8][16], g_col8[16][16];
static uint16_t g_col4[16][32];

static uint32_t spread(uint32_t v, const int *bits, int n)
{
    uint32_t r = 0;
    for (int k = 0; k < n; k++)
        r |= (v >> k & 1) << bits[k];
    return r;
}

static void build_tables()
{
    static const int b32x[] = {0, 2, 4}, b32y[] = {1, 3};
    for (uint32_t y = 0; y < 4; y++)
        for (uint32_t x = 0; x < 8; x++)
            g_block32[y][x] = (uint8_t)(spread(x, b32x, 3) | spread(y, b32y, 2));
    static const int b16x[] = {1, 3}, b16y[] = {0, 2, 4};
    static const int b16sx[] = {1, 4}, b16sy[] = {0, 3, 2};
    for (uint32_t y = 0; y < 8; y++)
        for (uint32_t x = 0; x < 4; x++) {
            g_block16[y][x] = (uint8_t)(spread(x, b16x, 2) | spread(y, b16y, 3));
            g_block16s[y][x] = (uint8_t)(spread(x, b16sx, 2) | spread(y, b16sy, 3));
        }
    static const int c32x[] = {0, 2, 3}, c32y[] = {1, 4, 5};
    for (uint32_t y = 0; y < 8; y++)
        for (uint32_t x = 0; x < 8; x++)
            g_col32[y][x] = (uint8_t)(spread(x, c32x, 3) | spread(y, c32y, 3));
    static const int c16x[] = {1, 3, 4, 0}, c16y[] = {2, 5, 6};
    for (uint32_t y = 0; y < 8; y++)
        for (uint32_t x = 0; x < 16; x++)
            g_col16[y][x] = (uint8_t)(spread(x, c16x, 4) | spread(y, c16y, 3));
    // 8 and 4 bits: every other pair of rows starts from the other half.
    for (uint32_t y = 0; y < 16; y++)
        for (uint32_t x = 0; x < 16; x++) {
            uint32_t row = y & 3, swap = ((row >> 1) ^ (y >> 2)) & 1;
            uint32_t xx = x ^ (swap << 2);
            uint32_t v = (row & 1) << 3 | (row >> 1);
            v |= (xx & 1) << 2 | (xx >> 1 & 1) << 4 | (xx >> 2 & 1) << 5 | (xx >> 3 & 1) << 1;
            g_col8[y][x] = (uint8_t)(v | (y >> 2) << 6);
        }
    for (uint32_t y = 0; y < 16; y++)
        for (uint32_t x = 0; x < 32; x++) {
            uint32_t row = y & 3, swap = ((row >> 1) ^ (y >> 2)) & 1;
            uint32_t xx = x ^ (swap << 2);
            uint32_t v = (row & 1) << 4 | (row >> 1);
            v |= (xx & 1) << 3 | (xx >> 1 & 1) << 5 | (xx >> 2 & 1) << 6 | (xx >> 3 & 1) << 1 | (xx >> 4 & 1) << 2;
            g_col4[y][x] = (uint16_t)(v | (y >> 2) << 7);
        }
}

static inline uint32_t at32(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t z = 0)
{
    uint32_t block = bp + ((y >> 5) * bw + (x >> 6)) * 32 + (g_block32[y >> 3 & 3][x >> 3 & 7] ^ z);
    return (block * 64 + g_col32[y & 7][x & 7]) & (kWords - 1);
}
static inline uint32_t at16(const uint8_t (&blocks)[8][4], uint32_t bp, uint32_t bw, uint32_t x, uint32_t y,
                            uint32_t z = 0)
{
    uint32_t block = bp + ((y >> 6) * bw + (x >> 6)) * 32 + (blocks[y >> 3 & 7][x >> 4 & 3] ^ z);
    return (block * 128 + g_col16[y & 7][x & 15]) & (2 * kWords - 1);
}
static inline uint32_t at8(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
{
    uint32_t block = bp + ((y >> 6) * (bw >> 1) + (x >> 7)) * 32 + g_block32[y >> 4 & 3][x >> 4 & 7];
    return (block * 256 + g_col8[y & 15][x & 15]) & (4 * kWords - 1);
}
static inline uint32_t at4(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
{
    uint32_t block = bp + ((y >> 7) * (bw >> 1) + (x >> 7)) * 32 + g_block16[y >> 4 & 7][x >> 5 & 3];
    return (block * 512 + g_col4[y & 15][x & 31]) & (8 * kWords - 1);
}

// A pixel as stored: 32, 24, 16, 8 or 4 bits.
static uint32_t peek(int psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
{
    const uint16_t *half = (const uint16_t *)g_mem;
    const uint8_t *byte = (const uint8_t *)g_mem;
    uint32_t a;
    switch (psm) {
    case PSMCT32: return g_mem[at32(bp, bw, x, y)];
    case PSMCT24: return g_mem[at32(bp, bw, x, y)] & 0xFFFFFF;
    case PSMCT16: return half[at16(g_block16, bp, bw, x, y)];
    case PSMCT16S: return half[at16(g_block16s, bp, bw, x, y)];
    case PSMT8: return byte[at8(bp, bw, x, y)];
    case PSMT4: a = at4(bp, bw, x, y); return byte[a >> 1] >> (a & 1) * 4 & 15;
    case PSMT8H: return g_mem[at32(bp, bw, x, y)] >> 24;
    case PSMT4HL: return g_mem[at32(bp, bw, x, y)] >> 24 & 15;
    case PSMT4HH: return g_mem[at32(bp, bw, x, y)] >> 28;
    case PSMZ32: return g_mem[at32(bp, bw, x, y, 24)];
    case PSMZ24: return g_mem[at32(bp, bw, x, y, 24)] & 0xFFFFFF;
    case PSMZ16: return half[at16(g_block16, bp, bw, x, y, 24)];
    case PSMZ16S: return half[at16(g_block16s, bp, bw, x, y, 24)];
    }
    return 0;
}

// Writes the bits of `mask` (in the format's own bits).
static void poke(int psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t v, uint32_t mask = ~0u)
{
    uint16_t *half = (uint16_t *)g_mem;
    uint8_t *byte = (uint8_t *)g_mem;
    uint32_t a;
    uint32_t *w;
    uint16_t *h;
    switch (psm) {
    case PSMCT24: mask &= 0xFFFFFF;     // fallthrough
    case PSMCT32: w = &g_mem[at32(bp, bw, x, y)]; break;
    case PSMZ24: mask &= 0xFFFFFF;      // fallthrough
    case PSMZ32: w = &g_mem[at32(bp, bw, x, y, 24)]; break;
    case PSMT8H: w = &g_mem[at32(bp, bw, x, y)]; v <<= 24; mask = 0xFF000000; break;
    case PSMT4HL: w = &g_mem[at32(bp, bw, x, y)]; v = (v & 15) << 24; mask = 0x0F000000; break;
    case PSMT4HH: w = &g_mem[at32(bp, bw, x, y)]; v <<= 28; mask = 0xF0000000; break;
    case PSMT8: byte[at8(bp, bw, x, y)] = (uint8_t)v; return;
    case PSMT4:
        a = at4(bp, bw, x, y);
        byte[a >> 1] = (uint8_t)(a & 1 ? (byte[a >> 1] & 0x0F) | v << 4 : (byte[a >> 1] & 0xF0) | (v & 15));
        return;
    case PSMCT16: h = &half[at16(g_block16, bp, bw, x, y)]; goto put16;
    case PSMCT16S: h = &half[at16(g_block16s, bp, bw, x, y)]; goto put16;
    case PSMZ16: h = &half[at16(g_block16, bp, bw, x, y, 24)]; goto put16;
    case PSMZ16S: h = &half[at16(g_block16s, bp, bw, x, y, 24)];
    put16:
        *h = (uint16_t)((*h & ~mask) | (v & mask));
        return;
    default: return;
    }
    *w = (*w & ~mask) | (v & mask);
}

static inline bool is16(int psm) { return (psm & 0xF) == 0x2 || (psm & 0xF) == 0xA; }
static int bits_of(int psm)
{
    switch (psm) {
    case PSMCT32: case PSMZ32: return 32;
    case PSMCT24: case PSMZ24: return 24;
    case PSMT8: case PSMT8H: return 8;
    case PSMT4: case PSMT4HL: case PSMT4HH: return 4;
    }
    return 16;
}
static inline uint32_t from16(uint32_t c) { return (c & 0x1F) << 3 | (c & 0x3E0) << 6 | (c & 0x7C00) << 9 | (c & 0x8000) << 16; }
static inline uint32_t to16(uint32_t c) { return (c >> 3 & 0x1F) | (c >> 6 & 0x3E0) | (c >> 9 & 0x7C00) | (c >> 16 & 0x8000); }

// ------------------------------------------------------------ registers

static inline uint32_t field(uint64_t v, int at, int n) { return (uint32_t)(v >> at) & (uint32_t)((1ull << n) - 1); }

struct Context {
    uint64_t tex0, tex1, clamp, miptbp1, miptbp2, xyoffset, scissor, alpha, test, fba, frame, zbuf;
};
struct Vertex {
    float x, y;             // window coordinates
    double z;
    float s, t, q;          // or u, v
    float c[4];             // r, g, b, a
    float fog;
};
static struct {
    Context ctx[2];
    uint64_t prim, prmode, prmodecont, rgbaq, st, uv, fog, texclut, texa, fogcol, dimx, dthe, colclamp, pabe;
    uint64_t bitbltbuf, trxpos, trxreg, trxdir;
    float q;                // from the last packed ST
    Vertex v[3];
    int count;              // vertices waiting
    uint32_t cbp0, cbp1;
    uint32_t tx, ty;        // the transfer's place
    uint64_t pending;       // bits of a transfer left over between words
    int pending_bits;
    bool transfer;
} g;
static uint16_t g_clut[512];
static uint64_t g_drawn;

void gs_reset()
{
    build_tables();
    memset(&g, 0, sizeof g);
    g.prmodecont = 1;
    g.q = 1.0f;
}

uint64_t gs_pixels_drawn() { return g_drawn; }
void gs_set_q(float q) { g.q = q; }
float gs_q() { return g.q; }

// ------------------------------------------------------------ palettes

static void load_clut(uint64_t tex0)
{
    const int psm = field(tex0, 20, 6);
    if ((psm & 7) < 3)
        return;
    const uint32_t cbp = field(tex0, 37, 14);
    switch (field(tex0, 61, 3)) {
    case 1: break;
    case 2: g.cbp0 = cbp; break;
    case 3: g.cbp1 = cbp; break;
    case 4: if (g.cbp0 == cbp) return; g.cbp0 = cbp; break;
    case 5: if (g.cbp1 == cbp) return; g.cbp1 = cbp; break;
    default: return;
    }
    const int cpsm = field(tex0, 51, 4), n = bits_of(psm) == 8 ? 256 : 16;
    const uint32_t csa = field(tex0, 56, 5) * 16;
    for (int i = 0; i < n; i++) {
        uint32_t c;
        if (field(tex0, 55, 1)) {           // CSM2: a row anywhere
            c = peek(PSMCT16, cbp, field(g.texclut, 0, 6), field(g.texclut, 6, 6) * 16 + i, field(g.texclut, 12, 10));
        } else {
            uint32_t x = (i & 7) | (i >> 1 & 8), y = n == 256 ? (i >> 3 & 1) | (i >> 4 & 14) : i >> 3;
            if (n == 16)
                x = i & 7;
            c = peek(cpsm, cbp, 1, x, y);
        }
        if (cpsm < 2) {
            g_clut[(csa + i) & 255] = (uint16_t)c;
            g_clut[256 + ((csa + i) & 255)] = (uint16_t)(c >> 16);
        } else {
            g_clut[(csa + i) & 511] = (uint16_t)c;
        }
    }
}

// ------------------------------------------------------------ textures

struct Texture {
    uint32_t bp[7], bw[7];
    int psm, tw, th, cpsm, levels;
    uint32_t csa;
    int wms, wmt, minu, maxu, minv, maxv;
    bool mag_linear, min_linear, lcm;
    int l;
    float k;
    uint32_t ta0, ta1;
    bool aem;
};

static uint32_t expand16(const Texture &t, uint32_t c)
{
    uint32_t rgb = from16(c) & 0xFFFFFF;
    uint32_t a = c & 0x8000 ? t.ta1 : t.aem && !(c & 0x7FFF) ? 0 : t.ta0;
    return rgb | a << 24;
}
static uint32_t expand24(const Texture &t, uint32_t c) { return c | (t.aem && !c ? 0 : t.ta0) << 24; }

static uint32_t texel(const Texture &t, int level, int u, int v)
{
    uint32_t c = peek(t.psm, t.bp[level], t.bw[level], (uint32_t)u, (uint32_t)v);
    switch (t.psm) {
    case PSMCT32: case PSMZ32: return c;
    case PSMCT24: case PSMZ24: return expand24(t, c);
    case PSMT8: case PSMT8H: case PSMT4: case PSMT4HL: case PSMT4HH:
        if (t.cpsm < 2) {
            uint32_t i = (t.csa + c) & 255;
            uint32_t p = g_clut[i] | (uint32_t)g_clut[256 + i] << 16;
            return t.cpsm ? expand24(t, p & 0xFFFFFF) : p;
        }
        return expand16(t, g_clut[(t.csa + c) & 511]);
    }
    return expand16(t, c);
}

static inline int wrap(int v, int mode, int size, int lo, int hi)
{
    switch (mode) {
    case 0: return v & (size - 1);
    case 1: return v < 0 ? 0 : v >= size ? size - 1 : v;
    case 2: return v < lo ? lo : v > hi ? hi : v;
    }
    return (v & lo) | hi;
}

// u, v in texels of the largest level.
static uint32_t sample(const Texture &t, float u, float v, float q)
{
    int level = 0;
    bool linear = t.mag_linear;
    if (t.levels || t.mag_linear != t.min_linear) {
        float lod = t.k;
        if (!t.lcm)
            lod += log2f(1.0f / std::max(fabsf(q), 1e-20f)) * (float)(1 << t.l);
        if (lod > 0.0f) {
            linear = t.min_linear;
            level = std::min((int)(lod + 0.5f), t.levels);
        }
    }
    const int w = std::max(1, (1 << t.tw) >> level), h = std::max(1, (1 << t.th) >> level);
    const float scale = 1.0f / (float)(1 << level);
    const int minu = t.wms == 2 ? t.minu >> level : t.minu, maxu = t.wms == 2 ? t.maxu >> level : t.maxu;
    const int minv = t.wmt == 2 ? t.minv >> level : t.minv, maxv = t.wmt == 2 ? t.maxv >> level : t.maxv;
    u = std::min(std::max(u * scale, -65536.0f), 65536.0f);
    v = std::min(std::max(v * scale, -65536.0f), 65536.0f);
    if (!linear)
        return texel(t, level, wrap((int)floorf(u), t.wms, w, minu, maxu), wrap((int)floorf(v), t.wmt, h, minv, maxv));
    u -= 0.5f;
    v -= 0.5f;
    int u0 = (int)floorf(u), v0 = (int)floorf(v);
    int fu = (int)((u - (float)u0) * 16.0f), fv = (int)((v - (float)v0) * 16.0f);
    int ua = wrap(u0, t.wms, w, minu, maxu), ub = wrap(u0 + 1, t.wms, w, minu, maxu);
    int va = wrap(v0, t.wmt, h, minv, maxv), vb = wrap(v0 + 1, t.wmt, h, minv, maxv);
    uint32_t c00 = texel(t, level, ua, va), c10 = texel(t, level, ub, va);
    uint32_t c01 = texel(t, level, ua, vb), c11 = texel(t, level, ub, vb);
    if (c00 == c10 && c00 == c01 && c00 == c11)
        return c00;
    uint32_t out = 0;
    for (int s = 0; s < 32; s += 8) {
        int top = (int)(c00 >> s & 255) * (16 - fu) + (int)(c10 >> s & 255) * fu;
        int low = (int)(c01 >> s & 255) * (16 - fu) + (int)(c11 >> s & 255) * fu;
        out |= (uint32_t)((top * (16 - fv) + low * fv) >> 8) << s;
    }
    return out;
}

// ------------------------------------------------------------ pixels

struct Draw {               // what one primitive needs, decoded once
    uint32_t fbp, fbw, fbmsk, zbp;
    int fpsm, zpsm;
    bool zwrite, iip, tme, fge, abe, fst;
    int atst, afail, ztst;
    uint32_t aref;
    bool ate, date, datm;
    int a, b, c, d;
    uint32_t fix;
    bool clamp, pabe, fba;
    int tfx;
    bool tcc;
    uint32_t fogcol;
    int x0, y0, x1, y1;     // scissor
    Texture tex;
};

static void setup(Draw &d)
{
    const uint64_t prim = field(g.prmodecont, 0, 1) ? g.prim : (g.prmode & ~7ull) | (g.prim & 7);
    const Context &c = g.ctx[field(prim, 9, 1)];
    d.iip = field(prim, 3, 1);
    d.tme = field(prim, 4, 1);
    d.fge = field(prim, 5, 1);
    d.abe = field(prim, 6, 1);
    d.fst = field(prim, 8, 1);
    d.fbp = field(c.frame, 0, 9) * 32;
    d.fbw = field(c.frame, 16, 6);
    d.fpsm = field(c.frame, 24, 6);
    d.fbmsk = (uint32_t)(c.frame >> 32);
    d.zbp = field(c.zbuf, 0, 9) * 32;
    d.zpsm = field(c.zbuf, 24, 4) | 0x30;
    d.zwrite = !field(c.zbuf, 32, 1);
    d.ate = field(c.test, 0, 1);
    d.atst = field(c.test, 1, 3);
    d.aref = field(c.test, 4, 8);
    d.afail = field(c.test, 12, 2);
    d.date = field(c.test, 14, 1);
    d.datm = field(c.test, 15, 1);
    d.ztst = field(c.test, 16, 1) ? field(c.test, 17, 2) : 1;
    d.a = field(c.alpha, 0, 2);
    d.b = field(c.alpha, 2, 2);
    d.c = field(c.alpha, 4, 2);
    d.d = field(c.alpha, 6, 2);
    d.fix = field(c.alpha, 32, 8);
    d.clamp = field(g.colclamp, 0, 1);
    d.pabe = field(g.pabe, 0, 1);
    d.fba = field(c.fba, 0, 1);
    d.fogcol = (uint32_t)g.fogcol & 0xFFFFFF;
    d.x0 = field(c.scissor, 0, 11);
    d.x1 = field(c.scissor, 16, 11);
    d.y0 = field(c.scissor, 32, 11);
    d.y1 = field(c.scissor, 48, 11);
    d.x1 = std::min(d.x1, (int)d.fbw * 64 - 1);
    if (!d.tme)
        return;
    Texture &t = d.tex;
    d.tcc = field(c.tex0, 34, 1);
    d.tfx = field(c.tex0, 35, 2);
    t.psm = field(c.tex0, 20, 6);
    t.tw = std::min(10u, field(c.tex0, 26, 4));
    t.th = std::min(10u, field(c.tex0, 30, 4));
    t.cpsm = field(c.tex0, 51, 4);
    t.csa = field(c.tex0, 56, 5) * 16;
    t.bp[0] = field(c.tex0, 0, 14);
    t.bw[0] = field(c.tex0, 14, 6);
    for (int k = 0; k < 3; k++) {
        t.bp[1 + k] = field(c.miptbp1, 20 * k, 14);
        t.bw[1 + k] = field(c.miptbp1, 20 * k + 14, 6);
        t.bp[4 + k] = field(c.miptbp2, 20 * k, 14);
        t.bw[4 + k] = field(c.miptbp2, 20 * k + 14, 6);
    }
    const int mmin = field(c.tex1, 6, 3);
    t.lcm = field(c.tex1, 0, 1);
    t.mag_linear = field(c.tex1, 5, 1);
    t.min_linear = mmin == 1 || mmin >= 4;
    t.levels = mmin >= 2 ? std::min(6u, field(c.tex1, 2, 3)) : 0;
    t.l = field(c.tex1, 19, 2);
    t.k = (float)((int32_t)(field(c.tex1, 32, 12) << 20) >> 20) / 16.0f;
    t.wms = field(c.clamp, 0, 2);
    t.wmt = field(c.clamp, 2, 2);
    t.minu = field(c.clamp, 4, 10);
    t.maxu = field(c.clamp, 14, 10);
    t.minv = field(c.clamp, 24, 10);
    t.maxv = field(c.clamp, 34, 10);
    t.ta0 = field(g.texa, 0, 8);
    t.aem = field(g.texa, 15, 1);
    t.ta1 = field(g.texa, 32, 8);
}

static inline int clamp255(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

static void pixel(const Draw &d, int x, int y, double zf, float s, float t, float q, const float *col, float fog)
{
    // Depth first when nothing depends on the colour.
    const bool z16 = is16(d.zpsm);
    const double zmax = d.zpsm == PSMZ32 ? 4294967295.0 : z16 ? 65535.0 : 16777215.0;
    uint32_t z = zf <= 0 ? 0 : zf >= zmax ? (uint32_t)zmax : (uint32_t)zf;
    if (d.ztst == 0)
        return;
    if (d.ztst >= 2) {
        uint32_t old = peek(d.zpsm, d.zbp, d.fbw, x, y);
        if (d.ztst == 2 ? z < old : z <= old)
            return;
    }

    int c[4] = {clamp255((int)col[0]), clamp255((int)col[1]), clamp255((int)col[2]), clamp255((int)col[3])};
    if (d.tme) {
        float u = s, v = t;
        if (!d.fst) {
            float r = q != 0.0f ? 1.0f / q : 0.0f;
            u = s * r * (float)(1 << d.tex.tw);
            v = t * r * (float)(1 << d.tex.th);
        }
        const uint32_t p = sample(d.tex, u, v, d.fst ? 1.0f : q);
        const int ct[4] = {(int)(p & 255), (int)(p >> 8 & 255), (int)(p >> 16 & 255), (int)(p >> 24)};
        const int af = c[3];
        switch (d.tfx) {
        case 0:
            for (int k = 0; k < 3; k++)
                c[k] = std::min(255, ct[k] * c[k] >> 7);
            if (d.tcc)
                c[3] = std::min(255, ct[3] * af >> 7);
            break;
        case 1:
            for (int k = 0; k < 3; k++)
                c[k] = ct[k];
            if (d.tcc)
                c[3] = ct[3];
            break;
        default:
            for (int k = 0; k < 3; k++)
                c[k] = std::min(255, (ct[k] * c[k] >> 7) + af);
            if (d.tcc)
                c[3] = d.tfx == 2 ? std::min(255, ct[3] + af) : ct[3];
        }
    }
    if (d.fge) {
        const int f = clamp255((int)fog);
        for (int k = 0; k < 3; k++)
            c[k] = (f * c[k] + (255 - f) * (int)(d.fogcol >> 8 * k & 255)) >> 8;
    }

    bool write_rgb = true, write_a = true, write_z = d.zwrite;
    if (d.ate) {
        const uint32_t a = (uint32_t)c[3];
        bool pass = false;
        switch (d.atst) {
        case 0: pass = false; break;
        case 1: pass = true; break;
        case 2: pass = a < d.aref; break;
        case 3: pass = a <= d.aref; break;
        case 4: pass = a == d.aref; break;
        case 5: pass = a >= d.aref; break;
        case 6: pass = a > d.aref; break;
        case 7: pass = a != d.aref; break;
        }
        if (!pass) {
            switch (d.afail) {
            case 0: return;
            case 1: write_z = false; break;
            case 2: write_rgb = write_a = false; break;
            case 3: write_a = write_z = false; break;
            }
        }
    }
    g_drawn++;
    const bool f16 = is16(d.fpsm);
    uint32_t old = 0;
    const bool blend = d.abe && !(d.pabe && !(c[3] & 0x80));
    if (write_rgb && (blend || d.date)) {
        old = peek(d.fpsm, d.fbp, d.fbw, x, y);
        if (f16)
            old = from16(old);
        else if ((d.fpsm & 0xF) == 1)
            old |= 0x80000000;
    }
    if (d.date && write_rgb && (d.fpsm & 0xF) != 1 && (old >> 31) != (uint32_t)d.datm)
        return;
    if (write_z)
        poke(d.zpsm, d.zbp, d.fbw, x, y, z);
    if (!write_rgb)
        return;
    if (blend) {
        const int cd[3] = {(int)(old & 255), (int)(old >> 8 & 255), (int)(old >> 16 & 255)};
        const int f = d.c == 0 ? c[3] : d.c == 1 ? (int)(old >> 24) : (int)d.fix;
        for (int k = 0; k < 3; k++) {
            const int pick[4] = {c[k], cd[k], 0, 0};
            c[k] = ((pick[d.a] - pick[d.b]) * f >> 7) + pick[d.d];
        }
    }
    for (int k = 0; k < 3; k++)
        c[k] = d.clamp ? clamp255(c[k]) : c[k] & 255;
    if (d.fba)
        c[3] |= 0x80;
    uint32_t out = (uint32_t)c[0] | (uint32_t)c[1] << 8 | (uint32_t)c[2] << 16 | (uint32_t)c[3] << 24;
    uint32_t mask = ~d.fbmsk & (write_a ? ~0u : 0xFFFFFF);
    if (f16) {
        out = to16(out);
        mask = to16(mask);
    }
    poke(d.fpsm, d.fbp, d.fbw, x, y, out, mask);
}

// ------------------------------------------------------------ primitives
// A pixel is drawn where its whole coordinate falls inside, top and left
// edges included.

static void triangle(const Draw &d, const Vertex &a, const Vertex &b, const Vertex &c)
{
    const double area = ((double)b.x - a.x) * ((double)c.y - a.y) - ((double)c.x - a.x) * ((double)b.y - a.y);
    if (area == 0)
        return;
    const double inv = 1.0 / area;
    const Vertex *v[3] = {&a, &b, &c};
    std::sort(v, v + 3, [](const Vertex *p, const Vertex *q) { return p->y < q->y; });
    const int top = std::max(d.y0, (int)ceilf(v[0]->y)), bottom = std::min(d.y1, (int)ceilf(v[2]->y) - 1);
    for (int y = top; y <= bottom; y++) {
        const bool low = (float)y >= v[1]->y;
        const Vertex *p = low ? v[1] : v[0], *q = low ? v[2] : v[1];
        if (p->y == q->y)
            continue;
        double xa = v[0]->x + ((double)v[2]->x - v[0]->x) * ((double)y - v[0]->y) / ((double)v[2]->y - v[0]->y);
        double xb = p->x + ((double)q->x - p->x) * ((double)y - p->y) / ((double)q->y - p->y);
        if (xa > xb)
            std::swap(xa, xb);
        const int left = std::max(d.x0, (int)ceil(xa)), right = std::min(d.x1, (int)ceil(xb) - 1);
        if (left > right)
            continue;
        // Barycentric weights at the first pixel and their steps.
        const double px = left - (double)a.x, py = y - (double)a.y;
        double wb = (px * ((double)c.y - a.y) - ((double)c.x - a.x) * py) * inv;
        double wc = (((double)b.x - a.x) * py - px * ((double)b.y - a.y)) * inv;
        const double db = ((double)c.y - a.y) * inv, dc = -((double)b.y - a.y) * inv;
        for (int x = left; x <= right; x++, wb += db, wc += dc) {
            const float fb = (float)wb, fc = (float)wc, fa = 1.0f - fb - fc;
            float col[4];
            for (int k = 0; k < 4; k++)
                col[k] = d.iip ? a.c[k] * fa + b.c[k] * fb + c.c[k] * fc + 0.01f : c.c[k];
            pixel(d, x, y, a.z + (b.z - a.z) * wb + (c.z - a.z) * wc, a.s * fa + b.s * fb + c.s * fc,
                  a.t * fa + b.t * fb + c.t * fc, a.q * fa + b.q * fb + c.q * fc, col,
                  a.fog * fa + b.fog * fb + c.fog * fc);
        }
    }
}

static void sprite(const Draw &d, const Vertex &a, const Vertex &b)
{
    const Vertex &l = a.x <= b.x ? a : b, &r = a.x <= b.x ? b : a;
    const Vertex &t = a.y <= b.y ? a : b, &m = a.y <= b.y ? b : a;
    if (l.x == r.x || t.y == m.y)
        return;
    const float q = d.fst ? 1.0f : b.q;
    const float ds = (r.s - l.s) / (r.x - l.x), dt = (m.t - t.t) / (m.y - t.y);
    const int x0 = std::max(d.x0, (int)ceilf(l.x)), x1 = std::min(d.x1, (int)ceilf(r.x) - 1);
    const int y0 = std::max(d.y0, (int)ceilf(t.y)), y1 = std::min(d.y1, (int)ceilf(m.y) - 1);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            pixel(d, x, y, b.z, l.s + ds * ((float)x - l.x), t.t + dt * ((float)y - t.y), q, b.c, b.fog);
}

static void line(const Draw &d, const Vertex &a, const Vertex &b)
{
    const float dx = b.x - a.x, dy = b.y - a.y;
    const int n = std::min(4096, (int)ceilf(std::max(fabsf(dx), fabsf(dy))));
    for (int i = 0; i < std::max(1, n); i++) {
        const float f = n ? (float)i / (float)n : 0.0f;
        const int x = (int)floorf(a.x + dx * f + 0.5f), y = (int)floorf(a.y + dy * f + 0.5f);
        if (x < d.x0 || x > d.x1 || y < d.y0 || y > d.y1)
            continue;
        float col[4];
        for (int k = 0; k < 4; k++)
            col[k] = d.iip ? a.c[k] + (b.c[k] - a.c[k]) * f : b.c[k];
        pixel(d, x, y, a.z + (b.z - a.z) * f, a.s + (b.s - a.s) * f, a.t + (b.t - a.t) * f, a.q + (b.q - a.q) * f, col,
              a.fog + (b.fog - a.fog) * f);
    }
}

static void vertex(uint32_t xy, uint32_t z, uint32_t fog, bool kick)
{
    const uint64_t prim = field(g.prmodecont, 0, 1) ? g.prim : g.prmode;
    const uint64_t offset = g.ctx[field(prim, 9, 1)].xyoffset;
    Vertex &v = g.v[g.count];
    v.x = (float)((int)(xy & 0xFFFF) - (int)field(offset, 0, 16)) / 16.0f;
    v.y = (float)((int)(xy >> 16) - (int)field(offset, 32, 16)) / 16.0f;
    v.z = z;
    v.fog = (float)fog;
    for (int k = 0; k < 4; k++)
        v.c[k] = (float)field(g.rgbaq, 8 * k, 8);
    if (field(prim, 8, 1)) {
        v.s = (float)field(g.uv, 0, 14) / 16.0f;
        v.t = (float)field(g.uv, 16, 14) / 16.0f;
        v.q = 1.0f;
    } else {
        uint32_t w[3] = {(uint32_t)g.st, (uint32_t)(g.st >> 32), (uint32_t)(g.rgbaq >> 32)};
        memcpy(&v.s, &w[0], 4);
        memcpy(&v.t, &w[1], 4);
        memcpy(&v.q, &w[2], 4);
    }
    g.count++;
    static const uint8_t need[8] = {1, 2, 2, 3, 3, 3, 2, 0};
    const int type = field(g.prim, 0, 3);
    if (g.count < need[type] || !need[type]) {
        if (!need[type])
            g.count = 0;
        return;
    }
    if (kick) {
        Draw d = {};
        setup(d);
        if (d.fbw) {
            switch (type) {
            case 0: line(d, g.v[0], g.v[0]); break;
            case 1: case 2: line(d, g.v[0], g.v[1]); break;
            case 3: case 4: case 5: triangle(d, g.v[0], g.v[1], g.v[2]); break;
            case 6: sprite(d, g.v[0], g.v[1]); break;
            }
        }
    }
    switch (type) {
    case 2: g.v[0] = g.v[1]; g.count = 1; break;
    case 4: g.v[0] = g.v[1]; g.v[1] = g.v[2]; g.count = 2; break;
    case 5: g.v[1] = g.v[2]; g.count = 2; break;
    default: g.count = 0;
    }
}

// ------------------------------------------------------------ transfers

static void put_pixel(uint32_t v)
{
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    if (g.ty >= h)
        return;
    poke(field(g.bitbltbuf, 56, 6), field(g.bitbltbuf, 32, 14), field(g.bitbltbuf, 48, 6),
         (field(g.trxpos, 32, 11) + g.tx) & 2047, (field(g.trxpos, 48, 11) + g.ty) & 2047, v);
    if (++g.tx >= w) {
        g.tx = 0;
        g.ty++;
    }
}

void gs_image(const uint64_t *data, uint32_t count)
{
    if (!g.transfer)
        return;
    const int bits = bits_of(field(g.bitbltbuf, 56, 6));
    if (bits == 24) {       // the only one that crosses words
        for (uint32_t i = 0; i < count; i++) {
            for (int b = 0; b < 8; b++) {
                g.pending |= (data[i] >> 8 * b & 255) << g.pending_bits;
                g.pending_bits += 8;
                if (g.pending_bits == 24) {
                    put_pixel((uint32_t)g.pending);
                    g.pending = 0;
                    g.pending_bits = 0;
                }
            }
        }
        return;
    }
    const uint64_t mask = (1ull << bits) - 1;
    for (uint32_t i = 0; i < count; i++)
        for (int b = 0; b < 64; b += bits)
            put_pixel((uint32_t)(data[i] >> b & mask));
}

static void local_copy()
{
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12), dir = field(g.trxpos, 59, 2);
    const int from = field(g.bitbltbuf, 24, 6), to = field(g.bitbltbuf, 56, 6);
    for (uint32_t j = 0; j < h; j++) {
        const uint32_t y = dir & 1 ? h - 1 - j : j;
        for (uint32_t i = 0; i < w; i++) {
            const uint32_t x = dir & 2 ? w - 1 - i : i;
            poke(to, field(g.bitbltbuf, 32, 14), field(g.bitbltbuf, 48, 6), (field(g.trxpos, 32, 11) + x) & 2047,
                 (field(g.trxpos, 48, 11) + y) & 2047,
                 peek(from, field(g.bitbltbuf, 0, 14), field(g.bitbltbuf, 16, 6), (field(g.trxpos, 0, 11) + x) & 2047,
                      (field(g.trxpos, 16, 11) + y) & 2047));
        }
    }
}

void gs_read_image(void *out, uint32_t size)
{
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    const int psm = field(g.bitbltbuf, 24, 6), bytes = bits_of(psm) / 8;
    uint8_t *p = (uint8_t *)out, *end = p + size;
    for (uint32_t y = 0; y < h; y++)
        for (uint32_t x = 0; x < w && bytes && p + bytes <= end; x++, p += bytes) {
            uint32_t v = peek(psm, field(g.bitbltbuf, 0, 14), field(g.bitbltbuf, 16, 6),
                              (field(g.trxpos, 0, 11) + x) & 2047, (field(g.trxpos, 16, 11) + y) & 2047);
            memcpy(p, &v, bytes);
        }
}

void gs_write(int reg, uint64_t v)
{
    Context *c = g.ctx;
    switch (reg) {
    case 0x00: g.prim = v & 0x7FF; g.count = 0; break;
    case 0x01: g.rgbaq = v; break;
    case 0x02: g.st = v; break;
    case 0x03: g.uv = v; break;
    case 0x04: case 0x0C: vertex((uint32_t)v, field(v, 32, 24), field(v, 56, 8), reg == 0x04); break;
    case 0x05: case 0x0D: vertex((uint32_t)v, (uint32_t)(v >> 32), field(g.fog, 56, 8), reg == 0x05); break;
    case 0x06: case 0x07: c[reg - 0x06].tex0 = v; load_clut(v); break;
    case 0x08: case 0x09: c[reg - 0x08].clamp = v; break;
    case 0x0A: g.fog = v; break;
    case 0x14: case 0x15: c[reg - 0x14].tex1 = v; break;
    case 0x16: case 0x17: {                             // TEX2: TEX0's format and palette
        const uint64_t mask = 0xFFFFFFE003F00000ull;
        c[reg - 0x16].tex0 = (c[reg - 0x16].tex0 & ~mask) | (v & mask);
        load_clut(c[reg - 0x16].tex0);
        break;
    }
    case 0x18: case 0x19: c[reg - 0x18].xyoffset = v; break;
    case 0x1A: g.prmodecont = v; break;
    case 0x1B: g.prmode = v; break;
    case 0x1C: g.texclut = v; break;
    case 0x34: case 0x35: c[reg - 0x34].miptbp1 = v; break;
    case 0x36: case 0x37: c[reg - 0x36].miptbp2 = v; break;
    case 0x3B: g.texa = v; break;
    case 0x3D: g.fogcol = v; break;
    case 0x40: case 0x41: c[reg - 0x40].scissor = v; break;
    case 0x42: case 0x43: c[reg - 0x42].alpha = v; break;
    case 0x44: g.dimx = v; break;
    case 0x45: g.dthe = v; break;
    case 0x46: g.colclamp = v; break;
    case 0x47: case 0x48: c[reg - 0x47].test = v; break;
    case 0x49: g.pabe = v; break;
    case 0x4A: case 0x4B: c[reg - 0x4A].fba = v; break;
    case 0x4C: case 0x4D: c[reg - 0x4C].frame = v; break;
    case 0x4E: case 0x4F: c[reg - 0x4E].zbuf = v; break;
    case 0x50: g.bitbltbuf = v; break;
    case 0x51: g.trxpos = v; break;
    case 0x52: g.trxreg = v; break;
    case 0x53:
        g.trxdir = v & 3;
        g.tx = g.ty = 0;
        g.pending = 0;
        g.pending_bits = 0;
        g.transfer = g.trxdir == 0;
        if (g.trxdir == 2)
            local_copy();
        break;
    case 0x54: gs_image(&v, 1); break;
    default: break;         // SIGNAL, FINISH, LABEL, TEXFLUSH, SCANMSK
    }
}

void gs_picture(uint64_t dispfb, uint64_t display, uint64_t smode2, GsPicture &out)
{
    const uint32_t bp = field(dispfb, 0, 9) * 32, bw = field(dispfb, 9, 6), dbx = field(dispfb, 32, 11), dby = field(dispfb, 43, 11);
    const int psm = field(dispfb, 15, 5);
    out.width = (int)((field(display, 32, 12) + 1) / (field(display, 23, 4) + 1));
    out.height = (int)((field(display, 44, 11) + 1) / (field(display, 27, 2) + 1));
    if ((smode2 & 3) == 3)          // interlaced, each field shows the whole buffer
        out.height /= 2;
    out.width = std::min(out.width, 1024);
    out.height = std::min(out.height, 1024);
    out.pixels.resize((size_t)out.width * out.height);
    for (int y = 0; y < out.height; y++)
        for (int x = 0; x < out.width; x++) {
            uint32_t v = peek(psm, bp, bw, (dbx + x) & 2047, (dby + y) & 2047);
            out.pixels[(size_t)y * out.width + x] = (is16(psm) ? from16(v) : v) | 0xFF000000;
        }
}

}  // namespace ror
