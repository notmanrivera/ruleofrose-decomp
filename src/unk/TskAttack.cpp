#include "include_asm.h"
#include "unk/TskAttack.h"
#include "sdk/string.h"
#include "game/gamman.h"

extern "C" void *func_001D2B8C(void *, int);
extern "C" void func_001DA07C(void *);
extern "C" int func_001E71FC(int, int, int, int, int, int, int, int, int);
extern "C" int func_001F98C0(TskAttack *, int, int);
extern int D_007A3D80;

TskAttack::TskAttack(int theOid, void *theParam)
{
    memset(&m_func, 0, 8);
    m_oid = theOid;
    func_001F98C0(this, theOid, (int)theParam);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEA90);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEA98);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAA0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAA8);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAB0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEAB8);

INCLUDE_ASM("asm/nonmatchings/unk/TskAttack", func_001F98C0);

void TskAttack::term()
{
}

int TskAttack::exec(int, int, void *)
{
    if (m_func == 0 || m_oid == -1) {
        return 0;
    }
    return (this->*m_func)();
}

int TskAttack::tickTimer()
{
    return m_timer-- < 1;
}

void TskAttack::create(int theOid, void *theParam)
{
    char *obj = (char *)func_001D2B8C(&D_007812C0, theOid);
    func_001DA07C(obj);
    obj += 0x3E0;
    TskAttack *tsk = new TskAttack(theOid, theParam);
    func_001E71FC((int)&D_007A3D80, 1, -1, 1, 0, (int)tsk, 0, (int)obj, 0x11);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEB40);
