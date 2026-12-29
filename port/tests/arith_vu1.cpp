// The arithmetic test's part for the routines of VU1's program that the port has in
// C++ (host/vu1.cpp): each of them on made-up models. Against the program itself they
// are compared with -DROR_VU_CHECK=ON and the game; here one processor with another.
#include "host/vu.h"

#include "arith.h"

#include <string.h>

#include <algorithm>

namespace ror { bool vu1_routines(Vu &v, uint32_t pc); }
using namespace ror;

alignas(16) static uint8_t g_mem[0x4000], g_none[0x4000];
static uint32_t g_sum;

static void sum_up(const void *data, size_t words)
{
    for (size_t k = 0; k < words; k++) {
        uint32_t v;
        memcpy(&v, (const uint8_t *)data + 4 * k, 4);
        g_sum = (g_sum ^ v) * 16777619u;
    }
}
static VuReg &at(uint32_t q) { return ((VuReg *)g_mem)[q & 1023]; }
static float real(Random &r, float most) { return ((float)r.below(1 << 20) / (float)(1 << 19) - 1.0f) * most; }

// A strip of `n` corners and `n` model vertices, a list with one routine, and all the
// places that it may read. `wild`: any numbers at all here and there.
static void routine(const char *name, uint32_t place, uint32_t second = 0, bool cut = false, bool few = false)
{
    enum { TOP = 100, PLACES = 20, COLOURS = 60, INDICES = 100, LIST = 140 };
    Vu v = {};
    v.micro = g_none;
    v.mem = g_mem;
    v.micro_mask = 2047;
    v.mem_mask = 1023;
    v.xgkick = [](Vu &u, uint32_t q) { sum_up(u.mem + 16 * (q & 1023), std::min(1024 - (q & 1023), 160u) * 4); };
    v.top = TOP;
    group("vu1-routines", name);
    for (int n = 0; n < 60; n++) {
        Random r(place * 1000 + (uint32_t)n + (cut ? 500 : 0) + (few ? 250 : 0) + second);
        FloatMode mode;
        const bool wild = n % 4 == 3;
        const uint32_t count = 3 + r.below(34), first = r.below(3);
        for (uint32_t q = 0; q < 1024; q++)
            for (int k = 0; k < 4; k++)
                at(q).f[k] = real(r, 4);
        const auto matrix = [&](uint32_t q, float most, float move, float w) {
            for (uint32_t c = 0; c < 4; c++)
                for (int k = 0; k < 4; k++)
                    at(q + c).f[k] = k == 3 ? (c == 3 ? w : c == 2 ? 1.0f : 0.0f) : real(r, c == 3 ? move : most);
        };
        matrix(978, 1, 20, 1);
        matrix(982, 1, 20, 1);
        matrix(986, 1, 0, 1);
        matrix(989, 1, 0, 1);
        matrix(994, cut ? 2.0f : 300.0f, cut ? 10.0f : 2000.0f, 90);
        matrix(998, 1.5f, 5, cut ? 8.0f : 60.0f);
        for (int k = 0; k < 4; k++) {
            at(1002).f[k] = k < 2 ? 256.0f : 1000.0f;       // from the clipping space to the screen
            at(1003).f[k] = k < 2 ? 2048.0f : 4000.0f;
            at(1013).f[k] = 0.5f + real(r, 0.4f);
            at(1014).f[k] = real(r, 60);
            at(1015).f[k] = real(r, 1);
        }
        at(1016).f[2] = 300;
        at(1016).f[3] = -2000;
        for (uint32_t k = 0; k < 80; k++) {
            at(476 + k).f[3] = 1;
            at(TOP + PLACES + k % 40).f[2] = 1;
            for (int c = 0; c < 4; c++)
                at(TOP + COLOURS + k % 40).f[c] = (float)r.below(256) / 128.0f;
        }
        for (uint32_t k = 0; k < 40; k++)
            for (int c = 0; c < 4; c++)
                at(TOP + INDICES + k).u[c] = c ? 0 : (first + r.below(count)) | (r.below(5) ? 0 : 0x8000);
        if (place != 0x015) {
            for (uint32_t k = 0; k < 80; k++) {             // positions as 015 leaves them
                at(636 + k).f[3] = 20 + real(r, few ? 9.0f : 18.0f);
                for (int c = 0; c < 3; c++)
                    at(636 + k).f[c] = real(r, few ? (r.below(12) ? 8.0f : 60.0f) : cut ? 40.0f : 30000.0f);
            }
        }
        if (wild)
            for (uint32_t k = 0; k < 40; k++)
                at(476 + r.below(400)).u[r.below(4)] = r.number();
        at(1011).u[0] = first;
        at(1011).u[1] = cut ? 0x8000 : 0;
        at(1011).u[3] = count;
        at(1012).u[1] = 0x302EC000 | (r.below(2) ? 1 : 0);
        at(1018).u[0] = PLACES;
        at(1018).u[1] = COLOURS;
        at(1018).u[2] = INDICES;
        at(1018).u[3] = count;
        at(1023).u[2] = 280;
        at(1023).u[3] = 460;
        at(TOP).u[0] = place;
        at(TOP).u[1] = second ? second : (n & 1) ? 0x3F800000 : 0xBF800000;
        if (second)
            at(TOP).u[2] = second - 9;
        v.next_pc = 0;
        g_sum = 2166136261u;
        row();
        value(vu1_routines(v, 8));
        value(v.next_pc);
        sum_up(g_mem, 4096);
        value(g_sum);
        values(&at(716 + first), 4);
        values(&at(636 + first), 4);
    }
}

void test_vu1_routines()
{
    routine("copy", 0x190, 700);
    routine("positions", 0x015);
    routine("positions-cut", 0x015, 0, true);
    routine("no-light", 0x15E);
    routine("directional", 0x039);
    routine("shine", 0x066);
    routine("point", 0x0C8);
    routine("spot", 0x19A);
    routine("texture", 0x321, 978);
    routine("matrix", 0x389);
    routine("away", 0x168);
    routine("strip", 0x3DC);
    routine("strip-made", 0x3DE);
    routine("strip-cut", 0x3DC, 0, true);
    routine("strip-made-cut", 0x3DE, 0, true);
    routine("strip-near", 0x3DC, 0, true, true);        // few corners outside, as in the game
}
