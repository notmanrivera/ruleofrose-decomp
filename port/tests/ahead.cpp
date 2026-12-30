// The processor that goes ahead of VU1's thread (host/gif.cpp: Ahead): made-up chains with models as i3d sends them, done
// by VU1's thread alone, with the other one ahead of it, and with each of its pieces compared. All that is drawn, and
// VU1's memory at the end, must be the same.
//   ahead [CHAINS [SEED]]
// First, how long a thread takes to answer another (host/lock.h).
// On a PS Vita it is rorahead.vpk, which needs no disc and writes ux0:data/ruleofrose/ahead.txt: there the times are worth
// reading, though the models are made up and nothing is drawn.
#include "../src/host/gif.cpp"

#include "arith.h"
#include "host/gsgl.h"

#include <math.h>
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
    const bool compared = !strncmp(fmt, "ahead: compared", 15) || !strncmp(fmt, "ahead: not as", 13);
    if (!strncmp(fmt, "ahead: VU1's memory", 19) || compared)
        return;
    if (strncmp(fmt, "drawing", 7))
        g_told++;
    char line[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(line, sizeof line, fmt, args);
    va_end(args);
    tell("%s\n", line);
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

static uint64_t g_sum;
static size_t g_corners;
static void drawn(const GlState &state, const GlTriangles &t)
{
    uint64_t h = g_sum;
    const auto add = [&](const void *data, size_t bytes) {
        for (size_t k = 0; k + 4 <= bytes; k += 4) {
            uint32_t v;
            memcpy(&v, (const char *)data + k, 4);
            h = (h ^ v) * 1099511628211u;
        }
    };
    add(&state.texture, 4);
    for (const uint16_t k : t.index)
        add(&t.corners[k], sizeof t.corners[k]);
    g_sum = h;
    g_corners += t.index.size();
}

// ------------------------------------------------------------ a chain

struct Made {
    std::vector<uint32_t> w;
    std::vector<Packet> refs;
    Random r;
    bool lit = false, small = false;
    float colour[3] = {200, 180, 160};          // of the last strip that had one for all
    uint32_t odd = 0;                           // one number in so many is one that a float of a PC's cannot be, or nearly
    explicit Made(uint32_t seed) : r(seed) {}

    float real(float most)
    {
        if (odd && r.below(odd) == 0) {
            const uint32_t bits[] = {0x7F800000, 0xFF800000, 0x7F7FFFFF, 0xFF7FFFFF, 0x7FFFFFFF, 0xFFC00001, 0x7E967699, 0, 0x80000000, 0x00012345, 0x807FFFFF, 0x01000000};
            float v;
            memcpy(&v, &bits[r.below(12)], 4);
            return v;
        }
        return ((float)r.below(1 << 20) / (float)(1 << 19) - 1.0f) * most;
    }
    void code(uint32_t c) { w.push_back(c); }
    void to(size_t left)                        // a code, so that its data begins a quadword
    {
        while (w.size() % 4 != left)
            code(0);
    }
    void q(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
    {
        for (const uint32_t v : {a, b, c, d})
            code(v);
    }
    void f(float a, float b, float c, float d)
    {
        const float v[4] = {a, b, c, d};
        uint32_t u[4];
        memcpy(u, v, 16);
        q(u[0], u[1], u[2], u[3]);
    }
    void rows(int n, float most)
    {
        for (int k = 0; k < n; k++)
            f(real(most), real(most), real(most), k % 4 == 3);
    }
    void run(uint32_t from = 1) { code(0x14000000 | from); }     // 8: the list's first routine alone
    // An UNPACK of whole quadwords; the number is put in when they are there.
    size_t list(uint32_t at)
    {
        to(3);
        code(0x6C000000 | at);
        return w.size();
    }
    // As mw/i3d takes them from the game's files (i3dDmaBufferPatchVifUnpackAddr): vertices may be three numbers and texture
    // places two, and the mask gives the rest, from ROW.
    void rest(uint32_t mask, float x, float y, float z, float w)
    {
        code(0x20000000);
        code(mask);
        code(0x30000000);
        f(x, y, z, w);
    }
    void few(uint32_t each, uint32_t at, uint32_t n, float most)
    {
        code((each == 3 ? 0x78000000 : 0x74000000) | n << 16 | at);
        for (uint32_t k = 0; k < each * n; k++) {
            const float v = real(most);
            uint32_t u;
            memcpy(&u, &v, 4);
            code(u);
        }
    }
    void close(size_t from) { w[from - 1] |= (uint32_t)((w.size() - from) / 4) << 16; }
    // The end of a list, right after the rest of it, as i3d has it: a quadword of the chain, with the code that starts VU1.
    void goes_on(uint32_t at)                   // in the third quadword with what the material left: two numbers, the routine's place and its value
    {
        for (const uint32_t c : {0x64018002u, 0x00Eu, at})
            code(c);
        run();
    }
    void last(uint32_t at, uint32_t place)      // a routine that has no value, and none after it: one number each
    {
        for (const uint32_t c : {0x60028000 | at, place, 0u})
            code(c);
        run();
    }

    void scene()
    {
        to(3);
        code(0x50000005);
        q(0x8000 | 4, 1u << 28, 0xE, 0);
        q(8 << 16, 0, 0x4C, 0), q(0xE0, 0, 0x4E, 0);                        // FRAME_1, ZBUF_1
        q(1 << 16 | 2 << 17, 0, 0x47, 0), q(1720 * 16, 1840 * 16, 0x18, 0); // TEST_1, XYOFFSET_1
        code(0x03000000);
        code(0x02000000 | 110);
        code(0x01000101);
        size_t l = list(994);
        f(300, real(9), real(9), 0), f(real(9), 280, real(9), 0), f(real(9), real(9), 900, 1), f(2048, 2048, 5000, 400);
        f(1, 0, 0, 0), f(0, 1, 0, 0), f(0, 0, 1, 1), f(real(3), real(3), real(3), 40);
        f(256, 224, 1000, 0), f(2048, 2048, 4000, 1);
        close(l);
        l = list(1023);
        q(0x8000, 1u << 28, 220, 300);      // where the packets are made
        close(l);
        l = list(1015);
        f(0.1f, 0.2f, 0.3f, 0.1f), f(0, 0, 300, -2000), f(0, 0, 1, 0);
        close(l);
    }
    void registers()                            // from somewhere else, as a texture's come
    {
        to(3);
        code(0x50000002);
        const uint32_t at = (uint32_t)w.size();
        q(0x8001, 1u << 28, 0xE, 0);
        q(511u << 16 | (r.below(200)), 400u << 16 | r.below(200), 0x40, 0);     // SCISSOR_1
        refs.push_back(Packet{0, at, 2, 0x100000 + at});
        if (r.below(2)) {                       // others go by VU1, in their turn among its strips
            const size_t l = list(0x8001);
            q(0x8001, 1u << 28, 0xE, 0);
            q(r.bits() & 0xFFFFFF, 0, 0x3D, 0);                                 // FOGCOL
            close(l);
            to(2);
            for (const uint32_t c : {0x64018000u, 0x011u, 2u})                  // the list's first comes after them, as two numbers
                code(c);
            to(0);
            last(3, 0x00A);
        }
    }
    // What the strips of a material begin with: it stays until the next one.
    void material()
    {
        const size_t l = list(458);
        if (r.below(3) == 0)
            q(0x168, 0x3F800000, 0, 0);
        if (r.below(3) == 0) {
            q(0x389, 0, 0, 0);
            f(1, 0, 0, 0), f(0, 1, 0, 0), f(0, 0, 1, 0), f(real(1), real(1), 0, 0);
        }
        q(r.below(6) ? 0x3DC : 0x3DE, 0, 0, 0);
        q(0, 4u << 28 | (4u | r.below(2) << 3 | 1u << 4 | 1u << 5) << 15 | 1u << 14, 0, 0);
        q(0, 0, 0, 0);
        close(l);
    }
    void model()
    {
        const bool cuts = r.below(4) == 0;
        lit = r.below(3) != 0;
        small = r.below(4) != 0;
        size_t l = list(0x8000);
        q(0x190, 978 + 12, 978, 0);
        rows(4, 1), rows(4, 1), rows(4, 1);
        q(0x190, 1015, 1012, 0);
        q(0x8000, 4u << 28 | 0x3E << 14, 0x412A, 0);
        f(0.5f + real(0.4f), 0.5f, 0.5f, 0.5f), f(real(30), real(30), real(30), 0);
        if (r.below(9) == 0) {
            q(0x190, 1016, 1015, 0);
            f(real(1), real(1), real(1), real(1));
        }
        q(0x190, 1011, 1010, 0);
        f(0, 0, 0, 9);
        q(0, 0, 0, 0);
        close(l);
        run();
        for (uint32_t batches = 1 + r.below(4); batches--;) {
            const uint32_t v = 4 + r.below(24);
            for (const uint32_t at : {476u, 556u}) {
                if (at == 556 && !lit)
                    break;
                if (small) {
                    rest(0x40404040, 0, 0, 0, at == 476);
                    few(3, at, v, 12);
                    continue;
                }
                l = list(at);
                for (uint32_t k = 0; k < v; k++)
                    f(real(12), real(12), real(12), at == 476);
                close(l);
            }
            l = list(0x8000);
            q(0x190, 1012, 1011, 0);
            q(0, cuts ? 0x8000 : 0, 0, v);
            close(l);
            last(2, 0x015);
            if (lit)
                lights();
            if (r.below(12)) {                  // else a strip may use what an older model left
                l = list(0x8000);
                q(0x321, 978, 0, 0), q(0, 0, 0, 0);
                close(l);
                run();
            }
            for (uint32_t strips = 1 + r.below(6); strips--;) {
                strip(v);
                if (lit && r.below(9) == 0)     // what the strips before have worked out is no longer so
                    lights();
            }
        }
    }
    // A list for each kind, and one routine for each four lights that shine from everywhere.
    void lights()
    {
        size_t l;
        if (r.below(2)) {
            l = list(0x8000);
            q(r.below(3) ? 0x039 : 0x066, 0, 0, 0);
            rows(7, 1);
            close(l);
            run(8);
        }
        for (const uint32_t kind : {0x0C8u, 0x19Au}) {
            if (r.below(4))
                continue;
            l = list(0x8000);
            const uint32_t many = 1 + r.below(3), each = kind == 0x0C8 ? 3 : 5;
            for (uint32_t k = 0; k < many; k++) {
                q(kind, 0, 0, 0);
                rows((int)each - 1 - (each == 5), 20);
                if (each == 5)
                    f(0.5f, 2, 0.25f, 0.5f);
            }
            close(l);
            to(2);
            code(0x60018000 | many * each);     // the list's end
            code(0);
            run();
        }
    }
    // As i3d lays one out: a list of 3 quadwords, the corners from the fourth on, in fours, the texture places from 23 on,
    // the colours from 43 on. In a full strip the places come right after the corners.
    void strip(uint32_t v)
    {
        const uint32_t n = r.below(3) ? 3 + r.below(18) : 20, whole = (n + 3) / 4 * 4;
        to(3);
        code(0x65008003 | whole << 16);
        const bool none = r.below(8) == 0;
        for (uint32_t k = 0; k < whole; k++) {
            const bool hidden = k < 2 || none || r.below(9) == 0;
            code(r.below(v) | (hidden ? 0x18000 : r.below(2) ? 0 : 0xFF800000));     // the second half is what 168 adds to
        }
        if (small) {
            rest(0x50505050, 0, 0, 1, 0);
            few(2, 0x8000 | 23, n, 1);
        } else {
            to(3);
            code(0x6C008000 | 23 | n << 16);
            for (uint32_t k = 0; k < n; k++)
                f(real(1), real(1), 1, 0);
        }
        // A colour for each corner, or one for all: then no data comes, only the mask's (CL 0).
        if (r.below(4)) {
            code(0x01000000 | n << 8);
            if (r.below(3) == 0)
                for (float &c : colour)
                    c = 200 + real(100);
            rest(0x55555555, colour[0], colour[1], colour[2], 128);
            code(0x7C008000 | 43 | n << 16);
            code(0x01000101);
        } else {
            to(3);
            code(0x6C008000 | 43 | n << 16);
            for (uint32_t k = 0; k < n; k++)
                f(200 + real(100), 200 + real(100), 200 + real(100), 128);
        }
        const size_t l = list(0x8000);
        q(0x190, 1019, 1018, 0);
        q(23, 43, 3, n);
        close(l);
        goes_on(458);
    }
};

// Strips that go to the GS's thread at once (vu1.cpp: strip_sent), and as packets made in VU1's memory: the same words. With
// numbers that a PC has no floats for, too.
static bool at_once(uint32_t seed)
{
    const bool was = g_strips_at_once, drew = g_card_draws;
    size_t corners = 0, shown = 0;
    int other = 0;
    for (uint32_t n = 0; n < 24; n++) {
        Made m(seed * 77 + n);
        m.odd = n % 3 == 0 ? 0 : n % 3 == 1 ? 2000 : 60;
        m.scene();
        for (int k = 0; k < 40; k++) {
            if (!k || m.r.below(4) == 0) {
                m.registers();
                m.material();
            }
            m.model();
        }
        Job job, made[2];
        job.data.append(m.w.data(), m.w.size());
        job.packets = m.refs;
        g_card_draws = g_keep_batch = true;
        for (const int on : {0, 1}) {
            memset(g_vu1_mem, 0, sizeof g_vu1_mem);
            g_vu1.shown.stale = true;
            g_vif = Vif();
            vu1_trust();
            g_strips_at_once = on;
            vif1(job);
            made[on].data.swap(g_batch.data);
            made[on].packets.swap(g_batch.packets);
            g_batch = Job();
        }
        g_keep_batch = false;
        // A corner of no triangle that shows, and not among the last two, only has to say so.
        const auto same = [&](const Packet &a, const Packet &b) {
            if (a.path != b.path || a.at != b.at || a.qwords != b.qwords || a.corners != b.corners)
                return false;
            const uint32_t *const x = made[0].data.data() + a.at, *const y = made[1].data.data() + a.at;
            if (memcmp(x, y, a.corners ? 16 : 16 * (size_t)a.qwords))
                return false;
            const SentCorner *const c = (const SentCorner *)(x + 4), *const d = (const SentCorner *)(y + 4);
            for (uint32_t k = 0; k < a.corners; k++) {
                bool shows = k + 2 >= a.corners;
                for (uint32_t j = std::max(k, 2u); j < std::min(k + 3, a.corners); j++)
                    shows |= !(c[j].flags & 0x8000);
                SentCorner one = c[k], two = d[k];
                one.none = two.none = 0;                // nobody reads it
                if (shows ? memcmp(&one, &two, sizeof one) != 0 : (one.flags & two.flags & 0x8000) == 0)
                    return false;
                (shows ? shown : corners)++;
            }
            return true;
        };
        bool good = made[0].data.size() == made[1].data.size() && made[0].packets.size() == made[1].packets.size();
        for (size_t k = 0; good && k < made[0].packets.size(); k++)
            good = same(made[0].packets[k], made[1].packets[k]);
        other += !good;
    }
    g_strips_at_once = was;
    g_card_draws = drew;
    tell("%s  strips at once and by way of VU1's memory: %u corners that show and %u that do not%s\n", other || !corners || !shown ? "WRONG" : "ok   ", (unsigned)shown, (unsigned)corners, other ? "; OTHER words" : "");
    return !other && corners && shown;
}

// A vsync of a room full of people, by the numbers of the game's log for the one that a PS Vita takes longest for (its strips
// not cut, each vsync): 3347 programs, 154164 quadwords unpacked, 17565 vertices, 10078 of them lit, 31681 corners, 4794 in strips
// that may need cutting, 7910 of no triangle that shows, 188 triangles cut. Tubes, for limbs, so that what shows and what does
// not lies together; each vertex belongs to nearly two corners, and most strips have one colour for all.
struct Room : Made {
    enum { ALONG = 5, ROUND = 8 };              // vertices of a piece
    explicit Room(uint32_t seed) : Made(seed)
    {
        for (int k = 0; k < 440; k++) {
            if (k % 48 == 0)
                scene();
            if (k % 7 == 0) {
                registers();
                surface();
            }
            piece(k % 7 < 4, k % 20 < 3, k);
        }
    }
    void surface()
    {
        const size_t l = list(458);
        q(0x168, 0x3F800000, 0, 0);
        q(0x3DC, 0, 0, 0);
        q(0, 4u << 28 | (4u | 1u << 3 | 1u << 4) << 15 | 1u << 14, 0, 0);
        q(0, 0, 0, 0);
        close(l);
    }
    void piece(bool has_light, bool near_edge, int k)
    {
        const float z = real(15), x = near_edge && r.below(5) < 2 ? 41 + z : real(20), size = 2 + real(1), turn = real(3);
        size_t l = 0;
        for (int times = 1 + k % 2; times--;) {     // the first may be another's
            l = list(0x8000);
            q(0x190, 978 + 12, 978, 0);
            for (int m = 0; m < 3; m++) {
                f(1, 0.01f, 0, 0), f(0, 1, 0.01f, 0), f(0.01f, 0, 1, 0);
                if (m < 2)
                    m ? f(-x, 0, -z, 1) : f(x, 0, z, 1);
            }
            f(1, 0, 0, 0);
            if (times) {
                q(0x190, 1016, 1012, 0);
                rows(4, 1);
                q(0x190, 990, 978, 0);
                rows(12, 1);
                q(0, 0, 0, 0);
                close(l);
                run();
            }
        }
        q(0x190, 1015, 1012, 0);
        q(0x8000, 4u << 28 | 0x3E << 14, 0x412A, 0);
        f(0.5f + real(0.4f), 0.5f, 0.5f, 0.5f), f(real(30), real(30), real(30), 0);
        q(0x190, 1016, 1015, 0);
        f(real(1), real(1), real(1), real(1));
        q(0x190, 1011, 1010, 0);
        f(0, 0, 0, 9);
        q(0, 0, 0, 0);
        close(l);
        run();
        const uint32_t n = ALONG * ROUND;
        const auto each = [&](uint32_t at, float by) {
            // What the game's own functions bend comes as whole quadwords, the rest as it is in its files.
            const bool bent = has_light && k % 2;
            size_t from = 0;
            if (bent) {
                from = list(at);
            } else {
                rest(0x40404040, 0, 0, 0, at == 476);
                code(0x78000000 | n << 16 | at);
            }
            for (uint32_t v = 0; v < n; v++) {
                const float a = turn + 0.8f * (float)(v % ROUND);
                const float at_xyz[3] = {by * cosf(a), at == 476 ? (float)(v / ROUND) * 1.5f : 0.1f, by * sinf(a)};
                uint32_t u[3];
                memcpy(u, at_xyz, 12);
                code(u[0]), code(u[1]), code(u[2]);
                if (bent)
                    code(at == 476 ? 0x3F800000 : 0);
            }
            if (bent)
                close(from);
        };
        each(476, size);
        if (has_light)
            each(556, 1);
        l = list(0x8000);
        q(0x190, 1012, 1011, 0);
        q(0, near_edge ? 0x8000 : 0, 0, n);
        close(l);
        last(2, 0x015);
        if (has_light) {
            l = list(0x8000);
            q(0x039, 0, 0, 0);
            rows(7, 1);
            close(l);
            run(8);
        }
        for (uint32_t row = 0; row + 1 < ALONG; row++)
            band(row, 2 * ROUND, k % 4 == 3);
        if (k % 2 || k % 8 == 0)
            band(k / 2 % (ALONG - 1), 6 + r.below(2 * ROUND - 5), k % 4 == 3);
    }
    void band(uint32_t row, uint32_t n, bool both_sides)
    {
        const uint32_t whole = (n + 3) / 4 * 4;
        to(3);
        code(0x65008003 | whole << 16);
        for (uint32_t j = 0; j < whole; j++)        // each second triangle turns the other way round
            code(((row + j % 2) * ROUND + j / 2) | (j < 2 ? 0x18000 : both_sides ? 0xFF800000 : j % 2 ? 0x80000000 : 0));
        rest(0x50505050, 0, 0, 1, 0);
        few(2, 0x8000 | 23, n, 1);
        if (r.below(8)) {
            code(0x01000000 | n << 8);
            rest(0x55555555, 200, 180, 160, 128);
            code(0x7C008000 | 43 | n << 16);
            code(0x01000101);
        } else {
            to(3);
            code(0x6C008000 | 43 | n << 16);
            for (uint32_t j = 0; j < n; j++)
                f(200 + real(50), 200 + real(50), 200 + real(50), 128);
        }
        const size_t l = list(0x8000);
        q(0x190, 1019, 1018, 0);
        q(23, 43, 3, n);
        close(l);
        goes_on(458);
    }
};

struct Seen { double ms; uint64_t sum; size_t corners; uint8_t mem[kVuMem]; Vif vif; uint32_t sent[SENT_PARTS]; };
static void play(int ahead, int chains, uint32_t seed, Seen &out, bool room = false)
{
    g_opt.ahead = ahead;
    out.ms = 0;
    gfx_reset();
    memset(g_vu1_mem, 0, sizeof g_vu1_mem);
    vu1_trust();
    GsPicture p;
    p.dispfb = 8 << 9;
    p.display = (uint64_t)511 << 32 | (uint64_t)447 << 44;
    gfx_picture(p);
    g_sum = 14695981039346656037u;
    g_corners = 0;
    for (int k = 0; k < SENT_PARTS; k++)
        g_sent[k] = 0;
    for (int n = 0; n < chains; n++) {
        Made m(seed * 1000 + (uint32_t)n);
        if (room)
            m = Room(seed * 1000 + (uint32_t)n);
        else if (n % 5 == 0)
            m.scene();
        const uint32_t models = room ? 0 : n % 7 == 3 ? 5 : 60 + m.r.below(100);
        for (uint32_t k = 0; k < models; k++) {
            if (!k || m.r.below(4) == 0) {
                m.registers();
                m.material();
            }
            m.model();
        }
        Job job = g_vif_stage.take();
        job.data.append(m.w.data(), m.w.size());
        job.packets = m.refs;
        job.run = [](Job &j) {
            vif1(j);
            send_batch();
        };
        const auto since = std::chrono::steady_clock::now();
        g_vif_stage.post(std::move(job));
        g_vif_stage.wait();
        out.ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - since).count() / chains;
        gfx_picture_later(p, false);
        gfx_picture_wait(p);
    }
    wait_all();
    out.sum = g_sum;
    out.corners = g_corners;
    memcpy(out.mem, g_vu1_mem, sizeof out.mem);
    out.vif = g_vif;
    for (int k = 0; k < SENT_PARTS; k++)
        out.sent[k] = g_sent[k];
}

// The lock and the wait of lock.h. Two threads that take turns, each asleep until the other's word, with the C++ library's
// own and with these; and the lock must be held again after a wait whose time was over.
static uint32_t used()                          // of a processor by this thread, in microseconds
{
#ifdef __vita__
    SceKernelThreadInfo info = {};
    info.size = sizeof info;
    return sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) >= 0 ? (uint32_t)info.runClocks : 0;
#else
    timespec t;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
    return (uint32_t)(t.tv_sec * 1000000 + t.tv_nsec / 1000);
#endif
}
struct Theirs {
    std::mutex lock;
    std::condition_variable at;
    typedef std::unique_lock<std::mutex> Hold;
    void tell() { at.notify_all(); }
    template <class There> void wait(Hold &hold, There there) { while (!there()) at.wait_for(hold, std::chrono::milliseconds(100)); }
};
struct Ours {
    Lock lock;
    Word at{lock};
    typedef std::unique_lock<Lock> Hold;
    void tell() { at.notify_all(); }
    template <class There> void wait(Hold &hold, There there) { wait_until(at, hold, there); }
};
template <class Kind> static void turns(const char *name, int times)
{
    static Kind k;                              // as long as the program
    static int turn, last;
    static uint32_t other;
    last = times;
    const auto play = [](int me) {
        const uint32_t before = used();
        typename Kind::Hold hold(k.lock);
        for (int n = me; n < 2 * last; n += 2) {
            k.wait(hold, [&] { return turn == n; });
            turn++;
            k.tell();
        }
        hold.unlock();
        return used() - before;
    };
    std::thread one([&] { other = play(1); });
    const uint32_t since = spent_now(), mine = play(0);
    one.join();
    const uint32_t took = spent_now() - since;
    tell("       %d turns each, %s: %.1f us from a word to the answer, of these %.1f of a processor\n", times, name, (double)took / times, (double)(mine + other) / times);
}
static bool held()
{
    static Lock lock;
    static Word never(lock);
    static int count;
    enum { TIMES = 40 };
    const auto add = [] {
        for (int n = 0; n < TIMES; n++) {
            std::unique_lock<Lock> hold(lock);
            never.at.wait(hold, 1);             // nobody tells: the time is over
            const int was = count;
            std::this_thread::sleep_for(std::chrono::microseconds(300));
            count = was + 1;
        }
    };
    std::thread one(add), two(add);
    add();
    one.join();
    two.join();
    const bool good = count == 3 * TIMES;
    tell("%s  the lock after a wait whose time was over: %d of %d\n", good ? "ok   " : "WRONG", count, 3 * TIMES);
    return good;
}
// Whether words get lost, or are only heard late (stage.h: WaitCount). One thread gives a word 1 to 30 ms after the last was heard, or
// now and then after more than the 100 ms that a wait may last; another waits for it. With the lock held by who tells, as the
// port does, and without; with nobody else, and with as many busy threads as there are processors, or one more; and with a
// shorter limit: what is lost would then be found sooner, what is late would not.
static void words(const char *name, int busy, bool held, int often, int times)
{
    static Lock lock;                           // one at a time
    static Word word(lock);
    static int given, heard;
    static std::atomic<bool> stop;
    given = heard = 0;
    stop = false;
    WaitCount &c = g_waits[WAIT_TEST];
    for (std::atomic<uint32_t> *n : {&c.sleeps, &c.slow, &c.slowest, &c.crossed, &c.longest, &c.lost, &c.worst, &c.slept})
        *n = 0;
    const int usual = g_look_again.exchange(often);
    std::vector<std::thread> others;
    for (int k = 0; k < busy; k++)              // as the port's threads: work of some ms, and then a short sleep
        others.emplace_back([k] {
            Random r(50 + k);
            while (!stop) {
                const uint32_t since = spent_now(), work = 3000 + r.below(12000);
                while (spent_now() - since < work) {}
                std::this_thread::sleep_for(std::chrono::microseconds(500));
            }
        });
    std::thread hears([&] {
        std::unique_lock<Lock> hold(lock);
        while (heard < times) {
            wait_until(word, hold, [] { return given != heard; });
            heard = given;
        }
    });
    Random r(9);
    for (int n = 0; n < times; n++) {
        std::this_thread::sleep_for(std::chrono::microseconds(n % 16 == 15 ? 90000 + r.below(20000) : 1000 + r.below(29000)));
        for (bool ready = false; !ready;) {
            {
                std::lock_guard<Lock> hold(lock);
                ready = heard == given;
            }
            if (!ready)
                std::this_thread::sleep_for(std::chrono::microseconds(200));
        }
        {
            std::lock_guard<Lock> hold(lock);
            given++;
            word.since = spent_now();
            if (held)
                word.at.tell_all();
        }
        if (!held)
            word.at.tell_all();
    }
    hears.join();
    stop = true;
    for (std::thread &t : others)
        t.join();
    g_look_again = usual;
    tell("       %s: %u words; %u heard after 5 ms or more, at most %.1f ms; %u crossed with the end of the wait, at most %.1f; %u lost, at most %.1f\n", name, (unsigned)c.sleeps, (unsigned)c.slow,
         c.slowest / 1000.0, (unsigned)c.crossed, c.longest / 1000.0, (unsigned)c.lost, c.worst / 1000.0);
}
static bool waits()
{
#ifdef __vita__
    const int times = 2000;
#else
    const int times = 20000;
#endif
    turns<Theirs>("the C++ library's wait", times);
    turns<Ours>("ours", times);
    bool good = held();
#ifdef __vita__
    const int some = 150, most = 3;
#else
    const int some = 40, most = std::max(1, (int)std::thread::hardware_concurrency());
#endif
    words("nobody else", 0, true, 100, some);
    words("nobody else, told without the lock", 0, false, 100, some);
    words("all processors busy", most, true, 100, some);
    words("one thread too many", most + 1, true, 100, some);
    words("one thread too many, a limit of 20 ms", most + 1, true, 20, some);
    words("one thread too many, told without the lock", most + 1, false, 100, some);
#ifdef __vita__
    static Ours k;                              // a thread that is not pthread's
    static int step;
    const SceUID id = sceKernelCreateThread("bare", [](SceSize, void *) {
        Ours::Hold hold(k.lock);
        k.wait(hold, [] { return step == 1; });
        step = 2;
        k.tell();
        return 0;
    }, 0x10000100, 64 << 10, 0, 0, nullptr);
    if (id >= 0 && sceKernelStartThread(id, 0, nullptr) >= 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        Ours::Hold hold(k.lock);
        step = 1;
        k.tell();
        const uint32_t since = spent_now();
        while (step != 2 && spent_now() - since < 1000000)
            k.at.at.wait(hold, 10);
    }
    tell("%s  a thread that is not pthread's\n", step == 2 ? "ok   " : "WRONG");
    good &= step == 2;
#endif
    return good;
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IONBF, 0);
#ifdef __vita__
    const int usual = 12;
#else
    const int usual = 40;
#endif
    const int chains = argc > 1 ? atoi(argv[1]) : usual;
    const uint32_t seed = argc > 2 ? (uint32_t)atoi(argv[2]) : 1;
#ifdef __vita__
    scePowerSetArmClockFrequency(444);
    mkdir("ux0:data", 0777);
    mkdir("ux0:data/ruleofrose", 0777);
    g_report = fopen("ux0:data/ruleofrose/ahead.txt", "w");
#endif
    g_drawn_by = drawn;
    g_enhance.card = 1;
    int wrong = !waits();
    gfx_reset();
    wrong += !at_once(seed);
    static Seen alone, other;
    for (uint32_t s = seed; s < seed + 5; s++) {
        const bool room = s == seed + 4;
        const uint32_t many = room ? (uint32_t)std::max(1, chains / 4) : (uint32_t)chains;
        play(0, (int)many, s, alone, room);
        if (room) {
            const uint32_t *const n = alone.sent;
            tell("       a room full of people, alone: %.2f ms a chain of VU1's thread; %u programs, %u quadwords, %u vertices, %u lit, %u corners, %u near the edge, %u of no triangle that shows, %u cut\n", alone.ms,
                 n[SENT_PROGRAMS] / many, n[SENT_UNPACKED] / many, n[SENT_PLACED] / many, n[SENT_LIT] / many, n[SENT_CORNERS] / many, n[SENT_CORNERS_NEAR] / many, n[SENT_CORNERS_UNSEEN] / many, n[SENT_CUT] / many);
        } else {
            tell("       seed %u, alone: %.2f ms a chain of VU1's thread, %u programs\n", s, alone.ms, alone.sent[SENT_PROGRAMS] / many);
        }
        g_strips_at_once = false;
        play(0, (int)many, s, other, room);
        g_strips_at_once = true;
        const bool as_packets = alone.sum == other.sum && alone.corners == other.corners && !memcmp(&alone.vif, &other.vif, sizeof alone.vif);
        tell("%s  seed %u, alone, all strips by way of VU1's memory: %.2f ms; %u corners\n", as_packets ? "ok   " : "WRONG", s, other.ms, (unsigned)other.corners);
        wrong += !as_packets;
        for (const int ahead : {0, 1, 2}) {
            g_told = 0;
            play(ahead, (int)many, s, other, room);
            const bool drawn_same = alone.sum == other.sum && alone.corners == other.corners, memory = !memcmp(alone.mem, other.mem, sizeof alone.mem),
                       vif = !memcmp(&alone.vif, &other.vif, sizeof alone.vif), counted = !memcmp(alone.sent, other.sent, 4 * SENT_AHEAD);
            // Compared, VU1's thread waits for the other one, so this has nothing to do with time: that one must know its way
            // through each chain, and nearly all that it does must be as it thought.
            const uint32_t taken = other.sent[SENT_AHEAD_TAKEN], asked = other.sent[SENT_AHEAD_GIVEN], unknown = other.sent[SENT_AHEAD_UNKNOWN];
            const bool useful = ahead != 2 || (taken && !unknown && 4 * taken >= 3 * asked);
            const bool good = drawn_same && memory && vif && counted && useful && !g_told;
            tell("%s  seed %u, %s: %.2f ms; %u corners, %u programs, %u of them ahead; asked %u times, good %u, changed %u, late %u, not known %u%s%s%s%s%s\n", good ? "ok   " : "WRONG", s,
                 ahead == 2 ? "compared" : ahead ? "ahead" : "alone again", other.ms, (unsigned)other.corners, other.sent[SENT_PROGRAMS], other.sent[SENT_AHEAD], other.sent[SENT_AHEAD_GIVEN],
                 other.sent[SENT_AHEAD_TAKEN], other.sent[SENT_AHEAD_CHANGED], other.sent[SENT_AHEAD_LATE], other.sent[SENT_AHEAD_UNKNOWN], drawn_same ? "" : "; OTHER triangles",
                 memory ? "" : "; OTHER memory", vif ? "" : "; OTHER state of VIF1", counted ? "" : "; OTHER counts",
                 useful ? "" : "; NOTHING gained by going ahead");
            wrong += !good;
        }
    }
    tell(wrong ? "ahead: %d wrong\n" : "ahead: OK\n", wrong);
#ifdef __vita__
    if (g_report)
        fclose(g_report);
#endif
    _exit(wrong != 0);
}
