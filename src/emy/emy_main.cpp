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
extern "C" int utlRandRange(int, int) ASM_NOTHROW;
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
extern BedMemory g_bedMemory;
extern const char D_002F14B8[];
extern int s_emyPainSoundsCaseZero[];
extern int s_emyPainSoundsCaseOne[];
extern int s_emyPainSoundsCaseTwo[];
extern int s_emyPainSoundsCaseThree[];
extern int s_emyPainSoundsCaseFour[];
extern int s_emyPainSoundsCaseFive[];
extern int s_emyPainSoundsCaseSix[];
extern int s_emyPainSoundsCaseSeven[];

extern EmyMemFn s_emyDefaultCallback;
extern int _vt$7EmyMain;
extern int _vt$10EmyManager;

extern "C" int grgIsNear(EmyMain *);
extern "C" void emyUpdateGroups(EmyManager *);
extern "C" void emyManStep(EmyManager *);
extern "C" unsigned int emyManAdd(EmyManager *, int, unsigned short, ACHRstat *, unsigned int, int, const float *, unsigned int, int, int, int);
extern "C" EmyMain *emyManFind(EmyManager *self, int oid);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
extern "C" void achrSetValue(ACHRstat *, int, void *);

// MagSystem g_magSystem is declared in mag/magsystem.h. Including that
// header here changes this file's code (ee-gcc 2.96's output depends on
// how much the compiler has read; see the commit message), so this file
// keeps a declaration of the same type.
class MagSystem;
extern MagSystem g_magSystem;

extern "C" void emyManClear(EmyManager *self);
extern "C" void emyManRemoveAll(EmyManager *self);

extern "C" void __10EmyManager(EmyManager *self)
{
    self->m_vtbl = &_vt$10EmyManager;
    emyManClear(self);
    return (void)memset(self->m_kindLimits, 0x64, sizeof(self->m_kindLimits));
}

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void emyManClear(EmyManager *self)
{
    memset(self->m_emy, 0, sizeof(self->m_emy));
    memset(self->m_slotVal, 0, sizeof(self->m_slotVal));
    self->m_flag134 = 0;
    self->m_flag135 = 0;
    self->m_emyOid1 = 0;
    self->m_emyOid2 = 0;
    memset(self->m_groups, 0, sizeof(self->m_groups));
    self->m_oidSerial = 0;
    self->m_unk140 = 0;
}


extern "C" void dtor_10EmyManager(EmyManager *self, int flags)
{
    self->m_vtbl = &_vt$10EmyManager;
    emyManRemoveAll(self);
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
    emyManStep(self);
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
        if (group->m_on && !group->m_entering && group->m_outNum < group->m_maxOut) {
            int i;
            EmyMain **slots;
            for (i = 0; i < 0x40; i++) {
                slots = self->m_emy;
                EmyMain **slot = slots + i;
                register EmyMain *enemy PS2_REG("$4") = *slot;
                EmyGroupMember *member = &enemy->m_groupMember;
                if (enemy && member->m_groupNo == groupNo && member->m_entryStat == 0) {
                    if (group->m_started) {
                        int delay = group->m_delay;
                        register int negative PS2_REG("$2") = delay < 0;
                        int adjusted = delay + negative;
                        register int half PS2_REG("$4") = adjusted >> 1;
                        member->m_entryDelay = utlRandRange(half, delay + half);
                    } else {
                        member->m_entryDelay = 0;
                        group->m_started = 1;
                    }
                    member->m_entryStat = 1;
                    group->m_entering = 1;
                    group->m_outNum++;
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
                    if (enemy && member->m_groupNo == groupNo && member->m_entryStat == 5 &&
                        member->m_deadNo == group->m_returnNo) {
                        objGetPos((ObjStat *)enemy->m_objStat, pos);
                        float y = gamGetGroundYAt(&g_gamMan, pos);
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
                        effect.blood.m_holdFrames = duration;
                        effect.blood.m_normal.x = 0.0f;
                        effect.blood.m_normal.z = 0.0f;
                        effect.blood.m_delay = 0;
                        int delay = group->m_delay;
                        register int negative PS2_REG("$2") = delay < 0;
                        int adjusted = delay + negative;
                        register int half PS2_REG("$4") = adjusted >> 1;
                        member->m_entryDelay = utlRandRange(half, delay + half);
                        member->m_entryStat = 4;
                        member->m_deadNo = 0;
                        member->m_sinkTime = 0;
                        group->m_entering = 1;
                        group->m_outNum++;
                        group->m_returnNo++;
                        break;
                    }
                }
            }
        }
    }
}

extern "C" void emyManStep(EmyManager *self)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *enemy = self->m_emy[i];
        if (enemy == 0) {
            continue;
        }
        emyRunCallback(enemy);
        int *sub = &enemy->m_groupNo;
        if (sub[0] != 0) {
            EmyGroup *group = &self->m_groups[sub[0]];
            emyWaitEntry(enemy, group->m_unk0C, group->m_pos, group->m_rotY);
            if (sub[1] != 3) {
                continue;
            }
        }
        if (enemy->m_active != 0) {
            if (((ACHRstat *)enemy->m_objStat)->m_flg & 0x200) {
                emyClearPoseQueued(enemy);
            } else {
                if (enemy->m_flag400Timer > 0) {
                    emyTickFlag400(enemy);
                }
                emyLeavePose(enemy);
                EmyVtblEntry *vtblSlot4 = (EmyVtblEntry *)enemy->m_vtbl + 4;
                ((void (*)(char *))vtblSlot4->m_pfn)((char *)enemy + vtblSlot4->m_delta);
                EmyVtblEntry *vtblSlot5 = (EmyVtblEntry *)enemy->m_vtbl + 5;
                ((void (*)(char *))vtblSlot5->m_pfn)((char *)enemy + vtblSlot5->m_delta);
                EmyVtblEntry *vtblSlot6 = (EmyVtblEntry *)enemy->m_vtbl + 6;
                ((void (*)(char *))vtblSlot6->m_pfn)((char *)enemy + vtblSlot6->m_delta);
            }
        }
    }
}

extern "C" void emyManSetGroupState(EmyManager *self, int idx, int onState)
{
    self->m_groups[idx].m_on = onState;
}

extern "C" int emyManTakeGroupNo(EmyManager *self, int idx)
{
    int old = self->m_groups[idx].m_deadNum;
    self->m_groups[idx].m_deadNum = old + 1;
    self->m_groups[idx].m_outNum--;
    return old;
}

extern "C" void emyManClearGroupEntering(EmyManager *self, int idx)
{
    self->m_groups[idx].m_entering = 0;
}

extern "C" void emyManSetGroup(EmyManager *self, int idx, int maxOut, int delay, int maxActive, int waitFrames, const float *pos, float rotY)
{
    if (idx < 9 && maxOut < 0x11 && maxActive < 0x11) {
        self->m_groups[idx].m_on = 1;
        self->m_groups[idx].m_started = 0;
        self->m_groups[idx].m_maxOut = maxOut;
        if (delay < 0x3C) {
            delay = 0x3C;
        }
        self->m_groups[idx].m_delay = delay;
        self->m_groups[idx].m_unk08 = maxActive;
        self->m_groups[idx].m_unk0C = waitFrames;
        self->m_groups[idx].m_pos[0] = pos[0];
        self->m_groups[idx].m_pos[1] = pos[1];
        self->m_groups[idx].m_pos[2] = pos[2];
        self->m_groups[idx].m_rotY = rotY;
    }
}

extern "C" unsigned int emyManAddNew(EmyManager *man, int kind, unsigned short chrNo, ACHRstat *objStat, unsigned int paramP, int table, const float *pos, unsigned int oid, int group)
{
    return emyManAdd(man, kind, chrNo, objStat, paramP, table, pos, oid, group, 1, 0);
}

extern "C" unsigned int emyManAddAs(EmyManager *man, int kind, unsigned short chrNo, ACHRstat *objStat, unsigned int paramP, int table, const float *pos, unsigned int oid, int appear)
{
    return emyManAdd(man, kind, chrNo, objStat, paramP, table, pos, oid, 0, 0, appear);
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
extern "C" int emyMakeBrain(EmyMain *self, int brainNo, const EmyBrainParam *param);
extern "C" void *emyMainCtor(EmyMain *self, int oid, int chrNo, void *objStat, int paramPtr, const _tagEnemyTransition *stateTable, int posPtr);
extern "C" int emySetParam(EmyMain *self, const NorInitParam *param);
extern "C" void hfmMakeItem(HfmMain *self);
extern "C" void gamSetActorBits(GamMan *gamMan, unsigned int oid, int bitFlag);
extern int s_emyDefaultActorSnd[];
extern int s_pigActorSoundIds[];
extern int s_hfmActorSoundIds[];
extern int s_norActorSoundIds[];
extern int _vt$7DwfMain;
extern "C" void dwfMainInit(DwfMain *self);
extern int _vt$7PigMain;
extern "C" void pigMainInit(PigMain *self);
extern int _vt$7GotMain;
extern "C" void gotMainInit(GotMain *self);
extern int _vt$7FshMain;
extern "C" void fshMainInit(FshMain *self);
extern int _vt$7BdsMain;
extern "C" void bdsMainInit(BdsMain *self);
extern int _vt$7BdlMain;
extern "C" void bdlMainInit(BdlMain *self);
extern int _vt$7HfmMain;
extern "C" void hfmMainInit(HfmMain *self);
extern int _vt$7MrtMain;
extern "C" void mrtMainInit(MrtMain *self);
extern int _vt$7ClrMain;
extern "C" void ClrMain__vfunc_07(ClrMain *self);
extern int _vt$7GrgMain;
extern "C" void grgMainInit(GrgMain *self);
extern int _vt$7NorMain;
extern "C" void norMainInit(NorMain *self, const NorInitParam *initParam);

static inline DwfMain *newDwfMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    DwfMain *self = (DwfMain *)::operator new(sizeof(DwfMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7DwfMain;
    dwfMainInit(self);
    return self;
}

static inline PigMain *newPigMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    PigMain *self = (PigMain *)::operator new(sizeof(PigMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7PigMain;
    pigMainInit(self);
    return self;
}

static inline GotMain *newGotMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    GotMain *self = (GotMain *)::operator new(sizeof(GotMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7GotMain;
    gotMainInit(self);
    return self;
}

static inline FshMain *newFshMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    FshMain *self = (FshMain *)::operator new(sizeof(FshMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7FshMain;
    fshMainInit(self);
    return self;
}

static inline BdsMain *newBdsMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    BdsMain *self = (BdsMain *)::operator new(sizeof(BdsMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7BdsMain;
    bdsMainInit(self);
    return self;
}

static inline BdlMain *newBdlMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    BdlMain *self = (BdlMain *)::operator new(sizeof(BdlMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7BdlMain;
    bdlMainInit(self);
    return self;
}

static inline HfmMain *newHfmMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    HfmMain *self = (HfmMain *)::operator new(sizeof(HfmMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7HfmMain;
    hfmMainInit(self);
    return self;
}

static inline MrtMain *newMrtMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    MrtMain *self = (MrtMain *)::operator new(sizeof(MrtMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7MrtMain;
    mrtMainInit(self);
    return self;
}

static inline ClrMain *newClrMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    ClrMain *self = (ClrMain *)::operator new(sizeof(ClrMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7ClrMain;
    ClrMain__vfunc_07(self);
    return self;
}

static inline GrgMain *newGrgMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    GrgMain *self = (GrgMain *)::operator new(sizeof(GrgMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7GrgMain;
    grgMainInit(self);
    return self;
}

static inline NorMain *newNorMain(int oid, int chrNo, ACHRstat *stat, const NorInitParam *param, const _tagEnemyTransition *table, int pos)
{
    NorMain *self = (NorMain *)::operator new(sizeof(NorMain));
    emyMainCtor(self, oid, chrNo, stat, (int)param, table, pos);
    self->m_vtbl = &_vt$7NorMain;
    norMainInit(self, param);
    return self;
}

static inline void EmySetActorSnd(int chrIdx, int *table)
{
    g_magSystem.m_scene.m_actor_snd[chrIdx] = table;
}

extern "C" unsigned int emyManAdd(EmyManager *self, int kind, unsigned short chrNo, ACHRstat *stat, unsigned int paramP, int table, const float *pos, unsigned int oid, int group, int makeOid, int appear)
{
    const NorInitParam *param = (const NorInitParam *)paramP;
    unsigned short appearNo = appear;
    if (group >= 9) {
        return 0;
    }
    if (kind >= 0xB) {
        return 0;
    }
    int slotIdx = 0;
    while (self->m_emy[slotIdx] != 0) {
        slotIdx++;
        if (slotIdx == 0x40) {
            return 0;
        }
    }
    if (oid == 0) {
        if (makeOid == 0) {
            return 0;
        }
        int serial = self->m_oidSerial;
        if (serial >= 0x10) {
            return 0;
        }
        oid = serial + 0x9100006F;
        unsigned int newOid = oid;
        g_gamMan.m_achrTbl[oid & 0x1FF] = stat;
        achrSetValue(stat, 1, &newOid);
        self->m_oidSerial++;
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
    unsigned int limit = self->m_kindLimits[kind];
    if (limit != 0 && limit < count) {
        return 0;
    }
    switch (kind) {
    case 0: {
        self->m_emy[slotIdx] = newDwfMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        if (makeOid != 0) {
            emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        } else {
            self->m_emy[slotIdx]->m_curState = 4;
            achrSetValue(stat, 0x5E, &appearNo);
            emyMakeBrain(self->m_emy[slotIdx], 4, (const EmyBrainParam *)table);
        }
        emySetParam(self->m_emy[slotIdx], param);
        emyMakeWeapon(self->m_emy[slotIdx]);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_emyDefaultActorSnd);
        break;
    }
    case 1: {
        self->m_emy[slotIdx] = newPigMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        emyMakeWeapon(self->m_emy[slotIdx]);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_pigActorSoundIds);
        break;
    }
    case 2: {
        self->m_emy[slotIdx] = newGotMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        emyMakeWeapon(self->m_emy[slotIdx]);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_emyDefaultActorSnd);
        break;
    }
    case 3: {
        self->m_emy[slotIdx] = newFshMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_emyDefaultActorSnd);
        break;
    }
    case 4: {
        self->m_emy[slotIdx] = newBdsMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_emyDefaultActorSnd);
        break;
    }
    case 5: {
        self->m_emy[slotIdx] = newBdlMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_emyDefaultActorSnd);
        break;
    }
    case 6: {
        self->m_emy[slotIdx] = newHfmMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        hfmMakeItem((HfmMain *)self->m_emy[slotIdx]);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_hfmActorSoundIds);
        break;
    }
    case 7: {
        self->m_emy[slotIdx] = newMrtMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        break;
    }
    case 8: {
        self->m_emy[slotIdx] = newClrMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        break;
    }
    case 9: {
        self->m_emy[slotIdx] = newGrgMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        break;
    }
    case 10: {
        self->m_emy[slotIdx] = newNorMain(oid, chrNo, stat, param, (const _tagEnemyTransition *)table, (int)pos);
        emyMakeBrain(self->m_emy[slotIdx], param->m_brainNo, (const EmyBrainParam *)table);
        emySetParam(self->m_emy[slotIdx], param);
        EmySetActorSnd(gamGetChrID(&g_gamMan, oid), s_norActorSoundIds);
        break;
    }
    case 11:
    default:
        return 0;
    }
    self->m_emy[slotIdx]->setGroup(group);
    ((EmyMainVCall *)self->m_emy[slotIdx])->stateChanged();
    if (group == 0) {
        self->m_groups[0].m_unk0C = 0x1E;
    }
    gamSetActorBits(&g_gamMan, oid, 1);
#ifdef ROR_ENHANCE
    ror_enhance_foe(self->m_emy[slotIdx]);
#endif
    return oid;
}

extern "C" void emyManRemove(EmyManager *self, int oid)
{
    int i;
    EmyMain *enemy;
    for (i = 0; ; i++) {
        if (i == 0x40) {
            return;
        }
        enemy = self->m_emy[i];
        if (enemy != 0 && enemy->m_id == oid) {
            break;
        }
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 1;
    ((void (*)(char *, int))entry->m_pfn)((char *)enemy + entry->m_delta, 3);
    self->m_emy[i] = 0;
    self->m_slotVal[i] = 0;
}

extern "C" void emyManRemoveAll(EmyManager *self)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *enemy = self->m_emy[i];
        if (enemy != 0) {
            EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 1;
            ((void (*)(char *, int))entry->m_pfn)((char *)enemy + entry->m_delta, 3);
        }
    }
    emyManClear(self);
}

extern "C" void emyManResetGroups(EmyManager *self)
{
    self->m_flag134 = 0;
    self->m_flag135 = 0;
    self->m_emyOid1 = 0;
    self->m_emyOid2 = 0;
    memset(self->m_groups, 0, sizeof(self->m_groups));
    self->m_oidSerial = 0;
}

extern "C" void emyManSetFlags30(EmyManager *self, int oid, int flags)
{
    (void)self;
    (void)oid;
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        emySetFlags30(enemy, flags);
    }
}

extern "C" void emyManSetLimit(EmyManager *self, int idx, int limit)
{
    self->m_kindLimits[idx] = limit;
}

extern "C" void emyManSetActive(EmyManager *self, int oid, int active)
{
    (void)self;
    (void)oid;
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        emySetActive(enemy, active);
    }
}

extern "C" EmyMain *emyManFind(EmyManager *self, int oid)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *enemy = self->m_emy[i];
        if (enemy != 0 && enemy->m_id == oid) {
            return enemy;
        }
    }
    return 0;
}

extern "C" int emyManHasGrabber(EmyManager *self, int idx)
{
    if (idx == 0) {
        return self->m_flag134 != 0;
    }
    return self->m_flag135 != 0;
}

extern "C" void emyManSetGrabber(EmyManager *self, int idx, int grabberOid)
{
    if (idx == 0) {
        self->m_emyOid1 = grabberOid;
        self->m_flag134 = 1;
        return;
    }
    self->m_emyOid2 = grabberOid;
    self->m_flag135 = 1;
}

extern "C" void emyManClearGrabber(EmyManager *self, int idx)
{
    if (idx == 0) {
        self->m_flag134 = 0;
        self->m_emyOid1 = 0;
    } else {
        self->m_flag135 = 0;
        self->m_emyOid2 = 0;
    }
}

extern "C" int func_0016373C(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    return func_001656B4(enemy);
}

extern "C" int emyManCanBeBitten(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    return emyCanBeBitten(enemy);
}

extern "C" int emyManCanDamage(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return enemy->m_canDamage;
    }
    return 0;
}

extern "C" int emyManIsItemTaken(EmyManager *self, int itemOid)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *enemy = self->m_emy[i];
        if (enemy != 0) {
            EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
            int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
            switch (emyKind) {
            case 0:
                if (enemy->m_curState == 0xB) {
                    if (((EmyOutItemView *)enemy->m_curOut)->m_targetId == itemOid) {
                        return 1;
                    }
                } else if (enemy->m_curState == 0xC) {
                    if (((EmyOutItemView *)enemy->m_curOut)->m_itemOid == itemOid) {
                        return 1;
                    }
                }
                break;
            case 1:
                if (enemy->m_curState == 0xB) {
                    if (((EmyOutItemView *)enemy->m_curOut)->m_targetId == itemOid) {
                        return 1;
                    }
                } else if (enemy->m_curState == 0xC) {
                    if (((EmyOutItemView *)enemy->m_curOut)->m_itemOid == itemOid) {
                        return 1;
                    }
                }
                break;
            case 2:
                if (enemy->m_curState == 0xB) {
                    if (((EmyOutItemView *)enemy->m_curOut)->m_targetId == itemOid) {
                        return 1;
                    }
                } else if (enemy->m_curState == 0xC) {
                    if (((EmyOutItemView *)enemy->m_curOut)->m_itemOid == itemOid) {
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

extern float s_emyBodyRadii[];

extern "C" float emyManGetBodyRadius(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        goto fail;
    }
    {
        EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
        float *tbl = s_emyBodyRadii;
        int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
        return tbl[emyKind];
    }
fail:
    return 0.0f;
}

extern float s_emyAimRadii[];

extern "C" float emyManGetAimRadius(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        goto fail;
    }
    {
        EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
        float *tbl = s_emyAimRadii;
        int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
        return tbl[emyKind];
    }
fail:
    return 0.0f;
}

extern float s_emyAimWeights[];

extern "C" float emyManGetAimWeight(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        goto fail;
    }
    {
        EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
        float *tbl = s_emyAimWeights;
        int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
        return tbl[emyKind];
    }
fail:
    return 0.0f;
}

extern "C" int emyManIsInDamage(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    int dmgFlg = ((ACHRstat *)enemy->m_objStat)->m_flg & 0x200;
    return dmgFlg != 0;
}

extern "C" void emyManClearFlag400(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        ACHRstat *objStat = (ACHRstat *)enemy->m_objStat;
        objStat->m_flg &= ~0x400;
    }
}

extern "C" int emyManHasAnyGrabber(EmyManager *self)
{
    return (self->m_flag134 | self->m_flag135) != 0;
}

extern "C" int emyManHasHitPose(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    return enemy->m_hitPose != 0;
}

extern "C" void emyManGetGrabbers(EmyManager *self, int *outOid1, int *outOid2)
{
    *outOid1 = self->m_emyOid1;
    *outOid2 = self->m_emyOid2;
}

extern "C" void emyManSetNoBite(EmyManager *self, int oid, int noBite)
{
    (void)self;
    (void)oid;
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        enemy->m_noBite = noBite;
    }
}

extern "C" int emyManWasHit(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return enemy->m_wasHit;
    }
    return 0;
}

extern "C" int emyManGetState(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return enemy->m_curState;
    }
    return 0;
}

extern "C" int emyManSetHfmHold(EmyManager *self, int oid, int isHolding)
{
    (void)self;
    (void)oid;
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        ((HfmMain *)enemy)->m_isHolding = isHolding;
        return 1;
    }
    return 0;
}

extern "C" int emyManIsGrgNear(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return grgIsNear(enemy);
    }
    return 1;
}

extern "C" void emyManStartGrg(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        grgStart((GrgMain *)enemy);
    }
}

extern "C" int emyManGetKind(EmyManager *self, unsigned int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
    return ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
}

extern "C" void emyManSetHitSide(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        enemy->m_hitSide = 1;
    }
}

extern "C" void emyManClearHitSide(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        enemy->m_hitSide = 0;
    }
}

extern "C" int emyManGetPainSound(EmyManager *self, int oid, unsigned int soundKind)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
    unsigned int emyKind = ((unsigned int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
    if (emyKind >= 4) {
        return 0;
    }
    unsigned int idx = enemy->m_voiceIdx;
    switch (soundKind) {
    case 0:
        return s_emyPainSoundsCaseZero[idx];
    case 1:
        return s_emyPainSoundsCaseOne[idx];
    case 2:
        return s_emyPainSoundsCaseTwo[idx];
    case 3:
        return s_emyPainSoundsCaseThree[idx];
    case 4:
        return s_emyPainSoundsCaseFour[idx];
    case 5:
        return s_emyPainSoundsCaseFive[idx];
    case 6:
        return s_emyPainSoundsCaseSix[idx];
    case 7:
    default:
        return s_emyPainSoundsCaseSeven[idx];
    }
}

extern "C" int emyManGetMaxHp(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return enemy->m_maxHp;
    }
    return 0;
}

extern int s_emySectaTypeTable[];

extern "C" int emyManGetSectaNo(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    int *tbl = s_emySectaTypeTable;
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
    int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
    return tbl[emyKind];
}

extern "C" void emyManPause(EmyManager *self, int oid, int paused)
{
    (void)self;
    (void)oid;
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        enemy->pause(paused);
    }
}

extern "C" void emyManStopMove(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        enemy->m_moveTask->stop();
    }
}

extern "C" void emyManStartFlag400(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        enemy->m_flag400Timer = 6;
    }
}

extern "C" int emyManGetSound(EmyManager *self, int oid, int soundKind)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return emyGetSoundNo(enemy, soundKind);
    }
    return 0;
}

extern "C" void emyManCutHoldTimer(EmyManager *self, int oid, int delta)
{
    (void)self;
    (void)oid;
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        hfmCutHoldTimer((HfmMain *)enemy, delta);
    }
}

extern "C" int emyManGetHfmHold(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        return ((HfmMain *)enemy)->m_isHolding;
    }
    return 0;
}

extern "C" int emyManGetNorGrabSide(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
    int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
    if (emyKind != 0xA) {
        return 0;
    }
    return ((NorMain *)enemy)->m_grabSide;
}

extern "C" int emyManGetHfmRideSide(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
    int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
    if (emyKind != 6) {
        return 0;
    }
    return ((HfmMain *)enemy)->m_rideSide;
}

extern "C" int emyManIsClrHide(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    EmyVtblEntry *entry = (EmyVtblEntry *)enemy->m_vtbl + 3;
    int emyKind = ((int (*)(char *))entry->m_pfn)((char *)enemy + entry->m_delta);
    if (emyKind != 8) {
        return 0;
    }
    return ((ClrMain *)enemy)->m_unk248;
}

extern "C" void emyManDropWeapon(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy != 0) {
        emyDropWeapon(enemy);
    }
}

extern "C" int emyManIsFlag30Bit0(EmyManager *self, int oid)
{
    EmyMain *enemy = emyManFind(self, oid);
    if (enemy == 0) {
        return 0;
    }
    return enemy->isFlag30Bit0();
}

extern "C" void emyManSetSlotVal(EmyManager *self, int oid, int slotNum)
{
    for (int i = 0; i < 0x40; i++) {
        EmyMain *enemy = self->m_emy[i];
        if (enemy != 0 && enemy->m_id == oid) {
            int *slot = (int *)((i * 4) + (int)self);
            slot[0xCC] = slotNum;
        }
    }
}

extern "C" int emyManCountSlotVal(EmyManager *self)
{
    int count = 0;
    int off = 0x300;
    for (int rem = 0x3F; rem >= 0; rem--) {
        char *slotPtr = (char *)self + off;
        off += 4;
        if (*(int *)(slotPtr + 0x30) != 0) {
            count++;
        }
    }
    return count;
}

extern "C" void *emyMainCtor(EmyMain *self, int oid, int chrNo, void *objStat, int paramPtr, const _tagEnemyTransition *stateTable, int posPtr)
{
    (void)chrNo;
    (void)paramPtr;
    self->m_id = oid;
    self->m_vtbl = &_vt$7EmyMain;
    self->m_nextState = -1;
    self->m_stateTable = stateTable;
    self->m_active = 1;
    self->m_canDamage = 1;
    self->m_noBite = 0;
    self->m_wasHit = 0;
    self->m_brain = 0;
    self->m_objStat = 0;
    self->m_curOut = 0;
    self->m_thinkEnable = 1;
    self->m_actionDone = 1;
    self->m_flags30 = 0;
    self->m_hitPose = 0;
    self->m_callback = s_emyDefaultCallback;
    self->m_motSpeed = 1.0f;
    self->m_variant = 0;
    self->m_unk1EC = 0;
    self->m_moveTask = 0;
    self->m_turnTask = 0;
    memset(self->m_sndSlots, 0, sizeof(self->m_sndSlots));
    self->m_objStat = objStat;
    if (posPtr != 0) {
        achrSetValue((ACHRstat *)objStat, 0x59, (void *)posPtr);
    }
    return memset(self->m_outs, 0, sizeof(self->m_outs));
}

// EmyMain's destructor (vtable slot 1); the derived controllers' destructors
// run it last.
EmyMain::~EmyMain()
{
    unsigned int itemOid;
    m_vtbl = &_vt$7EmyMain;
    achrGetValue((ACHRstat *)m_objStat, 0x67, &itemOid);
    if (itemOid != 0) {
#ifdef AVOID_UB
        // When a chapter ends, what she held may be gone first: -1 then
        if (gamGetChrID(&g_gamMan, itemOid) >= 0)
#endif
        attachActor__9MagSystemiii(&g_magSystem, gamGetChrID(&g_gamMan, itemOid), -1, 0);
        gamRemoveObject(&g_gamMan, itemOid);
        itemOid = 0;
        achrSetValue((ACHRstat *)m_objStat, 0x67, &itemOid);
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
    if (taskIsAlive(&g_gamTaskMan, m_moveTaskID) != 0) {
        taskKill(&g_gamTaskMan, m_moveTaskID);
    }
    if (taskIsAlive(&g_gamTaskMan, m_turnTaskID) != 0) {
        taskKill(&g_gamTaskMan, m_turnTaskID);
    }
}

extern "C" int emyMakeBrain(EmyMain *self, int brainNo, const EmyBrainParam *param)
{
    int row = 0;
    self->m_brain = new EmyBrain(brainNo);

    int cols = param->m_cols;
    int rows = param->m_rows;
    const signed char *data = param->m_data;
    EmyBrainPair *buf = (EmyBrainPair *)g_bedMemory.alloc(cols * 2, D_002F14B8, 0x91, 0, 2);

    if (rows != 0) {
        do {
            int col = 0;
            int count = 0;
            if (cols != 0) {
                EmyBrainPair *dst = buf;
                int base = row * cols;
                do {
                    signed char transCell = data[base + col];
                    if (transCell != 0) {
                        dst->m_val = transCell;
                        count++;
                        dst->m_col = col;
                        dst++;
                    }
                    col++;
                } while (col < cols);
            }
            if (count != 0) {
                GamValueTable *node = (GamValueTable *)__builtin_new(0x20);
                valueTableAlloc(node, row, count);
                if (count > 0) {
                    int rem = count;
                    EmyBrainPair *src = buf;
                    do {
                        rem--;
                        valueTableAdd(node, src->m_col, src->m_val);
                        src++;
                    } while (rem != 0);
                }
                self->m_brain->setNode(row, node);
            }
            row++;
        } while (row < rows);
    }

    heapFree(buf);
    return 0;
}

#include "unk/TskEnemyTurn.h"
extern "C" float utlRandFloat(float, float);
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

extern "C" int emySetParam(EmyMain *self, const NorInitParam *theParam)
{
    unsigned short initHp;
    unsigned short range;
    int zero = 0;
    float pos[4];
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x200000;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400000;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x20000000;
    gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
    float rot = 3.1415926f;
    achrSetValue(((ACHRstat *)self->m_objStat), 0x1105, &rot);
    NorInitParam *param = (NorInitParam *)g_bedMemory.alloc(sizeof(NorInitParam), D_002F14B8, 0xD3, 0, 2);
    *param = *theParam;
    achrSetValue(((ACHRstat *)self->m_objStat), 7, &zero);
    achrSetValue(((ACHRstat *)self->m_objStat), 6, param);
    achrGetValue(((ACHRstat *)self->m_objStat), 0x59, pos);
    achrSetValue(((ACHRstat *)self->m_objStat), 5, pos);
    unsigned int chrNo = gamGetUid(&g_gamMan, self->m_id);
    unsigned short *hpPtr = &initHp;
    unqGetValue((GamUnqMan *)g_gamMan.m_unq, chrNo, 0x1C, hpPtr);
    unqGetValue((GamUnqMan *)g_gamMan.m_unq, chrNo, 0x1F, &range);
    initHp = utlRandRange(initHp - range, initHp + range);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x1B, hpPtr);
    self->m_maxHp = initHp;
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
    achrSetValue(((ACHRstat *)self->m_objStat), 0x5B, &param->m_unk38);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x5C, &param->m_unk3C);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x5F, &param->m_sightRange);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x68, &param->m_atkSector);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x69, &param->m_unk48);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x5A, &param->m_soundBankIdx);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x5E, &param->m_reviveCount);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x63, &param->m_unk50);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x66, &param->m_weaponUid);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x6A, &param->m_maxComboHits);
    achrSetValue(((ACHRstat *)self->m_objStat), 0x67, &param->m_weaponOid);
    self->m_kind = param->m_kind;
    self->m_stareDelay = utlRandRange(0, 0x14);
    self->m_stareCooldown = 0;
    self->m_curState = param->m_brainNo;
    float baseSpeed = ((const float *)emyGetMoveParam(self))[5];
    self->m_motSpeed = utlRandFloat(baseSpeed * 0.9f, baseSpeed * 1.1f);
    heapFree(param);
    self->m_moveTask = new TskEnemyMove;
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, self->m_moveTask, 0, &self->m_moveTaskID, 0x11);
    self->m_turnTask = new TskEnemyTurn;
    taskAdd(&g_gamTaskMan, 1, -1, 1, 0, self->m_turnTask, 0, &self->m_turnTaskID, 0x11);
    return 0;
}

extern "C" void updateState__7EmyMain(EmyMain *self)
{
    self->m_stateChanged = 0;
    int next = self->m_nextState;
    if (next != -1) {
        int nextState = brainTake(self->m_brain, next);
        if (nextState != 0) {
            self->m_curState = nextState;
            self->m_stateChanged = 1;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F1290);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyDefaultActorSnd);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_pigActorSoundIds);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_hfmActorSoundIds);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_norActorSoundIds);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyBodyRadii);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyAimRadii);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyAimWeights);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseZero);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseOne);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseTwo);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseThree);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseFour);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseFive);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseSix);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyPainSoundsCaseSeven);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emySectaTypeTable);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F14A0);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", s_emyDefaultCallback);

INCLUDE_RODATA("asm/nonmatchings/emy/emy_main", D_002F14B8);
