#ifndef UNK_NOROUTATTACK_H
#define UNK_NOROUTATTACK_H

#include "emy/emy.h"

struct NorOutAttack : EmyOut {
    int m_walkLimit;                        // +0x38
    int m_walkTimer;                        // +0x3C
    int m_mode;                        // +0x40
    int m_unk44;                        // +0x44
    int m_frame;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_grabSide;                        // +0x50
    int m_struggleCnt;                        // +0x54
    int m_biteDelay;                        // +0x58
    int m_biteCount;                        // +0x5C
    int m_hitPc;                        // +0x60
    int m_hitDog;                        // +0x64
    float m_unk68[3];                   // +0x68..+0x73
    float m_holdYaw;                      // +0x74
    int m_recoverCnt;                        // +0x78

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(NorOutAttack) == 0x7C, NorOutAttack_size);

struct NorOutBitten : EmyOut {
    int m_unbiteFrame;                        // +0x38
    int m_frame;                        // +0x3C
    int m_hitPc;                        // +0x40
    int m_unk44;                        // +0x44

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(NorOutBitten) == 0x48, NorOutBitten_size);

struct NorOutWalk : EmyOut {
    short m_unk38;                      // +0x38
    short m_unk3A;                      // +0x3A
    int m_unk3C;                        // +0x3C
    unsigned int m_idleWalks;               // +0x40
    int m_unk44;                        // +0x44
    int m_waitTimer;                        // +0x48

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(NorOutWalk) == 0x4C, NorOutWalk_size);

struct NorOutDead : EmyOut {

    void enter();
    int exec();
    void exit();
};

struct NorOutBrownEv : EmyOut {

    void enter();
    int exec();
};

struct NorOutCounter : EmyOut {
    int m_frame;                        // +0x38
    int m_hitPc;                        // +0x3C
    int m_hitDog;                        // +0x40

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(NorOutCounter) == 0x44, NorOutCounter_size);

struct NorOutCoax : EmyOut {

    void enter();
    int exec();
};

struct NorOutTest : EmyOut {

    void enter();
    int exec();
};

#endif
