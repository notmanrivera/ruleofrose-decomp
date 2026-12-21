#ifndef UNK_DWFOUTATKFAR_H
#define UNK_DWFOUTATKFAR_H

#include "emy/emy.h"
#include "game/gamflags.h"

struct DwfOutAtkFar : public EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C

    int exec();
    void exit();
};

struct DwfOutStared : public EmyOut {
    short m_unk38;
    unsigned short m_unk3A;
    int m_unk3C;
    int m_unk40;
    int m_unk44;

    void enter();
    void exit();
};

struct DwfOutWin : public EmyOut {
    int m_unk38;                        // +0x38
    float m_unk3C;                      // +0x3C

    void enter();
    int exec();
    void exit();
};

struct DwfOutParts : public EmyOut {
    int exec();
    void exit();
};

struct DwfOutTest : public EmyOut {
    void enter();
    int exec();
};

#endif
