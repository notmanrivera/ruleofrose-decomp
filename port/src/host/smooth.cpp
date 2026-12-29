// See smooth.h. The two pictures are lists of GIF packets. A packet of one is
// found in the other by the model data it comes from, its shape (tags and
// size) and the texture coordinates, which stay on a model as it moves; what
// is not found, or went too far, is drawn where the new picture has it.
#include "smooth.h"
#include "runtime.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <functional>
#include <unordered_map>

namespace ror {

enum { kFar = 128 * 16 };           // in the GS's sixteenths of a pixel, for half of the game's 1/30 s twice
enum { kOff = 4 * 16 };             // so much unlike what is around it is odd
enum { kAhead = 24 };               // packets of the same shape to look through

// `each(k)` for every k below n, by this thread and some helpers at once.
static Stage g_helpers[3];
static void share(uint32_t n, const std::function<void(uint32_t)> &each, uint32_t block = 32)
{
    struct Work {
        std::atomic<uint32_t> next{0};
        uint32_t n, block;
        const std::function<void(uint32_t)> *each;
        void run()
        {
            for (uint32_t at; (at = next.fetch_add(block)) < n;)
                for (uint32_t k = at; k < std::min(n, at + block); k++)
                    (*each)(k);
        }
    } work;
    work.n = n;
    work.block = block;
    work.each = &each;
    for (Stage &s : g_helpers) {
        Job job = s.take();
        job.arg = &work;
        job.run = [](Job &j) { ((Work *)j.arg)->run(); };
        s.post(std::move(job));
    }
    work.run();
    for (Stage &s : g_helpers)
        s.wait();
}
void smooth_restart_threads()
{
    for (Stage &s : g_helpers)
        s.restart();
}

static float as_float(uint32_t v)
{
    float f;
    memcpy(&f, &v, 4);
    return f;
}
static uint32_t as_word(float f)
{
    uint32_t v;
    memcpy(&v, &f, 4);
    return v;
}

// Calls `each(reg, word index)` for every register of the packed tags.
template <class Each> static void walk(const uint32_t *p, uint32_t qwords, Each each)
{
    for (uint32_t n = 0; n < qwords;) {
        const uint32_t *t = p + 4 * n++;
        const uint32_t loops = t[0] & 0x7FFF, flg = t[1] >> 26 & 3, regs = t[1] >> 28 ? t[1] >> 28 : 16;
        if (flg == 0) {
            const uint64_t list = t[2] | (uint64_t)t[3] << 32;
            for (uint32_t l = 0; l < loops; l++)
                for (uint32_t r = 0; r < regs && n < qwords; r++, n++)
                    each((int)(list >> 4 * r & 15), 4 * n);
        } else {
            n += flg == 1 ? (loops * regs + 1) / 2 : loops;
        }
    }
}

// A tag's data may go on in the next packets of its path, as the pixels of a
// texture do: those come without a tag, and are neither tags nor vertices. How
// many quadwords at the start of each packet are such, and where the rest is.
typedef Frame::Part Part;
static void parts(const Frame &f, std::vector<Part> &out)
{
    uint32_t left[4] = {};
    out.resize(f.packets.size());
    for (size_t k = 0; k < out.size(); k++) {
        const Packet &p = f.packets[k];
        uint32_t &more = left[p.path & 3];
        if (p.path == 1)
            more = 0;                   // XGKICK starts a packet
        uint32_t n = std::min(more, p.qwords);
        out[k] = Part{p.at + 4 * n, p.qwords - n};
        more -= n;
        if (p.picture >= 0) {           // all of it is one, and lies elsewhere
            out[k] = Part{p.at, 0};
            continue;
        }
        while (n < p.qwords) {
            const uint32_t *t = &f.data[p.at + 4 * n++];
            const uint32_t loops = t[0] & 0x7FFF, flg = t[1] >> 26 & 3, regs = t[1] >> 28 ? t[1] >> 28 : 16;
            const uint32_t all = flg == 0 ? loops * regs : flg == 1 ? (loops * regs + 1) / 2 : loops;
            const uint32_t here = std::min(all, p.qwords - n);
            n += here;
            more = all - here;
        }
    }
}

static uint64_t shape(const uint32_t *p, uint32_t qwords)
{
    uint64_t h = 14695981039346656037ull;
    auto add = [&](uint32_t v) { h = (h ^ v) * 1099511628211ull; };
    add(qwords);
    for (uint32_t n = 0; n < qwords;) {
        const uint32_t *t = p + 4 * n++;
        const uint32_t loops = t[0] & 0x7FFF, flg = t[1] >> 26 & 3, regs = t[1] >> 28 ? t[1] >> 28 : 16;
        for (int k = 0; k < 4; k++)
            add(t[k]);
        n += flg == 0 ? loops * regs : flg == 1 ? (loops * regs + 1) / 2 : loops;
    }
    return h;
}

static bool same_texture(const uint32_t *a, const uint32_t *b, uint32_t qwords)
{
    int seen = 0, same = 0;
    walk(a, qwords, [&](int reg, uint32_t at) {
        if (reg != 2)
            return;
        const float qa = as_float(a[at + 2]), qb = as_float(b[at + 2]);
        if (!(qa > 0) || !(qb > 0))
            return;
        seen++;
        same += fabsf(as_float(a[at]) / qa - as_float(b[at]) / qb) < 0.004f &&
                fabsf(as_float(a[at + 1]) / qa - as_float(b[at + 1]) / qb) < 0.004f;
    });
    return same * 10 >= seen * 9;
}

static int delta(uint32_t a, uint32_t b) { return (int)(b & 0xFFFF) - (int)(a & 0xFFFF); }

// Which vertices some triangle is drawn with: a strip's vertex is in the
// triangles that it and the next two end, and bit 15 of the last word says that
// one is not drawn. The others can be anywhere, as what is behind the camera.
static void drawn(const uint32_t *p, uint32_t qwords, std::vector<uint8_t> &out)
{
    out.clear();
    walk(p, qwords, [&](int reg, uint32_t at) {
        if (reg == 4 || reg == 5)
            out.push_back(p[at + 3] >> 15 & 1 ? 0 : 1);
    });
    for (size_t k = 0; k < out.size(); k++)
        out[k] = out[k] || (k + 1 < out.size() && out[k + 1]) || (k + 2 < out.size() && out[k + 2]);
}
static thread_local std::vector<uint8_t> g_in_a, g_in_b;    // of the packet's two versions

// Whether the packet went from `a` to `b` as one thing: not far, and its
// vertices much alike. What does not is another part of the same model. `sure`: it
// is the same one by its texture, and a triangle more or less that is drawn, as
// the game hides those that turn away, does not matter.
// Where a packet is and how far it went.
struct Way {
    int x, y, dx, dy;                           // of its middle
    bool any, same;                             // something is drawn; the same triangles in both
};
static bool near(const uint32_t *a, const uint32_t *b, uint32_t qwords, bool sure, Way &way)
{
    drawn(a, qwords, g_in_a);
    drawn(b, qwords, g_in_b);
    if (!sure && g_in_a != g_in_b)
        return false;                           // some of it went behind the camera
    size_t v = 0;
    int64_t sum[4] = {}, count = 0;
    int low[4] = {1 << 20, 1 << 20, 1 << 20, 1 << 20}, high[4] = {-(1 << 20), -(1 << 20), -(1 << 20), -(1 << 20)};
    walk(a, qwords, [&](int reg, uint32_t at) {
        if (reg != 4 && reg != 5)
            return;
        if (!g_in_b[v++])
            return;
        const int now[4] = {delta(a[at], b[at]), delta(a[at + 1], b[at + 1]), (int)(b[at] & 0xFFFF), (int)(b[at + 1] & 0xFFFF)};
        for (int k = 0; k < 4; k++) {
            low[k] = std::min(low[k], now[k]);
            high[k] = std::max(high[k], now[k]);
            sum[k] += now[k];
        }
        count++;
    });
    way = Way{0, 0, 0, 0, false, true};
    if (!count)
        return true;                            // nothing to move
    way = Way{(int)(sum[2] / count), (int)(sum[3] / count), (int)(sum[0] / count), (int)(sum[1] / count), true, g_in_a == g_in_b};
    const int size = std::max(high[2] - low[2], high[3] - low[3]);
    for (int k = 0; k < 2; k++)
        if (low[k] <= -kFar || high[k] >= kFar || high[k] - low[k] > 8 * 16 + size / 4)
            return false;
    return true;
}

// How the things of each part of the picture went: from the least to the most.
class Around {
public:
    void clear()
    {
        for (Cell &c : m_cells)
            c = Cell{1 << 20, -(1 << 20), 1 << 20, -(1 << 20)};
    }
    void add(const Way &w)
    {
        if (!w.any || w.x < 0x700 * 16 || w.x >= 0x900 * 16 || w.y < 0x720 * 16 || w.y >= 0x8E0 * 16)
            return;
        Cell &c = m_cells[(w.y / 16 - 0x720) / kSize * kWide + (w.x / 16 - 0x700) / kSize];
        c = Cell{std::min(c.x0, w.dx), std::max(c.x1, w.dx), std::min(c.y0, w.dy), std::max(c.y1, w.dy)};
    }
    bool agrees(const Way &w) const
    {
        if (!w.any)
            return true;
        const int x = std::min(std::max((w.x / 16 - 0x700) / kSize, 0), kWide - 1), y = std::min(std::max((w.y / 16 - 0x720) / kSize, 0), kHigh - 1);
        Cell c = {1 << 20, -(1 << 20), 1 << 20, -(1 << 20)};
        for (int j = std::max(y - 1, 0); j <= std::min(y + 1, kHigh - 1); j++)
            for (int i = std::max(x - 1, 0); i <= std::min(x + 1, kWide - 1); i++) {
                const Cell &o = m_cells[j * kWide + i];
                c = Cell{std::min(c.x0, o.x0), std::max(c.x1, o.x1), std::min(c.y0, o.y0), std::max(c.y1, o.y1)};
            }
        if (c.x1 < c.x0)
            return true;                        // nothing to compare with
        return w.dx >= c.x0 - kMore && w.dx <= c.x1 + kMore && w.dy >= c.y0 - kMore && w.dy <= c.y1 + kMore;
    }

private:
    enum { kSize = 32, kWide = 512 / kSize, kHigh = 448 / kSize, kMore = 2 * 16 };
    struct Cell { int x0, x1, y0, y1; };
    Cell m_cells[kWide * kHigh];
};

// Its middle, and whether all of it is drawn: then how far another is from it is
// known without a look at the vertices.
struct Middle {
    int x, y;
    bool whole;
    int size;                       // the longer side of what is drawn of it
    int at[6];                      // where three of its vertices are, kHidden when not drawn
    float st[6];                    // three points of its texture, to tell most of the others from it at once
};
enum { kHidden = 1 << 24 };
static bool can_look(const Middle &a, const Middle &b)
{
    for (int k = 0; k < 6; k += 2)              // what is hidden is not a number, and tells nothing
        if (!(fabsf(a.st[k] - b.st[k]) >= 0.004f || fabsf(a.st[k + 1] - b.st[k + 1]) >= 0.004f))
            return true;
    return false;
}
static Middle middle(const uint32_t *p, uint32_t qwords)
{
    static thread_local std::vector<uint8_t> in;
    drawn(p, qwords, in);
    size_t v = 0;
    int64_t x = 0, y = 0;
    bool whole = true;
    Middle m = {};
    size_t st = 0;
    int low[2] = {1 << 20, 1 << 20}, high[2] = {-(1 << 20), -(1 << 20)};
    std::fill(m.at, m.at + 6, (int)kHidden);
    walk(p, qwords, [&](int reg, uint32_t at) {
        if (reg == 2) {
            const float q = as_float(p[at + 2]);
            for (size_t k = 0; k < 3; k++)
                if (st == in.size() * k / 3) {
                    m.st[2 * k] = q > 0 ? as_float(p[at]) / q : NAN;
                    m.st[2 * k + 1] = q > 0 ? as_float(p[at + 1]) / q : NAN;
                }
            st++;
        }
        if (reg != 4 && reg != 5)
            return;
        const int px = (int)(p[at] & 0xFFFF), py = (int)(p[at + 1] & 0xFFFF);
        if (in[v]) {
            for (size_t k = 0; k < 3; k++)
                if (v == in.size() * k / 3) {
                    m.at[2 * k] = px;
                    m.at[2 * k + 1] = py;
                }
            low[0] = std::min(low[0], px);
            low[1] = std::min(low[1], py);
            high[0] = std::max(high[0], px);
            high[1] = std::max(high[1], py);
        }
        whole = whole && in[v];
        v++;
        x += px;
        y += py;
    });
    if (v) {
        m.x = (int)(x / (int64_t)v);
        m.y = (int)(y / (int64_t)v);
        m.whole = whole;
        m.size = std::max(std::max(high[0] - low[0], high[1] - low[1]), 0);
    }
    return m;
}
// How most of the things of each part of the picture went.
class Most {
public:
    void clear()
    {
        for (auto &c : m_cells)
            c.clear();
        for (Known &k : m_known)
            k.asked = false;
    }
    void add(const Way &w)
    {
        if (w.any)
            m_cells[cell(w)].push_back({w.dx, w.dy});
    }
    void ready()                // before more than one thread asks
    {
        for (int at = 0; at < kWide * kHigh; at++)
            known(at);
    }
    // How far from that it went; -1 when there is too little to tell.
    int off(const Way &w)
    {
        const Known &k = known(cell(w));
        if (!k.enough || !w.any)
            return -1;
        const int d = std::max(abs(w.dx - k.x), abs(w.dy - k.y)), most = std::max(abs(k.x), abs(k.y));
        return std::max(d - most / 2, 0);       // what is nearer goes faster
    }

private:
    enum { kSize = 32, kWide = 512 / kSize, kHigh = 448 / kSize };
    struct Known { bool asked, enough; int x, y; };
    const Known &known(int at)
    {
        Known &k = m_known[at];
        if (!k.asked) {
            k = Known{true, false, 0, 0};
            std::vector<int> x, y;
            for (int j = std::max(at / kWide - 1, 0); j <= std::min(at / kWide + 1, kHigh - 1); j++)
                for (int i = std::max(at % kWide - 1, 0); i <= std::min(at % kWide + 1, kWide - 1); i++)
                    for (const auto &d : m_cells[j * kWide + i]) {
                        x.push_back(d.first);
                        y.push_back(d.second);
                    }
            if (x.size() >= 8) {
                std::nth_element(x.begin(), x.begin() + x.size() / 2, x.end());
                std::nth_element(y.begin(), y.begin() + y.size() / 2, y.end());
                k = Known{true, true, x[x.size() / 2], y[y.size() / 2]};
            }
        }
        return k;
    }
    static int cell(const Way &w)
    {
        return std::min(std::max((w.y / 16 - 0x720) / kSize, 0), kHigh - 1) * kWide +
               std::min(std::max((w.x / 16 - 0x700) / kSize, 0), kWide - 1);
    }
    std::vector<std::pair<int, int>> m_cells[kWide * kHigh];
    Known m_known[kWide * kHigh];
};

static void half(const uint32_t *a, const uint32_t *b, uint32_t *to, uint32_t qwords, bool texture)
{
    drawn(b, qwords, g_in_b);                   // and in `a`: see near
    size_t v = 0;
    walk(b, qwords, [&](int reg, uint32_t at) {
        const uint32_t *p = a + at, *q = b + at;
        uint32_t *o = to + at;
        switch (reg) {
        case 1:
            for (int k = 0; k < 4; k++)
                o[k] = ((p[k] & 0xFF) + (q[k] & 0xFF) + 1) / 2;
            break;
        case 2:
            if (texture)
                for (int k = 0; k < 3; k++)
                    o[k] = as_word((as_float(p[k]) + as_float(q[k])) / 2);
            break;
        case 4: case 5:
            if (!g_in_b[v++])
                break;
            for (int k = 0; k < 2; k++)
                o[k] = (q[k] & 0xFFFF0000) | ((p[k] & 0xFFFF) + (q[k] & 0xFFFF)) / 2;
            if (reg == 4) {
                o[2] = (uint32_t)(((uint64_t)(p[2] & 0xFFFFFF0) + (q[2] & 0xFFFFFF0)) / 2) & 0xFFFFFF0;
                o[3] = (q[3] & ~0xFF0u) | ((((p[3] >> 4 & 0xFF) + (q[3] >> 4 & 0xFF)) / 2) << 4);
            } else {
                o[2] = (uint32_t)(((uint64_t)p[2] + q[2]) / 2);
            }
            break;
        }
    });
}

// What is left, vertex by vertex. A triangle that the edge of the picture cuts is
// another polygon in each picture, so its packet has no pair, but its own corners
// are still there: the same point of the texture, not far away. The points that the
// cut made, outside the picture, go as the others did.
struct Corner {
    float s, t;
    int x, y;
    uint32_t z;                                 // as whole numbers of its register
    uint32_t at, st;                            // where it is in the data, and its texture's point
    int reg;
    bool drawn;
    uint32_t from;                              // its packet's
};
template <class Each> static void corners(const uint32_t *p, uint32_t qwords, Each each)
{
    uint32_t st = 0;
    bool have = false;
    walk(p, qwords, [&](int reg, uint32_t at) {
        if (reg == 2) {
            st = at;
            have = true;
        } else if (reg == 4 || reg == 5) {
            const float q = have ? as_float(p[st + 2]) : 0;
            Corner c = {0, 0, (int)(p[at] & 0xFFFF), (int)(p[at + 1] & 0xFFFF), reg == 4 ? p[at + 2] >> 4 & 0xFFFFFF : p[at + 2],
                        at, st, reg, q > 0, 0};
            if (q > 0) {
                c.s = as_float(p[st]) / q;
                c.t = as_float(p[st + 1]) / q;
                c.drawn = fabsf(c.s) < 4096 && fabsf(c.t) < 4096;
            }
            each(c);
        }
    });
}
class Points {
public:
    void clear() { m_wanted.assign(1 << 16, 0); m_old.clear(); }
    void want(const Corner &c)
    {
        // Its cell and those that it is almost in.
        for (int k = 0; k < 4; k++)
            m_wanted[slot(cell(c.s + (k & 1 ? kSame : -kSame)), cell(c.t + (k & 2 ? kSame : -kSame)))] = 1;
    }
    bool wanted(const Corner &c) const { return m_wanted[slot(cell(c.s), cell(c.t))]; }
    void had(const Corner &c)
    {
        const uint32_t k = slot(cell(c.s), cell(c.t));
        if (m_wanted[k])
            m_old[k].push_back(c);
    }
    // The one it was, if there is no doubt.
    const Corner *was(const Corner &c) const
    {
        const Corner *best = nullptr;
        int first = kReach, second = 1 << 20;
        uint32_t seen[4];
        for (int k = 0; k < 4; k++) {
            seen[k] = slot(cell(c.s + (k & 1 ? kSame : -kSame)), cell(c.t + (k & 2 ? kSame : -kSame)));
            if (std::find(seen, seen + k, seen[k]) != seen + k)
                continue;
            const auto it = m_old.find(seen[k]);
            if (it == m_old.end())
                continue;
            for (const Corner &o : it->second) {
                if (fabsf(o.s - c.s) > kSame || fabsf(o.t - c.t) > kSame || o.reg != c.reg || o.from != c.from)
                    continue;
                // At another depth it is another leaf, however near it looks.
                if (std::max(o.z, c.z) - std::min(o.z, c.z) > c.z / 5 + 2)
                    continue;
                const int d = std::max(abs(o.x - c.x), abs(o.y - c.y));
                if (best && o.x == best->x && o.y == best->y && o.z == best->z)
                    continue;                   // the same place: another triangle's, or another pass
                if (d < first) {
                    second = best ? first : second;
                    first = d;
                    best = &o;
                } else {
                    second = std::min(second, d);
                }
            }
        }
        return best && first * 2 <= second ? best : nullptr;
    }

private:
    static constexpr float kSame = 0.0005f;
    enum { kReach = 64 * 16 };
    static int cell(float v) { return (int)floorf(v * 256); }
    static uint32_t slot(int s, int t) { return ((uint32_t)s * 0x9E3779B1u ^ (uint32_t)t * 0x85EBCA77u) >> 16; }
    std::vector<uint8_t> m_wanted;
    std::unordered_map<uint32_t, std::vector<Corner>> m_old;
};

// Where each place of the new picture went. The game draws many things in
// several passes, one exactly over the other, and the depths must go on being
// the same: the first packet decides, whatever the others were paired with.
class Places {
public:
    void clear(size_t vertices)
    {
        size_t size = 1024;
        while (size < vertices * 2)
            size *= 2;
        if (m_slots.size() != size || ++m_turn == 0) {
            m_slots.assign(size, Slot());
            m_turn = 1;
        }
    }
    // `to` becomes where the vertex at `now` was put before, if it was; else,
    // with `keep`, it is remembered.
    void weld(int reg, const uint32_t *now, uint32_t *to, bool keep)
    {
        const Slot key = place(reg, now);
        for (size_t k = (key.xy * 0x9E3779B1u ^ key.z * 0x85EBCA77u) >> 7;; k++) {
            Slot &s = m_slots[k & (m_slots.size() - 1)];
            if (s.turn != m_turn) {
                if (!keep)
                    return;
                const Slot moved = place(reg, to);
                s = key;
                s.turn = m_turn;
                s.to_xy = moved.xy;
                s.to_z = moved.z;
                return;
            }
            if (s.xy != key.xy || s.z != key.z)
                continue;
            to[0] = (to[0] & 0xFFFF0000) | (s.to_xy & 0xFFFF);
            to[1] = (to[1] & 0xFFFF0000) | s.to_xy >> 16;
            to[2] = reg == 4 ? s.to_z << 4 : s.to_z;
            return;
        }
    }

private:
    struct Slot {
        uint32_t xy = 0, z = 0, to_xy = 0, to_z = 0;
        uint32_t turn = 0;          // used, when it is m_turn
    };
    static Slot place(int reg, const uint32_t *v)
    {
        Slot s;
        s.xy = (v[0] & 0xFFFF) | v[1] << 16;
        s.z = reg == 4 ? v[2] >> 4 & 0xFFFFFF : v[2];
        return s;
    }
    std::vector<Slot> m_slots;
    uint32_t m_turn = 0;
};

static void shapes(Frame &f)
{
    if (f.shaped)
        return;
    f.shaped = true;
    f.any.resize(f.packets.size());
    f.own.resize(f.packets.size());
    parts(f, f.part);
    share((uint32_t)f.any.size(), [&](uint32_t k) {
        f.any[k] = shape(f.data.data() + f.part[k].at, f.part[k].qwords);
        f.own[k] = f.any[k] ^ (f.packets[k].from + 1) * 0x9E3779B97F4A7C15ull;
    });
}

bool smooth_between(Frame &was, Frame &now, Words &mid)
{
    struct List {                               // the packets of `was` of one shape
        std::vector<uint32_t> old;
        uint32_t next = 0, wanted = 0;
    };
    static std::unordered_map<uint64_t, List> known;
    const Frame &a = was, &b = now;
    static std::vector<int> pair;               // of each packet: one of `was`
    static std::vector<uint8_t> used, exact, ok;    // exact: by its texture
    const uint32_t n = (uint32_t)now.packets.size();
    shapes(was);
    shapes(now);
    pair.assign(n, -1);
    exact.assign(n, 0);
    ok.assign(n, 0);
    used.assign(was.packets.size(), 0);
    int found = 0, far = 0, all = 0;
    // With the address of the model first; then, of those left, without it:
    // what the game builds anew lies in one of two buffers by turns.
    for (int pass = 0; pass < 3; pass++) {
        const std::vector<uint64_t> &old = pass ? a.any : a.own, &key = pass ? b.any : b.own;
        known.clear();
        for (uint32_t k = 0; k < was.packets.size(); k++)
            if (!used[k])
                known[old[k]].old.push_back(k);
        if (pass == 2)
            for (uint32_t k = 0; k < n; k++)
                if (pair[k] < 0)
                    known[key[k]].wanted++;
        bool left = false;
        for (uint32_t k = 0; k < n; k++) {
            if (pair[k] >= 0)
                continue;
            left = true;
            const Part &p = b.part[k];
            const auto it = known.find(key[k]);
            if (it == known.end())
                continue;
            List &l = it->second;
            if (pass == 2) {                    // as many in both: in their order
                if (l.wanted == l.old.size())
                    pair[k] = (int)l.old[l.next++];
                continue;
            }
            for (uint32_t i = l.next; i < l.old.size() && i < l.next + kAhead; i++)
                if (same_texture(was.data.data() + a.part[l.old[i]].at, now.data.data() + p.at, p.qwords)) {
                    pair[k] = (int)l.old[i];
                    exact[k] = used[l.old[i]] = 1;
                    l.next = i + 1;
                    break;
                }
        }
        if (!left)
            break;
    }
    static std::vector<Way> way;
    way.resize(n);
    share(n, [&](uint32_t k) {
        const Part &p = b.part[k];
        const uint32_t *old = pair[k] >= 0 ? was.data.data() + a.part[pair[k]].at : nullptr;
        ok[k] = old && near(old, now.data.data() + p.at, p.qwords, exact[k], way[k]);
    });
    // Plants of one kind look the same: when one comes into view or leaves it, all
    // that follow can be paired with the one beside. Those that did not go as most
    // around them look again among their twins; one that has twins and none that
    // fits stays where it is, unless what is drawn with it and has none went so too.
    static Most most;
    most.clear();
    for (uint32_t k = 0; k < n; k++)
        if (ok[k] && exact[k] && way[k].same)
            most.add(way[k]);
    static std::vector<uint32_t> odd;
    odd.clear();
    known.clear();
    for (uint32_t k = 0; k < n; k++)
        if (exact[k] && (!ok[k] || most.off(way[k]) > kOff)) {
            odd.push_back(k);
            known[b.any[k]];
        }
    if (!odd.empty())
        for (uint32_t i = 0; i < was.packets.size(); i++) {
            const auto it = known.find(a.any[i]);
            if (it != known.end())
                it->second.old.push_back(i);
        }
    const auto looks = [&](uint32_t i, uint32_t k) {
        return same_texture(was.data.data() + a.part[i].at, now.data.data() + b.part[k].at, b.part[k].qwords);
    };
    static std::vector<uint8_t> twins;
    twins.assign(n, 0);
    static std::vector<Middle> where;           // of those of `was` that can be asked for
    static std::vector<uint32_t> asked;
    where.resize(was.packets.size());
    asked.clear();
    for (const auto &l : known)
        asked.insert(asked.end(), l.second.old.begin(), l.second.old.end());
    share((uint32_t)asked.size(), [&](uint32_t i) {
        const Part &p = a.part[asked[i]];
        where[asked[i]] = middle(was.data.data() + p.at, p.qwords);
    });
    most.ready();
    struct Fit { uint32_t old; int off; Way way; };
    static std::vector<std::vector<Fit>> fits;
    if (fits.size() < odd.size())
        fits.resize(odd.size());
    share((uint32_t)odd.size(), [&](uint32_t o) {
        const uint32_t k = odd[o];
        fits[o].clear();
        const std::vector<uint32_t> &old = known.find(b.any[k])->second.old;
        // The nearest in the list first: there the twins are.
        const size_t mine = (size_t)(std::lower_bound(old.begin(), old.end(), (uint32_t)pair[k]) - old.begin());
        const Part &p = b.part[k];
        const uint32_t *const to = now.data.data() + p.at;
        const Middle here = middle(to, p.qwords);
        for (size_t i = 1; i < old.size() && !twins[k]; i++) {
            const uint32_t other = old[(mine + i) % old.size()];
            twins[k] = can_look(where[other], here) && looks(other, k);
        }
        if (!twins[k])
            return;
        Way its;
        near(to, to, p.qwords, true, its);      // for its place alone
        for (uint32_t i : old) {
            const Middle &m = where[i];
            if (here.whole && m.whole) {
                const int d = most.off(Way{here.x, here.y, here.x - m.x, here.y - m.y, true, true});
                if (d < 0 || d > kOff + 2)
                    continue;
            }
            Way w;
            // No vertex goes further from how all go than near() lets them.
            const int most_off = kOff + 2 + 8 * 16 + here.size / 4;
            bool can = true;
            for (int c = 0; c < 6 && can; c += 2)
                if (here.at[c] != kHidden && m.at[c] != kHidden) {
                    const int d = most.off(Way{its.x, its.y, here.at[c] - m.at[c], here.at[c + 1] - m.at[c + 1], true, true});
                    can = d >= 0 && d <= most_off;
                }
            if (!can || !can_look(m, here) || !looks(i, k) || !near(was.data.data() + a.part[i].at, to, p.qwords, true, w))
                continue;
            const int d = most.off(w);
            if (d >= 0 && d <= kOff)
                fits[o].push_back(Fit{i, d, w});
        }
    }, 4);
    for (uint32_t k : odd)
        if (twins[k])
            used[pair[k]] = 0;
    for (uint32_t o = 0; o < odd.size(); o++) {
        const uint32_t k = odd[o];
        const Fit *best = nullptr;
        for (const Fit &f : fits[o])
            if (!used[f.old] && (!best || f.off < best->off))
                best = &f;
        if (best) {
            pair[k] = (int)best->old;
            used[best->old] = 1;
            way[k] = best->way;
            ok[k] = 1;
            twins[k] = 0;
        }
    }
    for (uint32_t k : odd) {
        if (!twins[k] || !ok[k])
            continue;
        bool with = false;
        for (uint32_t j = k < 4 ? 0 : k - 4; j < n && j <= k + 4; j++)
            with = with || (ok[j] && exact[j] && !twins[j] && way[j].any && abs(way[j].dx - way[k].dx) <= kOff &&
                            abs(way[j].dy - way[k].dy) <= kOff);
        ok[k] = with;
    }
    // One that was only paired by its order, or that has not the same triangles
    // drawn, can be another that looks the same, as the leaves of a bush: it must go
    // as what is around it goes.
    static Around around;
    around.clear();
    for (uint32_t k = 0; k < n; k++)
        if (ok[k] && exact[k] && way[k].same)
            around.add(way[k]);
    for (uint32_t k = 0; k < n; k++)
        if (ok[k] && !(exact[k] && way[k].same) && !around.agrees(way[k]))
            ok[k] = 0;
    for (uint32_t k = 0; k < n; k++) {
        const Part &p = b.part[k];
        all += (int)p.qwords;
        if (pair[k] < 0)
            continue;
        found += (int)p.qwords;
        far += ok[k] ? 0 : (int)p.qwords;
    }
    static const bool tell = getenv("ROR_SMOOTH_LOG") != nullptr;
    if (tell)
        log("smooth: %u packets, %d quadwords, %d%% found, %d%% of them too far", n, all, all ? found * 100 / all : 0,
            found ? far * 100 / found : 0);
    if (found * 2 < all || far * 4 > found)
        return false;
    mid.assign(now.data.data(), now.data.size());
    share(n, [&](uint32_t k) {
        if (ok[k]) {
            const Part &p = b.part[k];
            half(was.data.data() + a.part[pair[k]].at, now.data.data() + p.at, mid.data() + p.at, p.qwords, exact[k]);
        }
    });
    // Only what the edge can have cut goes by its corners: in the middle there are
    // more that look alike, as the leaves of a bush.
    static Points points;
    points.clear();
    static std::vector<uint8_t> edge;
    edge.assign(n, 0);
    share(n, [&](uint32_t k) {
        if (!ok[k])
            corners(now.data.data() + b.part[k].at, b.part[k].qwords, [&](const Corner &c) {
                edge[k] |= c.x <= 0x700 * 16 || c.x >= 0x900 * 16 || c.y <= 0x720 * 16 || c.y >= 0x8E0 * 16;
            });
    });
    bool cut = false;
    for (uint32_t k = 0; k < n; k++)
        if (!ok[k] && edge[k])
            corners(now.data.data() + b.part[k].at, b.part[k].qwords, [&](const Corner &c) {
                if (c.drawn) {
                    points.want(c);
                    cut = true;
                }
            });
    static std::vector<uint8_t> has;
    has.assign(was.packets.size(), 0);
    share(cut ? (uint32_t)has.size() : 0, [&](uint32_t k) {
        corners(was.data.data() + a.part[k].at, a.part[k].qwords, [&](const Corner &c) { has[k] |= c.drawn && points.wanted(c); });
    });
    for (uint32_t k = 0; k < has.size(); k++)
        if (has[k])
            corners(was.data.data() + a.part[k].at, a.part[k].qwords, [&](Corner c) {
                c.from = was.packets[k].from;
                if (c.drawn)
                    points.had(c);
            });
    int followed = 0;
    share(cut ? n : 0, [&](uint32_t k) {
        if (ok[k] || !edge[k])
            return;
        const Part &p = b.part[k];
        static thread_local std::vector<std::pair<Corner, const Corner *>> all;
        all.clear();
        int known = 0, dx = 0, dy = 0;
        int64_t dz = 0, deep = 0;
        int low[4] = {1 << 20, 1 << 20, 1 << 20, 1 << 20}, high[4] = {-(1 << 20), -(1 << 20), -(1 << 20), -(1 << 20)};
        corners(now.data.data() + p.at, p.qwords, [&](Corner c) {
            c.from = now.packets[k].from;
            const Corner *o = c.drawn ? points.was(c) : nullptr;
            all.push_back({c, o});
            if (o) {
                known++;
                dx += o->x - c.x;
                dy += o->y - c.y;
                dz += (int64_t)o->z - c.z;
                deep += c.z;
                const int all4[4] = {o->x - c.x, o->y - c.y, c.x, c.y};
                for (int j = 0; j < 4; j++) {
                    low[j] = std::min(low[j], all4[j]);
                    high[j] = std::max(high[j], all4[j]);
                }
            }
        });
        if (known < 2 || known * 5 < (int)all.size() * 2)
            return;
        Way its = {0, 0, -dx / known, -dy / known, true, false};
        for (const auto &v : all) {
            its.x += v.first.x / (int)all.size();
            its.y += v.first.y / (int)all.size();
        }
        if (!around.agrees(its))
            return;
        // As one thing, or they are corners of others that look the same: the next
        // plank of a fence.
        const int size = std::max(high[2] - low[2], high[3] - low[3]);
        if (high[0] - low[0] > 2 * 16 + size / 16 || high[1] - low[1] > 2 * 16 + size / 16)
            return;
        for (const auto &v : all) {
            const Corner &c = v.first;
            const Corner *o = v.second;
            uint32_t *to = mid.data() + p.at + c.at;
            // A packet has leaves of several depths: one that is not known goes as far
            // as the others would at its own.
            const double at = deep > 0 ? std::min((double)c.z / (double)deep, 4.0 / known) : 1.0 / known;
            const int x = c.x + (o ? o->x - c.x : (int)(dx * at)) / 2, y = c.y + (o ? o->y - c.y : (int)(dy * at)) / 2;
            const int64_t z = (int64_t)c.z + (o ? (int64_t)o->z - c.z : (int64_t)((double)dz * at)) / 2, most = c.reg == 4 ? 0xFFFFFF : 0xFFFFFFFFll;
            to[0] = (to[0] & 0xFFFF0000) | (uint32_t)std::min(std::max(x, 0), 0xFFFF);
            to[1] = (to[1] & 0xFFFF0000) | (uint32_t)std::min(std::max(y, 0), 0xFFFF);
            const uint32_t depth = (uint32_t)std::min(std::max(z, (int64_t)0), most);
            to[2] = c.reg == 4 ? depth << 4 : depth;
        }
        ok[k] = 2;
    });
    if (tell) {
        int left = 0;
        for (uint32_t k = 0; k < n; k++) {
            followed += ok[k] == 2 ? (int)b.part[k].qwords : 0;
            left += ok[k] ? 0 : (int)b.part[k].qwords;
        }
        log("smooth: %d quadwords followed by their corners, %d not at all", followed, left);
    }
    static Places places;
    places.clear(now.data.size() / 12);
    // Those left where they are last: they have corners in common with those that
    // moved, whatever their order, and a gap would open between them.
    for (int sure = 2; sure >= 0; sure--)
        for (uint32_t k = 0; k < n; k++)
            if ((ok[k] ? exact[k] ? 2 : 1 : 0) == sure) {
                const Part &p = b.part[k];
                drawn(now.data.data() + p.at, p.qwords, g_in_b);
                size_t v = 0;
                walk(now.data.data() + p.at, p.qwords, [&](int reg, uint32_t at) {
                    if ((reg == 4 || reg == 5) && g_in_b[v++])
                        places.weld(reg, now.data.data() + p.at + at, mid.data() + p.at + at, ok[k]);
                });
            }
    return mid.size() && memcmp(mid.data(), now.data.data(), 4 * mid.size());             // nothing moved, as in a film: once is enough
}

}  // namespace ror
