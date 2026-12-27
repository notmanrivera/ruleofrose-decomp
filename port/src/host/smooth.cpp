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
#include <unordered_map>

namespace ror {

enum { kFar = 128 * 16 };           // in the GS's sixteenths of a pixel, for half of the game's 1/30 s twice
enum { kAhead = 24 };               // packets of the same shape to look through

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

static bool near(const uint32_t *a, const uint32_t *b, uint32_t qwords)
{
    int seen = 0, close = 0;
    walk(a, qwords, [&](int reg, uint32_t at) {
        if ((reg != 4 && reg != 5) || ((a[at + 3] | b[at + 3]) >> 15 & 1))
            return;
        seen++;
        close += abs(delta(a[at], b[at])) < kFar && abs(delta(a[at + 1], b[at + 1])) < kFar;
    });
    return close * 10 >= seen * 9;
}

static void half(const uint32_t *a, const uint32_t *b, uint32_t *to, uint32_t qwords, bool texture)
{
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
            if ((p[3] ^ q[3]) >> 15 & 1 || abs(delta(p[0], q[0])) >= kFar || abs(delta(p[1], q[1])) >= kFar)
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
        m_slots.assign(size, Slot());
    }
    // `to` becomes where the vertex at `now` was put before, if it was; else,
    // with `keep`, it is remembered.
    void weld(int reg, const uint32_t *now, uint32_t *to, bool keep)
    {
        const Slot key = place(reg, now);
        for (size_t k = (key.xy * 0x9E3779B1u ^ key.z * 0x85EBCA77u) >> 7;; k++) {
            Slot &s = m_slots[k & (m_slots.size() - 1)];
            if (!s.used) {
                if (!keep)
                    return;
                const Slot moved = place(reg, to);
                s = key;
                s.used = true;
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
        bool used = false;
    };
    static Slot place(int reg, const uint32_t *v)
    {
        Slot s;
        s.xy = (v[0] & 0xFFFF) | v[1] << 16;
        s.z = reg == 4 ? v[2] >> 4 & 0xFFFFFF : v[2];
        return s;
    }
    std::vector<Slot> m_slots;
};

// The shapes of a frame's packets, with their model data and without.
struct Shapes {
    std::vector<uint64_t> any, own;
    void of(const Frame &f)
    {
        any.resize(f.packets.size());
        own.resize(f.packets.size());
        for (size_t k = 0; k < any.size(); k++) {
            const Packet &p = f.packets[k];
            any[k] = shape(&f.data[p.at], p.qwords);
            own[k] = any[k] ^ (p.from + 1) * 0x9E3779B97F4A7C15ull;
        }
    }
};

bool smooth_between(const Frame &was, const Frame &now, std::vector<uint32_t> &mid)
{
    struct List {                               // the packets of `was` of one shape
        std::vector<uint32_t> old;
        uint32_t next = 0, wanted = 0;
    };
    static std::unordered_map<uint64_t, List> known;
    static Shapes a, b;
    static std::vector<int> pair;               // of each packet: one of `was`
    static std::vector<uint8_t> used, exact, ok;    // exact: by its texture
    const uint32_t n = (uint32_t)now.packets.size();
    a.of(was);
    b.of(now);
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
            const Packet &p = now.packets[k];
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
                if (same_texture(&was.data[was.packets[l.old[i]].at], &now.data[p.at], p.qwords)) {
                    pair[k] = (int)l.old[i];
                    exact[k] = used[l.old[i]] = 1;
                    l.next = i + 1;
                    break;
                }
        }
        if (!left)
            break;
    }
    for (uint32_t k = 0; k < n; k++) {
        const Packet &p = now.packets[k];
        all += (int)p.qwords;
        if (pair[k] < 0)
            continue;
        found += (int)p.qwords;
        ok[k] = near(&was.data[was.packets[pair[k]].at], &now.data[p.at], p.qwords);
        far += ok[k] ? 0 : (int)p.qwords;
    }
    static const bool tell = getenv("ROR_SMOOTH_LOG") != nullptr;
    if (tell)
        log("smooth: %u packets, %d quadwords, %d%% found, %d%% of them too far", n, all, all ? found * 100 / all : 0,
            found ? far * 100 / found : 0);
    if (found * 2 < all || far * 4 > found)
        return false;
    mid = now.data;
    for (uint32_t k = 0; k < n; k++)
        if (ok[k]) {
            const Packet &p = now.packets[k];
            half(&was.data[was.packets[pair[k]].at], &now.data[p.at], &mid[p.at], p.qwords, exact[k]);
        }
    static Places places;
    places.clear(now.data.size() / 12);
    for (int sure = 1; sure >= 0; sure--)
        for (uint32_t k = 0; k < n; k++)
            if ((ok[k] && exact[k]) == (sure == 1)) {
                const Packet &p = now.packets[k];
                walk(&now.data[p.at], p.qwords, [&](int reg, uint32_t at) {
                    if (reg == 4 || reg == 5)
                        places.weld(reg, &now.data[p.at + at], &mid[p.at + at], ok[k]);
                });
            }
    return mid != now.data;             // nothing moved, as in a film: once is enough
}

}  // namespace ror
