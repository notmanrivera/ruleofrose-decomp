// The way to the GS: a DMA chain feeds VIF1, which unpacks data to VU1's
// memory and runs its programs; the GIF reads the packets they build (path
// 1), those inside the VIF stream (path 2) and those sent directly (path 3).
// The call that starts a transfer copies its data; VIF1 and VU1 then work in
// a thread, and the GIF and the GS in another, each in the order of the calls.
// The game sees every transfer as finished.
#include "gs.h"
#include "gsgl.h"
#include "enhance.h"
#include "runtime.h"

#include "simd.h"
#include "smooth.h"
#include "spent.h"
#include "stage.h"
#include "vu.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <chrono>
#include <thread>
#include <memory>
#include <mutex>
#include <vector>

namespace ror {

// ------------------------------------------------------------ GIF

static struct GifPath {
    uint64_t regs;
    uint32_t left;          // loops of this tag still to come
    int flg, nreg, reg;
    bool eop;
} g_path[4];
static uint64_t g_gif_tags[4];

static uint64_t word(const uint8_t *p)
{
    uint64_t v;
    memcpy(&v, p, 8);
    return v;
}

static void packed(int reg, uint64_t lo, uint64_t hi)
{
    switch (reg) {
    case 0x1: {
        const float q = gs_q();
        uint32_t bits;
        memcpy(&bits, &q, 4);
        gs_write(0x01, (lo & 0xFF) | (lo >> 32 & 0xFF) << 8 | (hi & 0xFF) << 16 | (hi >> 32 & 0xFF) << 24 |
                           (uint64_t)bits << 32);
        break;
    }
    case 0x2: {
        const uint32_t bits = (uint32_t)hi;
        float q;
        memcpy(&q, &bits, 4);
        gs_set_q(q);
        gs_write(0x02, lo);
        break;
    }
    case 0x3: gs_write(0x03, (lo & 0x3FFF) | (lo >> 32 & 0x3FFF) << 16); break;
    case 0x4: case 0xC:
        gs_write(hi >> 47 & 1 ? 0x0C : reg,
                 (lo & 0xFFFF) | (lo >> 32 & 0xFFFF) << 16 | (hi >> 4 & 0xFFFFFF) << 32 | (hi >> 36 & 0xFF) << 56);
        break;
    case 0x5: case 0xD:
        gs_write(hi >> 47 & 1 ? 0x0D : reg, (lo & 0xFFFF) | (lo >> 32 & 0xFFFF) << 16 | (hi & 0xFFFFFFFF) << 32);
        break;
    case 0xA: gs_write(0x0A, (hi >> 36 & 0xFF) << 56); break;
    case 0xE: gs_write((int)(hi & 0x7F), lo); break;
    case 0xF: break;
    default: gs_write(reg, lo); break;      // PRIM, TEX0_x, CLAMP_x
    }
}

// ST, RGBAQ and XYZ2 or XYZF2 for each corner, and FOG or nothing before them: what gs_corners takes.
static bool of_corners(uint32_t regs, uint32_t each)
{
    const uint32_t first = each == 4 ? regs & 15 : 15, rest = each == 4 ? regs >> 4 : regs;
    return (rest == 0x412 || rest == 0x512) && (first == 0xA || first == 0xF);
}

static void gif(int path, const uint8_t *base, uint32_t qwords, const PictureRef *picture = nullptr)
{
    GifPath &g = g_path[path];
    uint32_t n = 0;
    while (n < qwords) {
        const uint8_t *p = base + 16 * n;
        const uint64_t lo = word(p), hi = word(p + 8);
        if (!g.left) {
            n++;
            g_gif_tags[path]++;
            g.left = lo & 0x7FFF;
            g.eop = lo >> 15 & 1;
            g.flg = (int)(lo >> 58 & 3);
            g.nreg = (int)(lo >> 60);
            if (!g.nreg)
                g.nreg = 16;
            g.regs = hi;
            g.reg = 0;
            gs_set_q(1.0f);
            if (g.left && g.flg == 0 && (lo >> 46 & 1))
                gs_write(0x00, lo >> 47 & 0x7FF);
        } else if (g.flg == 0) {
            if (!g.reg && g.left >= 3 && (g.nreg == 3 || g.nreg == 4)) {
                const uint32_t each = (uint32_t)g.nreg, regs = (uint32_t)g.regs & ((1u << 4 * each) - 1), loops = std::min(g.left, (qwords - n) / each);
                if (of_corners(regs, each) && gs_corners((const uint32_t *)p, loops, each, (regs & 15) == 0xA, regs >> (4 * each - 4) == 4)) {
                    n += loops * each;
                    g.left -= loops;
                    continue;
                }
            }
            packed((int)(g.regs >> 4 * g.reg & 15), lo, hi);
            n++;
            if (++g.reg == g.nreg) {
                g.reg = 0;
                g.left--;
            }
        } else if (g.flg == 1) {
            const uint64_t half[2] = {lo, hi};
            for (int k = 0; k < 2 && g.left; k++) {
                const int reg = (int)(g.regs >> 4 * g.reg & 15);
                if (reg < 0xE)
                    gs_write(reg, half[k]);
                if (++g.reg == g.nreg) {
                    g.reg = 0;
                    g.left--;
                }
            }
            n++;
        } else {
            const uint32_t run = std::min(g.left, qwords - n);
            gs_image((const uint64_t *)p, run * 2, run == qwords ? picture : nullptr);
            n += run;
            g.left -= run;
        }
    }
}

// A packet of VU1's that is one strip and no more goes to the GS's thread as its tag and a SentCorner for each corner, half
// the room: that thread reads each line of it from far away, and VU1's writes it there.
static void gif_corners(int path, const uint32_t *data, uint32_t loops)
{
    uint32_t tag[4];
    memcpy(tag, data, 16);
    const SentCorner *const c = (const SentCorner *)(data + 4);
    const uint32_t each = tag[1] >> 28, regs = tag[2] & ((1u << 4 * each) - 1);
    if (tag[1] >> 14 & 1)
        gs_write(0x00, tag[1] >> 15 & 0x7FF);
    if (gs_corners(c, loops, (regs & 15) == 0xA, regs >> (4 * each - 4) == 4)) {
        g_gif_tags[path]++;
        return;
    }
    static Words whole;                 // as it was, but for the bits that nobody reads
    whole.resize(4 + 4 * (size_t)loops * each);
    memcpy(whole.data(), tag, 16);
    uint32_t *to = whole.data() + 4;
    for (uint32_t k = 0; k < loops; k++) {
        const SentCorner &s = c[k];
        if (each == 4) {
            to[0] = to[1] = to[2] = 0;
            to[3] = s.fog;
            to += 4;
        }
        memcpy(to, s.stq, 12);
        to[3] = 0;
        for (int b = 0; b < 4; b++)
            to[4 + b] = s.rgba >> 8 * b & 255;
        to[8] = s.x;
        to[9] = s.y;
        to[10] = s.z;
        to[11] = s.flags;
        to += 12;
    }
    gif(path, (const uint8_t *)whole.data(), 1 + loops * each);
}

static void settle_ahead(), restart_ahead();
static Stage g_vif_stage(SPENT_T_VU, SPENT_VU), g_pair_stage(SPENT_T_BETWEEN, SPENT_GS), g_gs_stage(SPENT_T_GS, SPENT_GS);

struct Vif {
    uint32_t cl, wl, base, offset, tops, itops, mode, mask;
    uint32_t row[4], col[4];
    uint32_t dbf, next_pc;
};
// VU1 with VIF1 before it, and what goes on from there. One is the VIF stage's; another goes ahead of it (Ahead).
struct Unit : Vu {
    Vif vif;
    Job batch;                      // packets for the GS stage
    uint32_t count[SENT_PARTS];     // what `sent` would count, of the one that is ahead
    uint64_t kicks;
};
static Unit g_vu1;
static Vif &g_vif = g_vu1.vif;
static Job &g_batch = g_vu1.batch;
static void sent(Unit &u, SentPart part, uint32_t n)
{
    if (u.track)
        u.count[part] += n;
    else
        sent(part, n);
}

static void run_packets(const std::vector<Packet> &packets, const Words &data, const std::vector<PictureRef> &pictures)
{
    for (const Packet &p : packets) {
        if (p.path == 1)
            g_path[1].left = 0;     // XGKICK starts a packet
        if (p.picture >= 0) {
            const PictureRef &from = pictures[(size_t)p.picture];
            gif(p.path, (const uint8_t *)from->data(), p.qwords, &from);
            continue;
        }
        if (p.corners)
            gif_corners(p.path, data.data() + p.at, p.corners);
        else
            gif(p.path, (const uint8_t *)(data.data() + p.at), p.qwords);
    }
}
static void send_batch()
{
    if (g_batch.packets.empty())
        return;
    g_batch.run = [](Job &j) { run_packets(j.packets, j.data, j.pictures); };
    g_gs_stage.post(std::move(g_batch));
    g_batch = g_gs_stage.take();
}
static bool g_keep_batch;           // for a moment: it is to be compared

// With `--improve smooth` a frame is kept until it is all there, then drawn
// twice in the same place: half way (its picture goes to g_between), and as
// it is. The game shows it only at the next swap, and the vsync before that
// can show the first. What is half way is worked out by a thread of its own,
// while the GS stage still draws the frame before.
struct Drawing {
    Frame now;
    Words mid;
    uint64_t shown[3];
    bool moved, paired;         // `mid` is worth drawing; it is known whether
};
typedef std::shared_ptr<Drawing> DrawingRef;
static struct {
    enum { MOST = 4 };          // one is the last frame, for the next to be compared with
    Lock lock;
    Word change{lock, WAIT_DRAWING};
    std::vector<Drawing *> spare;
    int made = 0;
    // Waits while all are in use: the GS is that far behind.
    DrawingRef take()
    {
        std::unique_lock<Lock> hold(lock);
        if (spare.empty() && made < MOST) {
            made++;
            spare.push_back(new Drawing);
        }
        wait_until(change, hold, [&] { return !spare.empty(); });
        Drawing *d = spare.back();
        spare.pop_back();
        d->moved = d->paired = d->now.shaped = false;
        return DrawingRef(d, [this](Drawing *back) {
            std::lock_guard<Lock> hold(lock);
            spare.push_back(back);
            change.notify_all();
        });
    }
} g_drawings;
static struct {                 // the pairing stage's
    DrawingRef was;
    bool drawn;                 // since the last swap
} g_pairs;
static struct {                 // the VIF stage's
    bool on, whole;             // since the last swap; the packets go to `now` alone
    uint64_t shown[3];          // where: DISPFB, DISPLAY, SMODE2
    Frame now;
    uint32_t from;
} g_smooth;
static struct {                 // the GS stage's
    bool valid;                 // since the last swap: a frame half way
    int last;
    GsPicture picture[2];       // the window may still show the other
} g_between;
static std::atomic<unsigned> g_swaps;

// With ROR_PACE in the environment: how long the frames take, by hundreds, and
// each part of the work.
enum { T_VIF, T_BETWEEN, T_HALF, T_PICTURE, T_WHOLE, T_SHOWN, TIMES };
static std::atomic<int64_t> g_times[TIMES];
struct Timed {
    int part;
    std::chrono::steady_clock::time_point from = std::chrono::steady_clock::now();
    explicit Timed(int p) : part(p) {}
    ~Timed() { g_times[part] += (std::chrono::steady_clock::now() - from).count(); }
};
static void pace()
{
    static const bool tell = getenv("ROR_PACE") != nullptr;
    if (!tell)
        return;
    using Clock = std::chrono::steady_clock;
    static Clock::time_point first = Clock::now(), last = first;
    static double worst;
    static int n;
    const Clock::time_point now = Clock::now();
    worst = std::max(worst, std::chrono::duration<double, std::milli>(now - last).count());
    last = now;
    if (++n % 100)
        return;
    log("pace: vsync %ld, %.1f ms a frame, %.0f the longest", (long)g_vsyncs, std::chrono::duration<double, std::milli>(now - first).count() / 100, worst);
    double t[TIMES];
    for (int k = 0; k < TIMES; k++)
        t[k] = (double)g_times[k].exchange(0) * 1e3 * Clock::period::num / Clock::period::den / 100;
    log("pace: VU1 %.1f; pairing %.1f, half way %.1f, its picture %.1f, as it is %.1f, pictures %.1f", t[T_VIF], t[T_BETWEEN], t[T_HALF],
        t[T_PICTURE], t[T_WHOLE], t[T_SHOWN]);
#ifndef __vita__
    log("pace: OpenGL, beside them, %.1f", (double)g_gl_time.exchange(0) * 1e3 * Clock::period::num / Clock::period::den / 100);
#endif
    first = now;
    worst = 0;
}

static void pair_frame(Job &j)
{
    const DrawingRef d = *(DrawingRef *)j.arg;
    delete (DrawingRef *)j.arg;
    if (g_pairs.was) {
        const Timed time(T_BETWEEN);
        d->moved = smooth_between(g_pairs.was->now, d->now, d->mid);
    }
    g_pairs.was = d;
    g_pairs.drawn = true;
    std::lock_guard<Lock> hold(g_drawings.lock);
    d->paired = true;
    g_drawings.change.notify_all();
}

static void run_frame(Job &j)
{
    pace();
    auto &b = g_between;
    const DrawingRef d = *(DrawingRef *)j.arg;
    delete (DrawingRef *)j.arg;
    const Frame &now = d->now;
    const uint64_t *shown = d->shown;
    gs_untry();                         // what came before the chain runs again with it
    {
        std::unique_lock<Lock> hold(g_drawings.lock);
        wait_until(g_drawings.change, hold, [&] { return d->paired; });
    }
    if (d->moved) {
        gs_try();
        {
            const Timed time(T_HALF);
            run_packets(now.packets, d->mid, now.pictures);
        }
        const Timed time(T_PICTURE);
        GsPicture &p = b.picture[b.last ^= 1];
        p.slot = g_opt.shots.empty() || getenv("ROR_PACE") ? 4 + b.last : -1;     // --screenshots shows it too
        p.dispfb = shown[0];
        p.display = shown[1];
        p.smode2 = shown[2];
        gs_picture(p);
        b.valid = true;
        gs_untry();
    }
    {
        const Timed time(T_WHOLE);
        run_packets(now.packets, now.data, now.pictures);
    }
}

static void send_frame()
{
    g_smooth.whole = false;
    Frame &now = g_smooth.now;
    if (now.packets.empty())
        return;
    const DrawingRef d = g_drawings.take();
    d->now.data.swap(now.data);
    d->now.packets.swap(now.packets);
    d->now.pictures.swap(now.pictures);
    now.data.clear();
    now.packets.clear();
    now.pictures.clear();
    memcpy(d->shown, g_smooth.shown, sizeof d->shown);
    Job pair = g_pair_stage.take();
    pair.arg = new DrawingRef(d);
    pair.run = pair_frame;
    g_pair_stage.post(std::move(pair));
    Job job = g_gs_stage.take();
    job.arg = new DrawingRef(d);
    job.run = run_frame;
    g_gs_stage.post(std::move(job));
}

static bool g_skip_programs;            // gfx_skip_drawing, for VU1's thread

void gfx_swap(uint64_t dispfb, uint64_t display)
{
    g_swaps++;
    // Not where the game draws for every vsync by itself, as the title does.
    static long last;
    static bool twice;
    twice = g_vsyncs - last >= 2;
    last = g_vsyncs;
    Job job = g_vif_stage.take();
    job.arg = twice ? &twice : nullptr;
    const uint64_t shown[3] = {dispfb, display, *(const volatile uint64_t *)hardware_at(PS2_GS_REGISTERS + 0x20)};
    job.data.assign(shown, 6);
    job.run = [](Job &j) {
        g_smooth.on = j.arg && g_enhance.smooth != 0.0f && g_card_draws && !g_skip_programs && !Stage::inline_jobs;
        memcpy(g_smooth.shown, j.data.data(), sizeof g_smooth.shown);
        g_smooth.now.data.clear();
        g_smooth.now.packets.clear();
        g_smooth.now.pictures.clear();
        // The last frame is let go at the second swap without one. After that its thread sleeps: with `smooth` off it would be
        // woken for each picture, for nothing, where a console has three processors and as many busy threads.
        static int swaps;
        if (g_smooth.on)
            swaps = 3;
        if (swaps > 0) {
            swaps--;
            Job pair = g_pair_stage.take();
            pair.run = [](Job &) {
                if (!g_pairs.drawn)
                    g_pairs.was.reset();
                g_pairs.drawn = false;
            };
            g_pair_stage.post(std::move(pair));
        }
        Job then = g_gs_stage.take();
        then.arg = g_smooth.on ? &g_smooth : nullptr;
        then.run = [](Job &j) {
            g_between.valid = false;
            gs_try(j.arg != nullptr);
        };
        g_gs_stage.post(std::move(then));
    };
    g_vif_stage.post(std::move(job));
}

unsigned gfx_swaps() { return g_swaps; }

void gfx_skip_drawing(bool skip)
{
    static bool now;
    if (skip == now)
        return;
    now = skip;
    Job job = g_vif_stage.take();
    job.arg = skip ? &now : nullptr;
    job.run = [](Job &j) {
        g_skip_programs = j.arg != nullptr;
        Job then = g_gs_stage.take();
        then.arg = j.arg;
        then.run = [](Job &k) { g_skip_drawing = k.arg != nullptr; };
        g_gs_stage.post(std::move(then));
    };
    g_vif_stage.post(std::move(job));
}

// A batch that is large enough goes on its way; without threads each packet does.
static void make_room(Unit &u)
{
    if (!u.track && !g_smooth.whole && !g_keep_batch && (g_batch.data.size() > 0x10000 || (Stage::inline_jobs && !g_batch.packets.empty())))
        send_batch();
}
// A packet into the batch, in two parts where VU1's memory starts over.
static void packet(Unit &u, int path, const void *data, uint32_t qwords, const void *rest = nullptr, uint32_t more = 0)
{
    make_room(u);
    Words &to = g_smooth.whole ? g_smooth.now.data : u.batch.data;
    (g_smooth.whole ? g_smooth.now.packets : u.batch.packets)
        .push_back(Packet{path, (uint32_t)to.size(), qwords + more, g_smooth.whole ? g_smooth.from : 0});
    to.append(data, 4 * (size_t)qwords);
    to.append(rest, 4 * (size_t)more);
}

// The same for a picture's: it stays where it is.
static void packet(Unit &u, int path, uint32_t qwords, const PictureRef &picture)
{
    std::vector<Packet> &packets = g_smooth.whole ? g_smooth.now.packets : u.batch.packets;
    std::vector<PictureRef> &pictures = g_smooth.whole ? g_smooth.now.pictures : u.batch.pictures;
    const uint32_t at = (uint32_t)(g_smooth.whole ? g_smooth.now.data : u.batch.data).size();
    packets.push_back(Packet{path, at, qwords, g_smooth.whole ? g_smooth.from : 0, (int32_t)pictures.size()});
    pictures.push_back(picture);
    if (picture->film && !g_smooth.whole)
        g_batch.more += 16 * qwords;
}

// Until the GS has drawn all that the game sent.
static void wait_all()
{
    g_vif_stage.wait();
    settle_ahead();
    g_pair_stage.wait();
    g_gs_stage.wait();
}

// What VU1's stage and the GS's are at.
void gfx_states(Stage::State (&of)[2])
{
    of[0] = g_vif_stage.state();
    of[1] = g_gs_stage.state();
}

void gfx_settle()
{
    wait_all();
    gs_settle();
}

void gfx_restart_threads()
{
    g_vif_stage.restart();
    g_pair_stage.restart();
    g_gs_stage.restart();
    restart_ahead();
    smooth_restart_threads();
    gs_restart_threads();
}

// What `job` has as its data, for the GIF.
static void gif_send(Job &&job)
{
    job.packets.clear();
    job.run = [](Job &j) {
        const uint32_t n = (uint32_t)(j.data.size() / 4);
        if (g_smooth.on) {          // the frame's too: the clearing of its buffer
            Frame &f = g_smooth.now;
            f.packets.push_back(Packet{3, (uint32_t)f.data.size(), n});
            f.data.append(j.data.data(), j.data.size());
        }
        send_batch();
        // As it is: a film's picture is a megabyte.
        Job then = g_gs_stage.take();
        then.data.swap(j.data);
        then.packets.push_back(Packet{3, 0, n});
        then.run = [](Job &k) { run_packets(k.packets, k.data, k.pictures); };
        g_gs_stage.post(std::move(then));
    };
    g_vif_stage.post(std::move(job));
}
void gif_send(const void *data, uint32_t qwords)
{
    Job job = g_vif_stage.take();
    job.data.assign(data, 4 * (size_t)qwords);
    gif_send(std::move(job));
}

void gfx_read_image(void *out, uint32_t size)
{
    // On the GS's thread, whose the graphics card is.
    wait_all();
    Job job = g_gs_stage.take();
    void *what[] = {out, &size};
    job.arg = what;
    job.run = [](Job &j) { gs_read_image(((void **)j.arg)[0], *(uint32_t *)((void **)j.arg)[1]); };
    g_gs_stage.post(std::move(job));
    g_gs_stage.wait();
}

void gfx_picture(GsPicture &out)
{
    gfx_picture_later(out);
    gfx_picture_wait(out);
}

static Lock g_picture_lock;
static Word g_picture_done{g_picture_lock, WAIT_PICTURE};

void gfx_picture_later(GsPicture &out, bool between)
{
    out.ready = false;
    out.between = between;
    Job job = g_vif_stage.take();
    job.arg = &out;
    job.run = [](Job &j) {
        Job then = g_gs_stage.take();
        then.arg = j.arg;
        then.run = [](Job &k) {
            const Timed time(T_SHOWN);
            GsPicture &p = *(GsPicture *)k.arg;
            const GsPicture &half = g_between.picture[g_between.last];
            if (p.between && g_between.valid && (p.slot >= 0 || !half.card)) {
                if (p.slot >= 0)
                    p.slot = half.slot;
                p.card = half.card;
                p.width = half.width;
                p.height = half.height;
                if (!p.card)
                    p.pixels = half.pixels;
            } else {
                gs_picture(p);
            }
            gl_then([](void *arg) {
                GsPicture &q = *(GsPicture *)arg;
                std::lock_guard<Lock> hold(g_picture_lock);
                if (q.card)
                    q.card = gl_shown(q.slot, q.card);
                q.ready = true;
                g_picture_done.notify_all();
            }, &p);
        };
        g_gs_stage.post(std::move(then));
    };
    g_vif_stage.post(std::move(job));
}

bool gfx_picture_ready(GsPicture &p)
{
    std::lock_guard<Lock> hold(g_picture_lock);
    return p.ready;
}

void gfx_picture_wait(GsPicture &p)
{
    std::unique_lock<Lock> hold(g_picture_lock);
    wait_until(g_picture_done, hold, [&] { return p.ready; });
}

// ------------------------------------------------------------ VIF1 and VU1

static const uint32_t kVuMem = 0x4000;
alignas(16) static uint8_t g_vu1_micro[kVuMem], g_vu1_mem[kVuMem];
static uint64_t g_programs;
static bool g_vu1_stopped;

// See gif_corners. False: it is not one strip, or somebody wants it as it is.
static bool send_corners(Unit &u, const uint8_t *p, uint32_t qwords)
{
    uint32_t tag[4];
    memcpy(tag, p, 16);
    uint32_t loops = tag[0] & 0x7FFF;
    const uint32_t each = tag[1] >> 28, regs = tag[2] & 0xFFFF;
    if (loops < 3 || !(tag[0] >> 15 & 1) || (tag[1] >> 26 & 3) || (each != 3 && each != 4) || qwords != 1 + loops * each
        || !of_corners(each == 4 ? regs : regs & 0xFFF, each) || g_smooth.whole || !g_card_draws.load(std::memory_order_relaxed))
        return false;
    const uint32_t *in = (const uint32_t *)p + 4;
    if ((tag[1] >> 14 & 15) == 9) {                 // its tag begins a strip: the first two corners draw nothing
        uint32_t k = 2;
        while (k < loops && in[4 * (each * k + each - 1) + 3] & 0x8000)
            k++;
        if (k == loops) {                           // nor does any other: only what it leaves behind counts
            ror::sent(u, SENT_CORNERS_UNSEEN, loops);
            in += 4 * (size_t)each * (loops - 3);
            loops = 3;
            tag[0] = (tag[0] & ~0x7FFFu) | loops;
        }
    }
    make_room(u);
    Words &to = u.batch.data;
    const size_t at = to.size();
    Packet sent = {1, (uint32_t)at, (uint32_t)(1 + 2 * loops)};
    sent.corners = loops;
    u.batch.packets.push_back(sent);
    to.resize(at + 4 + 8 * (size_t)loops);
    memcpy(to.data() + at, tag, 16);
    uint32_t *out = to.data() + at + 4;
    for (uint32_t k = 0; k < loops; k++, in += 4 * each, out += 8) {
        const uint32_t *const st = in + 4 * (each - 3);
#ifdef __ARM_NEON
        const uint32x4_t s = vld1q_u32(st), c = vld1q_u32(st + 4), at = vld1q_u32(st + 8);
        const uint16x4_t rgba = vmovn_u32(c), place = vmovn_u32(at);
        const uint32x2_t bytes = vreinterpret_u32_u8(vmovn_u16(vcombine_u16(rgba, rgba)));
        vst1q_u32(out, vcombine_u32(vget_low_u32(s), vzip_u32(vget_high_u32(s), vget_high_u32(at)).val[0]));
        vst1q_u32(out + 4, vcombine_u32(vreinterpret_u32_u16(place), vset_lane_u32(in[3], bytes, 1)));
#else
        SentCorner v;
        memcpy(v.stq, st, 12);
        v.z = st[10];
        v.x = (uint16_t)st[8];
        v.y = (uint16_t)st[9];
        v.none = 0;
        v.flags = (uint16_t)st[11];
        v.rgba = (st[4] & 255) | (st[5] & 255) << 8 | (st[6] & 255) << 16 | st[7] << 24;
        v.fog = in[3];
        memcpy(out, &v, 32);
#endif
    }
    return true;
}

// The packet at a quadword of VU1's memory, up to its last tag's data.
static void kick(Vu &v, uint32_t quadword)
{
    Unit &u = static_cast<Unit &>(v);
    const uint32_t all = kVuMem / 16;
    u.kicks++;
    uint32_t n = 0;
    for (bool last = false; n < all && !last;) {
        const uint8_t *p = u.mem + (quadword + n) % all * 16;
        const uint64_t lo = word(p);
        const uint32_t loops = lo & 0x7FFF, regs = lo >> 60 ? (uint32_t)(lo >> 60) : 16, flg = lo >> 58 & 3;
        n += 1 + (flg == 0 ? loops * regs : flg == 1 ? (loops * regs + 1) / 2 : loops);
        last = lo >> 15 & 1;
    }
    n = std::min(n, all);
    const uint32_t from = quadword % all, part = std::min(n, all - from);
    if (part != n || !send_corners(u, u.mem + 16 * from, n))
        packet(u, 1, u.mem + 16 * from, part, u.mem, n - part);
    FloatMode::again();
}

// Where the next program finds its data, and where VIF1 puts what comes after.
static void turn_buffers(Unit &u)
{
    u.top = (uint16_t)u.vif.tops;
    u.itop = (uint16_t)u.vif.itops;
    u.vif.tops = u.vif.dbf ? u.vif.base : (u.vif.base + u.vif.offset) & 0x3FF;
    u.vif.dbf = !u.vif.dbf;
}
static void run_vu1(Unit &u, uint32_t pc)
{
    turn_buffers(u);
    if (g_skip_programs)
        return;
    sent(u, SENT_PROGRAMS, 1);
    bool ok;
    {
        FloatMode mode;
        ok = vu1_run(u, pc);
    }
    u.vif.next_pc = u.next_pc;
    if (u.track)
        return;
    g_programs++;
    if (!ok && !g_vu1_stopped) {
        g_vu1_stopped = true;
        log("VU1: program %03X stopped at %03X", pc, u.bad_pc);
    }
}

static uint32_t unpack_words(const Vif &vif, uint32_t vn, uint32_t vl, uint32_t num)
{
    uint32_t n = num;
    if (vif.wl > vif.cl)
        n = vif.cl * (num / vif.wl) + std::min(num % vif.wl, vif.cl);
    const uint32_t bits = vl == 3 && vn == 3 ? 16 : (32 >> vl) * (vn + 1);
    return (n * bits + 31) / 32;
}

// Four numbers from `p`: BYTES each, one for all, two and again the two, or four
// (of three, w is whatever comes next).
template <int BYTES, bool SIGNED, int COUNT> inline __m128i unpacked(const uint8_t *p)
{
    __m128i v;
    if (BYTES == 4) {
#ifdef __ARM_NEON
        if (COUNT == 1)
            return (__m128i)vld1q_dup_u32((const uint32_t *)p);
        if (COUNT == 2) {
            const uint32x2_t two = vld1_u32((const uint32_t *)p);
            return (__m128i)vcombine_u32(two, two);
        }
#endif
        v = _mm_loadu_si128((const __m128i *)p);
    } else if (BYTES == 2) {
        int64_t all;
        memcpy(&all, p, 8);
        v = _mm_set1_epi64x(all);
        v = _mm_unpacklo_epi16(v, SIGNED ? _mm_srai_epi16(v, 15) : _mm_setzero_si128());
    } else {
        int32_t all;
        memcpy(&all, p, 4);
        v = _mm_set1_epi32(all);
        const __m128i zero = _mm_setzero_si128();
        v = _mm_unpacklo_epi8(v, SIGNED ? _mm_cmpgt_epi8(zero, v) : zero);
        v = _mm_unpacklo_epi16(v, SIGNED ? _mm_srai_epi16(v, 15) : zero);
    }
    return COUNT == 1 ? _mm_shuffle_epi32(v, 0) : COUNT == 2 ? _mm_shuffle_epi32(v, 0x44) : v;
}

// `take`, `given`, `keep` for each cycle: whose bits go to memory; without a mask, all are the data's.
struct UnpackMask { __m128i take[4], given[4], keep[4]; };
template <int BYTES, bool SIGNED, int COUNT>
static void unpack_vectors(uint8_t *memory, const uint8_t *p, uint32_t num, uint32_t to, uint32_t cl, uint32_t wl, const UnpackMask *mask)
{
    enum { STEP = BYTES * COUNT };
    __m128i *const mem = (__m128i *)memory;
    if (!mask && (cl == wl || num <= wl) && (to & 0x3FF) + num <= 1024) {   // one after the other: most of them
        __m128i *out = mem + (to & 0x3FF);
        uint32_t n = num;
        for (; n >= 4; n -= 4, p += 4 * STEP, out += 4) {
#ifdef __arm__
            __builtin_prefetch(p + 192);        // the game's data comes from far away, a Cortex-A9 fetches nothing ahead by itself
            if (STEP > 8)
                __builtin_prefetch(p + 224);
#endif
            const __m128i v0 = unpacked<BYTES, SIGNED, COUNT>(p), v1 = unpacked<BYTES, SIGNED, COUNT>(p + STEP),
                          v2 = unpacked<BYTES, SIGNED, COUNT>(p + 2 * STEP), v3 = unpacked<BYTES, SIGNED, COUNT>(p + 3 * STEP);
            _mm_store_si128(out, v0);
            _mm_store_si128(out + 1, v1);
            _mm_store_si128(out + 2, v2);
            _mm_store_si128(out + 3, v3);
        }
        for (; n; n--, p += STEP)
            _mm_store_si128(out++, unpacked<BYTES, SIGNED, COUNT>(p));
        return;
    }
    for (uint32_t n = 0; n < num; to += cl) {
        const uint32_t row = std::min(num - n, wl);
        n += row;
        for (uint32_t c = 0; c < row; c++, p += STEP) {
            __m128i *const out = mem + ((to + c) & 0x3FF);
#ifdef __arm__
            __builtin_prefetch(p + 192);        // the game's data comes from far away, a Cortex-A9 fetches nothing ahead by itself
#endif
            __m128i v = unpacked<BYTES, SIGNED, COUNT>(p);
            if (mask) {
                const uint32_t m = c < 3 ? c : 3;
                v = _mm_or_si128(_mm_or_si128(_mm_and_si128(v, mask->take[m]), mask->given[m]),
                                 _mm_and_si128(_mm_load_si128(out), mask->keep[m]));
            }
            _mm_store_si128(out, v);
        }
    }
}
template <int BYTES, bool SIGNED> static constexpr decltype(&unpack_vectors<4, false, 4>) kUnpack[4] = {
    unpack_vectors<BYTES, SIGNED, 1>, unpack_vectors<BYTES, SIGNED, 2>, unpack_vectors<BYTES, SIGNED, 3>, unpack_vectors<BYTES, SIGNED, 4>};

// The common ones, a vector at a time: nothing added to them, none made up.
// False: not one of these.
static bool unpack_fast(Unit &u, uint32_t code, const uint8_t *p, const uint8_t *end)
{
    const uint32_t vn = code >> 26 & 3, vl = code >> 24 & 3, imm = code & 0xFFFF;
    const uint32_t num = code >> 16 & 0xFF ? code >> 16 & 0xFF : 256;
    const uint32_t wl = u.vif.wl ? u.vif.wl : 256, cl = u.vif.cl, bytes = 4 >> vl;
    const uint32_t to = (imm & 0x3FF) + (imm >> 15 ? u.vif.tops : 0);
    if (u.vif.mode || cl < wl || vl == 3 || end - p < (ptrdiff_t)(bytes * (vn + 1) * (num - 1) + (vl ? 8 : 16)))
        return false;
    UnpackMask mask;
    const bool masked = code >> 28 & 1;
    for (uint32_t c = 0; c < 4 && masked; c++) {
        alignas(16) uint32_t t[4], g[4], k[4];
        for (uint32_t i = 0; i < 4; i++) {
            const uint32_t m = u.vif.mask >> (8 * c + 2 * i) & 3;
            t[i] = m == 0 ? ~0u : 0;
            g[i] = m == 1 ? u.vif.row[i] : m == 2 ? u.vif.col[c] : 0;
            k[i] = m == 3 ? ~0u : 0;
        }
        mask.take[c] = _mm_load_si128((const __m128i *)t);
        mask.given[c] = _mm_load_si128((const __m128i *)g);
        mask.keep[c] = _mm_load_si128((const __m128i *)k);
    }
    const bool usn = imm >> 14 & 1;
    const auto *const all = vl == 0 ? kUnpack<4, false> : vl == 1 ? (usn ? kUnpack<2, false> : kUnpack<2, true>) : usn ? kUnpack<1, false> : kUnpack<1, true>;
    all[vn](u.mem, p, num, to, cl, wl, masked ? &mask : nullptr);
    return true;
}

static void unpack(Unit &u, uint32_t code, const uint8_t *p, const uint8_t *end)
{
    if (unpack_fast(u, code, p, end))
        return;
    const uint32_t vn = code >> 26 & 3, vl = code >> 24 & 3, imm = code & 0xFFFF;
    const uint32_t num = code >> 16 & 0xFF ? code >> 16 & 0xFF : 256;
    const bool masked = code >> 28 & 1, usn = imm >> 14 & 1;
    const uint32_t wl = u.vif.wl ? u.vif.wl : 256, cl = u.vif.cl;
    uint32_t to = (imm & 0x3FF) + (imm >> 15 ? u.vif.tops : 0);
    const uint32_t bytes = vl == 3 ? 2 : 4 >> vl;
    uint32_t cycle = 0;
    for (uint32_t n = 0; n < num; n++) {
        uint32_t v[4] = {0, 0, 0, 0};
        if (cycle < cl || cl >= wl) {
            if (vl == 3) {
                uint16_t c = 0;
                if (p + 2 <= end)
                    memcpy(&c, p, 2);
                v[0] = (c & 0x1F) << 3;
                v[1] = (c >> 5 & 0x1F) << 3;
                v[2] = (c >> 10 & 0x1F) << 3;
                v[3] = (c >> 15) << 7;
                p += 2;
            } else {
                for (uint32_t k = 0; k < 4; k++) {
                    // One component goes to all; two repeat; with three, w
                    // is whatever comes next.
                    const uint8_t *q = p + bytes * (vn == 0 ? 0 : vn == 1 ? k & 1 : k);
                    if (q + bytes > end)
                        break;
                    if (bytes == 4) {
                        memcpy(&v[k], q, 4);
                    } else if (bytes == 2) {
                        uint16_t h;
                        memcpy(&h, q, 2);
                        v[k] = usn ? h : (uint32_t)(int32_t)(int16_t)h;
                    } else {
                        v[k] = usn ? *q : (uint32_t)(int32_t)(int8_t)*q;
                    }
                }
                p += bytes * (vn + 1);
            }
        }
        uint32_t *out = (uint32_t *)(u.mem + (to & 0x3FF) * 16);
        for (uint32_t k = 0; k < 4; k++) {
            const uint32_t m = masked ? u.vif.mask >> (8 * std::min(cycle, 3u) + 2 * k) & 3 : 0;
            if (m == 1) {
                out[k] = u.vif.row[k];
            } else if (m == 2) {
                out[k] = u.vif.col[std::min(cycle, 3u)];
            } else if (m == 0) {
                if (u.vif.mode && vl != 3) {
                    v[k] += u.vif.row[k];
                    if (u.vif.mode == 2)
                        u.vif.row[k] = v[k];
                }
                out[k] = v[k];
            }
        }
        to++;
        if (++cycle == wl) {
            cycle = 0;
            if (cl > wl)
                to += cl - wl;
        }
    }
}

// A chain's words, with the packets that came by reference.
struct VifChain {
    const uint32_t *begin, *end;
    const Packet *refs;
    size_t many;
    const PictureRef *pictures;
};
enum { NEW_VERTICES = 476 };        // where the first quadword of a model's next vertices goes (vu1.cpp: POSITION)

static void mark_unpack(Unit &u, uint32_t code)
{
    const uint32_t imm = code & 0xFFFF, num = code >> 16 & 0xFF ? code >> 16 & 0xFF : 256, wl = u.vif.wl ? u.vif.wl : 256;
    const uint32_t keeps = u.vif.mask & u.vif.mask >> 1 & 0x55555555;
    uint32_t to = (imm & 0x3FF) + (imm >> 15 ? u.vif.tops : 0);
    for (uint32_t n = 0; n < num; n += wl, to += std::max(u.vif.cl, wl)) {
        const uint32_t row = std::min(num - n, wl);
        if (code >> 28 & 1 && keeps)
            u.track->reads(to, row);
        u.track->writes(to, row);
    }
}

// The codes that only set something. False: another one.
static bool set_vif(Vif &vif, uint32_t op, uint32_t imm, const uint32_t *&w, uint32_t left)
{
    switch (op) {
    case 0x01: vif.cl = imm & 0xFF; vif.wl = imm >> 8; break;
    case 0x02: vif.offset = imm & 0x3FF; vif.dbf = false; vif.tops = vif.base; break;
    case 0x03: vif.base = imm & 0x3FF; break;
    case 0x04: vif.itops = imm & 0x3FF; break;
    case 0x05: vif.mode = imm & 3; break;
    case 0x06: case 0x07: case 0x10: case 0x11: case 0x13: break;
    case 0x20: if (left) vif.mask = *w++; break;
    case 0x30: case 0x31:
        if (left >= 4)
            memcpy(op == 0x30 ? vif.row : vif.col, w, 16);
        w += std::min(4u, left);
        break;
    default: return false;
    }
    return true;
}

// From `w` on, up to the end or until `step` says so: it is asked where new vertices come, and may go on elsewhere; and after
// each program.
template <class Step> static void vif1(Unit &u, const VifChain &c, const uint32_t *&w, size_t &ref, Step &step)
{
    const uint32_t *const end = c.end;
    uint32_t next = ref < c.many ? c.refs[ref].at : ~0u;
    const auto reach = [&](uint32_t at) {           // the packets that begin up to there
        while (ref < c.many && c.refs[ref].at <= at)
            if (const uint32_t from = c.refs[ref++].from; !u.track)
                g_smooth.from = from;
        next = ref < c.many ? c.refs[ref].at : ~0u;
    };
    static bool reported;
    while (w < end) {
        const uint32_t code = *w++, op = code >> 24 & 0x7F, imm = code & 0xFFFF, num = code >> 16 & 0xFF;
        if (!op) {                                  // a NOP: a good part of the codes only fill up a quadword
            if (w == end)
                reach((uint32_t)(end - c.begin - 1));
            continue;
        }
        if ((uint32_t)(w - 1 - c.begin) >= next)
            reach((uint32_t)(w - 1 - c.begin));
        const uint32_t left = (uint32_t)(end - w);
        if (g_trace) {
            send_batch();
            fprintf(g_trace, "vif %02X num %02X imm %04X  cl%u wl%u mode%u mask%X tops %X  next %08X %08X %08X %08X\n", op, num, imm,
                    u.vif.cl, u.vif.wl, u.vif.mode, u.vif.mask, u.vif.tops, left > 0 ? w[0] : 0, left > 1 ? w[1] : 0,
                    left > 2 ? w[2] : 0, left > 3 ? w[3] : 0);
        }
        if ((op & 0x60) == 0x60) {
            if (imm == NEW_VERTICES) {
                const uint32_t *there = w - 1;
                if (step.vertices(there, ref)) {
                    w = there;
                    next = ref < c.many ? c.refs[ref].at : ~0u;
                    continue;
                }
            }
            if (u.track)
                mark_unpack(u, code);
            const uint32_t size = unpack_words(u.vif, code >> 26 & 3, code >> 24 & 3, num ? num : 256);
            sent(u, SENT_UNPACKED, num ? num : 256);
            unpack(u, code, (const uint8_t *)w, (const uint8_t *)end);
            if (g_trace)                            // what it wrote, as floats and words
                for (uint32_t i = 0, to = (imm & 0x3FF) + (imm >> 15 ? u.vif.tops : 0); i < std::min(num, 20u); i++, to++) {
                    uint32_t q[4];
                    float v[4];
                    memcpy(q, u.mem + (to & 0x3FF) * 16, 16);
                    memcpy(v, q, 16);
                    fprintf(g_trace, "  vu %03X  %08X %08X %08X %08X  %g %g %g %g\n", to & 0x3FF, q[0], q[1], q[2], q[3], v[0], v[1], v[2], v[3]);
                }
            w += std::min(size, left);
            continue;
        }
        if (set_vif(u.vif, op, imm, w, left))
            continue;
        switch (op) {
        case 0x14: case 0x15: case 0x17:
            run_vu1(u, op == 0x17 ? u.vif.next_pc : imm);
            if (step.ran(w, ref))
                return;
            break;
        case 0x4A: {
            if (u.track) {                          // not before its turn
                u.track->lost = true;
                return;
            }
            const uint32_t n = std::min(2 * (num ? num : 256), left);
            for (uint32_t k = 0; k < n; k++)
                memcpy(g_vu1_micro + ((imm & 0x7FF) * 8 + 4 * k) % kVuMem, w + k, 4);
            u.new_code();
            vu1_new_code();
            w += n;
            break;
        }
        case 0x50: case 0x51: {
            if (ref < c.many && c.refs[ref].picture >= 0 && c.refs[ref].at == (uint32_t)(w - c.begin)) {
                packet(u, 2, c.refs[ref].qwords, c.pictures[(size_t)c.refs[ref].picture]);
                break;
            }
            const uint32_t n = std::min(4 * (imm ? imm : 65536), left);
            packet(u, 2, w, n / 4);
            w += n;
            break;
        }
        default:
            if (u.track) {
                u.track->lost = true;
                return;
            }
            if (!reported) {
                reported = true;
                log("VIF1: unknown code %08X, %u words before the end", code, left);
            }
            return;
        }
    }
}

// ---- another processor goes ahead
static uint32_t g_ahead_first[1024];        // --ahead check: how often each place was the first that was not as thought

//
// VU1's programs are the longest work of a vsync on a PS Vita, and all of one thread, for each finds in VU1's memory what
// those before it left. What it finds is nearly always what came with the same model, though. So a thread of the lowest
// priority, for a processor that has nothing to do, looks where in the chain new vertices begin, some way ahead, and goes on
// from there with a memory of its own: as VU1's was when it was asked, with the values that the programs in between copy to
// their places (vu1_replay). It notes what its programs read that they had not written (VuTrack). When VU1's thread comes
// to that place, those have to be in the true memory as they were in the other; then all is taken over, the packets and the
// memory, and VU1's thread goes on where the other one ended. If not it does everything itself, as it would have.
class Ahead {
public:
    bool wanted() const { return g_opt.ahead && !Stage::inline_jobs && !g_smooth.whole && !g_trace && !g_skip_programs && vu1_known(g_vu1); }
    void begin(const VifChain &c) { m_chain = c; }
    // For vif1(): VU1's thread is where new vertices come. True: it goes on elsewhere.
    bool vertices(const uint32_t *&w, size_t &ref)
    {
        if (m_check_end)
            return false;
        int state = m_state.load(std::memory_order_acquire);
        if (state != IDLE && !m_dropped) {
            // To compare all that can be, it waits for what the other one says.
            while (g_opt.ahead == 2 && state != DONE && !m_cut.load(std::memory_order_acquire))
                state = m_state.load(std::memory_order_acquire);
            const uint32_t *const cut = m_cut.load(std::memory_order_acquire);
            if (cut && w == cut)
                return take(w, ref);
            if (cut && w > cut) {
                sent(SENT_AHEAD_LATE, 1);
                drop();
            } else if (!cut && state == DONE) {
                sent(SENT_AHEAD_UNKNOWN, 1);
                m_state = state = IDLE;
            }
        }
        if (m_dropped && state == DONE)
            forget();
        if (m_state == IDLE && m_chain.end - w > LEAST)
            give(w, ref);
        return false;
    }
    bool ran(const uint32_t *w, size_t)
    {
        if (m_check_end && w == m_check_end)
            compare();
        return false;
    }
    // The chain is done, and `job` with it: the other thread may still read it.
    void end(Job &job)
    {
        if (m_check_end)
            compare();
        if (m_state == IDLE)
            return;
        if (!m_dropped) {
            sent(SENT_AHEAD_LATE, 1);
            drop();
        }
        if (m_state.load(std::memory_order_acquire) == DONE)
            return forget();
        if (m_held.data.size() == 0) {
            m_held.data.swap(job.data);
            m_held.packets.swap(job.packets);
            m_held.pictures.swap(job.pictures);
        }
    }
    void settle()                       // it does nothing any more
    {
        if (m_state == IDLE)
            return;
        std::unique_lock<Lock> hold(m_lock);
        wait_until(m_done, hold, [&] { return m_state == DONE; });
        forget();
    }
    void restart()                      // after a fork, settled
    {
        new (&m_lock) Lock;
        new (&m_work) Word(m_lock, WAIT_AHEAD_WORK);
        new (&m_done) Word(m_lock, WAIT_AHEAD_DONE);
        m_started = false;
    }

private:
    enum { LEAD = 6000, LEAST = 4 * LEAD };     // words: so far ahead, and so many left at least
    enum { IDLE, GIVEN, DONE };
    Lock m_lock;
    Word m_work{m_lock, WAIT_AHEAD_WORK}, m_done{m_lock, WAIT_AHEAD_DONE};
    std::atomic<int> m_state{IDLE};
    std::atomic<const uint32_t *> m_cut{nullptr};       // where it begins, once it knows
    std::atomic<bool> m_enough{false};                  // VU1's thread is there, or past it
    bool m_started = false, m_dropped = false;
    VifChain m_chain{}, m_its{};                        // VU1's thread's, and the other one's, which may be the last one still
    Job m_held;
    const uint32_t *m_from = nullptr, *m_end = nullptr, *m_check_end = nullptr;
    size_t m_ref = 0;
    Vif m_cut_vif{};
    Unit m_unit{};
    VuTrack m_track{};
    alignas(16) uint8_t m_guess[kVuMem], m_mem[kVuMem], m_check[kVuMem];

    static bool own(uint32_t q) { return (q >= VuTrack::SCRATCH && q < VuTrack::SCRATCH_END) || (q >= VuTrack::KEPT && q < VuTrack::KEPT_END); }
    void drop()
    {
        m_dropped = true;
        m_enough = true;
    }
    void forget()
    {
        m_dropped = false;
        m_state = IDLE;
        m_held.data.clear();
        m_held.packets.clear();
        m_held.pictures.clear();
    }
    void give(const uint32_t *w, size_t ref)
    {
        m_its = m_chain;
        m_from = w;
        m_ref = ref;
        m_unit.vif = g_vu1.vif;
        memcpy(m_guess, g_vu1_mem, sizeof m_guess);
        m_cut = nullptr;
        m_enough = false;
        sent(SENT_AHEAD_GIVEN, 1);
        std::lock_guard<Lock> hold(m_lock);
        m_state = GIVEN;
        if (!m_started) {
            m_started = true;
            std::thread([this] { loop(); }).detach();
        }
        m_work.notify_one();
    }

    // ---- the other thread's
    void loop()
    {
        room_thread("ahead");
        spent_begin(SPENT_T_AHEAD, SPENT_IDLE);
        after_all_others();
        std::unique_lock<Lock> hold(m_lock);
        for (;;) {
            wait_until(m_work, hold, [&] { return m_state == GIVEN; });
            hold.unlock();
            {
                const Spend time(SPENT_VU);
                run();
            }
            hold.lock();
            m_state.store(DONE, std::memory_order_release);
            m_done.notify_all();
        }
    }
    struct Until {
        Ahead &a;
        bool vertices(const uint32_t *&, size_t &) { return false; }
        bool ran(const uint32_t *w, size_t)
        {
            return a.m_track.lost || a.m_enough.load(std::memory_order_relaxed) || (g_opt.ahead == 2 && w - a.m_cut.load(std::memory_order_relaxed) >= LEAD);
        }
    };
    void run()
    {
        Unit &u = m_unit;
        u.micro = g_vu1_micro;
        u.micro_mask = g_vu1.micro_mask;
        u.mem_mask = g_vu1.mem_mask;
        u.xgkick = kick;
        u.track = nullptr;
        u.mem = m_guess;
        m_track = VuTrack{};
        const uint32_t *w = m_from;
        if (!look_ahead(u, w))
            return;
        m_cut_vif = u.vif;
        memcpy(m_mem, m_guess, sizeof m_mem);
        for (uint32_t q = VuTrack::SCRATCH; q < VuTrack::KEPT_END; q++)
            for (int k = 0; k < 4 && own(q); k++)
                ((VuReg *)m_mem)[q].u[k] = VuTrack::NOTHING;
        memset(u.count, 0, sizeof u.count);
        u.batch.data.clear();
        u.batch.packets.clear();
        u.batch.pictures.clear();
        u.kicks = 0;
        u.mem = m_mem;
        u.track = &m_track;
        m_cut.store(w, std::memory_order_release);
        Until until{*this};
        vif1(u, m_its, w, m_ref, until);
        m_end = w;
    }
    // From `w` to the first new vertices that are LEAD further, and all of VIF1's state and what may matter of VU1's memory on
    // the way. False: a code that it does not know, or none come.
    bool look_ahead(Unit &u, const uint32_t *&w)
    {
        const VifChain &c = m_its;
        while (w < c.end) {
            const uint32_t code = *w++, op = code >> 24 & 0x7F, imm = code & 0xFFFF, num = code >> 16 & 0xFF, left = (uint32_t)(c.end - w);
            if (!op)
                continue;
            while (m_ref < c.many && c.refs[m_ref].at <= (uint32_t)(w - 1 - c.begin))
                m_ref++;
            if ((op & 0x60) == 0x60) {
                if (imm == NEW_VERTICES && w - 1 - m_from >= LEAD) {
                    w--;
                    return true;
                }
                // Not the vertices and what the strips are made of: the next ones bring their own.
                enum { MODEL = NEW_VERTICES, MODEL_END = VuTrack::SCRATCH, LIST = 40 };
                const bool passes = imm >> 15 ? (imm & 0x3FF) >= LIST : (imm & 0x3FF) >= MODEL && (imm & 0x3FF) < MODEL_END;
                if (!passes)
                    unpack(u, code, (const uint8_t *)w, (const uint8_t *)c.end);
                w += std::min(unpack_words(u.vif, code >> 26 & 3, code >> 24 & 3, num ? num : 256), left);
                continue;
            }
            if (set_vif(u.vif, op, imm, w, left))
                continue;
            if (op == 0x14 || op == 0x15) {
                turn_buffers(u);
                if (m_enough.load(std::memory_order_relaxed) || !vu1_replay(u, imm))
                    return false;
            } else if (op == 0x50 || op == 0x51) {
                if (!(m_ref < c.many && c.refs[m_ref].picture >= 0 && c.refs[m_ref].at == (uint32_t)(w - c.begin)))
                    w += std::min(4 * (imm ? imm : 65536), left);
            } else {
                return false;
            }
        }
        return false;
    }
    static void after_all_others()
    {
#ifdef __vita__
        SceKernelThreadInfo info = {};
        info.size = sizeof info;
        if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) >= 0)
            sceKernelChangeThreadPriority(sceKernelGetThreadId(), std::min(191, (int)info.currentPriority + 16));
#endif
    }

    // ---- VU1's thread again
    // Whether what the other one read that it had not written is so in the true memory.
    bool holds() const
    {
        const Vif &a = m_cut_vif, &b = g_vu1.vif;
        if (memcmp(&a, &b, offsetof(Vif, next_pc)))
            return false;
        const VuReg *const is = (const VuReg *)g_vu1_mem, *const was = (const VuReg *)m_guess;
        for (uint32_t w = 0; w < 32; w++)
            for (uint32_t bits = m_track.need[0][w] | m_track.need[1][w]; bits; bits &= bits - 1) {
                const uint32_t bit = (uint32_t)__builtin_ctz(bits), q = 32 * w + bit;
                if (own(q) || (m_track.need[0][w] >> bit & 1 && memcmp(is[q].u, was[q].u, 12)) || (m_track.need[1][w] >> bit & 1 && is[q].u[3] != was[q].u[3])) {
                    if (g_opt.ahead == 2)
                        g_ahead_first[q]++;
                    static uint32_t told[32];
                    if (!(told[w] >> bit & 1)) {
                        told[w] |= 1u << bit;
                        log("ahead: VU1's memory at %u was not as thought", q);
                    }
                    return false;
                }
            }
        return true;
    }
    void write(uint8_t *to) const
    {
        const VuReg *const from = (const VuReg *)m_mem;
        VuReg *const out = (VuReg *)to;
        for (uint32_t w = 0; w < 32; w++) {
            const uint32_t xyz = m_track.wrote[0][w], last = m_track.wrote[1][w];
            for (uint32_t bits = xyz | last; bits; bits &= bits - 1) {
                const uint32_t bit = (uint32_t)__builtin_ctz(bits), q = 32 * w + bit;
                if (own(q))
                    continue;
                if (xyz & last & 1u << bit)
                    out[q] = from[q];
                else if (xyz >> bit & 1)
                    memcpy(out[q].u, from[q].u, 12);
                else
                    out[q].u[3] = from[q].u[3];
            }
        }
        for (uint32_t q = VuTrack::SCRATCH; q < VuTrack::KEPT_END; q == VuTrack::SCRATCH_END - 1 ? q = VuTrack::KEPT : q++)
            for (int k = 0; k < 4; k++)
                if (from[q].u[k] != VuTrack::NOTHING)
                    out[q].u[k] = from[q].u[k];
    }
    bool take(const uint32_t *&w, size_t &ref)
    {
        m_enough = g_opt.ahead != 2;
        if (m_state.load(std::memory_order_acquire) != DONE) {
            const Spend time(SPENT_WAIT);
            const uint32_t since = spent_now();
            while (m_state.load(std::memory_order_acquire) != DONE && spent_now() - since < 30) {}      // it ends with the program that it is at
            std::unique_lock<Lock> hold(m_lock);
            wait_until(m_done, hold, [&] { return m_state == DONE; });
        }
        if (m_track.lost || !holds()) {
            sent(m_track.lost ? SENT_AHEAD_UNKNOWN : SENT_AHEAD_CHANGED, 1);
            forget();
            return false;
        }
        sent(SENT_AHEAD_TAKEN, 1);
        sent(SENT_AHEAD, m_unit.count[SENT_PROGRAMS]);
        send_batch();
        if (g_opt.ahead == 2) {             // do it all the same, and compare
            memcpy(m_check, g_vu1_mem, sizeof m_check);
            write(m_check);
            m_check_end = m_end;
            g_keep_batch = true;
            return false;
        }
        write(g_vu1_mem);
        g_vu1.vif = m_unit.vif;
        g_vu1.next_pc = m_unit.next_pc;
        g_vu1.kicks += m_unit.kicks;
        g_programs += m_unit.count[SENT_PROGRAMS];
        const struct { SentPart part; uint32_t many; } counts[] = {{SENT_PLACED, m_track.placed}, {SENT_LIT, m_track.lit}, {SENT_CORNERS, m_track.corners}, {SENT_CORNERS_SLOW, m_track.slow},
            {SENT_CORNERS_NEAR, m_track.near_edge}, {SENT_CUT, m_track.cut}, {SENT_PROGRAMS, m_unit.count[SENT_PROGRAMS]},
            {SENT_UNPACKED, m_unit.count[SENT_UNPACKED]}, {SENT_CORNERS_UNSEEN, m_unit.count[SENT_CORNERS_UNSEEN]}};
        for (const auto &c : counts)
            sent(c.part, c.many);
        std::swap(g_batch, m_unit.batch);
        send_batch();
        w = m_end;
        ref = m_ref;
        forget();
        return true;
    }
    // --ahead check: VU1's thread did the same itself.
    void compare()
    {
        m_check_end = nullptr;
        g_keep_batch = false;
        const Job &a = g_batch, &b = m_unit.batch;
        const char *what = memcmp(m_check, g_vu1_mem, sizeof m_check) ? "VU1's memory" : memcmp(&g_vu1.vif, &m_unit.vif, sizeof(Vif)) ? "VIF1's state"
            : a.packets.size() != b.packets.size() ? "how many packets" : nullptr;
        for (size_t k = 0; k < a.packets.size() && !what; k++)
            if (!same(a, a.packets[k], b, b.packets[k]))
                what = "a packet";
        static uint32_t good, bad;
        what ? bad++ : good++;
        if (what && bad <= 20)
            log("ahead: not the same: %s", what);
        if ((good + bad) % 2000 == 0) {
            log("ahead: compared %u times, %u not the same", good + bad, bad);
            char line[200] = "";
            for (int k = 0, at = 0; k < 10; k++) {
                uint32_t *const most = std::max_element(g_ahead_first, g_ahead_first + 1024);
                if (!*most)
                    break;
                at += snprintf(line + at, sizeof line - (size_t)at, " %u:%u", (unsigned)(most - g_ahead_first), (unsigned)*most);
                *most = 0;
            }
            if (*line)
                log("ahead: not as thought, the first place each time:%s", line);
            memset(g_ahead_first, 0, sizeof g_ahead_first);
        }
        send_batch();
        forget();
    }
    static bool same(const Job &a, const Packet &p, const Job &b, const Packet &q)
    {
        if (p.path != q.path || p.qwords != q.qwords || p.corners != q.corners || (p.picture < 0) != (q.picture < 0))
            return false;
        if (p.picture >= 0)
            return a.pictures[(size_t)p.picture] == b.pictures[(size_t)q.picture];
        const uint32_t *x = a.data.data() + p.at, *y = b.data.data() + q.at;
        const uint32_t each = x[1] >> 28, regs = x[2] & 0xFFFF;
        // Nobody reads what lies beside a strip's fog, nor beside its texture place, and the program leaves there what was.
        const bool strip = p.path == 1 && !p.corners && each == 4 && of_corners(regs, 4) && (regs & 15) == 0xA && p.qwords >= 1 + 4 * (x[0] & 0x7FFF);
        for (uint32_t w = 0; w < (p.corners ? 4 + 8 * p.corners : 4 * p.qwords); w++) {
            const uint32_t in = (w - 4) % 16;
            if (x[w] != y[w] && !(strip && w >= 4 && w < 4 + 16 * (x[0] & 0x7FFF) && (in < 3 || in == 7)))
                return false;
        }
        return true;
    }
};
static Ahead &g_ahead = *new Ahead;     // never destroyed: its thread sleeps in it at the exit
static void settle_ahead() { g_ahead.settle(); }
static void restart_ahead() { g_ahead.restart(); }

struct Alone {
    bool vertices(const uint32_t *&, size_t &) { return false; }
    bool ran(const uint32_t *, size_t) { return false; }
};
static void vif1(Unit &u, const Words &data, const std::vector<Packet> &refs, const std::vector<PictureRef> &pictures)
{
    const VifChain c = {data.data(), data.data() + data.size(), refs.data(), refs.size(), pictures.data()};
    const uint32_t *w = c.begin;
    size_t ref = 0;
    Alone alone;
    vif1(u, c, w, ref, alone);
}
static void vif1(Job &j)
{
    if (!g_ahead.wanted())
        return vif1(g_vu1, j.data, j.packets, j.pictures);
    const VifChain c = {j.data.data(), j.data.data() + j.data.size(), j.packets.data(), j.packets.size(), j.pictures.data()};
    const uint32_t *w = c.begin;
    size_t ref = 0;
    g_ahead.begin(c);
    vif1(g_vu1, c, w, ref, g_ahead);
    g_ahead.end(j);
}

// ------------------------------------------------------------ DMA

// The scratchpad (bit 31, or 0x7000xxxx), the RAM at any of its views,
// or a PC address: packets can also be on the game's stack.
static const uint32_t *guest(uint32_t addr)
{
    addr &= ~15u;
    if (GUEST_MOVED) {
        // RAM can also lie above 0x80000000, and a stack at 0x7.......: only an
        // address inside the scratchpad is one of it. A pointer to ours is as any.
        if (addr - PS2_SCRATCHPAD < PS2_SCRATCHPAD_SIZE || addr - 0x80000000 < PS2_SCRATCHPAD_SIZE)
            return (const uint32_t *)hardware_at(PS2_SCRATCHPAD | (addr & 0x3FFF));
        return addr < 0x1000 ? nullptr : (const uint32_t *)(uintptr_t)guest_whole(addr);
    }
    if ((addr & 0x80000000) || addr >> 28 == 7)
        return (const uint32_t *)(uintptr_t)(0x70000000 | (addr & 0x3FFF));
    const uint32_t ram = addr & 0x0FFFFFFF, view = addr >> 28;
    if ((view == 0 || view == 2 || view == 3) && ram < PS2_RAM_END)
        return ram >= PS2_RAM ? (const uint32_t *)(uintptr_t)ram : nullptr;
    return (const uint32_t *)(uintptr_t)addr;
}

// Whether the next `qwords` of a chain on VIF1's channel are the pixels of a transfer
// and nothing else, as i3dWriteImageTransfer sends them: DIRECT with a tag for an image
// of that size, and DIRECT again, whose data they are. `n` words are there.
static bool sends_image(const uint32_t *end, size_t n, uint32_t qwords)
{
    enum { SMALL = 32 };                    // below that a copy is as quick
    if (qwords < SMALL || qwords > 0x7FFF || n < 8)
        return false;
    const uint32_t *w = end - 7;
    return w[0] == 0x50000001 && (w[1] & 0x7FFF) == qwords && (w[2] >> 26 & 3) == 2 && !w[5] && w[6] == (0x50000000 | qwords);
}

// The same of a column of a film's picture, as movieDraw sends it: the image's tag comes after two registers, in one DIRECT.
static bool sends_film(const uint32_t *end, size_t n, uint32_t qwords)
{
    if (n < 20 || end[-1] != (0x50000000 | qwords) || end[-2] || end[-19] != 0x50000004)
        return false;
    const uint32_t *const tag = end - 6;
    return tag[0] == (0x8000 | qwords) && tag[1] == 0x08000000;
}

static Pictures g_pictures;                 // of the game's thread

// The pieces of a chain, one after the other. They lie all over the memory, some hundreds of bytes each, and a Cortex-A9
// fetches nothing by itself: one at a time, nearly every line was waited for. So each is asked for when the walk comes
// to it, and copied a few pieces later.
class Pieces {
public:
    // `room`: words that it will probably be.
    Pieces(Words &data, size_t room) : m_data(data)
    {
        data.resize(std::max(room, data.capacity()));
    }
    size_t size() const { return m_size; }
    const uint32_t *end()                   // all that is there so far
    {
        settle();
        return m_data.data() + m_size;
    }
    void add(uint32_t a, uint32_t b)
    {
        uint32_t *const to = place(2);
        to[0] = a;
        to[1] = b;
    }
    void add(const uint32_t *from, uint32_t words)
    {
        if (m_in - m_out == MOST)
            copy_one();
        uint32_t *const to = place(words);
        for (uint32_t k = 0; k < std::min<uint32_t>(words, FAR); k += LINE)
            __builtin_prefetch(from + k);
        m_piece[m_in++ % MOST] = Piece{from, to, words};
    }
    // The next tag has been asked for: something to do until it is there.
    void meanwhile()
    {
        if (m_in - m_out > KEPT)
            copy_one();
    }
    void finish()
    {
        settle();
        m_data.resize(m_size);
    }

private:
    enum { MOST = 8, KEPT = 3, LINE = 8, FAR = 64 };        // words of a line of the cache; so far ahead
    struct Piece { const uint32_t *from; uint32_t *to; uint32_t words; };
    void settle()
    {
        while (m_in != m_out)
            copy_one();
    }
    void copy_one()
    {
        const Piece &p = m_piece[m_out++ % MOST];
#ifdef __ARM_NEON
        const uint32_t *from = p.from;
        uint32_t *to = p.to, left = p.words;                // whole quadwords
        for (; left >= LINE; left -= LINE, from += LINE, to += LINE) {
            if (left > FAR)
                __builtin_prefetch(from + FAR);
            __builtin_prefetch(to + FAR / 2, 1);            // the next pieces go there, too
            const uint32x4_t a = vld1q_u32(from), b = vld1q_u32(from + 4);
            vst1q_u32(to, a);
            vst1q_u32(to + 4, b);
        }
        if (left)
            vst1q_u32(to, vld1q_u32(from));
#else
        memcpy(p.to, p.from, 4 * (size_t)p.words);
#endif
    }
    uint32_t *place(uint32_t words)
    {
        if (m_size + words > m_data.size()) {
            settle();                       // it moves
            m_data.resize(std::max(m_size + words, m_data.size() * 2));
        }
        uint32_t *const to = m_data.data() + m_size;
        m_size += words;
        return to;
    }
    Words &m_data;
    size_t m_size = 0;
    Piece m_piece[MOST];
    unsigned m_in = 0, m_out = 0;
};

// With ROR_DMA_CHECK in the environment: what does the game write over, of a chain that it has sent, and when? The PS2
// reads a chain where it lies, so the game must leave it alone until it has waited for the channel. Read in place here
// too it would have to stay longer: until our thread has come to it.
static struct {
    struct Piece { uint32_t from, words; size_t at; int kind; };         // 0 tags, 1 data in the chain, 2 by reference, 3 pictures
    std::vector<Piece> piece;
    std::vector<uint32_t> was;
    bool waited;                            // the game has, since the chain was sent
    uint32_t chains, touched[2][4];         // quadwords: before it waited, before the next chain
    uint64_t all[4];
    void add(uint32_t from, const uint32_t *p, uint32_t words, int kind)
    {
        piece.push_back(Piece{from, words, was.size(), kind});
        was.insert(was.end(), p, p + words);
        all[kind] += words / 4;
    }
    void look(int when)
    {
        for (const Piece &p : piece) {
            const uint32_t *const now = guest(p.from);
            for (uint32_t k = 0; k + 4 <= p.words; k += 4)
                if (memcmp(now + k, was.data() + p.at + k, 16)) {
                    static int told;
                    if (told++ < 20)
                        log("DMA check: %08X written %s", p.from + 4 * k, when ? "after the wait, before the next chain" : "before any wait");
                    touched[when][p.kind]++;
                }
        }
    }
    void next()                             // the game sends another
    {
        look(1);
        piece.clear();
        was.clear();
        waited = false;
        if (++chains % 600)
            return;
        log("DMA check: %u chains; quadwords of tags, of data in the chain, by reference, of pictures: sent %llu, %llu, %llu, %llu; written again before any wait %u, %u, %u, %u; "
            "before the next chain %u, %u, %u, %u", chains, (unsigned long long)all[0], (unsigned long long)all[1], (unsigned long long)all[2], (unsigned long long)all[3],
            touched[0][0], touched[0][1], touched[0][2], touched[0][3], touched[1][0], touched[1][1], touched[1][2], touched[1][3]);
    }
} g_check;
static bool checking()
{
    static const bool on = getenv("ROR_DMA_CHECK") != nullptr;
    return on;
}
void dma_waited()
{
    if (g_check.waited || !checking())
        return;
    g_check.waited = true;
    g_check.look(0);
}

// A source chain on VIF1's channel (1) or the GIF's (2), from its first tag: all that it sends, into `job`.
static void read_chain(Job &job, int channel, uint32_t tag, bool tte)
{
    // As large as the last one from the start: or it grows by doubling, and copies itself each time.
    static size_t usual[3];
    Pieces pieces(job.data, usual[channel] + usual[channel] / 8 + 64);
    uint32_t stack[2], count = 0;
    const bool check = channel == 1 && checking();
    if (check)
        g_check.next();
    int depth = 0;
    for (int n = 0; n < 1000000; n++) {
        const uint32_t *t = guest(tag);
        if (!t) {
            log("DMA %d: tag at %08X is not in memory", channel, tag);
            break;
        }
        const uint32_t qwc = t[0] & 0xFFFF, id = t[0] >> 28 & 7, addr = t[1];
        // Data of ours that needs aligned(16) and does not ask for it: the
        // compiler may place it well on one system and not on another.
        static uint32_t told;
        if (addr & 15 && id != 1 && id < 6 && addr != told) {
            told = addr;
            log("DMA %d: %08X is not a multiple of 16 (tag %u at %08X)", channel, addr, n, tag);
        }
        uint32_t from = tag + 16, next = 0;
        bool last = false;
        switch (id) {
        case 0: from = addr; last = true; break;                        // refe
        case 1: next = from + 16 * qwc; break;                          // cnt
        case 2: next = addr; break;                                     // next
        case 3: case 4: from = addr; next = tag + 16; break;            // ref, refs
        case 5:                                                         // call
            next = addr;
            if (depth < 2)
                stack[depth++] = from + 16 * qwc;
            break;
        case 6:                                                         // ret
            if (depth)
                next = stack[--depth];
            else
                last = true;
            break;
        case 7: last = true; break;                                     // end
        }
        if (check)
            g_check.add(tag, t, 4, 0);
        if (tte)
            pieces.add(t[2], t[3]);
        if (qwc) {
            const uint32_t *p = guest(from);
            if (!p) {
                log("DMA %d: %u quadwords at %08X are not in memory (tag %u at %08X)", channel, qwc, from, n, tag);
                break;
            }
            // Its own tag has the end of what sends_image looks for: only then is it worth to have all before it.
            if (id == 3 && channel == 1 && tte && !t[2] && t[3] == (0x50000000 | qwc) && sends_image(pieces.end(), pieces.size(), qwc)) {
                const Spend time(SPENT_LOOK);
                if (check)
                    g_check.add(from, p, 4 * qwc, 3);
                bool made;
                job.packets.push_back(Packet{0, (uint32_t)pieces.size(), qwc, from, (int32_t)job.pictures.size()});
                job.pictures.push_back(g_pictures.of(p, qwc, 4 * Stage::limit, made));
                job.more += made ? 16 * qwc : 0;
                sent(SENT_PICTURES, 1);
                sent(SENT_TEXELS, qwc);
                sent(SENT_NEW, made);
                sent(SENT_NEW_TEXELS, made ? qwc : 0);
                if (last)
                    break;
                tag = next;
                continue;
            }
            // Only with a graphics card: the GS's memory gets a film's picture when somebody wants it there.
            if (id == 3 && channel == 1 && tte && !t[2] && t[3] == (0x50000000 | qwc) && g_card_draws.load(std::memory_order_relaxed)) {
                PictureRef column;
                if (sends_film(pieces.end(), pieces.size(), qwc)) {
                    const Spend time(SPENT_LOOK);
                    bool changed = false;
                    column = g_films_there.of(p, qwc, changed);
                    static bool said;
                    if (changed && !said) {
                        said = true;
                        log("movie: something else has written where a film's picture was: it is copied");
                    }
                }
                if (column) {
                    if (check)
                        g_check.add(from, p, 4 * qwc, 3);
                    job.packets.push_back(Packet{0, (uint32_t)pieces.size(), qwc, from, (int32_t)job.pictures.size()});
                    job.pictures.push_back(std::move(column));
                    job.more += 16 * qwc;           // as if it were copied: so many may wait
                    sent(SENT_PICTURES, 1);
                    sent(SENT_TEXELS, qwc);
                    tag = next;
                    continue;
                }
            }
            if (id == 3 || id == 4)
                job.packets.push_back(Packet{0, (uint32_t)pieces.size(), qwc, from});
            pieces.add(p, 4 * qwc);
            if (check)
                g_check.add(from, p, 4 * qwc, id == 0 || id == 3 || id == 4 ? 2 : 1);
            count++;
        }
        if (last)
            break;
        tag = next;
#ifdef __arm__
        __builtin_prefetch(guest(tag));
        pieces.meanwhile();
#endif
    }
    pieces.finish();
    usual[channel] = job.data.size();
    sent(SENT_COPIED, (uint32_t)job.data.size() / 4);
    sent(SENT_PIECES, count);
}

void dma_chain(int channel, uint32_t tag, bool tte)
{
    Job job = g_vif_stage.take();
    read_chain(job, channel, tag, tte);
    if (channel == 1) {
        job.run = [](Job &j) {
            g_smooth.whole = g_smooth.on;
            {
                const Timed time(T_VIF);
                vif1(j);
            }
            if (g_smooth.whole)
                send_frame();
            else
                send_batch();
        };
        g_vif_stage.post(std::move(job));
    } else {
        job.data.resize(job.data.size() / 4 * 4);
        gif_send(std::move(job));
    }
}

void gfx_reset()
{
    // The trace has the lines of the two in order.
    Stage::inline_jobs = !g_opt.gs_trace.empty();
    wait_all();
    gs_reset();
    memset(g_path, 0, sizeof g_path);
    memset(&g_vif, 0, sizeof g_vif);
    g_vif.cl = g_vif.wl = 1;
    g_vu1.micro = g_vu1_micro;
    g_vu1.mem = g_vu1_mem;
    g_vu1.micro_mask = kVuMem / 8 - 1;
    g_vu1.mem_mask = kVuMem / 16 - 1;
    g_vu1.xgkick = kick;
    g_vu1.reset();
}

void gfx_report()
{
    // After a crash or in a stage's own thread, they may never end.
    for (int k = 0; k < 1000 && !(g_vif_stage.idle() && g_gs_stage.idle()); k++)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    const bool idle = g_vif_stage.idle() && g_gs_stage.idle();
    log("GS: %llu pixels; VU1: %llu programs, %llu packets; GIF tags by path: %llu %llu %llu%s",
        idle ? (unsigned long long)gs_pixels_drawn() : 0ull, (unsigned long long)g_programs, (unsigned long long)g_vu1.kicks,
        (unsigned long long)g_gif_tags[1], (unsigned long long)g_gif_tags[2], (unsigned long long)g_gif_tags[3],
        idle ? "" : " (still at work)");
    if (getenv("ROR_PACE"))
        log("VIF1 and VU1: %.0f ms", (double)g_times[T_VIF] * 1e3 * std::chrono::steady_clock::period::num / std::chrono::steady_clock::period::den);
}

}  // namespace ror
