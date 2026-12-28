// The arithmetic test's part for VIF1's UNPACK, which SSE does in part on x86.
// The function is gif.cpp's own, so the file is included.
#include "../src/host/gif.cpp"

#include "arith.h"

#include <stdio.h>

namespace ror {
volatile long g_vsyncs;
bool smooth_between(Frame &, Frame &, std::vector<uint32_t> &) { return false; }
void smooth_restart_threads() {}
}

using namespace ror;

void test_unpack()
{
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
                unpack(3u << 29 | masked << 28 | vn << 26 | vl << 24 | num << 16 | (to & 3) << 14 | to >> 2,
                       data + at, data + at + 4 * unpack_words(vn, vl, num) + 4 * left);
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
