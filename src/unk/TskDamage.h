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
    int m_unk14;                        // +0x14
    ACHRstat *m_obj;                // +0x18
    int m_unk1C;                        // +0x1C
    int m_damage;                       // +0x20
    int m_unk24;                        // +0x24
    unsigned char m_pad28[0x1C];        // +0x28..+0x43
    unsigned int m_unk44;               // +0x44
    unsigned short m_unk48;             // +0x48
    unsigned char m_pad4A[0x80 - 0x4A]; // +0x4A..+0x7F (func_001FA5BC news 0x80 bytes)

    TskDamage(int theOid, void *theArg1, int *theArg2, int theArg3);
    virtual int get_task_type() { return 0x12; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskDamage() {}
};

#ifdef TARGET_PS2
STATIC_ASSERT(sizeof(TskDamage) == 0x80, TskDamage_size);
#endif

#endif
