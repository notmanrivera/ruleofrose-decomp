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

    // Somebody who has a second thread: calls `part` on this one, and on the other at the same time if it is free,
    // and is back when neither is in it. The two share the work out among them.
    struct Helper {
        virtual void both(void (*part)(void *), void *on) = 0;
    };
    void help(Helper *by) { m_helper = by; }    // null: all on this thread; the pictures are the same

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
    struct Bits {                       // a unit being read, with zeros after it
        const uint8_t *unit;
        size_t end;                     // its size, in bytes
        size_t bit = 0;                 // where in it
        int dc[3] = {};                 // of a slice: the last blocks'
        uint32_t peek(int n) const;
        uint32_t operator()(int n) { uint32_t v = peek(n); bit += n; return v; }
    };
    struct Slice { size_t at, size; int row; };

    bool startCode(size_t from, size_t &at) const;
    void sequence(Bits &bits);
    void extension(Bits &bits);
    static void quantMatrix(Bits &bits, uint8_t *to);
    void beginPicture(Bits &bits);
    const Frame *endPicture();
    void slice(Bits &bits, int row);
    void slices();
    struct Block {
        alignas(16) int16_t coef[64];
        uint8_t used[8];                // the places of each row that are not zero, or may not be
    };
    bool block(Bits &bits, int cc, Block &out, int scale, bool intra);
    static int motion(Bits &bits, int f_code, int pred);
    void predict(int mbx, int mby, int flags, const int mv[2][2]);
    void addBlock(uint8_t *to, int stride, const Block &b, bool intra);

    void columns(const Frame &f, uint32_t *out, int first, int last) const;

    Helper *m_helper = nullptr;
    std::vector<uint8_t> m_buf, m_unit;     // the unit being read; with a helper also the picture's slices, until there are all
    std::vector<Slice> m_slices;            // those
    size_t m_pos = 0;           // of the next start code in m_buf
    uint64_t m_gone = 0, m_needed = 0;      // bytes that were in m_buf before
    int m_width = 0, m_height = 0, m_mbw = 0, m_mbh = 0;
    uint8_t m_intra[64], m_inter[64];
    int m_type = 0, m_fcode[2][2] = {}, m_dcPrecision = 0;
    bool m_nonlinear = false, m_altScan = false, m_intraVlc = false;
    bool m_open = false, m_held = false;
    int m_cur = 0, m_old = 1, m_new = 2, m_refs = 0;
    Frame m_frame[3];           // two references and one B picture
    const char *m_error = nullptr;
};

}  // namespace ror
#endif
