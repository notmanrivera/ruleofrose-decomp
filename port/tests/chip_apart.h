// See chip_apart.cpp.
#ifndef ROR_CHIP_APART_H
#define ROR_CHIP_APART_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <map>
#include <string>

extern bool g_chip_apart;       // a Vita: the library's functions for a draw do nothing. Elsewhere: nobody looks at the corners

inline uint64_t chip_corner(uint64_t h, const void *corner)     // 11 floats: GlVertex
{
    const uint8_t *p = (const uint8_t *)corner;
    for (int k = 0; k < 11; k++, p += 4) {
        uint32_t w;
        memcpy(&w, p, 4);
        h = (h ^ w) * 0x100000001B3ull;
    }
    return h ^ h >> 31;
}

struct ChipSeen {               // since the start; on a Vita nothing
    uint64_t sum = 0;           // all that was drawn, in order
    unsigned calls = 0, draws = 0, states = 0, scenes = 0, missing = 0;     // `states`: draws one after the other with the same are one
    uint64_t triangles = 0;     // the triangles of a game's draw, one after the other, whatever they are drawn with: chip_corner of each corner
    std::map<std::string, unsigned> by;
};
ChipSeen chip_seen();
void chip_list(FILE *to);       // a line for each state from now on; null: no more
// Each scene takes so many microseconds from now on, by a clock that only waiting moves; 0: none, as at the start. Not while one goes on.
struct ChipWaited { unsigned us, looks, late; };    // since then: how long, how often it was looked at, and how long the longest that was done waited to be seen
void chip_slow(unsigned each);
ChipWaited chip_waited();

#endif
