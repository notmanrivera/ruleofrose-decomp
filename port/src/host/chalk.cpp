#include "chalk.h"

#include <math.h>
#include <string.h>

#include <algorithm>

namespace ror {

namespace {

const float kPi = 3.14159265f;

uint32_t mix(uint32_t v)
{
    v ^= v >> 15;
    v *= 0x2C1B3C6D;
    v ^= v >> 12;
    v *= 0x297A2D39;
    return v ^ v >> 15;
}
float chance(uint32_t v) { return (mix(v) & 0xFFFF) / 65535.0f; }

// Smooth noise, 0 to 1.
float noise(float x, float y, uint32_t seed)
{
    const float fx = floorf(x), fy = floorf(y);
    const int ix = (int)fx, iy = (int)fy;
    float u = x - fx, v = y - fy;
    u *= u * (3 - 2 * u);
    v *= v * (3 - 2 * v);
    auto at = [&](int i, int j) { return chance((uint32_t)(ix + i) * 73856093u ^ (uint32_t)(iy + j) * 19349663u ^ seed); };
    return (at(0, 0) * (1 - u) + at(1, 0) * u) * (1 - v) + (at(0, 1) * (1 - u) + at(1, 1) * u) * v;
}

// The letters: strokes of points "xy" on a grid 8 high, separated by spaces.
// A point said twice is a corner. Small letters are the same, smaller.
struct Letter { char c; const char *strokes; };
const Letter kLetters[] = {
    {'A', "08303068 1555"}, {'B', "0008 0030513304 0434563808"}, {'C', "513011041738 3857"}, {'D', "0008 003052563808"},
    {'E', "5000000008080858 0444"}, {'F', "500000000008 0444"}, {'G', "513011041738575555 5535"}, {'H', "0008 5058 0454"},
    {'I', "0008"}, {'J', "40462807"}, {'K', "0008 5004040458"}, {'L', "000808080848"}, {'M', "08000034343460606068"},
    {'N', "080000585850"}, {'O', "3011041738576451301101"}, {'P', "0008 0030523404"}, {'Q', "30110417385764513011 4569"},
    {'R', "0008 0030523404 2458"}, {'S', "513011133455572807"}, {'T', "0060 3038"}, {'U', "000517385650"}, {'V', "0038383860"},
    {'W', "00282828434343686880"}, {'X', "0058 5008"}, {'Y', "00343460 3438"}, {'Z', "0050500808080858"},
    {'0', "20020628464220"}, {'1', "0220202028"}, {'2', "02204235080808 0848"}, {'3', "0120413414 1434563807"},
    {'4', "3830303006060656"}, {'5', "4000000004 0433562807"}, {'6', "40130628463405"}, {'7', "0050505028"},
    {'8', "2002345628062442 4220"}, {'9', "43240220424338"}, {'.', "0708"}, {',', "070809"}, {':', "0303 0707"}, {'-', "0434"},
    {'!', "0005 0808"}, {'?', "0120412425 2828"}, {'\'', "0002"}, {'"', "0002 2022"}, {'(', "20020628"}, {')', "00222608"},
    {'/', "4008"}, {'\\', "0048"}, {'_', "0848"}, {'+', "0444 2226"}, {'&', "58112031350538 3854"},
    {'=', "0343 0646"}, {'%', "5008 0101 5757"}, {'[', "200000080828"}, {']', "002020282808"}, {'~', "0514243544"},
};
const char *strokes(char c)
{
    if (c == '<')
        return "4214141446";
    if (c == '>')
        return "0234343406";
    for (const Letter &l : kLetters)
        if (l.c == c)
            return l.strokes;
    return "";
}

enum Mark { NONE, ACUTE, GRAVE, TILDE, DOTS, HAT, TAIL };
struct Sign { char c; bool small; Mark mark; bool turned; };        // turned: upside down

// The next sign of a UTF-8 text.
Sign next(const std::string &s, size_t &at)
{
    const uint8_t a = (uint8_t)s[at++];
    if (a < 0x80) {
        const bool low = a >= 'a' && a <= 'z';
        return {(char)(low ? a - 32 : a), low, NONE, false};
    }
    const uint8_t b = at < s.size() ? (uint8_t)s[at] : 0;
    while (at < s.size() && ((uint8_t)s[at] & 0xC0) == 0x80)
        at++;
    if (a == 0xC2 && (b == 0xBF || b == 0xA1))
        return {b == 0xBF ? '?' : '!', false, NONE, true};
    if (a != 0xC3)
        return {'-', false, NONE, false};
    static const char plain[] = "AAAAAAACEEEEIIIIDNOOOOOXOUUUUYPS";
    static const uint8_t marks[] = {GRAVE, ACUTE, HAT, TILDE, DOTS, NONE, NONE, TAIL, GRAVE, ACUTE, HAT, DOTS, GRAVE, ACUTE, HAT, DOTS,
                                    NONE, TILDE, GRAVE, ACUTE, HAT, TILDE, DOTS, NONE, NONE, GRAVE, ACUTE, HAT, DOTS, ACUTE, NONE, NONE};
    const int k = b & 0x1F;
    return {plain[k], (b & 0x20) != 0, (Mark)marks[k], false};
}

const float kSmall = 0.8f, kGap = 2.1f, kSpace = 3.6f;

float wide(char c)
{
    float w = 0;
    for (const char *p = strokes(c); *p; p++)
        if (*p != ' ' && p[1]) {
            w = std::max(w, (float)(*p - '0'));
            p++;
        }
    return w;
}

std::vector<std::vector<ChalkPoint>> shape(const Sign &sign)
{
    std::vector<std::vector<ChalkPoint>> out(1);
    for (const char *p = strokes(sign.c); *p; p++) {
        if (*p == ' ') {
            out.emplace_back();
        } else if (p[1]) {
            ChalkPoint at = {(float)(p[0] - '0'), (float)(p[1] - '0')};
            if (sign.turned)
                at = {wide(sign.c) - at.x, 9 - at.y};
            out.back().push_back(at);
            p++;
        }
    }
    const float m = wide(sign.c) / 2;
    switch (sign.mark) {
    case ACUTE: out.push_back({{m, -1.2f}, {m + 1.6f, -3}}); break;
    case GRAVE: out.push_back({{m, -1.2f}, {m - 1.6f, -3}}); break;
    case HAT: out.push_back({{m - 1.5f, -1.2f}, {m, -2.8f}, {m, -2.8f}, {m + 1.5f, -1.2f}}); break;
    case TILDE: out.push_back({{m - 2, -1.4f}, {m - 0.8f, -2.4f}, {m + 0.8f, -1.6f}, {m + 2, -2.6f}}); break;
    case DOTS: out.push_back({{m - 1.4f, -2}, {m - 1.4f, -2}}); out.push_back({{m + 1.4f, -2}, {m + 1.4f, -2}}); break;
    case TAIL: out.push_back({{m, 8}, {m + 0.6f, 9.4f}, {m - 0.8f, 9.8f}}); break;
    case NONE: break;
    }
    return out;
}

std::vector<ChalkPoint> curve(const std::vector<ChalkPoint> &p)
{
    std::vector<ChalkPoint> out;
    const int n = (int)p.size();
    if (n < 3)
        return p;
    for (int i = 0; i + 1 < n; i++) {
        const ChalkPoint a = p[std::max(i - 1, 0)], b = p[i], c = p[i + 1], d = p[std::min(i + 2, n - 1)];
        if (b.x == c.x && b.y == c.y)
            continue;
        const int steps = 8;
        for (int k = 0; k < steps; k++) {
            const float t = k / (float)steps, t2 = t * t, t3 = t2 * t;
            auto f = [&](float q, float r, float s, float u) {
                return 0.5f * (2 * r + (s - q) * t + (2 * q - 5 * r + 4 * s - u) * t2 + (3 * r - q - 3 * s + u) * t3);
            };
            out.push_back({f(a.x, b.x, c.x, d.x), f(a.y, b.y, c.y, d.y)});
        }
    }
    out.push_back(p.back());
    return out;
}

}  // namespace

void ChalkPicture::resize(int width, int height)
{
    w = width;
    h = height;
    pixels.assign((size_t)w * h, 0);
    m_mask.assign((size_t)w * h, 0);
}

void ChalkPicture::clear() { std::fill(pixels.begin(), pixels.end(), 0); }

void ChalkPicture::begin()
{
    m_x0 = w;
    m_y0 = h;
    m_x1 = m_y1 = 0;
}

void ChalkPicture::line(const std::vector<ChalkPoint> &through, float thick, unsigned shake, float drawn)
{
    std::vector<ChalkPoint> p = curve(through);
    if (p.empty() || drawn <= 0)
        return;
    for (size_t i = 0; i < p.size(); i++) {         // the hand is not steady
        const float far = i * 0.16f;
        p[i].x += (noise(far, 0, shake * 7919u + 1) - 0.5f) * thick * 0.9f;
        p[i].y += (noise(far, 9, shake * 7919u + 2) - 0.5f) * thick * 0.9f;
    }
    float all = 0;
    for (size_t i = 1; i < p.size(); i++)
        all += hypotf(p[i].x - p[i - 1].x, p[i].y - p[i - 1].y);
    float left = all * drawn, gone = 0;
    for (size_t i = p.size() > 1; i < p.size() && left >= 0; i++) {
        const ChalkPoint a = p[i ? i - 1 : 0], full = p[i];
        const float dx = full.x - a.x, dy = full.y - a.y, len = hypotf(dx, dy);
        const float part = len > left && len > 0 ? left / len : 1;
        const ChalkPoint b = {a.x + dx * part, a.y + dy * part};
        left -= len;
        gone += len;
        const float press = 0.8f + 0.4f * noise(gone / (thick * 5), 3, shake + 77);
        const float r = std::max(0.6f, thick * 0.5f * press);
        const int x0 = std::max(0, (int)(std::min(a.x, b.x) - r - 1)), x1 = std::min(w - 1, (int)(std::max(a.x, b.x) + r + 2));
        const int y0 = std::max(0, (int)(std::min(a.y, b.y) - r - 1)), y1 = std::min(h - 1, (int)(std::max(a.y, b.y) + r + 2));
        const float ex = b.x - a.x, ey = b.y - a.y, long2 = ex * ex + ey * ey;
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++) {
                const float px = x + 0.5f - a.x, py = y + 0.5f - a.y;
                const float t = long2 > 0 ? std::min(1.0f, std::max(0.0f, (px * ex + py * ey) / long2)) : 0;
                const float far = hypotf(px - t * ex, py - t * ey), in = std::min(1.0f, r + 0.5f - far);
                uint8_t &m = m_mask[(size_t)y * w + x];
                if (in > 0 && in * 255 > m)
                    m = (uint8_t)(in * 255);
            }
        if (x0 <= x1 && y0 <= y1) {
            m_x0 = std::min(m_x0, x0);
            m_y0 = std::min(m_y0, y0);
            m_x1 = std::max(m_x1, x1 + 1);
            m_y1 = std::max(m_y1, y1 + 1);
        }
    }
}

// The board's grain shows through what was drawn since begin().
void ChalkPicture::end(ChalkColour c, float strong)
{
    const float coarse = 420.0f / std::max(h, 1);
    for (int y = m_y0; y < m_y1; y++)
        for (int x = m_x0; x < m_x1; x++) {
            uint8_t &m = m_mask[(size_t)y * w + x];
            if (!m)
                continue;
            const float grain = 0.55f * noise(x * coarse * 1.3f, y * coarse * 1.3f, 5) + 0.45f * chance((uint32_t)(x * 40503 + y * 65599));
            const float a = m / 255.0f * strong * std::min(1.0f, std::max(0.12f, (grain - 0.18f) * 2.6f));
            m = 0;
            uint32_t &to = pixels[(size_t)y * w + x];
            const float had = (to >> 24) / 255.0f, sum = a + had * (1 - a);
            if (sum <= 0)
                continue;
            auto mixed = [&](int shift, uint8_t v) {
                return (uint32_t)((v * a + (to >> shift & 255) * had * (1 - a)) / sum) << shift;
            };
            to = mixed(0, c.r) | mixed(8, c.g) | mixed(16, c.b) | (uint32_t)(sum * 255) << 24;
        }
}

void ChalkPicture::stroke(const std::vector<ChalkPoint> &through, float thick, ChalkColour c, float strong, unsigned shake, float drawn)
{
    begin();
    line(through, thick, shake, drawn);
    end(c, strong);
}

float ChalkPicture::text_width(float high, const std::string &s)
{
    float x = 0, last = 0;
    for (size_t at = 0; at < s.size();) {
        const Sign sign = next(s, at);
        const float k = sign.small ? kSmall : 1;
        last = sign.c == ' ' ? 0 : kGap * k;
        x += sign.c == ' ' ? kSpace : wide(sign.c) * k + last;
    }
    return (x - last) * high / 8;
}

void ChalkPicture::text(float x, float y, float high, const std::string &s, ChalkColour c, float strong, unsigned shake, float drawn)
{
    const float unit = high / 8;
    int count = 0, n = 0;
    for (size_t at = 0; at < s.size(); count++)
        next(s, at);
    begin();
    for (size_t at = 0; at < s.size(); n++) {
        const Sign sign = next(s, at);
        const float part = std::min(1.0f, drawn * count - n), k = sign.small ? kSmall : 1;
        if (sign.c == ' ') {
            x += kSpace * unit;
            continue;
        }
        if (part <= 0)
            break;
        // each letter a little higher or lower, the same way always
        const float lift = (chance(n * 31u + (uint8_t)sign.c) - 0.5f) * 0.55f, lean = (chance(n * 17u + 5) - 0.5f) * 0.05f + 0.05f;
        const auto all = shape(sign);
        for (size_t i = 0; i < all.size(); i++) {
            std::vector<ChalkPoint> p = all[i];
            for (ChalkPoint &q : p) {
                const float up = 8 - q.y;
                q = {x + (q.x * k + up * lean * k) * unit, y + (8 - up * k + lift) * unit};
            }
            line(p, std::max(1.4f, high * 0.105f), shake * 131u + n * 11u + (unsigned)i, std::min(1.0f, part * all.size() - i));
        }
        x += (wide(sign.c) * k + kGap * k) * unit;
    }
    end(c, strong);
}

// Seen from the side, its head tilted: a spiral, three rows of petals, two
// leaves and thorns, with red crayon between the lines. `size`: the head's.
void ChalkPicture::rose(float x, float y, float size, unsigned shake, float drawn)
{
    const ChalkColour white = {226, 222, 210}, red = {152, 40, 44}, green = {92, 112, 88};
    struct Line { std::vector<ChalkPoint> p; ChalkColour c; float thick, strong; };
    std::vector<Line> lines;
    const float r = size / 2;
    auto at = [&](float u, float v) { return ChalkPoint{x + u * r, y + v * r}; };
    // the head is wider than high, and the petals' lips fall outwards
    auto petal = [&](float from, float to, float near, float far, float lip) {
        std::vector<ChalkPoint> p;
        for (int i = 0; i <= 8; i++) {
            const float t = i / 8.0f, a = from + (to - from) * t, bulge = std::max(0.0f, sinf(kPi * t));
            const float d = near + (far - near) * powf(bulge, 0.55f) + (i == 4 ? lip : 0);
            p.push_back(at(cosf(a) * d, sinf(a) * d * 0.88f));
        }
        return p;
    };
    // stem and leaves first: the head goes over them
    std::vector<ChalkPoint> stem;
    for (int i = 0; i <= 10; i++) {
        const float t = i / 10.0f;
        stem.push_back(at(0.06f + 0.34f * sinf(t * 2.5f), 0.92f + t * 3.5f));
    }
    lines.push_back({stem, green, 0.075f, 0.85f});
    for (ChalkPoint &p : stem)
        p.x += r * 0.07f;
    lines.push_back({stem, white, 0.03f, 0.6f});
    const float thorns[][3] = {{0.30f, 1.65f, 1}, {0.33f, 2.35f, -1}, {0.41f, 3.05f, 1}, {0.36f, 3.6f, -1}};
    for (const auto &t : thorns)
        lines.push_back({{at(t[0], t[1] - 0.09f), at(t[0] + 0.2f * t[2], t[1] - 0.12f), at(t[0] + 0.2f * t[2], t[1] - 0.12f), at(t[0], t[1] + 0.07f)}, white, 0.035f, 0.8f});
    for (int side = -1; side <= 1; side += 2) {
        const float u = side < 0 ? 0.38f : 0.4f, v = side < 0 ? 2.75f : 2.1f, long_ = side < 0 ? 1.15f : 1.0f, up = side < 0 ? -0.55f : -0.7f;
        auto leaf = [&](float t, float out) {       // along the leaf, and across it
            return at(u + side * t * long_ - out * up * 0.8f, v + t * up * long_ + side * out);
        };
        for (int i = 1; i <= 7; i++)
            lines.push_back({{leaf(i / 8.5f, -0.22f * sinf(kPi * i / 8.5f)), leaf(i / 8.5f + 0.09f, 0.0f), leaf(i / 8.5f, 0.22f * sinf(kPi * i / 8.5f))}, green, 0.05f, 0.5f});
        lines.push_back({{leaf(0, 0), leaf(0.3f, 0.24f), leaf(0.65f, 0.24f), leaf(1, 0), leaf(1, 0), leaf(0.65f, -0.22f), leaf(0.3f, -0.25f), leaf(0, 0)}, white, 0.04f, 0.85f});
        lines.push_back({{leaf(-0.02f, 0), leaf(0.5f, 0.03f), leaf(0.93f, 0)}, white, 0.03f, 0.6f});
    }
    // crayon, across the whole head
    for (int i = 0; i < 34; i++) {
        const float v = -0.98f + i * 0.058f, half = sqrtf(std::max(0.0f, 1 - v * v)) * 0.93f;
        const float a = -half + 0.12f * chance(i * 3u + 1), b = half - 0.12f * chance(i * 3u + 2);
        if (b > a)
            lines.push_back({{at(a, v * 0.88f + 0.12f), at((a + b) / 2, v * 0.88f + 0.03f), at(b, v * 0.88f - 0.12f)}, red, 0.055f, 0.62f});
    }
    std::vector<ChalkPoint> heart;
    for (int i = 0; i <= 30; i++) {
        const float t = i / 30.0f, a = -0.4f + t * 13.2f, d = 0.03f + 0.30f * t + 0.02f * sinf(a * 2.3f);
        heart.push_back(at(cosf(a) * d, -0.1f + sinf(a) * d * 0.8f));
    }
    lines.push_back({heart, white, 0.045f, 1});
    const float petals[][5] = {     // from, to, near, far, lip
        {-2.9f, -0.5f, 0.33f, 0.56f, 0.03f}, {-0.9f, 1.3f, 0.34f, 0.58f, 0.03f}, {1.0f, 3.6f, 0.33f, 0.56f, 0.04f},
        {-2.2f, 0.0f, 0.50f, 0.80f, 0.04f}, {-0.3f, 1.7f, 0.52f, 0.82f, 0.05f}, {1.4f, 3.3f, 0.52f, 0.80f, 0.05f}, {2.9f, 4.4f, 0.52f, 0.78f, 0.04f},
        {-2.75f, -1.2f, 0.74f, 1.0f, 0.04f}, {-1.45f, 0.35f, 0.75f, 1.03f, 0.06f}, {0.1f, 1.5f, 0.76f, 1.04f, 0.07f}, {1.25f, 2.6f, 0.76f, 1.03f, 0.07f}, {2.35f, 3.7f, 0.75f, 1.02f, 0.05f},
    };
    for (const auto &p : petals)
        lines.push_back({petal(p[0], p[1], p[2], p[3], p[4]), white, p[2] > 0.7f ? 0.05f : 0.042f, 0.95f});
    lines.push_back({{at(-0.55f, 0.72f), at(-0.4f, 1.02f), at(-0.62f, 1.25f), at(-0.62f, 1.25f), at(-0.1f, 1.08f), at(0.06f, 0.94f)}, green, 0.05f, 0.9f});
    lines.push_back({{at(0.55f, 0.72f), at(0.5f, 1.0f), at(0.72f, 1.2f), at(0.72f, 1.2f), at(0.2f, 1.08f), at(0.06f, 0.94f)}, green, 0.05f, 0.9f});
    for (size_t i = 0; i < lines.size(); i++) {
        const float part = std::min(1.0f, drawn * lines.size() - i);
        if (part <= 0)
            break;
        stroke(lines[i].p, std::max(1.2f, lines[i].thick * r), lines[i].c, lines[i].strong, shake * 211u + (unsigned)i, part);
    }
}

void chalk_board(int w, int h, std::vector<uint32_t> &pixels)
{
    pixels.resize((size_t)w * h);
    const float s = 480.0f / h;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const float u = x * s, v = y * s;
            float light = 17 + 13 * noise(u / 90, v / 70, 1) + 8 * noise(u / 22, v / 30, 2) + 5 * noise(u / 3, v / 3, 3) + 5 * chance((uint32_t)(x * 7919 + y * 104729));
            light += 9 * std::max(0.0f, noise((u + v * 0.5f) / 120, (v - u * 0.35f) / 9, 4) - 0.62f) * 2;        // wiped by a sleeve
            // darker to its worn edges
            const float wear = 14 * noise(u / 16, v / 16, 6);
            const float edge = std::min(std::min(u, w * s - u), std::min(v, 480 - v)) - wear;
            light *= std::min(1.0f, std::max(0.12f, 0.12f + edge / 46));
            const uint32_t g = (uint32_t)std::min(60.0f, light);
            pixels[(size_t)y * w + x] = 0xFF000000u | (g * 92 / 100) << 16 | (g * 98 / 100) << 8 | g;
        }
    ChalkPicture scratches;
    scratches.resize(w, h);
    for (int i = 0; i < 46; i++) {
        const float x = chance(i * 5u + 900) * w, y = chance(i * 5u + 901) * h, a = chance(i * 5u + 902) * kPi, d = (12 + 90 * chance(i * 5u + 903)) / s;
        scratches.stroke({{x, y}, {x + cosf(a) * d / 2 + 3 / s, y + sinf(a) * d / 2}, {x + cosf(a) * d, y + sinf(a) * d}}, 1.1f / s, {120, 118, 110},
                         0.10f + 0.2f * chance(i * 5u + 904), i);
    }
    for (size_t i = 0; i < pixels.size(); i++) {
        const uint32_t a = scratches.pixels[i] >> 24;
        if (!a)
            continue;
        uint32_t out = 0xFF000000u;
        for (int shift = 0; shift < 24; shift += 8)
            out |= ((pixels[i] >> shift & 255) * (255 - a) + (scratches.pixels[i] >> shift & 255) * a) / 255 << shift;
        pixels[i] = out;
    }
}

}  // namespace ror
