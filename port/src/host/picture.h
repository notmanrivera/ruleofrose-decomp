// The pictures that the game sends to the GS by reference (gif.cpp), kept by what is in
// them. The PS2 has 4 MB for all it draws with, so the game sends the same textures again
// and again, in every picture; here each is copied once. The game may write new texels
// into a place at any time after the call that sends it: so all of it is read each time,
// and what is sent is the copy that has the same sum.
#ifndef ROR_PICTURE_H
#define ROR_PICTURE_H

#include <stdint.h>
#include <string.h>

#include <algorithm>
#include <memory>
#include <unordered_map>
#include <vector>

namespace ror {

struct PictureSum {
    uint32_t v[4];
    bool operator==(const PictureSum &o) const { return !memcmp(v, o.v, sizeof v); }
};
struct SentPicture {                // never changes once it is made
    PictureSum sum;
    std::vector<uint32_t> words;
};
typedef std::shared_ptr<const SentPicture> PictureRef;

// 128 bits of `qwords` times 16 bytes. No step loses anything of what came before, so one
// word that is different always changes the four rows; and what it changes in one goes on
// into the next, so that others would have to undo it in all of them.
inline PictureSum picture_sum(const void *data, uint32_t qwords)
{
    typedef uint32_t U4 __attribute__((vector_size(16)));
    const uint8_t *p = (const uint8_t *)data;
    const U4 by = {0x9E3779B1u, 0x9E3779B1u, 0x9E3779B1u, 0x9E3779B1u};
    U4 a = {1, 2, 3, 4}, b = {5, 6, 7, 8}, c = {9, 10, 11, 12}, d = {13, 14, 15, qwords};
    const auto mix = [&](U4 h, U4 w) {
        h = (h ^ w) * by;
        return h ^ h >> 15;
    };
    while (qwords) {
        const uint32_t n = std::min(qwords, 4u);
        U4 w[4] = {};
        if (n == 4)
            memcpy(w, p, 64);
        else
            memcpy(w, p, 16 * n);
        __builtin_prefetch(p + 256);
        const U4 a2 = mix(a, w[0]) + d, b2 = mix(b, w[1]) + a, c2 = mix(c, w[2]) + b, d2 = mix(d, w[3]) + c;
        a = a2;
        b = b2;
        c = c2;
        d = d2;
        qwords -= n;
        p += 64;
    }
    U4 h = {};
    for (int round = 0; round < 2; round++)
        for (const U4 &row : {a, b, c, d}) {
            h = mix(h, row);
            h += (U4){h[1], h[2], h[3], h[0]};
        }
    PictureSum s;
    memcpy(s.v, &h, 16);
    return s;
}

// Of the thread that sends alone.
class Pictures {
public:
    struct Counts { uint64_t asked = 0, bytes = 0, copied = 0, copied_bytes = 0; } counts;
    // The copy of these words; `made`: there was none.
    PictureRef of(const uint32_t *p, uint32_t qwords, size_t most, bool &made)
    {
        const PictureSum sum = picture_sum(p, qwords);
        const size_t bytes = (size_t)qwords * 16;
        counts.asked++;
        counts.bytes += bytes;
        Kept &k = m_kept[(uint64_t)sum.v[1] << 32 | sum.v[0]];
        k.used = ++m_turn;
        made = !k.picture || !(k.picture->sum == sum) || k.picture->words.size() != bytes / 4;
        if (!made)
            return k.picture;
        if (k.picture)
            m_bytes -= 4 * k.picture->words.size();
        auto fresh = std::make_shared<SentPicture>();
        fresh->sum = sum;
        fresh->words.assign(p, p + bytes / 4);
        const PictureRef now = k.picture = std::move(fresh);
        m_bytes += bytes;
        counts.copied++;
        counts.copied_bytes += bytes;
        if (m_bytes > most)
            drop(most / 4 * 3);
        return now;
    }

private:
    struct Kept { PictureRef picture; uint32_t used; };
    // Those not sent for the longest go, but for what still waits to be drawn.
    void drop(size_t to)
    {
        std::vector<std::pair<uint32_t, uint64_t>> old;
        for (const auto &k : m_kept)
            if (k.second.picture.use_count() == 1)
                old.push_back({m_turn - k.second.used, k.first});
        std::sort(old.begin(), old.end());
        while (m_bytes > to && !old.empty()) {
            const auto it = m_kept.find(old.back().second);
            m_bytes -= 4 * it->second.picture->words.size();
            m_kept.erase(it);
            old.pop_back();
        }
    }
    std::unordered_map<uint64_t, Kept> m_kept;
    size_t m_bytes = 0;
    uint32_t m_turn = 0;
};

}  // namespace ror

#endif
