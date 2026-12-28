// unk/HfmMain.h: HfmMain, the Hfm enemy's controller (vtable _vt$7HfmMain;
// the class name comes from it and its RTTI). Field names are ours.
// Its inline accessors survive as linkonce copies with the game's names
// (symbols/ghidra_symbols.tsv): GetType, SetFreeCnt(int), IsMissing, SetMissing(bool), ChkRideSide,
// SetRideSide(bool). Their asm gives the
// fields they read and write.
#ifndef UNK_HFMMAIN_H
#define UNK_HFMMAIN_H

#include "emy/emy.h"

struct HfmMain : EmyMain {
    int m_condFlags[7];                 // +0x204..+0x21F (set per state from the state table)
    unsigned char m_pad220[8];          // +0x220..+0x227
    unsigned char m_isNear;             // +0x228
    unsigned char m_pad229;             // +0x229
    unsigned char m_atkBuild;             // +0x22A
    unsigned char m_pad22B;             // +0x22B
    int m_waitLen;                      // +0x22C: set by setWait
    int m_waitCnt;                      // +0x230: counted up by tickWait
    int m_holdTimer;                    // +0x234
    int m_isHolding;                       // +0x238
    int m_rideSide;                       // +0x23C

    ~HfmMain();
    void updateState();
    void execState();
    int enterState();
    int tickWait();
    void setWait(int theN);
};
STATIC_ASSERT(sizeof(HfmMain) == 0x240, HfmMain_size);

// A script command that sysnowloading does not know: its number (small, or
// four characters such as 'gmnr') and arguments.
// Size: 0x18 bytes
struct HfmCmdArg {
    int m_cmd;                          // +0x00
    int m_arg1;                         // +0x04
    int m_arg2;                         // +0x08
    int m_arg3;                         // +0x0C
    int m_arg4;                         // +0x10
    int m_arg5;                         // +0x14
};

extern "C" int cmdExec(HfmCmdArg *theCmd);

#endif
