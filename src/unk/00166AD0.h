// unk/00166AD0.h: EmyOut / EmyMain view structures for unk/00166AD0.cpp.
#ifndef UNK_00166AD0_H
#define UNK_00166AD0_H

#include "target.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "emy/emy.h"

struct EmyMainView {
#ifndef TARGET_PS2
    void *m_vtbl;                       // where a PC compiler reads it
#endif
    int m_id;                           // PS2: +0x000
    unsigned short m_unk04;             // PS2: +0x004
    unsigned char m_unk06;              // PS2: +0x006
    unsigned char m_unk07;              // PS2: +0x007
    int m_unk08;                        // PS2: +0x008
    int m_unk0C;                        // PS2: +0x00C
    int m_unk10;                        // PS2: +0x010
    int m_pad14[5];                     // PS2: +0x014..+0x027
    int m_unk28;                        // PS2: +0x028
    int m_unk2C;                        // PS2: +0x02C
    unsigned char m_pad30[0xBC];        // PS2: +0x030..+0x0EB
    int m_mot[15];                      // PS2: +0x0EC..+0x127
    unsigned char m_pad128[0x9C];       // PS2: +0x128..+0x1C3
    float m_motSpeed;                   // PS2: +0x1C4
    int m_unk1C8;                       // PS2: +0x1C8
    int m_unk1CC;                       // PS2: +0x1CC
    int m_unk1D0;                       // PS2: +0x1D0
    int m_unk1D4;                       // PS2: +0x1D4
    int m_pad1D8[6];                    // PS2: +0x1D8..+0x1EF
    void *m_unk1F0;                     // PS2: +0x1F0
    int m_unk1F4;                       // PS2: +0x1F4
    int *m_unk1F8;                      // PS2: +0x1F8
    int m_unk1FC;                       // PS2: +0x1FC

#ifdef TARGET_PS2
    void *m_vtbl;                       // +0x200
#endif
    // Through emy.h's view, which has the slot a PC's vtable adds.
    inline int getType() { return ((EmyMainVCall *)this)->getType(); }
    inline int &flags3EC(ACHRstat *a) { return *(int *)a->m_damageFlg; }
}; // size 0x204

struct EmyOutView {
#ifndef TARGET_PS2
    void *m_vtbl;                       // where a PC compiler reads it
#endif
    unsigned int m_oid;                 // PS2: +0x00
    int m_unk04;                        // PS2: +0x04
    ACHRstat *m_achr;                   // PS2: +0x08
    EmyMainView *m_owner;               // PS2: +0x0C
    int m_targetKind;                   // PS2: +0x10
    unsigned int m_targetOid;           // PS2: +0x14
    int m_unk18;                        // PS2: +0x18
    int m_unk1C;                        // PS2: +0x1C
    int m_unk20;                        // PS2: +0x20
    int m_unk24;                        // PS2: +0x24
    int m_unk28;                        // PS2: +0x28
    int m_sndHandle;                    // PS2: +0x2C
    int m_unk30;                        // PS2: +0x30
#ifdef TARGET_PS2
    void *m_vtbl;                       // +0x34
#endif

    inline int achrFlags3EC() const { return *(int *)m_achr->m_damageFlg; }
}; // size 0x38

STATIC_ASSERT(sizeof(EmyMainView) == 0x204, EmyMainView_size);
STATIC_ASSERT(sizeof(EmyOutView) == 0x38, EmyOutView_size);

struct EmyOut;
// The shared tail of the enemy out-states' exit(): each of them calls it on
// itself.
extern "C" void func_00166AD0(EmyOut *theOut);

// EmyOut's motion change, and its reset.
extern "C" void emyPlayMotion(EmyOut *theOut, int theMotion, int theFlag);
extern "C" void emyPlayStandMotion(EmyOut *theOut);

#endif // UNK_00166AD0_H
