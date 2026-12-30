// The arithmetic test's part for the films' decoder (host/mpeg2.cpp): made-up pictures of all three kinds,
// written here bit by bit with the decoder's own codes. No film needs to look like this.
#include "host/mpeg2.cpp"

#include "arith.h"

#include <string>

using namespace ror;

namespace {
struct Writer {
    std::vector<uint8_t> out;
    std::string unit;               // of 0 and 1, what follows a start code
    void put(uint32_t v, int n)
    {
        while (n--)
            unit += v >> n & 1 ? '1' : '0';
    }
    template <size_t N> void code(const Code (&codes)[N], int value)
    {
        for (const Code &c : codes)
            if (c.value == value) {
                unit += c.bits;
                return;
            }
    }
    void end(int start)
    {
        for (const int b : {0, 0, 1, start})
            out.push_back((uint8_t)b);
        while (unit.size() % 8)
            unit += '0';
        for (size_t k = 0; k < unit.size(); k += 8)
            out.push_back((uint8_t)std::stoi(unit.substr(k, 8), nullptr, 2));
        unit.clear();
    }
};
#ifdef ROR_TEST_FILM            // tests/film.cpp: as large as the game's
enum { MBW = 32, MBH = 21 };
#else
enum { MBW = 5, MBH = 4 };
#endif

void block(Writer &w, Random &r, int cc, bool intra, bool second)
{
    if (intra) {
        const int size = (int)r.below(6);
        if (cc)
            w.code(kDcChroma, size);
        else
            w.code(kDcLuma, size);
        // Down as often as up, or it leaves the byte's range.
        if (size)
            w.put(r.below(1u << size), size);
    }
    int left = intra ? 63 : 64;
    for (int k = 0, n = r.below(4) ? (int)r.below(6) : (int)r.below(40); k < n; k++) {
        const int run = r.below(3) ? 0 : (int)r.below(8);
        if ((left -= run + 1) < 0)
            break;
        const int level = 1 + (int)(r.below(3) ? r.below(3) : r.below(40));
        const Code *found = nullptr;
        const auto look = [&](const Code *codes, size_t many) {
            for (size_t c = 0; c < many; c++)
                if (codes[c].value == RL(run, level))
                    found = &codes[c];
        };
        if (second)
            look(kCoef1, sizeof kCoef1 / sizeof *kCoef1);
        else
            look(kCoef0, sizeof kCoef0 / sizeof *kCoef0);
        const bool less = r.below(2);
        if (!intra && !k && run == 0 && level == 1) {
            w.put(1, 1);
        } else if (found && r.below(8)) {
            w.unit += found->bits;
        } else {
            w.put(1, 6);
            w.put((uint32_t)run, 6);
            w.put((uint32_t)(less ? -level : level) & 0xFFF, 12);
            continue;
        }
        w.put(less, 1);
    }
    if (second)
        w.code(kCoef1, EOB);
    else
        w.code(kCoef0, EOB);
}

// `cut`: some rows are of more than one slice, and between two there may be other matrices.
void picture(Writer &w, Random &r, int type, bool second, bool cut = false)
{
    w.put(0, 10);
    w.put((uint32_t)type, 3);
    w.put(0xFFFF, 16);
    if (type > 1)
        w.put(7, 4);
    if (type > 2)
        w.put(7, 4);
    w.put(0, 1);
    w.end(0x00);
    const int f_code = 1 + (int)r.below(3);
    w.put(8, 4);
    for (int k = 0; k < 4; k++)
        w.put(type == 1 || (type == 2 && k > 1) ? 15 : (uint32_t)f_code, 4);
    w.put(r.below(3), 2);           // the DC's precision
    w.put(3, 2);
    w.put(0, 1);
    w.put(1, 1);                    // frame prediction and DCT alone
    w.put(0, 1);
    w.put(r.below(2), 1);           // the other scale
    w.put(second, 1);
    w.put(0, 6);
    w.end(0xB5);
    for (int row = 0; row < MBH; row++) {
        w.put(1 + r.below(8), 5);
        w.put(0, 1);
        for (int x = 0; x < MBW; x++) {
            int step = 1;
            if (cut && x && !r.below(8)) {
                w.end(1 + row);
                w.put(1 + r.below(8), 5);
                w.put(0, 1);
                step = x + 1;
            } else if (type > 1 && x && x + 1 < MBW && !r.below(6))
                step = 2, x++;
            w.code(kIncrement, step);
            const Code c = type == 1 ? kTypeI[r.below(2)] : type == 2 ? kTypeP[r.below(7)] : kTypeB[r.below(11)];
            const int flags = c.value;
            w.unit += c.bits;
            if (flags & 16)
                w.put(1 + r.below(8), 5);
            for (int s = 0; s < 2; s++)
                if (flags & (s ? 4 : 8))
                    for (int k = 0; k < 2; k++) {
                        const int m = (int)r.below(8);
                        w.code(kMotion, m);
                        if (m)
                            w.put(r.below(2), 1), w.put(r.below(1u << (f_code - 1)), f_code - 1);
                    }
            const bool intra = flags & 1;
            int pattern = intra ? 63 : 0;
            if (flags & 2)
                w.code(kPattern, pattern = 1 + (int)r.below(63));
            for (int b = 0; b < 6; b++)
                if (pattern & 32 >> b)
                    block(w, r, b < 4 ? 0 : b - 3, intra, intra && second);
        }
        w.end(1 + row);
        if (cut && !r.below(8)) {       // other matrices for the rows that follow
            w.put(3, 4);
            for (int m = 0; m < 2; m++) {
                w.put(1, 1);
                for (int k = 0; k < 64; k++)
                    w.put(8 + r.below(60), 8);
            }
            w.end(0xB5);
        }
    }
}
}  // namespace

void test_film()
{
    static const struct { const char *name, *kinds; } films[] = {{"I", "IIII"}, {"P", "IPPPPP"}, {"B", "IPBBPBBPBB"}};
    for (const auto &film : films) {
        group("film", film.name);
        for (uint32_t n = 0; n < 12; n++) {
            Random r(n * 100 + (uint32_t)film.name[0]);
            Writer w;
            w.put(MBW * 16, 12);
            w.put(MBH * 16, 12);
            w.put(0x24, 8);
            w.put(1000, 18);
            w.put(1, 1);
            w.put(100, 10);
            w.put(0, 1);
            w.put(n % 3 == 2, 1);
            for (int k = 0; n % 3 == 2 && k < 64; k++)
                w.put(8 + r.below(60), 8);
            w.put(0, 1);
            w.end(0xB3);
            w.put(1, 4);
            w.put(0x48, 8);
            w.put(1, 1);
            w.put(1, 2);
            w.put(0, 17);
            w.end(0xB5);
            for (const char *k = film.kinds; *k; k++)
                picture(w, r, *k == 'I' ? 1 : *k == 'P' ? 2 : 3, n & 1);
            w.end(0xB7);
            Mpeg2 decoder;
            std::vector<uint32_t> pixels(MBW * MBH * 256);
            decoder.feed(w.out.data(), w.out.size());
            while (const Mpeg2::Frame *f = decoder.next()) {
                uint32_t sum = 2166136261u;
                for (const auto &plane : f->plane)
                    for (const uint8_t v : plane)
                        sum = (sum ^ v) * 16777619u;
                decoder.rgb(*f, pixels.data());
                for (const uint32_t v : pixels)
                    sum = (sum ^ v) * 16777619u;
                row();
                value(sum);
                values(&pixels[r.below(MBW * MBH * 256 - 4)], 4);
            }
        }
    }
}
