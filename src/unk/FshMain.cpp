#include "include_asm.h"
#include "unk/TskEnemyTurn.h"
#include "emy/emy.h"
#include "unk/FshMain.h"
#include "unk/TskEnemyMoveClass.h"
#include "mag/magsystem.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "unk/001D1BEC.h"
#include "snd/sndman.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
extern "C" float atan2f(float, float);
static inline float fshWrapAngle(float angle)
{
    if (angle < -3.14159265358979323846) {
        angle += 2.0 * 3.14159265358979323846;
    }
    if (angle > 3.14159265358979323846) {
        angle -= 2.0 * 3.14159265358979323846;
    }
    return angle;
}
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

struct FshOutDisappear : EmyOut {
    void enter();
    void exit();
};

struct FshOutAppear : EmyOut {
    void enter();
};

struct FshOutAtk : EmyOut {
    int m_phaseFrames;                        // +0x38
    int m_atkFrame;                        // +0x3C
    unsigned short m_variant;             // +0x40
    unsigned short m_isAlert;             // +0x42
    int m_queuedStep;                        // +0x44
    int m_queuedMtn;                        // +0x48
    int m_queuedBlend;                        // +0x4C
    int m_queuedSe;                        // +0x50
    int m_pcHitCount;                        // +0x54
    int m_dogHitCount;                        // +0x58

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutAtk) == 0x5C, FshOutAtk_size);

struct FshOutWait : EmyOut {
    void enter();
    int exec();
};

struct FshOutWalk : EmyOut {
    int m_stepTimer;                        // +0x38

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutWalk) == 0x3C, FshOutWalk_size);

struct FshOutSerch : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct FshOutRound : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct FshOutStared : EmyOut {
    unsigned short m_stareTimer;             // +0x38
    unsigned short m_stareLimit;             // +0x3A
    int m_unbarked;                        // +0x3C

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutStared) == 0x40, FshOutStared_size);

struct FshOutCollision : EmyOut {
    void enter();
    int exec();
};

struct FshOutWin : EmyOut {
    float m_reachDist;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutWin) == 0x3C, FshOutWin_size);

struct FshOutTest : EmyOut {
    void enter();
    int exec();
};

struct FshOutDead : EmyOut {
    int m_reviveTimer;                        // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutDead) == 0x3C, FshOutDead_size);

extern int _vt$7FshMain;
extern int _vt$15FshOutDisappear;
extern int _vt$12FshOutAppear;
extern int _vt$9FshOutAtk;
extern int _vt$10FshOutDead;
extern int _vt$12FshOutStared;
extern int _vt$15FshOutCollision;
extern int _vt$9FshOutWin;
extern int _vt$11FshOutSerch;
extern int _vt$11FshOutRound;
extern int _vt$10FshOutWalk;
extern int _vt$10FshOutWait;
extern int _vt$10FshOutTest;
void *operator new(unsigned int size);

extern "C" int utlRandRange(int, int);
extern "C" float utlRandFloat(float, float);
extern "C" int bwnIsInDamage(void);
extern "C" int bwnIsBarking(void);
extern "C" void fshAtkHitBoth(FshOutAtk *self);
extern "C" int fshAtkReaches(FshOutAtk *, int, void *);

// This file's matched code needs an int-returning emyPlayMotion;
// unk/00166AD0.h declares it void.

// (emyPlayStandMotion comes from unk/00166AD0.h: the enter()s pass self.)
struct SndMan;
extern "C" int sndSeGetState(SndMan *, int);
extern "C" void achrSetValue(ACHRstat *, int, void *);

extern const int s_fshStartAtkMotions[];
extern const int s_fshEndAtkMotions[];
extern const int s_fshAlertMotions[];
extern const unsigned short s_fshStareLimits[];

static inline int FshAnimDone(EmyOut *self)
{
    int done = gamIsMotionDone(&g_gamMan, self->m_id);
    if (done != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}

FshMain::~FshMain()
{
    m_vtbl = &_vt$7FshMain;
}

extern "C" int fshCheckStare(FshMain *self);
extern "C" int fshCheckNear(FshMain *self);
extern "C" int fshCheckTouch(FshMain *self);
extern "C" int fshCheckPcState1(FshMain *self);
extern "C" int fshCheckPcAiming(FshMain *self);
extern "C" int fshCheckPcState2(FshMain *self);
extern "C" int fshCheckPcState7(FshMain *self);
extern "C" int fshCheckNearPc(FshMain *self);
extern "C" int fshCheckHpQuarter(FshMain *self);
extern "C" int fshCheckHpHalf(FshMain *self);
extern "C" int fshCheckNoLegs(FshMain *self);
extern "C" int fshCheckNoArms(FshMain *self);
extern "C" int fshCheckNoHead(FshMain *self);
extern "C" int fshCheckArmLost(FshMain *self);
extern "C" int fshCheckLegLost(FshMain *self);
extern "C" int fshCheckPcState4(FshMain *);

extern "C" void think__7FshMain(FshMain *self)
{
    unsigned char isNear;
    int near;

    if ((self->m_thinkEnable != 0) && (self->m_actionDone != 0) && (self->m_nextState == -1)) {
        if ((self->m_condFlags[18] != 0) && (fshCheckPcState4(self) != 0)) {
            self->m_nextState = 0x12;
        }
        if ((self->m_condFlags[17] != 0) && (fshCheckLegLost(self) != 0)) {
            self->m_nextState = 0x11;
        }
        if ((self->m_condFlags[16] != 0) && (fshCheckArmLost(self) != 0)) {
            self->m_nextState = 0x10;
        }
        if ((self->m_condFlags[15] != 0) && (fshCheckNoHead(self) != 0)) {
            self->m_nextState = 0xF;
        }
        if ((self->m_condFlags[14] != 0) && (fshCheckNoArms(self) != 0)) {
            self->m_nextState = 0xE;
        }
        if ((self->m_condFlags[13] != 0) && (fshCheckNoLegs(self) != 0)) {
            self->m_nextState = 0xD;
        }
        if ((self->m_condFlags[12] != 0) && (fshCheckHpHalf(self) != 0)) {
            self->m_nextState = 0xC;
        }
        if ((self->m_condFlags[11] != 0) && (fshCheckHpQuarter(self) != 0)) {
            self->m_nextState = 0xB;
        }
        near = fshCheckNear(self);
        if (self->m_isNear != 0) {
            isNear = (unsigned char)(self->m_isNear = near);
            if (isNear == 0) {
                if (self->m_condFlags[5] != 0) {
                    self->m_nextState = 5;
                }
            } else {
                if ((self->m_condFlags[10] != 0) && (fshCheckNearPc(self) != 0)) {
                    self->m_nextState = 0xA;
                }
                if ((self->m_condFlags[9] != 0) && (fshCheckPcState7(self) != 0)) {
                    self->m_nextState = 9;
                }
                if ((self->m_condFlags[8] != 0) && (fshCheckPcState2(self) != 0)) {
                    self->m_nextState = 8;
                }
                if ((self->m_condFlags[7] != 0) && (fshCheckPcAiming(self) != 0)) {
                    self->m_nextState = 7;
                }
                if (self->m_condFlags[6] != 0) {
                    if (fshCheckPcState1(self) != 0) {
                        self->m_nextState = 6;
                    }
                }
            }
        } else {
            isNear = (unsigned char)(self->m_isNear = near);
            if (isNear != 0) {
                if (self->m_condFlags[4] != 0) {
                    self->m_nextState = 4;
                }
            }
        }
        if ((self->m_condFlags[3] != 0) && (fshCheckTouch(self) != 0)) {
            self->m_nextState = 3;
        }
        if ((self->m_condFlags[2] != 0) && (self->m_flags30 & 1)) {
            self->m_nextState = 2;
        }
        if ((self->m_condFlags[1] != 0) && (fshCheckStare(self) != 0)) {
            self->m_nextState = 1;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0AF0);

void FshMain::updateState()
{
    FshMain *self = this;
    int next;
    int flags;
    int takenState;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 4;
        self->m_brain->m_state = 4;
        self->m_stateChanged = 1;
        self->m_flags30 = 0;
    } else if ((next = self->m_nextState) != -1) {
        self->m_flags30 = 0;
        takenState = brainTake(self->m_brain, next);
        switch (takenState) {
            case 0:
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                break;
            case 2:
                if (self->m_canDamage != 0) {
                    takenState = brainTake(self->m_brain, 0x14);
                }
                break;
        }
        self->m_unk258 = 0;
        self->m_isNear = 0;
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
    self->m_flags30 = 0;
}

void FshMain::execState()
{
    FshMain *self = this;
    EmyOut *curOut;
    EmyVtblEntry *vtbl;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exit;
        ((void (*)(void *))vtbl->m_pfn)((char *)curOut + vtbl->m_delta);
        vtbl = (EmyVtblEntry *)&((EmyMainVtbl *)self->m_vtbl)->m_vfunc2;
        ((void (*)(void *))vtbl->m_pfn)((char *)self + vtbl->m_delta);
    }
    curOut = self->m_curOut;
    vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exec;
    self->m_nextState = ((int (*)(void *))vtbl->m_pfn)((char *)curOut + vtbl->m_delta);
}

int FshMain::enterState()
{
    FshMain *self = this;
    int curState;
    EmyOut *obj;
    EmyVtblEntry *vtbl;
    register const _tagEnemyTransition *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int stateIdx PS2_REG("$2");
    int i;

    curState = self->m_curState;
    if (curState != 0) {
        if (curState >= 0) {
            if (curState < 0xD) {
                obj = self->m_outs[curState];
                self->m_curOut = obj;
                vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
                ((void (*)(void *))vtbl->m_pfn)((char *)obj + vtbl->m_delta);
            }
        }
    }
    i = 0;
    tbl = self->m_stateTable;
    count = tbl->m_count;
    stateIdx = self->m_curState;
    base = tbl->m_table + (stateIdx * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int fshIsInPcArea(FshMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int fshCheckStare(FshMain *self)
{
    return emyCheckStare(self);
}

static inline int FshHasBit0(ACHRstat *stat)
{
    int bit = stat->m_damageFlg[0] & 1;
    return bit != 0;
}

// Blocker: game has a plain `bnez` with `addiu $v1,$0,1` in the delay slot;
// ours picks `bnel` with the switch's `lui $a0` there, and keeps the full
// g_gamMan base in $s3 where the game keeps only %hi and re-adds %lo.
extern "C" int fshCheckNear(FshMain *self)
{
    float dist;
    int mode;
    int oid;
    int nearPc;
    int nearDog;

    if (fshIsInPcArea(self) == 0) {
        return 0;
    }
    register int one PS2_REG("$3") = 1;
    if (!FshHasBit0((ACHRstat *)self->m_objStat) && self->m_curState != one) {
        achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
        mode = 1;
        goto call_trg;
    }
    switch (g_magSystem.getPcState()) {
    case 2:
    case 3:
    case 7:
        dist = 200.0f;
        break;
    case 6:
        dist = 100.0f;
        break;
    case 0:
    case 12:
    default:
        dist = 60.0f;
        break;
    }
    mode = 0;
call_trg:
    oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    nearPc = emyIsNearAhead(dist, 3.1415926218032837f, mode, oid, (ACHRstat *)self->m_objStat);
    oid = g_gamMan.m_dog ? g_gamMan.m_dog->m_oid : 0;
    nearDog = emyIsNearAhead(dist, 3.1415926218032837f, mode, oid, (ACHRstat *)self->m_objStat);
    return (nearPc != 0) | (nearDog != 0);
}

extern "C" int fshCheckTouch(FshMain *self)
{
    struct {
        char pad0[16];
        float sp10;
    } stack;
    float radius;
    int target;
    ACHRstat *pcStat;

    emyGetPos(self, (float *)&stack);
    gamGetPcBodyPos(&stack.sp10);
    radius = gamGetRadius(&g_gamMan, self->m_id, 0);
    pcStat = g_gamMan.getPCPtr();
    target = (pcStat != 0) ? pcStat->getOID() : 0;
    return isNearXZ((const float *)&stack, &stack.sp10, radius + gamGetRadius(&g_gamMan, target, 0) + 10.0f);
}

extern "C" int fshCheckPcState1(FshMain *self)
{
    return emyIsPcState1(self);
}

extern "C" int fshCheckPcAiming(FshMain *self)
{
    return emyIsPcAimingAhead(self);
}

extern "C" int fshCheckPcState2(FshMain *self)
{
    return emyIsPcState2(self);
}

extern "C" int fshCheckPcState7(FshMain *self)
{
    return emyIsPcState7(self);
}

extern "C" int fshCheckNearPc(FshMain *self)
{
    return emyIsNearPc(self);
}

extern "C" int fshCheckHpQuarter(FshMain *self)
{
    return self->isHpBelowQuarter();
}

extern "C" int fshCheckHpHalf(FshMain *self)
{
    return self->isHpBelowHalf();
}

extern "C" int fshCheckNoLegs(FshMain *self)
{
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (dmgFlg & 8) {
        if (dmgFlg & 0x10) {
            return 1;
        }
    }
    return 0;
}

extern "C" int fshCheckNoArms(FshMain *self)
{
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (dmgFlg & 2) {
        if (dmgFlg & 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int fshCheckNoHead(FshMain *self)
{
    return ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;
}

extern "C" int fshCheckArmLost(FshMain *self)
{
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (!(dmgFlg & 2)) {
        if (!(dmgFlg & 4)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int fshCheckLegLost(FshMain *self)
{
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (!(dmgFlg & 8)) {
        if (!(dmgFlg & 0x10)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int fshCheckPcState4(FshMain *self)
{
    return emyIsPcState4(self);
}

extern "C" void fshMainInit(FshMain *self)
{
    EmyOut *out;
    tagColParam::Quad param;

    self->m_stateModes[0] = 1;
    self->m_stateModes[1] = 1;
    self->m_stateModes[2] = 3;
    self->m_stateModes[3] = 1;
    self->m_stateModes[4] = 1;
    self->m_stateModes[5] = 1;
    self->m_stateModes[6] = 1;
    self->m_stateModes[7] = 1;
    self->m_stateModes[8] = 40;
    self->m_stateModes[9] = 24;
    self->m_stateModes[10] = 1;
    self->m_stateModes[11] = 8;
    self->m_stateModes[12] = 9;
    self->m_stateFlags[0] = 1;
    self->m_stateFlags[2] = 1;
    self->m_stateFlags[8] = 1;
    self->m_stateFlags[5] = 1;
    self->m_isNear = 0;
    self->m_unk258 = 0;
    self->m_stateFlags[1] = 0;
    self->m_stateFlags[10] = 0;
    self->m_stateFlags[11] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[7] = 0;
    self->m_stateFlags[12] = 0;
    param.m_type = 2;
    param.m_count = 4;
    param.m_size = 10.0f;
    param.m_bottom = param.m_top = param.m_unk14 = 0.0f;
    achrSetValue((ACHRstat *)self->m_objStat, self->m_stateModes[9], &param);

    self->m_variant = utlRandRange(0, 2);

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15FshOutDisappear;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12FshOutAppear;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x5C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9FshOutAtk;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutDead;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12FshOutStared;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15FshOutCollision;
    self->m_outs[6] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9FshOutWin;
    self->m_outs[7] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11FshOutSerch;
    self->m_outs[8] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11FshOutRound;
    self->m_outs[9] = out;

    out = (EmyOut *)operator new(0x4C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutWalk;
    self->m_outs[10] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutWait;
    self->m_outs[11] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutTest;
    self->m_outs[12] = out;
}

void FshOutDisappear::enter()
{
    FshOutDisappear *self = this;
    gamSetHidden(&g_gamMan, self->m_id, 1);
    emyPlayMotion(self, 0x16, 0x100);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    self->m_step = 0;
}

void FshOutDisappear::exit()
{
    FshOutDisappear *self = this;
    gamSetHidden(&g_gamMan, self->m_id, 0);
    self->m_owner->m_canDamage = 1;
    gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
    emyOutReset(self);
}

void FshOutAppear::enter()
{
    FshOutAppear *self = this;
    ACHRstat *stat;

    self->m_owner->m_canDamage = 0;
    stat = (ACHRstat *)self->m_objStat;
    stat->m_flg |= 0x400;
    self->m_step = 0;
}

static inline int appearDone(FshOutAppear *self)
{
    int done = gamIsMotionDone(&g_gamMan, self->m_id);
    if (done != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}
extern "C" int FshOutAppear__vfunc_03(FshOutAppear *self)
{
    int state;
    int nextState;
    int res;

    state = self->m_step;
    nextState = -1;
    switch (state) {
        case 0:
            gamSetHidden(&g_gamMan, self->m_id, 0);
            emyPlayMotion(self, 0x17, 0);
            self->m_step = 1;
            break;
        case 1:
            if (appearDone(self)) {
                nextState = 0x13;
                self->m_owner->m_canDamage = 1;
                ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
            }
            break;
    }
    return nextState;
}

void FshOutAtk::enter()
{
    FshOutAtk *self = this;
    int lastMtn;
    int entry;

    self->m_phaseFrames = utlRandRange(0x32, 0x50);
    self->m_atkFrame = 0;
    lastMtn = ((ACHRstat *)self->m_objStat)->m_lastMtn;
    if (lastMtn == 0x20 || lastMtn == 0x23 || lastMtn == 0x1C || lastMtn == 0x20 || lastMtn == 0x1E || lastMtn == 0x2A || lastMtn == 0x2B) {
        self->m_isAlert = 1;
        self->m_variant = 1;
    } else {
        self->m_isAlert = 0;
        self->m_variant = 0;
    }
    entry = s_fshStartAtkMotions[self->m_variant];
    self->m_step = 0;
    emyPlayMotion(self, entry, 0x100);
    self->m_pcHitCount = 0;
    self->m_dogHitCount = 0;
}

int FshOutAtk::exec()
{
    FshOutAtk *self = this;
    switch (self->m_step) {
    case 0:
        self->m_atkFrame++;
        if ((unsigned int)self->m_atkFrame < (unsigned int)self->m_phaseFrames) {
            fshAtkHitBoth(self);
        } else {
            self->m_atkFrame = 0;
            if (utlRandRange(0, 0x63) < 0x1E) {
                emyPlayMotion(self, s_fshEndAtkMotions[self->m_variant], 0);
                self->m_voiceHandle = emyOutPlaySound(self, 0xB);
                self->m_step = 1;
            } else {
                if (sndSeGetState((SndMan *)&g_sndMan, self->m_voiceHandle) == -1) {
                    self->m_voiceHandle = emyOutPlaySound(self, 0xC);
                }
                self->m_variant = utlRandRange(0, 3);
                self->m_phaseFrames = utlRandRange(0x1E, 0x96);
                if (self->m_isAlert != 0) {
                    if (self->m_variant == 0) {
                        emyPlayMotion(self, 0x22, 0);
                        self->m_isAlert = 0;
                        goto turn0;
                    }
                } else if (self->m_variant != 0) {
                    emyPlayMotion(self, 0x23, 0);
                    self->m_isAlert = 1;
                    goto turn0;
                }
                emyPlayMotion(self, s_fshAlertMotions[self->m_variant], 0x100);
                self->m_step = 2;
                break;
            turn0:
                self->m_queuedStep = 2;
                self->m_step = 3;
                self->m_queuedMtn = s_fshAlertMotions[self->m_variant];
                self->m_queuedSe = 0xC;
                self->m_queuedBlend = 0x100;
            }
        }
        break;
    case 1:
        if (!FshAnimDone(self)) {
            fshAtkHitBoth(self);
        } else {
            self->m_atkFrame = 0;
            self->m_variant = utlRandRange(0, 3);
            self->m_phaseFrames = utlRandRange(0x1E, 0x3C);
            if (self->m_isAlert != 0) {
                if (self->m_variant == 0) {
                    emyPlayMotion(self, 0x22, 0);
                    self->m_isAlert = 0;
                    goto turn1;
                }
            } else if (self->m_variant != 0) {
                emyPlayMotion(self, 0x23, 0);
                self->m_isAlert = 1;
                goto turn1;
            }
            emyPlayMotion(self, s_fshAlertMotions[self->m_variant], 0x100);
            self->m_step = 2;
            break;
        turn1:
            self->m_step = 3;
            if (sndSeGetState((SndMan *)&g_sndMan, self->m_voiceHandle) == -1) {
                self->m_voiceHandle = emyOutPlaySound(self, 0xC);
            }
            self->m_queuedMtn = s_fshAlertMotions[self->m_variant];
            self->m_queuedStep = 2;
            self->m_queuedSe = 0xC;
            self->m_queuedBlend = 0x100;
        }
        break;
    case 2:
        self->m_atkFrame++;
        if ((unsigned int)self->m_atkFrame >= (unsigned int)self->m_phaseFrames) {
            int nextAnim;
            int nextStep;

            self->m_variant = utlRandRange(0, 3);
            if (utlRandRange(0, 0x63) < 0x1E) {
                self->m_queuedBlend = 0;
                nextAnim = s_fshEndAtkMotions[self->m_variant];
                nextStep = 1;
            } else {
                self->m_queuedBlend = 0x100;
                nextStep = 0;
                self->m_atkFrame = 0;
                nextAnim = s_fshStartAtkMotions[self->m_variant];
            }
            self->m_phaseFrames = utlRandRange(0x32, 0x50);
            if (self->m_isAlert != 0) {
                if (self->m_variant == 0) {
                    emyPlayMotion(self, 0x22, 0);
                    self->m_isAlert = 0;
                    goto turn2;
                }
            } else if (self->m_variant != 0) {
                emyPlayMotion(self, 0x23, 0);
                self->m_isAlert = 1;
                goto turn2;
            }
            if (nextStep == 1) {
                emyPlayMotion(self, nextAnim, 0);
            } else {
                emyPlayMotion(self, nextAnim, 0x100);
            }
            self->m_step = nextStep;
            self->m_voiceHandle = emyOutPlaySound(self, 0xB);
            break;
        turn2:
            self->m_step = 3;
            if (sndSeGetState((SndMan *)&g_sndMan, self->m_voiceHandle) == -1) {
                self->m_voiceHandle = emyOutPlaySound(self, 0xC);
            }
            self->m_queuedStep = nextStep;
            self->m_queuedMtn = nextAnim;
            self->m_queuedSe = 0xB;
        }
        break;
    case 3:
        if (FshAnimDone(self)) {
            emyPlayMotion(self, self->m_queuedMtn, self->m_queuedBlend);
            if (sndSeGetState((SndMan *)&g_sndMan, self->m_voiceHandle) == -1) {
                self->m_voiceHandle = emyOutPlaySound(self, self->m_queuedSe);
            }
            self->m_step = self->m_queuedStep;
        }
        break;
    }
    return -1;
}

void FshOutAtk::exit()
{
    emyOutReset(this);
}

extern "C" void fshAtkHitBoth(FshOutAtk *self)
{
    void *target;
    void *target2;

    if ((g_magSystem.getPcState() != 9) && (self->m_pcHitCount < 2)) {
        target = 0;
        if (g_gamMan.m_pc != 0) {
            target = (void *)g_gamMan.m_pc->m_oid;
        }
        target2 = target;
        if (fshAtkReaches(self, 0, target2) != 0) {
            self->m_pcHitCount = self->m_pcHitCount + 1;
            self->m_voiceHandle = emyOutPlaySound(self, 0);
            damageHit(0xBU, self->m_id, 0, 0, 0x17, (unsigned int)target2, 0);
        }
    }
    if ((bwnIsInDamage() == 0) && (self->m_dogHitCount < 2)) {
        target2 = 0;
        if (g_gamMan.m_dog != 0) {
            target2 = (void *)g_gamMan.m_dog->m_oid;
        }
        if (fshAtkReaches(self, 1, target2) != 0) {
            self->m_dogHitCount = self->m_dogHitCount + 1;
            self->m_voiceHandle = emyOutPlaySound(self, 0);
            damageHit(0xBU, self->m_id, 0, 0, 0x17, (unsigned int)target2, 0);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0B78);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0B88);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0BA0);

#include "sdk/math.h"
#include "unk/00106658.h"
extern "C" void func_001442CC(void *);

extern "C" int fshAtkReaches(FshOutAtk *self, int theUseMat, void *theTarget)
{
    float rot[4];
    float pos[4];
    float selfPos[4];
    float target[4];
    float mat[4][4];
    int i;
    float dist;
    float *targetPos = target;
    const char *nodeName = "Bip01 Spine1";
    GamMan *game = &g_gamMan;
    int chrNo = gamGetChrID(game, (unsigned int)theTarget);
    MagScene *scene = &g_magSystem.m_scene;
    DogActor *actor = &scene->m_actor[chrNo];
    int node = actor->getNodeIndexByName(nodeName);
    int hit1 = 0;
    actor->vfunc17(mat, node);
    targetPos[0] = mat[3][0];
    targetPos[1] = mat[3][1];
    targetPos[2] = mat[3][2];
    rot[1] = scene->m_actor[gamGetChrID(game, self->m_id)].getCurRotY();
    emyOutGetPos(self, selfPos);
    for (i = 0; i < 4; i++) {
        float step = i * 20.0f;
        dist = step + -30.0f;
        pos[0] = selfPos[0] + sinf(rot[1]) * dist;
        pos[1] = selfPos[1] + 0.0f;
        pos[2] = selfPos[2] + cosf(rot[1]) * dist;
        float range = gamGetRadius(&g_gamMan, (unsigned int)theTarget, 0) + 10.0f;
        hit1 |= isNearXZ(pos, targetPos, range);
    }
    int hit2 = 0;
    if (theUseMat == 1) {
        func_001442CC(mat);
        for (i = 0; i < 4; i++) {
            float step = i * 20.0f;
            dist = step + -30.0f;
            pos[0] = selfPos[0] + sinf(rot[1]) * dist;
            pos[1] = selfPos[1] + 0.0f;
            pos[2] = selfPos[2] + cosf(rot[1]) * dist;
            hit2 |= isNearXZ(pos, mat[0], mat[0][3] + 10.0f);
        }
    }
    return (hit1 | hit2) != 0;
}

void FshOutWait::enter()
{
    FshOutWait *self = this;
    emyPlayStandMotion(self);
    self->m_step = 0;
}

int FshOutWait::exec()
{
    return -1;
}

void FshOutWalk::enter()
{
    FshOutWalk *self = this;
    emyPlayStandMotion(self);
    emyPickTarget(self, 0x64);
    self->m_step = 0;
}

extern "C" void fshWalkSetStep(FshOutWalk *, int);

extern "C" int FshOutWalk__vfunc_03(FshOutWalk *self)
{
    int count = self->m_stepTimer + 1;
    self->m_stepTimer = count;

    switch (self->m_step) {
    case 0: {
        float pos[4];
        float selfPos[4];
        float target[4];

        achrGetValue((ACHRstat *)self->m_objStat, 0x59, pos);
        target[0] = pos[0] + (float)utlRandRange(-500, 500);
        {
            int randZ = utlRandRange(-500, 500);
            target[1] = pos[1];
            target[2] = pos[2] + (float)randZ;
        }
        target[1] = gamGetGroundYAt(&g_gamMan, pos);
        int canMove;
        if (emyHasPath(pos, target) != 0) {
            emyOutGetPos(self, selfPos);
            canMove = (ABS_F(selfPos[0] - target[0]) > 100.0f &&
             ABS_F(selfPos[2] - target[2]) > 100.0f) ? 1 : 0;
        } else {
            canMove = 0;
        }
        if (canMove) {
            emyOutMoveToPos(self, target, 0.0f);
            fshWalkSetStep(self, 1);
        } else {
            emyPlayStandMotion(self);
            fshWalkSetStep(self, 2);
        }
        break;
    }
    case 1:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            fshWalkSetStep(self, 0);
            emyPlayStandMotion(self);
        }
        break;
    case 2:
        if (count >= 0x14) {
            if (utlRandRange(0, 99) < 50) {
                fshWalkSetStep(self, 0);
            } else {
                self->m_stepTimer = 10;
            }
        }
        break;
    case 3:
        if (FshAnimDone(self) != 0) {
            fshWalkSetStep(self, 0);
            emyPlayStandMotion(self);
        }
        break;
    }
    return -1;
}

void FshOutWalk::exit()
{
    emyOutReset(this);
}

extern "C" void fshWalkSetStep(FshOutWalk *self, int state)
{
    if (self->m_step != state) {
        self->m_step = state;
        self->m_stepTimer = 0;
    }
}

void FshOutSerch::enter()
{
    FshOutSerch *self = this;
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    emySetSound(self->m_owner, 1, 2, 0x5A);
}

int FshOutSerch::exec()
{
    FshOutSerch *self = this;
    int nextState;
    int reach = emyOutCheckReach(self, self->m_targetOid, 0, 10.0f, 3.1415926218032837f);
    switch (reach) {
        case 0:
            nextState = -1;
            break;
        case 1:
            nextState = 0x13;
            break;
        case 2:
        default:
            nextState = 0x14;
            break;
    }
    return nextState;
}

void FshOutSerch::exit()
{
    emyOutReset(this);
}

void FshOutRound::enter()
{
    FshOutRound *self = this;
    emySetSound(self->m_owner, 1, 2, 0x5A);
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
}

int FshOutRound::exec()
{
    FshOutRound *thisPtr = this;
    register int reach PS2_REG("$2");
    register FshOutRound *self PS2_REG("$17");
    register int nextState PS2_REG("$16");
    register int one PS2_REG("$3");

    self = thisPtr;
    nextState = -1;
    reach = emyOutCheckReach(self, self->m_targetOid, 0, 30.0f, 3.141592562198639f);
    if (reach != 0) {
        one = 1;
        if (reach == one) {
            self->m_owner->m_moveTask->stop();
            nextState = 0x13;
        } else {
            self->m_owner->m_moveTask->stop();
            nextState = 0x14;
        }
    }
    return nextState;
}

void FshOutRound::exit()
{
    emyOutReset(this);
}

void FshOutStared::enter()
{
    FshOutStared *self = this;
    emyOutTurnTo(self, 1, 0.39269906282424927f);
    self->m_step = 0;
    self->m_stareTimer = 0;
    self->m_unbarked = 0;
    self->m_stareLimit = s_fshStareLimits[utlRandRange(0, 2)];
}

int FshOutStared::exec()
{
    FshOutStared *self = this;
    int nextState = -1;
    int state = self->m_step;
    int sel;
    ACHRstat *stat;
    register unsigned short timer PS2_REG("$16");

    switch (state) {
    case 0:
        if (self->m_turnResult == 0) {
            goto done;
        }
        self->m_owner->m_turnTask->m_active = 0;
        stat = (ACHRstat *)self->m_objStat;
        sel = 0x63;
        if (stat->hasDamageFlag(8) && stat->hasDamageFlag(0x10)) {
            sel = 0x1A;
            goto play;
        }
        sel = (utlRandRange(0, sel) < 0x1E) ? 0x19 : 0x2E;
    play:
        emyPlayMotion(self, sel, 0x100);
        self->m_step = 1;
        break;
    case 1:
        emyTickVoice(self, 8, 0x18, 9);
        if (bwnIsBarking() == 0) {
            if (self->m_unbarked == 0) {
                self->m_unbarked = state;
                self->m_stareTimer = 0;
            }
            timer = self->m_stareTimer + 1;
            self->m_stareTimer = timer;
            if (timer > self->m_stareLimit) {
                self->stopVoice();
                nextState = 0x13;
            }
        } else {
            timer = self->m_stareTimer + 1;
            self->m_stareTimer = timer;
            if (timer >= 0x65) {
                self->stopVoice();
                nextState = 0x13;
            }
        }
        break;
    }
done:
    return nextState;
}
#line 1066

void FshOutStared::exit()
{
    emyOutReset(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0BE8);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", s_fshStartAtkMotions);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", s_fshEndAtkMotions);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", s_fshAlertMotions);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C28);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C38);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C48);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C58);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C68);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", s_fshStareLimits);

void FshOutCollision::enter()
{
    FshOutCollision *self = this;
    float rot[4];
    float selfPos[4];
    float targetPos[4];
    float yaw;
    int mtn;

    gamGetPcBodyPos(targetPos);
    emyOutGetPos(self, selfPos);
    yaw = atan2f(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]);
    objGetRot((ObjStat *)self->m_objStat, rot);
    mtn = (ABS_F(fshWrapAngle(yaw - rot[1])) < 3.14159265358979323846 / 2.0) ? 0x1D : 0x20;
    emyOutPlaySound(self, 8);
    emyPlayMotion(self, mtn, 0);
}

int FshOutCollision::exec()
{
    FshOutCollision *self = this;
    register int done PS2_REG("$4") = gamIsMotionDone(&g_gamMan, self->m_id);
    register int nextState PS2_REG("$2") = (done != 0) ? 0x13 : -1;
    if (done != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return nextState;
}

void FshOutWin::enter()
{
    FshOutWin *self = this;
    if ((unsigned int)self->m_targetKind >= 2U) {
        emyPickTarget(self, 0x64);
    }
    self->m_reachDist = utlRandFloat(100.0f, 200.0f);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int FshOutWin::exec()
{
    FshOutWin *self = this;
    int sndHandle;

    if ((self->m_step == 0) && (emyOutCheckReach(self, self->m_targetOid, 1, self->m_reachDist, 0.7853981405496597f) != 0)) {
        emyPlayMotion(self, 1, 0x100);
        sndHandle = emyOutPlaySound(self, 0xD);
        self->m_voiceHandle = sndHandle;
        sndSeSetLoop(&g_sndMan, sndHandle, 1);
        self->m_step = 1;
    }
    return -1;
}

void FshOutWin::exit()
{
    emyOutReset(this);
}

void FshOutTest::enter()
{
    FshOutTest *self = this;
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0CC8);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0CE0);

int FshOutTest::exec()
{
    FshOutTest *self = this;
    int animDone;
    int tries;

    switch (self->m_step) {
    case 1:
        animDone = gamIsMotionDone(&g_gamMan, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                emyPlayMotion(self, 0x2C, 0);
                self->m_step = 2;
            }
        }
        break;
    case 2:
        animDone = gamIsMotionDone(&g_gamMan, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                emyPlayMotion(self, 0x2D, 0);
                self->m_step = 3;
            }
        }
        break;
    case 3:
        animDone = gamIsMotionDone(&g_gamMan, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                emyPlayMotion(self, 0x28, 0);
                self->m_step = 4;
            }
        }
        break;
    case 4:
        animDone = gamIsMotionDone(&g_gamMan, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                goto test_done;
            }
        }
        break;
    case 0:
    test_done:
        emyPlayMotion(self, 0x2A, 0);
        self->m_step = 1;
        break;
    }
    return -1;
}

int FshOutDead::exec()
{
    FshOutDead *self = this;
    int nextState = -1;
    int buf[4];

    switch (self->m_step) {
        case 0:
            if (--self->m_reviveTimer == 0) {
                nextState = 0x13;
                ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
                buf[0] = self->m_owner->m_maxHp;
                achrSetValue((ACHRstat *)self->m_objStat, 0x1B, buf);
                self->m_owner->m_canDamage = 1;
                ((ACHRstat *)self->m_objStat)->m_flg &= ~0x2000;
                gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
                gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            }
            break;
        case 1:
            emyOutNoteFall(self);
            {
                // m_killCounts[m_unk04], counted the way the game indexes it.
                unsigned int idx = self->m_owner->m_kind + GAMVAR_KILLCOUNT;
                (*(g_gamSysWork->m_var + idx))++;
            }
            self->m_step = 2;
            break;
        case 2:
            break;
    }
    return nextState;
}

void FshOutDead::exit()
{
    FshOutDead *self = this;
    ACHRstat *stat = (ACHRstat *)self->m_objStat;
    stat->m_flg &= ~0x400;
    emyOutReset(self);
}

struct FshDeadEffParam { int m_kind; int m_unk04; int m_delay; int m_parent; float m_pos[3]; int m_posW; float m_rot[3]; int m_num; int m_pad[20]; };
extern "C" int utlRandLow(int, int, int);
void FshOutDead::enter()
{
    FshOutDead *self = this;
    unsigned short reviveCount;
    float pos[4];
    FshDeadEffParam param;

    objGetPos((ObjStat *)self->m_objStat, pos);
    {
        float groundY = gamGetGroundYAt(&g_gamMan, pos);
        param.m_pos[0] = pos[0];
        param.m_pos[1] = groundY;
        param.m_pos[2] = pos[2];
        param.m_rot[0] = -1.0f;
        param.m_rot[2] = 100.0f;
        param.m_num = 0x5A;
        param.m_posW = 0;
        param.m_rot[1] = 0.0f;
        param.m_kind = 3;
        param.m_delay = 0;
    }
    effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    self->m_reviveTimer = 0;
    emyStopSounds(self->m_owner);
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    emyPlayMotion(self, (self->m_owner->m_hitSide != 0) ? 0xB : 0xA, 0x100);
    achrGetValue((ACHRstat *)self->m_objStat, 0x5E, &reviveCount);
    if (reviveCount != 0 && self->m_owner->m_groupNo == 0) {
        self->m_step = 0;
        reviveCount -= utlRandLow(1, reviveCount, 4);
        achrSetValue((ACHRstat *)self->m_objStat, 0x5E, &reviveCount);
        self->m_reviveTimer = utlRandLow(0xFA, 0x1D4C, 4);
    } else {
        self->m_step = 1;
    }
    self->m_step = 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0D08);
INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0D18);
