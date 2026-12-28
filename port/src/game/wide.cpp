// --improve wide (enhance.h): the scene seen 4/3 as wide in the same 512
// pixels, which the window then shows at 16:9. What lies flat on the screen
// is drawn 3/4 as wide around the middle, so that it keeps its shape. Films
// come as whole pictures: they stay at 4:3.
#include "enhance.h"
#include "mag/magscene.h"
#include "snd/rxmpeg.h"

enum { MIDDLE = 0x8000, HALF = 0x1000 };        // of the screen, in GS units

extern "C" int ror_wide()
{
    return g_enhance.wide != 0.0f && g_rxMpegPlayer.m_playing != 1;
}

extern "C" void ror_enhance_view(float *minX, float *maxX, float minY, float maxY)
{
    const float width = ror_wide() ? (4.0f / 3.0f) * (4.0f / 3.0f) : 4.0f / 3.0f;
    *minX = minY * width;
    *maxX = maxY * width;
}

extern "C" int ror_wide_x(int x)
{
    return ror_wide() ? MIDDLE + (x - MIDDLE) * 3 / 4 : x;
}

// Plain boxes over the whole screen darken all of it.
extern "C" int ror_wide_box(int x, int left, int right)
{
    return left <= MIDDLE - HALF && right >= MIDDLE + HALF ? x : ror_wide_x(x);
}
