// unk/DwfMain.h: types shared by the Dwf enemy files (unk/DwfMain.cpp,
// unk/DwfOutFort.cpp). Names are ours.
#ifndef UNK_DWFMAIN_H
#define UNK_DWFMAIN_H

#include "emy/emy.h"

// The Dwf enemy's object status, past EmyObjStatView.
struct DwfObjStatView : public EmyObjStatView {
    unsigned char m_pad128[0x2B8];      // +0x128
    int m_unk3E0;                       // +0x3E0
    int m_unk3E4;                       // +0x3E4
    int m_unk3E8;                       // +0x3E8
    int m_partsFlags;                   // +0x3EC
    int m_partsFlags2;                  // +0x3F0
};

// One entry per Dwf group: the animation it appears with. The script
// command table in system/sysnowloading.cpp writes m_anim directly.
struct DwfAppearEntry {
    int m_anim;                         // +0x00
    unsigned char m_pad04[0x38];        // +0x04
}; // size 0x3C

extern DwfAppearEntry D_007B2294[];

#endif
