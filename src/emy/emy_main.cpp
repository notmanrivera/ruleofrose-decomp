#include "include_asm.h"
#include "sdk/string.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "bed/bedmemory.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamstat.h"
#include "game/gamsnd.h"
#include "unk/Eff0.h"
extern "C" int func_0010423C(int, int) ASM_NOTHROW;
struct EmyBrainParam {
    unsigned char m_rows;
    unsigned char m_cols;
    unsigned char m_pad02[0x0A];
    const signed char *m_data;
};
struct EmyBrainPair {
    signed char m_col;
    signed char m_val;
};
extern BedMemory D_006E9800;
extern const char D_002F14B8[];
extern int D_002F13F0[];
extern int D_002F1400[];
extern int D_002F1410[];
extern int D_002F1420[];
extern int D_002F1430[];
extern int D_002F1440[];
extern int D_002F1450[];
extern int D_002F1460[];

struct EmyVtblEntry {
    short m_delta;
    short m_index;
    void *m_fn;
};

extern EmyMemFn D_002F14B0;
extern int _vt$7EmyMain;
extern int _vt$10EmyManager;

extern "C" int func_00154734(EmyMain *);
extern "C" void func_0016278C(EmyManager *);
extern "C" void func_001629C0(EmyManager *);
extern "C" unsigned int func_00162C88(EmyManager *, int, unsigned short, ACHRstat *, unsigned int, int, const float *, unsigned int, int, int, int);
extern "C" EmyMain *func_001636A4(EmyManager *self, int id);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
extern "C" void func_001DA740(ACHRstat *, int, void *);

// MagSystem D_006E9840 is declared in mag/magsystem.h. Including that
// header here changes this file's code (ee-gcc 2.96's output depends on
// how much the compiler has read; see the commit message), so this file
// keeps a declaration of the same type.
class MagSystem;
extern MagSystem D_006E9840;

extern "C" void func_00162698(EmyManager *self);
extern "C" void func_00163570(EmyManager *self);

extern "C" void __10EmyManager(EmyManager *self)
{
    self->m_vtbl = &_vt$10EmyManager;
    func_00162698(self);
    return (void)memset(self->m_unk104, 0x64, sizeof(self->m_unk104));
}

extern "C" void func_00162698(EmyManager *self)
{
    memset(self->m_emy, 0, sizeof(self->m_emy));
    memset(self->m_slotVal, 0, sizeof(self->m_slotVal));
    self->m_flag134 = 0;
    self->m_flag135 = 0;
    self->m_emyOid1 = 0;
    self->m_emyOid2 = 0;
    memset(self->m_groups, 0, sizeof(self->m_groups));
    self->m_unk144 = 0;
    self->m_unk140 = 0;
}

extern "C" void EmyManager_vfunc06(EmyManager *self, int flags) asm("EmyManager__vfunc_06");
extern "C" void EmyManager_vfunc06(EmyManager *self, int flags)
{
    self->m_vtbl = &_vt$10EmyManager;
    func_00163570(self);
    if (flags & 1) {
        return __builtin_delete(self);
    }
}

// CmnITask::exec (slot 4); written as an extern "C" function under its GCC 2.96
// mangled name so emy.h, which many files include, stays as it is
extern "C" int exec__10EmyManageriiPv(EmyManager *self, int, int, void *)
{
    func_0016278C(self);
    func_001629C0(self);
    return 0;
}

extern "C" void func_0016278C(EmyManager *self)
{
    float pos[4];
    union {
        EffBloodStay1Arg blood;
        unsigned char storage[0x80];
    } effect;
    EmyGroup *group = &self->m_groups[1];
    for (int groupNo = 1; groupNo < 8; groupNo++, group++) {
        if (group->m_unk24 && !group->m_unk28 && group->m_unk30 < group->m_unk00) {
            int i;
            EmyMain **slots;
            for (i = 0; i < 0x40; i++) {
                slots = self->m_emy;
                EmyMain **slot = slots + i;
                register EmyMain *enemy PS2_REG("$4") = *slot;
                EmyGroupMember *member = &enemy->m_groupMember;
                if (enemy && member->m_groupNo == groupNo && member->m_unk1CC == 0) {
                    if (group->m_unk2C) {
                        int delay = group->m_unk04;
                        register int negative PS2_REG("$2") = delay < 0;
                        int adjusted = delay + negative;
                        register int half PS2_REG("$4") = adjusted >> 1;
                        member->m_unk1D0 = func_0010423C(half, delay + half);
                    } else {
                        member->m_unk1D0 = 0;
                        group->m_unk2C = 1;
                    }
                    member->m_unk1CC = 1;
                    group->m_unk28 = 1;
                    group->m_unk30++;
                    break;
                }
            }
            if (i == 0x40) {
                register EmyMain **scan PS2_REG("$5") = slots;
                for (i = 0; i < 0x40; i++) {
                    EmyMain *enemy = *scan++;
                    EmyGroupMember *member = &enemy->m_groupMember;
                    if (enemy && member->m_groupNo == groupNo && member->m_unk1CC == 5 &&
                        member->m_unk1D4 == group->m_unk34) {
                        func_001D890C((ObjStat *)enemy->m_objStat, pos);
                        float y = func_001D7DE4(&D_007812C0, pos);
                        register float normalY PS2_REG("$f4") = -1.0f;
                        register float x PS2_REG("$f1") = pos[0];
                        register float z PS2_REG("$f2") = pos[2];
                        register float radius PS2_REG("$f3") = 100.0f;
                        register int kind PS2_REG("$3") = 3;
                        register int duration PS2_REG("$6") = 0x5A;
                        effect.blood.m_kind = kind;
                        effect.blood.m_origin.x = x;
                        effect.blood.m_origin.y = y;
                        effect.blood.m_origin.z = z;
                        effect.blood.m_normal.y = normalY;
                        effect.blood.m_radius = radius;
                        effect.blood.m_unk2C = duration;
                        effect.blood.m_normal.x = 0.0f;
                        effect.blood.m_normal.z = 0.0f;
                        effect.blood.m_delay = 0;
                        int delay = group->m_unk04;
                        register int negative PS2_REG("$2") = delay < 0;
                        int adjusted = delay + negative;
                        register int half PS2_REG("$4") = adjusted >> 1;
                        member->m_unk1D0 = func_0010423C(half, delay + half);
                        member->m_unk1CC = 4;
                        member->m_unk1D4 = 0;
                        member->m_unk1D2 = 0;
                        group->m_unk28 = 1;
                        group->m_unk30++;
                        group->m_unk34++;
                        break;
                    }
                }
            }
        }
    }
}

extern "C" void func_001629C0(EmyManager *self)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *e = self->m_emy[i];
        if (e == 0) {
            continue;
        }
        func_00166434(e);
        int *sub = &e->m_groupNo;
        if (sub[0] != 0) {
            EmyGroup *g = &self->m_groups[sub[0]];
            func_00165074(e, g->m_unk0C, g->m_unk10, g->m_unk20);
            if (sub[1] != 3) {
                continue;
            }
        }
        if (e->m_active != 0) {
            if (((EmyObjStatView *)e->m_objStat)->m_flags & 0x200) {
                func_00165060(e);
            } else {
                if (e->m_flag400Timer > 0) {
                    func_00166534(e);
                }
                func_00165038(e);
                EmyVtblEntry *e4 = (EmyVtblEntry *)e->m_vtbl + 4;
                ((void (*)(char *))e4->m_fn)((char *)e + e4->m_delta);
                EmyVtblEntry *e5 = (EmyVtblEntry *)e->m_vtbl + 5;
                ((void (*)(char *))e5->m_fn)((char *)e + e5->m_delta);
                EmyVtblEntry *e6 = (EmyVtblEntry *)e->m_vtbl + 6;
                ((void (*)(char *))e6->m_fn)((char *)e + e6->m_delta);
            }
        }
    }
}

extern "C" void func_00162AFC(EmyManager *self, int idx, int val)
{
    self->m_groups[idx].m_unk24 = val;
}

extern "C" int func_00162B14(EmyManager *self, int idx)
{
    int *p = (int *)((char *)self + 0x10);
    int *q = (int *)((char *)self + 0x8);
    int off = idx * 0x3C + 0x170;
    p = (int *)((char *)p + off);
    q = (int *)((char *)q + off);
    int old = *p;
    *p = old + 1;
    (*q)--;
    return old;
}

extern "C" void func_00162B50(EmyManager *self, int idx)
{
    self->m_groups[idx].m_unk28 = 0;
}

extern "C" void func_00162B68(EmyManager *self, int idx, int arg2, int arg3, int arg4, int arg5, const float *pos, float arg7)
{
    if (idx < 9 && arg2 < 0x11 && arg4 < 0x11) {
        self->m_groups[idx].m_unk24 = 1;
        self->m_groups[idx].m_unk2C = 0;
        self->m_groups[idx].m_unk00 = arg2;
        if (arg3 < 0x3C) {
            arg3 = 0x3C;
        }
        self->m_groups[idx].m_unk04 = arg3;
        self->m_groups[idx].m_unk08 = arg4;
        self->m_groups[idx].m_unk0C = arg5;
        self->m_groups[idx].m_unk10[0] = pos[0];
        self->m_groups[idx].m_unk10[1] = pos[1];
        self->m_groups[idx].m_unk10[2] = pos[2];
        self->m_groups[idx].m_unk20 = arg7;
    }
}

extern "C" unsigned int func_00162C2C(EmyManager *a0, int a1, unsigned short a2, ACHRstat *a3, unsigned int a4, int a5, const float *a6, unsigned int a7, int a8)
{
    return func_00162C88(a0, a1, a2, a3, a4, a5, a6, a7, a8, 1, 0);
}

extern "C" unsigned int func_00162C5C(EmyManager *a0, int a1, unsigned short a2, ACHRstat *a3, unsigned int a4, int a5, const float *a6, unsigned int a7, int a8)
{
    return func_00162C88(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, a8);
}

INCLUDE_ASM("asm/nonmatchings/emy/emy_main", func_00162C88);

extern "C" void func_001634D4(EmyManager *self, int id)
{
    int i;
    EmyMain *e;
    for (i = 0; ; i++) {
        if (i == 0x40) {
            return;
        }
        e = self->m_emy[i];
        if (e != 0 && e->m_id == id) {
            break;
        }
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)e->m_vtbl + 1;
    ((void (*)(char *, int))entry->m_fn)((char *)e + entry->m_delta, 3);
    self->m_emy[i] = 0;
    self->m_slotVal[i] = 0;
}

extern "C" void func_00163570(EmyManager *self)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *e = self->m_emy[i];
        if (e != 0) {
            EmyVtblEntry *entry = (EmyVtblEntry *)e->m_vtbl + 1;
            ((void (*)(char *, int))entry->m_fn)((char *)e + entry->m_delta, 3);
        }
    }
    func_00162698(self);
}

extern "C" void func_001635E0(EmyManager *self)
{
    self->m_flag134 = 0;
    self->m_flag135 = 0;
    self->m_emyOid1 = 0;
    self->m_emyOid2 = 0;
    memset(self->m_groups, 0, sizeof(self->m_groups));
    self->m_unk144 = 0;
}

extern "C" void func_00163624(EmyManager *self, int id, int arg2)
{
    (void)self;
    (void)id;
    EmyMain *e = func_001636A4(self, id);
    if (e != 0) {
        func_001661DC(e, arg2);
    }
}

extern "C" void func_0016365C(EmyManager *self, int idx, int val)
{
    self->m_unk104[idx] = val;
}

extern "C" void func_0016366C(EmyManager *self, int id, int arg2)
{
    (void)self;
    (void)id;
    EmyMain *e = func_001636A4(self, id);
    if (e != 0) {
        func_00166378(e, arg2);
    }
}

extern "C" EmyMain *func_001636A4(EmyManager *self, int id)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *e = self->m_emy[i];
        if (e != 0 && e->m_id == id) {
            return e;
        }
    }
    return 0;
}

extern "C" int func_001636E4(EmyManager *self, int idx)
{
    if (idx == 0) {
        return self->m_flag134 != 0;
    }
    return self->m_flag135 != 0;
}

extern "C" void func_00163700(EmyManager *self, int idx, int val)
{
    if (idx == 0) {
        self->m_emyOid1 = val;
        self->m_flag134 = 1;
        return;
    }
    self->m_emyOid2 = val;
    self->m_flag135 = 1;
}

extern "C" void func_00163720(EmyManager *self, int idx)
{
    if (idx == 0) {
        self->m_flag134 = 0;
        self->m_emyOid1 = 0;
    } else {
        self->m_flag135 = 0;
        self->m_emyOid2 = 0;
    }
}

extern "C" int func_0016373C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    return func_001656B4(p);
}

extern "C" int func_00163770(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    return func_00165710(p);
}

extern "C" int func_001637A4(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return p->m_unk0C;
    }
    return 0;
}

extern "C" int func_001637CC(EmyManager *self, int arg1)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *p = self->m_emy[i];
        if (p != 0) {
            EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
            int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
            switch (r) {
            case 0:
                if (p->m_curState == 0xB) {
                    if (((EmyOut3C *)p->m_curOut)->m_unk3C == arg1) {
                        return 1;
                    }
                } else if (p->m_curState == 0xC) {
                    if (((EmyOut3C *)p->m_curOut)->m_unk38 == arg1) {
                        return 1;
                    }
                }
                break;
            case 1:
                if (p->m_curState == 0xB) {
                    if (((EmyOut3C *)p->m_curOut)->m_unk3C == arg1) {
                        return 1;
                    }
                } else if (p->m_curState == 0xC) {
                    if (((EmyOut3C *)p->m_curOut)->m_unk38 == arg1) {
                        return 1;
                    }
                }
                break;
            case 2:
                if (p->m_curState == 0xB) {
                    if (((EmyOut3C *)p->m_curOut)->m_unk3C == arg1) {
                        return 1;
                    }
                } else if (p->m_curState == 0xC) {
                    if (((EmyOut3C *)p->m_curOut)->m_unk38 == arg1) {
                        return 1;
                    }
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            default:
                break;
            }
        }
    }
    return 0;
}

extern float D_002F1360[];

extern "C" float func_001638FC(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        goto fail;
    }
    {
        EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
        float *tbl = D_002F1360;
        int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
        return tbl[r];
    }
fail:
    return 0.0f;
}

extern float D_002F1390[];

extern "C" float func_00163958(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        goto fail;
    }
    {
        EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
        float *tbl = D_002F1390;
        int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
        return tbl[r];
    }
fail:
    return 0.0f;
}

extern float D_002F13C0[];

extern "C" float func_001639B4(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        goto fail;
    }
    {
        EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
        float *tbl = D_002F13C0;
        int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
        return tbl[r];
    }
fail:
    return 0.0f;
}

extern "C" int func_00163A10(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    int v = ((EmyObjStatView *)p->m_objStat)->m_flags & 0x200;
    return v != 0;
}

extern "C" void func_00163A44(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        EmyObjStatView *st = (EmyObjStatView *)p->m_objStat;
        st->m_flags &= ~0x400;
    }
}

extern "C" int func_00163A78(EmyManager *self)
{
    return (self->m_flag134 | self->m_flag135) != 0;
}

extern "C" int func_00163A8C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    return p->m_unk150 != 0;
}

extern "C" void func_00163AB8(EmyManager *self, int *arg1, int *arg2)
{
    *arg1 = self->m_emyOid1;
    *arg2 = self->m_emyOid2;
}

extern "C" void func_00163ACC(EmyManager *self, int id, int val)
{
    (void)self;
    (void)id;
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        p->m_unk10 = val;
    }
}

extern "C" int func_00163AF8(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return p->m_unk14;
    }
    return 0;
}

extern "C" int func_00163B20(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return p->m_curState;
    }
    return 0;
}

extern "C" int func_00163B48(EmyManager *self, int id, int val)
{
    (void)self;
    (void)id;
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        *(int *)((char *)p + 0x238) = val;
        return 1;
    }
    return 0;
}

extern "C" int func_00163B80(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return func_00154734(p);
    }
    return 1;
}

extern "C" void func_00163BB8(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        func_00154748((GrgMain *)p);
    }
}

extern "C" void func_00163BE4(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    ((void (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
}

extern "C" void func_00163C24(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        p->m_unk18 = 1;
    }
}

extern "C" void func_00163C50(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        p->m_unk18 = 0;
    }
}

extern "C" int func_00163C74(EmyManager *self, int id, unsigned int arg2)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    unsigned int r = ((unsigned int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
    if (r >= 4) {
        return 0;
    }
    unsigned int idx = p->m_unk07;
    switch (arg2) {
    case 0:
        return D_002F13F0[idx];
    case 1:
        return D_002F1400[idx];
    case 2:
        return D_002F1410[idx];
    case 3:
        return D_002F1420[idx];
    case 4:
        return D_002F1430[idx];
    case 5:
        return D_002F1440[idx];
    case 6:
        return D_002F1450[idx];
    case 7:
    default:
        return D_002F1460[idx];
    }
}

extern "C" int func_00163D90(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return p->m_maxHp;
    }
    return 0;
}

extern int D_002F1470[];

extern "C" int func_00163DB8(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    int *tbl = D_002F1470;
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
    return tbl[r];
}

extern "C" void func_00163E10(EmyManager *self, int id, int arg2)
{
    (void)self;
    (void)id;
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        p->pause(arg2);
    }
}

extern "C" void func_00163E48(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        p->m_moveTask->stop();
    }
}

extern "C" void func_00163E74(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        p->m_flag400Timer = 6;
    }
}

extern "C" int func_00163EA0(EmyManager *self, int id, int arg2)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return func_001665B8(p, arg2);
    }
    return 0;
}

extern "C" void func_00163EE4(EmyManager *self, int id, int arg2)
{
    (void)self;
    (void)id;
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        func_0014582C((HfmMain *)p, arg2);
    }
}

extern "C" int func_00163F1C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return *(int *)((char *)p + 0x238);
    }
    return 0;
}

extern "C" int func_00163F44(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
    if (r != 0xA) {
        return 0;
    }
    return *(int *)((char *)p + 0x24C);
}

extern "C" int func_00163F9C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
    if (r != 6) {
        return 0;
    }
    return *(int *)((char *)p + 0x23C);
}

extern "C" int func_00163FF4(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    int r = ((int (*)(char *))entry->m_fn)((char *)p + entry->m_delta);
    if (r != 8) {
        return 0;
    }
    return *(int *)((char *)p + 0x248);
}

extern "C" void func_0016404C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        func_00166518(p);
    }
}

extern "C" int func_00164078(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    return p->isFlag30Bit0();
}

extern "C" void func_001640AC(EmyManager *self, int id, int val)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *e = self->m_emy[i];
        if (e != 0 && e->m_id == id) {
            int *slot = (int *)((i * 4) + (int)self);
            slot[0xCC] = val;
        }
    }
}

extern "C" int func_001640E8(EmyManager *self)
{
    int count = 0;
    int off = 0x300;
    for (int rem = 0x3F; rem >= 0; rem--) {
        char *p = (char *)self + off;
        off += 4;
        if (*(int *)(p + 0x30) != 0) {
            count++;
        }
    }
    return count;
}

extern "C" void *func_00164118(EmyMain *self, int id, int arg2, void *objStat, int arg4, int arg5, int arg6)
{
    (void)arg2;
    (void)arg4;
    self->m_id = id;
    self->m_vtbl = &_vt$7EmyMain;
    self->m_nextState = -1;
    self->m_stateTable = arg5;
    self->m_active = 1;
    self->m_unk0C = 1;
    self->m_unk10 = 0;
    self->m_unk14 = 0;
    self->m_brain = 0;
    self->m_objStat = 0;
    self->m_curOut = 0;
    self->m_thinkEnable = 1;
    self->m_actionDone = 1;
    self->m_flags30 = 0;
    self->m_unk150 = 0;
    self->m_callback = D_002F14B0;
    self->m_motSpeed = 1.0f;
    self->m_variant = 0;
    self->m_unk1EC = 0;
    self->m_moveTask = 0;
    self->m_turnTask = 0;
    memset(&self->m_unk154, 0, 0x70);
    self->m_objStat = objStat;
    if (arg6 != 0) {
        func_001DA740((ACHRstat *)objStat, 0x59, (void *)arg6);
    }
    return memset(self->m_outs, 0, sizeof(self->m_outs));
}

// EmyMain's destructor (vtable slot 1); the derived controllers' destructors
// run it last.
EmyMain::~EmyMain()
{
    unsigned int sp0;
    m_vtbl = &_vt$7EmyMain;
    func_001DA228((ACHRstat *)m_objStat, 0x67, &sp0);
    if (sp0 != 0) {
        attachActor__9MagSystemiii(&D_006E9840, func_001CBE38(&D_007812C0, sp0), -1, 0);
        func_001CCC30(&D_007812C0, sp0);
        sp0 = 0;
        func_001DA740((ACHRstat *)m_objStat, 0x67, &sp0);
    }
    if (m_brain != 0) {
        delete m_brain;
        m_brain = 0;
    }
    for (int i = 0; i < 0x28; i++) {
        EmyOut *out = m_outs[i];
        if (out != 0) {
            EmyVtblEntry *entry = (EmyVtblEntry *)out->m_vtbl + 1;
            ((void (*)(char *, int))entry->m_fn)((char *)out + entry->m_delta, 3);
        }
    }
    if (func_001E7D7C(&D_007A3D80, m_unk1F4) != 0) {
        func_001E7724(&D_007A3D80, m_unk1F4);
    }
    if (func_001E7D7C(&D_007A3D80, m_unk1FC) != 0) {
        func_001E7724(&D_007A3D80, m_unk1FC);
    }
}

extern "C" int func_00164364(EmyMain *self, int arg1, const EmyBrainParam *param)
{
    int r = 0;
    self->m_brain = new EmyBrain(arg1);

    int cols = param->m_cols;
    int rows = param->m_rows;
    const signed char *data = param->m_data;
    EmyBrainPair *buf = (EmyBrainPair *)D_006E9800.alloc(cols * 2, D_002F14B8, 0x91, 0, 2);

    if (rows != 0) {
        do {
            int c = 0;
            int count = 0;
            if (cols != 0) {
                EmyBrainPair *dst = buf;
                int base = r * cols;
                do {
                    signed char v = data[base + c];
                    if (v != 0) {
                        dst->m_val = v;
                        count++;
                        dst->m_col = c;
                        dst++;
                    }
                    c++;
                } while (c < cols);
            }
            if (count != 0) {
                GamTrg0 *node = (GamTrg0 *)__builtin_new(0x20);
                func_001D84C8(node, r, count);
                if (count > 0) {
                    int rem = count;
                    EmyBrainPair *src = buf;
                    do {
                        rem--;
                        func_001D85F8(node, src->m_col, src->m_val);
                        src++;
                    } while (rem != 0);
                }
                self->m_brain->setNode(r, node);
            }
            r++;
        } while (r < rows);
    }

    heapFree(buf);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/emy/emy_main", func_00164508);

extern "C" void updateState__7EmyMain(EmyMain *self)
{
    self->m_stateChanged = 0;
    int next = self->m_nextState;
    if (next != -1) {
        int st = func_0016968C(self->m_brain, next);
        if (st != 0) {
            self->m_curState = st;
            self->m_stateChanged = 1;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1290);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F12A0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F12D0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1300);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1330);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1360);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1390);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F13C0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F13F0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1400);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1410);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1420);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1430);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1440);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1450);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1460);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1470);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F14A0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F14B0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F14B8);
