// The arithmetic test's part for VIF1's UNPACK, which SSE does in part on x86.
// The function is gif.cpp's own, so the file is included. And the GIF's packets of
// corners, as far as the graphics card's side gets them (gs_corners in gs.cpp).
#include "../src/host/gif.cpp"

#include "arith.h"
#include "host/gsgl.h"

#include <stdio.h>

namespace ror {
volatile long g_vsyncs;
bool smooth_between(Frame &, Frame &, Words &) { return false; }
void smooth_restart_threads() {}
extern void (*g_drawn_by)(const GlState &, const GlTriangles &);
}

using namespace ror;

void test_unpack()
{
    g_vu1.mem = g_vu1_mem;                  // no gfx_reset yet
    static uint8_t data[8192];
    Random r(60);
    for (uint8_t &b : data)
        b = (uint8_t)(r.bits() >> 24);
    for (uint32_t vn = 0; vn < 4; vn++)
        for (uint32_t vl = 0; vl < 4; vl++) {
            char name[32];
            snprintf(name, sizeof name, "V%u-%u", (unsigned)vn + 1, vl == 3 ? 5u : 32u >> vl);
            group("vif", name);
            for (int n = 0; n < 120; n++) {
                g_vif.cl = 1 + r.below(6);
                g_vif.wl = 1 + r.below(6);
                g_vif.mode = r.below(4) ? 0 : 1 + r.below(2);
                g_vif.mask = r.bits();
                g_vif.tops = r.below(1024);
                for (int k = 0; k < 4; k++) {
                    g_vif.row[k] = r.bits();
                    g_vif.col[k] = r.bits();
                }
                for (uint32_t k = 0; k < 4096; k++) {
                    const uint32_t v = k * 2654435761u;
                    memcpy(g_vu1_mem + 4 * k, &v, 4);
                }
                const uint32_t num = 1 + r.below(40), at = 4 * r.below(16);
                const uint32_t to = r.below(4096), masked = r.below(2), left = r.below(8);
                const uint32_t code = 3u << 29 | masked << 28 | vn << 26 | vl << 24 | num << 16 | (to & 3) << 14 | to >> 2;
                const uint32_t words = unpack_words(g_vif, vn, vl, num);
                uint32_t took = words;
                if (!unpack_plain(g_vu1, code, num, (const uint32_t *)(data + at), words + left, took))
                    unpack(g_vu1, code, data + at, data + at + 4 * words + 4 * left);
                if (took != words)
                    log("an UNPACK of %u words, not %u", (unsigned)took, (unsigned)words);
                uint32_t sum = 2166136261u;
                for (uint32_t k = 0; k < 4096; k++) {
                    uint32_t v;
                    memcpy(&v, g_vu1_mem + 4 * k, 4);
                    sum = (sum ^ v) * 16777619;
                }
                row();
                value(sum);
                values(g_vif.row, 4);
            }
        }
}

// ------------------------------------------------------------ packets of corners

static uint32_t g_triangles, g_sum;
static void drawn(const GlState &s, const GlTriangles &v)
{
    // Only the triangles, for when they are given does not matter.
    for (size_t k = 0; k < v.size(); k++) {
        const GlVertex &p = v[k];
        uint32_t words[12];
        memcpy(words, &p, 44);
        words[11] = (uint32_t)(s.x1 * 512 + s.y1);
        for (const uint32_t w : words)
            g_sum = (g_sum ^ w) * 16777619;
    }
    g_triangles += (uint32_t)v.size() / 3;
}

void test_gif()
{
    static const struct { const char *name; uint32_t regs, each; } kinds[] = {
        {"ST-RGBAQ-XYZ2", 0x512, 3}, {"ST-RGBAQ-XYZF2", 0x412, 3}, {"FOG-ST-RGBAQ-XYZ2", 0x512A, 4}, {"FOG-ST-RGBAQ-XYZF2", 0x412A, 4},
        {"NOP-ST-RGBAQ-XYZF2", 0x412F, 4}, {"RGBAQ-ST-XYZ2", 0x521, 3}, {"UV-RGBAQ-XYZF2", 0x413, 3}, {"ST-RGBAQ-XYZF3", 0xC12, 3}};
    g_drawn_by = drawn;
    g_enhance.card = 1;
    gfx_reset();
    Stage::inline_jobs = true;              // no threads, who would be there at the end
    GsPicture p;
    p.dispfb = 8 << 9;
    p.display = (uint64_t)511 << 32 | (uint64_t)447 << 44;
    gfx_picture(p);                         // the card takes over after a picture
    std::vector<std::vector<uint32_t>> later;
    for (const auto &kind : kinds) {
        group("gif", kind.name);
        for (uint32_t n = 0; n < 160; n++) {
            Random r(n * 64 + kind.regs);
            const uint32_t loops = 1 + r.below(40), type = r.below(3) ? 4 + r.below(2) : 1 + r.below(6);
            static std::vector<uint32_t> words;
            words.clear();
            const auto put = [&](uint64_t lo, uint64_t hi) {
                for (const uint32_t w : {(uint32_t)lo, (uint32_t)(lo >> 32), (uint32_t)hi, (uint32_t)(hi >> 32)})
                    words.push_back(w);
            };
            put(1ull << 60 | 0x8000 | 6, 0xE);
            put(8ull << 16 | (uint64_t)(r.below(4) ? 0 : r.bits() & 0xFF000000) << 32, 0x4C);       // FRAME_1
            put(0xE0 | 0ull << 24 | (uint64_t)r.below(2) << 32, 0x4E);                              // ZBUF_1
            put((uint64_t)r.below(65536) << 32 | r.below(65536), 0x18);                              // XYOFFSET_1
            put((uint64_t)(300 + r.below(200)) << 16 | (uint64_t)(200 + r.below(200)) << 48, 0x40);  // SCISSOR_1
            put(1 << 16 | (uint64_t)(1 + r.below(3)) << 17, 0x47);                                   // TEST_1
            put((uint64_t)r.bits() << 32, 0x0A);                                                     // FOG
            const bool prim = r.below(8) != 0;      // else a strip may go on
            put((uint64_t)kind.each << 60 | (prim ? 1ull << 46 : 0) | (uint64_t)(type | r.below(2) << 3 | r.below(2) << 5) << 47 | 0x8000 | loops, kind.regs);
            for (uint32_t k = 0; k < loops; k++)
                for (uint32_t c = 0; c < kind.each; c++) {
                    const uint32_t reg = kind.regs >> 4 * c & 15;
                    uint32_t w[4] = {r.bits(), r.bits(), r.bits(), r.bits()};
                    if (reg == 2)
                        for (uint32_t &v : w)
                            v = r.usual(110, 20);
                    if (reg != 2 && r.below(8))
                        w[3] &= ~0x8000u;
                    if (reg == 4 && r.below(2))
                        w[2] &= 0xFFFF;
                    words.insert(words.end(), w, w + 4);
                }
            g_sum = 2166136261u;
            g_triangles = 0;
            const uint32_t all = (uint32_t)words.size() / 4, first = r.below(3) ? all : 1 + r.below(all);
            gif(2, (const uint8_t *)words.data(), first);
            gif(2, (const uint8_t *)(words.data() + 4 * first), all - first);
            gfx_picture(p);                 // what waits is drawn
            row();
            value(g_triangles);
            value(g_sum);
            if (prim && n % 3 == 0)
                later.push_back(words);
        }
    }
    // Each again from VU1's memory, and then a strip that goes on from its last corners: nothing is written here unless
    // it differs from what the GIF makes of the packet as it is. Some have no corner that draws.
    Random r(61);
    for (std::vector<uint32_t> &all : later) {
        enum { TAG = 7 };                       // before it the registers
        const uint32_t each = all[4 * TAG + 1] >> 28;
        const bool none = !r.below(4);
        for (size_t w = 4 * (TAG + each) + 3; none && w < all.size(); w += 4 * each)
            all[w] |= 0x8000;
        const uint32_t *const from = all.data() + 4 * TAG, many = (uint32_t)all.size() - 4 * TAG;
        uint32_t sums[2];
        for (int way = 0; way < 2; way++) {
            g_sum = 2166136261u;
            gif(2, (const uint8_t *)all.data(), TAG);
            if (way) {
                const uint32_t at = r.below(1024);
                for (uint32_t w = 0; w < many; w++)
                    memcpy(g_vu1_mem + (16 * at + 4 * w) % kVuMem, from + w, 4);
                {
                    FloatMode mode;             // as a program does it
                    kick(g_vu1, at);
                }
                send_batch();
            } else {
                gif(2, (const uint8_t *)from, many / 4);
            }
            uint32_t more[4 + 4 * 6] = {0x8002, 3u << 28, 0x512, 0};
            for (uint32_t w = 0; w < 24; w++)
                more[4 + w] = w % 4 == 3 ? 0 : 1000 * w;
            gif(2, (const uint8_t *)more, 7);
            gfx_picture(p);
            sums[way] = g_sum;
        }
        if (sums[0] != sums[1])
            value(sums[1]);
    }
    g_drawn_by = nullptr;
    g_enhance.card = 0;
    gfx_picture(p);
    Stage::inline_jobs = false;
}
