#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "emy/emy.h"
struct DwfOutIrritate;
struct EmyOut;
extern int D_002F11A8[];
extern "C" float func_00161DA8(void);
extern "C" int func_00161F28(DwfOutIrritate *self);
extern "C" int func_001679B4(EmyOut *self, unsigned int, int, float, float);
extern "C" int func_001D19A8(void *world, unsigned int oid);

struct EmyMainVtbl3 {
    unsigned char m_pad[0x200];
    virtual void v1();
    virtual void v2();
    virtual int getType();
};

struct DwfOutFort : public EmyOut {
    int m_unk38;                        // +0x38: dwarf variant (0..2)
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
};

struct DwfOutIrritate : public EmyOut {
    int m_unk38;                        // +0x38: dwarf variant (0..2)
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
};

struct DwfOutDead : public EmyOut {
    int m_unk38;                        // +0x38: dwarf variant (0..2)
    int m_unk3C;                        // +0x3C
};

struct DwfObjStatView : public EmyObjStatView {
    unsigned char m_pad128[0x2C4];      // +0x128
    int m_partsFlags;                   // +0x3EC
};

extern float D_002F1148[];
extern int D_006FE6A0;
extern void *D_007A3350;
extern unsigned short D_007A34CC;

extern "C" float func_0010A650__8DogActor(void *);
extern "C" void func_00166AD0(EmyOut *);
extern "C" void func_00167230(EmyOut *, int, float);
extern "C" float func_00167E38(EmyOut *);
extern "C" void func_001687BC(EmyOut *, int, int);
extern "C" void func_0016913C(EmyOut *);
extern "C" void func_001694CC(EmyOut *, int);
extern "C" int func_00169BAC(int, int, int, float, float);
extern "C" int func_001CBE38(void *, int);
extern "C" float X_sinf(float) asm("sinf");
extern "C" float X_cosf(float) asm("cosf");

#ifdef NON_MATCHING
extern "C" void DwfOutFort__vfunc_02(DwfOutFort *self)
{
    int type = ((EmyMainVtbl3 *)self->m_owner)->getType();
    if (type == 1) {
        self->m_unk38 = 1;
    } else if (type == 0) {
        self->m_unk38 = 0;
    } else if (type == 2) {
        self->m_unk38 = 2;
    }
    self->m_unk48 = 0;
    self->m_unk10 = 0;
    self->m_unk14 = D_007A3350 ? *(int *)((char *)D_007A3350 + 0x100) : 0;
    self->m_unk40 = !((double)func_00167E38(self) < 1.5707963267948966);
    func_00167230(self, 0, 0.39269906282424927f);
    self->m_unk04 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutFort__vfunc_02);
INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F10C0);
#endif

INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutFort__vfunc_03);

extern "C" void DwfOutFort__vfunc_04(EmyOut *self)
{
    func_00166AD0(self);
}

extern "C" int func_00161AAC(DwfOutFort *self)
{
    if (func_00169BAC(1, self->m_unk14, self->m_unk08, D_002F1148[self->m_unk38] + 20.0f, 0.39269906282424927f) != 0) {
        func_001694CC(self, 0xB);
        func_001687BC(self, 0x48, 0);
        self->m_unk3C = 0;
        func_0016913C(self);
        *(int *)((char *)self->m_owner->m_unk1F8 + 4) = 0;
        return 1;
    }
    return 0;
}

extern "C" void DwfOutIrritate__vfunc_02(DwfOutIrritate *self)
{
    int type = ((EmyMainVtbl3 *)self->m_owner)->getType();
    if (type != 1)
    {
        bool cond = type == 0;
        if (!cond) {
            if (type == 2) {
                self->m_unk38 = 2;
            }
        } else {
            self->m_unk38 = 0;
        }
        func_00167230(self, 0, 0.3141592741012573f);
        self->m_unk04 = 0;
    }
    else
    {
        self->m_unk38 = 1;
        func_00167230(self, 0, 0.3141592741012573f);
        self->m_unk04 = 0;
    }
    self->m_unk3C = 0;
}

static inline int DwfAnimDone(void *world, EmyOut *obj)
{
    int r = func_001D19A8(world, obj->m_unk00);
    if (r) {
        obj->m_owner->m_unk2C = 1;
    }
    return r;
}

extern "C" int DwfOutIrritate__vfunc_03(DwfOutIrritate *self)
{
    int flags = ((DwfObjStatView *)self->m_unk08)->m_partsFlags;
    if (flags & 8) {
        return D_002F11A8[self->m_unk38];
    }
    if (flags & 0x10) {
        return D_002F11A8[self->m_unk38];
    }
    switch (self->m_unk04) {
    case 0:
        if (self->m_unk28 != 0) {
            ((EmyOut *)self->m_owner->m_unk1F8)->m_unk04 = 0;
            if (func_00161F28(self) == 0) {
                return D_002F11A8[self->m_unk38];
            }
        }
        break;
    case 1:
        {
            int hit = func_001679B4(self, self->m_unk14, 1, func_00161DA8() + 50.0f, 0.7853981405496597f);
            if (hit != 0) {
                ((EmyOut *)self->m_owner->m_unk1F8)->m_unk04 = 0;
                if (hit != 1 || func_00161F28(self) == 0) {
                    return D_002F11A8[self->m_unk38];
                }
            }
        }
        break;
    case 2:
        if (DwfAnimDone(&D_007812C0, self)) {
            if (--self->m_unk40 != 0) {
                func_001687BC(self, self->m_unk3C, 0);
            } else {
                func_00167230(self, 0, 0.31415925174951553f);
                self->m_unk04 = 0;
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&D_007812C0, self)) {
            func_00167230(self, 0, 0.31415925174951553f);
            self->m_unk04 = 0;
        }
        break;
    }
    return -1;
}

extern "C" void DwfOutIrritate__vfunc_04(EmyOut *self)
{
    func_00166AD0(self);
}

extern "C" float func_00161DA8(void)
{
    float base;
    switch (D_007A34CC) {
    case 0xA00:
        base = 50.0f;
        break;
    case 0xA36:
    case 0xA37:
    case 0xA38:
    case 0xA3D:
        base = 110.0f;
        break;
    case 0xA39:
    case 0xA3A:
    case 0xA3C:
        base = 130.0f;
        break;
    case 0xA3B:
        base = 170.0f;
        break;
    case 0xB59:
        base = 170.0f;
        break;
    case 0xA3E:
    case 0xA3F:
    default:
        base = 50.0f;
        break;
    }
    return base + 10.0f;
}

#ifdef NON_MATCHING
extern "C" void func_00161E74(EmyOut *self, float *pos, float f1, float f2)
{
    int actorIdx = func_001CBE38(&D_007812C0, self->m_unk00);
    float ang = func_0010A650__8DogActor((char *)&D_006FE6A0 + actorIdx * 0x4D0);
    float s = X_sinf(ang);
    float c = X_cosf(ang);
    pos[0] += f1 * s + f2 * c;
    pos[2] += f1 * c - f2 * s;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", func_00161E74);
#endif

// NON_MATCHING: 64/125 differ, 2 relocs differ (size 0x1F4, game 0x1F0), 27 edits
#ifdef NON_MATCHING
extern int D_002F11B8[];
extern "C" void func_00166B74(EmyOut *, float *);
extern "C" void func_0016A6B4(float *);
extern "C" int func_00169BAC(int, int, int, float, float);
extern "C" void func_001687BC(EmyOut *, int, int);
extern "C" int func_00169A98(float *, float *, float);
extern "C" void func_00166F50(EmyOut *, int, float);
extern "C" int func_0010423C(int, int);
extern "C" void func_001694CC(EmyOut *, int);
extern "C" int func_00161F28(DwfOutIrritate *self)
{
    float sp0[4] __attribute__((aligned(16)));
    float sp10[4] __attribute__((aligned(16)));
    int state;

    func_00166B74(self, sp0);
    func_0016A6B4(sp10);
    float range = func_00161DA8();
    int oid = D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0;
    if (func_00169BAC(0, oid, self->m_unk08, range, 3.1415926f) != 0) {
        int i = 0;
        self->m_unk40 = 0;
    loop:
        if (self->m_unk40 == 0) {
            i++;
            if (i >= 3) {
                return 0;
            }
            goto loop;
        }
        int motion = D_002F11B8[i];
        self->m_unk3C = motion;
        func_001687BC(self, motion, 0);
        state = 2;
    } else if (func_00169A98(sp0, sp10, range + 200.0f) == 0) {
        int oid2 = D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0;
        func_00166F50(self, oid2, 10.0f);
        state = 1;
    } else {
        int r = func_0010423C(0, 0x63);
        int motion;
        if (r < 0xA) {
            motion = 2;
            if (self->m_unk3C != 0) {
                motion = self->m_unk3C;
            }
        } else if (r < 0x1E) {
            motion = 2;
        } else {
            int prev = self->m_unk3C;
            if (r < 0x37) {
                motion = (prev == 0x10) ? 0x10 : 0x11;
            } else if (r < 0x50) {
                motion = (prev == 0x11) ? 0x11 : 0x10;
            } else {
                motion = (prev == 0) ? 2 : 6;
            }
        }
        self->m_unk3C = motion;
        func_001687BC(self, motion, 0);
        if (motion != 2) {
            func_001694CC(self, 0xD);
        }
        state = 3;
    }
    self->m_unk04 = state;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", func_00161F28);
#endif

// NON_MATCHING: 138/156 differ, 15 relocs differ (size 0x270, game 0x27C), 30 edits
#ifdef NON_MATCHING
extern char D_006FBD80[];
struct DwfDeadEffParam {
    int m_kind;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    float m_pos[3];
    int m_posW;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
extern "C" int func_001D890C(ACHRstat *, float *);
extern "C" float func_001D7DE4(void *, float *);
extern "C" int func_00176CC8(void *, void *);
extern "C" void func_0016913C(EmyOut *);
extern "C" void func_001D1410(void *, unsigned int, unsigned int);
extern "C" void func_001D10D0(void *, unsigned int, unsigned int);
extern "C" void func_00165570(EmyMain *);
extern "C" void func_001687BC(EmyOut *theOut, int theMtn, int theFlg);
extern "C" void func_001DA228(ACHRstat *, int, void *);
extern "C" int func_001042EC(int, int, int);
extern "C" void func_001DA740(ACHRstat *, int, void *);
static inline int DwfHasBit0Val(int f)
{
    int v = f & 1;
    return v != 0;
}
extern "C" void DwfOutDead__vfunc_02(DwfOutDead *self)
{
    unsigned short sp0;
    float pos[4];
    DwfDeadEffParam param;
    int off = 0x837E0;

    int type = ((EmyMainVtbl3 *)self->m_owner)->getType();
    if (type == 1) {
        self->m_unk38 = type;
    } else if (type == 0) {
        self->m_unk38 = 0;
    } else if (type == 2) {
        self->m_unk38 = type;
    }
    func_001D890C((ACHRstat *)self->m_unk08, pos);
    float y = func_001D7DE4(&D_007812C0, pos);
    param.m_pos[0] = pos[0];
    param.m_pos[1] = y;
    param.m_pos[2] = pos[2];
    param.m_rot[0] = -1.0f;
    param.m_rot[2] = 100.0f;
    param.m_num = 0x5A;
    param.m_posW = 0;
    param.m_rot[1] = 0.0f;
    param.m_kind = 3;
    param.m_unk08 = 0;
    func_00176CC8(D_006FBD80 + off, &param);
    func_0016913C(self);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x40);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x10000000);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
    self->m_unk3C = 0;
    func_00165570(self->m_owner);
    ((EmyObjStatView *)self->m_unk08)->m_flags |= 0x400;
    ((EmyObjStatView *)self->m_unk08)->m_flags |= 0x2000;
    func_001687BC(self, (self->m_owner->m_unk18 != 0) ? 0x12 : 0x13, 0x100);
    func_001DA228((ACHRstat *)self->m_unk08, 0x5E, &sp0);
    if (sp0 != 0 && self->m_owner->m_unk1C8 == 0) {
        int flags = ((DwfObjStatView *)self->m_unk08)->m_partsFlags;
        if (flags & 2) {
            if (flags & 4) {
                if (DwfHasBit0Val(flags)) {
                    self->m_unk04 = 3;
                    return;
                }
                if (flags & 8) {
                    if (flags & 0x10) {
                        self->m_unk04 = 3;
                        return;
                    }
                }
                goto drop;
            }
        }
        if (flags & 8) {
            if (flags & 0x10) {
                if (DwfHasBit0Val(flags)) {
                    self->m_unk04 = 3;
                    return;
                }
            }
        }
    drop:
        self->m_unk04 = 0;
        sp0 -= func_001042EC(1, sp0, 4);
        func_001DA740((ACHRstat *)self->m_unk08, 0x5E, &sp0);
        self->m_unk3C = func_001042EC(0xFA, 0x1D4C, 4);
        return;
    }
    self->m_unk04 = 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutDead__vfunc_02);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1130);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1138);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1148);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1158);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1160);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1170);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1180);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F1190);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11A8);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11B8);

// NON_MATCHING: 125/163 differ, 15 relocs differ (size 0x28C, game 0x29C), 32 edits
#ifdef NON_MATCHING
extern int D_002F11F8[];
extern int *D_007B205C;
extern "C" void func_001DA740(ACHRstat *obj, int kind, void *val);
extern "C" void func_001D10D0(void *world, unsigned int oid, unsigned int flg);
extern "C" void func_001D1410(void *world, unsigned int oid, unsigned int flg);
extern "C" void func_001687BC(EmyOut *out, int mtn, int flg);
extern "C" void func_001689E8(EmyOut *out);
extern "C" int DwfOutDead__vfunc_03(DwfOutDead *self)
{
    int ret = -1;
    int motion;
    int nextState;
    int flags;
    switch (self->m_unk04) {
    case 4:
        break;
    case 0:
        if (self->m_unk3C-- == 1) {
            int val;
            ((EmyObjStatView *)self->m_unk08)->m_flags &= ~0x2000;
            val = self->m_owner->m_unk1D8;
            func_001DA740((ACHRstat *)self->m_unk08, 0x1B, &val);
            EmyMain *owner = self->m_owner;
            if (owner->m_unk18 != 0) {
                nextState = 1;
                motion = 0x34;
                goto set_state;
            }
            flags = ((DwfObjStatView *)self->m_unk08)->m_partsFlags;
            if (flags & 8) {
                if (flags & 0x10) {
                    owner->m_unk0C = 1;
                    ((EmyObjStatView *)self->m_unk08)->m_flags &= ~0x400;
                    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x40);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x10000000);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
                    ret = D_002F11F8[self->m_unk38];
                    motion = 0xA;
                    goto call_87BC;
                }
            }
            goto set_30;
        }
        break;
    case 1:
        if (DwfAnimDone(&D_007812C0, self)) {
            flags = ((DwfObjStatView *)self->m_unk08)->m_partsFlags;
            if (flags & 8) {
                if (flags & 0x10) {
                    self->m_owner->m_unk0C = 1;
                    ((EmyObjStatView *)self->m_unk08)->m_flags &= ~0x400;
                    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x40);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x10000000);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
                    ret = D_002F11F8[self->m_unk38];
                    motion = 0xA;
                    goto call_87BC;
                }
            }
        set_30:
            nextState = 2;
            motion = 0x30;
        set_state:
            self->m_unk04 = nextState;
        call_87BC:
            func_001687BC(self, motion, 0);
        }
        break;
    case 2:
        if (DwfAnimDone(&D_007812C0, self)) {
            self->m_owner->m_unk0C = 1;
            ((EmyObjStatView *)self->m_unk08)->m_flags &= ~0x400;
            func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x40);
            func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x10000000);
            func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
            ret = D_002F11F8[self->m_unk38];
        }
        break;
    case 3:
        func_001689E8(self);
        D_007B205C[self->m_owner->m_unk04 + 0x33]++;
        self->m_unk04 = 4;
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutDead__vfunc_03);
#endif

extern "C" void DwfOutDead__vfunc_04(EmyOut *self)
{
    ((EmyObjStatView *)self->m_unk08)->m_flags &= ~0x400;
    func_00166AD0(self);
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11E8);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11F8);
