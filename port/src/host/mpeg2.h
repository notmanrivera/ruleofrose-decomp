// A small MPEG-2 video decoder for the game's movies, written from ISO/IEC
// 13818-2. It takes what the disc has (progressive 4:2:0 frame pictures with
// frame prediction and frame DCT) and refuses anything else.
#ifndef ROR_MPEG2_H
#define ROR_MPEG2_H

#include <stddef.h>
#include <stdint.h>

#include <vector>

namespace ror {

class Mpeg2 {
public:
    struct Frame {
        std::vector<uint8_t> plane[3];  // Y, Cb, Cr
    };

    void reset();
    void feed(const uint8_t *data, size_t size);
    // Decodes up to the next picture in display order. Null: it needs more
    // data (or, after a sequence end, there is nothing left).
    const Frame *next();
    // How much of what was fed since the reset next() had to see for its last picture, or to find its error.
    uint64_t needed() const { return m_needed; }
    int width() const { return m_width; }    // 0 before the first sequence header
    int height() const { return m_height; }
    int strideY() const { return m_mbw * 16; }
    // As the PS2's IPU leaves it: 32-bit pixels, in columns of 16x16 blocks.
    void rgb(const Frame &f, uint32_t *out) const;
    const char *error() const { return m_error; }

private:
    enum { INTRA = 1, PATTERN = 2, BACK = 4, FORW = 8, QUANT = 16 };

    bool startCode(size_t from, size_t &at) const;
    void sequence();
    void extension();
    void quantMatrix(uint8_t *to);
    void beginPicture();
    const Frame *endPicture();
    void slice(int row);
    struct Block {
        alignas(16) int16_t coef[64];
        uint8_t used[8];                // the places of each row that are not zero, or may not be
    };
    bool block(int cc, Block &out, int scale, bool intra);
    int motion(int f_code, int pred);
    void predict(int mbx, int mby, int flags, const int mv[2][2]);
    void addBlock(uint8_t *to, int stride, const Block &b, bool intra);

    uint32_t peek(int n);
    uint32_t bits(int n) { uint32_t v = peek(n); m_bit += n; return v; }

    std::vector<uint8_t> m_buf, m_unit;     // the unit being read, with zeros after it
    size_t m_pos = 0;           // of the next start code in m_buf
    uint64_t m_gone = 0, m_needed = 0;      // bytes that were in m_buf before
    size_t m_bit = 0, m_end = 0;    // where in it, in bits; its size, in bytes
    int m_width = 0, m_height = 0, m_mbw = 0, m_mbh = 0;
    uint8_t m_intra[64], m_inter[64];
    int m_type = 0, m_fcode[2][2] = {}, m_dcPrecision = 0;
    bool m_nonlinear = false, m_altScan = false, m_intraVlc = false;
    bool m_open = false, m_held = false;
    int m_dc[3];
    int m_cur = 0, m_old = 1, m_new = 2, m_refs = 0;
    Frame m_frame[3];           // two references and one B picture
    const char *m_error = nullptr;
};

}  // namespace ror
#endif
