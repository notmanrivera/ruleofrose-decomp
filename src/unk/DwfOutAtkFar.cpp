#include "include_asm.h"
#include "unk/DwfOutAtkFar.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "unk/DwfMain.h"
#include "game/gamsnd.h"
extern float D_002F1090[];
extern "C" void func_001D89C4(ObjStat *, float *);
struct EmyOutView;
extern GamTaskMan D_007A3D80;
extern "C" void func_00160998(DwfOutAtkFar *, int *);
extern "C" int func_00169BAC(int, int, void *, float, float);
extern "C" int func_001D19A8(int, unsigned int);
extern "C" void func_001DA740(ACHRstat *, int, void *);
extern "C" void func_001683E8(EmyOutView *);
static inline int DwfAnimDone(GamMan *world, EmyOut *obj)
{
    int r = func_001D19A8((int)world, obj->m_unk00);
    if (r) {
        obj->m_owner->m_unk2C = 1;
    }
    return r;
}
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

extern "C" int DwfOutAtkFar__vfunc_03(DwfOutAtkFar *self)
{
    unsigned short s;
    int ret = -1;

    switch (self->m_unk04) {
    case 0:
        if (self->m_unk24 != 0) {
            func_00202F10(self->m_owner->m_unk1F0);
            if (self->m_unk24 == 1) {
                func_00160998(self, &ret);
            } else {
                return 0x17;
            }
        }
        break;
    case 1:
        if (func_001E7D7C(&D_007A3D80, ((DwfObjStatView *)self->m_unk08)->m_unk3E0) == 0) {
            int val;
            func_001DA228((void *)self->m_unk08, 0x67, &val);
            func_001D1410(&D_007812C0, (unsigned int)val, 0x04000000);
            func_0016649C(self->m_owner, 1);
            s = 0xA00;
            func_001DA740((ACHRstat *)self->m_unk08, 0x66, &s);
            val = 0;
            func_001DA740((ACHRstat *)self->m_unk08, 0x67, &val);
            ret = 0x16;
        }
        break;
    case 2:
        {
            register float dist PS2_REG("$f12") = 150.0f;
            register int mode PS2_REG("$4") = 1;
            register float angle PS2_REG("$f13") = 0.39269906282424927f;
            if (func_00169BAC(mode, self->m_unk14, (void *)self->m_unk08, dist, angle) != 0) {
                func_00160998(self, &ret);
            } else if (DwfAnimDone(&D_007812C0, self)) {
                if (self->m_unk3C >= 3 || func_0010423C(0, 0x63) >= 0x28) {
                    self->m_unk04 = 0;
                    func_00166EB4(self, 0x64);
                    func_00166F50(self, self->m_unk14, 150.0f);
                    self->m_unk3C = 0;
                } else {
                    func_001683E8((EmyOutView *)self);
                    self->m_unk3C++;
                }
            }
        }
        break;
    case 3:
        ret = 0x17;
        break;
    }

    return ret;
}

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
    switch ((unsigned int)((EmyMainVtbl3 *)self->m_owner)->getType()) {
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
    if (((DwfGameStateView *)D_007B205C)->m_unk5CC != 0) {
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
    if (((DwfGameStateView *)D_007B205C)->m_unk5CC != 0) {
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

static inline void DwfWinClearFlags(DwfOutWin *self)
{
    func_0016649C(self->m_owner, 0);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x40);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x10000000);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
}

extern "C" void func_00160E44(DwfOutWin *self)
{
    unsigned short s;
    int val;
    switch (self->m_unk04) {
    case 0:
        if (((DwfGameStateView *)D_007B205C)->m_unk5D0 != 0 || self->m_owner->m_unk14 != 0) {
            func_001687BC(self, 8, 0);
            self->m_unk04 = 1;
        } else if (!DwfAnimDone(&D_007812C0, self)) {
            if (++self->m_unk38 == 0x11) {
                func_001694CC(self, 2);
            }
        } else {
            self->m_unk38 = 0;
            func_001687BC(self, 0x44, 0);
            func_001D89C4((ObjStat *)self->m_unk08, D_002F1090);
        }
        break;
    case 1:
        DwfWinClearFlags(self);
        func_0016649C(self->m_owner, 0);
        if (DwfAnimDone(&D_007812C0, self)) {
            DwfAtkFarParam arg;
            arg.m_target = self->m_unk14;
            arg.m_unk08 = 0x15;
            arg.m_angle = 1.5707963109016418f;
            arg.m_dist = 20.0f;
            func_001F9D90(self->m_unk00, &arg);
            func_001694CC(self, 0xB);
            self->m_unk04 = 2;
        }
        break;
    case 2:
        DwfWinClearFlags(self);
        {
            int taskId = ((DwfObjStatView *)self->m_unk08)->m_unk3E0;
            if (func_001E7D7C(&D_007A3D80, taskId) == 0) {
            func_001DA228((void *)self->m_unk08, 0x67, &val);
            func_001D1410(&D_007812C0, (unsigned int)val, 0x04000000);
            s = 0xA00;
            func_001DA740((ACHRstat *)self->m_unk08, 0x66, &s);
            val = 0;
            func_001DA740((ACHRstat *)self->m_unk08, 0x67, &val);
            self->m_unk04 = 4;
            func_001687BC(self, 0xD, 0);
            }
        }
        break;
    case 4:
        DwfWinClearFlags(self);
        break;
    }
}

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
