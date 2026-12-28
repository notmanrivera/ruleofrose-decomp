#ifndef UNK_BDLOUTATK_H
#define UNK_BDLOUTATK_H

#include "emy/emy.h"

struct BdlOutAtk : public EmyOut {
    int m_hitFrame;                        // +0x38
    int m_holdSector;                        // +0x3C: which sector to hold (1..5, from achrGetValue)
    int m_unk40[2];                     // +0x40
    int m_hitPc;                        // +0x48: the PC was hit by this swing
    int m_hitDog;                        // +0x4C: Brown was hit by this swing

    void enter();
    int exec();
    void exit();
};

struct BdlOutWin : public EmyOut {
    float m_stopDist;                      // +0x38

    void enter();
    int exec();
    void exit();
};

struct BdlOutDead : public EmyOut {
    int exec();
    void exit();
};

#endif
