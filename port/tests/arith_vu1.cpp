// The arithmetic test's part for the routines of VU1's program that the port has in
// C++ (host/vu1.cpp): each of them on made-up models. Against the program itself they
// are compared with -DROR_VU_CHECK=ON and the game; here one processor with another.
#include "host/vu.h"

#include "arith.h"

#include <stdio.h>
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

// What a routine says that it reads and writes (VuTrack), for who runs a program before its turn. The memory `before`
// again, with all that it does not say it reads made anything else: it must send the same and write the same, and these
// writes put into `before` must give what the routine alone makes of it. Null, or what is not so.
static uint32_t g_sent_sum, g_seen, g_given_up;
static void sent_too(Vu &v, uint32_t q)
{
    const auto word = [&](uint32_t row, uint32_t k) { return ((const VuReg *)v.mem)[(q + row) & 1023].u[k]; };
    const auto add = [&](uint32_t w) { g_sent_sum = (g_sent_sum ^ w) * 16777619u; };
    add(q);
    for (uint32_t k = 0; k < 4; k++)
        add(word(0, k));
    for (uint32_t j = 0; j < std::min(word(0, 0) & 0x7FFF, 200u); j++) {      // a strip's or a fan's: FOG has its w alone, ST no w
        add(word(4 * j + 1, 3));
        for (uint32_t k = 0; k < 3; k++)
            add(word(4 * j + 2, k));
        for (uint32_t k = 0; k < 8; k++)
            add(word(4 * j + 3 + k / 4, k % 4));
    }
}
static const char *tracked(const Vu &of, uint32_t pc, uint8_t *before, Random &r)
{
    static uint8_t mem[2][0x4000], whole[0x4000], after[0x4000];
    ((VuReg *)before)[1023].u[0] = 0x8000;                  // as in the game: what it sends to wait
    memcpy(after, before, sizeof after);
    Vu alone = of;
    alone.mem = after;
    alone.xgkick = [](Vu &, uint32_t) {};
    vu1_routines(alone, pc);
    static VuTrack track[2];
    uint32_t sums[2];
    bool answers[2];
    for (int way = 0; way < 2; way++) {
        VuTrack &t = track[way] = VuTrack{};
        VuReg *const m = (VuReg *)mem[way];
        memcpy(m, before, 0x4000);
        for (uint32_t q = 0; q < 1024; q++)
            for (uint32_t k = 0; k < 4; k++)
                if ((q >= VuTrack::SCRATCH && q < VuTrack::SCRATCH_END) || (q >= VuTrack::KEPT && q < VuTrack::KEPT_END))
                    m[q].u[k] = VuTrack::NOTHING;
                else if (way && !(track[0].need[k == 3][q / 32] >> q % 32 & 1))
                    m[q].u[k] = r.bits();
        static Vu v;
        v = of;
        v.mem = mem[way];
        v.xgkick = sent_too;
        v.track = &t;
        g_sent_sum = 2166136261u;
        answers[way] = vu1_routines(v, pc);
        sums[way] = g_sent_sum;
        if (t.lost) {
            g_given_up += !way;
            return way ? "given up, but not the first time" : nullptr;
        }
        for (uint32_t w = VuTrack::SCRATCH / 32; w < 32; w++)
            for (uint32_t bits = t.need[0][w] | t.need[1][w], q = 32 * w; bits; bits >>= 1, q++)
                if (bits & 1 && ((q >= VuTrack::SCRATCH && q < VuTrack::SCRATCH_END) || (q >= VuTrack::KEPT && q < VuTrack::KEPT_END)))
                    return "it reads of the cutter's";
    }
    g_seen++;
    if (memcmp(track[0].need, track[1].need, sizeof track[0].need) || memcmp(track[0].wrote, track[1].wrote, sizeof track[0].wrote))
        return "not the same places";
    if (sums[0] != sums[1] || !answers[0] || !answers[1])
        return "not the same sent";
    memcpy(whole, before, sizeof whole);
    for (int way = 0; way < 2; way++) {
        const VuReg *const m = (const VuReg *)mem[way];
        for (uint32_t q = 0; q < 1024; q++)
            for (uint32_t k = 0; k < 4; k++) {
                const bool own = (q >= VuTrack::SCRATCH && q < VuTrack::SCRATCH_END) || (q >= VuTrack::KEPT && q < VuTrack::KEPT_END);
                if (own ? m[q].u[k] != VuTrack::NOTHING : track[way].wrote[k == 3][q / 32] >> q % 32 & 1)
                    ((VuReg *)whole)[q].u[k] = m[q].u[k];
            }
        if (memcmp(whole, after, sizeof whole))
            return way ? "not the same written" : "not all of its writes";
    }
    return nullptr;
}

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
        static uint8_t before[sizeof g_mem];
        memcpy(before, g_mem, sizeof before);
        g_sum = 2166136261u;
        row();
        value(vu1_routines(v, 8));
        value(v.next_pc);
        sum_up(g_mem, 4096);
        value(g_sum);
        values(&at(716 + first), 4);
        values(&at(636 + first), 4);
        if (const char *what = tracked(v, 8, before, r)) {   // nothing is written here unless
            fprintf(stderr, "%s %d: %s\n", name, n, what);
            value(0xBAD);
        }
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
    fprintf(stderr, "VU1 before its turn: %u the same, %u given up\n", g_seen, g_given_up);
}
