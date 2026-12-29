#include "sdk/libgraph.h"

// Where the Z buffer goes: after the two frames, or the one of an interlaced field.
short sceGszbufaddr(short psm, short w, short h) {
    sceGsGParam *param = sceGsGetGParam();
    int pages;
    int width = (w + 63) / 64;

    if (psm & 2) {
        pages = (h + 63) / 64;
    } else {
        pages = (h + 31) / 32;
    }
    if (param->m_interlace == 1 && param->m_ffMode == 0) {
        return width * pages;
    }
    return width * pages * 2;
}
