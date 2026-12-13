#include "include_asm.h"
#include "unk/BdlOutAtk.h"
#include "emy/emy.h"
#include "game/gamman.h"

struct BdlPos {
    unsigned long long xy;
    int z;
};

struct BdlDeadEffParam {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    unsigned long long m_posXY;         // +0x10
    int m_posZ;                         // +0x18
    float m_unk1C;                      // +0x1C
    float m_unk20;                      // +0x20
    float m_unk24;                      // +0x24
    float m_unk28;                      // +0x28
    int m_unk2C;                        // +0x2C
    unsigned char m_pad30[0x50];        // +0x30..+0x7F
};

extern int D_006FBD80;
extern int D_007B2580;

extern "C" void func_00165570(EmyMain *);
extern "C" void func_00166AD0(...);
extern "C" void func_00166DA4(EmyOut *, int);
extern "C" void func_00167230(EmyOut *, int, float);
extern "C" int func_001679B4(EmyOut *, int, int, float, float);
extern "C" void func_001680A0(EmyOut *, int, int);
extern "C" void func_001687BC(EmyOut *, int, int);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" void func_00176CC8(void *, BdlDeadEffParam *);
extern "C" int func_00180EEC(int, int, int);
extern "C" void func_001D10D0(void *, int, int);
extern "C" void func_001D1410(void *, int, int);
extern "C" void func_001DA228(void *, int, void *);
extern "C" void func_00202F10(void *);

void BdlOutAtk::enter()
{
    BdlOutAtk *self = this;
    unsigned short val;
    func_00166DA4(self, 0x64);
    self->m_unk38 = 0;
    func_001DA228((void *)self->m_unk08, 0x68, &val);
    int v = val;
    self->m_unk3C = v;
    if (v == 1) {
        self->m_unk04 = 1;
    } else {
        func_00167230(self, 0, 0.7853981405496597f);
        self->m_unk04 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/unk/BdlOutAtk", BdlOutAtk__vfunc_03);

void BdlOutAtk::exit()
{
    func_00166AD0();
}

void BdlOutWin::enter()
{
    BdlOutWin *self = this;
    func_001680A0(self, 0x15, 0x100);
    int snd = func_001694CC(self, 0xD);
    self->m_unk2C = snd;
    func_00180EEC((int)&D_007B2580, snd, 1);
    self->m_unk04 = 1;
}

int BdlOutWin::exec()
{
    BdlOutWin *self = this;
    if ((self->m_unk04 == 0) && (func_001679B4(self, self->m_unk14, 1, self->m_unk38, 0.7853981405496597f) != 0)) {
        func_00202F10(self->m_owner->m_unk1F0);
        self->m_unk04 = 1;
    }
    return -1;
}

void BdlOutWin::exit()
{
    func_00166AD0();
}

#ifdef NON_MATCHING
extern "C" void BdlOutDead__vfunc_02(EmyOut *self)
{
    BdlPos pos;
    func_001DA228((void *)self->m_unk08, 5, &pos);
    BdlDeadEffParam param;
    param.m_posZ = pos.z;
    param.m_kind = 3;
    param.m_posXY = pos.xy;
    param.m_unk20 = -1.0f;
    param.m_unk28 = 100.0f;
    param.m_unk2C = 0x5A;
    param.m_unk1C = 0.0f;
    param.m_unk24 = 0.0f;
    param.m_unk08 = 0;
    register char *sc PS2_REG("$4") = (char *)&D_006FBD80;
    func_00176CC8(sc + 0x837E0, &param);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, self->m_unk00, 0x40);
    func_001D10D0(&D_007812C0, self->m_unk00, 0x10000000);
    func_001D10D0(&D_007812C0, self->m_unk00, 0x400);
    func_00165570(self->m_owner);
    ((EmyObjStatView *)self->m_unk08)->m_flags |= 0x400;
    ((EmyObjStatView *)self->m_unk08)->m_flags |= 0x2000;
    func_001687BC(self, 0x24, 0x100);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/BdlOutAtk", BdlOutDead__vfunc_02);
#endif

int BdlOutDead::exec()
{
    return -1;
}

void BdlOutDead::exit()
{
    func_00166AD0();
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6A8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6B0);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6B8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6C0);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6C8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6D0);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6D8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6E0);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6E8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6F0);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF6F8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF700);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF708);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF710);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF718);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF720);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF730);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlOutAtk", D_002EF740);
