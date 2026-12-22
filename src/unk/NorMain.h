#ifndef UNK_NORMAIN_H
#define UNK_NORMAIN_H

#include "emy/emy.h"

// The 0x60-byte enemy parameters func_00162C88 passes on (GamMan::m_emyParam).
struct NorInitParam {
    unsigned char m_pad00[0x10];
    int m_brainNo;                      // +0x10: createBrain's first argument
    unsigned short m_unk14;             // +0x14
    unsigned char m_pad16[0x4A];
}; // size 0x60

struct NorMain : public EmyMain {
    int m_unk204[5];                    // +0x204..+0x217
    int m_unk218;                       // +0x218
    int m_unk21C;                       // +0x21C
    int m_unk220;                       // +0x220
    unsigned char m_pad224[8];          // +0x224..+0x22B
    unsigned char m_unk22C;             // +0x22C
    unsigned char m_pad22D[3];          // +0x22D..+0x22F
    int m_unk230;                       // +0x230
    unsigned short m_unk234;            // +0x234
    unsigned short m_unk236;            // +0x236
    int m_unk238;                       // +0x238
    int m_unk23C;                       // +0x23C
    int m_unk240;                       // +0x240
    int m_unk244;                       // +0x244
    int m_unk248;                       // +0x248
    int m_unk24C;                       // +0x24C
    int m_unk250;                       // +0x250
    int m_unk254;                       // +0x254

    ~NorMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(NorMain) == 0x258, NorMain_size);

// NorOutAttack's tests on its NorMain (unk/NorMain.cpp): func_001513EC is 1
// for 200 of every 700 ticks of m_unk1E8 past 1000; func_00151448 counts
// m_unk248 down and is 1 while it stays >= 0.
extern "C" int func_001513EC(NorMain *self);
extern "C" int func_00151448(NorMain *self);

#endif // UNK_NORMAIN_H
