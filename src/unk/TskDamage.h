#ifndef UNK_TSKDAMAGE_H
#define UNK_TSKDAMAGE_H

#include "target.h"
#include "task/cmnitask.h"

#ifdef TARGET_PS2
#pragma interface
#endif

struct ACHRstat;

class TskDamage : public CmnITask {
public:
    int (TskDamage::*m_func)();         // +0x04 (8 bytes)
    int m_flags;                        // +0x0C
    int m_oid;                          // +0x10
    int m_chrID;                        // +0x14
    ACHRstat *m_obj;                // +0x18
    int m_unk1C;                        // +0x1C
    int m_damage;                       // +0x20
    int m_unk24;                        // +0x24
    int m_unk28;                        // +0x28: m_unk24 again
    unsigned char m_pad2C[0x10];        // +0x2C..+0x3B
    int m_power;                        // +0x3C: what the hit takes from m_unk48
    int m_unk40;                        // +0x40: 1 or 2
    unsigned int m_unk44;               // +0x44
    unsigned short m_unk48;             // +0x48: the enemy's life (parameter 0x1B)
    unsigned short m_unk4A;             // +0x4A: func_00163D90's (its full life?)
    unsigned short m_unk4C;             // +0x4C: the constructor's theArg3
    unsigned char m_pad4E[0x80 - 0x4E]; // +0x4E..+0x7F (func_001FA5BC news 0x80 bytes)

    TskDamage(int theOid, void *theArg1, int *theArg2, int theArg3);
    virtual int get_task_type() { return 0x12; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskDamage() {}

    // m_func by the enemy's type (unk/001FD424.cpp, as TskEnemyAct).
    int execType0() asm("func_001FE160");
    int execType1() asm("func_001FF2E0");
    int execType2() asm("func_001FFBC0");
    int execType5() asm("func_00200444");
    int execType6() asm("func_002005B8");
    int execType7() asm("func_001FFFC0");
    int execType8() asm("func_0020014C");
    int execType9() asm("func_001FF9FC");
    int execType10() asm("func_002002CC");
};

#ifdef TARGET_PS2
STATIC_ASSERT(sizeof(TskDamage) == 0x80, TskDamage_size);
#endif

#endif
