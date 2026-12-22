// unk/BdlMain.h: BdlMain, the Bdl enemy's controller (vtable _vt$7BdlMain;
// the class name comes from it and its RTTI). Field names are ours.
#ifndef UNK_BDLMAIN_H
#define UNK_BDLMAIN_H

#include "emy/emy.h"

struct BdlMain : EmyMain {
    unsigned char m_unk204;             // +0x204
    unsigned char m_unk205;             // +0x205
    unsigned char m_pad206[2];          // +0x206..+0x207
    int m_condFlags[6];                 // +0x208..+0x21F: the state table's row
    int m_unk220[2];                    // +0x220: func_00162C88 news 0x228 bytes

    ~BdlMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(BdlMain) == 0x228, BdlMain_size);

#endif
