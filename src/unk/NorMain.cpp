#include "include_asm.h"
#include "unk/NorMain.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamstat.h"
extern "C" int utlRandRange(int, int);
extern "C" int bwnIsBiting(int);
extern "C" int norCheckHpQuarter(NorMain *);
extern "C" int norCheckAnger(NorMain *);
extern "C" int func_0015130C(NorMain *);
extern "C" int norCheckPcState4(NorMain *);
extern "C" int norCheckNear(NorMain *);

extern int _vt$7NorMain;
extern int _vt$12NorOutAttack;
extern int _vt$10NorOutWalk;
extern int _vt$12NorOutBitten;
extern int _vt$10NorOutDead;
extern int _vt$13NorOutCounter;
extern int _vt$13NorOutBrownEv;
extern int _vt$10NorOutCoax;
extern int _vt$10NorOutTest;
extern EmyMemFn s_norFuncCountCallback;
extern DogActor D_006FE6A0[];

void *operator new(unsigned int size);
extern "C" void achrSetValue(ACHRstat *, int, void *);
extern "C" int i3rRootGetNodeIndexByName(void *, const char *);

extern "C" void norMainInit(NorMain *self, const NorInitParam *initParam)
{
    register int mode7 PS2_REG("$3") = 7;
    register int mode17 PS2_REG("$8") = 0x17;
    register int one PS2_REG("$2") = 1;
    register int c1C PS2_REG("$6") = 0x1C;
    register int mode8 PS2_REG("$7") = 8;
    register int mode3 PS2_REG("$18") = 3;
    register int mode9 PS2_REG("$19") = 9;
    register const NorInitParam *paramPtr PS2_REG("$20") = initParam;
    EmyOut *out;
    tagColParam param;

    self->m_stateModes[3] = mode7;
    self->m_stateModes[9] = mode17;
    self->m_stateModes[10] = mode17;
    self->m_stateModes[7] = c1C;
    self->m_stateModes[11] = mode8;
    self->m_stateModes[2] = mode3;
    self->m_stateModes[12] = mode9;
    self->m_sawTarget = 0;
    self->m_stateModes[0] = one;
    self->m_stateModes[1] = one;
    self->m_stateModes[4] = one;
    self->m_stateModes[5] = one;
    self->m_stateModes[6] = one;
    self->m_stateModes[8] = one;
    self->m_stateFlags[0] = 0;
    self->m_stateFlags[1] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[5] = one;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[6] = 0;
    self->m_stateFlags[7] = 0;
    self->m_stateFlags[8] = 0;

    out = (EmyOut *)operator new(0x7C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12NorOutAttack;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x4C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10NorOutWalk;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x48);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12NorOutBitten;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10NorOutDead;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13NorOutCounter;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13NorOutBrownEv;
    self->m_outs[6] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10NorOutCoax;
    self->m_outs[7] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10NorOutTest;
    self->m_outs[8] = out;

    achrGetValue((ACHRstat *)self->m_objStat, 0x18, &param);
    param.m_colCount = mode3;
    achrSetValue((ACHRstat *)self->m_objStat, 0x18, &param);
    self->m_isAngry = 0;
    self->m_flinchCount = 0;
    self->m_hitCount = 0;
    gamGetPcStat(&g_gamMan, 0x1C, &self->m_pcMaxHp);
    self->m_funcCount = 0;
    self->m_callback = s_norFuncCountCallback;
    self->m_initHp = paramPtr->m_initHp;
    self->m_comboStep = mode9;
    self->m_comboPhase = 0;
    ((GamSysWork *)g_scrMan.m_varBufA)->m_norThrownOff = 0;
    ((GamSysWork *)g_scrMan.m_varBufA)->m_norEventBusy = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/NorMain", D_002EF9E0);

INCLUDE_RODATA("asm/nonmatchings/unk/NorMain", D_002EF9F0);

INCLUDE_RODATA("asm/nonmatchings/unk/NorMain", s_norFuncCountCallback);

NorMain::~NorMain()
{
    m_vtbl = &_vt$7NorMain;
}

extern "C" void think__7NorMain(NorMain *self)
{
    if (self->m_thinkEnable != 0 && self->m_nextState == -1) {
        if (self->m_canAnger != 0 && norCheckAnger(self) != 0) {
            self->m_nextState = 5;
            return;
        }
        if (self->m_canCoax != 0 && norCheckPcState4(self) != 0) {
            self->m_nextState = 7;
        }
        if (self->m_canEvent != 0 && func_0015130C(self) != 0) {
            self->m_nextState = 6;
        }
        if (self->m_canTrans[4] != 0 && norCheckHpQuarter(self) != 0) {
            self->m_nextState = 4;
        }
        if (self->m_canTrans[3] != 0 && (self->m_flags30 & 0x11) == 1) {
            self->m_flinchCount++;
            const int table[6] = { 0, 50, 30, 40, 60, 100 };
            if (utlRandRange(0, 0x63) < table[self->m_flinchCount]) {
                self->m_flinchCount = 0;
                self->m_nextState = 3;
                return;
            }
        }
        if (self->m_canTrans[2] != 0 && bwnIsBiting(self->m_id) != -1) {
            self->m_holdTimer = utlRandRange(0x1E, 0x3C);
            self->m_nextState = 2;
        }
        int seen = norCheckNear(self);
        if (self->m_sawTarget != 0) {
            self->m_sawTarget = seen;
            if (self->m_sawTarget == 0 && self->m_canTrans[1] != 0) {
                self->m_nextState = 1;
            }
        } else {
            self->m_sawTarget = seen;
            if (self->m_sawTarget != 0 && self->m_canTrans[0] != 0) {
                self->m_nextState = 0;
            }
        }
    }
}

void NorMain::updateState()
{
    NorMain *self = this;

    self->m_stateChanged = 0;
    int flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 4;
        self->m_brain->m_state = 4;
        self->m_stateChanged = 1;
        self->m_flags30 = 0;
    } else {
        int next = self->m_nextState;
        if (next != -1) {
            int takenState = brainTake(self->m_brain, next);
            self->m_sawTarget = 0;
            if (takenState != 0) {
                self->m_curState = takenState;
                self->m_stateChanged = 1;
            } else {
                self->m_brain->m_state = self->m_curState;
            }
        } else if (flags & 1) {
            self->m_brain->m_state = self->m_curState;
            self->m_stateChanged = 1;
        }
    }
    self->m_flags30 = 0;
}

void NorMain::execState()
{
    NorMain *self = this;

    if (self->m_stateChanged != 0) {
        ((EmyOutVCall *)self->m_curOut)->exit();
        ((EmyMainVCall *)self)->stateChanged();
    }
    self->m_nextState = ((EmyOutVCall *)self->m_curOut)->exec();
}

int NorMain::enterState()
{
    NorMain *self = this;

    const _tagEnemyTransition *tbl;
    unsigned char count;
    signed char *base;
    int cur;

    tbl = self->m_stateTable;
    count = tbl->m_count;
    base = tbl->m_table;
    base += self->m_curState * count;
    for (int i = 0; i < count; ++i) {
        if (base[i] != 0) {
            self->m_canTrans[i] = 1;
        } else {
            self->m_canTrans[i] = 0;
        }
    }
    cur = self->m_curState;
    if (cur != 0) {
        if (cur >= 0) {
            if (cur < 9) {
                EmyOut *obj = self->m_outs[cur];
                self->m_curOut = obj;
                ((EmyOutVCall *)obj)->enter();
            }
        }
    }
    return 0;
}

extern "C" int norCheckHpQuarter(NorMain *self)
{
    return self->isHpBelowQuarter();
}

extern "C" int norCheckAnger(NorMain *self)
{
    unsigned short pcHp;
    int becameAngry = 0;

    gamGetPcStat(&g_gamMan, 0x1B, &pcHp);
    if (self->m_isAngry != 0) {
        return 0;
    }
    register int max PS2_REG("$2") = self->m_pcMaxHp;
    int half = max >> 1;
    if ((int)pcHp < half || self->m_funcCount >= 0xE11 || self->m_hitCount >= 4) {
        ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
        self->m_flag400Timer = 6;
        self->m_isAngry = 1;
        becameAngry = 1;
    }
    if (self->m_isAngry == 0) {
        gamSetObjFlag(&g_gamMan, self->m_id, 0x800);
    } else {
        gamClearObjFlag(&g_gamMan, self->m_id, 0x800);
    }
    return becameAngry;
}

extern "C" int func_0015130C(NorMain *)
{
    return 0;
}

extern "C" int norCheckPcState4(NorMain *self)
{
    return emyIsPcState4(self);
}

extern "C" int norCheckNear(NorMain *self)
{
    float dist;
    int oid;
    int nearPc;
    int nearDog;

    achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
    if (g_gamMan.m_pc != 0) {
        oid = g_gamMan.m_pc->m_oid;
    } else {
        oid = 0;
    }
    nearPc = emyIsNearAhead(dist, 3.1415926f, 1, oid, (ACHRstat *)self->m_objStat);
    if (g_gamMan.m_dog != 0) {
        oid = g_gamMan.m_dog->m_oid;
    } else {
        oid = 0;
    }
    nearDog = emyIsNearAhead(dist, 3.1415926f, 1, oid, (ACHRstat *)self->m_objStat);
    return (nearPc != 0) | (nearDog != 0);
}

extern "C" int norCheckCoax(NorMain *self)
{
    int elapsed = self->m_funcCount - 1000;
    if (elapsed < 0) {
        return 0;
    }
    if (elapsed == 0) {
        return 1;
    }
    return (elapsed % 700) < 200;
}

extern "C" int norTickWait(NorMain *self)
{
    int nextCount = self->m_waitCount + 1;
    self->m_waitCount = nextCount;
    return self->m_waitLen < nextCount;
}

extern "C" void norSetWait(NorMain *self, int waitLen)
{
    self->m_waitLen = waitLen;
    self->m_waitCount = 0;
}

extern "C" int norTickHoldTimer(NorMain *self)
{
    int nextTimer = self->m_holdTimer - 1;
    self->m_holdTimer = nextTimer;
    return (unsigned int)~nextTimer >> 0x1F;
}

extern "C" int NorMain__vfunc_07(NorMain *self)
{
    int flag;
    unsigned short hpVal;

    gamGetPcStat(&g_gamMan, 0x1B, &hpVal);
    flag = false;
    if ((int)hpVal < ((self->m_pcMaxHp * 3) >> 2))
    {
        flag = true;
    }
    if (self->m_funcCount >= 0xE11) {
        flag = 1;
    }
    achrGetValue((ACHRstat *)self->m_objStat, 0x1B, &hpVal);
    if (hpVal < ((unsigned int)self->m_initHp >> 1)) {
        flag = 1;
    }
    if (self->m_isAngry != 0 || flag == 0) {
        return 0;
    }
    else
    {
        return 1;
    }
}

extern "C" void func_00151508(NorMain *self)
{
    float mat[4][4];
    int actorId = ((ACHRstat *)self->m_objStat)->m_chrID;
    if (actorId >= 0) {
        DogActor *actor = &D_006FE6A0[actorId];
        int idx = actor->getNodeIndexByName("p_hit");
        if (idx >= 0) {
            actor->vfunc17(mat, idx);
        }
    }
}
