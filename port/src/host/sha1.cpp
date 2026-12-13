#include "sha1.h"

#include <string.h>

namespace ror {

static uint32_t rol(uint32_t x, int n) { return (x << n) | (x >> (32 - n)); }

std::string sha1_hex(const void *data, size_t size)
{
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    const uint8_t *p = (const uint8_t *)data;
    uint64_t bits = (uint64_t)size * 8;
    size_t total = ((size + 8) / 64 + 1) * 64;
    for (size_t off = 0; off < total; off += 64) {
        uint8_t blk[64];
        for (int i = 0; i < 64; i++) {
            size_t k = off + i;
            if (k < size) blk[i] = p[k];
            else if (k == size) blk[i] = 0x80;
            else if (k >= total - 8) blk[i] = (uint8_t)(bits >> (8 * (total - 1 - k)));
            else blk[i] = 0;
        }
        uint32_t w[80];
        for (int i = 0; i < 16; i++)
            w[i] = (uint32_t)blk[4 * i] << 24 | blk[4 * i + 1] << 16 | blk[4 * i + 2] << 8 | blk[4 * i + 3];
        for (int i = 16; i < 80; i++)
            w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++) {
            uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6; }
            uint32_t t = rol(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    static const char hex[] = "0123456789abcdef";
    std::string s;
    for (int i = 0; i < 5; i++)
        for (int j = 7; j >= 0; j--)
            s += hex[(h[i] >> (4 * j)) & 15];
    return s;
}

}  // namespace ror
