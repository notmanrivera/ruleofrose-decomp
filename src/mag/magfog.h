// mag/magfog.h: one scene fog setting (MagScene::m_fogBlock holds four;
// GamMan::m_savedFog keeps three saved ones).
#ifndef MAG_MAGFOG_H
#define MAG_MAGFOG_H

#include "target.h"

// One fog setting, copied by doublewords: a colour (r, g, b, a) and four
// distances. i3dBuildFogState draws with it; Eff0's effApplyFog reads
// m_near and m_far.
union MagFogParam {
    long64 m_w[4];
    struct {
        float m_color[4];           // +0x00
        float m_near;               // +0x10
        float m_min;                // +0x14
        float m_far;                // +0x18
        float m_max;                // +0x1C
    };
}; // size 0x20

#endif
