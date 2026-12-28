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

extern EmyMemFn D_002F14B0;
extern int _vt$7EmyMain;
extern int _vt$10EmyManager;

extern "C" int func_00154734(EmyMain *);
extern "C" void emyUpdateGroups(EmyManager *);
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

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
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


extern "C" void dtor_10EmyManager(EmyManager *self, int flags)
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
#ifdef ROR_ENHANCE
    ror_enhance_fallen(self);
#endif
    emyUpdateGroups(self);
    func_001629C0(self);
    return 0;
}

extern "C" void emyUpdateGroups(EmyManager *self)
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
#ifdef ROR_ENHANCE
            if (ror_enhance_stay_down()) continue;
#endif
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
            emyWaitEntry(e, g->m_unk0C, g->m_unk10, g->m_unk20);
            if (sub[1] != 3) {
                continue;
            }
        }
        if (e->m_active != 0) {
            if (((ACHRstat *)e->m_objStat)->m_flg & 0x200) {
                func_00165060(e);
            } else {
                if (e->m_flag400Timer > 0) {
                    emyTickFlag400(e);
                }
                func_00165038(e);
                EmyVtblEntry *e4 = (EmyVtblEntry *)e->m_vtbl + 4;
                ((void (*)(char *))e4->m_pfn)((char *)e + e4->m_delta);
                EmyVtblEntry *e5 = (EmyVtblEntry *)e->m_vtbl + 5;
                ((void (*)(char *))e5->m_pfn)((char *)e + e5->m_delta);
                EmyVtblEntry *e6 = (EmyVtblEntry *)e->m_vtbl + 6;
                ((void (*)(char *))e6->m_pfn)((char *)e + e6->m_delta);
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
    int old = self->m_groups[idx].m_unk38;
    self->m_groups[idx].m_unk38 = old + 1;
    self->m_groups[idx].m_unk30--;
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

#include "unk/DwfMain.h"
#include "unk/PigMain.h"
#include "unk/GotMain.h"
#include "unk/FshMain.h"
#include "unk/BdsMain.h"
#include "unk/BdlMain.h"
#include "unk/HfmMain.h"
#include "unk/MrtMain.h"
#include "unk/ClrMain.h"
#include "unk/GrgMain.h"
#include "unk/NorMain.h"
extern "C" int func_00164364(EmyMain *self, int arg1, const EmyBrainParam *param);
extern "C" void *func_00164118(EmyMain *self, int id, int arg2, void *objStat, int arg4, const _tagEnemyTransition *arg5, int arg6);
extern "C" int func_00164508(EmyMain *self, const NorInitParam *param);
extern "C" void func_001452FC(HfmMain *self);
extern "C" void func_001D2428(GamMan *arg0, unsigned int arg1, int arg2);
extern int D_002F12A0[];
extern int D_002F12D0[];
extern int D_002F1300[];
extern int D_002F1330[];
extern int _vt$7DwfMain;
extern "C" void func_0015C304(DwfMain *self);
extern int _vt$7PigMain;
extern "C" void func_0015A17C(PigMain *self);
extern int _vt$7GotMain;
extern "C" void func_001583D4(GotMain *self);
extern int _vt$7FshMain;
extern "C" void func_00156620(FshMain *self);
extern int _vt$7BdsMain;
extern "C" void func_00149D18(BdsMain *self);
extern int _vt$7BdlMain;
extern "C" void func_0014B3BC(BdlMain *self);
extern int _vt$7HfmMain;
extern "C" void func_00145020(HfmMain *self);
extern int _vt$7MrtMain;
extern "C" void func_0014CDE4(MrtMain *self);
extern int _vt$7ClrMain;
extern "C" void ClrMain__vfunc_07(ClrMain *self);
extern int _vt$7GrgMain;
extern "C" void func_00153E40(GrgMain *self);
extern int _vt$7NorMain;
extern "C" void func_00150B24(NorMain *self, const NorInitParam *arg1);

static inline DwfMain *newDwfMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    DwfMain *self = (DwfMain *)::operator new(sizeof(DwfMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7DwfMain;
    func_0015C304(self);
    return self;
}

static inline PigMain *newPigMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    PigMain *self = (PigMain *)::operator new(sizeof(PigMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7PigMain;
    func_0015A17C(self);
    return self;
}

static inline GotMain *newGotMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    GotMain *self = (GotMain *)::operator new(sizeof(GotMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7GotMain;
    func_001583D4(self);
    return self;
}

static inline FshMain *newFshMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    FshMain *self = (FshMain *)::operator new(sizeof(FshMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7FshMain;
    func_00156620(self);
    return self;
}

static inline BdsMain *newBdsMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    BdsMain *self = (BdsMain *)::operator new(sizeof(BdsMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7BdsMain;
    func_00149D18(self);
    return self;
}

static inline BdlMain *newBdlMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    BdlMain *self = (BdlMain *)::operator new(sizeof(BdlMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7BdlMain;
    func_0014B3BC(self);
    return self;
}

static inline HfmMain *newHfmMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    HfmMain *self = (HfmMain *)::operator new(sizeof(HfmMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7HfmMain;
    func_00145020(self);
    return self;
}

static inline MrtMain *newMrtMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    MrtMain *self = (MrtMain *)::operator new(sizeof(MrtMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7MrtMain;
    func_0014CDE4(self);
    return self;
}

static inline ClrMain *newClrMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    ClrMain *self = (ClrMain *)::operator new(sizeof(ClrMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7ClrMain;
    ClrMain__vfunc_07(self);
    return self;
}

static inline GrgMain *newGrgMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    GrgMain *self = (GrgMain *)::operator new(sizeof(GrgMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7GrgMain;
    func_00153E40(self);
    return self;
}

static inline NorMain *newNorMain(int id, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    NorMain *self = (NorMain *)::operator new(sizeof(NorMain));
    func_00164118(self, id, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7NorMain;
    func_00150B24(self, param);
    return self;
}

static inline void EmySetActorSnd(int no, int *table)
{
    D_006E9840.m_scene.m_actor_snd[no] = table;
}

extern "C" unsigned int func_00162C88(EmyManager *self, int kind, unsigned short chrNo, ACHRstat *stat, unsigned int paramP, int table, const float *pos, unsigned int oid, int group, int makeOid, int appear)
{
    const NorInitParam *param = (const NorInitParam *)paramP;
    unsigned short appearNo = appear;
    if (group >= 9) {
        return 0;
    }
    if (kind >= 0xB) {
        return 0;
    }
    int no = 0;
    while (self->m_emy[no] != 0) {
        no++;
        if (no == 0x40) {
            return 0;
        }
    }
    if (oid == 0) {
        if (makeOid == 0) {
            return 0;
        }
        int serial = self->m_unk144;
        if (serial >= 0x10) {
            return 0;
        }
        oid = serial + 0x9100006F;
        unsigned int newOid = oid;
        D_007812C0.m_achrTbl[oid & 0x1FF] = stat;
        func_001DA740(stat, 1, &newOid);
        self->m_unk144++;
    }
    int count = 0;
    for (int i = 0; i < 0x40; i++) {
        if (self->m_emy[i] != 0 && kind == ((EmyMainVCall *)self->m_emy[i])->getType()) {
            if (self->m_emy[i]->m_id == oid) {
                return 0;
            }
            count++;
        }
    }
    unsigned int limit = self->m_unk104[kind];
    if (limit != 0 && limit < count) {
        return 0;
    }
    switch (kind) {
    case 0: {
        self->m_emy[no] = newDwfMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        if (makeOid != 0) {
            func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        } else {
            self->m_emy[no]->m_curState = 4;
            func_001DA740(stat, 0x5E, &appearNo);
            func_00164364(self->m_emy[no], 4, (const EmyBrainParam *)table);
        }
        func_00164508(self->m_emy[no], param);
        func_0016621C(self->m_emy[no]);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F12A0);
        break;
    }
    case 1: {
        self->m_emy[no] = newPigMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        func_0016621C(self->m_emy[no]);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F12D0);
        break;
    }
    case 2: {
        self->m_emy[no] = newGotMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        func_0016621C(self->m_emy[no]);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F12A0);
        break;
    }
    case 3: {
        self->m_emy[no] = newFshMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F12A0);
        break;
    }
    case 4: {
        self->m_emy[no] = newBdsMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F12A0);
        break;
    }
    case 5: {
        self->m_emy[no] = newBdlMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F12A0);
        break;
    }
    case 6: {
        self->m_emy[no] = newHfmMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        func_001452FC((HfmMain *)self->m_emy[no]);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F1300);
        break;
    }
    case 7: {
        self->m_emy[no] = newMrtMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        break;
    }
    case 8: {
        self->m_emy[no] = newClrMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        break;
    }
    case 9: {
        self->m_emy[no] = newGrgMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        break;
    }
    case 10: {
        self->m_emy[no] = newNorMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        func_00164364(self->m_emy[no], param->m_brainNo, (const EmyBrainParam *)table);
        func_00164508(self->m_emy[no], param);
        EmySetActorSnd(func_001CBE38(&D_007812C0, oid), D_002F1330);
        break;
    }
    case 11:
    default:
        return 0;
    }
    self->m_emy[no]->setGroup(group);
    ((EmyMainVCall *)self->m_emy[no])->stateChanged();
    if (group == 0) {
        self->m_groups[0].m_unk0C = 0x1E;
    }
    func_001D2428(&D_007812C0, oid, 1);
#ifdef ROR_ENHANCE
    ror_enhance_foe(self->m_emy[no]);
#endif
    return oid;
}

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
    ((void (*)(char *, int))entry->m_pfn)((char *)e + entry->m_delta, 3);
    self->m_emy[i] = 0;
    self->m_slotVal[i] = 0;
}

extern "C" void func_00163570(EmyManager *self)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *e = self->m_emy[i];
        if (e != 0) {
            EmyVtblEntry *entry = (EmyVtblEntry *)e->m_vtbl + 1;
            ((void (*)(char *, int))entry->m_pfn)((char *)e + entry->m_delta, 3);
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
            int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
        int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
        int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
        int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
    int v = ((ACHRstat *)p->m_objStat)->m_flg & 0x200;
    return v != 0;
}

extern "C" void func_00163A44(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        ACHRstat *st = (ACHRstat *)p->m_objStat;
        st->m_flg &= ~0x400;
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
        ((HfmMain *)p)->m_unk238 = val;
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

extern "C" int func_00163BE4(EmyManager *self, unsigned int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    return ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
    unsigned int r = ((unsigned int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
    int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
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
        hfmCutHoldTimer((HfmMain *)p, arg2);
    }
}

extern "C" int func_00163F1C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p != 0) {
        return ((HfmMain *)p)->m_unk238;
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
    int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
    if (r != 0xA) {
        return 0;
    }
    return ((NorMain *)p)->m_unk24C;
}

extern "C" int func_00163F9C(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
    if (r != 6) {
        return 0;
    }
    return ((HfmMain *)p)->m_unk23C;
}

extern "C" int func_00163FF4(EmyManager *self, int id)
{
    EmyMain *p = func_001636A4(self, id);
    if (p == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)p->m_vtbl + 3;
    int r = ((int (*)(char *))entry->m_pfn)((char *)p + entry->m_delta);
    if (r != 8) {
        return 0;
    }
    return ((ClrMain *)p)->m_unk248;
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

extern "C" void *func_00164118(EmyMain *self, int id, int arg2, void *objStat, int arg4, const _tagEnemyTransition *arg5, int arg6)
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
    memset(self->m_sndSlots, 0, sizeof(self->m_sndSlots));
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
#ifdef AVOID_UB
        // When a chapter ends, what she held may be gone first: -1 then
        if (func_001CBE38(&D_007812C0, sp0) >= 0)
#endif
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
            ((void (*)(char *, int))entry->m_pfn)((char *)out + entry->m_delta, 3);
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

#include "unk/TskEnemyTurn.h"
extern "C" float func_001044B8(float, float);
static inline void EmySetDamageFlag(ACHRstat *stat, unsigned int flag)
{
    stat->m_damageFlg[flag >> 24] |= flag & 0xFFFFFF;
}

static inline void EmyResetDamageFlag(ACHRstat *stat, unsigned int flag)
{
    stat->m_damageFlg[flag >> 24] &= ~(flag & 0xFFFFFF);
}

// The same for the flags above 0xFFFF: the pin keeps the word's address in the
// register the game has it in.
static inline void EmySetDamageFlagHigh(ACHRstat *stat, unsigned int flag)
{
    register int *word PS2_REG("$2") = &stat->m_damageFlg[flag >> 24];
    *word |= flag & 0xFFFFFF;
}

extern "C" int func_00164508(EmyMain *self, const NorInitParam *theParam)
{
    unsigned short hp;
    unsigned short range;
    int zero = 0;
    float pos[4];
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x200000;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400000;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x20000000;
    func_001D10D0(&D_007812C0, self->m_id, 0x40);
    func_001D1410(&D_007812C0, self->m_id, 0x10000000);
    func_001D1410(&D_007812C0, self->m_id, 0x400);
    float rot = 3.1415926f;
    func_001DA740(((ACHRstat *)self->m_objStat), 0x1105, &rot);
    NorInitParam *param = (NorInitParam *)D_006E9800.alloc(sizeof(NorInitParam), D_002F14B8, 0xD3, 0, 2);
    *param = *theParam;
    func_001DA740(((ACHRstat *)self->m_objStat), 7, &zero);
    func_001DA740(((ACHRstat *)self->m_objStat), 6, param);
    func_001DA228(((ACHRstat *)self->m_objStat), 0x59, pos);
    func_001DA740(((ACHRstat *)self->m_objStat), 5, pos);
    unsigned int chrNo = func_001CBEDC(&D_007812C0, self->m_id);
    unsigned short *hpPtr = &hp;
    func_001DC48C((GamUnqMan *)D_007812C0.m_unq, chrNo, 0x1C, hpPtr);
    func_001DC48C((GamUnqMan *)D_007812C0.m_unq, chrNo, 0x1F, &range);
    hp = func_0010423C(hp - range, hp + range);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x1B, hpPtr);
    self->m_maxHp = hp;
    if (param->m_unk17) {
        ((ACHRstat *)self->m_objStat)->m_flg |= 0x800;
    } else {
        ((ACHRstat *)self->m_objStat)->m_flg &= ~0x800;
    }
    if (param->m_dmgFlg[0]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1);
    }
    if (param->m_dmgFlg[1]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x2);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x2);
    }
    if (param->m_dmgFlg[2]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x4);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x4);
    }
    if (param->m_dmgFlg[3]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x8);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x8);
    }
    if (param->m_dmgFlg[4]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x10);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x10);
    }
    if (param->m_dmgFlg[5]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x20);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x20);
    }
    if (param->m_dmgFlg[6]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x40);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x40);
    }
    if (param->m_dmgFlg[7]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x100);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x100);
    }
    if (param->m_dmgFlg[8]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x200);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x200);
    }
    if (param->m_dmgFlg[9]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x400);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x400);
    }
    if (param->m_dmgFlg[10]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x800);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x800);
    }
    if (param->m_dmgFlg[11]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000);
    }
    if (param->m_dmgFlg[12]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x2000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x2000);
    }
    if (param->m_dmgFlg[13]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x4000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x4000);
    }
    if (param->m_dmgFlg[14]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x8000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x8000);
    }
    if (param->m_dmgFlg[15]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x10000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x10000);
    }
    if (param->m_dmgFlg[16]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x20000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x20000);
    }
    if (param->m_dmgFlg[17]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x40000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x40000);
    }
    if (param->m_dmgFlg[18]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x80000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x80000);
    }
    if (param->m_dmgFlg[19]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x100000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x100000);
    }
    if (param->m_dmgFlg[20]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x200000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x200000);
    }
    if (param->m_dmgFlg[21]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x400000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x400000);
    }
    if (param->m_dmgFlg[22]) {
        EmySetDamageFlagHigh(((ACHRstat *)self->m_objStat), 0x800000);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x800000);
    }
    if (param->m_dmgFlg[23]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000001);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000001);
    }
    if (param->m_dmgFlg[24]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000002);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000002);
    }
    if (param->m_dmgFlg[25]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000004);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000004);
    }
    if (param->m_dmgFlg[26]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000008);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000008);
    }
    if (param->m_dmgFlg[27]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000010);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000010);
    }
    if (param->m_dmgFlg[28]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000020);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000020);
    }
    if (param->m_dmgFlg[29]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000040);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000040);
    }
    if (param->m_dmgFlg[30]) {
        EmySetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000080);
    } else {
        EmyResetDamageFlag(((ACHRstat *)self->m_objStat), 0x1000080);
    }
    func_001DA740(((ACHRstat *)self->m_objStat), 0x5B, &param->m_unk38);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x5C, &param->m_unk3C);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x5F, &param->m_unk40);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x68, &param->m_unk44);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x69, &param->m_unk48);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x5A, &param->m_unk4C);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x5E, &param->m_unk4E);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x63, &param->m_unk50);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x66, &param->m_unk52);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x6A, &param->m_unk54);
    func_001DA740(((ACHRstat *)self->m_objStat), 0x67, &param->m_unk58);
    self->m_unk04 = param->m_kind;
    self->m_stareDelay = func_0010423C(0, 0x14);
    self->m_stareCooldown = 0;
    self->m_curState = param->m_brainNo;
    float speed = ((const float *)func_001669A4(self))[5];
    self->m_motSpeed = func_001044B8(speed * 0.9f, speed * 1.1f);
    heapFree(param);
    self->m_moveTask = new TskEnemyMove;
    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, self->m_moveTask, 0, &self->m_unk1F4, 0x11);
    self->m_turnTask = new TskEnemyTurn;
    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, self->m_turnTask, 0, &self->m_unk1FC, 0x11);
    return 0;
}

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
