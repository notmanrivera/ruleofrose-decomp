// unk/FshMain.h: FshMain, the Fsh enemy's controller (vtable _vt$7FshMain;
// the class name comes from it and its RTTI). Field names are ours.
#ifndef UNK_FSHMAIN_H
#define UNK_FSHMAIN_H

#include "emy/emy.h"

struct FshMain : EmyMain {
    int m_condFlags[19];                // +0x204..+0x24F (set per state from the state table)
    unsigned char m_pad250[8];          // +0x250..+0x257
    signed char m_unk258;               // +0x258
    unsigned char m_unk259;             // +0x259
    unsigned char m_pad25A[2];          // +0x25A..+0x25B

    ~FshMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(FshMain) == 0x25C, FshMain_size);

#endif
