// The PS2's Graphics Synthesizer in software: 4 MB of memory with the GS's
// own pixel arrangement, its registers, and a rasterizer. It takes the GIF
// packets the game and the VU1 programs build (gif.cpp feeds it).
#ifndef ROR_GS_H
#define ROR_GS_H

#include <atomic>
#include <stdint.h>
#include <stdio.h>

#include <memory>
#include <vector>

namespace ror {

struct SentPicture;                                     // picture.h
typedef std::shared_ptr<const SentPicture> PictureRef;

void gs_reset();
void gs_write(int reg, uint64_t value);                 // a register, as A+D
// HWREG, count 64-bit words. `whole`: they are all of that picture, which need not be
// put in memory before somebody wants it there.
void gs_image(const uint64_t *data, uint32_t count, const PictureRef *whole = nullptr);
// All corners of a strip or a fan at once, for the graphics card: `loops` of `each` quadwords, ST, RGBAQ and XYZ2 or
// XYZF2 the last three of them, a FOG (or nothing) before. False: not with these, nothing is done.
bool gs_corners(const uint32_t *p, uint32_t loops, uint32_t each, bool fog_first, bool xyzf);
// The same from half the room: what a corner of such a packet says, without the bits that nobody reads.
struct SentCorner {
    float stq[3];
    uint32_t z;                                         // Z, or Z and F: the packet's third word
    uint16_t x, y, none, flags;                         // the lower halves of the packet's words
    uint32_t rgba, fog;                                 // the FOG before it, its last word
};
static_assert(sizeof(SentCorner) == 32, "two of NEON's registers");
bool gs_corners(const SentCorner *p, uint32_t loops, bool fog_first, bool xyzf);
void gs_set_q(float q);                                 // Q for the next packed RGBAQ
float gs_q();
// Local to host transfer: what the registers describe, tightly packed.
void gs_read_image(void *out, uint32_t size);
// What a display buffer (the privileged registers) shows, as RGBX rows.
struct GsPicture {
    uint64_t dispfb = 0, display = 0, smode2 = 0;   // in: the privileged registers
    bool ready = true;                              // gfx_picture_later's
    int width = 0, height = 0;
    std::vector<uint32_t> pixels;
    // With the graphics card drawing: which of the four images shared with the
    // window to use (-1: `pixels` in any case), and the one used (0: none).
    bool wide = false;                              // made for a 16:9 screen (ror_wide)
    bool sheet = false;                             // the map: its sheet is wider than the menu
    bool between = false;                           // gfx_picture_later's: the one half way, if any
    int slot = -1;
    unsigned card = 0;
};
void gs_picture(GsPicture &p);
bool gs_wants_card();                                   // an option needs the graphics card
extern std::atomic<bool> g_card_draws;                  // and it has it
// Between the two, what is drawn is drawn, but memory and registers go back
// to what they were: the game puts new textures over old ones in the middle
// of a frame, and a frame drawn twice needs the old ones again. gs_try twice
// starts anew, keeping the changes; gs_try(false) only keeps them.
void gs_try(bool on = true);
void gs_untry();
void gs_settle();                                       // draws all that waits
void gs_restart_threads();                              // see gfx_restart_threads
uint64_t gs_pixels_drawn();
// No primitives while set; transfers go on. Of the GS's thread: see gfx_skip_drawing.
extern bool g_skip_drawing;
// Lists every primitive and transfer in `out`, one per line, while it is set.
void gs_trace(FILE *out);
extern FILE *g_trace;                    // it (gif.cpp adds the VIF1 codes)

}  // namespace ror

#endif
