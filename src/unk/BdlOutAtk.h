#ifndef UNK_BDLOUTATK_H
#define UNK_BDLOUTATK_H

#include "emy/emy.h"

struct BdlOutAtk : public EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C

    void enter();
    void exit();
};

struct BdlOutWin : public EmyOut {
    float m_unk38;                      // +0x38

    void enter();
    int exec();
    void exit();
};

struct BdlOutDead : public EmyOut {
    int exec();
    void exit();
};

#endif
