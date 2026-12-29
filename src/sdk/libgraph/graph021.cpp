#include "sdk/libgraph.h"

int sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff) {
    int height = (draw->scissor1 >> 48) & 0x7FF;
    int width = (draw->scissor1 >> 16) & 0x7FF;

    draw->xyoffset1 = ((centerx - ((u_long64)(width + 1) >> 1)) << 4) |
                      ((((centery - ((u_long64)(height + 1) >> 1)) << 4) + (halfoff ? 8 : 0)) << 32);
}
