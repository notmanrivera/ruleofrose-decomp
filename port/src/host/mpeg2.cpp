#include "mpeg2.h"

#include <math.h>
#include <string.h>

#include <algorithm>
#include <atomic>

#ifdef __ARM_NEON
#include <arm_neon.h>
#endif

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

// By the first 8 of the next 16 bits, and by the other 8 where those do not settle it: two reads at most,
// from few places, for all 65536 would not stay in a small processor's cache.
const int kBits = 16;
class Vlc {
public:
    struct Entry { int16_t value; uint8_t length, more; };      // length 0: no such code; more: the table for the rest
    template <size_t N> explicit Vlc(const Code (&codes)[N]) : m_table(256)
    {
        for (const Code &c : codes) {
            const int n = (int)strlen(c.bits);
            uint32_t v = 0;
            for (const char *p = c.bits; *p; p++)
                v = v << 1 | (uint32_t)(*p - '0');
            v <<= kBits - n;
            size_t at = v >> 8, count = (size_t)1 << (n < 8 ? 8 - n : 0);
            if (n > 8) {
                if (!m_table[at].more) {
                    m_table[at].more = (uint8_t)(m_table.size() / 256);
                    m_table.resize(m_table.size() + 256);
                }
                at = 256 * (size_t)m_table[at].more + (v & 255);
                count = (size_t)1 << (kBits - n);
            }
            for (size_t k = 0; k < count; k++)
                m_table[at + k] = Entry{c.value, (uint8_t)n, 0};
        }
    }
    const Entry &operator[](uint32_t bits) const
    {
        const Entry &e = m_table[bits >> 8];
        return e.more ? m_table[256 * (size_t)e.more + (bits & 255)] : e;
    }
private:
    std::vector<Entry> m_table;
};
struct Tables {
    Vlc increment{kIncrement}, typeI{kTypeI}, typeP{kTypeP}, typeB{kTypeB}, pattern{kPattern}, motion{kMotion},
        dcLuma{kDcLuma}, dcChroma{kDcChroma}, coef0{kCoef0}, coef1{kCoef1};
    alignas(16) float cosine[8][8], by_u[8][8];     // [x][u], and [u][x]
    Tables()
    {
        for (int x = 0; x < 8; x++)
            for (int u = 0; u < 8; u++)
                by_u[u][x] = cosine[x][u] = (float)(cos((2 * x + 1) * u * 3.14159265358979323846 / 16) * (u ? 0.5 : 0.35355339059327373));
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
    Helper *const by = m_helper;
    *this = Mpeg2();
    m_helper = by;
}

void Mpeg2::feed(const uint8_t *data, size_t size)
{
    if (m_pos > 1 << 16) {
        m_buf.erase(m_buf.begin(), m_buf.begin() + m_pos);
        m_gone += m_pos;
        m_pos = 0;
    }
    m_buf.insert(m_buf.end(), data, data + size);
}

// The next n bits, 25 at most. After the unit come zeros (next).
inline uint32_t Mpeg2::Bits::peek(int n) const
{
    uint32_t v;
    const size_t at = bit >> 3;
    if (at > end)
        return 0;
    memcpy(&v, unit + at, 4);
    return __builtin_bswap32(v) << (bit & 7) >> (32 - n);
}

#define VLC(table, var)                                   \
    const Vlc::Entry var##_entry = t.table[bits.peek(kBits)];  \
    int var = var##_entry.value;                          \
    int var##_len = var##_entry.length;                   \
    bits.bit += var##_len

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
        m_needed = m_gone + end + (code == 0xB7 ? 0 : 4);
        // A picture ends at the first unit that is not one of its slices.
        const bool of_picture = (code >= 0x01 && code <= 0xAF) || code == 0xB5 || code == 0xB2;
        if (m_open && !of_picture) {
            m_pos = at;
            if (const Frame *f = endPicture())
                return f;
        }
        m_pos = end;
        const bool of_slice = code >= 0x01 && code <= 0xAF;
        if (!of_slice)
            slices();                   // they go by what was said before them
        const size_t size = end - at - 4, before = m_slices.empty() ? 0 : m_unit.size();
        m_unit.resize(before);
        m_unit.insert(m_unit.end(), m_buf.begin() + (long)at + 4, m_buf.begin() + (long)end);
        m_unit.resize(before + size + 8);
        Bits bits{m_unit.data() + before, size};
        if (code == 0xB3) {
            sequence(bits);
        } else if (code == 0xB5) {
            extension(bits);
        } else if (code == 0x00) {
            beginPicture(bits);
        } else if (of_slice) {
            if (m_open && m_helper)
                m_slices.push_back(Slice{before, size, code - 1});
            else if (m_open)
                slice(bits, code - 1);
        } else if (code == 0xB7 && m_held) {
            m_held = false;
            m_refs = 0;
            return &m_frame[m_new];
        }
    }
    return nullptr;
}

void Mpeg2::quantMatrix(Bits &bits, uint8_t *to)
{
    for (int i = 0; i < 64; i++)
        to[kZigzag[i]] = (uint8_t)bits(8);
}

void Mpeg2::sequence(Bits &bits)
{
    const int w = (int)bits(12), h = (int)bits(12);
    bits(8);                        // aspect and frame rate
    bits(18), bits(1), bits(10), bits(1);
    memcpy(m_intra, kIntra, 64);
    memset(m_inter, 16, 64);
    if (bits(1))
        quantMatrix(bits, m_intra);
    if (bits(1))
        quantMatrix(bits, m_inter);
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

void Mpeg2::extension(Bits &bits)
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
            quantMatrix(bits, m_intra);
        if (bits(1))
            quantMatrix(bits, m_inter);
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

void Mpeg2::beginPicture(Bits &bits)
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
    slices();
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

int Mpeg2::motion(Bits &bits, int f_code, int pred)
{
    const Tables &t = tables();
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
#ifdef __ARM_NEON
    // Rows of 16, or of 8: a mean of two rounds up, one of four by 2 / 4.
    for (int j = 0; j < size; j++, a += stride, o += stride) {
        uint8x16_t v;
        const auto row = [&](const uint8_t *p) { return size == 16 ? vld1q_u8(p) : vcombine_u8(vld1_u8(p), vdup_n_u8(0)); };
        if (right && down) {
            const uint8x16_t p = row(a), q = row(a + 1), r = row(a + down), s = row(a + down + 1);
            const uint16x8_t low = vaddq_u16(vaddl_u8(vget_low_u8(p), vget_low_u8(q)), vaddl_u8(vget_low_u8(r), vget_low_u8(s)));
            const uint16x8_t high = vaddq_u16(vaddl_u8(vget_high_u8(p), vget_high_u8(q)), vaddl_u8(vget_high_u8(r), vget_high_u8(s)));
            v = vcombine_u8(vrshrn_n_u16(low, 2), vrshrn_n_u16(high, 2));
        } else {
            v = row(a);
            if (right || down)
                v = vrhaddq_u8(v, row(a + right + down));
        }
        if (average)
            v = vrhaddq_u8(v, row(o));
        if (size == 16)
            vst1q_u8(o, v);
        else
            vst1_u8(o, vget_low_u8(v));
    }
    return;
#endif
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
// matrix and by `scale`.
bool Mpeg2::block(Bits &bits, int cc, Block &b, int scale, bool intra)
{
    int16_t *const out = b.coef;
    const uint8_t *matrix = intra ? m_intra : m_inter;
    const Tables &t = tables();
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
            bits.dc[cc] += d < 1 << (size - 1) ? d - (1 << size) + 1 : d;
        }
        out[0] = (int16_t)(bits.dc[cc] * (8 >> m_dcPrecision));
        sum = out[0];
        b.used[0] = 1;
        n = 1;
    }
    const Vlc &vlc = intra && m_intraVlc ? t.coef1 : t.coef0;
    for (bool first = !intra;; first = false) {
        int run, level;
        uint32_t at = bits.peek(kBits);
        if (first && at >> (kBits - 1)) {       // as the first one, "1s" is run 0, level 1
            bits.bit += 1;
            run = 0;
            level = bits(1) ? -1 : 1;
        } else {
            const Vlc::Entry e = vlc[at];
            if (!e.length)
                return false;
            bits.bit += e.length;
            const int v = e.value;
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
        b.used[at_coef >> 3] |= (uint8_t)(1 << (at_coef & 7));
        sum += f;
    }
    if (!(sum & 1)) {
        out[63] ^= 1;                           // mismatch control
        b.used[7] |= 128;
    }
    return true;
}

// The inverse transform, over the picture or in its place. Every sum is made in the same order on every
// processor, a rounding at each step, so the pictures are the same to the last bit; what is zero
// adds nothing, and most is.
void Mpeg2::addBlock(uint8_t *to, int stride, const Block &b, bool intra)
{
    const Tables &t = tables();
#ifdef __ARM_NEON
    float32x4_t mid[8][2];
    int rows[8], n = 0;
    for (int v = 0; v < 8; v++) {
        unsigned used = b.used[v];
        if (!used)
            continue;
        const int16_t *const f = b.coef + v * 8;
        int u = __builtin_ctz(used);
        float32x4_t left = vmulq_n_f32(vld1q_f32(t.by_u[u]), f[u]), right = vmulq_n_f32(vld1q_f32(t.by_u[u] + 4), f[u]);
        while (used &= used - 1) {
            u = __builtin_ctz(used);
            left = vmlaq_n_f32(left, vld1q_f32(t.by_u[u]), f[u]);
            right = vmlaq_n_f32(right, vld1q_f32(t.by_u[u] + 4), f[u]);
        }
        mid[n][0] = left;
        mid[n][1] = right;
        rows[n++] = v;
    }
    // To the nearest whole number, the even one of two: what is added leaves no room for more.
    const float32x4_t whole = vdupq_n_f32(12582912.0f);
    const int32x4_t back = vreinterpretq_s32_f32(whole);
    const uint8x8_t zero = vdup_n_u8(0);
    for (int y = 0; y < 8; y += 2, to += 2 * stride) {
        // Two rows of pixels at once: each sum has to wait for the one before.
        float32x4_t s0 = vmulq_n_f32(mid[0][0], t.cosine[y][rows[0]]), s1 = vmulq_n_f32(mid[0][1], t.cosine[y][rows[0]]);
        float32x4_t s2 = vmulq_n_f32(mid[0][0], t.cosine[y + 1][rows[0]]), s3 = vmulq_n_f32(mid[0][1], t.cosine[y + 1][rows[0]]);
        for (int k = 1; k < n; k++) {
            const float c = t.cosine[y][rows[k]], d = t.cosine[y + 1][rows[k]];
            s0 = vmlaq_n_f32(s0, mid[k][0], c);
            s1 = vmlaq_n_f32(s1, mid[k][1], c);
            s2 = vmlaq_n_f32(s2, mid[k][0], d);
            s3 = vmlaq_n_f32(s3, mid[k][1], d);
        }
        const auto words = [&](float32x4_t s) { return vqmovn_s32(vsubq_s32(vreinterpretq_s32_f32(vaddq_f32(s, whole)), back)); };
        const int16x8_t a = vcombine_s16(words(s0), words(s1)), c = vcombine_s16(words(s2), words(s3));
        const uint8x8_t under = intra ? zero : vld1_u8(to), below = intra ? zero : vld1_u8(to + stride);
        vst1_u8(to, vqmovun_s16(vqaddq_s16(a, vreinterpretq_s16_u16(vmovl_u8(under)))));
        vst1_u8(to + stride, vqmovun_s16(vqaddq_s16(c, vreinterpretq_s16_u16(vmovl_u8(below)))));
    }
#else
    float mid[64];
    int rows[8], n = 0;
    for (int v = 0; v < 8; v++) {
        unsigned used = b.used[v];
        if (!used)
            continue;
        const int16_t *const f = b.coef + v * 8;
        float *const s = mid + v * 8;
        std::fill(s, s + 8, 0.0f);
        for (; used; used &= used - 1) {
            const int u = __builtin_ctz(used);
            for (int x = 0; x < 8; x++)
                s[x] += t.by_u[u][x] * f[u];
        }
        rows[n++] = v;
    }
    for (int y = 0; y < 8; y++, to += stride) {
        float s[8] = {};
        for (int k = 0; k < n; k++)
            for (int x = 0; x < 8; x++)
                s[x] += t.cosine[y][rows[k]] * mid[rows[k] * 8 + x];
        for (int x = 0; x < 8; x++)
            to[x] = clamp8((int)lrintf(s[x]) + (intra ? 0 : to[x]));
    }
#endif
}

// The slices that wait, all of one picture. Each writes its own row of the picture alone and reads the pictures
// before it, which are done: so two threads take one row after the other, in any order.
void Mpeg2::slices()
{
    if (m_slices.empty())
        return;
    struct Work { Mpeg2 &of; std::atomic<int> next; } work{*this, {0}};
    m_helper->both([](void *on) {
        Work &w = *static_cast<Work *>(on);
        for (int row; (row = w.next.fetch_add(1, std::memory_order_relaxed)) < w.of.m_mbh;)
            for (const Slice &s : w.of.m_slices)
                if (s.row == row) {
                    Bits bits{w.of.m_unit.data() + s.at, s.size};
                    w.of.slice(bits, row);
                }
    }, &work);
    m_slices.clear();
}

void Mpeg2::slice(Bits &bits, int row)
{
    if (row >= m_mbh)
        return;
    const Tables &t = tables();
    auto scale_of = [this](uint32_t code) { return m_nonlinear ? kNonlinear[code] : (int)code * 2; };
    auto reset_dc = [&] { bits.dc[0] = bits.dc[1] = bits.dc[2] = 128 << m_dcPrecision; };
    int scale = scale_of(bits(5));
    if (bits.peek(1)) {                              // intra_slice and reserved bits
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
    while (bits.bit + 7 < bits.end * 8 && bits.peek(23)) {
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
            VLC(typeI, type);
            flags = type_len ? type : -1;
        } else if (m_type == 2) {
            VLC(typeP, type);
            flags = type_len ? type : -1;
        } else {
            VLC(typeB, type);
            flags = type_len ? type : -1;
        }
        if (flags < 0)
            return;
        if (flags & QUANT)
            scale = scale_of(bits(5));
        const bool intra = flags & INTRA;
        for (int s = 0; s < 2; s++)
            if (flags & (s ? BACK : FORW))
                for (int i = 0; i < 2; i++)
                    mv[s][i] = motion(bits, m_fcode[s][i], mv[s][i]);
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
            Block coef = {};
            const int cc = i < 4 ? 0 : i - 3;
            if (!block(bits, cc, coef, scale, intra))
                return;
            if (cc)
                addBlock(frame.plane[cc].data() + row * 8 * (stride / 2) + x * 8, stride / 2, coef, intra);
            else
                addBlock(frame.plane[0].data() + (row * 16 + (i >> 1) * 8) * stride + x * 16 + (i & 1) * 8, stride, coef,
                         intra);
        }
    }
}

void Mpeg2::rgb(const Frame &f, uint32_t *out) const
{
    if (!m_helper)
        return columns(f, out, 0, m_mbw);
    struct Work { const Mpeg2 &of; const Frame &f; uint32_t *out; std::atomic<int> next; } work{*this, f, out, {0}};
    m_helper->both([](void *on) {
        Work &w = *static_cast<Work *>(on);
        for (int k; (k = w.next.fetch_add(1, std::memory_order_relaxed)) < w.of.m_mbw;)
            w.of.columns(w.f, w.out, k, k + 1);
    }, &work);
}

// Those from `first` up to `last`, each of 16 pixels; `out` is where the picture begins.
void Mpeg2::columns(const Frame &f, uint32_t *out, int first, int last) const
{
    const int w = m_mbw * 16, h = m_mbh * 16;
    out += (size_t)first * 16 * (size_t)h;
#ifdef __ARM_NEON
    // The sums below, with what is a multiple of 256 taken out first: the rest has room in 16 bits.
    const int16x4_t by = {42, 153, 48, -100}, few = {2, 4, 0, 0};
    const int16x8_t half = vdupq_n_s16(128);
    const uint8x8_t black = vdup_n_u8(16), grey = vdup_n_u8(128);
    for (int left = first * 16; left < last * 16; left += 16) {
        const uint8_t *py = f.plane[0].data() + left, *pb = f.plane[1].data() + left / 2, *pr = f.plane[2].data() + left / 2;
        for (int y = 0; y < h; y += 2, py += 2 * w, pb += w / 2, pr += w / 2, out += 32) {
            const int16x8_t b = vreinterpretq_s16_u16(vsubl_u8(vld1_u8(pb), grey)), r = vreinterpretq_s16_u16(vsubl_u8(vld1_u8(pr), grey));
            const int16x8_t r2 = vmlaq_lane_s16(half, r, by, 1), g2 = vmlaq_lane_s16(vmlaq_lane_s16(half, r, by, 2), b, by, 3), b2 = vmlaq_lane_s16(half, b, few, 1);
            for (int k = 0; k < 2; k++) {
                const auto two = [&](int16x8_t v) { const int16x4_t n = k ? vget_high_s16(v) : vget_low_s16(v); const int16x4x2_t z = vzip_s16(n, n); return vcombine_s16(z.val[0], z.val[1]); };
                const int16x8_t red = two(r), blue = two(b), red2 = two(r2), green2 = two(g2), blue2 = two(b2);
                for (int row = 0; row < 2; row++) {
                    const int16x8_t l = vreinterpretq_s16_u16(vsubl_u8(vld1_u8(py + row * w + 8 * k), black)), l2 = vmulq_lane_s16(l, by, 0);
                    uint8x8x4_t pixels;
                    pixels.val[0] = vqmovun_s16(vsraq_n_s16(vaddq_s16(l, red), vaddq_s16(l2, red2), 8));
                    pixels.val[1] = vqmovun_s16(vsraq_n_s16(vsubq_s16(l, red), vaddq_s16(l2, green2), 8));
                    pixels.val[2] = vqmovun_s16(vsraq_n_s16(vmlaq_lane_s16(l, blue, few, 0), vaddq_s16(l2, blue2), 8));
                    pixels.val[3] = grey;
                    vst4_u8((uint8_t *)(out + 16 * row + 8 * k), pixels);
                }
            }
        }
    }
#else
    for (int left = first * 16; left < last * 16; left += 16)
        for (int y = 0; y < h; y++, out += 16) {
            const uint8_t *const py = f.plane[0].data() + y * w + left;
            const uint8_t *const pb = f.plane[1].data() + (y / 2) * (w / 2) + left / 2;
            const uint8_t *const pr = f.plane[2].data() + (y / 2) * (w / 2) + left / 2;
            for (int x = 0; x < 16; x++) {
                const int l = 298 * (py[x] - 16) + 128, b = pb[x / 2] - 128, r = pr[x / 2] - 128;
                const auto c = [](int v) { return (uint32_t)(v < 0 ? 0 : v > 0xFFFF ? 255 : v >> 8); };
                out[x] = c(l + 409 * r) | c(l - 100 * b - 208 * r) << 8 | c(l + 516 * b) << 16 | 0x80000000u;
            }
        }
#endif
}

}  // namespace ror
