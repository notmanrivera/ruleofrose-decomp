// --improve letters: the game's texts at the size of the picture. The game
// writes them into a page of 512 x 256 dots or larger, with one ink over
// nothing; the page is made again N times larger, with the letters' edges
// drawn smooth instead of as squares, and a shade behind them if asked for.
#include "sharptext.h"

#include <math.h>
#include <string.h>

#include <algorithm>

namespace ror {

namespace {
// Whether the page is one of text: nothing, and one ink.
bool one_ink(const uint32_t *page, int w, int h, uint32_t &ink, int &top, int &bottom)
{
    ink = 0;
    top = h;
    bottom = -1;
    if (w < 512 || h < 256)
        return false;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const uint32_t p = page[y * w + x];
            if (!p)
                continue;
            if (!ink && p >> 24 == 0x80)
                ink = p;
            if (p != ink)
                return false;
            top = std::min(top, y);
            bottom = y;
        }
    return ink != 0;
}

void blur(std::vector<float> &a, int w, int h, int reach, std::vector<float> &work)
{
    work.assign(a.size(), 0.0f);
    const float part = 1.0f / (float)(2 * reach + 1);
    for (int pass = 0; pass < 2; pass++) {
        const int step = pass ? w : 1, len = pass ? h : w, lines = pass ? w : h;
        for (int n = 0; n < lines; n++) {
            const float *from = &a[(size_t)(pass ? n : n * w)];
            float *to = &work[(size_t)(pass ? n : n * w)], sum = 0;
            for (int k = 0; k < reach && k < len; k++)
                sum += from[k * step];
            for (int k = 0; k < len; k++) {
                if (k + reach < len) sum += from[(k + reach) * step];
                if (k - reach - 1 >= 0) sum -= from[(k - reach - 1) * step];
                to[k * step] = sum * part;
            }
        }
        a.swap(work);
    }
}
}

bool sharp_text(const std::vector<uint32_t> &page, int w, int h, int n, float shade, std::vector<uint32_t> &out)
{
    uint32_t ink;
    int top, bottom;
    if (!one_ink(page.data(), w, h, ink, top, bottom))
        return false;
    enum { AROUND = 8 };
    top = std::max(0, top - AROUND);
    bottom = std::min(h - 1, bottom + AROUND);
    const int rows = bottom - top + 1;
    out.assign((size_t)w * h * n * n, 0);

    // How much shade: a band as wide as the words of each place.
    static std::vector<float> dark, work;
    if (shade > 0.0f) {
        dark.assign((size_t)w * rows, 0.0f);
        for (int y = 0; y < rows; y++)
            for (int x = 0; x < w; x++)
                dark[(size_t)y * w + x] = page[(size_t)(y + top) * w + x] ? 1.0f : 0.0f;
        for (int pass = 0; pass < 2; pass++)
            blur(dark, w, rows, 4, work);
        for (float &v : dark)
            v = std::min(1.0f, v * 7.0f) * shade * 128.0f;
    }

    // A smooth surface over the dots (a cubic B-spline), cut at one height.
    const float cut = 0.4f, soft = 0.45f / (float)n;
    std::vector<float> weight((size_t)n * 4);
    for (int k = 0; k < n; k++) {
        const float f = ((float)k + 0.5f) / (float)n + 0.5f, t = f - floorf(f), u = 1.0f - t;
        float *p = &weight[(size_t)k * 4];
        p[0] = u * u * u / 6;
        p[1] = (3 * t * t * t - 6 * t * t + 4) / 6;
        p[2] = (3 * u * u * u - 6 * u * u + 4) / 6;
        p[3] = t * t * t / 6;
    }
    std::vector<float> line((size_t)w + 4);
    for (int y = top * n; y < (bottom + 1) * n; y++) {
        const float *down = &weight[(size_t)(y % n) * 4];
        const int row = y / n - (2 * (y % n) + 1 < n ? 2 : 1);
        bool any = false;
        for (int x = 0; x < w; x++) {
            float v = 0;
            for (int k = 0; k < 4; k++)
                if (row + k >= 0 && row + k < h && page[(size_t)(row + k) * w + x])
                    v += down[k];
            line[(size_t)x + 2] = v;
            any |= v != 0;
        }
        if (!any && shade <= 0.0f)
            continue;
        uint32_t *to = &out[(size_t)y * w * n];
        for (int x = 0; x < w * n; x++) {
            const float *across = &weight[(size_t)(x % n) * 4], *from = &line[(size_t)std::max(0, x / n + 2 - (2 * (x % n) + 1 < n ? 2 : 1))];
            const float v = from[0] * across[0] + from[1] * across[1] + from[2] * across[2] + from[3] * across[3];
            const float cover = std::min(1.0f, std::max(0.0f, (v - cut) / (2 * soft) + 0.5f));
            const float under = shade > 0.0f ? dark[(size_t)(y / n - top) * w + x / n] : 0.0f, alpha = 128.0f * cover + under * (1 - cover);
            if (alpha < 1.0f)
                continue;
            const float own = 128.0f * cover / alpha;       // of the ink, over the shade
            uint32_t p = (uint32_t)(alpha + 0.5f) << 24;
            for (int k = 0; k < 24; k += 8)
                p |= (uint32_t)((float)(ink >> k & 255) * own + 0.5f) << k;
            to[x] = p;
        }
    }
    return true;
}

}  // namespace ror
