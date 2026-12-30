// The films' pictures (host/film.h) from a made-up stream as large as the game's: decoded by the game's thread, by a
// thread of their own, and by that with a helper, each with and without a graphics card. Every picture must be the one
// that the decoder makes alone, come after the same data, and stay as it is while somebody has a part of it.
//   film [SEED]
// The ms are this machine's, and of made-up pictures.
#define ROR_TEST_FILM
#include "arith_film.cpp"

#include "host/film.h"
#include "host/gs.h"
#include "host/picture.h"
#include "host/runtime.h"
#include "host/stage.h"

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

#include <chrono>

namespace ror {
std::atomic<bool> g_card_draws{false};
void log(const char *f, ...)
{
    va_list a;
    va_start(a, f);
    vprintf(f, a);
    va_end(a);
    puts("");
}
void room_thread(const char *, void *, size_t) {}
}  // namespace ror
void group(const char *, const char *) {}
void row() {}
void value(uint32_t) {}
void values(const void *, int) {}

enum { SIZE = MBW * MBH * 256, SECTOR = 2048 };
struct Want { std::vector<uint32_t> pixels; size_t fed; };

static double now() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

static std::vector<uint8_t> stream(Random &r, int groups)
{
    Writer w;
    w.put(MBW * 16, 12);
    w.put(MBH * 16, 12);
    w.put(0x24, 8);
    w.put(1000, 18);
    w.put(1, 1);
    w.put(100, 10);
    w.put(0, 3);
    w.end(0xB3);
    w.put(1, 4);
    w.put(0x48, 8);
    w.put(1, 1);
    w.put(1, 2);
    w.put(0, 17);
    w.end(0xB5);
    for (int n = 0; n < groups; n++)
        for (const char *k = "IPBBPBBPBB"; *k; k++)
            picture(w, r, *k == 'I' ? 1 : *k == 'P' ? 2 : 3, n & 1, n & 2);
    w.out.resize((w.out.size() + SECTOR - 1) / SECTOR * SECTOR);
    return w.out;
}

int main(int argc, char **argv)
{
    const char *const said = getenv("ROR_FILMS_AHEAD");
    if (!said) {                        // Film looks at it once: a process for each
        int bad = 0;
        for (const char *threads : {"0", "1", "2"}) {
            const std::string again = std::string("ROR_FILMS_AHEAD=") + threads + " '" + argv[0] + "' " + (argc > 1 ? std::to_string(atoi(argv[1])) : "");
            bad += system(again.c_str()) != 0;
        }
        puts(bad ? "film: WRONG" : "film: OK");
        return bad != 0;
    }
    Random r(argc > 1 ? (uint32_t)atoi(argv[1]) : 1);
    const std::vector<uint8_t> all = stream(r, 8);
    // By the decoder alone, a sector at a time: each picture, and what had to be fed for it.
    std::vector<Want> want;
    Mpeg2 alone;
    for (size_t fed = 0; fed < all.size();) {
        alone.feed(&all[fed], SECTOR);
        fed += SECTOR;
        while (const Mpeg2::Frame *f = alone.next()) {
            want.push_back(Want{std::vector<uint32_t>(SIZE), fed});
            alone.rgb(*f, want.back().pixels.data());
        }
    }
    int bad = alone.error() != nullptr || want.size() < 70;
    for (const bool card : {false, true}) {
        g_card_draws = card;
        g_film.reset();
        static uint32_t place[2][SIZE];
        std::deque<std::pair<PictureRef, std::vector<uint32_t>>> held;      // as the GS's thread, which may come long after
        size_t fed = 0, came = 0, got = 0, known = 0;
        double ms = 0;
        while (got < want.size()) {
            while (came < all.size() && came < fed + 100 * SECTOR) {
                const size_t n = std::min<size_t>(700 + r.below(3000), all.size() - came);
                g_film.coming(&all[came], n);
                came += n;
            }
            uint32_t *const out = place[got & 1];
            const double from = now();
            const Film::Answer a = g_film.next(out, MBW * MBH);
            ms += now() - from;
            if (a == Film::NOTHING && fed < all.size()) {
                g_film.feed(&all[fed], SECTOR);
                fed += SECTOR;
                continue;
            }
            if (a != Film::PICTURE || fed != want[got].fed || memcmp(out, want[got].pixels.data(), sizeof place[0])) {
                printf("picture %zu: answer %d, after %zu bytes and not %zu, %s\n", got, a, fed, want[got].fed, a == Film::PICTURE ? "looked at" : "none");
                bad++;
                break;
            }
            const uint32_t column = r.below(MBW), n = 256 * MBH;
            bool changed = false;
            if (PictureRef c = g_films_there.of(out + column * n, n / 4, changed)) {
                known++;
                held.emplace_back(std::move(c), std::vector<uint32_t>(want[got].pixels.begin() + column * n, want[got].pixels.begin() + (column + 1) * n));
            }
            if (held.size() > 5) {
                bad += memcmp(held.front().first->data(), held.front().second.data(), n * 4) != 0;
                held.pop_front();
            }
            got++;
        }
        bad += got != want.size() || known != (card ? got : 0);
        printf("%s  films' threads: %s, %s a card: %zu pictures, %zu known by reference; the game waited %.2f ms for each\n", bad ? "WRONG" : "ok   ", said, card ? "with" : "without", got, known, ms / (double)got);
    }
    // How long the pictures alone take: the decoder with that helper, or without.
    if (*said == '2') {
        FilmHelper &helper = *new FilmHelper(-1);
        double took[2] = {1e9, 1e9};
        for (int turn = 0; turn < 6; turn++) {
            Mpeg2 decoder;
            decoder.help(turn & 1 ? &helper : nullptr);
            const double from = now();
            decoder.feed(all.data(), all.size());
            static uint32_t out[SIZE];
            size_t n = 0;
            for (; const Mpeg2::Frame *f = decoder.next(); n++) {
                decoder.rgb(*f, out);
                bad += memcmp(out, want[n].pixels.data(), sizeof out) != 0;
            }
            took[turn & 1] = std::min(took[turn & 1], (now() - from) / (double)n);
            bad += n != want.size();
        }
        printf("%s  a picture takes %.2f ms alone, %.2f with the helper; %zu KB of stream for each\n", bad ? "WRONG" : "ok   ", took[0], took[1], all.size() / want.size() / 1024);
    }
    fflush(stdout);
    _exit(bad != 0);
}
