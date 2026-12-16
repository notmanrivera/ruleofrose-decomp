#include "include_asm.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "dog/dogactor.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "unk/TskEnemyTurn.h"
static inline bool isEmyMotionId(const int &id)
{
    return id < 0xF;
}
extern int D_002F16B8[];
extern int D_002F16C8[];
extern int D_002F16D0[];
extern int D_002F16E0[];
extern int D_002F16F0[];
extern int D_002F16F8[];
extern int D_002F1700[];
extern int D_002F1708[];
extern int D_002F1710[];
extern int D_002F1718[];
extern int D_002F171C[];
extern int D_002F1720[];
extern int D_002F1728[];
extern int D_002F1730[];
extern int D_002F1738[];
extern int D_002F1740[];
extern int D_002F1748[];
extern int D_002F1750[];
extern "C" int func_00144244();
extern "C" void func_0016A7AC(float *);
extern EmyManager D_007B2140;
extern "C" void func_001DA228(void *, int, void *);
extern "C" void func_001DA740(void *, int, ...);
extern "C" void func_001D89C4(void *, float *);
extern "C" void func_001D23F8(GamMan *, int, int);
extern "C" void func_00162B50(EmyManager *, int);
extern "C" void func_001F5680(int, unsigned int);
extern "C" int func_001C6FE0(GamMan *, int, unsigned int, int);
extern "C" int func_001DC48C(void *, int, int, unsigned short *);
extern "C" int func_001CA8E8(GamMan *, unsigned short, int, unsigned short, int, int, int);
extern "C" void func_001CC250(GamMan *, int, unsigned int, unsigned short, int, int);
extern "C" void func_00169810(int, unsigned int);
extern "C" int func_001E5E58(void *, int, int, void *);
extern "C" int func_001E5660(void *, int, int, void *);
static inline void *getGamSnd(GamMan *g) { return g->m_snd; }
extern "C" int func_00169BAC(int, int, void *, float, float);
extern "C" void func_001DA130(void *, int, int);
extern "C" int func_00104394(int, int, int);
static inline float wrap_angle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 2.0 * 3.14159265358979323846;
    }
    if (a > 3.14159265358979323846) {
        a -= 2.0 * 3.14159265358979323846;
    }
    return a;
}
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
struct EmySlot154 {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
    int m_unk18;
};
struct EmyMain154 {
    unsigned char m_pad00[0x154];
    EmySlot154 m_slots[4];
};


struct EmyEntry24 {
    unsigned char m_data[0x18];
};

extern EmyEntry24 D_002F18B8[];
extern int _vt$6EmyOut;

extern "C" void X___builtin_delete(void *) asm("__builtin_delete");
extern "C" int func_0010423C(int, int);
extern "C" int func_00104394(int, int, int);
extern "C" int func_00118FEC__9MagSystem(void *sys);
extern "C" int func_001442D4();
extern "C" void func_00165280(EmyMain *, float *);
extern "C" void func_00165570(EmyMain *);
extern "C" void func_00166AD0(EmyOut *);
extern "C" void func_00168478(EmyOut *);
extern "C" void func_00168520(EmyOut *);
extern "C" void func_0016913C(EmyOut *);
extern "C" int func_00169A98(void *, void *, float);
extern "C" void func_0016A6B4(void *);
extern "C" float func_0026CB00(float, float);
extern "C" int func_001CBEDC(void *, int);
extern "C" void func_001DA130(void *, int, int);

extern "C" void func_00165010(EmyMain *self)
{
    EmyOut *out = self->m_curOut;
    if (out != 0) {
        func_00168478(out);
    }
}

extern "C" void func_00165038(EmyMain *self)
{
    EmyOut *out = self->m_curOut;
    if (out != 0) {
        func_00168520(out);
    }
}

extern "C" void func_00165060(EmyMain *self)
{
    EmyOut *out = self->m_curOut;
    if (out != 0) {
        out->m_unk1C = 0;
    }
}

extern "C" int func_00165074(EmyMain *self, float angle)
{
    int ret = 0;
    float rot[4];
    float pos[4];
    int i;

    switch (self->m_unk1CC) {
    case 1:
        if (self->m_unk1D0 == 0) {
            self->m_unk1CC = 2;
        } else {
            self->m_unk1D0--;
        }
        break;
    case 2:
        ret = 1;
        func_001DA740(self->m_objStat, 5);
        rot[0] = rot[2] = rot[3] = 0.0f;
        rot[1] = angle;
        func_001DA740(self->m_objStat, 6, rot);
        func_001D10D0(&D_007812C0, (unsigned int)self->m_id, 0x40);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x10000000);
        func_001D1410(&D_007812C0, (unsigned int)self->m_id, 0x400);
        func_001DA740(self->m_objStat, 0x1B, &self->m_maxHp);
        self->m_unk1CC = 3;
        self->m_nextState = 0;
        func_00162B50(&D_007B2140, self->m_groupNo);
        self->m_moveTask->resume();
        self->m_turnTask->resume();
        break;
    case 4:
        func_001D890C((ObjStat *)self->m_objStat, pos);
        pos[1] += 0.5f;
        func_001D89C4(self->m_objStat, pos);
        self->m_unk1D2++;
        if (self->m_unk1D2 >= 0x1AU) {
            func_001D23F8(&D_007812C0, self->m_id, 1);
            for (i = 0; i < 5; i++) {
                func_001F5680(self->m_id, i);
            }
            ((EmyObjStatView *)self->m_objStat)->m_flags |= 0x2000;
            ((EmyObjStatView *)self->m_objStat)->m_flags |= 0x400;
            func_001DA740(self->m_objStat, 0x1B, &self->m_maxHp);
            self->m_unk1CC = 1;
        }
        break;
    case 0:
        func_001D23F8(&D_007812C0, self->m_id, 1);
        break;
    case 3:
    case 5:
        break;
    }
    return ret;
}

extern DogActor D_006FE6A0[];
extern "C" int func_001CBE38(void *, unsigned int);

static inline float *getBone_5280(const char *name, float (*mat)[4], DogActor *actor)
{
    actor->vfunc17(mat, actor->getNodeIndexByName(name));
    return mat[3];
}

static inline void copyVec_5280(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

extern "C" void func_00165280(EmyMain *arg0, float *arg1)
{
    float sp[4];
    float mat[4][4];
    float *temp_s3 = (float *)D_007812C0.getACHRstat(arg0->m_id);
    copyVec_5280(arg1, getBone_5280("Bip01 Spine1", mat, &D_006FE6A0[func_001CBE38(&D_007812C0, arg0->m_id)]));
    func_001D890C((ObjStat *)temp_s3, sp);
    arg1[1] = sp[1];
}

extern "C" void func_00165398(EmyMain *self, int arg1, int arg2, int arg3)
{
    func_00165570(self);
    self->m_unk154 = arg1;
    self->m_unk160 = arg2;
    self->m_unk164 = 0;
    self->m_unk168 = 0;
    self->m_unk16C = func_00104394(1, arg3, 4);
}

extern "C" void func_00165404(EmyMain *self, int arg1, int arg2, int arg3)
{
    EmyMain154 *m = (EmyMain154 *)self;
    for (int i = 0; i < 4; i++) {
        if (m->m_slots[i].m_unk00 == 0) {
            m->m_slots[i].m_unk00 = arg1;
            m->m_slots[i].m_unk10 = 0;
            m->m_slots[i].m_unk0C = arg2;
            m->m_slots[i].m_unk14 = 0;
            m->m_slots[i].m_unk18 = func_00104394(1, arg3, 4);
            return;
        }
    }
}

extern "C" void func_00165498(EmyMain *self, int arg1)
{
    EmyMain154 *m = (EmyMain154 *)self;
    for (int i = 0; i < 4; i++) {
        if (m->m_slots[i].m_unk00 == arg1) {
            if (m->m_slots[i].m_unk0C < 3) {
                func_001E5E58(getGamSnd(&D_007812C0), arg1, 8, 0);
            } else {
                func_001E5660(getGamSnd(&D_007812C0), arg1, 8, 0);
            }
            memset(&m->m_slots[i], 0, sizeof(EmySlot154));
        }
    }
}

extern "C" void func_00165570(EmyMain *self)
{
    EmyMain154 *m = (EmyMain154 *)self;
    for (int i = 0; i < 4; i++) {
        int id = m->m_slots[i].m_unk00;
        if (id != 0) {
            if (m->m_slots[i].m_unk0C < 3) {
                func_001E5E58(getGamSnd(&D_007812C0), id, 8, 0);
            } else {
                func_001E5660(getGamSnd(&D_007812C0), id, 8, 0);
            }
            memset(&m->m_slots[i], 0, sizeof(EmySlot154));
        }
    }
}

extern "C" void func_00165638(EmyMain *self, int arg1)
{
    EmyMain154 *m = (EmyMain154 *)self;
    for (int i = 0; i < 4; i++) {
        if (m->m_slots[i].m_unk0C == arg1) {
            memset(&m->m_slots[i], 0, sizeof(EmySlot154));
        }
    }
}

extern "C" int func_001656B4(EmyMain *self)
{
    int r = ((EmyMainVtbl3 *)self)->getType();

    if (r == 3 && self->m_curState == r) {
        return 0;
    }
    return self->m_unk10 == 0;
}

extern "C" int func_00165710(EmyMain *self)
{
    if (self->m_unk10 != 0) {
        return 0;
    }
    return self->m_stateFlags[self->m_curState] != 0;
}

extern "C" int func_00165734(EmyMain *self)
{
    int a;
    int b;

    if (D_007A3350 == 0) {
        return 0;
    }
    func_001DA228(D_007A3350, 8, &a);
    func_001DA228(self->m_objStat, 8, &b);
    return a == b;
}

extern "C" int func_00165794(EmyMain *self)
{
    float selfPos[4];
    float targetPos[4];
    float targetRot[4];

    if (self->m_stareCooldown >= 0) {
        self->m_stareCooldown--;
        return 0;
    }
    if (func_00144244() != 0) {
        func_0016A7AC(targetPos);
        func_00165280(self, selfPos);
        self->m_stareDelay--;
        if (self->m_stareDelay < 0 && func_00169A98(selfPos, targetPos, 300.0f) != 0) {
            float yaw = func_0026CB00(selfPos[0] - targetPos[0], selfPos[2] - targetPos[2]);
            targetRot[1] = D_006FE6A0[D_007A3354->m_chrID].func_0010A650();
            float diff = yaw - targetRot[1];
            if (ABS_F(wrap_angle(diff)) < 3.14159265358979323846 / 4.0) {
                self->m_stareDelay = func_0010423C(0, 0x14);
                self->m_stareCooldown = func_0010423C(0x3C, 0x78);
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int func_00165A68()
{
    if (!(func_00118FEC__9MagSystem(&D_006E9840) != 1) || !(func_001442D4() != 0)) {
        return 1;
    }
    return 0;
}

extern "C" int func_00165AA8(EmyMain *self)
{
    float targetPos[4];
    float selfPos[4];
    int bit = ((ACHRstat *)self->m_objStat)->m_unk3EC[0] & 1;

    if (bit == 1) {
        return 0;
    }
    MagSystem *sys = &D_006E9840;
    if ((unsigned int)(sys->func_00118FEC() - 6) < 3U) {
        func_0016A6B4(targetPos);
        func_00165280(self, selfPos);
        float diff = func_0026CB00(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]) -
                     sys->m_scene.m_actor[func_001CBE38(&D_007812C0, (unsigned int)self->m_id)].func_0010A650();
        if (ABS_F(wrap_angle(diff)) < 3.14159265358979323846 / 8.0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_00165D38()
{
    if (!(func_00118FEC__9MagSystem(&D_006E9840) != 2) || !(func_001442D4() != 1)) {
        return 1;
    }
    return 0;
}

// NON_MATCHING: 12/160 differ (size 0x280, game 0x288), 13 edits
#ifdef NON_MATCHING
extern "C" int func_00165D7C(EmyMain *self)
{
    float targetPos[4];
    float selfPos[4];
    int bit = ((ACHRstat *)self->m_objStat)->m_unk3EC[0] & 1;

    if (bit == 1) {
        return 0;
    }
    MagSystem *sys = &D_006E9840;
    if (sys->func_00118FEC() != 7) {
        return 0;
    }
    func_00165280(self, selfPos);
    func_0016A6B4(targetPos);
    float diff = func_0026CB00(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]) -
                 sys->m_scene.m_actor[func_001CBE38(&D_007812C0, (unsigned int)self->m_id)].func_0010A650();
    if (ABS_F(wrap_angle(diff)) > 0.0) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EmyOut", func_00165D7C);
#endif

extern "C" void func_00166004(EmyMain *self)
{
    struct {
        char pad0[16];
        float sp10;
    } stack;

    func_00165280(self, (float *)&stack);
    func_0016A6B4(&stack.sp10);
    func_00169A98(&stack, &stack.sp10, 60.0f);
}

int EmyMain::isPlayerOrDogNear()
{
    int pcOid = D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0;
    int r1 = func_00169BAC(0, pcOid, m_objStat, 60.0f, 6.2831853f);
    int r2 = func_00169BAC(0, D_007812C0.m_dog->m_oid, m_objStat, 60.0f, 6.2831853f);
    return (r1 != 0) | (r2 != 0);
}

int EmyMain::isHpBelowQuarter()
{
    float v[4];
    (void)v;

    return ((EmyObjStatView *)m_objStat)->m_hp < (unsigned int)((unsigned short)m_maxHp >> 2);
}

INCLUDE_ASM("asm/nonmatchings/unk/EmyOut", func_00166128);

int EmyMain::isHpBelowHalf()
{
    float v[4];
    (void)v;

    return ((EmyObjStatView *)m_objStat)->m_hp < (unsigned int)((unsigned short)m_maxHp >> 1);
}

extern "C" int func_00166198()
{
    if (!(func_00118FEC__9MagSystem(&D_006E9840) != 4) || !(func_001442D4() != 2)) {
        return 1;
    }
    return 0;
}

extern "C" void func_001661DC(EmyMain *self, int flag)
{
    if (((unsigned int)(flag - 1) >= 2U) && (flag != 4)) {
        if (flag == 8) {
            goto set_flag;
        }
    } else {
set_flag:
        self->m_unk14 = 1;
    }
    self->m_flags30 |= flag;
}

extern "C" void func_0016621C(EmyMain *self)
{
    unsigned short sp0;
    unsigned short sp2;
    int sp4;

    func_001DA228(self->m_objStat, 0x66, &sp0);
    if (sp0 == 0xA00) {
        sp0 = 0;
        sp4 = 0;
        func_001DA740(self->m_objStat, 0x66, &sp0);
        func_001DA740(self->m_objStat, 0x67, &sp4);
        return;
    }
    sp4 = func_001C6FE0(&D_007812C0, 2, 5U, -1);
    func_001DA740(self->m_objStat, 0x67, &sp4);
    if (sp4 == 0) {
        sp0 = 0;
        func_001DA740(self->m_objStat, 0x66, &sp0);
        return;
    }
    func_001DA228(self->m_objStat, 0x66, &sp0);
    func_001DC48C(D_007812C0.m_unq, sp0, 0xF, &sp2);
    if (sp2 != 0xFFFF) {
        func_001CA8E8(&D_007812C0, sp2, sp4, sp0, 0, -1, 1);
    } else {
        func_001CC250(&D_007812C0, -1, (unsigned int)sp4, sp0, 0, 0);
    }
    func_00169810(self->m_id, (unsigned int)sp4);
}

void EmyMain::setGroup(int theGroup)
{
    m_groupNo = theGroup;
    m_unk1D4 = 0;
    m_unk1D0 = 0;
    m_unk1CC = 0;
}

extern "C" void func_00166378(EmyMain *self, int arg1)
{
    self->m_active = arg1;
    if (arg1 == 0) {
        func_001DA130(self->m_objStat, arg1, 1);
        self->pause(1);
        ((EmyObjStatView *)self->m_objStat)->m_flags |= 0x400;
        ((EmyObjStatView *)self->m_objStat)->m_flags |= 0x2000;
    } else {
        self->pause(0);
        ((EmyObjStatView *)self->m_objStat)->m_flags &= ~0x400;
        ((EmyObjStatView *)self->m_objStat)->m_flags &= ~0x2000;
    }
}

extern "C" int func_0016640C(EmyMain *self)
{
    int r;

    func_001DA740(self->m_objStat, 0x1B, &r);
    return r;
}

extern "C" void func_00166434(EmyMain *self)
{
    short idx = self->m_callback.m_index;
    long ent;
    int fp;
    if (idx >= 0) {
        int p = *(int *)((char *)self + (short)self->m_callback.m_pfn);
        p += idx * 8;
        ent = *((long *)p - 1);
        fp = (int)(ent >> 32);
    } else {
        fp = self->m_callback.m_pfn;
    }
    short base = self->m_callback.m_delta;
    int off = (idx >= 0) ? (short)ent + base : base;
    ((void (*)(char *))fp)((char *)self + off);
}

void EmyMain::setThinkEnable(int theOn)
{
    m_thinkEnable = theOn;
}

void EmyMain::pause(int theOn)
{
    func_001DA130(m_objStat, theOn, 0);
    if (theOn == 1) {
        m_moveTask->suspend();
        return m_turnTask->suspend();
    }
    m_moveTask->resume();
    m_turnTask->resume();
}

extern "C" void func_00166518(EmyMain *self)
{
    func_0016913C(self->m_curOut);
}

extern "C" void func_00166534(EmyMain *self)
{
    int v = self->m_flag400Timer - 1;
    self->m_flag400Timer = v;
    if (v <= 0) {
        self->m_flag400Timer = 0;
        ((EmyObjStatView *)self->m_objStat)->m_flags &= ~0x400;
    }
}

int EmyMain::selectByVariant(int *tbl)
{
    unsigned char idx = m_variant;

    if (idx == 2) {
        int t = func_0010423C(0, 0x63) < 0x32;
        idx = !t;
    }
    return tbl[idx];
}

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15B0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15B8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15C0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15C8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15D0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15D8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15E0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F15E8);

extern "C" int func_001665B8(EmyMain *self, int arg1)
{
    int over = !isEmyMotionId(arg1);
    if (over) {
        return D_002F171C[arg1];
    }

    int ret = 0;
    int type = ((EmyMainVtbl3 *)self)->getType();

    switch (arg1) {
    case 0:
        ret = 0x0C000368;
        break;
    case 1:
        ret = 0x0C000369;
        break;
    case 2:
        ret = 0x0C000376;
        break;
    case 5:
        ret = 0x0C00037C;
        break;
    case 12:
        switch (type) {
        case 0:
            ret = 0x0C00037B;
            break;
        case 1:
            ret = D_002F16B8[self->m_variant];
            break;
        case 2:
            ret = self->selectByVariant(D_002F16C8);
            break;
        case 3:
            ret = D_002F16D0[self->m_variant];
            break;
        case 4:
            ret = D_002F16E0[self->m_variant];
            break;
        case 5:
            ret = 0x0C0204BF;
            break;
        }
        break;
    case 6:
        ret = self->selectByVariant(D_002F16F0);
        break;
    case 7:
        ret = self->selectByVariant(D_002F16F8);
        break;
    case 9:
        switch (type) {
        case 0:
            ret = self->selectByVariant(D_002F1700);
            break;
        case 1:
            ret = 0x0C000394;
            break;
        case 2:
            ret = self->selectByVariant(D_002F1708);
            break;
        case 4:
            ret = 0x0C010467;
            break;
        case 5:
            ret = 0x0C01046E;
            break;
        case 3:
            ret = 0x0C0204C4;
            break;
        }
        break;
    case 10:
        ret = self->selectByVariant(D_002F1710);
        break;
    case 11:
        switch (type) {
        case 0:
            ret = self->selectByVariant(D_002F1718);
            break;
        case 1:
            ret = 0x0C000398;
            break;
        case 2:
            ret = self->selectByVariant(D_002F1720);
            break;
        case 4:
            ret = 0x0C01046A;
            break;
        case 5:
            ret = 0x0C010471;
            break;
        case 3:
            ret = 0x0C0204C8;
            break;
        }
        break;
    case 13:
        switch (type) {
        case 0:
            ret = self->selectByVariant(D_002F1728);
            break;
        case 1:
            ret = 0x0C000395;
            break;
        case 2:
            ret = self->selectByVariant(D_002F1730);
            break;
        case 4:
            ret = 0x0C010468;
            break;
        case 5:
            ret = 0x0C01046F;
            break;
        case 3:
            ret = 0x0C0204C5;
            break;
        }
        break;
    case 8:
        switch (type) {
        case 0:
            ret = self->selectByVariant(D_002F1738);
            break;
        case 1:
            ret = 0x0C000393;
            break;
        case 2:
            ret = self->selectByVariant(D_002F1740);
            break;
        case 3:
            ret = 0x0C0204C2;
            break;
        }
        break;
    case 14:
        switch (type) {
        case 0:
            ret = self->selectByVariant(D_002F1748);
            break;
        case 1:
            ret = 0x0C000396;
            break;
        case 2:
            ret = self->selectByVariant(D_002F1750);
            break;
        case 3:
            ret = 0x0C0204C6;
            break;
        }
        break;
    }

    return ret;
}

extern "C" void *func_001669A4(EmyMain *self)
{
    unsigned short idx;

    func_001DC48C(D_007812C0.m_unq, func_001CBEDC(&D_007812C0, self->m_id), 0x20, &idx);
    return &D_002F18B8[idx];
}

int EmyMain::isFlag30Bit0()
{
    if (m_flags30 & 1) {
        return 1;
    }
    return 0;
}

// No return value: the int return type keeps the game's epilogue order.
extern "C" int __6EmyOutiPvP7EmyMain(EmyOut *self, int theId, void *theObjStat, EmyMain *theOwner)
{
    self->m_id = theId;
    self->m_objStat = (int)theObjStat;
    self->m_owner = theOwner;
    self->m_voiceHandle = -1;
    self->m_vtbl = &_vt$6EmyOut;
    self->m_unk1C = 0;
    self->m_unk20 = 0;
    self->m_voiceWait = func_0010423C(8, 0x18);
}

extern "C" void dtor_6EmyOut(EmyOut *self, int flags) asm("_$_6EmyOut");
extern "C" void dtor_6EmyOut(EmyOut *self, int flags)
{
    self->m_vtbl = &_vt$6EmyOut;
    func_00166AD0(self);
    if (flags & 1) {
        return X___builtin_delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16A8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16B8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16C8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16D0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16E0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16F0);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F16F8);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1700);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1708);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1710);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1718);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F171C);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1720);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1728);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1730);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1738);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1740);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1748);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F1750);

INCLUDE_RODATA("asm/nonmatchings/unk/EmyOut", D_002F18B8);
