#ifndef UNK_DWFOUTFORT_H
#define UNK_DWFOUTFORT_H

#include "emy/emy.h"

struct DwfOutFort : public EmyOut {
    int m_unk38;                        // +0x38: dwarf variant (0..2)
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48

    int exec();
    void exit();
};

struct DwfOutIrritate : public EmyOut {
    int m_unk38;                        // +0x38: dwarf variant (0..2)
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40

    void enter();
    int exec();
    void exit();
};

struct DwfOutDead : public EmyOut {
    int m_unk38;                        // +0x38: dwarf variant (0..2)
    int m_unk3C;                        // +0x3C

    void exit();
};

#endif
