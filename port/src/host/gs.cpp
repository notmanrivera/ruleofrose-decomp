// The Graphics Synthesizer (see gs.h). Written from the GS's documented
// registers and memory layout; it favours being right over being fast.
// Primitives are queued and drawn by several threads, each with its own rows
// (see "the queue"); the order in which a pixel is drawn never changes.
#include "gs.h"
#include "enhance.h"
#include "gsgl.h"
#include "newtex.h"
#include "picture.h"
#include "sharptext.h"
#include "runtime.h"
#include "spent.h"
#include "simd.h"
#include "stage.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <mutex>
#include <thread>
#include <type_traits>
#include <unordered_map>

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
// The two together, for the drawing loops: a pixel's place in its page.
// A row of a page is `tab[x & 63]` (127 for 8 and 4 bits).
static uint16_t g_page32[32][64], g_pagez32[32][64];
static uint16_t g_page16[64][64], g_page16s[64][64], g_pagez16[64][64], g_pagez16s[64][64];
static uint16_t g_page8[64][128], g_page4[128][128];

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
    for (uint32_t y = 0; y < 128; y++)
        for (uint32_t x = 0; x < 128; x++) {
            g_page4[y][x] = (uint16_t)(g_block16[y >> 4][x >> 5] * 512 + g_col4[y & 15][x & 31]);
            if (y < 64)
                g_page8[y][x] = (uint16_t)(g_block32[y >> 4][x >> 4] * 256 + g_col8[y & 15][x & 15]);
            if (y < 64 && x < 64) {
                const int col = g_col16[y & 7][x & 15], b = g_block16[y >> 3][x >> 4], bs = g_block16s[y >> 3][x >> 4];
                g_page16[y][x] = (uint16_t)(b * 128 + col);
                g_page16s[y][x] = (uint16_t)(bs * 128 + col);
                g_pagez16[y][x] = (uint16_t)((b ^ 24) * 128 + col);
                g_pagez16s[y][x] = (uint16_t)((bs ^ 24) * 128 + col);
            }
            if (y < 32 && x < 64) {
                const int col = g_col32[y & 7][x & 7], b = g_block32[y >> 3][x >> 3];
                g_page32[y][x] = (uint16_t)(b * 64 + col);
                g_pagez32[y][x] = (uint16_t)((b ^ 24) * 64 + col);
            }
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

// Of a picture of PSMCT32, PSMT8 or PSMT4 (`bits`): which block from its first on has a pixel.
static inline uint32_t block_of(int bits, uint32_t bw, uint32_t x, uint32_t y)
{
    return bits == 32  ? ((y >> 5) * bw + (x >> 6)) * 32 + g_block32[y >> 3 & 3][x >> 3 & 7]
           : bits == 8 ? ((y >> 6) * (bw >> 1) + (x >> 7)) * 32 + g_block32[y >> 4 & 3][x >> 4 & 7]
                       : ((y >> 7) * (bw >> 1) + (x >> 7)) * 32 + g_block16[y >> 4 & 7][x >> 5 & 3];
}

// A pixel as stored: 32, 24, 16, 8 or 4 bits.
static uint32_t peek(int psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, const uint32_t *mem = g_mem)
{
    const uint16_t *half = (const uint16_t *)mem;
    const uint8_t *byte = (const uint8_t *)mem;
    uint32_t a;
    switch (psm) {
    case PSMCT32: return mem[at32(bp, bw, x, y)];
    case PSMCT24: return mem[at32(bp, bw, x, y)] & 0xFFFFFF;
    case PSMCT16: return half[at16(g_block16, bp, bw, x, y)];
    case PSMCT16S: return half[at16(g_block16s, bp, bw, x, y)];
    case PSMT8: return byte[at8(bp, bw, x, y)];
    case PSMT4: a = at4(bp, bw, x, y); return byte[a >> 1] >> (a & 1) * 4 & 15;
    case PSMT8H: return mem[at32(bp, bw, x, y)] >> 24;
    case PSMT4HL: return mem[at32(bp, bw, x, y)] >> 24 & 15;
    case PSMT4HH: return mem[at32(bp, bw, x, y)] >> 28;
    case PSMZ32: return mem[at32(bp, bw, x, y, 24)];
    case PSMZ24: return mem[at32(bp, bw, x, y, 24)] & 0xFFFFFF;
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
struct Registers {          // what a draw goes by, apart from the palette's
    Context ctx[2];
    uint64_t prim, prmode, prmodecont, texa, fogcol, colclamp, pabe;
};
static struct : Registers {
    uint64_t rgbaq, st, uv, fog, texclut, dimx, dthe;
    uint64_t bitbltbuf, trxpos, trxreg, trxdir;
    float q;                // from the last packed ST
    Vertex v[3];
    int count;              // vertices waiting
    SentCorner left[2];     // the last two of a strip, if `left_waits`: then they are v[0] and v[1], for whoever asks
    uint64_t left_offset;   // XYOFFSET then
    bool left_waits, left_xyzf;
    uint32_t cbp0, cbp1;
    uint32_t tx, ty;        // the transfer's place
    uint64_t pending;       // bits of a transfer left over between words
    int pending_bits;
    bool transfer;
} g;
static uint16_t g_clut[512];
static bool g_clut_changed = true, g_state_changed = true;
static uint64_t g_drawn;
FILE *g_trace;

// Memory in 256-byte blocks, [lo, hi). A range past the end wraps around: it
// then counts as all of memory.
struct Range {
    uint32_t lo, hi;
};
static Range range(uint32_t lo, uint32_t size)
{
    return lo + size > 16384 ? Range{0, 16384} : Range{lo, lo + size};
}
static bool overlap(Range a, Range b) { return a.lo < b.hi && b.lo < a.hi; }
// A picture of `h` rows at bp (whole pages: what a row touches in them).
static Range picture_range(int psm, uint32_t bp, uint32_t bw, uint32_t h);
static Range exact_range(int psm, uint32_t bp, uint32_t bw, uint32_t w, uint32_t h);
static void sync();                 // draws all that waits
static void sync_for_read(Range r);
static void hw_read(Range r);       // see "the graphics card"
static void hw_write(Range r);
static bool g_hw_reset;             // gs_reset asks for it
static void sync_for_write(Range r);
// The palette load that waits (load_clut).
static struct {
    bool waits;
    uint64_t tex0, texclut;
    Range from;
    uint64_t source;        // of the last one that was done: clut_source
    bool under;             // the card had drawn something newer near there when it came; else memory has its colours as long as it waits
} g_clut_load;

void gs_reset()
{
    sync();
    g_hw_reset = true;
    g_clut_load.waits = false;
    g_clut_load.source = 0;
    build_tables();
    memset(&g, 0, sizeof g);
    g.prmodecont = 1;
    g.q = 1.0f;
}

uint64_t gs_pixels_drawn()
{
    sync();
    return g_drawn;
}
void gs_trace(FILE *out) { g_trace = out; }
void gs_set_q(float q) { g.q = q; }
float gs_q() { return g.q; }

// ------------------------------------------------------------ palettes

static Range picture_range(int psm, uint32_t bp, uint32_t bw, uint32_t h)
{
    const int bits = bits_of(psm);
    if (bits == 4 && psm == PSMT4)
        return range(bp, ((h + 127) / 128) * std::max(1u, bw >> 1) * 32);
    if (psm == PSMT8)
        return range(bp, ((h + 63) / 64) * std::max(1u, bw >> 1) * 32);
    if (bits == 16)
        return range(bp, ((h + 63) / 64) * std::max(1u, bw) * 32);
    return range(bp, ((h + 31) / 32) * std::max(1u, bw) * 32);
}

// The blocks of a part of a picture. picture_range counts whole pages, which
// is enough but near the end of memory, where the game keeps its palettes and
// small textures: there they would wrap around, as if all memory were meant.
static Range block_range(int psm, uint32_t bp, uint32_t bw, uint32_t x0, uint32_t y0, uint32_t w, uint32_t h)
{
    const Range pages = picture_range(psm, bp, bw, std::min(2048u, y0 + h));
    const int bits = bits_of(psm);
    if (pages.lo != 0 || pages.hi != 16384 || (psm != PSMCT32 && psm != PSMT8 && psm != PSMT4) || x0 + w > 2048 || y0 + h > 2048)
        return pages;
    const uint32_t bx = bits == 32 ? 8 : bits == 8 ? 16 : 32, by = bits == 32 ? 8 : 16;
    uint32_t lo = ~0u, hi = 0;
    for (uint32_t y = y0 & ~(by - 1); y < y0 + h; y += by)
        for (uint32_t x = x0 & ~(bx - 1); x < x0 + w; x += bx) {
            const uint32_t block = block_of(bits, bw, x, y);
            lo = std::min(lo, bp + block);
            hi = std::max(hi, bp + block + 1);
        }
    return lo < hi && hi <= 16384 ? Range{lo, hi} : pages;
}

// The blocks that hold any of it, from the first to the last, without what else is in
// their pages. Of the formats that come in blocks of one size; of others the pages.
static uint32_t blocks_to_end(int bits, uint32_t bw, uint32_t w, uint32_t h)     // of PSMCT32, PSMT8 or PSMT4
{
    const uint32_t bx = bits == 32 ? 8 : bits == 8 ? 16 : 32, by = bits == 32 ? 8 : 16;
    // The same few sizes come for each draw.
    static struct { uint32_t bits, bw, w, h, blocks; } known[64];
    auto &k = known[(w / 8 * 5 + h / 8 * 3 + bw * 7 + (uint32_t)bits) & 63];
    if (k.bits == (uint32_t)bits && k.bw == bw && k.w == w && k.h == h)
        return k.blocks;
    uint32_t hi = 0;
    for (uint32_t y = 0; y < h; y += by)
        for (uint32_t x = 0; x < w; x += bx)
            hi = std::max(hi, block_of(bits, bw, x, y) + 1);
    k = {(uint32_t)bits, bw, w, h, hi};
    return hi;
}
static Range exact_range(int psm, uint32_t bp, uint32_t bw, uint32_t w, uint32_t h)
{
    if ((psm != PSMCT32 && psm != PSMT8 && psm != PSMT4) || w > 2048 || h > 2048 || !w || !h)
        return picture_range(psm, bp, bw, std::min(2048u, h));
    return range(bp, blocks_to_end(bits_of(psm), bw, w, h));
}

static void flush_clut();
// Before a write to `r`.
static void flush_clut(Range r)
{
    if (g_clut_load.waits && overlap(g_clut_load.from, r))
        flush_clut();
}

static bool hw_newer(Range r);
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
    // Every TEX0 loads a palette, drawn with or not: wait until a draw needs
    // it, or until what it reads or its place is about to change.
    const uint64_t where = 0x1F78000000000000ull;           // CPSM and CSA
    if (g_clut_load.waits && ((tex0 ^ g_clut_load.tex0) & where || bits_of(psm) != bits_of(field(g_clut_load.tex0, 20, 6))))
        flush_clut();
    const Range from = field(tex0, 55, 1) ? Range{0, 16384} : range(cbp, bits_of(psm) == 8 ? 4 : 1);
    g_clut_load = {true, tex0, g.texclut, from, 0, hw_newer(from)};
}

static uint64_t clut_source();
static void hw_read_targets(Range r);
static void settle(Range r, bool stays);
static void flush_clut()
{
    if (!g_clut_load.waits)
        return;
    if (g_clut_load.under)
        hw_read_targets(g_clut_load.from);
    g_clut_load.source = clut_source();
    g_clut_load.waits = false;
    const uint64_t tex0 = g_clut_load.tex0, texclut = g_clut_load.texclut;
    const uint32_t cbp = field(tex0, 37, 14);
    const int cpsm = field(tex0, 51, 4), n = bits_of(field(tex0, 20, 6)) == 8 ? 256 : 16;
    const uint32_t csa = field(tex0, 56, 5) * 16;
    sync_for_read(g_clut_load.from);
    settle(g_clut_load.from, false);
    g_clut_changed = true;
    if (!field(tex0, 55, 1) && cpsm < 2) {  // nearly all: 32 bits, in the first of its page's pixels
        static uint8_t place[2][256];
        static const bool made = [] {
            for (uint32_t i = 0; i < 256; i++) {
                place[0][i] = (uint8_t)at32(0, 1, i & 7, i >> 3 & 1);
                place[1][i] = (uint8_t)at32(0, 1, (i & 7) | (i >> 1 & 8), (i >> 3 & 1) | (i >> 4 & 14));
            }
            return true;
        }();
        (void)made;
        const uint8_t *const at = place[n == 256];
        const uint32_t mask = cpsm ? 0xFFFFFF : 0xFFFFFFFF;
        for (uint32_t i = 0; i < (uint32_t)n; i++) {
            const uint32_t c = g_mem[(cbp * 64 + at[i]) & (kWords - 1)] & mask, to = (csa + i) & 255;
            g_clut[to] = (uint16_t)c;
            g_clut[256 + to] = (uint16_t)(c >> 16);
        }
        return;
    }
    for (int i = 0; i < n; i++) {
        uint32_t c;
        if (field(tex0, 55, 1)) {           // CSM2: a row anywhere
            c = peek(PSMCT16, cbp, field(texclut, 0, 6), field(texclut, 6, 6) * 16 + i, field(texclut, 12, 10));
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
    const uint32_t *palette;    // 256 colours, ready to use
    const uint32_t *mem;        // the GS memory, or a copy of it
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
    uint32_t c = peek(t.psm, t.bp[level], t.bw[level], (uint32_t)u, (uint32_t)v, t.mem);
    switch (t.psm) {
    case PSMCT32: case PSMZ32: return c;
    case PSMCT24: case PSMZ24: return expand24(t, c);
    case PSMT8: case PSMT8H: case PSMT4: case PSMT4HL: case PSMT4HH:
        return t.palette[c];
    }
    return expand16(t, c);
}

// The palette `t` uses, its first `n` colours, from the palette memory as it is now.
static void expand_palette(const Texture &t, uint32_t *out, uint32_t n = 256)
{
    if (!t.cpsm) {
        const uint32_t first = t.csa & 255, before = std::min(n, 256 - first);
        for (uint32_t c = 0; c < before; c++)
            out[c] = g_clut[first + c] | (uint32_t)g_clut[256 + first + c] << 16;
        for (uint32_t c = before; c < n; c++)
            out[c] = g_clut[first + c - 256] | (uint32_t)g_clut[first + c] << 16;
        return;
    }
    for (uint32_t c = 0; c < n; c++) {
        if (t.cpsm < 2) {
            const uint32_t i = (t.csa + c) & 255;
            const uint32_t p = g_clut[i] | (uint32_t)g_clut[256 + i] << 16;
            out[c] = t.cpsm ? expand24(t, p & 0xFFFFFF) : p;
        } else {
            out[c] = expand16(t, g_clut[(t.csa + c) & 511]);
        }
    }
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
    // Four pixels at a time, or null when only pixel() can do it.
    uint32_t (*fast)(const Draw &d, const struct Span &p, int y, int x0, int x1);
};
static void choose_fast(Draw &d);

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
    // The game's glows write depth over their whole square, and those behind are cut
    // (notes/ORIGINAL_BUGS.md): with `--improve glows` what only adds light writes none.
    if (g_enhance.glows != 0.0f && d.abe && d.a == 0 && d.b == 2 && d.d == 1 && d.ztst >= 2)
        d.zwrite = false;
    d.x0 = field(c.scissor, 0, 11);
    d.x1 = field(c.scissor, 16, 11);
    d.y0 = field(c.scissor, 32, 11);
    d.y1 = field(c.scissor, 48, 11);
    d.x1 = std::min(d.x1, (int)d.fbw * 64 - 1);
    if (!d.tme)
        return;
    Texture &t = d.tex;
    t.mem = g_mem;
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

// Whether it was drawn (whatever part of it).
static bool pixel(const Draw &d, int x, int y, double zf, float s, float t, float q, const float *col, float fog)
{
    // Depth first when nothing depends on the colour.
    const bool z16 = is16(d.zpsm);
    const double zmax = d.zpsm == PSMZ32 ? 4294967295.0 : z16 ? 65535.0 : 16777215.0;
    uint32_t z = zf <= 0 ? 0 : zf >= zmax ? (uint32_t)zmax : (uint32_t)zf;
    if (d.ztst == 0)
        return false;
    if (d.ztst >= 2) {
        uint32_t old = peek(d.zpsm, d.zbp, d.fbw, x, y);
        if (d.ztst == 2 ? z < old : z <= old)
            return false;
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
            case 0: return false;
            case 1: write_z = false; break;
            case 2: write_rgb = write_a = false; break;
            case 3: write_a = write_z = false; break;
            }
        }
    }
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
        return true;
    if (write_z)
        poke(d.zpsm, d.zbp, d.fbw, x, y, z);
    if (!write_rgb)
        return true;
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
    return true;
}

// ------------------------------------------------------------ spans
// The same steps as pixel(), for four neighbours at once.

enum { kS, kT, kQ, kR, kG, kB, kA, kFog, kAttributes };
struct Span {               // values at the first pixel and per pixel
    float at[kAttributes], step[kAttributes];
    double z, dz;
};

// A row of a 32 or 16-bit buffer: where its pixel x is, in pixels.
struct Row {
    const uint16_t *tab;
    uint32_t base, page, mask;
    uint32_t at(int x) const { return (base + (uint32_t)(x >> 6) * page + tab[x & 63]) & mask; }
};
static Row row_of(int psm, uint32_t bp, uint32_t bw, int y)
{
    if (is16(psm)) {
        const auto &tab = psm == PSMCT16 ? g_page16 : psm == PSMCT16S ? g_page16s : psm == PSMZ16 ? g_pagez16 : g_pagez16s;
        return {tab[y & 63], bp * 128 + (uint32_t)(y >> 6) * bw * 4096, 4096, 2 * kWords - 1};
    }
    return {(psm & 0x30) == 0x30 ? g_pagez32[y & 31] : g_page32[y & 31], bp * 64 + (uint32_t)(y >> 5) * bw * 2048, 2048,
            kWords - 1};
}

enum { kTex8, kTex4, kTex32, kTexOther, kNoTexture };
template <int KIND> static inline uint32_t fetch(const Texture &t, int level, uint32_t u, uint32_t v)
{
    const uint32_t bp = t.bp[level], bw = t.bw[level];
    if (KIND == kTex8)
        return t.palette[((const uint8_t *)t.mem)[(bp * 256 + ((v >> 6) * (bw >> 1) + (u >> 7)) * 8192 +
                                                   g_page8[v & 63][u & 127]) & (4 * kWords - 1)]];
    if (KIND == kTex4) {
        const uint32_t a = (bp * 512 + ((v >> 7) * (bw >> 1) + (u >> 7)) * 16384 + g_page4[v & 127][u & 127]) & (8 * kWords - 1);
        return t.palette[((const uint8_t *)t.mem)[a >> 1] >> (a & 1) * 4 & 15];
    }
    if (KIND == kTex32)
        return t.mem[(bp * 64 + ((v >> 5) * bw + (u >> 6)) * 2048 + g_page32[v & 31][u & 63]) & (kWords - 1)];
    return texel(t, level, (int)u, (int)v);
}

static inline __m128i wrap4(__m128i v, int mode, int size, int lo, int hi)
{
    switch (mode) {
    case 0: return _mm_and_si128(v, _mm_set1_epi32(size - 1));
    case 1: return _mm_min_epi32(_mm_max_epi32(v, _mm_setzero_si128()), _mm_set1_epi32(size - 1));
    case 2: return _mm_min_epi32(_mm_max_epi32(v, _mm_set1_epi32(lo)), _mm_set1_epi32(hi));
    }
    return _mm_or_si128(_mm_and_si128(v, _mm_set1_epi32(lo)), _mm_set1_epi32(hi));
}

// Four texels, filtered. u, v in texels of the largest level.
template <int KIND> static __m128i sample4(const Texture &t, __m128 u, __m128 v, __m128 q, int want)
{
    int level = 0;
    bool linear = t.mag_linear;
    if (t.levels || t.mag_linear != t.min_linear) {
        // The level of each; when they differ, one by one.
        alignas(16) float fq[4], fu[4], fv[4];
        _mm_store_ps(fq, q);
        int levels[4], linears[4], first = -1;
        bool same = true;
        for (int i = 0; i < 4; i++) {
            if (!(want >> i & 1))
                continue;
            float lod = t.k;
            if (!t.lcm)
                lod += log2f(1.0f / std::max(fabsf(fq[i]), 1e-20f)) * (float)(1 << t.l);
            levels[i] = lod > 0.0f ? std::min((int)(lod + 0.5f), t.levels) : 0;
            linears[i] = lod > 0.0f ? t.min_linear : t.mag_linear;
            if (first < 0)
                first = i;
            same &= levels[i] == levels[first] && linears[i] == linears[first];
        }
        if (!same) {
            alignas(16) uint32_t out[4] = {0, 0, 0, 0};
            _mm_store_ps(fu, u);
            _mm_store_ps(fv, v);
            for (int i = 0; i < 4; i++)
                if (want >> i & 1)
                    out[i] = sample(t, fu[i], fv[i], fq[i]);
            return _mm_load_si128((const __m128i *)out);
        }
        level = levels[first];
        linear = linears[first];
    }
    const int w = std::max(1, (1 << t.tw) >> level), h = std::max(1, (1 << t.th) >> level);
    const int minu = t.wms == 2 ? t.minu >> level : t.minu, maxu = t.wms == 2 ? t.maxu >> level : t.maxu;
    const int minv = t.wmt == 2 ? t.minv >> level : t.minv, maxv = t.wmt == 2 ? t.maxv >> level : t.maxv;
    const __m128 scale = _mm_set1_ps(1.0f / (float)(1 << level));
    const __m128 lo = _mm_set1_ps(-65536.0f), hi = _mm_set1_ps(65536.0f);
    u = _mm_min_ps(_mm_max_ps(_mm_mul_ps(u, scale), lo), hi);
    v = _mm_min_ps(_mm_max_ps(_mm_mul_ps(v, scale), lo), hi);
    alignas(16) uint32_t ua[4], va[4], ub[4], vb[4], c[4][4];
    if (!linear) {
        _mm_store_si128((__m128i *)ua, wrap4(_mm_cvttps_epi32(_mm_floor_ps(u)), t.wms, w, minu, maxu));
        _mm_store_si128((__m128i *)va, wrap4(_mm_cvttps_epi32(_mm_floor_ps(v)), t.wmt, h, minv, maxv));
        for (int i = 0; i < 4; i++)
            c[0][i] = want >> i & 1 ? fetch<KIND>(t, level, ua[i], va[i]) : 0;
        return _mm_load_si128((const __m128i *)c[0]);
    }
    const __m128 half = _mm_set1_ps(0.5f), sixteen = _mm_set1_ps(16.0f);
    u = _mm_sub_ps(u, half);
    v = _mm_sub_ps(v, half);
    const __m128 u0 = _mm_floor_ps(u), v0 = _mm_floor_ps(v);
    const __m128i iu = _mm_cvttps_epi32(u0), iv = _mm_cvttps_epi32(v0), one = _mm_set1_epi32(1);
    const __m128i fu = _mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(u, u0), sixteen));
    const __m128i fv = _mm_cvttps_epi32(_mm_mul_ps(_mm_sub_ps(v, v0), sixteen));
    _mm_store_si128((__m128i *)ua, wrap4(iu, t.wms, w, minu, maxu));
    _mm_store_si128((__m128i *)ub, wrap4(_mm_add_epi32(iu, one), t.wms, w, minu, maxu));
    _mm_store_si128((__m128i *)va, wrap4(iv, t.wmt, h, minv, maxv));
    _mm_store_si128((__m128i *)vb, wrap4(_mm_add_epi32(iv, one), t.wmt, h, minv, maxv));
    for (int i = 0; i < 4; i++) {
        if (!(want >> i & 1)) {
            c[0][i] = c[1][i] = c[2][i] = c[3][i] = 0;
            continue;
        }
        c[0][i] = fetch<KIND>(t, level, ua[i], va[i]);
        c[1][i] = fetch<KIND>(t, level, ub[i], va[i]);
        c[2][i] = fetch<KIND>(t, level, ua[i], vb[i]);
        c[3][i] = fetch<KIND>(t, level, ub[i], vb[i]);
    }
    // 16 bits per channel, two pixels to a register.
    const __m128i zero = _mm_setzero_si128(), all = _mm_set1_epi16(16);
    const __m128i fu16 = _mm_or_si128(fu, _mm_slli_epi32(fu, 16)), fv16 = _mm_or_si128(fv, _mm_slli_epi32(fv, 16));
    __m128i out[2];
    for (int k = 0; k < 2; k++) {
        const __m128i x1 = k ? _mm_unpackhi_epi32(fu16, fu16) : _mm_unpacklo_epi32(fu16, fu16);
        const __m128i y1 = k ? _mm_unpackhi_epi32(fv16, fv16) : _mm_unpacklo_epi32(fv16, fv16);
        const __m128i x0 = _mm_sub_epi16(all, x1), y0 = _mm_sub_epi16(all, y1);
        __m128i p[4];
        for (int j = 0; j < 4; j++) {
            const __m128i four = _mm_load_si128((const __m128i *)c[j]);
            p[j] = k ? _mm_unpackhi_epi8(four, zero) : _mm_unpacklo_epi8(four, zero);
        }
        const __m128i top = _mm_add_epi16(_mm_mullo_epi16(p[0], x0), _mm_mullo_epi16(p[1], x1));
        const __m128i low = _mm_add_epi16(_mm_mullo_epi16(p[2], x0), _mm_mullo_epi16(p[3], x1));
        out[k] = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(top, y0), _mm_mullo_epi16(low, y1)), 8);
    }
    return _mm_packus_epi16(out[0], out[1]);
}

static inline __m128i select(__m128i mask, __m128i yes, __m128i no) { return _mm_blendv_epi8(no, yes, mask); }

template <int KIND> static uint32_t span(const Draw &d, const Span &p, int y, int x0, int x1)
{
    uint32_t drawn = 0;
    const bool f16 = is16(d.fpsm), z16 = is16(d.zpsm), f24 = (d.fpsm & 0xF) == 1;
    const uint32_t zbits = d.zpsm == PSMZ32 ? ~0u : z16 ? 0xFFFF : 0xFFFFFF;
    const Row frame = row_of(d.fpsm, d.fbp, d.fbw, y), depth = row_of(d.zpsm, d.zbp, d.fbw, y);
    uint16_t *half = (uint16_t *)g_mem;
    const __m128i zero = _mm_setzero_si128(), sign = _mm_set1_epi32((int)0x80000000), ones = _mm_set1_epi32(-1);
    const __m128i max = _mm_set1_epi16(255), alpha16 = _mm_set1_epi64x((long long)0xFFFF000000000000ull);
    const __m128d zmax = _mm_set1_pd((double)zbits), two31 = _mm_set1_pd(2147483648.0);
    const uint32_t fbmask = ~d.fbmsk & (f24 ? 0xFFFFFFu : ~0u);
    const bool need_old = d.abe || d.date || fbmask != ~0u || (d.ate && d.atst != 1 && d.afail == 3) || f16;
    __m128 at[kAttributes], step[kAttributes];
    const __m128 index = _mm_setr_ps(0, 1, 2, 3);
    for (int k = 0; k < kAttributes; k++) {
        at[k] = _mm_add_ps(_mm_set1_ps(p.at[k]), _mm_mul_ps(index, _mm_set1_ps(p.step[k])));
        step[k] = _mm_set1_ps(p.step[k] * 4.0f);
    }
    const __m128 su = _mm_set1_ps((float)(1 << d.tex.tw)), sv = _mm_set1_ps((float)(1 << d.tex.th));
    const __m128i fog0 = _mm_unpacklo_epi8(_mm_set1_epi32((int)d.fogcol), zero);
    int n = 0;
    for (int x = x0; x <= x1; x += 4, n += 4) {
        const int count = std::min(4, x1 - x + 1);
        __m128i live = _mm_cmpgt_epi32(_mm_set1_epi32(count), _mm_setr_epi32(0, 1, 2, 3));
        __m128 now[kAttributes];
        for (int k = 0; k < kAttributes; k++) {
            now[k] = at[k];
            at[k] = _mm_add_ps(at[k], step[k]);
        }
        // Depth.
        const __m128d zbase = _mm_set1_pd(p.z + p.dz * n), zstep = _mm_set1_pd(p.dz);
        __m128i z4[2];
        for (int k = 0; k < 2; k++) {
            __m128d z = _mm_add_pd(zbase, _mm_mul_pd(zstep, k ? _mm_setr_pd(2, 3) : _mm_setr_pd(0, 1)));
            z = _mm_floor_pd(_mm_min_pd(_mm_max_pd(z, _mm_setzero_pd()), zmax));
            z4[k] = _mm_cvttpd_epi32(_mm_sub_pd(z, two31));
        }
        const __m128i zsigned = _mm_unpacklo_epi64(z4[0], z4[1]);       // less 2^31
        uint32_t za[4], fa[4];
        if (d.ztst >= 2 || d.zwrite)
            for (int i = 0; i < count; i++)
                za[i] = depth.at(x + i);
        if (d.ztst >= 2) {
            alignas(16) uint32_t old[4] = {0, 0, 0, 0};
            for (int i = 0; i < count; i++)
                old[i] = z16 ? half[za[i]] : g_mem[za[i]] & zbits;
            const __m128i o = _mm_xor_si128(_mm_load_si128((const __m128i *)old), sign);
            live = d.ztst == 2 ? _mm_andnot_si128(_mm_cmpgt_epi32(o, zsigned), live)
                               : _mm_and_si128(_mm_cmpgt_epi32(zsigned, o), live);
        }
        int bits = _mm_movemask_ps(_mm_castsi128_ps(live));
        if (!bits)
            continue;
        // Colour: 16 bits per channel, two pixels to a register.
        __m128i c[2];
        {
            __m128i rgba[4];
            for (int k = 0; k < 4; k++)
                rgba[k] = _mm_min_epi32(_mm_max_epi32(_mm_cvttps_epi32(now[kR + k]), zero), _mm_set1_epi32(255));
            const __m128i rg = _mm_or_si128(rgba[0], _mm_slli_epi32(rgba[1], 16));
            const __m128i ba = _mm_or_si128(rgba[2], _mm_slli_epi32(rgba[3], 16));
            c[0] = _mm_unpacklo_epi32(rg, ba);
            c[1] = _mm_unpackhi_epi32(rg, ba);
        }
        if (KIND != kNoTexture) {
            __m128 u = now[kS], v = now[kT];
            if (!d.fst) {
                const __m128 q = now[kQ], some = _mm_cmpneq_ps(q, _mm_setzero_ps());
                const __m128 inverse = _mm_and_ps(some, _mm_div_ps(_mm_set1_ps(1.0f), q));
                u = _mm_mul_ps(_mm_mul_ps(u, inverse), su);
                v = _mm_mul_ps(_mm_mul_ps(v, inverse), sv);
            }
            const __m128i s = sample4<KIND == kNoTexture ? kTex32 : KIND>(d.tex, u, v, d.fst ? _mm_set1_ps(1.0f) : now[kQ], bits);
            for (int k = 0; k < 2; k++) {
                const __m128i ct = k ? _mm_unpackhi_epi8(s, zero) : _mm_unpacklo_epi8(s, zero);
                const __m128i product = _mm_min_epu16(_mm_srli_epi16(_mm_mullo_epi16(ct, c[k]), 7), max);
                const __m128i af = _mm_shufflehi_epi16(_mm_shufflelo_epi16(c[k], 0xFF), 0xFF);
                __m128i out;
                switch (d.tfx) {
                case 0: out = product; break;
                case 1: out = ct; break;
                default:
                    out = _mm_min_epu16(_mm_add_epi16(_mm_srli_epi16(_mm_mullo_epi16(ct, c[k]), 7), af), max);
                    out = select(alpha16, d.tfx == 2 ? _mm_min_epu16(_mm_add_epi16(ct, af), max) : ct, out);
                }
                c[k] = d.tcc ? out : select(alpha16, c[k], out);
            }
        }
        if (d.fge) {
            __m128i f = _mm_min_epi32(_mm_max_epi32(_mm_cvttps_epi32(now[kFog]), zero), _mm_set1_epi32(255));
            f = _mm_or_si128(f, _mm_slli_epi32(f, 16));
            for (int k = 0; k < 2; k++) {
                const __m128i f2 = k ? _mm_unpackhi_epi32(f, f) : _mm_unpacklo_epi32(f, f);
                const __m128i mixed = _mm_srli_epi16(
                    _mm_add_epi16(_mm_mullo_epi16(f2, c[k]), _mm_mullo_epi16(_mm_sub_epi16(max, f2), fog0)), 8);
                c[k] = select(alpha16, c[k], mixed);
            }
        }
        // The alpha test.
        __m128i write_z = live, write_rgb = live, write_a = live;
        if (d.ate && d.atst != 1) {
            const __m128i a = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(_mm_srli_epi64(c[0], 48)),
                                                              _mm_castsi128_ps(_mm_srli_epi64(c[1], 48)), 0x88));
            const __m128i ref = _mm_set1_epi32((int)d.aref);
            __m128i pass = zero;
            switch (d.atst) {
            case 2: pass = _mm_cmpgt_epi32(ref, a); break;
            case 3: pass = _mm_xor_si128(_mm_cmpgt_epi32(a, ref), ones); break;
            case 4: pass = _mm_cmpeq_epi32(a, ref); break;
            case 5: pass = _mm_xor_si128(_mm_cmpgt_epi32(ref, a), ones); break;
            case 6: pass = _mm_cmpgt_epi32(a, ref); break;
            case 7: pass = _mm_xor_si128(_mm_cmpeq_epi32(a, ref), ones); break;
            }
            switch (d.afail) {
            case 0: live = write_z = write_rgb = write_a = _mm_and_si128(live, pass); break;
            case 1: write_z = _mm_and_si128(live, pass); break;
            case 2: write_rgb = write_a = _mm_and_si128(live, pass); break;
            case 3: write_a = write_z = _mm_and_si128(live, pass); break;
            }
            bits = _mm_movemask_ps(_mm_castsi128_ps(live));
            if (!bits)
                continue;
        }
        drawn += (uint32_t)__builtin_popcount((unsigned)bits);
        const int rgb = _mm_movemask_ps(_mm_castsi128_ps(write_rgb));
        for (int i = 0; i < count; i++)
            fa[i] = frame.at(x + i);
        alignas(16) uint32_t old[4] = {0, 0, 0, 0};
        if (need_old && rgb) {
            for (int i = 0; i < count; i++)
                old[i] = f16 ? from16(half[fa[i]]) : f24 ? g_mem[fa[i]] | 0x80000000 : g_mem[fa[i]];
            if (d.date && !f24) {
                const __m128i top = _mm_srai_epi32(_mm_load_si128((const __m128i *)old), 31);
                const __m128i pass = d.datm ? top : _mm_xor_si128(top, ones);
                // A pixel whose colour is not written keeps its depth write.
                const __m128i drop = _mm_andnot_si128(pass, write_rgb);
                write_z = _mm_andnot_si128(drop, write_z);
                write_rgb = _mm_andnot_si128(drop, write_rgb);
                write_a = _mm_andnot_si128(drop, write_a);
            }
        }
        if (d.zwrite) {
            alignas(16) uint32_t z[4];
            _mm_store_si128((__m128i *)z, _mm_xor_si128(zsigned, sign));
            const int w = _mm_movemask_ps(_mm_castsi128_ps(write_z));
            for (int i = 0; i < count; i++) {
                if (!(w >> i & 1))
                    continue;
                if (z16)
                    half[za[i]] = (uint16_t)z[i];
                else
                    g_mem[za[i]] = (g_mem[za[i]] & ~zbits) | z[i];
            }
        }
        if (!rgb)
            continue;
        const __m128i before = _mm_load_si128((const __m128i *)old);
        if (d.abe) {
            for (int k = 0; k < 2; k++) {
                const __m128i cd = k ? _mm_unpackhi_epi8(before, zero) : _mm_unpacklo_epi8(before, zero);
                const __m128i pick[4] = {c[k], cd, zero, zero};
                const __m128i f = d.c >= 2 ? _mm_set1_epi16((short)d.fix)
                                           : _mm_shufflehi_epi16(_mm_shufflelo_epi16(d.c ? cd : c[k], 0xFF), 0xFF);
                // (A - B) * F >> 7, by the high half of (A - B << 5) * (F << 4)
                const __m128i m = _mm_mulhi_epi16(_mm_slli_epi16(_mm_sub_epi16(pick[d.a], pick[d.b]), 5), _mm_slli_epi16(f, 4));
                const __m128i sum = _mm_min_epi16(_mm_max_epi16(_mm_add_epi16(m, pick[d.d]), zero), max);
                c[k] = select(alpha16, c[k], sum);
            }
        }
        __m128i out = _mm_packus_epi16(c[0], c[1]);
        if (d.fba)
            out = _mm_or_si128(out, sign);
        if (need_old) {
            const __m128i top = _mm_set1_epi32((int)0xFF000000);
            __m128i mask = _mm_or_si128(_mm_andnot_si128(top, write_rgb), _mm_and_si128(top, write_a));
            mask = _mm_and_si128(mask, _mm_set1_epi32((int)fbmask));
            if (f16) {
                alignas(16) uint32_t o[4], m[4];
                _mm_store_si128((__m128i *)o, out);
                _mm_store_si128((__m128i *)m, mask);
                for (int i = 0; i < count; i++) {
                    const uint32_t m16 = to16(m[i]);
                    if (m16)
                        half[fa[i]] = (uint16_t)((half[fa[i]] & ~m16) | (to16(o[i]) & m16));
                }
                continue;
            }
            if (f24)        // `old` has the format's alpha, not memory's
                for (int i = 0; i < count; i++)
                    old[i] = g_mem[fa[i]];
            out = select(mask, zero, _mm_load_si128((const __m128i *)old));
            out = _mm_or_si128(out, _mm_and_si128(mask, _mm_packus_epi16(c[0], c[1])));
            if (d.fba)
                out = _mm_or_si128(out, _mm_and_si128(mask, sign));
        }
        alignas(16) uint32_t o[4];
        _mm_store_si128((__m128i *)o, out);
        const int w = _mm_movemask_ps(_mm_castsi128_ps(write_rgb));
        for (int i = 0; i < count; i++)
            if (w >> i & 1)
                g_mem[fa[i]] = o[i];
    }
    return drawn;
}

static void choose_fast(Draw &d)
{
    d.fast = nullptr;
    const bool frame = d.fpsm == PSMCT32 || d.fpsm == PSMCT24 || d.fpsm == PSMCT16 || d.fpsm == PSMCT16S;
    if (!frame || d.pabe || !d.clamp || d.ztst == 0)
        return;
    if (!d.tme)
        d.fast = span<kNoTexture>;
    else if (d.tex.psm == PSMT8)
        d.fast = span<kTex8>;
    else if (d.tex.psm == PSMT4)
        d.fast = span<kTex4>;
    else if (d.tex.psm == PSMCT32)
        d.fast = span<kTex32>;
    else
        d.fast = span<kTexOther>;
}

// ------------------------------------------------------------ primitives
// A pixel is drawn where its whole coordinate falls inside, top and left
// edges included. Each function draws the rows of one thread and says how
// many pixels it drew.

static const int kBandShift = 3;    // a thread's rows come in bands of 8
struct Rows {
    int index, count;
    bool mine(int y) const { return (y >> kBandShift) % count == index; }
};

static uint32_t triangle(const Draw &d, Rows rows, const Vertex &a, const Vertex &b, const Vertex &c)
{
    const double area = ((double)b.x - a.x) * ((double)c.y - a.y) - ((double)c.x - a.x) * ((double)b.y - a.y);
    uint32_t drawn = 0;
    if (area == 0)
        return 0;
    const double inv = 1.0 / area;
    const Vertex *v[3] = {&a, &b, &c};
    std::sort(v, v + 3, [](const Vertex *p, const Vertex *q) { return p->y < q->y; });
    const int top = std::max(d.y0, (int)ceilf(v[0]->y)), bottom = std::min(d.y1, (int)ceilf(v[2]->y) - 1);
    for (int y = top; y <= bottom; y++) {
        if (!rows.mine(y))
            continue;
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
        if (d.fast) {
            const float fb = (float)wb, fc = (float)wc, fa = 1.0f - fb - fc;
            const float sb = (float)db, sc = (float)dc, sa = -sb - sc;
            Span p;
            for (int k = 0; k < 4; k++) {
                p.at[kR + k] = d.iip ? a.c[k] * fa + b.c[k] * fb + c.c[k] * fc + 0.01f : c.c[k];
                p.step[kR + k] = d.iip ? a.c[k] * sa + b.c[k] * sb + c.c[k] * sc : 0.0f;
            }
            p.at[kS] = a.s * fa + b.s * fb + c.s * fc;
            p.at[kT] = a.t * fa + b.t * fb + c.t * fc;
            p.at[kQ] = a.q * fa + b.q * fb + c.q * fc;
            p.at[kFog] = a.fog * fa + b.fog * fb + c.fog * fc;
            p.step[kS] = a.s * sa + b.s * sb + c.s * sc;
            p.step[kT] = a.t * sa + b.t * sb + c.t * sc;
            p.step[kQ] = a.q * sa + b.q * sb + c.q * sc;
            p.step[kFog] = a.fog * sa + b.fog * sb + c.fog * sc;
            p.z = a.z + (b.z - a.z) * wb + (c.z - a.z) * wc;
            p.dz = (b.z - a.z) * db + (c.z - a.z) * dc;
            drawn += d.fast(d, p, y, left, right);
            continue;
        }
        for (int x = left; x <= right; x++, wb += db, wc += dc) {
            const float fb = (float)wb, fc = (float)wc, fa = 1.0f - fb - fc;
            float col[4];
            for (int k = 0; k < 4; k++)
                col[k] = d.iip ? a.c[k] * fa + b.c[k] * fb + c.c[k] * fc + 0.01f : c.c[k];
            drawn += pixel(d, x, y, a.z + (b.z - a.z) * wb + (c.z - a.z) * wc, a.s * fa + b.s * fb + c.s * fc,
                  a.t * fa + b.t * fb + c.t * fc, a.q * fa + b.q * fb + c.q * fc, col,
                  a.fog * fa + b.fog * fb + c.fog * fc);
        }
    }
    return drawn;
}

static uint32_t sprite(const Draw &d, Rows rows, const Vertex &a, const Vertex &b)
{
    const Vertex &l = a.x <= b.x ? a : b, &r = a.x <= b.x ? b : a;
    const Vertex &t = a.y <= b.y ? a : b, &m = a.y <= b.y ? b : a;
    if (l.x == r.x || t.y == m.y)
        return 0;
    uint32_t drawn = 0;
    const float q = d.fst ? 1.0f : b.q;
    const float ds = (r.s - l.s) / (r.x - l.x), dt = (m.t - t.t) / (m.y - t.y);
    const int x0 = std::max(d.x0, (int)ceilf(l.x)), x1 = std::min(d.x1, (int)ceilf(r.x) - 1);
    const int y0 = std::max(d.y0, (int)ceilf(t.y)), y1 = std::min(d.y1, (int)ceilf(m.y) - 1);
    if (d.fast && x0 <= x1) {
        Span p = {};
        for (int k = 0; k < 4; k++)
            p.at[kR + k] = b.c[k];
        p.at[kS] = l.s + ds * ((float)x0 - l.x);
        p.step[kS] = ds;
        p.at[kQ] = q;
        p.at[kFog] = b.fog;
        p.z = b.z;
        for (int y = y0; y <= y1; y++) {
            if (!rows.mine(y))
                continue;
            p.at[kT] = t.t + dt * ((float)y - t.y);
            drawn += d.fast(d, p, y, x0, x1);
        }
        return drawn;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1 && rows.mine(y); x++)
            drawn += pixel(d, x, y, b.z, l.s + ds * ((float)x - l.x), t.t + dt * ((float)y - t.y), q, b.c, b.fog);
    return drawn;
}

static uint32_t line(const Draw &d, Rows rows, const Vertex &a, const Vertex &b)
{
    uint32_t drawn = 0;
    const float dx = b.x - a.x, dy = b.y - a.y;
    const int n = std::min(4096, (int)ceilf(std::max(fabsf(dx), fabsf(dy))));
    for (int i = 0; i < std::max(1, n); i++) {
        const float f = n ? (float)i / (float)n : 0.0f;
        const int x = (int)floorf(a.x + dx * f + 0.5f), y = (int)floorf(a.y + dy * f + 0.5f);
        if (x < d.x0 || x > d.x1 || y < d.y0 || y > d.y1 || !rows.mine(y))
            continue;
        float col[4];
        for (int k = 0; k < 4; k++)
            col[k] = d.iip ? a.c[k] + (b.c[k] - a.c[k]) * f : b.c[k];
        drawn += pixel(d, x, y, a.z + (b.z - a.z) * f, a.s + (b.s - a.s) * f, a.t + (b.t - a.t) * f, a.q + (b.q - a.q) * f, col,
              a.fog + (b.fog - a.fog) * f);
    }
    return drawn;
}

// ------------------------------------------------------------ the queue
// The registers are read at once; the drawing waits in a queue. Two queues
// take turns: one fills while the threads draw the other. Whoever reads or
// writes GS memory otherwise (a transfer, a palette, the picture on screen,
// a texture that was a target) first waits for the drawing it depends on.
// Every thread goes through the whole queue in order and draws its own rows
// of it, so a pixel always gets its writes in the game's order.

struct Primitive {
    uint32_t draw;          // index in Queue::draws
    int type;
    int top, bottom;        // the rows it can touch
    Vertex v[3];
};
struct Target {             // a frame or depth buffer in use, or a texture
    Range r;
    int psm;
    uint32_t bp, bw;
};
struct Palette {
    uint32_t c[256];
    uint32_t csa, ta0, ta1;                 // what it was made from
    int cpsm;
    bool aem;
};
struct Queue {
    std::vector<Draw> draws;
    std::vector<uint32_t> palettes;         // each draw's, in `palette` (or none)
    std::vector<Palette> palette;
    std::vector<Primitive> prims;
    std::vector<Target> written, read;
    double area;                            // pixels to draw, about
    void clear()
    {
        draws.clear(); palettes.clear(); palette.clear(); prims.clear(); written.clear(); read.clear();
        area = 0;
    }
};
static Queue g_queue[2];
static int g_filling;                       // the queue that fills
static const uint32_t kNoPalette = ~0u;

struct Workers {
    Lock lock;
    Word start{lock, WAIT_PIXELS_START}, done{lock, WAIT_PIXELS_DONE};
    std::vector<std::thread> threads;
    Queue *work = nullptr;
    unsigned round = 0;
    int running = 0;
};
static Workers *g_workers;                  // never destroyed: the threads run until the process ends
static Workers &workers()
{
    if (!g_workers)
        g_workers = new Workers;
    return *g_workers;
}

static uint64_t draw_rows(const Queue &q, Rows rows)
{
    uint64_t drawn = 0;
    for (const Primitive &p : q.prims) {
        const int first = p.top >> kBandShift, last = p.bottom >> kBandShift;
        if (last - first + 1 < rows.count) {
            // The first band at or after `first` that is ours.
            int next = first + ((rows.index - first) % rows.count + rows.count) % rows.count;
            if (next > last)
                continue;
        }
        const Draw &d = q.draws[p.draw];
        switch (p.type) {
        case 0: case 1: case 2: drawn += line(d, rows, p.v[0], p.v[1]); break;
        case 6: drawn += sprite(d, rows, p.v[0], p.v[1]); break;
        default: drawn += triangle(d, rows, p.v[0], p.v[1], p.v[2]);
        }
    }
    return drawn;
}

static void worker(int index, int count)
{
    room_thread("pixels");
    plain_floats();
    spent_begin(SPENT_T_PIXELS + index, SPENT_IDLE);
    Workers &w = workers();
    unsigned seen = 0;
    std::unique_lock<Lock> hold(w.lock);
    for (;;) {
        wait_until(w.start, hold, [&] { return w.round != seen; });
        seen = w.round;
        const Queue &q = *w.work;
        hold.unlock();
        uint64_t drawn;
        {
            const Spend time(SPENT_PIXELS);
            drawn = draw_rows(q, Rows{index, count});
        }
        hold.lock();
        g_drawn += drawn;
        if (--w.running == 0)
            w.done.notify_all();
    }
}

static void wait_workers()
{
    Workers &w = workers();
    std::unique_lock<Lock> hold(w.lock);
    if (w.running) {
        const Spend time(SPENT_WAIT);
        wait_until(w.done, hold, [&] { return w.running == 0; });
    }
    if (w.work) {
        w.work->clear();
        w.work = nullptr;
    }
}

static const double kSmallQueue = 4000;     // pixels not worth waking threads for

static void submit()
{
    Queue &q = g_queue[g_filling];
    if (q.prims.empty())
        return;
    wait_workers();
    for (size_t i = 0; i < q.draws.size(); i++)
        q.draws[i].tex.palette = q.palettes[i] == kNoPalette ? nullptr : q.palette[q.palettes[i]].c;
    Workers &w = workers();
    if (w.threads.empty()) {
        const int n = drawing_threads();
        for (int i = 0; i < n; i++) {
            w.threads.emplace_back(worker, i, n);
            w.threads.back().detach();
        }
    }
    if (q.area < kSmallQueue) {
        const uint64_t drawn = draw_rows(q, Rows{0, 1});
        g_drawn += drawn;
        q.clear();
    } else {
        {
            std::lock_guard<Lock> hold(w.lock);
            w.work = &q;
            w.running = (int)w.threads.size();
            w.round++;
            w.start.notify_all();
        }
        g_filling ^= 1;
    }
    g_state_changed = true;                 // the next draw goes in a new queue
}

static void sync()
{
    submit();
    wait_workers();
}

void gs_settle()
{
    sync();
    gl_settle();
}
static void hw_lost();
void gs_restart_threads()
{
    g_workers = nullptr;
    hw_lost();
}

static bool touches(const std::vector<Target> &v, Range r)
{
    for (const Target &t : v)
        if (overlap(t.r, r))
            return true;
    return false;
}
static void sync_for_read(Range r)
{
    if (touches(g_queue[g_filling].written, r))
        sync();
    else if (touches(g_queue[g_filling ^ 1].written, r))
        wait_workers();
}
static void sync_for_write(Range r)
{
    const Queue &now = g_queue[g_filling], &before = g_queue[g_filling ^ 1];
    if (touches(now.written, r) || touches(now.read, r))
        sync();
    else if (touches(before.written, r) || touches(before.read, r))
        wait_workers();
}

static void add_target(std::vector<Target> &v, const Target &t)
{
    for (const Target &o : v)
        if (o.r.lo == t.r.lo && o.r.hi == t.r.hi && o.psm == t.psm && o.bp == t.bp && o.bw == t.bw)
            return;
    v.push_back(t);
}
// Is part of `t` in use as something else? Then the rows of the two do not
// belong to the same threads.
static bool clashes(const std::vector<Target> &v, const Target &t)
{
    for (const Target &o : v)
        if (overlap(o.r, t.r) && !(o.psm == t.psm && o.bp == t.bp && o.bw == t.bw))
            return true;
    return false;
}

bool g_skip_drawing;

// ------------------------------------------------------------ the graphics card
// With `--improve resolution=N` the primitives go to gsgl.cpp instead of the
// queue. A frame or depth buffer is then an image of the card, N times as
// large; GS memory still holds everything else. Each target knows which of
// the two is newer: what reads its place in memory first brings it back, and
// what writes there makes the next draw take it from memory again.

struct Part { int x0 = 0, y0 = 0, x1 = 0, y1 = 0; };        // of a picture, in its pixels; none: all 0
struct Hw {
    bool depth;
    int psm;
    uint32_t bp, bw;
    int rows;               // in use, from the top
    Range r;                // of those rows
    int image, height;
    bool dirty, stale;      // newer than memory; older than it
    unsigned scene = 0;     // the picture that last had a scene in it, 0: none
    // With both dirty and stale: where memory is newer. Everywhere else the card is. The
    // game clears a buffer and then puts a film's picture in it, a column at a time:
    // what the card has is covered before anybody wants it in memory.
    Part newer = {};
    bool kept = false;      // hw_write_picture's
};
struct HwTexture {
    uint64_t key;
    int image;
    unsigned used;
    bool scaled;
    int times = 0;                  // of a restored one: how much larger
    int alpha = -1;                 // its alpha, when it is the same all over
    uint64_t coming = 0;            // its name, while another thread reads it
    bool cut_out = false;           // a good part of it is clear
};
// Restored textures by name: the game puts the same one in many places.
struct HwNew { uint64_t name; int image, times; unsigned used; };
static std::vector<HwNew> g_hw_new;
static int g_hw_scale;                      // 0: the processor draws
static std::vector<Hw> g_hw;
static std::vector<HwTexture> g_hw_textures;
static std::unordered_map<uint64_t, size_t> g_hw_where;      // each key's place in it
static GlTriangles g_hw_batch;
static GlState g_hw_state;
static Draw g_hw_draw;
static bool g_hw_soft;                      // this one the processor draws
static Hw *g_hw_frame, *g_hw_depth;
// The scene being drawn: its solid triangles, and two of their corners, the
// farthest and the nearest, which say how depth goes with distance.
static struct {
    Hw *frame = nullptr, *depth = nullptr;
    int triangles = 0, rows = 0;
    float q0, z0, q1, z1;
} g_hw_scene;
static uint32_t g_hw_palette[256];
static unsigned g_hw_pictures;
static uint32_t g_hw_stamp[16384], g_hw_time;       // when each block of memory last changed

static float hw_zmax(int psm) { return is16(psm) ? 65535.0f : psm == PSMZ32 ? 4294967040.0f : 16777215.0f; }

static void hw_flush()
{
    if (g_hw_batch.empty())
        return;
    gl_draw(g_hw_state, g_hw_batch);
    g_hw_batch.clear();
}
static void hw_changed(Range r)
{
    g_hw_time++;
    for (uint32_t b = r.lo; b < r.hi && b < 16384; b++)
        g_hw_stamp[b] = g_hw_time;
}
// Of a row of a PSMCT32 picture the pixels from x0 to x1, to or from memory: they lie there in pairs.
template <bool STORE> static void hw_row(uint32_t bp, uint32_t bw, uint32_t y, uint32_t x0, uint32_t x1, uint32_t *pixels)
{
    const uint32_t row = (bp + (y >> 5) * bw * 32) * 64;
    const uint16_t *const at = g_page32[y & 31];
    for (uint32_t x = x0; x < x1;) {
        uint32_t *const m = &g_mem[(row + (x >> 6) * 2048 + at[x & 63]) & (kWords - 1)];
        const uint32_t n = !(x & 1) && x + 2 <= x1 ? 2 : 1;
        if (STORE)
            memcpy(m, pixels + x, 4 * n);
        else
            memcpy(pixels + x, m, 4 * n);
        x += n;
    }
}
// A rectangle of a PSMCT32 picture, of whole blocks of 8 x 8 pixels, to or from memory, a block at a time. Pixel by
// pixel a row goes through all blocks beside each other, and a film's columns through all below each other; a block
// has 256 bytes in one place, and in it two rows lie side by side: two pixels of one, two of the other.
static bool whole_blocks(uint32_t bw, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
{
    return !((x | y | w | h) & 7) && w && h && x + w <= bw * 64 && y + h <= 2048;
}
template <bool STORE> static void block_rect(uint32_t bp, uint32_t bw, uint32_t x0, uint32_t y0, uint32_t w, uint32_t h, uint32_t *pixels, size_t stride)
{
    enum { AHEAD = 2 };                     // blocks: a Cortex-A9 fetches nothing by itself
    const uint32_t all = w / 8 * (h / 8);
    uint32_t bx = 0, by = 0;                // in pixels
    const auto place = [&](uint32_t *&m, uint32_t *&p) {
        m = &g_mem[((bp + block_of(32, bw, x0 + bx, y0 + by)) * 64) & (kWords - 1)];
        p = pixels + by * stride + bx;
        if ((bx += 8) == w) {
            bx = 0;
            by += 8;
        }
    };
    uint32_t *m[AHEAD + 1], *p[AHEAD + 1];
    for (uint32_t n = 0; n < AHEAD && n < all; n++)
        place(m[n], p[n]);
    for (uint32_t n = 0; n < all; n++) {
        if (n + AHEAD < all) {
            uint32_t *&to = m[(n + AHEAD) % (AHEAD + 1)], *&from = p[(n + AHEAD) % (AHEAD + 1)];
            place(to, from);
            for (uint32_t k = 0; k < 8; k++) {
                __builtin_prefetch(from + k * stride);
                __builtin_prefetch(to + 8 * k);
            }
        }
        __m128i *in = (__m128i *)m[n % (AHEAD + 1)];
        uint32_t *row = p[n % (AHEAD + 1)];
        for (uint32_t k = 0; k < 4; k++, in += 4, row += 2 * stride) {
            __m128i *const a = (__m128i *)row, *const b = (__m128i *)(row + stride);
            if (STORE) {
                const __m128i a0 = _mm_loadu_si128(a), a1 = _mm_loadu_si128(a + 1), b0 = _mm_loadu_si128(b), b1 = _mm_loadu_si128(b + 1);
                _mm_store_si128(in, _mm_unpacklo_epi64(a0, b0));
                _mm_store_si128(in + 1, _mm_unpackhi_epi64(a0, b0));
                _mm_store_si128(in + 2, _mm_unpacklo_epi64(a1, b1));
                _mm_store_si128(in + 3, _mm_unpackhi_epi64(a1, b1));
            } else {
                const __m128i c = _mm_load_si128(in), d = _mm_load_si128(in + 1), e = _mm_load_si128(in + 2), f = _mm_load_si128(in + 3);
                _mm_storeu_si128(a, _mm_unpacklo_epi64(c, d));
                _mm_storeu_si128(a + 1, _mm_unpacklo_epi64(e, f));
                _mm_storeu_si128(b, _mm_unpackhi_epi64(c, d));
                _mm_storeu_si128(b + 1, _mm_unpackhi_epi64(e, f));
            }
        }
    }
}

// ---- pictures that wait
// The game sends a texture again each time that it needs its place for another, some
// hundreds in a picture; the card has most of them already, and then nobody reads memory.
// So one that comes as a Picture and fills whole blocks is not written: its blocks are
// marked as its own. Who reads memory, or writes a part of a block, calls settle() first,
// which writes them; who writes whole blocks takes them over (own).
struct Later {
    PictureRef from;
    int bits;                               // 32, 8 or 4
    uint32_t bp, bw, w, h;
    uint32_t left, all;                     // blocks still its own; that it has
    uint32_t x = 0, y = 0;                  // where it begins: a film's column (film_put)
    bool is(const Later &o) const { return from == o.from && bits == o.bits && bp == o.bp && bw == o.bw && w == o.w && h == o.h && x == o.x && y == o.y; }
};
static std::vector<Later> g_later(1);       // 0: nobody
static std::vector<uint16_t> g_later_free;
static uint16_t g_owner[16384];             // of each block of memory, in g_later
static uint32_t g_owned;                    // blocks that have one

static void own(uint32_t block, uint16_t who)
{
    if (g_owner[block] == who)
        return;
    if (const uint16_t was = g_owner[block]) {
        Later &l = g_later[was];
        g_owned--;
        if (!--l.left) {
            l.from.reset();
            g_later_free.push_back(was);
        }
    }
    g_owner[block] = who;
    if (who) {
        g_later[who].left++;
        g_owned++;
    }
}
static uint16_t later_new(const Later &l)
{
    if (g_later_free.empty()) {
        g_later.push_back(l);
        return (uint16_t)(g_later.size() - 1);
    }
    const uint16_t k = g_later_free.back();
    g_later_free.pop_back();
    g_later[k] = l;
    return k;
}
// One block as the picture has it.
static void later_write(uint32_t block, const Later &l)
{
    const uint32_t in = (block - l.bp) & 31, page = (block - l.bp) >> 5, across = l.bits == 32 ? l.bw : l.bw >> 1;
    const uint32_t px = across ? page % across : 0, py = across ? page / across : 0;
    const uint8_t *from = (const uint8_t *)l.from->data();
    static uint8_t where32[32], where16[32];        // of each block of a page: its row and column
    if (!where32[31]) {
        for (uint32_t k = 0; k < 32; k++) {
            where32[g_block32[k >> 3][k & 7]] = (uint8_t)k;
            where16[g_block16[k >> 2][k & 3]] = (uint8_t)k;
        }
    }
    if (l.bits == 32) {
        const uint32_t x = px * 64 + (where32[in] & 7) * 8 - l.x, y = py * 32 + (where32[in] >> 3) * 8 - l.y;
        for (uint32_t r = 0; r < 8; r++)
            for (uint32_t c = 0; c < 8; c++)
                memcpy(&g_mem[block * 64 + g_col32[r][c]], from + 4 * ((y + r) * l.w + x + c), 4);
    } else if (l.bits == 8) {
        const uint32_t x = px * 128 + (where32[in] & 7) * 16, y = py * 64 + (where32[in] >> 3) * 16;
        uint8_t *const to = (uint8_t *)g_mem + block * 256;
        for (uint32_t r = 0; r < 16; r++)
            for (uint32_t c = 0; c < 16; c++)
                to[g_col8[r][c]] = from[(y + r) * l.w + x + c];
    } else {
        const uint32_t x = px * 128 + (where16[in] & 3) * 32, y = py * 128 + (where16[in] >> 2) * 16;
        uint8_t *const to = (uint8_t *)g_mem + block * 256;
        for (uint32_t r = 0; r < 16; r++)
            for (uint32_t c = 0; c < 32; c += 2) {
                const uint8_t v = from[((y + r) * l.w + x + c) >> 1];
                const uint32_t a = g_col4[r][c], b = g_col4[r][c + 1];
                to[a >> 1] = (uint8_t)(a & 1 ? (to[a >> 1] & 0x0F) | v << 4 : (to[a >> 1] & 0xF0) | (v & 15));
                to[b >> 1] = (uint8_t)(b & 1 ? (to[b >> 1] & 0x0F) | (v & 0xF0) : (to[b >> 1] & 0xF0) | v >> 4);
            }
    }
}

static struct {
    struct Old { Range r; std::vector<uint32_t> words; };
    bool on = false;
    std::vector<Old> old;
    decltype(g) registers;
    uint16_t clut[512];
    decltype(g_clut_load) load;
    std::vector<Later> later;
    std::vector<uint16_t> later_free;
    uint16_t owner[16384];
    uint32_t owned;
} g_try;
// Before memory in `r` changes while a picture is only tried.
static void try_save(Range r)
{
    if (!g_try.on)
        return;
    bool known = false;
    for (const auto &o : g_try.old)
        known |= o.r.lo <= r.lo && o.r.hi >= r.hi;
    if (!known)
        g_try.old.push_back({r, std::vector<uint32_t>(g_mem + r.lo * 64, g_mem + std::min(r.hi, 16384u) * 64)});
}

// What waits in `r` goes into memory. `stays`: it goes on as if it had not, for who only
// reads: what is there is what it would write.
static void settle(Range r, bool stays = false)
{
    if (!g_owned)
        return;
    bool saved = false;
    for (uint32_t b = r.lo; b < r.hi && b < 16384; b++)
        if (const uint16_t who = g_owner[b]) {
            // A film's blocks were saved when they came (film_put). To save all of `r` now, a frame that is being tried, would
            // bring back what it had halfway, and not at the end, as when the film goes into memory at once.
            if (!saved && !g_later[who].from->film) {
                try_save(r);
                saved = true;
            }
            later_write(b, g_later[who]);
            sent(SENT_PUT, 1);
            if (!stays)
                own(b, 0);
        }
}

// A target's picture back in GS memory, but where memory is newer.
static void hw_store(Hw &t)
{
    settle(t.r);
    hw_flush();
    const Spend time(SPENT_COPIES);
    t.dirty = false;
    const Part newer = t.newer;
    t.newer = Part();
    static std::vector<uint32_t> pixels;
    const int w = (int)t.bw * 64;
    if (newer.x1 - newer.x0 == w && newer.y1 - newer.y0 == t.rows)
        return;
    pixels.resize((size_t)w * t.rows);
    gl_store(t.image, w, t.rows, pixels.data());
    const float zmax = hw_zmax(t.psm);
    for (int y = 0; y < t.rows; y++) {
        uint32_t *const row = pixels.data() + (size_t)y * w;
        if (!t.depth) {
            const bool cut = y >= newer.y0 && y < newer.y1;
            hw_row<true>(t.bp, t.bw, (uint32_t)y, 0, (uint32_t)(cut ? newer.x0 : w), row);
            if (cut)
                hw_row<true>(t.bp, t.bw, (uint32_t)y, (uint32_t)newer.x1, (uint32_t)w, row);
            continue;
        }
        for (int x = 0; x < w; x++) {
            float z;
            memcpy(&z, &row[x], 4);
            poke(t.psm, t.bp, t.bw, (uint32_t)x, (uint32_t)y, (uint32_t)std::min((double)z * ((double)zmax + 1), (double)zmax));
        }
    }
    hw_changed(t.r);
}
static bool film_load(Hw &t);
static void hw_load(Hw &t)
{
    if (film_load(t))
        return;
    settle(t.r);
    hw_flush();
    const Spend time(SPENT_COPIES);
    t.stale = false;
    static std::vector<uint32_t> pixels;
    const int w = (int)t.bw * 64;
    const Part part = t.newer.x1 ? t.newer : Part{0, 0, w, t.rows};
    t.newer = Part();
    pixels.resize((size_t)(part.x1 - part.x0) * (part.y1 - part.y0));
    const float zmax = hw_zmax(t.psm);
    uint32_t *to = pixels.data();
    int top = part.y0;
    if (const uint32_t across = (uint32_t)(part.x1 - part.x0), down = (uint32_t)(part.y1 - part.y0) & ~7u;
        !t.depth && whole_blocks(t.bw, (uint32_t)part.x0, (uint32_t)part.y0, across, down)) {
        block_rect<false>(t.bp, t.bw, (uint32_t)part.x0, (uint32_t)part.y0, across, down, to, across);
        to += (size_t)across * down;
        top += (int)down;
    }
    for (int y = top; y < part.y1; y++, to += part.x1 - part.x0) {
        if (!t.depth) {
            hw_row<false>(t.bp, t.bw, (uint32_t)y, (uint32_t)part.x0, (uint32_t)part.x1, to - part.x0);
            continue;
        }
        for (int x = 0; x < w; x++) {
            const float z = (float)peek(t.psm, t.bp, t.bw, (uint32_t)x, (uint32_t)y) / (zmax + 1);
            memcpy(&to[x], &z, 4);
        }
    }
    gl_load(t.image, part.x1 - part.x0, part.y1 - part.y0, pixels.data(), part.x0, part.y0);
}
// Before anything else reads, or writes, `r` in memory: what the card has of it goes there.
static void hw_read_targets(Range r)
{
    for (Hw &t : g_hw)
        if (t.dirty && overlap(t.r, r)) {
            hw_store(t);
            g_state_changed = true;
        }
}
static bool hw_newer(Range r)
{
    for (const Hw &t : g_hw)
        if (t.dirty && overlap(t.r, r))
            return true;
    return false;
}
static void hw_read(Range r)
{
    hw_read_targets(r);
    settle(r);
}
// Memory in `r` is no longer what the card has.
static void hw_stale(Range r)
{
    g_state_changed = true;                 // the next draw may have its texture there
    for (Hw &t : g_hw)
        if (overlap(t.r, r)) {
            hw_flush();
            t.stale = true;
        }
}
// `touched`: the blocks of `r` that are written, where they are not all.
static void hw_write(Range r, Range touched)
{
    hw_read_targets(r);
    settle(touched);
    try_save(r);
    hw_stale(r);
    hw_changed(r);
}
static void hw_write(Range r) { hw_write(r, r); }

// The transfer that the registers describe, all of it a Picture. False: to be written now.
static bool later_put(const PictureRef &from)
{
    const int psm = field(g.bitbltbuf, 56, 6), bits = bits_of(psm);
    const uint32_t bp = field(g.bitbltbuf, 32, 14), bw = field(g.bitbltbuf, 48, 6), w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    if ((psm != PSMCT32 && psm != PSMT8 && psm != PSMT4) || field(g.trxpos, 32, 11) || field(g.trxpos, 48, 11))
        return false;
    const uint32_t bx = bits == 32 ? 8 : bits == 8 ? 16 : 32, by = bits == 32 ? 8 : 16;
    const uint32_t across = bits == 32 ? bw * 64 : (bw >> 1) * 128, down = bits == 32 ? 32 : bits == 8 ? 64 : 128;
    // Rows of pages that lie on each other: only the first is one.
    const bool apart = w <= across || (!across && w <= (bits == 32 ? 64u : 128u) && h <= down);
    if (!w || !h || w % bx || h % by || w > 2048 || h > 2048 || !apart || from->words.size() * 32 < (size_t)w * h * (size_t)bits)
        return false;
    const Range r = {bp, bp + blocks_to_end(bits, bw, w, h)};
    if (r.hi > 16384)
        return false;                       // past the end of memory
    flush_clut(r);
    hw_read_targets(r);
    hw_stale(r);
    const uint16_t who = later_new(Later{from, bits, bp, bw, w, h, 0, (w / bx) * (h / by)});
    g_hw_time++;
    for (uint32_t y = 0; y < h; y += by)
        for (uint32_t x = 0; x < w; x += bx) {
            const uint32_t b = bp + block_of(bits, bw, x, y);
            own(b, who);
            g_hw_stamp[b] = g_hw_time;
        }
    return true;
}
// The one that is all of a texture; null: memory has it, or it is of several.
static const Later *later_texture(const Texture &t)
{
    const uint16_t who = g_owner[t.bp[0]];
    if (!who || g_later[who].from->film || (t.psm != PSMCT32 && t.psm != PSMT8 && t.psm != PSMT4))
        return nullptr;
    const Later &l = g_later[who];
    const uint32_t w = 1u << t.tw, h = 1u << t.th;
    if (l.bits != bits_of(t.psm) || l.bp != t.bp[0] || l.bw != t.bw[0] || l.w < w || l.h < h)
        return nullptr;
    if (l.left != l.all) {
        const uint32_t bx = l.bits == 32 ? 8 : l.bits == 8 ? 16 : 32, by = l.bits == 32 ? 8 : 16;
        for (uint32_t y = 0; y < h; y += by)
            for (uint32_t x = 0; x < w; x += bx)
                if (g_owner[l.bp + block_of(l.bits, l.bw, x, y)] != who)
                    return nullptr;
    }
    return &l;
}

// A copy inside memory of whole blocks, as the game moves its textures together
// (i3dPackVramCopy), a page at a time. What waits goes on waiting at its new place.
static bool move_blocks()
{
    const uint32_t from = field(g.bitbltbuf, 0, 14), fw = field(g.bitbltbuf, 16, 6), to = field(g.bitbltbuf, 32, 14), tw = field(g.bitbltbuf, 48, 6);
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    if (field(g.bitbltbuf, 24, 6) != PSMCT32 || field(g.bitbltbuf, 56, 6) != PSMCT32 || (g.trxpos & 0x07FF07FF07FF07FFull) || !w || !h || w % 8 || h % 8
        || w > fw * 64 || w > tw * 64 || h > 2048)
        return false;
    const Range a = {from, from + blocks_to_end(32, fw, w, h)}, b = {to, to + blocks_to_end(32, tw, w, h)};
    if (a.hi > 16384 || b.hi > 16384 || overlap(a, b))
        return false;
    flush_clut(b);
    if (g_hw_scale) {
        hw_read_targets(a);
        hw_read_targets(b);
        hw_stale(b);
    } else {
        sync_for_read(a);
        sync_for_write(b);
    }
    try_save(b);
    g_hw_time++;
    sent(SENT_MOVED, w / 8 * (h / 8));
    uint16_t last = 0, there = 0;           // whose the block before was, and what it is called where it goes
    for (uint32_t y = 0; y < h; y += 8)
        for (uint32_t x = 0; x < w; x += 8) {
            const uint32_t p = from + block_of(32, fw, x, y), q = to + block_of(32, tw, x, y), far = q - p;
            const uint16_t who = g_owner[p];
            if (who && (who != last || !g_later[there].left || g_later[there].bp != g_later[who].bp + far)) {
                Later l = g_later[who];
                l.bp += far;
                there = 0;
                for (size_t k = 1; k < g_later.size() && !there; k++) {
                    const Later &o = g_later[k];
                    if (o.left && o.is(l))
                        there = (uint16_t)k;
                }
                if (!there) {
                    l.left = 0;
                    there = later_new(l);
                }
                last = who;
            }
            own(q, who ? there : 0);
            if (!who)
                memcpy(g_mem + q * 64, g_mem + p * 64, 256);
            g_hw_stamp[q] = g_hw_time;
        }
    return true;
}

// Before a whole PSMCT32 picture goes into memory at `bp`, `at` of it. A target
// that it covers a part of need not be brought back first.
static bool hw_joined(Part a, Part b, Part &both)      // are the two a rectangle?
{
    both = {std::min(a.x0, b.x0), std::min(a.y0, b.y0), std::max(a.x1, b.x1), std::max(a.y1, b.y1)};
    return !a.x1 || (a.y0 == b.y0 && a.y1 == b.y1 && b.x0 <= a.x1 && a.x0 <= b.x1) || (a.x0 == b.x0 && a.x1 == b.x1 && b.y0 <= a.y1 && a.y0 <= b.y1)
        || (both.x0 == a.x0 && both.y0 == a.y0 && both.x1 == a.x1 && both.y1 == a.y1);
}
static void hw_write_picture(Range r, uint32_t bp, uint32_t bw, Part at, Range touched)
{
    for (Hw &t : g_hw) {
        if (!t.dirty || (t.stale && !t.newer.x1) || t.depth || t.bw != bw || !bw || !overlap(t.r, r) || bp < t.bp || (bp - t.bp) % (bw * 32) || g_try.on)
            continue;
        const int down = (int)((bp - t.bp) / (bw * 32) * 32);
        const Part here = {at.x0, at.y0 + down, at.x1, at.y1 + down};
        Part both;
        if (here.x1 > (int)bw * 64 || here.y1 > t.rows || !hw_joined(t.newer, here, both))
            continue;
        if (!t.newer.x1)
            both = here;
        hw_flush();
        t.newer = both;
        t.stale = true;
        t.dirty = false;                // for the hw_write below
        t.kept = true;
        g_state_changed = true;
    }
    hw_write(r, touched);
    for (Hw &t : g_hw)
        if (t.kept) {
            t.kept = false;
            t.dirty = true;
        }
}

// ---- a film's picture
// It comes in columns, each a transfer, over a part of a frame (movieDraw in snd/rxmpeg.cpp). With the card they
// wait as the textures do, and when the next draw wants the frame the picture goes to the card as the decoder made
// it. Whoever wants it in memory finds it there, by the ways of all that waits.
static bool film_put(const PictureRef &from)
{
    const uint32_t bp = field(g.bitbltbuf, 32, 14), bw = field(g.bitbltbuf, 48, 6), x = field(g.trxpos, 32, 11), y = field(g.trxpos, 48, 11);
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    if (field(g.bitbltbuf, 56, 6) != PSMCT32 || w != FilmPicture::WIDE || h != from->film->high || !whole_blocks(bw, x, y, w, h)
        || bp + blocks_to_end(32, bw, x + w, y + h) > 16384)
        return false;
    const Range to = block_range(PSMCT32, bp, bw, x, y, w, h);
    flush_clut(to);
    sync_for_write(to);
    hw_write_picture(to, bp, bw, Part{(int)x, (int)y, (int)(x + w), (int)(y + h)}, Range{0, 0});     // whole blocks: nothing there is wanted
    const uint16_t who = later_new(Later{from, 32, bp, bw, w, h, 0, w / 8 * (h / 8), x, y});
    for (uint32_t r = 0; r < h; r += 8)
        for (uint32_t c = 0; c < w; c += 8)
            own(bp + block_of(32, bw, x + c, y + r), who);
    return true;
}
// Is what `t` has to load from memory one film's picture, all of it? Then it need not go there first.
static bool film_load(Hw &t)
{
    const Part part = t.newer.x1 ? t.newer : Part{0, 0, (int)t.bw * 64, t.rows};
    if (!g_owned || t.depth || ((part.x0 | part.x1) & 15) || (part.y0 & 7))
        return false;
    const FilmPicture *film = nullptr;
    const uint32_t across = (uint32_t)(part.x1 - part.x0) / FilmPicture::WIDE;
    for (uint32_t k = 0; k < across; k++) {
        const uint32_t x = (uint32_t)part.x0 + k * FilmPicture::WIDE, b = t.bp + block_of(32, t.bw, x, (uint32_t)part.y0);
        const uint16_t who = b < 16384 ? g_owner[b] : 0;
        if (!who || !g_later[who].from->film)
            return false;
        const Later &l = g_later[who];
        if (!k) {
            film = l.from->film;
            if (film->columns.size() != across || film->high != (uint32_t)(part.y1 - part.y0))
                return false;
        }
        if (l.from->film != film || l.from->column != k || l.left != l.all || l.bw != t.bw || l.bp < t.bp || (l.bp - t.bp) % (t.bw * 32) || l.x != x
            || l.y + (l.bp - t.bp) / (t.bw * 32) * 32 != (uint32_t)part.y0)
            return false;
    }
    if (!film)
        return false;
    hw_flush();
    t.stale = false;
    t.newer = Part();
    gl_load_film(t.image, (int)across, (int)film->high, film->pixels.data(), film->number, part.x0, part.y0);
    return true;
}

void gs_try(bool on)
{
    // gs_untry puts back what waits now, over what the card may have stored there since: a film has a frame drawn over it.
    for (uint32_t b = 0; on && g_owned && b < 16384; b++)
        if (g_owner[b] && g_later[g_owner[b]].from->film)
            settle(Range{b, b + 1});
    g_try.on = on;
    g_try.old.clear();
    g_try.later.clear();
    if (!on)
        return;
    sync();
    g_try.registers = g;
    memcpy(g_try.clut, g_clut, sizeof g_clut);
    g_try.load = g_clut_load;
    g_try.later = g_later;
    g_try.later_free = g_later_free;
    memcpy(g_try.owner, g_owner, sizeof g_owner);
    g_try.owned = g_owned;
}
void gs_untry()
{
    if (!g_try.on)
        return;
    sync();
    g_try.on = false;
    // What waits now was sent since: it need not go into memory at all.
    g_hw_time++;
    for (uint32_t b = 0; b < 16384; b++)
        if (g_owner[b] != g_try.owner[b] || (g_owner[b] && !g_later[g_owner[b]].is(g_try.later[g_owner[b]])))
            g_hw_stamp[b] = g_hw_time;
    memset(g_owner, 0, sizeof g_owner);
    g_owned = 0;
    for (size_t k = g_try.old.size(); k-- > 0;) {
        const auto &o = g_try.old[k];
        hw_write(o.r);
        memcpy(g_mem + o.r.lo * 64, o.words.data(), o.words.size() * 4);
    }
    g_try.old.clear();
    g_later.swap(g_try.later);
    g_later_free.swap(g_try.later_free);
    memcpy(g_owner, g_try.owner, sizeof g_owner);
    g_owned = g_try.owned;
    g_try.later.clear();
    g = g_try.registers;
    memcpy(g_clut, g_try.clut, sizeof g_clut);
    g_clut_load = g_try.load;
    g_clut_changed = g_state_changed = true;
}

// The target a draw writes, with its first `rows` rows up to date.
static Hw *hw_target(bool depth, int psm, uint32_t bp, uint32_t bw, int rows)
{
    if (!depth)
        psm = PSMCT32;
    Hw *t = nullptr;
    for (Hw &o : g_hw)
        if (o.depth == depth && o.psm == psm && o.bp == bp && o.bw == bw)
            t = &o;
    if (!t) {
        g_hw.reserve(64);               // the pointers to them stay
        if (g_hw.size() == 64)
            return nullptr;
        g_hw.push_back(Hw{depth, psm, bp, bw, 0, {0, 0}, -1, 0, false, true});
        t = &g_hw.back();
    }
    if (rows > t->rows) {
        if (t->dirty)
            hw_store(*t);
        hw_flush();
        if (rows > t->height) {
            if (t->image >= 0)
                gl_free(t->image);
            t->height = std::max(rows, 512);
            t->image = gl_target((int)bw * 64, t->height, depth);
        }
        t->rows = rows;
        t->r = picture_range(psm, bp, bw, (uint32_t)rows);
        t->stale = true;
    }
    for (Hw &o : g_hw) {
        // Two depth buffers in one place (the shadows' and the picture's) are
        // kept apart: the game clears each before it uses it.
        if (&o == t || (o.depth && depth) || !overlap(o.r, t->r))
            continue;
        if (o.dirty) {
            hw_store(o);
            t->stale = true;
        }
        o.stale = true;
    }
    if (t->stale)
        hw_load(*t);
    return t;
}

static uint64_t hash(uint64_t h, const void *data, size_t bytes)
{
    const uint32_t *p = (const uint32_t *)data;
    uint32_t a = (uint32_t)h, b = (uint32_t)(h >> 32);
    for (size_t k = 0; k + 8 <= bytes; k += 8, p += 2) {
        a = (a ^ p[0]) * 0x9E3779B1u;
        a ^= a >> 15;
        b = (b ^ p[1]) * 0x85EBCA77u + a;
        b ^= b >> 13;
    }
    return (uint64_t)b << 32 | a;
}
// What memory holds in `r`, as a number. Kept until some of it changes.
static uint64_t hw_content(Range r)
{
    struct Seen { Range r; uint32_t stamp; uint64_t h; };
    static std::vector<Seen> seen(1024);
    uint32_t stamp = 0;
    for (uint32_t b = r.lo; b < r.hi; b++)
        stamp = std::max(stamp, g_hw_stamp[b]);
    Seen &s = seen[(r.lo * 7 + r.hi) & 1023];
    if (s.r.lo != r.lo || s.r.hi != r.hi || s.stamp != stamp || !s.h)
        s = Seen{r, stamp, hash(0x5162534435463748ull, g_mem + r.lo * 64, (r.hi - r.lo) * 256) | 1};
    return s.h;
}

// The card's copy of a texture in memory.
static bool hw_known(HwTexture &x)
{
    for (HwNew &n : g_hw_new)
        if (n.name == x.coming && n.image >= 0) {
            if (!x.times)
                gl_free(x.image);
            x.image = n.image;
            x.times = n.times;
            x.scaled = false;
            n.used = g_hw_pictures;
            return true;
        }
    return false;
}
static void hw_restored(HwTexture &x, int w, int h)
{
    if (x.times || hw_known(x)) {
        for (HwNew &n : g_hw_new)
            if (n.image == x.image)
                n.used = g_hw_pictures;
        return;
    }
    // Many come at once in a new room: some for each picture, or it is late.
    static uint32_t picture;
    static std::chrono::nanoseconds spent;
    if (picture != g_hw_pictures) {
        picture = g_hw_pictures;
        spent = {};
    }
    if (spent > std::chrono::milliseconds(4) && (!g_opt.headless || getenv("ROR_TEXTURES_LATE")))
        return;
    const auto start = std::chrono::steady_clock::now();
    struct Count {
        std::chrono::steady_clock::time_point from;
        ~Count() { spent += std::chrono::steady_clock::now() - from; }
    } count{start};
    static std::vector<uint32_t> pixels;
    int times = 0;
    const NewState now = new_take(x.coming, w, h, x.alpha, pixels, times);
    if (now == NEW_WAIT)
        return;
    if (now == NEW_READY) {
        g_hw_new.push_back(HwNew{x.coming, gl_texture(w * times, h * times, pixels.data(), true), times, g_hw_pictures});
        hw_known(x);
        return;
    }
    x.coming = 0;
}
// The game loads a palette, mostly one that it has sent again, for each texture: seen from its name alone that it is an old
// one, nobody needs its colours. What a load that waits takes, or the last one took, as a number; 0: none that is easy to say.
static uint64_t clut_source()
{
    const auto &l = g_clut_load;
    if (!l.waits)
        return l.source;
    if (!g_hw_scale || field(l.tex0, 55, 1) || field(l.tex0, 51, 4) > 1 || l.from.hi > 16384)
        return 0;
    uint32_t what[8] = {field(l.tex0, 51, 4) | (uint32_t)(l.from.hi - l.from.lo) << 8, field(l.tex0, 56, 5)};
    if (const uint16_t who = g_owner[l.from.lo]) {
        const Later &p = g_later[who];
        if (p.from->film)       // its columns have a name each, not one for the place that they are put to
            return 0;
        for (uint32_t b = l.from.lo; b < l.from.hi; b++)
            if (g_owner[b] != who)
                return 0;
        memcpy(what + 2, p.from->sum.v, 16);
        what[6] = (uint32_t)p.bits | p.bw << 8 | p.w << 16;
        what[7] = l.from.lo - p.bp;
    } else {
        for (uint32_t b = l.from.lo; b < l.from.hi; b++) {
            if (g_owner[b])
                return 0;
            what[2] = std::max(what[2], g_hw_stamp[b]);
        }
        what[3] = l.from.lo;
        what[4] = ~0u;
    }
    return hash(0x50616C65747465ull, what, sizeof what) | 1;
}
// Its colours' name, as hw_texture gives it, by where they come from.
struct HwPalette { uint64_t from, name; };
static HwPalette g_hw_palettes[1024];
static HwPalette *g_hw_named;               // the one of the draw that begins; null: its place is not easy to say
static bool palette_known(const Texture &t)
{
    g_hw_named = nullptr;
    const int bits = bits_of(t.psm) == 4 ? 4 : 8;
    if (field(g_clut_load.tex0, 56, 5) * 16 != t.csa || field(g_clut_load.tex0, 51, 4) != (uint32_t)t.cpsm || bits_of(field(g_clut_load.tex0, 20, 6)) != bits)
        return false;
    if (g_clut_load.waits && g_clut_load.under && hw_newer(g_clut_load.from))
        return false;                       // the card has a newer one
    const uint64_t source = clut_source();
    if (!source)
        return false;
    const uint32_t clear[] = {t.cpsm ? t.ta0 : 0, t.cpsm ? (uint32_t)t.aem : 0};
    const uint64_t from = hash(source, clear, sizeof clear);
    g_hw_named = &g_hw_palettes[(from ^ from >> 32) & 1023];
    if (g_hw_named->from == from && g_hw_named->name)
        return true;
    *g_hw_named = HwPalette{from, 0};
    return false;
}

// Before the card draws over `r`: the palette is taken as it was. But where the card had drawn already when its load came, the wait
// goes on: to take it now would bring the whole target back, for each frame, and a PS Vita needs some 10 ms for that. Whoever
// does want this palette still finds it by flush_clut().
static void flush_clut_undrawn(Range r)
{
    if (g_clut_load.waits && overlap(g_clut_load.from, r) && !(g_clut_load.under && hw_newer(g_clut_load.from)))
        flush_clut();
}

static const HwTexture &hw_texture(Texture &t)
{
    const int w = 1 << t.tw, h = 1 << t.th;
    const bool indexed = (t.psm & 7) >= 3;
    const Range r = exact_range(t.psm, t.bp[0], t.bw[0], (uint32_t)w, (uint32_t)h);
    hw_read_targets(r);
    const Later *const waits = later_texture(t);
    if (!waits)
        settle(r);
    uint64_t key = waits ? hash(0x4C61746572ull, waits->from->sum.v, 16) : hw_content(r);
    // Not where it is: the game loads the same one in another place each time.
    const uint32_t what[] = {(uint32_t)t.psm | (uint32_t)t.tw << 8 | (uint32_t)t.th << 16, waits ? waits->w : t.bw[0], t.ta0 | t.ta1 << 8 | (uint32_t)t.aem << 16,
                             waits ? 0 : t.bp[0] - r.lo};
    key = hash(key, what, sizeof what);
    if (indexed) {
        uint64_t name = g_hw_named ? g_hw_named->name : 0;
        if (!name) {
            const uint32_t n = bits_of(t.psm) == 4 ? 16 : 256;
            expand_palette(t, g_hw_palette, n);
            name = hash(0x4E616D65ull, g_hw_palette, 4 * n) | 1;
            if (g_hw_named)
                g_hw_named->name = name;
        }
        const uint32_t both[2] = {(uint32_t)name, (uint32_t)(name >> 32)};
        key = hash(key, both, sizeof both);
    }
    const float letters[2] = {g_enhance.letters, g_enhance.shade};
    if (letters[0] != 0.0f && g_hw_scale > 1)
        key = hash(key, letters, sizeof letters);
    if (g_enhance.textures != 0.0f)
        key ^= 0x9E3779B97F4A7C15ull;
    const auto known = g_hw_where.find(key);
    if (known != g_hw_where.end()) {
        HwTexture &x = g_hw_textures[known->second];
        x.used = g_hw_pictures;
        if (x.coming)
            hw_restored(x, w, h);
        return x;
    }
    if (waits)
        settle(r, true);
    if (indexed) {
        flush_clut();
        expand_palette(t, g_hw_palette);
        t.palette = g_hw_palette;
    }
    if (indexed && !(letters[0] != 0.0f && g_hw_scale > 1) && !new_wanted()) {
        // Nobody needs the colours of each texel here.
        static std::vector<uint8_t> indices;
        indices.resize((size_t)w * h);
        size_t many[256] = {}, clear = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                many[indices[(size_t)y * w + x] = (uint8_t)peek(t.psm, t.bp[0], t.bw[0], (uint32_t)x, (uint32_t)y, t.mem)]++;
        for (int c = 0; c < 256; c++)
            clear += g_hw_palette[c] >> 24 < 32 ? many[c] : 0;
        g_hw_where[key] = g_hw_textures.size();
        g_hw_textures.push_back(HwTexture{key, gl_texture(w, h, indices.data(), g_hw_palette), g_hw_pictures, false});
        g_hw_textures.back().cut_out = clear * 100 > indices.size() * 15;
        return g_hw_textures.back();
    }
    static std::vector<uint32_t> pixels;
    pixels.resize((size_t)w * h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            pixels[(size_t)y * w + x] = texel(t, 0, x, y);
    static std::vector<uint32_t> larger;
    const bool scaled = letters[0] != 0.0f && g_hw_scale > 1 && indexed && sharp_text(pixels, w, h, g_hw_scale, letters[1], larger);
    const int image = scaled ? gl_texture(w * g_hw_scale, h * g_hw_scale, larger.data()) : gl_texture(w, h, pixels.data());
    g_hw_where[key] = g_hw_textures.size();
    g_hw_textures.push_back(HwTexture{key, image, g_hw_pictures, scaled});
    size_t clear = 0;
    for (const uint32_t p : pixels)
        clear += p >> 24 < 32;
    g_hw_textures.back().cut_out = clear * 100 > pixels.size() * 15;
    if (new_wanted() && w * h >= 256) {
        const uint64_t name = new_name(pixels, w, h, g_hw_textures.back().alpha);
        new_dump(name, pixels, w, h);
        HwTexture &x = g_hw_textures.back();
        x.coming = name;
        if (g_enhance.textures == 0.0f || (!hw_known(x) && !new_exists(name)))
            x.coming = 0;
    }
    return g_hw_textures.back();
}

static void hw_forget()
{
    g_hw.clear();
    g_hw_textures.clear();
    g_hw_where.clear();
    g_hw_new.clear();
    g_hw_batch.clear();
    g_hw_frame = g_hw_depth = nullptr;
    g_hw_scene.frame = nullptr;
    g_hw_scene.triangles = 0;
    g_state_changed = true;
}

// All of the scene is drawn, and nothing flat (grain, texts) over it yet.
static void hw_scene_done()
{
    auto &s = g_hw_scene;
    if (s.frame && s.triangles > 300) {
        hw_flush();
        s.frame->scene = g_hw_pictures + 1;
        // How depth goes with distance: the camera's, so a picture half way
        // between two takes it from the one before. Its own vertices are
        // averages, whose depth and q do not agree.
        static float slope, zero;
        if (!g_try.on) {
            slope = s.q1 > s.q0 * 1.5f ? (s.z1 - s.z0) / (s.q1 - s.q0) : 0;
            zero = s.z0 - slope * s.q0;
        }
        if (g_enhance.corners != 0.0f && slope > 0 && s.depth->image >= 0 && s.frame->image >= 0)
            gl_corners(s.frame->image, s.depth->image, s.rows, zero, slope, ror_wide() ? 14.0f / 9 : 7.0f / 6, g_enhance.corners);
    }
    s.frame = nullptr;
    s.triangles = 0;
}

static uint64_t draw_rows(const Queue &q, Rows rows);

static bool g_hw_solid;                     // the draw is part of the scene
static bool g_hw_goes_on;                   // the same state again is the same draw: it reads nothing it draws
static bool g_hw_strips;                    // a strip is only its corners: see strip_quickly
// The registers as they were when the last draw began, and the palette. The game puts them back as they were behind each thing it
// draws, and sets them again for the next: then all is as hw_begin has worked it out already. It is another draw all the same, for
// the chip's side looks at a draw's corners together, and rounds as is right for them.
static struct { Registers is; uint64_t tex0, texclut; } g_hw_registers;
static bool g_registers_changed;            // since then, or since they were looked at: gs_write
static void hw_begin();
static inline void hw_begin_if_new()
{
    if (!g_state_changed) {
        if (!g_registers_changed)
            return;
        g_registers_changed = false;
        if (!memcmp(&g_hw_registers.is, (const Registers *)&g, sizeof(Registers)) && g_hw_registers.tex0 == g_clut_load.tex0 && g_hw_registers.texclut == g_clut_load.texclut) {
            sent(SENT_GS_AGAIN, 1);
            hw_flush();
            return;
        }
    }
    hw_begin();
}

static void hw_begin()
{
    sent(SENT_GS_BEGUN, 1);
    hw_flush();
    g_state_changed = g_registers_changed = g_hw_goes_on = g_hw_strips = false;
    Draw &d = g_hw_draw;
    d = Draw{};
    setup(d);
    choose_fast(d);
    const int rows = d.y1 + 1;
    const bool uses_z = d.zwrite || d.ztst >= 2, indexed = d.tme && (d.tex.psm & 7) >= 3;
    if (!d.fbw)
        return;
    // What the card draws over is a palette only as it was before.
    const Range frame = picture_range(d.fpsm, d.fbp, d.fbw, (uint32_t)rows), depth = picture_range(d.zpsm, d.zbp, d.fbw, (uint32_t)rows);
    flush_clut_undrawn(frame);
    if (uses_z)
        flush_clut_undrawn(depth);
    if (indexed && !palette_known(d.tex))
        flush_clut();
    // 16-bit pictures, masks of parts of a colour and wrapping colours: rare.
    bool parts = false;
    for (int k = 0; k < 32; k += 8) {
        const uint32_t m = d.fbmsk >> k & 255;
        parts |= m != 0 && m != 255;
    }
    g_hw_soft = is16(d.fpsm) || parts || (d.abe && !d.clamp) || (d.tme && d.tex.levels)
        || (uses_z && overlap(frame, depth));
    if (!g_hw_soft) {
        g_hw_frame = hw_target(false, d.fpsm, d.fbp, d.fbw, rows);
        g_hw_depth = uses_z ? hw_target(true, d.zpsm, d.zbp, d.fbw, rows) : nullptr;
        g_hw_soft = !g_hw_frame || (uses_z && !g_hw_depth);
    }
    if (g_hw_soft) {
        static bool told;
        if (!told)
            log("drawing: some of the picture is left to the processor (psm %X mask %X mips %d)", d.fpsm, d.fbmsk, d.tme ? d.tex.levels : 0);
        told = true;
        if (indexed) {
            flush_clut();
            expand_palette(d.tex, g_hw_palette);
            d.tex.palette = g_hw_palette;
        }
        return;
    }
    if (g_hw_scene.frame && d.ztst < 2 && ((g_hw_frame == g_hw_scene.frame && d.tme && d.fst) || (g_hw_depth == g_hw_scene.depth && d.zwrite)))
        hw_scene_done();
    if (d.fge && d.zwrite && d.ztst >= 2 && d.zpsm == PSMZ16S && !d.fst && d.fbw == 8) {
        if (g_hw_scene.frame != g_hw_frame) {
            hw_scene_done();
            g_hw_scene.q0 = 1e30f;
            g_hw_scene.q1 = 0;
        }
        g_hw_scene.frame = g_hw_frame;
        g_hw_scene.depth = g_hw_depth;
        g_hw_scene.rows = rows;
        g_hw_solid = true;
    } else {
        g_hw_solid = false;
    }
    GlState s;
    s.target = g_hw_frame->image;
    s.depth = g_hw_depth ? g_hw_depth->image : -1;
    s.x0 = d.x0; s.y0 = d.y0; s.x1 = d.x1; s.y1 = d.y1;
    s.ztst = d.ztst;
    s.zwrite = d.zwrite;
    s.zmax = hw_zmax(d.zpsm);
    for (int k = 0; k < 3; k++)
        s.write_rgb[k] = !(d.fbmsk >> 8 * k & 255);
    s.write_a = !(d.fbmsk >> 24) && (d.fpsm & 0xF) != 1;
    s.dest24 = (d.fpsm & 0xF) == 1;
    s.fge = d.fge;
    s.fogcol = d.fogcol;
    s.atst = d.ate ? d.atst : 1;
    s.aref = (int)d.aref;
    s.afail = d.afail;
    s.abe = d.abe;
    s.a = d.a; s.b = d.b; s.c = d.c; s.d = d.d; s.fix = (int)d.fix;
    s.pabe = d.pabe;
    s.fba = d.fba;
    s.date = d.date && (d.fpsm & 0xF) != 1;
    s.datm = d.datm;
    if (d.tme) {
        Texture &t = d.tex;
        s.tfx = d.tfx;
        s.tcc = d.tcc;
        s.fst = d.fst;
        s.tw = t.tw; s.th = t.th; s.wms = t.wms; s.wmt = t.wmt;
        s.minu = t.minu; s.maxu = t.maxu; s.minv = t.minv; s.maxv = t.maxv;
        s.mag_linear = t.mag_linear; s.min_linear = t.min_linear; s.lcm = t.lcm;
        s.k = t.k;
        s.l = (float)(1 << t.l);
        for (const Hw &o : g_hw)
            if (!o.depth && !o.stale && o.bp == t.bp[0] && o.bw == t.bw[0] && (t.psm == PSMCT32 || t.psm == PSMCT24)) {
                s.texture = o.image;
                s.texture_scaled = true;
                if (t.psm == PSMCT24) {
                    s.alpha24 = (int)t.ta0;
                    s.aem = t.aem;
                }
            }
        if (s.texture < 0) {
            const HwTexture &x = hw_texture(t);
            s.texture = x.image;
            s.texture_scaled = x.scaled;
            s.times = x.times;
            s.cut_out = x.cut_out && g_hw_solid && g_enhance.corners != 0.0f;
        }
        g_state_changed = false;        // hw_texture may bring a target back
    }
    g_hw_state = s;
    const Range texture = d.tme ? picture_range(d.tex.psm, d.tex.bp[0], d.tex.bw[0], 1u << d.tex.th) : Range{0, 0};
    const Range palette = indexed ? g_clut_load.from : Range{0, 0};
    const auto drawn = [&](Range r) { return overlap(r, frame) || (d.zwrite && overlap(r, depth)); };
    const bool reads = s.reads_picture();
    g_hw_goes_on = !reads && !drawn(texture) && !drawn(palette);
    if (g_hw_goes_on)
        g_hw_registers = {g, g_clut_load.tex0, g_clut_load.texclut};
    // Each corner of its own colour, and nobody asks how depth goes with distance (hw_scene_done).
    g_hw_strips = !reads && s.texture != s.target && d.iip && !(g_hw_solid && d.tme && g_enhance.corners != 0.0f);
}

static void vertex(uint32_t xy, uint32_t z, uint32_t fog, bool kick);
static void hw_enqueue(int type, const Vertex *v, int n)
{
    hw_begin_if_new();
    const Draw &d = g_hw_draw;
    if (!d.fbw)
        return;
    if (g_hw_soft) {
        static Queue one;
        one.clear();
        one.draws.push_back(d);
        Primitive p;
        p.draw = 0;
        p.type = type;
        p.top = d.y0;
        p.bottom = d.y1;
        for (int k = 0; k < 3; k++)
            p.v[k] = v[std::min(k, n - 1)];
        one.prims.push_back(p);
        const Range frame = picture_range(d.fpsm, d.fbp, d.fbw, (uint32_t)d.y1 + 1), depth = picture_range(d.zpsm, d.zbp, d.fbw, (uint32_t)d.y1 + 1);
        if (d.tme)
            for (int k = 0; k <= d.tex.levels; k++)
                hw_read(picture_range(d.tex.psm, d.tex.bp[k], d.tex.bw[k], (uint32_t)std::max(1, (1 << d.tex.th) >> k)));
        hw_write(frame);
        if (d.zwrite || d.ztst >= 2)
            hw_write(depth);
        g_state_changed = false;
        draw_rows(one, Rows{0, 1});
        return;
    }
    g_hw_frame->dirty = true;
    if (g_hw_depth && d.zwrite)
        g_hw_depth->dirty = true;
    const auto add = [&](float x, float y, float z, float s, float t, float q, const Vertex &c) {
        g_hw_batch.push_back(GlVertex{x, y, z, s, t, q, {c.c[0], c.c[1], c.c[2], c.c[3]}, c.fog});
    };
    const auto corner = [&](const Vertex &p, const Vertex &c) {
        g_hw_batch.push_back(GlVertex{p.x, p.y, (float)p.z, p.s, p.t, p.q, {c.c[0], c.c[1], c.c[2], c.c[3]}, p.fog});
    };
    switch (type) {
    case 0: case 1: case 2: {
        // As the processor does them: a run of pixels.
        const float dx = n > 1 ? v[1].x - v[0].x : 0, dy = n > 1 ? v[1].y - v[0].y : 0;
        const int steps = n > 1 ? std::max(1, std::min(4096, (int)ceilf(std::max(fabsf(dx), fabsf(dy))))) : 1;
        const Vertex &a = v[0], &b = v[n > 1 ? 1 : 0];
        if (g_hw_batch.corners.size() + 6 * (size_t)steps > GlTriangles::MOST)
            hw_flush();
        for (int i = 0; i < steps; i++) {
            const float f = (float)i / (float)steps;
            Vertex p = b;
            p.x = floorf(a.x + dx * f + 0.5f);
            p.y = floorf(a.y + dy * f + 0.5f);
            if (p.x < d.x0 || p.x > d.x1 || p.y < d.y0 || p.y > d.y1)
                continue;
            for (int k = 0; k < 4 && d.iip; k++)
                p.c[k] = a.c[k] + (b.c[k] - a.c[k]) * f;
            const float z = (float)(a.z + (b.z - a.z) * f), s = a.s + (b.s - a.s) * f, t = a.t + (b.t - a.t) * f, q = a.q + (b.q - a.q) * f;
            p.fog = a.fog + (b.fog - a.fog) * f;
            static const float at[6][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 0}, {1, 1}, {0, 1}};
            for (const float *k : at)
                add(p.x + k[0], p.y + k[1], z, s, t, q, p);
        }
        break;
    }
    case 6: {
        const Vertex &a = v[0], &b = v[1];
        const float q = d.fst ? 1.0f : b.q, z = (float)b.z;
        if (a.x == b.x || a.y == b.y)
            break;
        add(a.x, a.y, z, a.s, a.t, q, b);
        add(b.x, a.y, z, b.s, a.t, q, b);
        add(a.x, b.y, z, a.s, b.t, q, b);
        add(b.x, a.y, z, b.s, a.t, q, b);
        add(b.x, b.y, z, b.s, b.t, q, b);
        add(a.x, b.y, z, a.s, b.t, q, b);
        break;
    }
    default:
        if (g_hw_solid && d.tme) {
            g_hw_scene.triangles++;
            for (int k = 0; k < 3; k++) {
                if (v[k].q > g_hw_scene.q1) { g_hw_scene.q1 = v[k].q; g_hw_scene.z1 = (float)v[k].z; }
                if (v[k].q > 0 && v[k].q < g_hw_scene.q0) { g_hw_scene.q0 = v[k].q; g_hw_scene.z0 = (float)v[k].z; }
            }
        }
        for (int k = 0; k < 3; k++)
            corner(v[k], d.iip ? v[k] : v[2]);
    }
    if (g_hw_state.texture == g_hw_state.target || g_hw_state.reads_picture() || g_hw_batch.size() > 60000)
        hw_flush();
}

// Strips and fans in a packet as i3d makes them, for the card: all their corners at once. Here is how a corner is
// read, from the packet itself or from what gif.cpp made of it. Every number is one that a float holds, but a 32-bit depth.
struct PackedCorners {                      // `each` quadwords: ST, RGBAQ and XYZ2 or XYZF2 are the last three
    const uint32_t *p;
    uint32_t each;
    bool fog_first, xyzf;
    const uint32_t *last(uint32_t k) const { return p + (k * each + each - 1) * 4; }
    bool skips(uint32_t k) const { return last(k)[3] >> 15 & 1; }
    void ahead(uint32_t k) const { __builtin_prefetch(last(k + 5)); __builtin_prefetch(last(k + 5) - 8); }
    void at(uint32_t k, uint32_t (&xyz)[3]) const { memcpy(xyz, last(k), 12); }
    uint32_t first_fog(uint32_t k) const { return p[k * each * 4 + 3] >> 4 & 255; }
    uint32_t fog(uint32_t k) const { return xyzf ? last(k)[3] >> 4 & 255 : first_fog(k); }
    void texture(uint32_t k, float *stq) const { memcpy(stq, last(k) - 8, 12); }
    uint32_t colour(uint32_t k) const
    {
        const uint32_t *const c = last(k) - 4;
        return (c[0] & 255) | (c[1] & 255) << 8 | (c[2] & 255) << 16 | c[3] << 24;
    }
#ifdef __ARM_NEON
    int32x2_t place(uint32_t k) const { return vreinterpret_s32_u32(vand_u32(vld1_u32(last(k)), vdup_n_u32(0xFFFF))); }
    uint32x4_t colours(uint32_t k) const { return vandq_u32(vld1q_u32(last(k) - 4), vdupq_n_u32(255)); }
#endif
};
struct SentCorners {
    const SentCorner *p;
    bool fog_first, xyzf;
    bool skips(uint32_t k) const { return p[k].flags >> 15; }
    void ahead(uint32_t k) const { __builtin_prefetch(p + k + 8); }
    void at(uint32_t k, uint32_t (&xyz)[3]) const { xyz[0] = p[k].x, xyz[1] = p[k].y, xyz[2] = p[k].z; }
    uint32_t first_fog(uint32_t k) const { return p[k].fog >> 4 & 255; }
    uint32_t fog(uint32_t k) const { return xyzf ? p[k].flags >> 4 & 255 : first_fog(k); }
    void texture(uint32_t k, float *stq) const { memcpy(stq, p[k].stq, 12); }
    uint32_t colour(uint32_t k) const { return p[k].rgba; }
#ifdef __ARM_NEON
    int32x2_t place(uint32_t k) const { return vreinterpret_s32_u32(vget_low_u32(vmovl_u16(vld1_u16(&p[k].x)))); }
    uint32x4_t colours(uint32_t k) const
    {
        return vmovl_u16(vget_low_u16(vmovl_u8(vreinterpret_u8_u32(vld1_dup_u32(&p[k].rgba)))));
    }
#endif
};

#ifdef __ARM_NEON
// What is nearly all of the game: a strip as VU1's thread sends it, each corner of its own colour. A corner is in registers once,
// and all that is asked of it is done there. The corners that its triangles need, from the first of them on, go to `c`, three
// numbers for each triangle to `to`. In a strip those are always the last three that were made: one that is left out has the two before
// it made for the next, or they are there. How many were made; 0: one is deeper than a float says to the bit, make them the other way.
enum class Fog { ONE, FIRST, WITH_Z };          // the register's, the one before each corner, or XYZF2's
template <Fog FOG> static uint32_t strip_made(const SentCorner *p, uint32_t begin, uint32_t loops, int32x2_t start, float fog, GlVertex *c, uint32_t first, uint16_t *&index, GlBounds &bounds)
{
    float32x4_t low = vld1q_f32(bounds.low), high = vld1q_f32(bounds.high);
    uint8x8_t dark = vdup_n_u8(255), light = vdup_n_u8(0);
    uint32x2_t deepest = vdup_n_u32(0);
    const int32x2_t by = {-4, FOG == Fog::WITH_Z ? -4 : 0};
    const uint32x2_t bits = {255, FOG == Fog::WITH_Z ? 0xFFFFFF : ~0u}, second = {0, ~0u};
    const float32x2_t same = vdup_n_f32(fog);
    float *v = &c[first].x;
    uint16_t *to = index;
    uint32_t next = 0, three = first | (first + 1) << 16;          // less three: the last three's
    for (uint32_t k = begin; k < loops; k++) {
        __builtin_prefetch(p + k + 8);
        if (p[k].flags & 0x8000)
            continue;
        const SentCorner *from = p + (k - next >= 2 ? k - 2 : next), *const last = p + k;
        next = k + 1;
        do {
            const uint32x4_t a = vld1q_u32((const uint32_t *)from), b = vld1q_u32((const uint32_t *)from + 4);       // s t q z, xy flags rgba fog
            const int32x4_t place = vreinterpretq_s32_u32(vmovl_u16(vreinterpret_u16_u32(vget_low_u32(b))));
            const uint32x2_t with_fog = FOG == Fog::WITH_Z ? vreinterpret_u32_s32(vget_high_s32(place)) : vget_high_u32(b);
            const uint32x2_t end = vbsl_u32(second, vget_high_u32(a), vreinterpret_u32_u64(vshr_n_u64(vreinterpret_u64_u32(with_fog), 32)));
            const uint32x2_t fog_z = vand_u32(vshl_u32(end, by), bits);
            const float32x2_t fz = vcvt_f32_u32(fog_z), xy = vcvt_n_f32_s32(vsub_s32(vget_low_s32(place), start), 4);
            const float32x2_t st = vreinterpret_f32_u32(vget_low_u32(a)), q = vreinterpret_f32_u32(vget_high_u32(a));
            const float32x4_t at = vcombine_f32(xy, vext_f32(fz, st, 1));
            const uint8x8_t rgba = vreinterpret_u8_u32(vget_high_u32(b));
            vst1q_f32(v, at);                           // a GlVertex, from its first number to its last
            v += 4;
            vst1_f32(v, vext_f32(st, q, 1));
            v += 2;
            vst1q_f32(v, vcvtq_f32_u32(vmovl_u16(vget_low_u16(vmovl_u8(rgba)))));
            v += 4;
            vst1_lane_f32(v, FOG == Fog::ONE ? same : fz, 0);
            v++;
            low = vminq_f32(low, at);
            high = vmaxq_f32(high, at);
            dark = vmin_u8(dark, rgba);
            light = vmax_u8(light, rgba);
            deepest = vmax_u32(deepest, fog_z);
            three += 0x10001;
        } while (from++ != last);
        const uint32_t two = three - 0x30003;
        memcpy(to, &two, 4);
        to[2] = (uint16_t)((two >> 16) + 1);
        to += 3;
    }
    if (vget_lane_u32(deepest, 1) >> 24)
        return 0;
    const auto floats = [](uint8x8_t x) { return vcvtq_f32_u32(vmovl_u16(vget_low_u16(vmovl_u8(x)))); };
    vst1q_f32(bounds.low, low);
    vst1q_f32(bounds.high, high);
    vst1q_f32(bounds.dark, vminq_f32(vld1q_f32(bounds.dark), floats(dark)));
    vst1q_f32(bounds.light, vmaxq_f32(vld1q_f32(bounds.light), floats(light)));
    index = to;
    static_assert(sizeof(GlVertex) == 11 * 4, "what is written above");
    return (three & 0xFFFF) - first;
}
#endif

// The registers after a strip or a fan that ends with these two: as after all of its packet. The corners wait for left_made.
static inline void left_behind(const SentCorner &old, const SentCorner &last, bool fog_first, bool xyzf, uint64_t offset)
{
    uint32_t stq[3];
    memcpy(stq, last.stq, 12);
    g.st = stq[0] | (uint64_t)stq[1] << 32;
    g.rgbaq = last.rgba | (uint64_t)stq[2] << 32;
    memcpy(&g.q, &stq[2], 4);
    g.left[0] = old;
    g.left[1] = last;
    if (fog_first)
        g.fog = (uint64_t)(last.fog >> 4 & 255) << 56;
    else if (!xyzf)
        g.left[0].fog = g.left[1].fog = (uint32_t)field(g.fog, 56, 8) << 4;
    g.left_offset = offset;
    g.left_xyzf = xyzf;
    g.left_waits = true;
    g.count = 2;
}

// The registers are after it as after all of the packet. False: nothing done.
template <class From> static bool hw_corners(const From &from, uint32_t loops)
{
    const uint64_t prim = field(g.prmodecont, 0, 1) ? g.prim : g.prmode;
    const int type = field(g.prim, 0, 3);
    if (!g_hw_scale || g_skip_drawing || g_trace || g.count || (type != 4 && type != 5) || field(prim, 8, 1) || loops < 3)
        return false;
    uint32_t begin = 2;
    while (begin < loops && from.skips(begin))
        begin++;
    // A strip goes on from its last two corners, a fan from its first and its last.
    const uint64_t offset = g.ctx[field(prim, 9, 1)].xyoffset;
    const int32_t left = (int32_t)field(offset, 0, 16), top = (int32_t)field(offset, 32, 16);
    const auto leave = [&] {
        if constexpr (std::is_same<From, SentCorners>::value)
            return left_behind(from.p[type == 5 ? 0 : loops - 2], from.p[loops - 1], from.fog_first, from.xyzf, offset);
        for (const uint32_t k : {type == 5 ? 0 : loops - 2, loops - 1}) {
            Vertex &v = g.v[k == loops - 1];
            uint32_t xyz[3];
            from.at(k, xyz);
            v.x = (float)((int32_t)(xyz[0] & 0xFFFF) - left) / 16.0f;
            v.y = (float)((int32_t)(xyz[1] & 0xFFFF) - top) / 16.0f;
            v.z = from.xyzf ? xyz[2] >> 4 & 0xFFFFFF : xyz[2];
            if (from.fog_first)
                g.fog = (uint64_t)from.first_fog(k) << 56;
            v.fog = (float)(from.xyzf ? from.fog(k) : field(g.fog, 56, 8));
            from.texture(k, &v.s);
#ifdef __ARM_NEON
            vst1q_f32(v.c, vcvtq_f32_u32(from.colours(k)));
#else
            for (int n = 0; n < 4; n++)
                v.c[n] = (float)(from.colour(k) >> 8 * n & 255);
#endif
        }
        uint32_t stq[3];
        memcpy(stq, &g.v[1].s, 12);
        g.st = stq[0] | (uint64_t)stq[1] << 32;
        g.rgbaq = from.colour(loops - 1) | (uint64_t)stq[2] << 32;
        g.q = g.v[1].q;
        g.count = 2;
    };
    if (begin == loops) {                       // beside the picture, or its back to the eye: nothing of it draws
        leave();
        return true;
    }
    hw_begin_if_new();
    const Draw &d = g_hw_draw;
    if (!d.fbw || g_hw_soft || g_hw_state.texture == g_hw_state.target || g_hw_state.reads_picture())
        return false;
    g_hw_frame->dirty = true;
    if (g_hw_depth && d.zwrite)
        g_hw_depth->dirty = true;
    const float fog = (float)field(g.fog, 56, 8);
    const bool solid = g_hw_solid && d.tme, measured = solid && g_enhance.corners != 0.0f, flat = !d.iip, fogs = from.xyzf || from.fog_first;
    if (g_hw_batch.corners.size() + 3 * (size_t)loops > GlTriangles::MOST)
        hw_flush();
    // Each corner is made when the first of its triangles is: in a strip that turns its back to the eye, most never are.
    const size_t old = g_hw_batch.corners.size(), old_index = g_hw_batch.index.size();
    g_hw_batch.corners.resize(old + (flat ? 3 : 1) * (size_t)loops);
    g_hw_batch.index.resize(old_index + 3 * (size_t)(loops - 2));
    GlVertex *const c = g_hw_batch.corners.data();
    uint16_t *to = g_hw_batch.index.data() + old_index;
    uint32_t made = (uint32_t)old;
#ifdef __ARM_NEON
    const int32x2_t start = {left, top};
#endif
    g_hw_batch.bounded = false;
    const auto make = [&](uint32_t k) __attribute__((always_inline)) {
        GlVertex &v = c[made];
        uint32_t xyz[3];
        from.at(k, xyz);
#ifdef __ARM_NEON
        vst1_f32(&v.x, vcvt_n_f32_s32(vsub_s32(from.place(k), start), 4));
        vst1q_f32(v.c, vcvtq_f32_u32(from.colours(k)));
#else
        v.x = (float)((int32_t)(xyz[0] & 0xFFFF) - left) / 16.0f;
        v.y = (float)((int32_t)(xyz[1] & 0xFFFF) - top) / 16.0f;
        const uint32_t rgba = from.colour(k);
        for (int n = 0; n < 4; n++)
            v.c[n] = (float)(rgba >> 8 * n & 255);
#endif
        v.z = (float)(from.xyzf ? xyz[2] >> 4 & 0xFFFFFF : xyz[2]);
        from.texture(k, &v.s);
        v.fog = fogs ? (float)from.fog(k) : fog;
        if (measured) {
            if (v.q > g_hw_scene.q1) { g_hw_scene.q1 = v.q; g_hw_scene.z1 = v.z; }
            if (v.q > 0 && v.q < g_hw_scene.q0) { g_hw_scene.q0 = v.q; g_hw_scene.z0 = v.z; }
        }
        return made++;
    };
    const auto corner = [&](uint32_t k) __attribute__((noinline)) { return make(k); };
    // The first corner that is not made yet, and where the two before it are.
    uint32_t next = 0, before = 0, last = 0;
    for (uint32_t k = begin; k < loops; k++) {
        from.ahead(k);
        if (from.skips(k))
            continue;
        g_hw_scene.triangles += solid;
        if (flat) {                             // all of its last one's colour: nobody else's corners
            const uint32_t rgba = from.colour(k);
            for (const uint32_t n : {type == 5 ? 0 : k - 2, k - 1, k}) {
                *to++ = (uint16_t)corner(n);
                for (int i = 0; i < 4; i++)
                    c[made - 1].c[i] = (float)(rgba >> 8 * i & 255);
            }
            continue;
        }
        if (k != next) {
            if (type == 5) {
                if (!next)
                    before = corner(0);
            } else {
                before = k == next + 1 ? last : corner(k - 2);
            }
            last = corner(k - 1);
        }
        const uint32_t now = make(k);
        to[0] = (uint16_t)before;
        to[1] = (uint16_t)last;
        to[2] = (uint16_t)now;
        if (type != 5)
            before = last;
        last = now;
        to += 3;
        next = k + 1;
    }
    g_hw_batch.corners.resize(made);
    g_hw_batch.index.resize((size_t)(to - g_hw_batch.index.data()));
    if (g_hw_batch.size() > 60000)
        hw_flush();
    leave();
    return true;
}
bool gs_corners(const uint32_t *p, uint32_t loops, uint32_t each, bool fog_first, bool xyzf)
{
    sent(SENT_GS_CORNERS, g_hw_scale ? loops : 0);
    return hw_corners(PackedCorners{p, each, fog_first, xyzf}, loops);
}
#ifdef __ARM_NEON
// hw_corners for a strip that strip_made can do. False: nothing done but hw_begin.
static bool strip_quickly(const SentCorner *p, uint32_t loops, bool fog_first, bool xyzf)
{
    const uint32_t prim = (uint32_t)(g.prmodecont & 1 ? g.prim : g.prmode);
    if ((g.prim & 7) != 4 || g.count || !g_hw_scale || g_skip_drawing || g_trace || (prim >> 8 & 1) || loops < 3)
        return false;
    const uint64_t offset = g.ctx[prim >> 9 & 1].xyoffset;
    uint32_t begin = 2;
    while (begin < loops && p[begin].flags & 0x8000)
        begin++;
    if (begin != loops) {
        hw_begin_if_new();
        if (!g_hw_strips)
            return false;
        GlTriangles &t = g_hw_batch;
        if (t.corners.size() + loops > GlTriangles::MOST)
            hw_flush();
        const size_t old = t.corners.size(), old_index = t.index.size();
        if (!old)
            t.bounds = GlBounds();
        const bool bounded = !old || t.bounded;     // else they are looked for when all corners are there
        t.corners.resize(old + loops);
        t.index.resize(old_index + 3 * (size_t)(loops - 2));
        uint16_t *to = t.index.data() + old_index;
        const auto make = xyzf ? strip_made<Fog::WITH_Z> : fog_first ? strip_made<Fog::FIRST> : strip_made<Fog::ONE>;
        const uint32_t made = make(p, begin, loops, int32x2_t{(int32_t)(offset & 0xFFFF), (int32_t)(offset >> 32 & 0xFFFF)}, (float)(uint32_t)(g.fog >> 56),
                                   t.corners.data(), (uint32_t)old, to, t.bounds);
        t.corners.resize(old + made);
        t.index.resize(made ? (size_t)(to - t.index.data()) : old_index);
        if (!made)
            return false;
        t.bounded = bounded;
        g_hw_frame->dirty = true;
        if (g_hw_depth && g_hw_draw.zwrite)
            g_hw_depth->dirty = true;
        if (g_hw_solid && g_hw_draw.tme)
            g_hw_scene.triangles += (int)((t.index.size() - old_index) / 3);
        if (t.index.size() > 60000)
            hw_flush();
    }
    sent(SENT_GS_CORNERS_QUICK, loops);
    left_behind(p[loops - 2], p[loops - 1], fog_first, xyzf, offset);
    return true;
}
#endif
bool gs_corners(const SentCorner *p, uint32_t loops, bool fog_first, bool xyzf)
{
    sent(SENT_GS_CORNERS, g_hw_scale ? loops : 0);
#ifdef __ARM_NEON
    if (strip_quickly(p, loops, fog_first, xyzf))
        return true;
#endif
    return hw_corners(SentCorners{p, fog_first, xyzf}, loops);
}

// The picture on the screen, `out.width` by `out.height` of it.
static bool hw_picture(GsPicture &out, int psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y)
{
    for (Hw &t : g_hw) {
        if (t.depth || t.bp != bp || t.bw != bw || is16(psm) || x + out.width > t.bw * 64 || y + out.height > (uint32_t)t.height)
            continue;
        if ((int)y + out.height > t.rows || t.image < 0)
            return false;
        if (t.stale) {                  // a film: memory has it
            if (out.slot < 0 && !t.dirty)
                return false;
            hw_load(t);
        }
        hw_flush();
        if (g_hw_scene.frame == &t)
            hw_scene_done();
        // Each picture of the game's is shown twice at least.
        const bool scene = t.scene && g_hw_pictures + 1 - t.scene < 8 && (g_enhance.vignette != 0.0f || g_enhance.colour != 0.0f);
        const int n = g_hw_scale;
        out.width *= n;
        out.height *= n;
        if (out.slot >= 0 && (out.card = gl_show(t.image, (int)x * n, (int)y * n, out.width, out.height, out.slot, scene)) != 0)
            return true;
        out.pixels.resize((size_t)out.width * out.height);
        gl_read(t.image, (int)x * n, (int)y * n, out.width, out.height, out.pixels.data(), scene);
        for (uint32_t &p : out.pixels)
            p |= 0xFF000000;
        return true;
    }
    return false;
}

// In the copy after a fork the card is out of reach: the processor goes on.
static void hw_lost()
{
    gl_lost();
    settle(Range{0, 16384});
    if (g_hw_scale)
        hw_forget();
    g_hw_scale = 0;
    g_card_draws = false;
}

bool gs_wants_card()
{
    return g_enhance.resolution > 1 || g_enhance.card != 0.0f || g_enhance.smooth != 0.0f
        || g_enhance.textures != 0.0f || !g_opt.dump_textures.empty() || g_enhance.finegrain != 0.0f || g_enhance.corners != 0.0f || g_enhance.vignette != 0.0f || g_enhance.colour != 0.0f;
}
std::atomic<bool> g_card_draws{false};
extern "C" int ror_fine_grain()
{
#ifdef __vita__
    return 0;                   // gsgxm.cpp does not draw it: the game's own stays
#else
    return g_enhance.finegrain != 0.0f && g_card_draws;
#endif
}

// The grain over what is drawn so far: the scene, and not the texts to come.
static void hw_grain(uint64_t v)
{
    if (!g_hw_scale)
        return;
    hw_scene_done();
    hw_flush();
    const uint64_t frame = g.ctx[0].frame, sc = g.ctx[0].scissor;
    const int x0 = (int)field(sc, 0, 11), x1 = (int)field(sc, 16, 11), y0 = (int)field(sc, 32, 11), y1 = (int)field(sc, 48, 11);
    const uint32_t bw = field(frame, 16, 6);
    Hw *t = bw && x1 >= x0 && y1 >= y0 ? hw_target(false, (int)field(frame, 24, 6), field(frame, 0, 9) * 32, bw, y1 + 1) : nullptr;
    g_state_changed = true;
    if (!t)
        return;
    gl_grain(t->image, x0, y0, x1 - x0 + 1, y1 - y0 + 1, ror_wide() ? 14.0f / 9 : 7.0f / 6, (float)(v & 0xFFFF), (unsigned)(v >> 16 & 0xFFFF));
    t->dirty = true;
}

// Between two pictures: the option may have changed, unused textures go.
static void hw_turn()
{
    g_state_changed = true;
    int want = std::max(1, std::min(8, (int)g_enhance.resolution));
    if (!gs_wants_card())
        want = 0;
    if (g_hw_reset) {
        g_hw_reset = false;
        if (g_hw_scale) {
            hw_forget();
            gl_scale(g_hw_scale);
        }
    }
    if (want != g_hw_scale && (!want || gl_start())) {
        sync();
        hw_read(Range{0, 16384});
        hw_forget();
        if (want || g_hw_scale)
            gl_scale(want ? want : 1);
        g_hw_scale = want;
        g_card_draws = want != 0;
        g_clut_changed = true;
        log("drawing %d times the original resolution", want ? want : 1);
    }
    if (++g_hw_pictures % 64 == 0) {
        hw_flush();
        for (size_t k = 0; k < g_hw_textures.size();)
            if (g_hw_pictures - g_hw_textures[k].used > 300) {
                if (!g_hw_textures[k].times)
                    gl_free(g_hw_textures[k].image);
                g_hw_where.erase(g_hw_textures[k].key);
                g_hw_textures[k] = g_hw_textures.back();
                g_hw_textures.pop_back();
                if (k < g_hw_textures.size())
                    g_hw_where[g_hw_textures[k].key] = k;
                g_state_changed = true;
            } else {
                k++;
            }
        // Those a texture still in use shows were used no longer ago than it.
        for (size_t k = 0; k < g_hw_new.size();)
            if (g_hw_pictures - g_hw_new[k].used > 600) {
                gl_free(g_hw_new[k].image);
                g_hw_new[k] = g_hw_new.back();
                g_hw_new.pop_back();
            } else {
                k++;
            }
    }
}

static void enqueue(int type, const Vertex *v, int n)
{
    if (g_skip_drawing)
        return;
    if (g_hw_scale) {
        hw_enqueue(type, v, n);
        return;
    }
    static bool alone;                      // the draw reads what it writes
    static bool mixed;                      // its colours and its depths share memory
    static Target targets[2];
    static Range source;                    // its texture, when it is one picture
    if (g_state_changed || g_queue[g_filling].draws.empty()) {
        Draw d = {};
        setup(d);
        choose_fast(d);
        Target frame = {{0, 0}, d.fpsm, d.fbp, d.fbw}, depth = {{0, 0}, d.zpsm, d.zbp, d.fbw};
        const bool uses_z = d.zwrite || d.ztst >= 2;
        frame.r = picture_range(d.fpsm, d.fbp, d.fbw, d.y1 + 1);
        depth.r = picture_range(d.zpsm, d.zbp, d.fbw, d.y1 + 1);
        Target texture[7];
        const int levels = d.tme ? d.tex.levels + 1 : 0;
        for (int k = 0; k < levels; k++) {
            const Texture &t = d.tex;
            texture[k] = Target{{0, 0}, t.psm, t.bp[k], t.bw[k]};
            uint32_t h = std::max(1, (1 << t.th) >> k);
            if (t.wmt == 2)
                h = std::min(h, (uint32_t)(t.maxv >> k) + 1);
            texture[k].r = picture_range(t.psm, t.bp[k], t.bw[k], h);
        }
        flush_clut(frame.r);
        if (d.zwrite)
            flush_clut(depth.r);
        if (d.tme && (d.tex.psm & 7) >= 3)
            flush_clut();
        const Queue &q = g_queue[g_filling];
        bool clash = clashes(q.written, frame) || touches(q.read, frame.r);
        if (uses_z)
            clash |= clashes(q.written, depth) || touches(q.read, depth.r);
        alone = mixed = uses_z && overlap(frame.r, depth.r);
        targets[0] = frame;
        targets[1] = uses_z ? depth : frame;
        source = texture[0].r;
        for (int k = 0; k < levels; k++) {
            clash |= touches(q.written, texture[k].r);
            alone |= overlap(texture[k].r, frame.r) || (d.zwrite && overlap(texture[k].r, depth.r));
        }
        if (clash)
            submit();
        Queue &to = g_queue[g_filling];
        const bool indexed = d.tme && (d.tex.psm & 7) >= 3;
        if (indexed) {
            const Texture &t = d.tex;
            const Palette *p = to.palette.empty() || g_clut_changed ? nullptr : &to.palette.back();
            if (!p || p->csa != t.csa || p->ta0 != t.ta0 || p->ta1 != t.ta1 || p->cpsm != t.cpsm || p->aem != t.aem) {
                to.palette.push_back(Palette{{}, t.csa, t.ta0, t.ta1, t.cpsm, t.aem});
                expand_palette(t, to.palette.back().c);
            }
            g_clut_changed = false;
        }
        to.draws.push_back(d);
        to.palettes.push_back(indexed ? (uint32_t)to.palette.size() - 1 : kNoPalette);
        add_target(to.written, frame);
        if (uses_z)
            add_target(to.written, depth);
        for (int k = 0; k < levels; k++)
            add_target(to.read, texture[k]);
        g_state_changed = false;
    }
    Queue &q = g_queue[g_filling];
    const Draw &d = q.draws.back();
    if (g_trace) {
        static uint32_t last = ~0u;
        static const Queue *in;
        if (last != q.draws.size() || in != &q) {
            last = (uint32_t)q.draws.size();
            in = &q;
            fprintf(g_trace, "frame %X w%u psm%X mask%X  z %X psm%X w%d test%d  scissor %d %d %d %d  %s%s%s", d.fbp, d.fbw,
                    d.fpsm, d.fbmsk, d.zbp, d.zpsm, d.zwrite, d.ztst, d.x0, d.y0, d.x1, d.y1, d.iip ? "gouraud " : "",
                    d.fge ? "fog " : "", d.fst ? "uv " : "");
            if (d.tme)
                fprintf(g_trace, " tex %X w%u psm%X %dx%d fn%d tcc%d wrap%d%d mips%d", d.tex.bp[0], d.tex.bw[0], d.tex.psm,
                        1 << d.tex.tw, 1 << d.tex.th, d.tfx, d.tcc, d.tex.wms, d.tex.wmt, d.tex.levels);
            if (d.abe)
                fprintf(g_trace, " blend%d%d%d%d fix%X", d.a, d.b, d.c, d.d, d.fix);
            if (d.ate)
                fprintf(g_trace, " atest%d ref%X fail%d", d.atst, d.aref, d.afail);
            fputc('\n', g_trace);
        }
        fprintf(g_trace, " %d:", type);
        for (int k = 0; k < n; k++)
            fprintf(g_trace, "  %.1f %.1f %.0f st %.4g %.4g q %.4g c %.0f %.0f %.0f %.0f", v[k].x, v[k].y, v[k].z, v[k].s,
                    v[k].t, v[k].q, v[k].c[0], v[k].c[1], v[k].c[2], v[k].c[3]);
        fputc('\n', g_trace);
    }
    if (!d.fbw)
        return;
    Primitive p;
    p.type = type;
    p.draw = (uint32_t)q.draws.size() - 1;
    float x0 = v[0].x, x1 = x0, y0 = v[0].y, y1 = y0;
    for (int k = 0; k < 3; k++) {
        p.v[k] = v[std::min(k, n - 1)];
        x0 = std::min(x0, p.v[k].x);
        x1 = std::max(x1, p.v[k].x);
        y0 = std::min(y0, p.v[k].y);
        y1 = std::max(y1, p.v[k].y);
    }
    // One row and column more than it can touch, for the lines' rounding.
    p.top = std::max(d.y0, (int)y0 - 1);
    p.bottom = std::min(d.y1, (int)y1 + 1);
    const int left = std::max(d.x0, (int)x0 - 1), right = std::min(d.x1, (int)x1 + 1);
    if (p.top > p.bottom || left > right)
        return;
    const double area = (double)(p.bottom - p.top + 1) * (right - left + 1);
    if (alone && !mixed && !d.tex.levels && area >= kSmallQueue) {
        // The whole screen drawn on itself: all the threads, reading a copy.
        alignas(16) static uint32_t copy[kWords];
        Draw self = d;
        self.tex.mem = copy;
        const bool indexed = q.palettes.back() != kNoPalette;
        Palette palette = {};
        if (indexed)
            palette = q.palette[q.palettes.back()];
        sync();
        memcpy(copy + source.lo * 64, g_mem + source.lo * 64, (source.hi - source.lo) * 256);
        Queue &own = g_queue[g_filling];
        own.clear();
        own.draws.push_back(self);
        own.palettes.push_back(indexed ? 0 : kNoPalette);
        if (indexed)
            own.palette.push_back(palette);
        own.written.assign(targets, targets + 2);
        p.draw = 0;
        own.prims.push_back(p);
        own.area = area;
        submit();
        return;
    }
    if (alone) {
        // In order, as if there were one thread.
        static Queue one;
        static Palette palette;
        one.clear();
        one.draws.push_back(d);
        one.prims.push_back(p);
        one.prims[0].draw = 0;
        if (q.palettes.back() != kNoPalette) {
            palette = q.palette[q.palettes.back()];
            one.draws[0].tex.palette = palette.c;
        }
        sync();
        g_drawn += draw_rows(one, Rows{0, 1});
        return;
    }
    q.area += area;
    q.prims.push_back(p);
    if (q.prims.size() >= 8192 || q.draws.size() >= 2048)
        submit();
}

// What hw_corners has left behind: nearly always the next strip begins anew, and nobody asks.
static void left_made()
{
    g.left_waits = false;
    for (int k = 0; k < 2 && g.count; k++) {
        const SentCorner &c = g.left[k];
        Vertex &v = g.v[k];
        v.x = (float)((int32_t)c.x - (int32_t)field(g.left_offset, 0, 16)) / 16.0f;
        v.y = (float)((int32_t)c.y - (int32_t)field(g.left_offset, 32, 16)) / 16.0f;
        v.z = g.left_xyzf ? c.z >> 4 & 0xFFFFFF : c.z;
        v.fog = (float)((g.left_xyzf ? c.flags : c.fog) >> 4 & 255);
        memcpy(&v.s, c.stq, 12);
        for (int n = 0; n < 4; n++)
            v.c[n] = (float)(c.rgba >> 8 * n & 255);
    }
}

static void vertex(uint32_t xy, uint32_t z, uint32_t fog, bool kick)
{
    if (g.left_waits)
        left_made();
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
    if (kick)
        enqueue(type, g.v, need[type]);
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

// The formats most textures come in, a row at a time.
template <int PSM> static void put_rows(const uint8_t *data, uint32_t n)    // n pixels
{
    const uint32_t bp = field(g.bitbltbuf, 32, 14), bw = field(g.bitbltbuf, 48, 6);
    const uint32_t x0 = field(g.trxpos, 32, 11), y0 = field(g.trxpos, 48, 11);
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    const int across = PSM == PSMCT32 ? 6 : 7, down = PSM == PSMCT32 ? 5 : PSM == PSMT8 ? 6 : 7;   // a page
    uint8_t *byte = (uint8_t *)g_mem;
    for (uint32_t i = 0; i < n && g.ty < h;) {
        const uint32_t y = (y0 + g.ty) & 2047, end = i + std::min(n - i, std::max(w, g.tx + 1) - g.tx);
        const uint32_t row = bp + (y >> down) * (PSM == PSMCT32 ? bw : bw >> 1) * 32;
        const uint16_t *at = PSM == PSMCT32 ? g_page32[y & 31] : PSM == PSMT8 ? g_page8[y & 63] : g_page4[y & 127];
        // Nothing of `g` in the loop: a byte written could be any of it, and
        // the compiler would read it again for every pixel.
        const uint32_t many = end - i, pixels = (1u << across) - 1;
        const uint8_t *from = PSM == PSMCT32 ? data + 4 * i : data + i;
        uint32_t x = x0 + g.tx;
        for (uint32_t k = 0; k < many;) {               // a page's part of the row at a time
            const uint32_t page = row + ((x & 2047) >> across) * 32, part = std::min(many - k, pixels + 1 - (x & pixels));
            const uint16_t *to = at + (x & pixels);
            if (PSM == PSMCT32) {
                for (uint32_t c = 0; c < part; c++)
                    memcpy(&g_mem[(page * 64 + to[c]) & (kWords - 1)], from + 4 * (k + c), 4);
            } else if (PSM == PSMT8) {
                for (uint32_t c = 0; c < part; c++)
                    byte[(page * 256 + to[c]) & (4 * kWords - 1)] = from[k + c];
            } else {
                for (uint32_t c = 0; c < part; c++) {
                    const uint32_t n4 = i + k + c, a = (page * 512 + to[c]) & (8 * kWords - 1), v = data[n4 >> 1] >> 4 * (n4 & 1) & 15;
                    byte[a >> 1] = (uint8_t)(a & 1 ? (byte[a >> 1] & 0x0F) | v << 4 : (byte[a >> 1] & 0xF0) | v);
                }
            }
            k += part;
            x += part;
        }
        i = end;
        g.tx += many;
        if (g.tx >= w) {
            g.tx = 0;
            g.ty++;
        }
    }
}

void gs_image(const uint64_t *data, uint32_t count, const PictureRef *whole)
{
    if (!g.transfer)
        return;
    if (whole && g_hw_scale && !g.tx && !g.ty && !g.pending_bits) {
        const Spend time(SPENT_IMAGES);
        if ((*whole)->film ? film_put(*whole) : later_put(*whole)) {
            g.ty = field(g.trxreg, 32, 12);
            return;
        }
    }
    if (!g.tx && !g.ty && !g.pending_bits) {
        const Range to = block_range(field(g.bitbltbuf, 56, 6), field(g.bitbltbuf, 32, 14), field(g.bitbltbuf, 48, 6),
                                     field(g.trxpos, 32, 11), field(g.trxpos, 48, 11), field(g.trxreg, 0, 12), field(g.trxreg, 32, 12));
        flush_clut(to);
        sync_for_write(to);
        const uint32_t x = field(g.trxpos, 32, 11), y = field(g.trxpos, 48, 11), w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
        const Range touched = x || y ? to : exact_range(field(g.bitbltbuf, 56, 6), field(g.bitbltbuf, 32, 14), field(g.bitbltbuf, 48, 6), w, h);
        if (g_hw_scale && field(g.bitbltbuf, 56, 6) == PSMCT32 && w && h && (uint64_t)count * 2 >= (uint64_t)w * h)
            hw_write_picture(to, field(g.bitbltbuf, 32, 14), field(g.bitbltbuf, 48, 6), Part{(int)x, (int)y, (int)(x + w), (int)(y + h)}, touched);
        else
            hw_write(to, touched);
    }
    const Spend time(SPENT_IMAGES);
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
    switch (field(g.bitbltbuf, 56, 6)) {
    case PSMCT32: {
        const uint32_t bw = field(g.bitbltbuf, 48, 6), x = field(g.trxpos, 32, 11), y = field(g.trxpos, 48, 11), w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
        if (!g.tx && !g.ty && whole_blocks(bw, x, y, w, h) && (uint64_t)count * 2 >= (uint64_t)w * h) {
            block_rect<true>(field(g.bitbltbuf, 32, 14), bw, x, y, w, h, (uint32_t *)data, w);
            g.ty = h;
            return;
        }
        put_rows<PSMCT32>((const uint8_t *)data, count * 2);
        return;
    }
    case PSMT8: put_rows<PSMT8>((const uint8_t *)data, count * 8); return;
    case PSMT4: put_rows<PSMT4>((const uint8_t *)data, count * 16); return;
    }
    const uint64_t mask = (1ull << bits) - 1;
    for (uint32_t i = 0; i < count; i++)
        for (int b = 0; b < 64; b += bits)
            put_pixel((uint32_t)(data[i] >> b & mask));
}

static void local_copy()
{
    if (move_blocks())
        return;
    flush_clut();
    sync();
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12), dir = field(g.trxpos, 59, 2);
    const int from = field(g.bitbltbuf, 24, 6), to = field(g.bitbltbuf, 56, 6);
    hw_read(picture_range(from, field(g.bitbltbuf, 0, 14), field(g.bitbltbuf, 16, 6), std::min(2048u, field(g.trxpos, 16, 11) + h)));
    hw_write(picture_range(to, field(g.bitbltbuf, 32, 14), field(g.bitbltbuf, 48, 6), std::min(2048u, field(g.trxpos, 48, 11) + h)));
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
    sync();
    const uint32_t w = field(g.trxreg, 0, 12), h = field(g.trxreg, 32, 12);
    const int psm = field(g.bitbltbuf, 24, 6), bytes = bits_of(psm) / 8;
    hw_read(picture_range(psm, field(g.bitbltbuf, 0, 14), field(g.bitbltbuf, 16, 6), std::min(2048u, field(g.trxpos, 16, 11) + h)));
    uint8_t *p = (uint8_t *)out, *end = p + size;
    for (uint32_t y = 0; y < h; y++)
        for (uint32_t x = 0; x < w && bytes && p + bytes <= end; x++, p += bytes) {
            uint32_t v = peek(psm, field(g.bitbltbuf, 0, 14), field(g.bitbltbuf, 16, 6),
                              (field(g.trxpos, 0, 11) + x) & 2047, (field(g.trxpos, 16, 11) + y) & 2047);
            memcpy(p, &v, bytes);
        }
}

// The registers that are only kept for the draws to come. The others do something at once, or no draw goes by them.
static uint64_t *const *kept_registers()
{
    static uint64_t *at[0x50];
    for (int k = 0; k < 2; k++) {
        Context &c = g.ctx[k];
        at[0x08 + k] = &c.clamp, at[0x14 + k] = &c.tex1, at[0x18 + k] = &c.xyoffset, at[0x34 + k] = &c.miptbp1, at[0x36 + k] = &c.miptbp2, at[0x40 + k] = &c.scissor;
        at[0x42 + k] = &c.alpha, at[0x47 + k] = &c.test, at[0x4A + k] = &c.fba, at[0x4C + k] = &c.frame, at[0x4E + k] = &c.zbuf;
    }
    at[0x1A] = &g.prmodecont, at[0x1B] = &g.prmode, at[0x3B] = &g.texa, at[0x3D] = &g.fogcol, at[0x46] = &g.colclamp, at[0x49] = &g.pabe;
    return at;
}
static uint64_t *const *const g_kept_registers = kept_registers();

static void write_other(int reg, uint64_t v, bool goes_on);
void gs_write(int reg, uint64_t v)
{
    // The game sends all of its state for each thing it draws, changed or not. While the card makes a draw that `goes_on`, a value that
    // the register has already is nothing new, and another only something to look at when the next corner comes (hw_begin_if_new).
    const bool goes_on = g_hw_scale && g_hw_goes_on;
    if (uint64_t *const kept = (unsigned)reg < 0x50 ? g_kept_registers[reg] : nullptr) {
        if (!goes_on)
            g_state_changed = true;
        else if (*kept != v)
            g_registers_changed = true;
        *kept = v;
        return;
    }
    write_other(reg, v, goes_on);
}
// A function of its own: what it needs to begin with, the others don't.
__attribute__((noinline)) static void write_other(int reg, uint64_t v, bool goes_on)
{
    Context *c = g.ctx;
    switch (reg) {
    case 0x00:
        if (g.prim != (v & 0x7FF))
            (goes_on ? g_registers_changed : g_state_changed) = true;
        g.prim = v & 0x7FF;
        g.count = 0;
        break;
    case 0x01: g.rgbaq = v; break;
    case 0x02: g.st = v; break;
    case 0x03: g.uv = v; break;
    case 0x04: case 0x0C: vertex((uint32_t)v, field(v, 32, 24), field(v, 56, 8), reg == 0x04); break;
    case 0x05: case 0x0D: vertex((uint32_t)v, (uint32_t)(v >> 32), field(g.fog, 56, 8), reg == 0x05); break;
    case 0x06: case 0x07:
        // The same palette again, if it was the last one: unless somebody has written to memory since.
        if (goes_on && !g_state_changed && c[reg - 0x06].tex0 == v && ((field(v, 20, 6) & 7) < 3 || !field(v, 61, 3) || (g_clut_load.tex0 == v && g_clut_load.texclut == g.texclut)))
            break;
        (goes_on ? g_registers_changed : g_state_changed) = true;
        c[reg - 0x06].tex0 = v;
        load_clut(v);
        break;
    case 0x0A: g.fog = v; break;
    case 0x16: case 0x17: {                             // TEX2: TEX0's format and palette
        const uint64_t mask = 0xFFFFFFE003F00000ull;
        g_state_changed = true;
        c[reg - 0x16].tex0 = (c[reg - 0x16].tex0 & ~mask) | (v & mask);
        load_clut(c[reg - 0x16].tex0);
        break;
    }
    case 0x1C:                                          // a TEX0 looks at it
        g_state_changed |= !goes_on;
        g.texclut = v;
        break;
    case 0x3F: g_state_changed |= !goes_on; break;      // TEXFLUSH
    case 0x44: g_state_changed = true; g.dimx = v; break;
    case 0x45: g_state_changed = true; g.dthe = v; break;
    case 0x50: g.bitbltbuf = v; break;
    case 0x51: g.trxpos = v; break;
    case 0x52: g.trxreg = v; break;
    case 0x53:
        g.trxdir = v & 3;
        g.tx = g.ty = 0;
        g.pending = 0;
        g.pending_bits = 0;
        g.transfer = g.trxdir == 0;
        if (g_trace)
            fprintf(g_trace, "transfer %d: %X w%u psm%X -> %X w%u psm%X  %ux%u\n", (int)g.trxdir, field(g.bitbltbuf, 0, 14),
                    field(g.bitbltbuf, 16, 6), field(g.bitbltbuf, 24, 6), field(g.bitbltbuf, 32, 14),
                    field(g.bitbltbuf, 48, 6), field(g.bitbltbuf, 56, 6), field(g.trxreg, 0, 12), field(g.trxreg, 32, 12));
        if (g.trxdir == 2)
            local_copy();
        break;
    case 0x54: gs_image(&v, 1); break;
    case GS_GRAIN: hw_grain(v); break;
    default: break;         // SIGNAL, FINISH, LABEL, SCANMSK
    }
}

void gs_picture(GsPicture &out)
{
    const uint64_t dispfb = out.dispfb, display = out.display, smode2 = out.smode2;
    out.card = 0;
    sync();
    const uint32_t bp = field(dispfb, 0, 9) * 32, bw = field(dispfb, 9, 6), dbx = field(dispfb, 32, 11), dby = field(dispfb, 43, 11);
    const int psm = field(dispfb, 15, 5);
    out.width = (int)((field(display, 32, 12) + 1) / (field(display, 23, 4) + 1));
    out.height = (int)((field(display, 44, 11) + 1) / (field(display, 27, 2) + 1));
    if ((smode2 & 3) == 3)          // interlaced, each field shows the whole buffer
        out.height /= 2;
    out.width = std::min(out.width, 1024);
    out.height = std::min(out.height, 1024);
    if (g_hw_scale && hw_picture(out, psm, bp, bw, dbx, dby)) {
        hw_turn();
        return;
    }
    hw_read(picture_range(psm, bp, bw, std::min(2048u, dby + (uint32_t)out.height)));
    out.pixels.resize((size_t)out.width * out.height);
    for (int y = 0; y < out.height; y++)
        for (int x = 0; x < out.width; x++) {
            uint32_t v = peek(psm, bp, bw, (dbx + x) & 2047, (dby + y) & 2047);
            out.pixels[(size_t)y * out.width + x] = (is16(psm) ? from16(v) : v) | 0xFF000000;
        }
    hw_turn();
}

}  // namespace ror
