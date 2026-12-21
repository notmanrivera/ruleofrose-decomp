// unk/001D3B44.h: declarations shared with unk/001D3B44.cpp
// (0x001D3B44..), the GamMan object-query helpers after unk/001D1BEC.cpp.
#ifndef UNK_001D3B44_H
#define UNK_001D3B44_H

#include "game/gamman.h"

// What func_001D544C fills in for an object; the callers that print it use
// m_unk10 (unk/TskMsgMan.cpp).
struct StatOut544C {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    unsigned int m_unk10;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
};

extern "C" int func_001D544C(GamMan *self, unsigned int theOid, StatOut544C *theOut, int theMode);

#endif
