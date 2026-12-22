// unk/BdsMain.h: BdsMain, the Bds enemy's controller (vtable _vt$7BdsMain;
// the class name comes from it and its RTTI). Field names are ours.
#ifndef UNK_BDSMAIN_H
#define UNK_BDSMAIN_H

#include "emy/emy.h"

struct BdsMain : EmyMain {
    unsigned char m_unk204;             // +0x204
    unsigned char m_unk205;             // +0x205
    unsigned char m_pad206[2];          // +0x206..+0x207
    int m_condFlags[6];                 // +0x208..+0x21F (set per state from the state table)
    int m_unk220[2];                    // +0x220: func_00162C88 news 0x228 bytes

    ~BdsMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(BdsMain) == 0x228, BdsMain_size);

#endif
