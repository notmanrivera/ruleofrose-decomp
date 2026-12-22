#include "include_asm.h"
#include "unk/TskEnemyTurn.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "unk/DwfOutFort.h"
#include "unk/DwfMain.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
#include "unk/001D1BEC.h"
#include "sdk/math.h"
#include "mag/magsystem.h"
#include "mag/magscenewin.h"
#include "game/gamstat.h"
#include "snd/sndman.h"
struct EmyOut;
extern int D_002F11A8[];
extern "C" float func_00161DA8(DwfOutIrritate *self);
extern "C" int func_00161F28(DwfOutIrritate *self);



extern float D_002F1148[];
extern const int D_002F1158[];
extern const int D_002F1160[];
extern const int D_002F1170[];
extern const int D_002F1180[];
extern int D_007A34CC;

extern "C" float func_00167E38(EmyOut *);
extern "C" void func_0016913C(EmyOut *);

#ifdef NON_MATCHING
extern "C" void DwfOutFort__vfunc_02(DwfOutFort *self)
{
    int type = ((EmyMainVCall *)self->m_owner)->getType();
    if (type == 1) {
        self->m_unk38 = 1;
    } else if (type == 0) {
        self->m_unk38 = 0;
    } else if (type == 2) {
        self->m_unk38 = 2;
    }
    self->m_unk48 = 0;
    self->m_targetKind = 0;
    self->m_targetOid = D_007A3350 ? D_007A3350->m_oid : 0;
    self->m_unk40 = !((double)func_00167E38(self) < 1.5707963267948966);
    func_00167230(self, 0, 0.39269906282424927f);
    self->m_step = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutFort__vfunc_02);
INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F10C0);
#endif

extern "C" int func_0010423C(int, int);
extern "C" int func_001636E4(EmyManager *self, int idx);
extern "C" void func_00163700(EmyManager *self, int idx, int val);
extern "C" void func_00163720(EmyManager *self, int idx);
extern "C" void func_001D8A8C(ObjStat *, float *);
extern "C" int func_00161AAC(DwfOutFort *self);

static inline int DwfFortAnimDone(GamMan *world, EmyOut *obj)
{
    int r = func_001D19A8(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline bool DwfChkDamage(EmyOut *self, int flg)
{
    ACHRstat *stat = (ACHRstat *)self->m_objStat;
    return (stat->m_damageFlg[0] & flg) != 0;
}

int DwfOutFort::exec()
{
    DwfOutFort *self = this;
    int ret = -1;
    int actor = func_001CBE38(&D_007812C0, self->m_id);
    ACHRstat *stat = (ACHRstat *)self->m_objStat;
    if (DwfChkDamage(self, 8) && DwfChkDamage(self, 16)) {
        return D_002F1170[self->m_unk38];
    }
    if (DwfChkDamage(self, 2) && DwfChkDamage(self, 4)) {
        return D_002F1170[self->m_unk38];
    }
    switch (self->m_step) {
    case 0:
        if (func_00161AAC(self) != 0) {
            self->m_step = 1;
        } else if (self->m_unk28 != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            func_0016834C(self);
            self->m_step = 0xB;
        }
        break;
    case 1:
        self->m_unk3C++;
        if (DwfFortAnimDone(&D_007812C0, self) == 0) {
            if (self->m_unk3C >= 0x11 && self->m_unk3C <= 0x17) {
                if (func_00169BAC(D_002F1148[self->m_unk38], 0.5235987901687622f, 0, self->m_targetOid, (ACHRstat *)self->m_objStat) == 0) {
                    break;
                }
                if (func_0013166C(D_006E9840.getScene(), 0x16, 0) != 0) {
                    break;
                }
                if (D_007812C0.chkSysFlg(0x2000) || !D_007812C0.chkSysFlg(4)) {
                    break;
                }
                int target = func_001CBE38(&D_007812C0, self->m_targetOid);
                if ((double)func_00167E38(self) < 1.5707963267948966) {
                    self->m_unk40 = 0;
                    self->m_unk44 = D_006E9840.getScene()->m_actor[target].getNodeIndexByName("p_sp_f");
                } else {
                    self->m_unk40 = 1;
                    self->m_unk44 = D_006E9840.getScene()->m_actor[target].getNodeIndexByName("p_sp_b");
                }
                if (func_001636E4(&D_007B2140, self->m_unk40) != 0) {
                    break;
                }
                self->m_owner->setThinkEnable(0);
                func_001D1410(&D_007812C0, self->m_id, 0x40);
                func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
                func_001D10D0(&D_007812C0, self->m_id, 0x400);
                func_00163700(&D_007B2140, self->m_unk40, self->m_id);
                self->m_owner->m_unk150 = 1;
                float pos[4];
                float rot[4];
                pos[0] = pos[1] = pos[2] = pos[3] = 0.0f;
                rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
                func_001D89C4((ObjStat *)self->m_objStat, pos);
                func_001D8A8C((ObjStat *)self->m_objStat, rot);
                D_006E9840.attachActor(actor, target, self->m_unk44);
                func_0013166C(D_006E9840.getScene(), 0, 0);
                func_001687BC(self, D_002F1158[self->m_unk40], 0x100);
                self->m_step = 3;
            }
        } else {
            func_001D10D0(&D_007812C0, self->m_id, 0x40);
            func_001D1410(&D_007812C0, self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            func_001D1410(&D_007812C0, self->m_id, 0x4000000);
            func_001687BC(self, 0x30, 0);
            self->m_step = 0xA;
        }
        break;
    case 3:
        if (func_0010423C(0, 0x63) < 4) {
            func_001694CC(self, 5);
            func_001FAC60(0xBU, self->m_id, 0, 0, 0xF, self->m_targetOid, 0);
            self->m_step = 4;
        }
        if (D_006E9840.func_00118FEC() == 3 && ++self->m_unk48 > D_002F1160[self->m_unk38]) {
            self->m_unk48 = 0;
            func_0013166C(D_006E9840.getScene(), 1, 0);
            D_006E9840.attachActor(actor, -1, 0);
            func_00163720(&D_007B2140, self->m_unk40);
            self->m_owner->m_unk150 = 0;
            func_00168EA0(self, &self->m_unk44, &self->m_unk40);
            func_001D10D0(&D_007812C0, self->m_id, 0x4000000);
            func_001687BC(self, self->m_unk40 == 0 ? 0x3B : 0x3A, 0);
            self->m_step = 5;
        }
        break;
    case 4:
        if (func_001E7D7C(&D_007A3D80, stat->m_actionTaskID) == 0) {
            func_001687BC(self, D_002F1158[self->m_unk40], 0x100);
            self->m_step = 3;
        }
        break;
    case 5:
        if (DwfFortAnimDone(&D_007812C0, self) != 0) {
            func_001D10D0(&D_007812C0, self->m_id, 0x40);
            func_001D1410(&D_007812C0, self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            func_001D1410(&D_007812C0, self->m_id, 0x4000000);
            func_001687BC(self, func_0010423C(0, 2) + 0x2B, 0);
            self->m_owner->m_unk10 = 1;
            self->m_step = 6;
        }
        break;
    case 6:
        if (DwfFortAnimDone(&D_007812C0, self) != 0) {
            func_001687BC(self, 0x34, 0);
            self->m_step = 7;
        }
        break;
    case 7:
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        if (DwfFortAnimDone(&D_007812C0, self) != 0) {
            func_001687BC(self, 0x30, 0);
            self->m_owner->m_unk10 = 0;
            self->m_step = 0xA;
        }
        break;
    case 0xA:
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        if (DwfFortAnimDone(&D_007812C0, self) != 0) {
            self->m_owner->setThinkEnable(1);
            ret = D_002F1180[self->m_unk38];
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
        }
        break;
    case 0xB:
        if (func_00161AAC(self) != 0) {
            self->m_step = 1;
        } else if (func_001672E8(self, 0.5235987901687622f, self->m_targetOid) == 0) {
            func_00167230(self, 0, 0.39269906282424927f);
            self->m_step = 0;
        }
        break;
    }
    return ret;
}

void DwfOutFort::exit()
{
    DwfOutFort *self = this;
    func_00166AD0(self);
}

extern "C" int func_00161AAC(DwfOutFort *self)
{
    if (func_00169BAC(D_002F1148[self->m_unk38] + 20.0f, 0.39269906282424927f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
        func_001694CC(self, 0xB);
        func_001687BC(self, 0x48, 0);
        self->m_unk3C = 0;
        func_0016913C(self);
        self->m_owner->m_turnTask->m_active = 0;
        return 1;
    }
    return 0;
}

void DwfOutIrritate::enter()
{
    DwfOutIrritate *self = this;
    int type = ((EmyMainVCall *)self->m_owner)->getType();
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
        self->m_step = 0;
    }
    else
    {
        self->m_unk38 = 1;
        func_00167230(self, 0, 0.3141592741012573f);
        self->m_step = 0;
    }
    self->m_unk3C = 0;
}

static inline int DwfAnimDone(GamMan *world, EmyOut *obj)
{
    int r = func_001D19A8(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

int DwfOutIrritate::exec()
{
    DwfOutIrritate *self = this;
    int flags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (flags & 8) {
        return D_002F11A8[self->m_unk38];
    }
    if (flags & 0x10) {
        return D_002F11A8[self->m_unk38];
    }
    switch (self->m_step) {
    case 0:
        if (self->m_unk28 != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            if (func_00161F28(self) == 0) {
                return D_002F11A8[self->m_unk38];
            }
        }
        break;
    case 1:
        {
            int hit = func_001679B4(self, self->m_targetOid, 1, func_00161DA8(self) + 50.0f, 0.7853981405496597f);
            if (hit != 0) {
                self->m_owner->m_turnTask->m_active = 0;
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
                self->m_step = 0;
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&D_007812C0, self)) {
            func_00167230(self, 0, 0.31415925174951553f);
            self->m_step = 0;
        }
        break;
    }
    return -1;
}

void DwfOutIrritate::exit()
{
    DwfOutIrritate *self = this;
    func_00166AD0(self);
}

extern "C" float func_00161DA8(DwfOutIrritate *self)
{
    float base;
    switch (*(unsigned short *)&D_007A34CC) {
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

extern "C" void func_00161E74(EmyOut *self, float *pos, float f1, float f2)
{
    int actorIdx = func_001CBE38(&D_007812C0, self->m_id);
    float rot[8];
    rot[1] = D_006FE6A0[actorIdx].func_0010A650();
    float s = sinf(rot[1]);
    float c = cosf(rot[1]);
    pos[0] += f1 * s + f2 * c;
    pos[2] += f1 * c - f2 * s;
}

// NON_MATCHING: 53/125 differ, 2 relocs differ (size 0x1F4, game 0x1F0), 18 edits
#ifdef NON_MATCHING
extern int D_002F11B8[];
extern "C" int func_00166F50(EmyOut *, int, float);
extern "C" int func_0010423C(int, int);
extern "C" int func_00161F28(DwfOutIrritate *self)
{
    float sp0[4];
    float sp10[4];
    int state;

    func_00166B74(self, sp0);
    func_0016A6B4(sp10);
    float range = func_00161DA8(self);
    int oid = D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0;
    if (func_00169BAC(range, 3.1415926f, 0, oid, (ACHRstat *)self->m_objStat) != 0) {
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
            int prev = self->m_unk3C;
            motion = 2;
            if (prev != 0) {
                motion = prev;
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
    self->m_step = state;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", func_00161F28);
#endif

// NON_MATCHING: 140/160 differ, 15 relocs differ (size 0x280, game 0x27C), 4 edits
#ifdef NON_MATCHING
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
extern "C" float func_001D7DE4(GamMan *, float *);
extern "C" void func_0016913C(EmyOut *);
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

    int type = ((EmyMainVCall *)self->m_owner)->getType();
    if (type != 1) {
        bool isZero = type == 0;
        if (!isZero) {
            if (type == 2) {
                self->m_unk38 = type;
            }
        } else {
            self->m_unk38 = 0;
        }
    } else {
        self->m_unk38 = 1;
    }
    func_001D890C((ACHRstat *)self->m_objStat, pos);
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
    func_00176CC8(D_006FBD80.getEffMan(), (Eff0Arg *)&param);
    func_0016913C(self);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x40);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x400);
    self->m_unk3C = 0;
    func_00165570(self->m_owner);
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    func_001687BC(self, (self->m_owner->m_unk18 != 0) ? 0x12 : 0x13, 0x100);
    func_001DA228((ACHRstat *)self->m_objStat, 0x5E, &sp0);
    if (sp0 != 0 && self->m_owner->m_groupNo == 0) {
        if (((ACHRstat *)self->m_objStat)->hasDamageFlag(2) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(4)) {
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1)) {
                self->m_step = 3;
                return;
            }
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
                self->m_step = 3;
                return;
            }
        } else if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
            if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1)) {
                self->m_step = 3;
                return;
            }
        }
        self->m_step = 0;
        sp0 -= func_001042EC(1, sp0, 4);
        func_001DA740((ACHRstat *)self->m_objStat, 0x5E, &sp0);
        self->m_unk3C = func_001042EC(0xFA, 0x1D4C, 4);
        return;
    }
    self->m_step = 3;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutDead__vfunc_02);
#endif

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
extern "C" void func_001DA740(ACHRstat *obj, int kind, void *val);
extern "C" int DwfOutDead__vfunc_03(DwfOutDead *self)
{
    int ret = -1;
    int motion;
    int nextState;
    int flags;
    switch (self->m_step) {
    case 4:
        break;
    case 0:
        if (self->m_unk3C-- == 1) {
            int val;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x2000;
            val = self->m_owner->m_maxHp;
            func_001DA740((ACHRstat *)self->m_objStat, 0x1B, &val);
            EmyMain *owner = self->m_owner;
            if (owner->m_unk18 != 0) {
                nextState = 1;
                motion = 0x34;
                goto set_state;
            }
            flags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
            if (flags & 8) {
                if (flags & 0x10) {
                    owner->m_unk0C = 1;
                    ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
                    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x40);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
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
            flags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
            if (flags & 8) {
                if (flags & 0x10) {
                    self->m_owner->m_unk0C = 1;
                    ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
                    func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x40);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
                    func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
                    ret = D_002F11F8[self->m_unk38];
                    motion = 0xA;
                    goto call_87BC;
                }
            }
        set_30:
            nextState = 2;
            motion = 0x30;
        set_state:
            self->m_step = nextState;
        call_87BC:
            func_001687BC(self, motion, 0);
        }
        break;
    case 2:
        if (DwfAnimDone(&D_007812C0, self)) {
            self->m_owner->m_unk0C = 1;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
            func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x40);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
            ret = D_002F11F8[self->m_unk38];
        }
        break;
    case 3:
        func_001689E8(self);
        // m_killCounts[m_unk04], counted the way the game indexes it.
        (*(D_007B205C->m_var + self->m_owner->m_unk04 + GAMVAR_KILLCOUNT))++;
        self->m_step = 4;
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfOutFort", DwfOutDead__vfunc_03);
#endif

void DwfOutDead::exit()
{
    DwfOutDead *self = this;
    ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
    func_00166AD0(self);
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11E8);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutFort", D_002F11F8);
