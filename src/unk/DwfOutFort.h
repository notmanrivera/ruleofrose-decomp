#ifndef UNK_DWFOUTFORT_H
#define UNK_DWFOUTFORT_H

#include "emy/emy.h"

struct DwfOutFort : public EmyOut {
    int m_dwfType;                        // +0x38: dwarf variant (0..2)
    int m_jumpFrame;                        // +0x3C
    int m_grabSide;                        // +0x40
    int m_attachNode;                        // +0x44
    int m_grabTimer;                        // +0x48

    int exec();
    void exit();
};

struct DwfOutIrritate : public EmyOut {
    int m_dwfType;                        // +0x38: dwarf variant (0..2)
    int m_motionKind;                        // +0x3C
    int m_repeatCount;                        // +0x40

    void enter();
    int exec();
    void exit();
};

struct DwfOutDead : public EmyOut {
    int m_dwfType;                        // +0x38: dwarf variant (0..2)
    int m_reviveTimer;                        // +0x3C

    void exit();
};

#endif
