// See gsgl_queue.h. The GS's thread reads the packets and makes triangles; what the
// driver takes for them is most of the time on a PC, and here it is another thread's.
// The orders go over in lots, with the corners of all their draws in one piece. Who
// needs an answer waits until all before it is done.
#include "gsgl_queue.h"
#include "runtime.h"
#include "spent.h"
#include "stage.h"

#include <string.h>

#include <chrono>

namespace ror {

std::atomic<bool> g_gl_prepared{false};

namespace {

enum What { SCALE, TARGET, TEXTURE, FREE, LOAD, STORE, DRAW, GRAIN, CORNERS, READ, SHOW, THEN };
struct Order {
    What what;
    int n[7];                   // as the function takes them
    float f[4];
    size_t at;                  // in the lot's pixels, looks or corners
    void *to;
    void (*then)(void *);
};
struct Look { GlState state; size_t first, many; };
struct Lot {
    std::vector<Order> orders;
    std::vector<Look> looks;
    GlVertices corners;
    Raw<uint32_t> pixels;
};

enum { kCorners = 6000, kPixels = 1 << 20, kOrders = 4096, kPictures = 2 };
Stage &g_stage = *new Stage(SPENT_T_CARD, SPENT_CARD);     // never destroyed: its thread sleeps in it at the exit
Lot *g_lot;                             // being written
std::mutex g_lock;
std::condition_variable g_change;
std::vector<Lot *> g_spare;
unsigned g_shows, g_shows_done;         // asked for by the GS's thread; those done
std::vector<bool> g_names;              // of images: taken
bool g_started, g_works, g_shares;

void carry_out(Lot &l)
{
    if (!l.corners.empty())
        opengl::gl_vertices(l.corners);
    for (const Order &o : l.orders) {
        const int *const n = o.n;
        const float *const f = o.f;
        switch (o.what) {
        case SCALE: opengl::gl_scale(n[0]); break;
        case TARGET: opengl::gl_target(n[0], n[1], n[2], n[3] != 0); break;
        case TEXTURE: opengl::gl_texture(n[0], n[1], n[2], l.pixels.data() + o.at, n[3] != 0); break;
        case FREE: opengl::gl_free(n[0]); break;
        case LOAD: opengl::gl_load(n[0], n[1], n[2], l.pixels.data() + o.at, n[3], n[4]); break;
        case STORE: opengl::gl_store(n[0], n[1], n[2], o.to); break;
        case DRAW: opengl::gl_draw(l.looks[o.at].state, l.looks[o.at].first, l.looks[o.at].many); break;
        case GRAIN: opengl::gl_grain(n[0], n[1], n[2], n[3], n[4], f[0], f[1], (unsigned)n[5]); break;
        case CORNERS: opengl::gl_corners(n[0], n[1], n[2], f[0], f[1], f[2], f[3]); break;
        case READ: opengl::gl_read(n[0], n[1], n[2], n[3], n[4], (uint32_t *)o.to, n[5] != 0); break;
        case SHOW: {
            opengl::gl_show(n[0], n[1], n[2], n[3], n[4], n[5], n[6] != 0);
            std::lock_guard<std::mutex> hold(g_lock);
            g_shows_done++;
            g_change.notify_all();
            break;
        }
        case THEN: o.then(o.to); break;
        }
    }
}

void hand_over()
{
    if (!g_lot || g_lot->orders.empty())
        return;
    Job job = g_stage.take();
    job.arg = g_lot;
    job.more = g_lot->corners.size() * sizeof(GlVertex) + g_lot->pixels.size() * 4 + g_lot->orders.size() * sizeof(Order) + g_lot->looks.size() * sizeof(Look);
    job.run = [](Job &j) {
        const auto from = std::chrono::steady_clock::now();
        Lot *const l = (Lot *)j.arg;
        carry_out(*l);
        l->orders.clear();
        l->looks.clear();
        l->corners.clear();
        l->pixels.clear();
        if (l->pixels.capacity() > kPixels)
            decltype(l->pixels)().swap(l->pixels);
        g_gl_time += (std::chrono::steady_clock::now() - from).count();
        std::lock_guard<std::mutex> hold(g_lock);
        g_spare.push_back(l);
    };
    g_lot = nullptr;
    g_stage.post(std::move(job));
}

Lot &lot()
{
    if (!g_lot) {
        std::lock_guard<std::mutex> hold(g_lock);
        if (g_spare.empty()) {
            g_lot = new Lot;
        } else {
            g_lot = g_spare.back();
            g_spare.pop_back();
        }
    }
    return *g_lot;
}

Order &order(What what, std::initializer_list<int> n = {}, std::initializer_list<float> f = {})
{
    // Without a window nobody shows a picture, and orders with neither corners nor pixels would pile up for ever.
    if (g_lot && g_lot->orders.size() >= kOrders)
        hand_over();
    Order o = {};
    o.what = what;
    std::copy(n.begin(), n.end(), o.n);
    std::copy(f.begin(), f.end(), o.f);
    lot().orders.push_back(o);
    return g_lot->orders.back();
}

// So many words for `o`'s, to be written before the next order.
uint32_t *room(Order &o, size_t words)
{
    o.at = g_lot->pixels.size();
    g_lot->pixels.resize(o.at + words);
    return g_lot->pixels.data() + o.at;
}

int new_name()
{
    const size_t k = (size_t)(std::find(g_names.begin(), g_names.end(), false) - g_names.begin());
    if (k == g_names.size())
        g_names.push_back(true);
    g_names[k] = true;
    return (int)k;
}

}  // namespace

void gl_settle()
{
    hand_over();
    g_stage.wait();
}

void gl_then(void (*what)(void *), void *arg)
{
    if (!g_works) {
        what(arg);
        return;
    }
    Order &o = order(THEN);
    o.then = what;
    o.to = arg;
    hand_over();
}

bool gl_start()
{
    if (g_started)
        return g_works;
    if (!g_gl_prepared)
        return false;
    g_started = true;
    Job job = g_stage.take();           // the context is that thread's from here on
    job.run = [](Job &) { g_works = opengl::gl_start(g_shares); };
    g_stage.post(std::move(job));
    g_stage.wait();
    return g_works;
}

void gl_lost()
{
    g_stage.restart();
    g_started = true;
    g_works = false;
}

void gl_scale(int n)
{
    g_names.clear();
    order(SCALE, {n});
}

int gl_target(int w, int h, bool depth)
{
    const int name = new_name();
    order(TARGET, {name, w, h, depth});
    return name;
}

int gl_texture(int w, int h, const uint32_t *pixels, bool restored)
{
    const int name = new_name();
    Order &o = order(TEXTURE, {name, w, h, restored});
    memcpy(room(o, (size_t)w * h), pixels, (size_t)w * h * 4);
    if (restored)
        gl_settle();                    // gs.cpp looks at how long they take, and lets some wait for the next picture
    else if (g_lot->pixels.size() > kPixels)
        hand_over();
    return name;
}

int gl_texture(int w, int h, const uint8_t *indices, const uint32_t *palette)
{
    const int name = new_name();
    uint32_t *const to = room(order(TEXTURE, {name, w, h, false}), (size_t)w * h);
    for (size_t k = 0; k < (size_t)w * h; k++)
        to[k] = palette[indices[k]];
    if (g_lot->pixels.size() > kPixels)
        hand_over();
    return name;
}

void gl_free(int image)
{
    g_names[(size_t)image] = false;
    order(FREE, {image});
}

void gl_load(int target, int w, int h, const void *pixels, int x, int y)
{
    Order &o = order(LOAD, {target, w, h, x, y});
    memcpy(room(o, (size_t)w * h), pixels, (size_t)w * h * 4);
    if (g_lot->pixels.size() > kPixels)     // a film without a window: nothing else hands them over
        hand_over();
}

void gl_load_film(int target, int across, int h, const uint32_t *columns, unsigned, int x, int y)
{
    const int w = across * 16;
    Order &o = order(LOAD, {target, w, h, x, y});
    film_rows(room(o, (size_t)w * h), (size_t)w, columns, across, h);
    if (g_lot->pixels.size() > kPixels)
        hand_over();
}

void gl_store(int target, int w, int h, void *pixels)
{
    order(STORE, {target, w, h}).to = pixels;
    gl_settle();
}

void gl_draw(const GlState &s, const GlTriangles &v)
{
    if (v.empty() || !s.ztst || s.x0 > s.x1 || s.y0 > s.y1)
        return;
    Order &o = order(DRAW);             // it may begin a new lot
    Lot &l = *g_lot;
    o.at = l.looks.size();
    l.looks.push_back(Look{s, l.corners.size(), v.size()});
    const size_t old = l.corners.size();
    l.corners.resize(old + v.size());
    GlVertex *to = l.corners.data() + old;
    for (const uint16_t k : v.index)    // OpenGL gets them one after the other
        *to++ = v.corners[k];
    if (l.corners.size() >= kCorners)
        hand_over();
}

void gl_grain(int target, int x, int y, int w, int h, float across, float level, unsigned number)
{
    order(GRAIN, {target, x, y, w, h, (int)number}, {across, level});
}

void gl_corners(int target, int depth, int rows, float zero, float slope, float across, float strength)
{
    order(CORNERS, {target, depth, rows}, {zero, slope, across, strength});
}

void gl_read(int target, int x, int y, int w, int h, uint32_t *pixels, bool scene)
{
    order(READ, {target, x, y, w, h, scene}).to = pixels;
    gl_settle();
}

unsigned gl_show(int target, int x, int y, int w, int h, int slot, bool scene)
{
    if (!g_shares)
        return 0;
    order(SHOW, {target, x, y, w, h, slot, scene});
    hand_over();
    // Not further ahead than this: what the player presses would show later.
    const Spend time(SPENT_WAIT);
    std::unique_lock<std::mutex> hold(g_lock);
    g_shows++;
    g_change.wait(hold, [] { return g_shows - g_shows_done <= kPictures; });
    return 1;                           // gl_shown knows its real name, once it is there
}

}  // namespace ror
