// unk/DwfMain.h: types shared by the Dwf enemy files (unk/DwfMain.cpp,
// unk/DwfOutFort.cpp). Names are ours.
#ifndef UNK_DWFMAIN_H
#define UNK_DWFMAIN_H

#include "emy/emy.h"

// One entry per Dwf group: the animation it appears with. The script
// command table in system/sysnowloading.cpp writes m_anim directly.
struct DwfAppearEntry {
    int m_anim;                         // +0x00
    unsigned char m_pad04[0x38];        // +0x04
}; // size 0x3C

extern DwfAppearEntry D_007B2294[];

#endif
