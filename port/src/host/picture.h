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
struct FilmPicture;
struct SentPicture {                // never changes once it is made
    PictureSum sum = {};
    std::vector<uint32_t> words;
    const FilmPicture *film = nullptr;          // or a column of this one: then no words, and `sum` is only its name
    uint32_t column = 0;
    inline const uint32_t *data() const;
};
typedef std::shared_ptr<const SentPicture> PictureRef;

// A film's picture as the PS2's IPU leaves it: columns of 16 pixels, one after the other. The game sends it so,
// each column a transfer of its own (movieDraw), and each picture twice, once into each of its two frames.
struct FilmPicture {
    enum { WIDE = 16 };
    std::vector<uint32_t> pixels;
    std::vector<SentPicture> columns;
    uint32_t high = 0;                          // pixels
    uint32_t number = 0;                        // no other picture has it
    void shape(uint32_t across, uint32_t rows, uint32_t its_number)
    {
        pixels.resize((size_t)across * WIDE * rows);
        high = rows;
        number = its_number;
        if (columns.size() != across)
            columns = std::vector<SentPicture>(across);
        for (uint32_t k = 0; k < across; k++) {
            columns[k].film = this;
            columns[k].column = k;
            columns[k].sum = PictureSum{{number, k, 0x4D4C4946, rows}};     // no other column has it
        }
    }
    FilmPicture() = default;
    FilmPicture(const FilmPicture &) = delete;
    FilmPicture &operator=(const FilmPicture &) = delete;
};
typedef std::shared_ptr<const FilmPicture> FilmRef;
inline const uint32_t *SentPicture::data() const
{
    return film ? film->pixels.data() + (size_t)column * FilmPicture::WIDE * film->high : words.data();
}

// The film's pictures that lie in the game's memory: it has two places for them. What it sends from there is then
// known for what it is, and neither copied nor summed. Of the game's thread alone.
class FilmsThere {
public:
    // `film` was written at `at`; null: something else was, of so many bytes.
    void put(const void *at, const FilmRef &film, size_t bytes = 0)
    {
        const uintptr_t from = (uintptr_t)at;
        bytes = film ? film->pixels.size() * 4 : bytes;
        for (Place &p : m_place)
            if (p.film && from < p.at + p.film->pixels.size() * 4 && p.at < from + bytes)
                p.film.reset();
        if (!film)
            return;
        Place &to = m_place[m_place[0].film ? m_place[1].film ? m_next ^= 1 : 1 : 0];
        to.at = from;
        to.film = film;
    }
    void forget()
    {
        for (Place &p : m_place)
            p.film.reset();
    }
    // The column that these words are, or null; `changed`: they were one, and something else has written there.
    PictureRef of(const uint32_t *words, uint32_t qwords, bool &changed) const
    {
        for (const Place &p : m_place) {
            const size_t size = p.film ? (size_t)FilmPicture::WIDE * p.film->high * 4 : 0, in = (uintptr_t)words - p.at;
            if (!size || size != (size_t)qwords * 16 || in % size || in / size >= p.film->columns.size())
                continue;
            const SentPicture &column = p.film->columns[in / size];
            if (is(words, column.data(), qwords))
                return PictureRef(p.film, &column);
            changed = true;
        }
        return nullptr;
    }

private:
    // The game writes nothing there but through sceMpegGetPicture. A PC looks at all of it, and gif.cpp says so if it is not;
    // a PS Vita only at the ends of each column, for to read it all is half of what a copy costs.
    static bool is(const uint32_t *a, const uint32_t *b, uint32_t qwords)
    {
#ifdef __vita__
        const size_t last = 4 * (size_t)(qwords - 1);
        return !memcmp(a, b, 16) && !memcmp(a + last, b + last, 16);
#else
        return !memcmp(a, b, 16 * (size_t)qwords);
#endif
    }
    struct Place { uintptr_t at = 0; FilmRef film; } m_place[2];
    int m_next = 0;
};
inline FilmsThere g_films_there;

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
        __builtin_prefetch(p + 256);        // both halves: a Cortex-A9's lines have 32 bytes
        __builtin_prefetch(p + 288);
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
    // The copy of these words; `made`: there was none.
    PictureRef of(const uint32_t *p, uint32_t qwords, size_t most, bool &made)
    {
        const PictureSum sum = picture_sum(p, qwords);
        const size_t bytes = (size_t)qwords * 16;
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
