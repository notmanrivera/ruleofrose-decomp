// bed/bedsubmode.h: a small stack of 16-byte "sub mode" states.
//
// Layout from bed/bedsubmode.cpp and its callers in mag/: the current
// state at +0x00, MAX_STACK saved states at +0x10, depth at +0x50.
// Class name from MagLifeBwnCtrlModeSitOut::setNextSubMode(const BedSubMode &);
// member names from the assert strings; method names are ours.
#ifndef BED_BEDSUBMODE_H
#define BED_BEDSUBMODE_H

#include "ror.h"

// One state (laid out as DogSubMode). It starts as zeros.
struct BedSubModeState {
    union {
        u_long128 m_all;             // copied whole
        struct {
            int m_mode;              // +0x00
            int m_step;              // +0x04
            int m_menuNo;             // +0x08
            int m_unk0C;             // +0x0C
        };
    };

    BedSubModeState()
    {
#ifdef TARGET_PS2
        m_all = 0;
#else
        m_mode = m_step = m_menuNo = m_unk0C = 0;
#endif
    }
};

class BedSubMode : public BedSubModeState {   // +0x00: the current state
public:
    enum { MAX_STACK = 4 };

    BedSubModeState m_stack[MAX_STACK];    // +0x10
    int m_depth;                     // +0x50

    BedSubMode() { clear(); }
    void set(int theMode) { m_step = -1; m_mode = theMode; }
    void push();
    void pop();
    void clear();
};

#endif
