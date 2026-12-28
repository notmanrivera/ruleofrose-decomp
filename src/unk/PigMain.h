// unk/PigMain.h: PigMain, the Pig enemy's controller (vtable _vt$7PigMain;
// the class name comes from it and its RTTI). Field names are ours.
#ifndef UNK_PIGMAIN_H
#define UNK_PIGMAIN_H

#include "emy/emy.h"

struct PigMain : EmyMain {
    int m_condFlags[22];                // +0x204..+0x25B
    unsigned char m_pad25C[8];          // +0x25C..+0x263
    signed char m_unk264;               // +0x264
    signed char m_unk265;               // +0x265
    unsigned char m_isNear;             // +0x266
    unsigned char m_pad267;             // +0x267
    int m_hasWeapon;                       // +0x268
    int m_hasLimb;                       // +0x26C

    ~PigMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(PigMain) == 0x270, PigMain_size);

#endif
