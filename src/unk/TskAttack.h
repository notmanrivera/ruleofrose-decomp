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

class ACHRstat;

struct TskAttackParam {
    unsigned int m_targetOid;           // +0x00
    int m_unk04;                        // +0x04
    int m_kind;                         // +0x08
    float m_throwAngle;                      // +0x0C
    float m_throwSpeed;                      // +0x10
    unsigned int m_weaponOid;               // +0x14
    int m_mtnNo;                        // +0x18
    int m_unk1C;                        // +0x1C
    int m_unk20;                        // +0x20
    int m_unk24;                        // +0x24
    float m_hitRange;                      // +0x28
};

class TskAttack : public CmnITask {
public:
    int (TskAttack::*m_func)();         // +0x04 (8 bytes)
    int m_unk0C;                        // +0x0C
    int m_oid;                          // +0x10
    int m_chrID;                        // +0x14
    ACHRstat *m_obj;                    // +0x18
    int m_frame;                        // +0x1C
    int m_step;                        // +0x20
    int m_mtnNo;                        // +0x24
    unsigned char m_pad28[0xC];         // +0x28..+0x33
    unsigned int m_targetOid;           // +0x34
    int m_timer;                        // +0x38
    int m_atkKind;                        // +0x3C
    float m_hitRange;                      // +0x40
    int m_hitStart;                        // +0x44
    int m_hitEnd;                        // +0x48
    unsigned int m_itemOid;               // +0x4C
    unsigned int m_weaponOid;               // +0x50
    float m_throwAngle;                      // +0x54
    float m_throwSpeed;                      // +0x58
    unsigned char m_pad5C[0x24];        // +0x5C..+0x7F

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
