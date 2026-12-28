// unk/GrgMain.h: GrgMain, the Grg enemy's controller (vtable _vt$7GrgMain;
// the class name comes from it and its RTTI). Field names are ours.
// Its inline accessors survive as linkonce copies with the game's names
// (symbols/ghidra_symbols.tsv): GetType, SetSerchType(_GRG_SEARCH), GetArea, GetDoor,
// SetDoor(int), IncDoor. Their asm gives the
// fields they read and write.
#ifndef UNK_GRGMAIN_H
#define UNK_GRGMAIN_H

#include "emy/emy.h"

struct GrgMain : EmyMain {
    int m_condFlags[0x0C];              // +0x204..+0x233: the state table's row
    unsigned char m_isLost;             // +0x234
    unsigned char m_inArea;             // +0x235
    unsigned char m_isNear;             // +0x236
    unsigned char m_doorCount;             // +0x237
    int m_searchType;                       // +0x238
    int m_unk23C;                       // +0x23C
    int m_startReq;                       // +0x240

    ~GrgMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(GrgMain) == 0x244, GrgMain_size);

#endif
