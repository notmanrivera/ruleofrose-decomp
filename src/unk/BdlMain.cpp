#include "include_asm.h"
#include "emy/emy.h"
#include "unk/BdlMain.h"
#include "unk/TskEnemyMoveClass.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "unk/00166AD0.h"
extern int _vt$10BdlOutWalk;
extern int _vt$12BdlOutSearch;
extern int _vt$9BdlOutAtk;
extern int _vt$9BdlOutWin;
extern int _vt$12BdlOutStared;
extern int _vt$10BdlOutDead;
struct BdlOutWalk;
extern "C" int utlRandRange(int, int);
extern "C" void bdlWalkPickPlace(BdlOutWalk *, float *);
extern "C" void bdlWalkPickStand(BdlOutWalk *, int);

struct BdlOutWalk : EmyOut {
    int m_stepTimer;                        // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdlOutWalk) == 0x3C, BdlOutWalk_size);

struct BdlOutStared : EmyOut {
    unsigned short m_stareTimer;             // +0x38
    unsigned short m_pad3A;             // +0x3A

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdlOutStared) == 0x3C, BdlOutStared_size);

struct BdlOutSearch : EmyOut {
    void enter();
    int exec();
    void exit();
};

extern int _vt$7BdlMain;

extern "C" int utlRandRange(int, int);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" int getPcState__9MagSystem(void *);
extern "C" int bwnIsBarking(void);
extern "C" int bdlIsInPcArea(BdlMain *);
extern "C" int bdlCheckStare(BdlMain *);
extern "C" int bdlCheckPcState4(BdlMain *);
extern "C" int bdlCheckNear(BdlMain *);
extern "C" void bdlWalkPlayMotion(BdlOutWalk *, int);
extern "C" void bdlWalkSetStep(BdlOutWalk *, int);
extern "C" int bdlIsDogAhead(BdlOutStared *, float *, float);
extern "C" void *objPlayMotionRate(int, int, int, int, float, float, int);   // unk/DisplayMessage.cpp
extern "C" float atan2f(float, float);


extern "C" void bdlMainInit(BdlMain *self)
{
    register int mode20 PS2_REG("$3") = 0x20;
    register int one PS2_REG("$2") = 1;
    register int three PS2_REG("$5") = 3;
    EmyOut *out;

    self->m_stateModes[7] = mode20;
    self->m_stateModes[2] = three;
    self->m_stateModes[3] = three;
    self->m_stateModes[4] = three;
    self->m_stateModes[5] = three;
    self->m_isNear = 0;
    self->m_inPcArea = 0;
    self->m_stateModes[0] = one;
    self->m_stateModes[1] = one;
    self->m_stateModes[8] = one;
    self->m_stateModes[9] = one;
    self->m_stateFlags[5] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[6] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[1] = 0;

    out = (EmyOut *)__builtin_new(0x4C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10BdlOutWalk;
    self->m_outs[1] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12BdlOutSearch;
    self->m_outs[2] = out;

    out = (EmyOut *)__builtin_new(0x50);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9BdlOutAtk;
    self->m_outs[3] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9BdlOutWin;
    self->m_outs[4] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12BdlOutStared;
    self->m_outs[5] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10BdlOutDead;
    self->m_outs[6] = out;
}

BdlMain::~BdlMain()
{
    m_vtbl = &_vt$7BdlMain;
}

extern "C" void think__7BdlMain(BdlMain *self)
{
    if (self->m_thinkEnable && self->m_actionDone && self->m_nextState == -1) {
        if (self->m_condFlags[0]) {
            if (!bdlIsInPcArea(self)) {
                if (self->m_inPcArea) {
                    self->m_nextState = 0;
                    self->m_inPcArea = 0;
                }
                return;
            }
            self->m_inPcArea = 1;
        }
        if (self->m_condFlags[1] && bdlCheckStare(self)) {
            self->m_nextState = 1;
        } else if (self->m_condFlags[2] && (self->m_flags30 & 1)) {
            self->m_nextState = 2;
        } else {
            int nearResult = bdlCheckNear(self);
            if (self->m_isNear) {
                if (!nearResult) {
                    self->m_isNear = 0;
                    if (self->m_condFlags[4]) {
                        self->m_nextState = 4;
                        return;
                    }
                }
            } else if (nearResult) {
                self->m_isNear = 1;
                if (self->m_condFlags[3]) {
                    self->m_nextState = 3;
                    return;
                }
                goto fallback;
            }
fallback:
            if (self->m_condFlags[5] && bdlCheckPcState4(self)) {
                self->m_nextState = 5;
            } else {
                return;
            }
        }
    }
}

void BdlMain::updateState()
{
    BdlMain *self = this;
    self->m_stateChanged = 0;
    int flags = self->m_flags30;
    if (flags & 2) {
        int next = 6;
        EmyBrain *brain = self->m_brain;
        self->m_curState = next;
        brain->m_state = next;
        self->m_stateChanged = 1;
    } else if (self->m_nextState != -1) {
        int next = brainTake(self->m_brain, self->m_nextState);
        self->m_inPcArea = 0;
        self->m_isNear = 0;
        if (next != 0) {
            self->m_curState = next;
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

void BdlMain::execState()
{
    BdlMain *self = this;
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

static inline bool BdlStateBelowLimit(int state) { return state < 7; }

int BdlMain::enterState()
{
    BdlMain *self = this;
    int cur;
    EmyOut *obj;
    EmyVtblEntry *vtbl;
    const _tagEnemyTransition *tbl;
    unsigned char count;
    register signed char *base PS2_REG("$7");

    cur = self->m_curState;
    if (BdlStateBelowLimit(cur) && (cur > 0)) {
        obj = self->m_outs[cur];
        self->m_curOut = obj;
        vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
        ((void (*)(void *))vtbl->m_pfn)((char *)obj + vtbl->m_delta);
    }
    tbl = self->m_stateTable;
    count = tbl->m_count;
    base = tbl->m_table;
    base += self->m_curState * count;
    for (int i = 0; i < count; ++i) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int bdlIsInPcArea(BdlMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int bdlCheckStare(BdlMain *self)
{
    return emyCheckStare(self);
}

extern "C" int bdlCheckPcState4(BdlMain *)
{
    return getPcState__9MagSystem(&g_magSystem) == 4;
}

extern "C" int bdlCheckNear(BdlMain *self)
{
    float dist = 0.0f;
    void *obj;

    achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
    obj = (g_gamMan.m_pc != 0) ? (void *)g_gamMan.m_pc->m_oid : 0;
    return emyIsNearAhead(dist, 3.1415926218032837f, 1, (unsigned int)obj, (ACHRstat *)self->m_objStat);
}

void BdlOutWalk::enter()
{
    BdlOutWalk *self = this;
    bdlWalkPlayMotion(self, 1);
    self->m_step = 0;
}

static inline int checkHit(BdlOutWalk *self)
{
    int done = gamIsMotionDone(&g_gamMan, self->m_id);
    if (done) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}

int BdlOutWalk::exec()
{
    BdlOutWalk *self = this;
    float vec[4];
    int step = self->m_step;
    self->m_stepTimer++;

    switch (step) {
    case 0: {
        int roll = utlRandRange(1, 0x64);
        if (roll < 0x51) {
            bdlWalkPickPlace(self, vec);
            if (emyVecLength3(vec) >= 100.0f) {
                emyOutMoveToPos(self, vec, 0.0f);
                bdlWalkSetStep(self, 1);
                break;
            }
        }
        bdlWalkPickStand(self, roll);
        break;
    }
    case 1:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            bdlWalkSetStep(self, 0);
        }
        break;
    case 2:
        if (self->m_stepTimer >= 0x1E) {
            bdlWalkSetStep(self, 0);
        }
        break;
    case 3:
        if (checkHit(self) != 0) {
            bdlWalkSetStep(self, 0);
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdlMain", D_002EF618);

extern "C" float utlRandFloat(float, float);
static inline void BdlCopyVec4(float *dst, const float *src) { int count = 3; do { *dst++ = *src++; } while (count-- != 0); }
extern "C" void bdlWalkPickPlace(BdlOutWalk *self, float *out)
{
    float scales[5] = { 1.0f, 0.7f, 0.39999998f, 0.0999999940395355224609375f, 0.0f };
    float pos[4];
    float selfPos[4];
    register float *pSelfPos PS2_REG("$19") = selfPos;
    float cand[4];
    float randX[4];
    float randZ[4];
    register float *pScales PS2_REG("$18");
    register float minR PS2_REG("$f20");
    register float maxR PS2_REG("$f21");

    emyOutGetPos(self, pSelfPos);
    minR = -500.0f;
    maxR = 500.0f;
    achrGetValue((ACHRstat *)self->m_objStat, 0x59, pos);
    randX[0] = utlRandFloat(minR, maxR);
    randZ[0] = utlRandFloat(minR, maxR);
    if (scales[0] > 0.0f) {
        pScales = scales;
        do {
            float *dst = cand;
            int count = 3;
            randX[1] = randX[0] * *pScales;
            const float *src = pos;
            randZ[1] = randZ[0] * *pScales;
            do {
                *dst++ = *src++;
            } while (count-- != 0);
            cand[0] += randX[1];
            cand[2] += randZ[1];
            if (emyHasPath(pSelfPos, cand) != 0) {
                BdlCopyVec4(out, cand);
                return;
            }
            cand[0] = pos[0] - randX[1];
            if (emyHasPath(pSelfPos, cand) != 0) {
                BdlCopyVec4(out, cand);
                return;
            }
            cand[2] = pos[2] - randZ[1];
            if (emyHasPath(pSelfPos, cand) != 0) {
                BdlCopyVec4(out, cand);
                return;
            }
            cand[0] = pos[0] + randX[1];
            if (emyHasPath(pSelfPos, cand) != 0) {
                BdlCopyVec4(out, cand);
                return;
            }
            pScales++;
        } while (*pScales > 0.0f);
    }
    float *dst = out;
    int count = 3;
    const float *src = pos;
    do {
        *dst++ = *src++;
    } while (count-- != 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdlMain", D_002EF640);

extern "C" void bdlWalkPickStand(BdlOutWalk *self, int roll)
{
    if (roll < 0x56) {
        int subRoll = utlRandRange(1, 0x64);
        bdlWalkPlayMotion(self, (subRoll < 0x1F) ? 1 : ((subRoll < 0x3D) ? 0x1C : 0x1D));
        return bdlWalkSetStep(self, 2);
    }
    emyPlayMotion(self, 0x14, 0);
    bdlWalkSetStep(self, 3);
}

extern "C" void bdlWalkPlayMotion(BdlOutWalk *self, int anim)
{
    float motSpeed;

    motSpeed = self->m_owner->m_motSpeed;
    if (motSpeed != 0.0f) {
        motSpeed = motSpeed * 0.016666666f;
    } else {
        motSpeed = 0.016666666f;
    }
    objPlayMotionRate(self->m_id, anim, -1, 0x100, motSpeed, 32769.0f, 1);
}

void BdlOutWalk::exit()
{
    emyOutReset(this);
}

extern "C" void bdlWalkSetStep(BdlOutWalk *self, int state)
{
    if (self->m_step != state) {
        self->m_step = state;
        self->m_stepTimer = 0;
    }
}

void BdlOutStared::enter()
{
    BdlOutStared *self = this;
    EmyVtblEntry *vtbl;

    self->m_step = 0;
    vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)self->m_vtbl)->m_exec;
    ((int (*)(void *))vtbl->m_pfn)((char *)self + vtbl->m_delta);
}

int BdlOutStared::exec()
{
    BdlOutStared *self = this;
    float ang;

    switch (self->m_step) {
        case 0:
            if (bdlIsDogAhead(self, &ang, 0.52359876f) == 0) {
                objTurnByMotion(self->m_id, (ang >= 0.0f) ? 9 : 8, 0, 1, ang, 1.5f, 32769.0f);
                self->m_step = 1;
            } else {
                emyPlayMotion(self, 0x17, 0x100);
                self->m_step = 2;
            }
            break;
        case 1:
            if (bwnIsBarking() == 0) {
                return 6;
            }
            if (self->m_moveResult != 0) {
                emyPlayMotion(self, 0x17, 0x100);
                self->m_step = 2;
            }
            break;
        case 2:
            if (bwnIsBarking() != 0) {
                return -1;
            }
            self->m_stareTimer = 0;
            self->m_step = 3;
            break;
        case 3:
            emyTickVoice(self, 8, 0x18, 9);
            if (bwnIsBarking() != 0) {
                self->m_step = 0;
                break;
            }
            if (++self->m_stareTimer >= 0x3C) {
                self->stopVoice();
                return 6;
            }
            break;
    }
    return -1;
}

void BdlOutStared::exit()
{
    emyOutReset(this);
}

extern "C" int bdlIsDogAhead(BdlOutStared *self, float *outAngle, float limit)
{
    float posA[4];
    float posB[4];
    float yaw;
    float ang;
    float half;

    emyOutGetPos(self, posA);
    gamGetDogBodyPos(posB);
    yaw = getCurRotY__8DogActor(&MagSystem::m_current_system->m_scene.m_actor[((ACHRstat *)self->m_objStat)->m_chrID]);
    ang = atan2f(posB[0] - posA[0], posB[2] - posA[2]) - yaw;
    if (ang < -3.14159265358979323846) {
        ang += 6.28318530717958647692;
    }
    if (ang > 3.14159265358979323846) {
        ang -= 6.28318530717958647692;
    }
    if (outAngle != 0) {
        *outAngle = ang;
    }
    half = limit * 0.5f;
    {
        int isAhead = 0;
        if (-half <= ang && ang <= half) {
            isAhead = 1;
        }
        return isAhead;
    }
}

void BdlOutSearch::enter()
{
    BdlOutSearch *self = this;
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
}

int BdlOutSearch::exec()
{
    BdlOutSearch *self = this;
    int next;
    int reach = emyOutCheckReach(self, self->m_targetOid, 0, 300.0f, 3.141592562198639f);
    switch (reach) {
        case 0:
            next = -1;
            break;
        case 1:
            next = 6;
            self->m_owner->m_moveTask->stop();
            break;
        case 2:
            next = 4;
            self->m_owner->m_moveTask->stop();
            break;
        default:
            next = 7;
            self->m_owner->m_moveTask->stop();
            break;
    }
    return next;
}

void BdlOutSearch::exit()
{
    emyOutReset(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdlMain", D_002EF670);

INCLUDE_RODATA("asm/nonmatchings/unk/BdlMain", D_002EF680);
