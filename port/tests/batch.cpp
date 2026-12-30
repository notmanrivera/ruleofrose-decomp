// How long the GS's own thread takes for a picture, and for what: a made-up room with the proportions of the game's slowest one
// (840 draws of 63316 corners, strips as VU1 sends them, the registers and the textures between them), from the packets
// (host/gif.cpp: run_packets) through host/gs.cpp up to the orders for the graphics card.
//   batch [TIMES [SEED [WAY [PART]]]]       WAY: one of the shapes alone, from 0 on; PART: a room of so many times fewer draws
// The times are worth reading on a PS Vita alone, where it is rorbatch.vpk: it draws with the console's chip (host/gsgxm.cpp),
// needs no disc and writes ux0:data/ruleofrose/batch.txt. Everywhere it says whether each triangle came as it was made.
// On a PC, or for ARM under qemu, it ends at gsgl.h; or, where vitasdk's headers are (-DROR_GXM_HEADERS), at a stand-in for the chip's
// library (chip_apart.cpp).
#include "../src/host/gif.cpp"

#include "arith.h"
#include "chip_apart.h"
#include "host/gsgl.h"

#include <stdarg.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __vita__
#include <psp2/power.h>
// As room.cpp has them.
extern "C" {
extern const unsigned int sceUserMainThreadStackSize = 1 << 20;
unsigned int _pthread_stack_default_user = 256 << 10, _newlib_heap_size_user = 64 << 20;
}
#endif

RorEnhance g_enhance;

namespace ror {
Options g_opt;
volatile long g_vsyncs;
static int g_told;                              // lines that say something is wrong
static FILE *g_report;
static void tell(const char *fmt, ...)
{
    va_list a;
    for (FILE *to : {stdout, g_report})
        if (to) {
            va_start(a, fmt);
            vfprintf(to, fmt, a);
            va_end(a);
            fflush(to);
        }
}
void log(const char *fmt, ...)
{
    char line[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(line, sizeof line, fmt, args);
    va_end(args);
    if (strncmp(fmt, "drawing", 7))
        g_told++;
    tell("[ror] %s\n", line);
}
void finish(int code, const char *text)
{
    printf("%s\n", text);
    _exit(code);
}
bool smooth_between(Frame &, Frame &, Words &) { return false; }
void smooth_restart_threads() {}
extern void (*g_drawn_by)(const GlState &, const GlTriangles &);
}
using namespace ror;

// ------------------------------------------------------------ what came

static uint64_t corner_sum(uint64_t h, const GlVertex &v) { return chip_corner(h, &v); }
#ifdef ROR_BATCH_CHIP
#ifndef __vita__                                // a console's chip tells nobody what came
static uint64_t g_want;                         // of the triangles' corners since the start, one after the other
static uint64_t came() { return chip_seen().triangles; }
#endif
#else
static uint64_t g_want;
static uint64_t g_sum;
static uint64_t came() { return g_sum; }
bool g_chip_apart;
ChipSeen chip_seen() { return ChipSeen(); }
static void drawn(const GlState &, const GlTriangles &t)
{
    for (const uint16_t k : t.index)
        g_sum = corner_sum(g_sum, t.corners[k]);
}
#endif

// ------------------------------------------------------------ a room

enum { W = 512, H = 448 };
// In blocks of 256 bytes: two frames, the depth, a small target, and what is left for textures.
enum { FRAMES = 0, FRAME_EACH = 0xE00, DEPTH = 0x1C00, SMALL = 0x2300, TEXTURES = 0x2400, PALETTES = 0x3F00 };
enum { SLOTS = 12, ROUNDS = 3 };                // so many textures at a time, and so often others in their place

struct Shape {
    const char *name;
    uint32_t draws, corners;
    int strip;                                  // corners in each: 0 as the game's, else so many
    bool registers;                             // else the first draw's go for all
    bool near;                                  // all strips from one small place
    int each;                                   // which of each()'s
    bool kinds;                                 // fans, one colour for a triangle, packets that go on with the one before ...
};
struct Room {
    Words data;
    std::vector<Packet> packets;
    std::vector<PictureRef> pictures;
    uint32_t draws = 0, strips = 0, corners = 0, registers = 0, triangles = 0;
    std::vector<GlVertex> wanted;               // three for each triangle
    uint64_t go_on(uint64_t sum) const
    {
        for (const GlVertex &v : wanted)
            sum = corner_sum(sum, v);
        return sum;
    }
};
static std::vector<PictureRef> g_textures, g_palettes;

static void make_textures(uint32_t seed)
{
    Random r(seed);
    for (int k = 0; k < SLOTS * ROUNDS; k++) {
        auto t = std::make_shared<SentPicture>(), p = std::make_shared<SentPicture>();
        t->words.resize(256 * 256 / 4);
        for (size_t n = 0; n < t->words.size(); n++)
            t->words[n] = (uint32_t)(n * 0x01010101u * (uint32_t)(k + 1)) ^ (r.bits() & 0x07070707);
        p->words.resize(256);
        for (uint32_t &w : p->words)
            w = (r.bits() & 0xFFFFFF) | 0x80000000;
        t->sum = picture_sum(t->words.data(), (uint32_t)t->words.size() / 4);
        p->sum = picture_sum(p->words.data(), (uint32_t)p->words.size() / 4);
        g_textures.push_back(std::move(t));
        g_palettes.push_back(std::move(p));
    }
}

class Maker {
public:
    Maker(Room &room, const Shape &shape, uint32_t seed, int frame) : o(room), s(shape), r(seed), m_frame((uint32_t)frame) {}
    void make()
    {
        begin_frame();
        uint32_t left = s.corners, draw = 0;
        for (int round = 0; round < ROUNDS; round++) {
            for (int k = 0; k < SLOTS; k++)
                textures(round * SLOTS + k, k);
            const uint32_t end = s.draws * (uint32_t)(round + 1) / ROUNDS;
            for (; draw < end; draw++) {
                if (s.registers && draw % 168 == 84)
                    small_target();
                const uint32_t mine = left / (s.draws - draw);
                left -= mine;
                one_draw(draw, mine);
            }
        }
        o.draws = s.draws;
    }

private:
    // Registers as the game's packets have them: a tag for so many of A+D.
    void ad(std::initializer_list<std::pair<int, uint64_t>> all)
    {
        const uint32_t at = (uint32_t)o.data.size(), many = (uint32_t)all.size(), tag[4] = {0x8000 | many, 1u << 28, 0xE, 0};
        o.data.append(tag, 4);
        for (const auto &a : all) {
            const uint32_t w[4] = {(uint32_t)a.second, (uint32_t)(a.second >> 32), (uint32_t)a.first, 0};
            o.data.append(w, 4);
        }
        o.packets.push_back(Packet{2, at, 1 + many});
        o.registers += many;
        m_new = true;
    }
    static uint64_t two(uint32_t a, uint32_t b) { return a | (uint64_t)b << 32; }
    void picture(const PictureRef &p, uint32_t bp, uint32_t bw, uint32_t psm, uint32_t w, uint32_t h)
    {
        ad({{0x50, (uint64_t)bp << 32 | (uint64_t)bw << 48 | (uint64_t)psm << 56}, {0x51, 0}, {0x52, two(w, h)}, {0x53, 0}});
        const uint32_t at = (uint32_t)o.data.size(), qwords = (uint32_t)p->words.size() / 4, tag[4] = {0x8000 | qwords, 2u << 26, 0, 0};
        o.data.append(tag, 4);
        o.packets.push_back(Packet{2, at, 1});
        o.packets.push_back(Packet{2, at + 4, qwords, 0, (int32_t)o.pictures.size()});
        o.pictures.push_back(p);
    }
    void textures(int which, int slot)
    {
        picture(g_textures[(size_t)which], (uint32_t)(TEXTURES + slot * 256), 4, 0x13, 256, 256);
        picture(g_palettes[(size_t)which], (uint32_t)(PALETTES + slot * 4), 1, 0, 16, 16);
    }
    uint64_t frame() const { return (uint64_t)m_frame * (FRAME_EACH >> 5) | 8ull << 16; }
    static constexpr uint64_t kGlass = 1ull << 2 | 1ull << 6 | 128ull << 32;
    enum { ZBUF = (DEPTH >> 5) | 0xA << 24 };
    void begin_frame()
    {
        ad({{0x4C, frame()}, {0x4E, ZBUF}, {0x40, two((W - 1) << 16, (H - 1) << 16)}, {0x18, two(1792 * 16, 1824 * 16)}, {0x3B, two(0x80, 0x80)}, {0x46, 1}, {0x49, 0}, {0x4A, 0},
            {0x1A, 1}, {0x47, 1 << 16 | 1 << 17}});
        sprite(0, 0, W, H, 0x80000000, 0);
    }
    // Two corners, one register at a time, as the game sends its sprites.
    void sprite(int x0, int y0, int x1, int y1, uint32_t rgba, uint32_t z)
    {
        const auto at = [](int x, int y) { return (uint32_t)(1792 + x) * 16 | (uint32_t)(1824 + y) * 16 << 16; };
        ad({{0x00, 6}, {0x01, two(rgba, 0x3F800000)}, {0x02, 0}, {0x0A, 0}, {0x05, two(at(x0, y0), z)}, {0x05, two(at(x1, y1), z)}});
        GlVertex c = {0, 0, (float)z, 0, 0, 1, {0, 0, 0, 0}, 0};
        for (int k = 0; k < 4; k++)
            c.c[k] = (float)(rgba >> 8 * k & 255);
        for (const auto &p : {std::pair<int, int>{x0, y0}, {x1, y0}, {x0, y1}, {x1, y0}, {x1, y1}, {x0, y1}}) {
            c.x = (float)p.first;
            c.y = (float)p.second;
            o.wanted.push_back(c);
        }
        o.triangles += 2;
        m_register = 0;
    }
    void small_target()                     // the game's shadows and its focus: something small apart, and back
    {
        ad({{0x4C, (SMALL >> 5) | 2ull << 16}, {0x40, two(127 << 16, 127 << 16)}, {0x47, 1 << 16 | 1 << 17}, {0x4E, ZBUF | 1ull << 32}});
        sprite(0, 0, 128, 128, 0x80000000 | r.bits() >> 8, 0);
        ad({{0x4C, frame()}, {0x40, two((W - 1) << 16, (H - 1) << 16)}, {0x4E, ZBUF}});
    }
    void one_draw(uint32_t draw, uint32_t corners)
    {
        // What a thing looks like: its texture, and one draw in two is a glass.
        if (s.registers || !draw) {
            const uint32_t slot = r.below(SLOTS);
            const bool glass = r.below(100) < 46, leaves = r.below(6) == 0;
            const uint64_t tex0 = (TEXTURES + slot * 256) | 4ull << 14 | 0x13ull << 20 | 8ull << 26 | 8ull << 30 | 1ull << 34 | (uint64_t)(PALETTES + slot * 4) << 37 | 1ull << 61;
            const uint64_t clamp = r.below(4) ? 0 : 5, test = (leaves ? 1 | 6 << 1 | 64 << 4 : 1 | 6 << 1) | 1 << 16 | 2 << 17;
            const uint64_t zbuf = ZBUF | (uint64_t)(glass && !leaves) << 32;
            m_prim = (s.kinds && r.below(3) == 0 ? 5 : 4) | (s.kinds && r.below(4) == 0 ? 0 : 1 << 3) | 1 << 4 | 1 << 5 | (glass ? 1 << 6 : 0);
            m_tex0 = tex0;
            m_zbuf = zbuf;
            for (int again = r.below(3) == 0; again >= 0; again--)      // some things are sent in two parts, with all of it again
                ad({{0x3F, 0}, {0x14, 0x60}, {0x06, tex0}, {0x34, 0}, {0x36, 0}, {0x08, clamp}, {0x42, kGlass}, {0x47, test}, {0x4E, zbuf}, {0x3D, 0x604830}});
        }
        while (corners) {
            if (s.kinds && r.below(5) == 0) {   // something else for a moment, but nothing is drawn with it
                const uint64_t other = m_tex0 ^ ((uint64_t)(1 + r.below(7)) * 256 | (uint64_t)(1 + r.below(7)) * 4 << 37 | (uint64_t)r.below(2) << 56);
                ad({{0x06, other}, {0x4E, m_zbuf ^ 1ull << 32}, {0x42, 0x44}, {0x06, m_tex0}, {0x42, kGlass}, {0x4E, m_zbuf}});
            }
            uint32_t n = s.strip ? (uint32_t)s.strip : r.below(4) ? 12 + r.below(7) : 3 + r.below(12);
            n = std::min(n, corners);
            if (corners - n < 3)
                n = corners;
            strip(n);
            corners -= n;
        }
    }
    void strip(uint32_t n)
    {
        n = std::max(n, 3u);
        o.strips++;
        o.corners += n;
        const bool again = s.near && m_near.size() >= 16;
        const uint32_t which = o.strips % 16;
        uint32_t at = (uint32_t)o.data.size();
        std::vector<SentCorner> c(n);
        bool goes_on = false;
        if (again && m_near[which].corners == n) {
            at = m_near[which].at;
            memcpy(c.data(), o.data.data() + at + 4, n * sizeof(SentCorner));
        } else {
            corners(c);
            // The fog before each corner, as the game has it; or of the kinds: with its depth, or none, and then the last one goes on.
            const int fog = s.kinds ? (int)r.below(3) : 0;
            goes_on = s.kinds && m_last.size() == 2 && !m_new && r.below(3) == 0;
            for (SentCorner &v : c) {
                if (fog == 1) {
                    v.flags |= (uint16_t)(v.fog & 0xFF0);
                    v.z = r.below(65536) << 4;
                }
#ifndef ROR_BATCH_CHIP                          // it holds them at the largest depth, and cuts triangles for that
                if (s.kinds && fog != 1 && r.below(40) == 0)
                    v.z = r.bits();
#endif
                if (fog == 2)
                    v.fog = r.below(256) << 4;
            }
            const uint32_t tag[4] = {0x8000 | n, 4u << 28 | (goes_on ? 0 : m_prim << 15 | 1 << 14), fog == 0 ? 0x512Au : fog == 1 ? 0x412Fu : 0x512Fu, 0};
            o.data.append(tag, 4);
            o.data.append(c.data(), n * sizeof(SentCorner) / 4);
        }
        Packet p = {1, at, 1 + 2 * n};
        p.corners = n;
        if (m_near.size() < 17)
            m_near.push_back(p);
        o.packets.push_back(p);
        // What has to come of it: the plain way.
        std::vector<GlVertex> all;
        std::vector<bool> shows;
        if (goes_on)
            all = m_last, shows = {false, false};
        const uint32_t regs = o.data[at + 2] & 0xFFFF;
        for (const SentCorner &v : c) {
            if (regs != 0x512F)
                m_fog = (regs == 0x412F ? v.flags : v.fog) >> 4 & 255;
            GlVertex g;
            g.x = (float)((int)v.x - 1792 * 16) / 16;
            g.y = (float)((int)v.y - 1824 * 16) / 16;
            g.z = (float)(regs == 0x412F ? v.z >> 4 : v.z);
            memcpy(&g.s, v.stq, 12);
            for (int k = 0; k < 4; k++)
                g.c[k] = (float)(v.rgba >> 8 * k & 255);
            g.fog = (float)(regs == 0x412F ? m_fog : m_register = regs == 0x512A ? m_fog : m_register);
            all.push_back(g);
            shows.push_back(!(v.flags >> 15));
        }
        const bool fan = (m_prim & 7) == 5;
        for (size_t k = 2; k < all.size(); k++)
            if (shows[k]) {
                for (const size_t n : {fan ? 0 : k - 2, k - 1, k}) {
                    o.wanted.push_back(all[n]);
                    if (!(m_prim >> 3 & 1))
                        memcpy(o.wanted.back().c, all[k].c, sizeof all[k].c);
                }
                o.triangles++;
            }
        m_last = {all[fan ? 0 : all.size() - 2], all.back()};
        m_new = false;
    }
    void corners(std::vector<SentCorner> &c)
    {
        float x = (float)(40 + r.below(W - 80)), y = (float)(40 + r.below(H - 80));
        const float q = 0.002f + (float)r.below(1000) * 0.00001f;
        uint32_t begun = 0;
        for (uint32_t k = 0; k < c.size(); k++) {
            // VU1 leaves out what does not show, and goes on behind it with two corners that end no triangle.
            if (k - begun >= 5 && c.size() - k >= 3 && r.below(9) == 0)
                begun = k;
            SentCorner &v = c[k];
            v.x = (uint16_t)((1792 + x) * 16);
            v.y = (uint16_t)((1824 + y) * 16);
            v.z = 2000 + r.below(60000);
            v.stq[0] = (float)r.below(4096) / 1024 * q;
            v.stq[1] = (float)r.below(4096) / 1024 * q;
            v.stq[2] = q;
            v.none = 0;
            v.flags = (uint16_t)(k < begun + 2 ? 0x8000 : 0);
            v.rgba = (r.bits() & 0x7F7F7F) | 0x80000000;
            v.fog = r.below(256) << 4;
            x = std::min((float)W - 1, std::max(0.0f, x + (float)r.below(24) - 11));
            y = std::min((float)H - 1, std::max(0.0f, y + (float)r.below(24) - 11));
        }
    }
    Room &o;
    const Shape &s;
    Random r;
    uint32_t m_frame, m_prim = 0, m_fog = 0, m_register = 0;    // the last fog, and FOG's
    uint64_t m_tex0 = 0, m_zbuf = 0;        // the draw's
    std::vector<GlVertex> m_last;           // what the next packet goes on from
    bool m_new = true;                      // but not after other registers
    std::vector<Packet> m_near;
};

// ------------------------------------------------------------ the time

static double ms_now() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

// Something else in the caches, as after a vsync of the other threads' work.
static uint32_t g_seen;
static void forget_all()
{
    static std::vector<uint32_t> other(3 << 18, 1);     // 3 MB
    uint32_t sum = 0;
    for (size_t k = 0; k < other.size(); k += 8)
        sum += other[k]++;
    g_seen += sum;
}

struct Took { double all = 0, gs = 0, images = 0, card = 0, chip = 0; };
static void add(Took &t, const Took &o) { t.all += o.all, t.gs += o.gs, t.images += o.images, t.card += o.card, t.chip += o.chip; }
static Took spent_so_far()
{
    { const Spend now(SPENT_IDLE); }            // what goes on counts up to here
    Took t;
    const Spent &s = g_spent[SPENT_T_GS];
    t.all = ms_now();
    t.gs = (double)s.in[SPENT_GS] / 1000;
    t.images = (double)s.in[SPENT_IMAGES] / 1000;
    t.card = (double)s.in[SPENT_CARD] / 1000;
    t.chip = (double)s.in[SPENT_CHIP] / 1000 + (double)s.in[SPENT_SCREEN] / 1000;
    return t;
}
static Took picture(const Room &room, int frame)
{
    forget_all();
    const Took from = spent_so_far();
    run_packets(room.packets, room.data, room.pictures);
    GsPicture p;
    p.dispfb = (uint64_t)frame * (FRAME_EACH >> 5) | 8 << 9;
    p.display = (uint64_t)(W - 1) << 32 | (uint64_t)(H - 1) << 44;
    static int slot;
    p.slot = slot;
    gs_picture(p);
    const Took to = spent_so_far();
#ifdef __vita__
    if (p.card && !g_chip_apart) {              // the made-up room on the screen, so that one sees that it goes on
        gl_wait_shown(slot);
        gl_present(slot);
    }
#endif
    slot = (slot + 1) % 4;
    return Took{to.all - from.all, to.gs - from.gs, to.images - from.images, to.card - from.card, to.chip - from.chip};
}

// What a corner and a draw take, by the shapes that have nearly nothing else: the corners all in one draw, in the game's strips and in
// strips of 3; and what a draw with one triangle in it adds, which is its registers, its state and its orders.
struct One { double corner, corner_of_3, draw; };
static One each(const Room (&of)[4], const double (&ms)[4])
{
    return {ms[0] / of[0].corners, ms[1] / of[1].corners, (ms[3] - ms[2]) / (double)(of[3].draws - of[2].draws)};
}

static int g_rounds, g_only, g_part;
static uint32_t g_first;
static int run()
{
    room_thread("gs");
    plain_floats();
    spent_begin(SPENT_T_GS, SPENT_GS);
    g_enhance.card = 1;
    g_enhance.bright = 1;
#ifdef ROR_BATCH_CHIP
    gl_prepare();
#else
    g_drawn_by = drawn;
#endif
    gs_reset();
    GsPicture first;
    first.dispfb = 8 << 9;
    first.display = (uint64_t)(W - 1) << 32 | (uint64_t)(H - 1) << 44;
    gs_picture(first);                          // the option is on from here
    if (!g_card_draws) {
        tell("the card does not draw\n");
        return 1;
    }
    make_textures(g_first);
    static const Shape kShapes[] = {
        {"the room", 840, 63316, 0, true, false, -1, false},
        {"its corners alone: all of them one draw's", 840, 63316, 0, false, false, 0, false},
        {"the same from a place that is near", 840, 63316, 0, false, true, -1, false},
        {"the same corners in strips of 3", 840, 63315, 3, false, false, 1, false},
        {"its draws alone: one triangle in each", 840, 2520, 3, true, false, 2, false},
        {"twice the draws, one triangle in each", 1680, 5040, 3, true, false, 3, false},
        {"strips and fans of every kind", 210, 16000, 0, true, false, -1, true}};
    int wrong = 0;
    for (const int busy : {0, 2}) {
        if (busy && g_only >= 0)
            break;
        std::atomic<bool> stop{false};
        std::vector<std::thread> others;
        for (int k = 0; k < busy; k++)          // as the game's thread and VU1's: a copy that never ends
            others.emplace_back([&stop] {
                std::vector<uint32_t> a(1 << 18, 1), b(1 << 18);
                while (!stop) {
                    memcpy(b.data(), a.data(), a.size() * 4);
                    a[0] += b[1];
                }
            });
        tell(busy ? "with %d other threads that copy all the time:\n" : "ms for a picture: GIF and GS, orders to the card, pictures into GS memory, waiting for the chip%.0d\n", busy);
        int way = 0;
        Room of[4];                             // the shapes that `each` wants, without what is in them
        double took[2][3][4] = {};              // the system's part left out; GS, orders, both; which
        for (Shape shape : kShapes) {
            if (g_only >= 0 && way++ != g_only)
                continue;
            shape.draws /= (uint32_t)g_part;
            shape.corners /= (uint32_t)g_part;
            Room rooms[2];
            for (int k = 0; k < 2; k++)
                Maker(rooms[k], shape, g_first + 1 + (uint32_t)k, k).make();
            const Room &a = rooms[0];
            if (!busy)
                tell("%s: %u draws, %u strips, %u corners, %u triangles, %u registers, %u KB\n", shape.name, a.draws, a.strips, a.corners, a.triangles, a.registers, (unsigned)a.data.size() / 256);
            for (const bool apart : {false, true}) {
#ifndef __vita__
                static const bool quick = getenv("ROR_BATCH_QUICK") != nullptr;     // nothing is compared: to count instructions
                if (apart != quick)             // there is no system whose part could be left out
                    continue;
#endif
                Took all;
                bool right = true;
                const ChipSeen before = chip_seen();
                uint32_t counted[SENT_PARTS];
                for (int k = 0; k < SENT_PARTS; k++)
                    counted[k] = g_sent[k];
#ifdef ROR_BATCH_CHIP
                const GlCounts card = gl_counts();
#endif
                for (int n = -4; n < g_rounds; n++) {    // the first ones are for the memory and the textures to be there
#ifdef __vita__
                    g_chip_apart = apart && n >= 0;
#else
                    g_chip_apart = apart;
#endif
                    const Room &room = rooms[n & 1];
                    const Took t = picture(room, n & 1);
                    if (n >= 0)
                        add(all, t);
#ifndef __vita__
                    if (g_chip_apart)
                        continue;
                    g_want = room.go_on(g_want);
                    right &= came() == g_want;
#endif
                }
                g_chip_apart = false;
                wrong += !right;
                const double by = 1.0 / g_rounds;
                tell("%s %6.2f %6.2f %6.2f %6.2f  %s\n", right ? "ok   " : "WRONG", all.gs * by, all.card * by, all.images * by, all.chip * by,
                     apart ? "with the system's functions for a draw left out" : "");
                for (int k = 0; k < SENT_PARTS; k++)
                    counted[k] = g_sent[k] - counted[k];
                tell("      %u of %u corners the quick way; %u draws worked out, %u had the last one's registers\n", counted[SENT_GS_CORNERS_QUICK], counted[SENT_GS_CORNERS], counted[SENT_GS_BEGUN],
                     counted[SENT_GS_AGAIN]);
                // The quick ways are there to be taken, and the shape of all kinds has what is not for them too.
                bool taken = shape.kinds == (counted[SENT_GS_AGAIN] > counted[SENT_GS_BEGUN] / 10);
#ifdef __ARM_NEON
                taken &= shape.kinds ? counted[SENT_GS_CORNERS_QUICK] > counted[SENT_GS_CORNERS] / 10 && counted[SENT_GS_CORNERS_QUICK] < counted[SENT_GS_CORNERS] :
                    counted[SENT_GS_CORNERS_QUICK] == counted[SENT_GS_CORNERS];
#endif
#ifdef ROR_BATCH_CHIP
                const GlCounts now = gl_counts();
                const unsigned told = now.told - card.told, known = now.known - card.known;
                tell("      the chip was told %u settings, and had %u already; %u draws as the one before but for their triangles\n", told, known, now.alike - card.alike);
                taken &= known > told || !shape.registers;
#endif
                if (!taken)
                    tell("WRONG that is not how often the quick ways should be taken\n");
                wrong += !taken;
                const ChipSeen after = chip_seen();
                if (after.draws != before.draws) {
                    const double pictures = g_rounds + 4;
                    tell("      the chip's library was called %.0f times a picture, for %.0f draws of %.0f states in %.1f scenes; all of it %016llx\n", (after.calls - before.calls) / pictures,
                         (after.draws - before.draws) / pictures, (after.states - before.states) / pictures, (after.scenes - before.scenes) / pictures, (unsigned long long)after.sum);
                    if (getenv("ROR_BATCH_CALLS"))
                        for (const auto &c : after.by)
                            tell("        %8.1f %s\n", (c.second - (before.by.count(c.first) ? before.by.at(c.first) : 0)) / pictures, c.first.c_str());
                }
                wrong += after.missing != before.missing;
                if (shape.each >= 0) {
                    took[apart][0][shape.each] = all.gs * by;
                    took[apart][1][shape.each] = all.card * by;
                    of[shape.each].strips = a.strips, of[shape.each].corners = a.corners, of[shape.each].draws = a.draws;
                }
            }
        }
        stop = true;
        for (std::thread &t : others)
            t.join();
        for (int apart = 0; g_only < 0 && apart < 2; apart++) {
            const One gs = each(of, took[apart][0]), card = each(of, took[apart][1]);
            if (took[apart][0][0] > 0)
                tell("      by these, GIF and GS: %.0f ns a corner, %.0f in strips of 3, %.1f us a draw of one triangle; orders: %.0f, %.0f, %.1f%s\n", gs.corner * 1e6, gs.corner_of_3 * 1e6,
                     gs.draw * 1e3, card.corner * 1e6, card.corner_of_3 * 1e6, card.draw * 1e3, apart ? ", without the system's" : "");
        }
    }
    return wrong + g_told;
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    g_rounds = argc > 1 ? std::max(1, atoi(argv[1])) : 20;
    g_first = argc > 2 ? (uint32_t)atoi(argv[2]) : 1;
    g_only = argc > 3 ? atoi(argv[3]) : -1;
    g_part = argc > 4 ? std::max(1, atoi(argv[4])) : 1;
#ifdef __vita__
    scePowerSetArmClockFrequency(444);
    mkdir("ux0:data", 0777);
    mkdir("ux0:data/ruleofrose", 0777);
    g_report = fopen("ux0:data/ruleofrose/batch.txt", "w");
#endif
    const int wrong = run();
    tell(wrong ? "batch: %d wrong\n" : "batch: OK\n", wrong);
    if (g_seen == 12345)
        tell(" \n");
#ifdef __vita__
    if (g_report)
        fclose(g_report);
#endif
    _exit(wrong != 0);
}
