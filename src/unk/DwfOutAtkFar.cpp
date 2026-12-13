#include "include_asm.h"
#include "unk/DwfOutAtkFar.h"
struct EmyMainVtbl3 {
    unsigned char m_pad[0x200];
    virtual void v1();
    virtual void v2();
    virtual unsigned int getType();
};
extern "C" void func_00167230(EmyOut *, int, float);
extern const unsigned short D_002F1068[];

struct DwfAtkFarParam {
    int m_target;                       // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    float m_angle;                      // +0x0C
    float m_dist;                       // +0x10
    unsigned char m_pad14[0x1C];        // +0x14..+0x2F
};

extern void *D_007B205C;
extern int D_007B2580;

extern "C" int func_0010423C(int, int);
extern "C" float func_001044B8(float, float);
extern "C" void func_00160D94(DwfOutWin *);
extern "C" void func_00160E44(DwfOutWin *);
extern "C" void func_0016649C(EmyMain *, int);
extern "C" void func_00166AD0(...);
extern "C" void func_00166DA4(EmyOut *, int);
extern "C" void func_00166EB4(EmyOut *, int);
extern "C" void func_00166F50(EmyOut *, int, float);
extern "C" void func_001680A0(EmyOut *, int, int);
extern "C" void func_001687BC(EmyOut *, int, int);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" void func_00180EEC(void *, int, int);
extern "C" void func_001DA228(void *, int, int *);
extern "C" void func_001F9D90(int, DwfAtkFarParam *);
extern "C" void func_00202F10(void *);

#ifdef NON_MATCHING
extern "C" void DwfOutAtkFar__vfunc_02(DwfOutAtkFar *self)
{
    int val;
    self->m_unk38 = func_0010423C(0x5A, 0x96);
    func_00166EB4(self, 0x64);
    func_001DA228((void *)self->m_unk08, 0x67, &val);
    int f = *(int *)((char *)self->m_unk08 + 0x3EC);
    int b1 = f & 0x10;
    int b0 = f & 8;
    if (b0 && b1) {
        self->m_unk04 = 3;
    } else if (val != 0) {
        self->m_unk04 = 0;
        func_00166F50(self, self->m_unk14, 150.0f);
    } else {
        self->m_unk04 = 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutAtkFar", DwfOutAtkFar__vfunc_02);
#endif

INCLUDE_ASM("asm/nonmatchings/unk/DwfOutAtkFar", DwfOutAtkFar__vfunc_03);

void DwfOutAtkFar::exit()
{
    func_00166AD0();
}

extern "C" void func_00160998(DwfOutAtkFar *self, int *outState)
{
    int val;
    func_001DA228((void *)self->m_unk08, 0x67, &val);
    if (val != 0) {
        DwfAtkFarParam arg;
        self->m_unk04 = 1;
        arg.m_angle = 1.5707963109016418f;
        arg.m_unk08 = 0x15;
        arg.m_dist = 20.0f;
        arg.m_target = self->m_unk14;
        func_0016649C(self->m_owner, 0);
        func_001F9D90(self->m_unk00, &arg);
        func_001694CC(self, 0xB);
    } else {
        *outState = 0x16;
    }
}

void DwfOutStared::enter()
{
    DwfOutStared *self = this;
    switch (((EmyMainVtbl3 *)self->m_owner)->getType()) {
    case 0:
        self->m_unk3C = 0;
        self->m_unk40 = 0x56;
        break;
    case 1:
        self->m_unk3C = 1;
        self->m_unk40 = 0x4F;
        break;
    case 2:
        self->m_unk3C = 2;
        self->m_unk40 = 0x53;
        break;
    }
    func_00167230(self, 1, 0.39269907027482986f);
    self->m_unk04 = 0;
    self->m_unk38 = 0;
    self->m_unk44 = 0;
    int idx = func_0010423C(0, 2);
    self->m_unk30 = 0;
    self->m_unk3A = D_002F1068[idx];
}

// NON_MATCHING: 80/100 differ, 9 relocs differ (size 0x190, game 0x194), 18 edits
#ifdef NON_MATCHING
struct DwfAchrView { unsigned char m_pad[0x3EC]; int m_unk3EC; };
extern int D_007812C0;
extern const int D_002F1070[];
extern "C" int func_001CBEDC(void *, unsigned int);
extern "C" int func_001693EC(EmyOut *, int, int, int);
extern "C" int func_00144244(void);
extern "C" void func_0016947C(EmyOut *);
extern "C" int DwfOutStared__vfunc_03(DwfOutStared *self)
{
    int ret = -1;

    switch (self->m_unk04) {
    case 0:
        if (self->m_unk28 != 0) {
            ((EmyOut *)self->m_owner->m_unk1F8)->m_unk04 = 0;
            DwfAchrView *achr = (DwfAchrView *)self->m_unk08;
            int flags = achr->m_unk3EC;
            int motion;
            if (flags & 8) {
                if (flags & 0x10) {
                    motion = 0x26;
                    goto play;
                }
            }
            if (self->m_unk3C == 2) {
                int id;
                func_001DA228(achr, 0x67, &id);
                if (func_001CBEDC(&D_007812C0, id) == 0xA2E) {
                    motion = 0x50;
                    goto play;
                }
            }
            if (func_0010423C(0, 0x63) < 0x1E) {
                motion = 0x25;
            } else {
                motion = self->m_unk40;
            }
        play:
            func_001687BC(self, motion, 0x100);
            self->m_unk04 = 1;
        }
        break;
    case 1:
        func_001693EC(self, 8, 0x18, 9);
        int done;
        if (func_00144244() == 0) {
            if (self->m_unk44 == 0) {
                self->m_unk44 = 1;
                self->m_unk38 = 0;
            }
            self->m_unk38++;
            done = (unsigned short)self->m_unk38 > (unsigned int)self->m_unk3A / 10U;
        } else {
            self->m_unk38++;
            done = (unsigned short)self->m_unk38 > self->m_unk3A;
        }
        if (done) {
            func_0016947C(self);
            ret = D_002F1070[self->m_unk3C];
        }
        break;
    }

    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutAtkFar", DwfOutStared__vfunc_03);
#endif

void DwfOutStared::exit()
{
    func_00166AD0();
}

void DwfOutWin::enter()
{
    DwfOutWin *self = this;
    if (*(int *)((char *)D_007B205C + 0x5CC) != 0) {
        func_001687BC(self, 0x44, 0);
        func_00166EB4(self, 0x64);
        self->m_unk38 = 0;
        return;
    }
    if ((unsigned int)self->m_unk10 >= 2U) {
        func_00166DA4(self, 0x64);
    }
    float dist = func_001044B8(100.0f, 200.0f);
    self->m_unk3C = dist;
    func_00166F50(self, self->m_unk14, dist);
    self->m_unk04 = 0;
}

int DwfOutWin::exec()
{
    DwfOutWin *self = this;
    if (*(int *)((char *)D_007B205C + 0x5CC) != 0) {
        func_00160E44(self);
    } else {
        func_00160D94(self);
    }
    return -1;
}

extern "C" void func_00160D94(DwfOutWin *self)
{
    if (self->m_unk04 == 0 && self->m_unk24 != 0) {
        func_00202F10(self->m_owner->m_unk1F0);
        register EmyOut *receiver PS2_REG("$4") = self;
        char *obj = (char *)self->m_unk08;
        register int animFlags PS2_REG("$6") = 0x100;
        int f;
        int b1;
        do {
            f = *(int *)(obj + 0x3EC);
            b1 = f & 0x10;
        } while (0);
        int b0 = f & 8;
        if (b0 && b1) {
            func_001687BC(receiver, 0xA, animFlags);
        } else {
            func_001687BC(receiver, 0x15, animFlags);
            int snd = func_001694CC(self, 0xD);
            self->m_unk2C = snd;
            func_00180EEC(&D_007B2580, snd, 1);
        }
        self->m_unk04 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/unk/DwfOutAtkFar", func_00160E44);

void DwfOutWin::exit()
{
    func_00166AD0();
}

#ifdef NON_MATCHING
extern "C" void DwfOutParts__vfunc_02(EmyOut *self)
{
    int f = *(int *)((char *)self->m_unk08 + 0x3EC);
    int b1 = f & 0x10;
    int b0 = f & 8;
    int motion;
    if (b0 && b1) {
        motion = 0xA;
    } else {
        int f2 = *(int *)((char *)self->m_unk08 + 0x3EC);
        int b3 = f2 & 0x10;
        int b2 = f2 & 8;
        if (b2 || b3) {
            motion = 1;
        } else {
            motion = 0x14;
        }
    }
    self->m_unk04 = 0;
    func_001687BC(self, motion, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutAtkFar", DwfOutParts__vfunc_02);
#endif

int DwfOutParts::exec()
{
    return -1;
}

void DwfOutParts::exit()
{
    func_00166AD0();
}

void DwfOutTest::enter()
{
    DwfOutTest *self = this;
    self->m_unk04 = 0;
    func_001680A0(self, 6, 0);
}

int DwfOutTest::exec()
{
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1048);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1058);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1068);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1070);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1080);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1090);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F10A0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F10B0);
