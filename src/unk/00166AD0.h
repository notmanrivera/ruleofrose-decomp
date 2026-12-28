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
    unsigned short m_kind;             // PS2: +0x004
    unsigned char m_variant;              // PS2: +0x006
    unsigned char m_voiceIdx;              // PS2: +0x007
    int m_active;                        // PS2: +0x008
    int m_canDamage;                        // PS2: +0x00C
    int m_noBite;                        // PS2: +0x010
    int m_pad14[5];                     // PS2: +0x014..+0x027
    int m_thinkEnable;                        // PS2: +0x028
    int m_actionDone;                        // PS2: +0x02C
    unsigned char m_pad30[0xBC];        // PS2: +0x030..+0x0EB
    int m_mot[15];                      // PS2: +0x0EC..+0x127
    unsigned char m_pad128[0x9C];       // PS2: +0x128..+0x1C3
    float m_motSpeed;                   // PS2: +0x1C4
    int m_groupNo;                       // PS2: +0x1C8
    int m_entryStat;                       // PS2: +0x1CC
    int m_entryDelay;                       // PS2: +0x1D0
    int m_deadNo;                       // PS2: +0x1D4
    int m_pad1D8[6];                    // PS2: +0x1D8..+0x1EF
    void *m_moveTask;                     // PS2: +0x1F0
    int m_moveTaskID;                       // PS2: +0x1F4
    int *m_turnTask;                      // PS2: +0x1F8
    int m_turnTaskID;                       // PS2: +0x1FC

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
    int m_step;                        // PS2: +0x04
    ACHRstat *m_achr;                   // PS2: +0x08
    EmyMainView *m_owner;               // PS2: +0x0C
    int m_targetKind;                   // PS2: +0x10
    unsigned int m_targetOid;           // PS2: +0x14
    int m_poseHeld;                        // PS2: +0x18
    int m_poseQueued;                        // PS2: +0x1C
    int m_unk20;                        // PS2: +0x20
    int m_moveResult;                        // PS2: +0x24
    int m_turnResult;                        // PS2: +0x28
    int m_sndHandle;                    // PS2: +0x2C
    int m_voiceWait;                        // PS2: +0x30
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
extern "C" void emyOutReset(EmyOut *theOut);

// EmyOut's motion change, and its reset.
extern "C" void emyPlayMotion(EmyOut *theOut, int theMotion, int theFlag);
extern "C" void emyPlayStandMotion(EmyOut *theOut);

#endif // UNK_00166AD0_H
