#include "include_asm.h"
#include "unk/TskAttack.h"
#include "sdk/string.h"

extern "C" char vtbl_9TskAttack[] asm("_vt$9TskAttack");
extern "C" void *__builtin_new(int);
extern "C" void *func_001D2B8C(void *, int);
extern "C" void func_001DA07C(void *);
extern "C" int func_001E71FC(int, int, int, int, int, int, int, int, int);
extern "C" int func_001F985C(TskAttack *, int, int);
extern "C" int func_001F98C0(TskAttack *, int, int);
extern int D_007812C0;
extern int D_007A3D80;

extern "C" int func_001F985C(TskAttack *self, int arg1, int arg2)
{
    *(void **)self = vtbl_9TskAttack;
    memset(&self->m_func, 0, 8);
    self->m_oid = arg1;
    return func_001F98C0(self, arg1, arg2);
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

extern "C" int func_001F9D74(TskAttack *self)
{
    return self->m_timer-- < 1;
}

extern "C" void func_001F9D90(int arg0, int arg1)
{
    char *obj = (char *)func_001D2B8C(&D_007812C0, arg0);
    func_001DA07C(obj);
    obj += 0x3E0;
    TskAttack *tsk = (TskAttack *)__builtin_new(sizeof(TskAttack));
    func_001F985C(tsk, arg0, arg1);
    func_001E71FC((int)&D_007A3D80, 1, -1, 1, 0, (int)tsk, 0, (int)obj, 0x11);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskAttack", D_002FEB40);
