// unk/ClrMain.h: ClrMain, the Clr enemy's controller (vtable _vt$7ClrMain;
// the class name comes from it and its RTTI). Field names are ours.
// Its inline accessors survive as linkonce copies with the game's names
// (symbols/ghidra_symbols.tsv): GetType, getUpDnMode, setUpDnMode(ECLR_UpDn),
// getDnLevel, setDnLevel(ECLR_DnLevel), setVblMax, chkVblLimit, setTimeLimit,
// getTimeLimit, chkTimeLimit, getRand_N, getRand_F, clearAllGeroAto,
// getAttacked, IsHide, SetHide(bool), GetDamageNum. Their asm gives the
// fields they read and write.
#ifndef UNK_CLRMAIN_H
#define UNK_CLRMAIN_H

#include "emy/emy.h"

struct ClrDmgEntry {
    int m_active;
    int m_delay;
    int m_duration;
    int m_kind;
    float m_radius;
    float m_pos[3];
};

struct ClrMain : public EmyMain {
    unsigned char m_unk204;             // +0x204
    unsigned char m_pad205[3];
    int m_condFlags[14];                // +0x208..+0x23F
    int m_unk240;                       // +0x240
    unsigned char m_unk244;             // +0x244
    unsigned char m_pad245[3];
    int m_unk248;                       // +0x248
    int m_unk24C;                       // +0x24C
    float m_pos[4];                     // +0x250..+0x25F
    int m_phase;                        // +0x260
    int m_heightMode;                   // +0x264
    int m_unk268;                       // +0x268
    int m_unk26C;                       // +0x26C
    int m_dmgCursor;                    // +0x270
    ClrDmgEntry m_dmgList[64];          // +0x274..+0xA73
    int m_unkA74[3];                    // +0xA74: func_00162C88 news 0xA80 bytes

    ~ClrMain();
    void execState();
    int enterState();
};

#endif
