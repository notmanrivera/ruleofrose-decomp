#include "mpeg2.h"

#include <math.h>
#include <string.h>

#include <algorithm>

namespace ror {

namespace {

// The variable-length codes, as the standard prints them. Each table becomes
// a lookup by the next kBits bits.
struct Code { const char *bits; int16_t value; };

const Code kIncrement[] = {
    {"1", 1}, {"011", 2}, {"010", 3}, {"0011", 4}, {"0010", 5}, {"00011", 6}, {"00010", 7},
    {"0000111", 8}, {"0000110", 9}, {"00001011", 10}, {"00001010", 11}, {"00001001", 12},
    {"00001000", 13}, {"00000111", 14}, {"00000110", 15}, {"0000010111", 16}, {"0000010110", 17},
    {"0000010101", 18}, {"0000010100", 19}, {"0000010011", 20}, {"0000010010", 21},
    {"00000100011", 22}, {"00000100010", 23}, {"00000100001", 24}, {"00000100000", 25},
    {"00000011111", 26}, {"00000011110", 27}, {"00000011101", 28}, {"00000011100", 29},
    {"00000011011", 30}, {"00000011010", 31}, {"00000011001", 32}, {"00000011000", 33},
    {"00000001000", 34 /* escape */},
};
// intra 1, pattern 2, backward 4, forward 8, quant 16
const Code kTypeI[] = {{"1", 1}, {"01", 17}};
const Code kTypeP[] = {{"1", 10}, {"01", 2}, {"001", 8}, {"00011", 1}, {"00010", 26}, {"00001", 18}, {"000001", 17}};
const Code kTypeB[] = {
    {"10", 12}, {"11", 14}, {"010", 4}, {"011", 6}, {"0010", 8}, {"0011", 10}, {"00011", 1},
    {"00010", 30}, {"000011", 26}, {"000010", 22}, {"000001", 17},
};
const Code kPattern[] = {
    {"111", 60}, {"1101", 4}, {"1100", 8}, {"1011", 16}, {"1010", 32}, {"10011", 12}, {"10010", 48},
    {"10001", 20}, {"10000", 40}, {"01111", 28}, {"01110", 44}, {"01101", 52}, {"01100", 56},
    {"01011", 1}, {"01010", 61}, {"01001", 2}, {"01000", 62}, {"001111", 24}, {"001110", 36},
    {"001101", 3}, {"001100", 63}, {"0010111", 5}, {"0010110", 9}, {"0010101", 17}, {"0010100", 33},
    {"0010011", 6}, {"0010010", 10}, {"0010001", 18}, {"0010000", 34}, {"00011111", 7},
    {"00011110", 11}, {"00011101", 19}, {"00011100", 35}, {"00011011", 13}, {"00011010", 49},
    {"00011001", 21}, {"00011000", 41}, {"00010111", 14}, {"00010110", 50}, {"00010101", 22},
    {"00010100", 42}, {"00010011", 15}, {"00010010", 51}, {"00010001", 23}, {"00010000", 43},
    {"00001111", 25}, {"00001110", 37}, {"00001101", 26}, {"00001100", 38}, {"00001011", 29},
    {"00001010", 45}, {"00001001", 53}, {"00001000", 57}, {"00000111", 30}, {"00000110", 46},
    {"00000101", 54}, {"00000100", 58}, {"000000111", 31}, {"000000110", 47}, {"000000101", 55},
    {"000000100", 59}, {"000000011", 27}, {"000000010", 39}, {"000000001", 0},
};
const Code kMotion[] = {
    {"1", 0}, {"01", 1}, {"001", 2}, {"0001", 3}, {"000011", 4}, {"0000101", 5}, {"0000100", 6},
    {"0000011", 7}, {"000001011", 8}, {"000001010", 9}, {"000001001", 10}, {"0000010001", 11},
    {"0000010000", 12}, {"0000001111", 13}, {"0000001110", 14}, {"0000001101", 15}, {"0000001100", 16},
};
const Code kDcLuma[] = {
    {"100", 0}, {"00", 1}, {"01", 2}, {"101", 3}, {"110", 4}, {"1110", 5}, {"11110", 6}, {"111110", 7},
    {"1111110", 8}, {"11111110", 9}, {"111111110", 10}, {"111111111", 11},
};
const Code kDcChroma[] = {
    {"00", 0}, {"01", 1}, {"10", 2}, {"110", 3}, {"1110", 4}, {"11110", 5}, {"111110", 6},
    {"1111110", 7}, {"11111110", 8}, {"111111110", 9}, {"1111111110", 10}, {"1111111111", 11},
};
#define RL(run, level) (int16_t)((run) << 8 | (level))
const int16_t EOB = 0x7F00, ESC = 0x7F01;
// Codes that both coefficient tables have.
#define COMMON_COEFS \
    {"000001", ESC}, \
    {"000000011100", RL(3, 3)}, {"000000010010", RL(4, 3)}, {"000000011110", RL(6, 2)}, \
    {"000000010101", RL(7, 2)}, {"000000010001", RL(8, 2)}, {"000000011111", RL(17, 1)}, \
    {"000000011010", RL(18, 1)}, {"000000011001", RL(19, 1)}, {"000000010111", RL(20, 1)}, \
    {"000000010110", RL(21, 1)}, {"0000000010110", RL(1, 6)}, {"0000000010101", RL(1, 7)}, \
    {"0000000010100", RL(2, 5)}, {"0000000010011", RL(3, 4)}, {"0000000010010", RL(5, 3)}, \
    {"0000000010001", RL(9, 2)}, {"0000000010000", RL(10, 2)}, {"0000000011111", RL(22, 1)}, \
    {"0000000011110", RL(23, 1)}, {"0000000011101", RL(24, 1)}, {"0000000011100", RL(25, 1)}, \
    {"0000000011011", RL(26, 1)}, {"00000000011111", RL(0, 16)}, {"00000000011110", RL(0, 17)}, \
    {"00000000011101", RL(0, 18)}, {"00000000011100", RL(0, 19)}, {"00000000011011", RL(0, 20)}, \
    {"00000000011010", RL(0, 21)}, {"00000000011001", RL(0, 22)}, {"00000000011000", RL(0, 23)}, \
    {"00000000010111", RL(0, 24)}, {"00000000010110", RL(0, 25)}, {"00000000010101", RL(0, 26)}, \
    {"00000000010100", RL(0, 27)}, {"00000000010011", RL(0, 28)}, {"00000000010010", RL(0, 29)}, \
    {"00000000010001", RL(0, 30)}, {"00000000010000", RL(0, 31)}, {"000000000011000", RL(0, 32)}, \
    {"000000000010111", RL(0, 33)}, {"000000000010110", RL(0, 34)}, {"000000000010101", RL(0, 35)}, \
    {"000000000010100", RL(0, 36)}, {"000000000010011", RL(0, 37)}, {"000000000010010", RL(0, 38)}, \
    {"000000000010001", RL(0, 39)}, {"000000000010000", RL(0, 40)}, {"000000000011111", RL(1, 8)}, \
    {"000000000011110", RL(1, 9)}, {"000000000011101", RL(1, 10)}, {"000000000011100", RL(1, 11)}, \
    {"000000000011011", RL(1, 12)}, {"000000000011010", RL(1, 13)}, {"000000000011001", RL(1, 14)}, \
    {"0000000000010011", RL(1, 15)}, {"0000000000010010", RL(1, 16)}, {"0000000000010001", RL(1, 17)}, \
    {"0000000000010000", RL(1, 18)}, {"0000000000010100", RL(6, 3)}, {"0000000000011010", RL(11, 2)}, \
    {"0000000000011001", RL(12, 2)}, {"0000000000011000", RL(13, 2)}, {"0000000000010111", RL(14, 2)}, \
    {"0000000000010110", RL(15, 2)}, {"0000000000010101", RL(16, 2)}, {"0000000000011111", RL(27, 1)}, \
    {"0000000000011110", RL(28, 1)}, {"0000000000011101", RL(29, 1)}, {"0000000000011100", RL(30, 1)}, \
    {"0000000000011011", RL(31, 1)}
const Code kCoef0[] = {
    {"10", EOB}, {"11", RL(0, 1)}, {"011", RL(1, 1)}, {"0100", RL(0, 2)}, {"0101", RL(2, 1)},
    {"00101", RL(0, 3)}, {"00111", RL(3, 1)}, {"00110", RL(4, 1)}, {"000110", RL(1, 2)},
    {"000111", RL(5, 1)}, {"000101", RL(6, 1)}, {"000100", RL(7, 1)}, {"0000110", RL(0, 4)},
    {"0000100", RL(2, 2)}, {"0000111", RL(8, 1)}, {"0000101", RL(9, 1)}, {"00100110", RL(0, 5)},
    {"00100001", RL(0, 6)}, {"00100101", RL(1, 3)}, {"00100100", RL(3, 2)}, {"00100111", RL(10, 1)},
    {"00100011", RL(11, 1)}, {"00100010", RL(12, 1)}, {"00100000", RL(13, 1)}, {"0000001010", RL(0, 7)},
    {"0000001100", RL(1, 4)}, {"0000001011", RL(2, 3)}, {"0000001111", RL(4, 2)}, {"0000001001", RL(5, 2)},
    {"0000001110", RL(14, 1)}, {"0000001101", RL(15, 1)}, {"0000001000", RL(16, 1)},
    {"000000011101", RL(0, 8)}, {"000000011000", RL(0, 9)}, {"000000010011", RL(0, 10)},
    {"000000010000", RL(0, 11)}, {"000000011011", RL(1, 5)}, {"000000010100", RL(2, 4)},
    {"0000000011010", RL(0, 12)}, {"0000000011001", RL(0, 13)}, {"0000000011000", RL(0, 14)},
    {"0000000010111", RL(0, 15)}, COMMON_COEFS,
};
const Code kCoef1[] = {
    {"0110", EOB}, {"10", RL(0, 1)}, {"010", RL(1, 1)}, {"110", RL(0, 2)}, {"00101", RL(2, 1)},
    {"0111", RL(0, 3)}, {"00111", RL(3, 1)}, {"000110", RL(4, 1)}, {"00110", RL(1, 2)},
    {"000111", RL(5, 1)}, {"0000110", RL(6, 1)}, {"0000100", RL(7, 1)}, {"11100", RL(0, 4)},
    {"0000111", RL(2, 2)}, {"0000101", RL(8, 1)}, {"1111000", RL(9, 1)}, {"11101", RL(0, 5)},
    {"000101", RL(0, 6)}, {"1111001", RL(1, 3)}, {"00100110", RL(3, 2)}, {"1111010", RL(10, 1)},
    {"00100001", RL(11, 1)}, {"00100101", RL(12, 1)}, {"00100100", RL(13, 1)}, {"000100", RL(0, 7)},
    {"00100111", RL(1, 4)}, {"11111100", RL(2, 3)}, {"11111101", RL(4, 2)}, {"000000100", RL(5, 2)},
    {"000000101", RL(14, 1)}, {"000000111", RL(15, 1)}, {"0000001101", RL(16, 1)}, {"1111011", RL(0, 8)},
    {"1111100", RL(0, 9)}, {"00100011", RL(0, 10)}, {"00100010", RL(0, 11)}, {"00100000", RL(1, 5)},
    {"0000001100", RL(2, 4)}, {"11111010", RL(0, 12)}, {"11111011", RL(0, 13)}, {"11111110", RL(0, 14)},
    {"11111111", RL(0, 15)}, COMMON_COEFS,
};

const int kBits = 16;
struct Vlc {
    std::vector<int16_t> value;
    std::vector<uint8_t> length;    // 0: no such code
    template <size_t N> explicit Vlc(const Code (&codes)[N]) : value(1 << kBits), length(1 << kBits)
    {
        for (const Code &c : codes) {
            int n = (int)strlen(c.bits);
            uint32_t v = 0;
            for (const char *p = c.bits; *p; p++)
                v = v << 1 | (*p - '0');
            for (uint32_t i = 0; i < 1u << (kBits - n); i++) {
                value[v << (kBits - n) | i] = c.value;
                length[v << (kBits - n) | i] = (uint8_t)n;
            }
        }
    }
};
struct Tables {
    Vlc increment{kIncrement}, typeI{kTypeI}, typeP{kTypeP}, typeB{kTypeB}, pattern{kPattern}, motion{kMotion},
        dcLuma{kDcLuma}, dcChroma{kDcChroma}, coef0{kCoef0}, coef1{kCoef1};
    float cosine[8][8];
    Tables()
    {
        for (int x = 0; x < 8; x++)
            for (int u = 0; u < 8; u++)
                cosine[x][u] = (float)(cos((2 * x + 1) * u * 3.14159265358979323846 / 16) * (u ? 0.5 : 0.35355339059327373));
    }
};
const Tables &tables()
{
    static const Tables t;
    return t;
}

const uint8_t kZigzag[64] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48,
    41, 34, 27, 20, 13, 6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23,
    30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};
const uint8_t kIntra[64] = {
    8,  16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37, 19, 22, 26, 27, 29, 34,
    34, 38, 22, 22, 26, 27, 29, 34, 37, 40, 22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32,
    35, 40, 48, 58, 26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83};
const uint8_t kNonlinear[32] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  10, 12, 14, 16, 18, 20,  22,
                                24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104, 112};

inline uint8_t clamp8(int v) { return v < 0 ? 0 : v > 255 ? 255 : (uint8_t)v; }

}  // namespace

void Mpeg2::reset()
{
    *this = Mpeg2();
}

void Mpeg2::feed(const uint8_t *data, size_t size)
{
    if (m_pos > 1 << 16) {
        m_buf.erase(m_buf.begin(), m_buf.begin() + m_pos);
        m_pos = 0;
    }
    m_buf.insert(m_buf.end(), data, data + size);
}

uint32_t Mpeg2::peek(int n)
{
    uint64_t v = 0;
    size_t at = m_bit >> 3;
    for (int i = 0; i < 5; i++)
        v = v << 8 | (at + i < m_end ? m_buf[at + i] : 0);
    return (uint32_t)(v >> (40 - (m_bit & 7) - n)) & (uint32_t)((1ull << n) - 1);
}

#define VLC(table, var)                             \
    uint32_t var##_at = peek(kBits);                \
    int var = tables().table.value[var##_at];       \
    int var##_len = tables().table.length[var##_at]; \
    m_bit += var##_len

bool Mpeg2::startCode(size_t from, size_t &at) const
{
    for (size_t i = from; i + 3 < m_buf.size(); i++)
        if (!m_buf[i] && !m_buf[i + 1] && m_buf[i + 2] == 1) {
            at = i;
            return true;
        }
    return false;
}

const Mpeg2::Frame *Mpeg2::next()
{
    size_t at, end;
    while (!m_error && startCode(m_pos, at)) {
        const int code = m_buf[at + 3];
        // The unit ends where the next one starts; the sequence end has no body.
        if (code == 0xB7)
            end = at + 4;
        else if (!startCode(at + 4, end))
            break;
        // A picture ends at the first unit that is not one of its slices.
        const bool of_picture = (code >= 0x01 && code <= 0xAF) || code == 0xB5 || code == 0xB2;
        if (m_open && !of_picture) {
            m_pos = at;
            if (const Frame *f = endPicture())
                return f;
        }
        m_pos = end;
        m_bit = (at + 4) * 8;
        m_end = end;
        if (code == 0xB3) {
            sequence();
        } else if (code == 0xB5) {
            extension();
        } else if (code == 0x00) {
            beginPicture();
        } else if (code >= 0x01 && code <= 0xAF) {
            if (m_open)
                slice(code - 1);
        } else if (code == 0xB7 && m_held) {
            m_held = false;
            m_refs = 0;
            return &m_frame[m_new];
        }
    }
    return nullptr;
}

void Mpeg2::quantMatrix(uint8_t *to)
{
    for (int i = 0; i < 64; i++)
        to[kZigzag[i]] = (uint8_t)bits(8);
}

void Mpeg2::sequence()
{
    const int w = (int)bits(12), h = (int)bits(12);
    bits(8);                        // aspect and frame rate
    bits(18), bits(1), bits(10), bits(1);
    memcpy(m_intra, kIntra, 64);
    memset(m_inter, 16, 64);
    if (bits(1))
        quantMatrix(m_intra);
    if (bits(1))
        quantMatrix(m_inter);
    if (w == m_width && h == m_height)
        return;
    if (!w || !h || w > 1920 || h > 1152) {
        m_error = "bad picture size";
        return;
    }
    m_width = w, m_height = h, m_mbw = (w + 15) / 16, m_mbh = (h + 15) / 16;
    for (Frame &f : m_frame)
        for (int i = 0; i < 3; i++)
            f.plane[i].assign(m_mbw * m_mbh * (i ? 64 : 256), i ? 128 : 16);
    m_refs = 0;
    m_held = m_open = false;
}

void Mpeg2::extension()
{
    switch (bits(4)) {
    case 1:                         // sequence
        bits(8);                    // profile and level
        bits(1);                    // progressive_sequence
        if (bits(2) != 1)
            m_error = "not 4:2:0";
        break;
    case 3:                         // quantiser matrices
        if (bits(1))
            quantMatrix(m_intra);
        if (bits(1))
            quantMatrix(m_inter);
        break;
    case 8: {                       // picture coding
        for (int i = 0; i < 4; i++)
            m_fcode[i >> 1][i & 1] = (int)bits(4);
        m_dcPrecision = (int)bits(2);
        const uint32_t structure = bits(2);
        bits(1);                    // top_field_first
        const uint32_t frame_only = bits(1), concealment = bits(1);
        m_nonlinear = bits(1);
        m_intraVlc = bits(1);
        m_altScan = bits(1);
        if (structure != 3 || !frame_only || concealment || m_altScan)
            m_error = "interlaced coding, concealment vectors or the alternate scan";
        break;
    }
    }
}

void Mpeg2::beginPicture()
{
    bits(10);                       // temporal_reference
    m_type = (int)bits(3);
    if (!m_width)
        return;
    // A P picture needs one reference and a B picture two (after a cut).
    if (m_type < 1 || m_type > 3 || m_refs < m_type - 1)
        return;
    m_open = true;
}

const Mpeg2::Frame *Mpeg2::endPicture()
{
    m_open = false;
    if (m_type == 3)
        return &m_frame[m_cur];
    // A reference is shown when the next one arrives.
    std::swap(m_old, m_new);        // m_old: the last one
    std::swap(m_new, m_cur);        // m_new: this one; m_cur: free
    if (m_refs < 2)
        m_refs++;
    const bool show = m_held;
    m_held = true;
    return show ? &m_frame[m_old] : nullptr;
}

int Mpeg2::motion(int f_code, int pred)
{
    VLC(motion, code);
    if (!code)
        return pred;
    const bool negative = bits(1);
    const int r = f_code - 1, f = 1 << r;
    int delta = r > 0 ? (code - 1) * f + (int)bits(r) + 1 : code;
    int v = pred + (negative ? -delta : delta);
    if (v < -16 * f)
        v += 32 * f;
    else if (v >= 16 * f)
        v -= 32 * f;
    return v;
}

static void copyPart(uint8_t *to, const uint8_t *from, int stride, int w, int h, int x, int y, int size, int mvx,
                     int mvy, bool average)
{
    // The vectors of a valid stream stay inside the picture.
    const int fx = std::min(std::max(x + (mvx >> 1), 0), w - size - (mvx & 1));
    const int fy = std::min(std::max(y + (mvy >> 1), 0), h - size - (mvy & 1));
    const uint8_t *a = from + fy * stride + fx;
    const int right = mvx & 1, down = mvy & 1 ? stride : 0;
    uint8_t *o = to + y * stride + x;
    for (int j = 0; j < size; j++, a += stride, o += stride)
        for (int i = 0; i < size; i++) {
            const uint8_t *p = a + i;
            int v = right && down ? (p[0] + p[1] + p[down] + p[down + 1] + 2) >> 2
                    : right || down ? (p[0] + p[right + down] + 1) >> 1
                                    : p[0];
            o[i] = (uint8_t)(average ? (o[i] + v + 1) >> 1 : v);
        }
}

void Mpeg2::predict(int mbx, int mby, int flags, const int mv[2][2])
{
    bool average = false;
    for (int s = 0; s < 2; s++) {
        if (!(flags & (s ? BACK : FORW)))
            continue;
        // m_old and m_new are the last two references: a P picture takes the newest.
        const Frame &from = m_frame[m_type == 3 && !s ? m_old : m_new];
        Frame &to = m_frame[m_cur];
        const int x = mv[s][0], y = mv[s][1], w = m_mbw * 16, h = m_mbh * 16;
        copyPart(to.plane[0].data(), from.plane[0].data(), w, w, h, mbx * 16, mby * 16, 16, x, y, average);
        for (int c = 1; c < 3; c++)
            copyPart(to.plane[c].data(), from.plane[c].data(), w / 2, w / 2, h / 2, mbx * 8, mby * 8, 8, x / 2, y / 2,
                     average);
        average = true;
    }
}

// Reads one block's coefficients, already multiplied by their quantiser
// matrix and scale's caller-side factor (see slice).
bool Mpeg2::block(int cc, int16_t *out, bool intra)
{
    const uint8_t *matrix = intra ? m_intra : m_inter;
    const int scale = out[64];
    int n = 0, sum = 0;
    if (intra) {
        int size;
        if (cc) {
            VLC(dcChroma, s);
            size = s;
        } else {
            VLC(dcLuma, s);
            size = s;
        }
        if (size) {
            int d = (int)bits(size);
            m_dc[cc] += d < 1 << (size - 1) ? d - (1 << size) + 1 : d;
        }
        out[0] = (int16_t)(m_dc[cc] * (8 >> m_dcPrecision));
        sum = out[0];
        n = 1;
    }
    const Vlc &vlc = intra && m_intraVlc ? tables().coef1 : tables().coef0;
    for (bool first = !intra;; first = false) {
        int run, level;
        uint32_t at = peek(kBits);
        if (first && at >> (kBits - 1)) {       // as the first one, "1s" is run 0, level 1
            m_bit += 1;
            run = 0;
            level = bits(1) ? -1 : 1;
        } else {
            if (!vlc.length[at])
                return false;
            m_bit += vlc.length[at];
            const int v = vlc.value[at];
            if (v == EOB)
                break;
            if (v == ESC) {
                run = (int)bits(6);
                level = (int)bits(12);
                if (level & 0x800)
                    level -= 0x1000;
            } else {
                run = v >> 8;
                level = bits(1) ? -(v & 0xFF) : v & 0xFF;
            }
        }
        n += run;
        if (n > 63)
            return false;
        const int at_coef = kZigzag[n++];
        int f = 2 * level;
        if (!intra)
            f += level < 0 ? -1 : 1;
        f = f * matrix[at_coef] * scale / 32;
        f = f < -2048 ? -2048 : f > 2047 ? 2047 : f;
        out[at_coef] = (int16_t)f;
        sum += f;
    }
    if (!(sum & 1))
        out[63] ^= 1;                           // mismatch control
    return true;
}

void Mpeg2::addBlock(uint8_t *to, int stride, int16_t *coef, bool intra)
{
    const auto &c = tables().cosine;
    float mid[64];
    for (int v = 0; v < 8; v++) {               // rows of coefficients; most are empty
        const int16_t *f = coef + v * 8;
        int last = 7;
        while (last >= 0 && !f[last])
            last--;
        for (int x = 0; x < 8; x++) {
            float s = 0;
            for (int u = 0; u <= last; u++)
                s += c[x][u] * f[u];
            mid[v * 8 + x] = s;
        }
    }
    for (int y = 0; y < 8; y++, to += stride)
        for (int x = 0; x < 8; x++) {
            float s = 0;
            for (int v = 0; v < 8; v++)
                s += c[y][v] * mid[v * 8 + x];
            to[x] = clamp8((int)lrintf(s) + (intra ? 0 : to[x]));
        }
}

void Mpeg2::slice(int row)
{
    if (row >= m_mbh)
        return;
    auto scale_of = [this](uint32_t code) { return m_nonlinear ? kNonlinear[code] : (int)code * 2; };
    auto reset_dc = [this] { m_dc[0] = m_dc[1] = m_dc[2] = 128 << m_dcPrecision; };
    int scale = scale_of(bits(5));
    if (peek(1)) {                              // intra_slice and reserved bits
        bits(9);
        while (bits(1))
            bits(8);
    } else {
        bits(1);
    }
    int mv[2][2] = {{0, 0}, {0, 0}};
    int flags = 0, x = -1;
    reset_dc();
    Frame &frame = m_frame[m_cur];
    const int stride = m_mbw * 16;
    while (m_bit + 7 < m_end * 8 && peek(23)) {
        int step = 0;
        for (;;) {
            VLC(increment, inc);
            if (!inc_len)
                return;
            step += inc == 34 ? 33 : inc;
            if (inc != 34)
                break;
        }
        // Skipped macroblocks: P copies, B goes on as the one before.
        for (; step > 1; step--) {
            if (++x >= m_mbw)
                return;
            if (m_type != 3)
                memset(mv, 0, sizeof(mv));
            if (row * m_mbw + x > 0 || m_type != 1)
                predict(x, row, m_type == 3 ? flags : (int)FORW, mv);
            reset_dc();
        }
        if (++x >= m_mbw)
            return;
        if (m_type == 1) {
            VLC(typeI, t);
            flags = t_len ? t : -1;
        } else if (m_type == 2) {
            VLC(typeP, t);
            flags = t_len ? t : -1;
        } else {
            VLC(typeB, t);
            flags = t_len ? t : -1;
        }
        if (flags < 0)
            return;
        if (flags & QUANT)
            scale = scale_of(bits(5));
        const bool intra = flags & INTRA;
        for (int s = 0; s < 2; s++)
            if (flags & (s ? BACK : FORW))
                for (int i = 0; i < 2; i++)
                    mv[s][i] = motion(m_fcode[s][i], mv[s][i]);
        if (intra) {
            memset(mv, 0, sizeof(mv));
        } else {
            if (m_type == 2 && !(flags & FORW))
                memset(mv, 0, sizeof(mv));
            predict(x, row, m_type == 2 ? (int)FORW : flags, mv);
            reset_dc();
        }
        int pattern = intra ? 63 : 0;
        if (flags & PATTERN) {
            VLC(pattern, p);
            pattern = p;
        }
        for (int i = 0; i < 6; i++) {
            if (!(pattern & 32 >> i))
                continue;
            int16_t coef[65] = {};
            coef[64] = (int16_t)scale;
            const int cc = i < 4 ? 0 : i - 3;
            if (!block(cc, coef, intra))
                return;
            if (cc)
                addBlock(frame.plane[cc].data() + row * 8 * (stride / 2) + x * 8, stride / 2, coef, intra);
            else
                addBlock(frame.plane[0].data() + (row * 16 + (i >> 1) * 8) * stride + x * 16 + (i & 1) * 8, stride, coef,
                         intra);
        }
    }
}

}  // namespace ror
