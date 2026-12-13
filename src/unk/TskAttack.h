// unk/TskAttack.h: the TskAttack task (vtable _vt$9TskAttack), an enemy
// attack run as a GamTaskMan task; the *Main states start one with
// TskAttack::create.
#ifndef UNK_TSKATTACK_H
#define UNK_TSKATTACK_H

#include "target.h"
#include "task/cmnitask.h"

#ifdef TARGET_PS2
#pragma interface
#endif

class TskAttack : public CmnITask {
public:
    int (TskAttack::*m_func)();         // +0x04 (8 bytes)
    int m_unk0C;                        // +0x0C
    int m_oid;                          // +0x10
    unsigned char m_pad14[0x24];        // +0x14
    int m_timer;                        // +0x38
    unsigned char m_pad3C[0x44];        // +0x3C

    TskAttack(int theOid, void *theParam);
    static void create(int theOid, void *theParam);
    int tickTimer();

    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskAttack() {}
}; // size 0x80

#endif
