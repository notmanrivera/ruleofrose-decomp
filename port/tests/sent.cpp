// The pictures that the game sends by reference (host/picture.h, "pictures that wait" in
// host/gs.cpp): everything that is drawn, and all that is read back, must be the same as
// when each is copied into the GS's memory at once. Made-up frames are sent twice, as
// i3d sends them, with a DMA chain for VIF1: once with its `ref` tags, and once with
// `refs`, which the port copies. The card is made up too (below): it notes each triangle
// with all that decides what it looks like.
//   sent [FRAMES [SEED]]
// The texels change in place while the threads still work on what was sent.
#include "../src/host/gif.cpp"

#include "arith.h"
#include "host/gsgl.h"
#include "host/newtex.h"
#include "host/sharptext.h"

#include <sys/mman.h>
#include <unistd.h>

#include <thread>

RorEnhance g_enhance;
extern "C" int ror_wide(void) { return 0; }

namespace ror {
Options g_opt;
volatile long g_vsyncs;
void log(const char *fmt, ...) { (void)fmt; }
void room_thread(const char *, void *, size_t) {}
int drawing_threads() { return 2; }
uint64_t new_name(const std::vector<uint32_t> &, int, int, int &) { return 0; }
void new_dump(uint64_t, const std::vector<uint32_t> &, int, int) {}
bool new_wanted() { return false; }
bool new_exists(uint64_t) { return false; }
NewState new_take(uint64_t, int, int, int, std::vector<uint32_t> &, int &) { return NEW_NONE; }
bool sharp_text(const std::vector<uint32_t> &, int, int, int, float, std::vector<uint32_t> &) { return false; }

// ------------------------------------------------------------ the card

struct Image { int w, h; bool target; std::vector<uint32_t> pixels; uint64_t sum; };
static std::vector<Image> g_images;
static std::vector<uint64_t> g_drawn_list;      // a number for each triangle
static unsigned g_textures;                     // made

static uint64_t sum_of(uint64_t h, const void *data, size_t bytes)
{
    const uint8_t *p = (const uint8_t *)data;
    for (size_t k = 0; k < bytes; k++)
        h = (h ^ p[k]) * 1099511628211ull;
    return h;
}
template <class T> static uint64_t with(uint64_t h, const T &v) { return sum_of(h, &v, sizeof v); }

bool gl_start() { return true; }
void gl_lost() {}
void gl_scale(int) { g_images.clear(); }
int gl_target(int w, int h, bool)
{
    g_images.push_back(Image{w, h, true, std::vector<uint32_t>((size_t)w * h), 0});
    return (int)g_images.size() - 1;
}
int gl_texture(int w, int h, const uint32_t *pixels, bool)
{
    g_textures++;
    g_images.push_back(Image{w, h, false, {}, with(sum_of(7, pixels, (size_t)w * h * 4), w)});
    return (int)g_images.size() - 1;
}
int gl_texture(int w, int h, const uint8_t *indices, const uint32_t *palette)
{
    std::vector<uint32_t> pixels((size_t)w * h);
    for (size_t k = 0; k < pixels.size(); k++)
        pixels[k] = palette[indices[k]];
    return gl_texture(w, h, pixels.data(), false);
}
void gl_free(int) {}
void gl_load(int target, int w, int h, const void *pixels, int x, int y)
{
    Image &t = g_images[(size_t)target];
    for (int r = 0; r < h; r++)
        memcpy(&t.pixels[(size_t)(y + r) * t.w + x], (const uint32_t *)pixels + (size_t)r * w, (size_t)w * 4);
}
void gl_store(int target, int w, int h, void *pixels)
{
    for (int r = 0; r < h; r++)
        memcpy((uint32_t *)pixels + (size_t)r * w, &g_images[(size_t)target].pixels[(size_t)r * g_images[(size_t)target].w], (size_t)w * 4);
}
void gl_draw(const GlState &s, const GlTriangles &v)
{
    uint64_t look = with(with(with(with(5, s.tw), s.th), s.ztst), s.a * 27 + s.b * 9 + s.c * 3 + s.d);
    look = with(with(with(with(look, s.x0), s.y0), s.x1), s.y1);
    if (s.texture >= 0) {
        const Image &t = g_images[(size_t)s.texture];
        uint64_t sum = t.sum;
        if (t.target) {                 // as if it came from memory: which of the two is asked does not matter
            sum = 7;
            for (int r = 0; r < 1 << s.th; r++)
                sum = sum_of(sum, &t.pixels[(size_t)r * t.w], 4u << s.tw);
            sum = with(sum, 1 << s.tw);
        }
        look = with(look, sum);
    }
    Image &to = g_images[(size_t)s.target];
    for (size_t k = 0; k + 2 < v.size(); k += 3) {
        const GlVertex three[3] = {v[k], v[k + 1], v[k + 2]};
        const uint64_t one = sum_of(look, three, sizeof three);
        g_drawn_list.push_back(one);
        // Something of it in the target: a small square, at its first corner.
        const int x = std::max(0, std::min(to.w - 8, (int)v[k].x)), y = std::max(0, std::min(to.h - 8, (int)v[k].y));
        for (int c = 0; c < 64; c++)
            to.pixels[(size_t)(y + c / 8) * to.w + x + c % 8] = (uint32_t)one * (uint32_t)(c + 1) | 0x80000000;
    }
}
void gl_grain(int, int, int, int, int, float, float, unsigned) {}
void gl_corners(int, int, int, float, float, float, float) {}
void gl_read(int target, int x, int y, int w, int h, uint32_t *out, bool)
{
    for (int r = 0; r < h; r++)
        memcpy(out + (size_t)r * w, &g_images[(size_t)target].pixels[(size_t)(y + r) * g_images[(size_t)target].w + x], (size_t)w * 4);
}
unsigned gl_show(int, int, int, int, int, int, bool) { return 0; }
unsigned gl_shown(int, unsigned card) { return card; }
void gl_then(void (*what)(void *), void *arg) { what(arg); }
void gl_settle() {}
bool GlState::reads_picture() const { return false; }
}  // namespace ror
using namespace ror;

// ------------------------------------------------------------ the frames

enum { CT32 = 0x00, CT16 = 0x02, T8 = 0x13, T4 = 0x14 };
enum { FRAME = 0, SMALL = 0x1C00, TEXTURES = 0x2000, PALETTES = 0x3E00 };

struct Chain {
    std::vector<uint64_t> words;
    size_t start = 0;
    void put(uint64_t a, uint64_t b) { words.push_back(a); words.push_back(b); }
    // A+D registers, in a tag of the DMA's own.
    void registers(std::initializer_list<std::pair<int, uint64_t>> regs)
    {
        const uint64_t n = regs.size();
        put(0x10000000 | (n + 1), (0x50000000 | (n + 1)) << 32);
        put(1ull << 60 | 0x8000 | n, 0xE);
        for (const auto &r : regs)
            put(r.second, (uint64_t)r.first);
    }
    void image(uint32_t bp, uint32_t bw, int psm, uint32_t w, uint32_t h, const void *pixels, uint32_t qwords, bool ref)
    {
        registers({{0x50, (uint64_t)bp << 32 | (uint64_t)bw << 48 | (uint64_t)psm << 56}, {0x51, 0}, {0x52, w | (uint64_t)h << 32}, {0x53, 0}});
        put(0x10000001, 0x5000000100000000);
        put(qwords | 0x8000 | 1ull << 59, 0);
        put((uint64_t)(uint32_t)(uintptr_t)pixels << 32 | qwords | (ref ? 0x30000000 : 0x40000000), (uint64_t)(0x50000000 | qwords) << 32);
    }
    void move(uint32_t from, uint32_t to, uint32_t pages)      // as i3dPackVramCopy
    {
        for (uint32_t k = 0; k < pages; k++) {
            const uint32_t n = (to < from ? k : pages - 1 - k) * 32;
            registers({{0x50, (from + n) | 0x10000 | (uint64_t)(to + n) << 32 | 1ull << 48}, {0x51, 0}, {0x52, 1ull << 37 | 0x40}, {0x53, 2}});
        }
    }
};

struct Texels { int psm; uint32_t w, h, bw, qwords; uint8_t *data; };

static int g_wrong;
struct Seen { std::vector<uint64_t> drawn; std::vector<uint32_t> memory; std::vector<uint32_t> pictures; unsigned textures; };

static Seen play(bool ref, int frames, uint32_t seed, bool smooth)
{
    enum { MANY = 40 };
    alignas(16) static uint8_t bytes[MANY][256 * 256 + 256];
    alignas(16) static uint64_t chains[2][1 << 17];
    Seen seen;
    Random r(seed);
    g_vsyncs = 0;
    g_enhance = RorEnhance();
    g_enhance.card = 1;
    gfx_reset();
    const auto show = [&] {
        GsPicture p;
        p.dispfb = 8 << 9;
        p.display = (uint64_t)511 << 32 | (uint64_t)447 << 44;
        gfx_picture(p);
        for (uint32_t k = 0; k < p.pixels.size(); k += 7)
            seen.pictures.push_back(p.pixels[k]);
    };
    gfx_swap(0, 0);
    show();                             // forgets what the card has
    show();
    wait_all();
    g_enhance.smooth = smooth;
    static std::vector<uint64_t> none(1 << 19);
    for (const auto &w : {std::pair<int, uint64_t>{0x50, 16ull << 48}, {0x51, 0}, {0x52, 1024 | 1024ull << 32}, {0x53, 0}})
        gs_write(w.first, w.second);
    gs_image(none.data(), 1 << 19);
    seen.pictures.clear();
    g_drawn_list.clear();
    g_textures = 0;
    Texels texels[MANY];
    for (int k = 0; k < MANY; k++) {
        const uint32_t size[] = {16, 32, 64, 128, 256};
        Texels &t = texels[k];
        t.psm = k % 8 < 4 ? T8 : k % 8 < 6 ? T4 : k % 8 == 6 ? CT32 : CT16;
        t.w = size[r.below(t.psm == T8 || t.psm == T4 ? 5 : 3)];
        t.h = size[r.below(t.psm == T8 || t.psm == T4 ? 5 : 3)];
        if (k % 16 == 15)
            t.h = t.h * 3 / 4 + 3;          // not whole blocks
        t.bw = std::max(t.psm == T8 || t.psm == T4 ? 2u : 1u, (t.w + 63) / 64);
        const uint32_t bits = t.psm == CT32 ? 32 : t.psm == CT16 ? 16 : t.psm == T8 ? 8 : 4;
        t.qwords = (t.w * t.h * bits + 127) / 128;
        t.data = bytes[k];
        for (uint32_t b = 0; b < sizeof bytes[k]; b++)
            t.data[b] = (uint8_t)(r.below(6) * 40 + b / 512);
    }
    alignas(16) static uint32_t palettes[4][256];
    for (auto &p : palettes)
        for (uint32_t &c : p)
            c = r.bits();
    for (int frame = 0; frame < frames; frame++) {
        Chain c;
        // A frame's draws are the same as the last one's, but moved a little: smooth pairs them.
        Random again(seed + 1 + (uint32_t)(frame / 6));
        const bool other = r.below(4) == 0;
        c.registers({{0x4C, 8ull << 16}, {0x4E, 0xE00 >> 5 | 1ull << 24 | 1ull << 32}, {0x40, 511ull << 16 | 447ull << 48}, {0x18, 1024 * 16 | (uint64_t)(1024 * 16) << 32},
                     {0x46, 1}, {0x47, 1 << 16 | 1 << 17}, {0x1A, 1}, {0x49, 0}, {0x3B, 0x80 | 0x80ull << 32}, {0x14, 0x60}, {0x08, 0}});
        struct Place { uint32_t bp; int which; } place[12];
        int places = 0;
        for (int n = 0; n < 60; n++) {
            Random &q = again;
            const uint32_t what = q.below(20);
            if (what < 8 || !places) {
                const int which = (int)q.below(MANY);
                const Texels &t = texels[which];
                // One in five where something is drawn, too; but not one that begins as a target does and is
                // higher: the card's picture is taken for all of it, unless something near made it old.
                uint32_t bp = TEXTURES + 4 * q.below(q.below(5) ? (PALETTES - TEXTURES) / 4 - 0x140 : 32);
                if (t.psm == CT32 && t.h > 32 && bp < TEXTURES + 0x80)
                    bp += 0x80;
                c.image(bp, t.bw, t.psm, t.w, t.h, t.data, t.qwords, ref);
                place[places < 12 ? places++ : (int)q.below(12)] = Place{bp, which};
            } else if (what < 9) {
                c.image(PALETTES + 4 * q.below(8), 1, CT32, 16, 16, palettes[q.below(4)], 64, ref);
            } else if (what < 11) {
                Place &p = place[q.below((uint32_t)places)];
                const uint32_t to = TEXTURES + 32 * q.below((PALETTES - TEXTURES) / 32 - 9), pages = 1 + q.below(8);
                c.move(p.bp, to, pages);
                if (q.below(3))
                    p.bp = to;
            } else if (what < 12 && !smooth) {
                // Something drawn into the textures' memory, and then used as one. Not with frames
                // drawn twice: gs_untry() leaves there what the first drew. The game does neither.
                const uint32_t at = 32 * q.below(4) + TEXTURES;
                c.registers({{0x4C, at >> 5 | 1ull << 16}, {0x40, 63ull << 16 | 31ull << 48}, {0x00, 6}, {0x01, 0x80000000 | q.bits()}, {0x05, 1024 * 16 | 1024 * 16 << 16},
                             {0x05, (1024 + 60) * 16 | (1024 + 30) * 16 << 16}, {0x4C, 8ull << 16}, {0x40, 511ull << 16 | 447ull << 48}});
                if (q.below(2))
                    place[0] = Place{at, -1};
            } else {
                const Place p = place[q.below((uint32_t)places)];
                uint64_t tex0;
                const uint64_t clut = (uint64_t)(PALETTES + 4 * q.below(8)) << 37 | 1ull << 61;
                const auto log2 = [](uint32_t v) { uint64_t n = 0; while (1u << n < v) n++; return n; };
                if (p.which < 0) {
                    tex0 = p.bp | 1ull << 14 | 6ull << 26 | 5ull << 30 | 1ull << 34;
                } else {
                    const Texels &t = texels[p.which];
                    tex0 = p.bp | (uint64_t)t.bw << 14 | (uint64_t)t.psm << 20 | log2(t.w) << 26 | log2(t.h) << 30 | 1ull << 34 | clut;
                }
                const uint32_t x = 1024 + q.below(400) + (uint32_t)(frame % 6) * 2, y = 1024 + q.below(400), z = 1 + q.below(1000), colour = q.bits();
                c.registers({{0x06, tex0}, {0x00, 4 | 1 << 4}});
                // As VU1 sends a strip: ST and Q, RGBAQ, XYZ2.
                c.put(0x10000000 | 13, (0x50000000ull | 13) << 32);
                c.put(3ull << 60 | 0x8000 | 4, 0x512);
                for (uint32_t k = 0; k < 4; k++) {
                    const float s[2] = {(float)(k & 1), (float)(k >> 1)}, one = 1;
                    uint64_t st;
                    uint32_t bits;
                    memcpy(&st, s, 8);
                    memcpy(&bits, &one, 4);
                    c.put(st, bits);
                    c.put((colour & 255) | (uint64_t)(colour >> 8 & 255) << 32, (colour >> 16 & 255) | (uint64_t)128 << 32);
                    c.put((x + (k & 1) * 40) * 16 | (uint64_t)((y + (k >> 1) * 40) * 16) << 32, z);
                }
            }
        }
        c.put(0x70000000, 0);
        uint64_t *const at = chains[frame & 1];
        if (c.words.size() > sizeof chains[0] / 8) {
            printf("too long a chain\n");
            exit(2);
        }
        memcpy(at, c.words.data(), c.words.size() * 8);
        dma_chain(1, (uint32_t)(uintptr_t)at, true);
        // At once, while the threads are at it: other texels in the same places.
        for (int n = 0; n < 6; n++) {
            const Texels &t = texels[r.below(MANY)];
            const uint32_t a = r.below(t.qwords * 16);
            if (r.below(3))
                t.data[a] ^= (uint8_t)(1 << r.below(8));                    // a single bit
            else
                memset(t.data + a, (int)r.below(256), std::min(t.qwords * 16 - a, 1 + r.below(4000)));
        }
        if (r.below(3) == 0)
            palettes[r.below(4)][r.below(256)] ^= 0x80000000;
        memset(at, 0xFF, c.words.size() * 8);
        g_vsyncs += 2;
        gfx_swap(8 << 9, (uint64_t)511 << 32 | (uint64_t)447 << 44);
        if (other) {
            const uint32_t from = 0x1F00 + 32 * r.below(200), h = 32 + 32 * r.below(3);
            alignas(16) static uint64_t regs[10];
            const uint64_t words[10] = {1ull << 60 | 0x8000 | 4, 0xE, from | 2ull << 16, 0x50, 0, 0x51, 128 | (uint64_t)h << 32, 0x52, 1, 0x53};
            memcpy(regs, words, sizeof regs);
            gif_send(regs, 5);
            std::vector<uint32_t> out(128 * h);
            gfx_read_image(out.data(), 128 * h * 4);
            seen.memory.insert(seen.memory.end(), out.begin(), out.end());
        }
        show();
    }
    wait_all();
    seen.drawn = g_drawn_list;
    seen.textures = g_textures;
    return seen;
}

static void sums()
{
    // Each bit counts, and so does the length.
    std::vector<uint32_t> w(4 * 37);
    Random r(3);
    for (uint32_t &v : w)
        v = r.bits() & 0x80FF00FF;
    const PictureSum all = picture_sum(w.data(), 37);
    int same = picture_sum(w.data(), 36) == all;
    for (size_t k = 0; k < w.size() * 32; k++) {
        w[k / 32] ^= 1u << k % 32;
        same += picture_sum(w.data(), 37) == all;
        // The top bit of the same column, 16 and 64 bytes on: what a sum with a product alone does not see.
        for (const size_t on : {(size_t)4, (size_t)16})
            if (k / 32 + on < w.size()) {
                w[k / 32 + on] ^= 1u << k % 32;
                same += picture_sum(w.data(), 37) == all;
                w[k / 32 + on] ^= 1u << k % 32;
            }
        w[k / 32] ^= 1u << k % 32;
    }
    std::vector<uint32_t> none(4 * 64);
    std::vector<PictureSum> seen;
    for (uint32_t n = 1; n <= 64; n++) {
        const PictureSum s = picture_sum(none.data(), n);
        for (const PictureSum &o : seen)
            same += o == s;
        seen.push_back(s);
    }
    printf("%s  sums: %d that should differ do not\n", same ? "WRONG" : "ok   ", same);
    g_wrong += same != 0;
}

// A chain of every kind of tag, with pieces of all sizes from all over: what is read of it, against a walk
// that takes one piece after the other. Data and tags may lie one over the other; no picture is among them.
static void walks(uint32_t seed, int chains)
{
    enum { WORDS = 1 << 18, PLACE = 1024 };     // each tag has a place of its own, with room for data and tags after it
    alignas(16) static uint32_t memory[WORDS];
    Random r(seed);
    for (uint32_t &w : memory)
        w = r.bits();
    const auto address = [](uint32_t at) { return (uint32_t)(uintptr_t)(memory + at); };
    int wrong = 0;
    size_t words = 0, refs = 0, tags = 0;
    Job job;
    for (int c = 0; c < chains; c++) {
        uint32_t place[WORDS / PLACE], used = 1;
        const uint32_t all = 1 + r.below(WORDS / PLACE);
        for (uint32_t k = 0; k < WORDS / PLACE; k++)
            place[k] = k * PLACE;
        for (uint32_t k = 0; k < all; k++)
            std::swap(place[k], place[k + r.below(WORDS / PLACE - k)]);
        const bool tte = r.below(4) != 0;
        // The chain, and what should be read, as it is made.
        std::vector<uint32_t> want, back;
        struct Ref { size_t at; uint32_t qwords, from; };
        std::vector<Ref> want_refs;
        struct Piece { uint32_t from, words; bool ref; };
        std::vector<Piece> pieces;
        for (uint32_t at = place[0];;) {
            uint32_t *const t = memory + at;
            uint32_t qwc = r.below(5) == 0 ? 0 : r.below(4) ? 1 + r.below(12) : 1 + r.below(100);
            const bool full = at % PLACE + 4 * 102 > PLACE - 4 * 102;       // go on elsewhere
            uint32_t id = 1 + r.below(6);
            if (full)
                id = used < all ? 2 : 7;
            else if (used == all && r.below(8) == 0)
                id = r.below(3) ? 7 : 0;
            if ((id == 2 && used == all) || (id == 5 && (used == all || back.size() == 2)) || (id == 6 && back.empty() && used < all))
                id = 1;
            if (id == 0 || id == 3 || id == 4)
                qwc = r.below(3) ? qwc : 1 + r.below(2000);
            const uint32_t far = 4 * r.below(WORDS / 4 - 2048), next = used < all ? place[used] : 0;
            const bool elsewhere = id == 0 || id == 3 || id == 4;
            t[0] = id << 28 | qwc;
            t[1] = elsewhere ? address(far) : id == 2 || id == 5 ? address(next) : r.bits();
            t[2] = 0;
            t[3] = qwc != 1 && r.below(2) ? 0x50000000 | qwc : r.bits();    // as before a picture; but 1 begins one
            tags++;
            if (tte)
                pieces.push_back(Piece{at + 2, 2, false});
            if (qwc)
                pieces.push_back(Piece{elsewhere ? far : at + 4, 4 * qwc, id == 3 || id == 4});
            const uint32_t after = elsewhere ? at + 4 : at + 4 + 4 * qwc;
            if (id == 0 || id == 7 || (id == 6 && back.empty()))
                break;
            if (id == 6) {
                at = back.back();
                back.pop_back();
            } else if (id == 2 || id == 5) {
                if (id == 5)
                    back.push_back(after);
                at = next;
                used++;
            } else {
                at = after;
            }
        }
        for (const Piece &p : pieces) {
            if (p.ref)
                want_refs.push_back(Ref{want.size(), p.words / 4, address(p.from)});
            want.insert(want.end(), memory + p.from, memory + p.from + p.words);
        }
        job.data.clear();
        job.packets.clear();
        job.pictures.clear();
        read_chain(job, r.below(2) ? 1 : 2, address(place[0]), tte);
        words += want.size();
        refs += want_refs.size();
        bool same = job.data.size() == want.size() && std::equal(want.begin(), want.end(), job.data.data()) && job.packets.size() == want_refs.size() && job.pictures.empty();
        for (size_t k = 0; same && k < want_refs.size(); k++) {
            const Packet &p = job.packets[k];
            same = p.at == want_refs[k].at && p.qwords == want_refs[k].qwords && p.from == want_refs[k].from && p.picture < 0;
        }
        wrong += !same;
        if (c % 50 == 49)
            job = Job();                        // from nothing, too
    }
    printf("%s  chains: %d of %d read otherwise (%zu tags, %zu words, %zu pieces by reference)\n", wrong ? "WRONG" : "ok   ", wrong, chains, tags, words, refs);
    g_wrong += wrong != 0;
}

// A PSMCT32 picture that comes whole against the same a quadword at a time.
static void rectangles(uint32_t seed, int times)
{
    Random r(seed);
    std::vector<uint64_t> pixels(512 * 512 / 2), none(1 << 19), memory[2];
    for (uint64_t &v : pixels)
        v = r.bits() | (uint64_t)r.bits() << 32;
    for (uint64_t &v : none)
        v = r.bits();
    const auto transfer = [](uint64_t buffer, uint64_t at, uint64_t size) {
        gs_write(0x50, buffer);
        gs_write(0x51, at);
        gs_write(0x52, size);
        gs_write(0x53, 0);
    };
    gfx_reset();
    int wrong = 0;
    for (int n = 0; n < times; n++) {
        const uint32_t step = r.below(4) ? 8 : 2, bp = r.below(3) ? 32 * r.below(400) : r.below(16384), bw = 1 + r.below(10);
        const uint32_t w = r.below(3) ? 16 : step * (1 + r.below(512 / step)), h = step * (1 + r.below(512 / step)), x = step * r.below(64), y = step * r.below(64);
        for (const bool whole : {true, false}) {
            transfer(16ull << 48, 0, 1024 | 1024ull << 32);
            gs_image(none.data(), 1 << 19);
            transfer((uint64_t)bp << 32 | (uint64_t)bw << 48, (uint64_t)x << 32 | (uint64_t)y << 48, w | (uint64_t)h << 32);
            for (uint32_t k = 0; k < w * h / 2; k += whole ? w * h / 2 : 2)
                gs_image(pixels.data() + k, whole ? w * h / 2 : std::min(2u, w * h / 2 - k));
            memory[whole].resize(1 << 19);
            transfer(0, 0, 0);
            gs_write(0x50, 16ull << 16);
            gs_write(0x52, 1024 | 1024ull << 32);
            gs_write(0x53, 1);
            gs_read_image(memory[whole].data(), 4 << 20);
        }
        wrong += memory[0] != memory[1];
    }
    printf("%s  rectangles: %d of %d other\n", wrong ? "WRONG" : "ok   ", wrong, times);
    g_wrong += wrong != 0;
}

// A word that is given, one that comes too late and one that is never given: none may keep the wait from ending.
static void words()
{
    g_look_again = 10;
    std::mutex lock;
    for (const int when : {0, 1, 2}) {
        Word word;
        bool there = false;
        g_not_told.chance = g_not_told.lost = 0;
        std::thread other([&] {
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(3));
                std::lock_guard<std::mutex> hold(lock);
                there = true;
                if (when == 0)
                    word.notify_all();
                else if (when == 1)
                    word.since = spent_now();       // it believes that it has
            }
            if (when == 2) {
                word.since = spent_now() - 1000000;
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        });
        {
            std::unique_lock<std::mutex> hold(lock);
            wait_until(word, hold, [&] { return there; });
        }
        other.join();
        const unsigned chance = g_not_told.chance, lost = g_not_told.lost;
        const bool good = when == 0 ? !lost : chance + lost == 1;
        printf("%s  a wait, its word %s: %u by chance, %u lost\n", good ? "ok   " : "WRONG", when == 0 ? "given" : when == 1 ? "lost" : "never given", chance, lost);
        g_wrong += !good;
    }
    g_look_again = 0;
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    const int frames = argc > 1 ? atoi(argv[1]) : 120;
    const uint32_t seed = argc > 2 ? (uint32_t)atoi(argv[2]) : 1;
    // Where gfx_swap reads the display's mode.
    if (mmap((void *)(uintptr_t)PS2_GS_REGISTERS, PS2_GS_REGISTERS_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED)
        return 2;
    words();
    sums();
    walks(seed, 1000);
    rectangles(seed, 100);
    for (const bool smooth : {false, true})
        for (uint32_t s = seed; s < seed + 4; s++) {
            const Seen a = play(false, frames, s * 100, smooth), b = play(true, frames, s * 100, smooth);
            size_t at = 0;
            while (at < std::min(a.drawn.size(), b.drawn.size()) && a.drawn[at] == b.drawn[at])
                at++;
            const bool good = a.drawn == b.drawn && a.memory == b.memory && a.pictures == b.pictures;
            printf("%s  %s, seed %u: %zu triangles, %zu words read back; textures made: %u, and %u by reference", good ? "ok   " : "WRONG", smooth ? "drawn twice" : "drawn once", s,
                   a.drawn.size(), a.memory.size(), a.textures, b.textures);
            if (!good)
                printf("; first difference at triangle %zu of %zu, memory %s, pictures %s", at, b.drawn.size(), a.memory == b.memory ? "same" : "OTHER", a.pictures == b.pictures ? "same" : "OTHER");
            printf("\n");
            g_wrong += !good;
        }
    printf(g_wrong ? "sent: %d wrong\n" : "sent: OK\n", g_wrong);
    _exit(g_wrong != 0);                // smooth.cpp's threads wait on what exit() destroys
}
