// unk/DwfMain.h: DwfMain, the Dwf enemy's controller, and types shared by the
// Dwf enemy files (unk/DwfMain.cpp, unk/DwfOutFort.cpp). Names are ours.
#ifndef UNK_DWFMAIN_H
#define UNK_DWFMAIN_H

#include "emy/emy.h"

// The Dwf enemy (vtable _vt$7DwfMain).
struct DwfMain : public EmyMain {
    int m_condFlags[22];                // +0x204..+0x25B
    int m_unk25C;                       // +0x25C
    int m_unk260;                       // +0x260
    signed char m_unk264;               // +0x264
    signed char m_unk265;               // +0x265
    unsigned char m_isNear;             // +0x266
    unsigned char m_pad267;
    int m_unk268;                       // +0x268
    int m_hasWeapon;                       // +0x26C
    int m_hasLimb;                       // +0x270

    ~DwfMain();
    void updateState();
    void execState();
    int enterState();
};

#endif
