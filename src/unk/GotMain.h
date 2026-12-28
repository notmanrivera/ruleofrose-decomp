#ifndef UNK_GOTMAIN_H
#define UNK_GOTMAIN_H

#include "emy/emy.h"

struct GotMain : EmyMain {
    int m_condFlags[0x18];              // +0x204..+0x263
    signed char m_unk264;               // +0x264
    unsigned char m_isNear;             // +0x265
    unsigned char m_pad266[2];          // +0x266..+0x267
    int m_hasWeapon;                       // +0x268
    int m_hasLimb;                       // +0x26C

    ~GotMain();
    void updateState();
    void execState();
    int enterState();
};

struct GotOutParts : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct GotOutTest : EmyOut {
    GotOutTest(GotMain *owner);

    void enter();
    int exec();
};

#endif
