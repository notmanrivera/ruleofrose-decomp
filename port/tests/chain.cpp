// How long the game's own thread takes to copy a chain that it sends (host/dma.cpp), and with what: a made-up chain of the
// shape that the game's have in play, some 5700 pieces of 150 bytes from all over 24 MB, read in several ways. And how long it
// takes to look at the pictures that a chain sends by reference, to know whether they are new.
//   chain [TIMES [SEED]]
// The times are worth reading on a PS Vita alone, where it is rorchain.vpk: it needs no disc and writes
// ux0:data/ruleofrose/chain.txt. Everywhere it says whether each way brings the same.
#include "../src/host/dma.h"
#include "../src/host/gs.h"
#include "../src/host/runtime.h"

#include "arith.h"
#include "enhance.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif
#ifdef __vita__
#include <psp2/power.h>
// As room.cpp has them.
extern "C" {
extern const unsigned int sceUserMainThreadStackSize = 1 << 20;
unsigned int _pthread_stack_default_user = 256 << 10, _newlib_heap_size_user = 64 << 20;
}
#endif

// The game's memory, for dma.cpp: an array of the program, as on a Vita. Nothing is at the PS2's other places.
enum : uint32_t { MEMORY = 24u << 20, WORDS = MEMORY / 4 };
extern "C" {
alignas(64) uint8_t ror_guest_ram[MEMORY];
uint8_t ror_scratchpad[16], ror_ee_registers[16], ror_vu_memory[16], ror_gs_registers[16];
}
static uint32_t *const g_memory = (uint32_t *)::ror_guest_ram;

RorEnhance g_enhance;

namespace ror {
Options g_opt;
std::atomic<bool> g_card_draws;
#ifdef ROR_GUEST_IN_PROGRAM
Block g_own_blocks[2];
#endif
void room_thread(const char *, void *, size_t) {}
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
static int g_told;
void log(const char *fmt, ...)
{
    char line[1024];
    va_list a;
    va_start(a, fmt);
    vsnprintf(line, sizeof line, fmt, a);
    va_end(a);
    g_told++;
    tell("%s\n", line);
}
Job chain_job() { return Job(); }
void chain_send(int, Job &&, bool) {}
}  // namespace ror
using namespace ror;

// ------------------------------------------------------------ a chain

// As i3d makes one (src/mw/i3d.cpp): in one block the tags, with some data between them; the data that they refer to lies with
// each model, one strip's after the other's, and the models all over the memory.
struct Made {
    enum : uint32_t { TAGS = 1 << 18, TABLE = TAGS, MODELS = TAGS + 64, EACH = 6144 };      // words
    uint32_t at = 0, pieces = 0, bytes = 0, tag_lines = 0, data_lines = 0;
    Random r;
    explicit Made(uint32_t seed) : r(seed) {}

    static uint32_t address(uint32_t word) { return (uint32_t)(uintptr_t)(g_memory + word); }
    void tag(uint32_t id, uint32_t qwords, uint32_t to, uint32_t code)
    {
        const uint32_t t[4] = {id << 28 | qwords, to, 0, code};
        memcpy(g_memory + at, t, 16);
        at += 4;
    }
    void ref(uint32_t &from, uint32_t qwords)
    {
        // i3d drops the top four bits, or has those of another view of the memory.
        const uint32_t view = r.below(8), whole = address(from), at = view == 0 ? whole : (whole & 0x0FFFFFFF) | (view == 1 ? 0x20000000 : view == 2 ? 0x30000000 : 0);
        tag(3, qwords, at, 0x6C000000 | qwords << 16);
        count(from, qwords);
        from += 4 * qwords;
    }
    void here(uint32_t qwords)
    {
        tag(1, qwords, 0, 0x6C000000 | qwords << 16);
        count(at, qwords);
        at += 4 * qwords;
    }
    void count(uint32_t from, uint32_t qwords)
    {
        pieces++;
        bytes += 16 * qwords;
        data_lines += (from + 4 * qwords + 7) / 8 - from / 8;
    }
    void make(uint32_t most)
    {
        for (uint32_t k = 0; k < WORDS; k += 1)
            g_memory[k] = k * 2654435761u;
        while (pieces < most) {
            uint32_t model = MODELS + r.below((WORDS - MODELS) / EACH) * EACH, part[4];
            for (uint32_t &p : part)                    // its corners, texture places and colours, and its vertices
                p = model, model += EACH / 4;
            here(4 + r.below(12));                      // registers, matrices
            for (uint32_t batches = 1 + r.below(4); batches--;) {
                const uint32_t vertices = 16 + r.below(29);
                ref(part[3], vertices);
                ref(part[3], vertices);
                here(3 + r.below(4));
                for (uint32_t strips = 1 + r.below(7); strips--;) {
                    const uint32_t n = r.below(4) ? 20 : 3 + r.below(18);
                    uint32_t kind = TABLE;
                    ref(part[0], (n + 3) / 4);
                    ref(part[1], n);
                    ref(part[2], (n + 3) / 4);
                    ref(kind, 3);
                }
            }
        }
        tag(7, 0, 0, 0);
        tag_lines = (at + 7) / 8;
        if (at > TAGS) {
            printf("too long a chain\n");
            _exit(2);
        }
    }
};

// ------------------------------------------------------------ the ways

struct Piece { const uint32_t *from; uint32_t to, words; };
static std::vector<Piece> g_pieces;
static uint32_t g_seen;                                 // so that what is only read is read

// The walk alone, as read_chain's; `each` gets every piece.
template <class Each> static void walk(Each each)
{
    uint32_t to = 0, sum = 0;
    for (const uint32_t *t = g_memory;;) {
        const uint32_t qwords = t[0] & 0xFFFF, id = t[0] >> 28 & 7;
        sum += t[3];
        if (id == 7)
            break;
        const uint32_t *const from = id == 3 ? guest(t[1]) : t + 4;
        each(t, from, to, 4 * qwords);
        to += 2 + 4 * qwords;
        t = id == 3 ? t + 4 : t + 4 + 4 * qwords;
        __builtin_prefetch(t);
    }
    g_seen += sum;
}
static inline void line(uint32_t *to, const uint32_t *from)
{
#ifdef __ARM_NEON
    const uint32x4_t a = vld1q_u32(from), b = vld1q_u32(from + 4);
    vst1q_u32(to, a);
    vst1q_u32(to + 4, b);
#else
    memcpy(to, from, 32);
#endif
}
static inline void copy(uint32_t *to, const uint32_t *from, uint32_t words)
{
    for (; words >= 8; words -= 8, to += 8, from += 8)
        line(to, from);
    if (words)
        memcpy(to, from, 16);
}
static const int kChain[] = {0, 3};                      // --chain
enum { CHAINS = 2, TAGS = CHAINS, READING, READING_AHEAD, WRITING, NEAR, PLAIN, COPY_AGAIN, WAYS };
static const char *const kWay[WAYS - CHAINS] = {"its tags alone", "tags, and a word of each line of the data", "the same, 8 lines asked for ahead: what who reads it in place would pay",
    "the writing alone, from a place that is near", "all of it, but from and to places that are near", "one piece after the other, nothing asked for", "reading the copy later, 6 lines asked for ahead, as VIF1 does"};
static bool brings_all(int way) { return way < CHAINS || way == PLAIN; }

static void go(int way, Job &job, uint32_t words)
{
    if (way < CHAINS) {
        job.data.clear();
        job.packets.clear();
        read_chain(job, 1, Made::address(0), true, kChain[way], !kChain[way]);
        return;
    }
    job.data.resize(words);
    uint32_t *const out = job.data.data();
    alignas(64) static uint32_t near[4096], small[4096];            // two halves of what the first cache holds
    switch (way) {
    case TAGS:
        walk([](const uint32_t *, const uint32_t *, uint32_t, uint32_t) {});
        break;
    case READING: {
        uint32_t sum = 0;
        walk([&](const uint32_t *, const uint32_t *from, uint32_t, uint32_t n) {
            for (uint32_t k = 0; k < n; k += 8)
                sum += from[k];
            sum += from[n - 1];
        });
        g_seen += sum;
        break;
    }
    case READING_AHEAD: {
        g_pieces.clear();
        walk([&](const uint32_t *, const uint32_t *from, uint32_t to, uint32_t n) { g_pieces.push_back(Piece{from, to, n}); });
        const Piece *next = g_pieces.data(), *const end = next + g_pieces.size();
        uint32_t in = 0, sum = 0;
        const auto ask = [&] {
            if (next == end)
                return;
            __builtin_prefetch(next->from + in);
            if ((in += 8) >= next->words)
                next++, in = 0;
        };
        for (int k = 0; k < 8; k++)
            ask();
        for (const Piece &p : g_pieces) {
            for (uint32_t k = 0; k < p.words; k += 8) {
                ask();
                sum += p.from[k];
            }
            sum += p.from[p.words - 1];
        }
        g_seen += sum;
        break;
    }
    case WRITING:
        for (const Piece &p : g_pieces)
            copy(out + p.to, near + (p.to & 1023) / 4 * 4, p.words);
        break;
    case NEAR:
        for (const Piece &p : g_pieces)
            copy(small + (p.to & 1023) / 4 * 4, near + (p.to & 1023) / 4 * 4, p.words);
        break;
    case PLAIN:
        walk([&](const uint32_t *t, const uint32_t *from, uint32_t to, uint32_t n) {
            out[to] = t[2];
            out[to + 1] = t[3];
            copy(out + to + 2, from, n);
        });
        break;
    case COPY_AGAIN: {
        uint32_t sum = 0;
        for (uint32_t k = 0; k < words; k += 8) {
            __builtin_prefetch(out + k + 48);
            sum += out[k];
        }
        g_seen += sum;
        break;
    }
    }
}

// ------------------------------------------------------------ the pictures

// As many as in a room with the children (A168), and as large; each somewhere else.
enum { PICTURES = 36, QUADWORDS = 1382 * 64 / PICTURES / 4 * 4 };
static const uint32_t *g_picture[PICTURES];
static void choose_pictures(uint32_t seed)
{
    Random r(seed);
    for (int k = 0; k < PICTURES; k++)                  // each its own part of the memory, so that none lies in two
        g_picture[k] = g_memory + (WORDS / PICTURES * (uint32_t)k + r.below(WORDS / PICTURES - 4 * QUADWORDS)) / 32 * 32;
}
// A word of each line, `Ahead` lines asked for before (0: none), in `Parts` places of the picture at a time.
template <int Ahead, int Parts> static void look(const uint32_t *p)
{
    enum { LINES = QUADWORDS / 2 / Parts };
    uint32_t sum = 0;
    for (uint32_t k = 0; k < LINES; k++)
        for (uint32_t part = 0; part < Parts; part++) {
            const uint32_t *const from = p + 8 * (k + part * LINES);
            if (Ahead)
                __builtin_prefetch(from + 8 * Ahead);
            sum += *from;
        }
    g_seen += sum;
}
// All of it, `Bytes` with one instruction.
template <int Bytes> static void load(const uint32_t *p)
{
#if defined __ARM_NEON && defined __arm__
    uint32x4_t all = vdupq_n_u32(0);
    for (uint32_t k = 0; k < 4 * QUADWORDS; k += 16) {
        __builtin_prefetch(p + k + 64);
        __builtin_prefetch(p + k + 72);
        if (Bytes == 64)
            __asm__("vldm %1, {d16-d23}\n\tveor %q0, %q0, q8\n\tveor %q0, %q0, q11" : "+w"(all) : "r"(p + k) : "d16", "d17", "d18", "d19", "d20", "d21", "d22", "d23", "memory");
        else
            all = veorq_u32(veorq_u32(all, vld1q_u32(p + k)), veorq_u32(vld1q_u32(p + k + 4), veorq_u32(vld1q_u32(p + k + 8), vld1q_u32(p + k + 12))));
    }
    g_seen += vgetq_lane_u32(all, 0) ^ vgetq_lane_u32(all, 1);
#else
    look<8, 1>(p);
#endif
}
static void sum_up(const uint32_t *p) { g_seen += picture_sum(p, QUADWORDS).v[0]; }
static void sum_near(const uint32_t *)                  // as much, from a place that is near
{
    for (int k = 0; k < QUADWORDS; k += 256)
        g_seen += picture_sum(g_memory, 256).v[0];
}
static const struct { const char *name; void (*look)(const uint32_t *); } kLook[] = {
    {"as the port does it (picture_sum)", sum_up},
    {"the same with what is near: the instructions alone", sum_near},
    {"a word of each line, nothing asked for", look<0, 1>},
    {"2 lines asked for ahead", look<2, 1>},
    {"4 lines", look<4, 1>},
    {"8 lines", look<8, 1>},
    {"16 lines", look<16, 1>},
    {"32 lines", look<32, 1>},
    {"8 lines, in two places at a time", look<8, 2>},
    {"8 lines, in four places at a time", look<8, 4>},
    {"nothing asked for, in four places at a time", look<0, 4>},
    {"all words, 16 bytes with one instruction", load<16>},
    {"all words, 64 bytes with one instruction", load<64>},
};

static double ms_now() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

// Something else in the caches, as after the game's work of a vsync or two.
static void forget_all()
{
    static std::vector<uint32_t> other(3 << 18, 1);     // 3 MB
    uint32_t sum = 0;
    for (size_t k = 0; k < other.size(); k += 8)
        sum += other[k]++;
    g_seen += sum;
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    const int times = argc > 1 ? std::max(1, atoi(argv[1])) : 12;
    const uint32_t seed = argc > 2 ? (uint32_t)atoi(argv[2]) : 1;
#ifdef __vita__
    scePowerSetArmClockFrequency(444);
    mkdir("ux0:data", 0777);
    mkdir("ux0:data/ruleofrose", 0777);
    g_report = fopen("ux0:data/ruleofrose/chain.txt", "w");
#endif
#ifdef ROR_GUEST_IN_PROGRAM
    g_own_blocks[0] = Block{(uint32_t)(uintptr_t)g_memory, MEMORY};
#endif
    Made made(seed);
    made.make(5700);
    choose_pictures(seed);
    int wrong = 0;
    std::vector<uint32_t> want;
    walk([&](const uint32_t *t, const uint32_t *from, uint32_t, uint32_t words) {
        want.insert(want.end(), t + 2, t + 4);
        want.insert(want.end(), from, from + words);
    });
    want.insert(want.end(), {0, 0});                    // the last tag's
    const uint32_t words = (uint32_t)want.size();
    tell("a chain: %u pieces, %u KB of data, %u bytes each; lines of 32 bytes: %u of tags and what lies between them, %u of data, %u written\n", made.pieces, made.bytes / 1024,
         made.bytes / made.pieces, made.tag_lines, made.data_lines, words / 8);
    for (const int busy : {0, 2}) {
        std::atomic<bool> stop{false};
        std::vector<std::thread> others;
        for (int k = 0; k < busy; k++)                  // as VU1's thread and the GS's: a copy that never ends
            others.emplace_back([&stop] {
                std::vector<uint32_t> a(1 << 18, 1), b(1 << 18);
                while (!stop) {
                    memcpy(b.data(), a.data(), a.size() * 4);
                    a[0] += b[1];
                }
            });
        if (busy)
            tell("with %d other threads that copy all the time:\n", busy);
        double tags = 0;
        for (int way = 0; way < WAYS; way++) {
            Job jobs[3];                                // the port has more than one, too
            double least = 1e9, all = 0;
            bool right = true;
            for (int n = 0; n < times + 3; n++) {       // the first three are for the memory to be there
                Job &job = jobs[n % 3];
                forget_all();
                const double from = ms_now();
                go(way, job, words);
                const double ms = ms_now() - from;
                if (n < 3)
                    continue;
                least = std::min(least, ms);
                all += ms;
                if (brings_all(way))
                    right &= job.data.size() == words && std::equal(want.begin(), want.end() - 2, job.data.data());
            }
            all /= times;
            if (way == TAGS)
                tags = all;
            tell("%s  %.2f ms (least %.2f), %.2f us a piece: ", right ? "ok   " : "WRONG", all, least, all * 1000 / made.pieces);
            if (way < CHAINS)
                tell("--chain %d", kChain[way]);
            else
                tell("%s", kWay[way - CHAINS]);
            if (way == READING || way == READING_AHEAD)
                tell("; %.0f ns a line of the data", (all - tags) * 1e6 / made.data_lines);
            if (way == WRITING || way == COPY_AGAIN)
                tell("; %.0f ns a line", all * 1e6 / (words / 8));
            tell("\n");
            wrong += !right;
        }
        tell("%d pictures, %d KB:\n", PICTURES, PICTURES * QUADWORDS / 64);
        for (const auto &way : kLook) {
            double least = 1e9, all = 0;
            for (int n = 0; n < times; n++) {
                forget_all();
                const double from = ms_now();
                for (const uint32_t *p : g_picture)
                    way.look(p);
                const double ms = ms_now() - from;
                least = std::min(least, ms);
                all += ms;
            }
            all /= times;
            tell("ok     %.2f ms (least %.2f), %.0f ns a line: %s\n", all, least, all * 1e6 / (PICTURES * QUADWORDS / 2), way.name);
        }
        stop = true;
        for (std::thread &t : others)
            t.join();
    }
    wrong += g_told;
    tell(wrong ? "chain: %d wrong\n" : "chain: OK\n", wrong);
    if (g_seen == 12345)
        tell(" \n");
#ifdef __vita__
    if (g_report)
        fclose(g_report);
#endif
    _exit(wrong != 0);
}
