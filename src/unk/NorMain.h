#ifndef UNK_NORMAIN_H
#define UNK_NORMAIN_H

#include "emy/emy.h"

// The 0x60-byte enemy parameters emyManAdd passes on (GamMan::m_emyParam).
struct NorInitParam {
    unsigned char m_pad00[0x10];
    int m_brainNo;                      // +0x10: createBrain's first argument
    unsigned short m_initHp;             // +0x14
    unsigned char m_unk16;
    unsigned char m_unk17;              // +0x17: sets the stat's flag 0x800
    unsigned char m_dmgFlg[0x1F];       // +0x18..+0x36: the damage flags that start set (emySetParam)
    int m_unk38;                        // +0x38: stat properties 0x5B and 0x5C, and so on (emySetParam)
    int m_unk3C;                        // +0x3C
    int m_sightRange;                        // +0x40
    int m_atkSector;                        // +0x44
    int m_unk48;                        // +0x48
    unsigned short m_soundBankIdx;             // +0x4C
    unsigned short m_reviveCount;             // +0x4E
    unsigned short m_unk50;             // +0x50
    unsigned short m_weaponUid;             // +0x52
    unsigned short m_maxComboHits;             // +0x54
    unsigned short m_kind;              // +0x56: EmyMain::m_unk04
    unsigned int m_weaponOid;               // +0x58
    int m_unk5C;                        // +0x5C
} ALIGNED(8); // size 0x60

struct NorMain : public EmyMain {
    int m_canTrans[5];                    // +0x204..+0x217
    int m_canAnger;                       // +0x218
    int m_canEvent;                       // +0x21C
    int m_canCoax;                       // +0x220
    unsigned char m_pad224[8];          // +0x224..+0x22B
    unsigned char m_sawTarget;             // +0x22C
    unsigned char m_pad22D[3];          // +0x22D..+0x22F
    int m_isAngry;                      // +0x230
    unsigned short m_pcMaxHp;            // +0x234
    unsigned short m_initHp;            // +0x236
    int m_flinchCount;                       // +0x238
    int m_hitCount;                       // +0x23C
    int m_waitLen;                      // +0x240
    int m_waitCount;                    // +0x244
    int m_holdTimer;                    // +0x248
    int m_grabSide;                       // +0x24C
    int m_comboPhase;                       // +0x250
    int m_comboStep;                       // +0x254

    ~NorMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(NorMain) == 0x258, NorMain_size);

// NorOutAttack's tests on its NorMain (unk/NorMain.cpp): norCheckCoax is 1
// for 200 of every 700 ticks of m_funcCount past 1000; norTickHoldTimer counts
// m_holdTimer down and is 1 while it stays >= 0.
extern "C" int norCheckCoax(NorMain *self);
extern "C" int norTickHoldTimer(NorMain *self);

#endif // UNK_NORMAIN_H
