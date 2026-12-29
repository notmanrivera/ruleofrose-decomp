#include "include_asm.h"
#include "emy/emy.h"
#include "unk/BdsMain.h"
#include "unk/TskEnemyMoveClass.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "snd/sndman.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
struct BdsDeadVec4 {
    long long xy;
    int z;
    int w;
};
struct BdsDeadEffParam {
    int m_kind;
    int m_unk04;
    int m_delay;
    int m_parent;
    BdsDeadVec4 m_pos;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
struct BdsOutDead : EmyOut {
    void enter();
    int exec();
    void exit();
};
extern int _vt$10BdsOutWalk;
extern int _vt$12BdsOutSearch;
extern int _vt$9BdsOutAtk;
extern int _vt$9BdsOutWin;
extern int _vt$12BdsOutStared;
extern int _vt$10BdsOutDead;

struct BdsOutWalk : EmyOut {
    int m_stepTimer;                        // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutWalk) == 0x3C, BdsOutWalk_size);

struct BdsOutStared : EmyOut {
    unsigned short m_stareTimer;             // +0x38
    unsigned short m_pad3A;             // +0x3A

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutStared) == 0x3C, BdsOutStared_size);

struct BdsOutSearch : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct BdsOutAtk : EmyOut {
    int m_atkFrame;                        // +0x38
    int m_hitPc;                        // +0x3C
    int m_hitDog;                        // +0x40

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutAtk) == 0x44, BdsOutAtk_size);

struct BdsOutWin : EmyOut {
    float m_reachDist;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutWin) == 0x3C, BdsOutWin_size);

extern int _vt$7BdsMain;

extern "C" int utlRandRange(int, int);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" int getPcState__9MagSystem(void *);
extern "C" int bwnIsBarking(void);
extern "C" int bdsIsInPcArea(BdsMain *);
extern "C" int func_0014A230(BdsMain *);
extern "C" int bdsCheckPcState4(BdsMain *);
extern "C" int bdsCheckNear(BdsMain *);
extern "C" void bdsWalkPickPlace(BdsOutWalk *, float *);
extern "C" void bdsWalkPickStand(BdsOutWalk *, int);
extern "C" void bdsWalkPlayMotion(BdsOutWalk *, int);
extern "C" void bdsWalkSetStep(BdsOutWalk *, int);
extern "C" int bdsIsDogAhead(BdsOutStared *, float *, float);
extern "C" void *objPlayMotionRate(int, int, int, int, float, float, int);   // unk/DisplayMessage.cpp
extern "C" float atan2f(float, float);

static inline unsigned int BdsInRange(int num, int minVal, int maxVal)
{
    if (num < minVal) return 0;
    if (num > maxVal) return 0;
    return 1;
}

static inline int BdsAnimDone(EmyOut *self)
{
    int done = gamIsMotionDone(&g_gamMan, (unsigned int)self->m_id);
    if (done != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}


extern "C" void bdsMainInit(BdsMain *self)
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
    out->m_vtbl = &_vt$10BdsOutWalk;
    self->m_outs[1] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12BdsOutSearch;
    self->m_outs[2] = out;

    out = (EmyOut *)__builtin_new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9BdsOutAtk;
    self->m_outs[3] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9BdsOutWin;
    self->m_outs[4] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12BdsOutStared;
    self->m_outs[5] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10BdsOutDead;
    self->m_outs[6] = out;
}

BdsMain::~BdsMain()
{
    m_vtbl = &_vt$7BdsMain;
}

extern "C" void think__7BdsMain(BdsMain *self)
{
    if (self->m_thinkEnable && self->m_actionDone && self->m_nextState == -1) {
        if (self->m_condFlags[0]) {
            if (!bdsIsInPcArea(self)) {
                if (self->m_inPcArea) {
                    self->m_nextState = 0;
                    self->m_inPcArea = 0;
                }
                return;
            }
            self->m_inPcArea = 1;
        }
        if (self->m_condFlags[1] && func_0014A230(self)) {
            self->m_nextState = 1;
        } else if (self->m_condFlags[2] && (self->m_flags30 & 1)) {
            self->m_nextState = 2;
        } else {
            int nearResult = bdsCheckNear(self);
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
            if (self->m_condFlags[5] && bdsCheckPcState4(self)) {
                self->m_nextState = 5;
            } else {
                return;
            }
        }
    }
}

void BdsMain::updateState()
{
    BdsMain *self = this;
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

void BdsMain::execState()
{
    BdsMain *self = this;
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

static inline bool BdsStateBelowLimit(int state) { return state < 7; }

int BdsMain::enterState()
{
    BdsMain *self = this;
    int cur;
    EmyOut *obj;
    EmyVtblEntry *vtbl;
    const _tagEnemyTransition *tbl;
    unsigned char count;
    register signed char *base PS2_REG("$7");

    cur = self->m_curState;
    if (BdsStateBelowLimit(cur) && (cur > 0)) {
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

extern "C" int bdsIsInPcArea(BdsMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int func_0014A230(BdsMain *)
{
    volatile int unused[12];
    (void)unused;
    return 0;
}

extern "C" int bdsCheckPcState4(BdsMain *)
{
    return getPcState__9MagSystem(&g_magSystem) == 4;
}

extern "C" int bdsCheckNear(BdsMain *self)
{
    float dist = 0.0f;
    void *obj;

    achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
    obj = (g_gamMan.m_pc != 0) ? (void *)g_gamMan.m_pc->m_oid : 0;
    return emyIsNearAhead(dist, 3.1415926218032837f, 1, (unsigned int)obj, (ACHRstat *)self->m_objStat);
}

void BdsOutWalk::enter()
{
    BdsOutWalk *self = this;
    bdsWalkPlayMotion(self, 1);
    self->m_step = 0;
}

static inline int checkHitWalk(BdsOutWalk *self)
{
    int done = gamIsMotionDone(&g_gamMan, self->m_id);
    if (done) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}

int BdsOutWalk::exec()
{
    BdsOutWalk *self = this;
    float vec[4];
    int step = self->m_step;
    self->m_stepTimer++;

    switch (step) {
    case 0: {
        int roll = utlRandRange(1, 0x64);
        if (roll < 0x51) {
            bdsWalkPickPlace(self, vec);
            if (emyVecLength3(vec) >= 100.0f) {
                emyOutMoveToPos(self, vec, 0.0f);
                bdsWalkSetStep(self, 1);
                break;
            }
        }
        bdsWalkPickStand(self, roll);
        break;
    }
    case 1:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            bdsWalkSetStep(self, 0);
        }
        break;
    case 2:
        if (self->m_stepTimer >= 0x1E) {
            bdsWalkSetStep(self, 0);
        }
        break;
    case 3:
        if (checkHitWalk(self) != 0) {
            bdsWalkSetStep(self, 0);
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF568);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF578);

extern "C" float utlRandFloat(float, float);
static inline void BdsCopyVec4(float *dst, const float *src) { int count = 4; while (count--) *dst++ = *src++; }
extern "C" void bdsWalkPickPlace(BdsOutWalk *self, float *out)
{
    float scales[4] = { 1.0f, 0.7f, 0.39999998f, 0.0999999940395355224609375f };
    float pos[4];
    float selfPos[4];
    register float *pSelfPos PS2_REG("$19") = selfPos;
    float cand[4];
    float randX[4];
    float randZ[4];
    int i;
    register float minR PS2_REG("$f20");
    register float maxR PS2_REG("$f21");

    emyOutGetPos(self, pSelfPos);
    minR = -500.0f;
    maxR = 500.0f;
    achrGetValue((ACHRstat *)self->m_objStat, 0x59, pos);
    randX[0] = utlRandFloat(minR, maxR);
    randZ[0] = utlRandFloat(minR, maxR);
    for (i = 0; i < 4; i++) {
        float *dst = cand;
        int count = 3;
        randX[1] = randX[0] * scales[i];
        const float *src = pos;
        randZ[1] = randZ[0] * scales[i];
        do {
            *dst++ = *src++;
        } while (count-- != 0);
        cand[0] += randX[1];
        cand[2] += randZ[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] - randX[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
        cand[2] = pos[2] - randZ[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] + randX[1];
        if (emyHasPath(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
    }
    BdsCopyVec4(out, pos);
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF598);

extern "C" void bdsWalkPickStand(BdsOutWalk *self, int roll)
{
    if (roll < 0x56) {
        int subRoll = utlRandRange(1, 0x64);
        bdsWalkPlayMotion(self, (subRoll < 0x1F) ? 1 : ((subRoll < 0x3D) ? 0x1C : 0x1D));
        return bdsWalkSetStep(self, 2);
    }
    emyPlayMotion(self, 0x14, 0);
    bdsWalkSetStep(self, 3);
}

extern "C" void bdsWalkPlayMotion(BdsOutWalk *self, int anim)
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

void BdsOutWalk::exit()
{
    emyOutReset(this);
}

extern "C" void bdsWalkSetStep(BdsOutWalk *self, int state)
{
    if (self->m_step != state) {
        self->m_step = state;
        self->m_stepTimer = 0;
    }
}

void BdsOutStared::enter()
{
    BdsOutStared *self = this;
    EmyVtblEntry *vtbl;

    self->m_step = 0;
    vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)self->m_vtbl)->m_exec;
    ((int (*)(void *))vtbl->m_pfn)((char *)self + vtbl->m_delta);
}

int BdsOutStared::exec()
{
    BdsOutStared *self = this;
    float ang;

    switch (self->m_step) {
        case 0:
            if (bdsIsDogAhead(self, &ang, 0.52359876f) == 0) {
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
            if (bwnIsBarking() == 0) {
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

void BdsOutStared::exit()
{
    emyOutReset(this);
}

extern "C" int bdsIsDogAhead(BdsOutStared *self, float *outAngle, float limit)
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

void BdsOutSearch::enter()
{
    BdsOutSearch *self = this;
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
}

int BdsOutSearch::exec()
{
    BdsOutSearch *self = this;
    int next;
    int reach = emyOutCheckReach(self, self->m_targetOid, 0, 200.0f, 3.1415926218032837f);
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

void BdsOutSearch::exit()
{
    emyOutReset(this);
}

void BdsOutAtk::enter()
{
    BdsOutAtk *self = this;
    self->m_hitDog = 0;
    self->m_hitPc = 0;
    emyPickTarget(self, 0x64);
    self->m_step = 0;
    emyOutMoveTo(self, self->m_targetOid, 75.0f);
    self->m_atkFrame = 0;
    emyOutPlaySound(self, 0xB);
}

int BdsOutAtk::exec()
{
    BdsOutAtk *self = this;
    switch (self->m_step) {
    case 0:
        if (emyIsNearAhead(150.0f, 1.0471974909305573f, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            self->m_owner->m_moveTask->stop();
            int anim;
            if (utlRandRange(0, 0x63) < 0x42) {
                self->m_step = 1;
                anim = 0x20;
            } else {
                anim = 0x21;
                self->m_step = 2;
            }
            emyPlayMotion(self, anim, 0);
            self->m_owner->setThinkEnable(0);
        }
        break;
    case 1:
        self->m_atkFrame++;
        if ((float)BdsInRange(self->m_atkFrame, 0xC, 0x10) != 0.0f) {
            if (self->m_hitPc == 0 && g_magSystem.getPcState() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (g_gamMan.m_pc != 0) ? g_gamMan.m_pc->m_oid : 0;
                unsigned int target = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 3, pcOid, 20.0f) != 0) {
                    self->m_hitPc = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x1D, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
            if (self->m_hitDog == 0 && g_magSystem.getBwnState() != 0xA && g_magSystem.getBwnState() != 0xD) {
                register unsigned int dogOid PS2_REG("$6") = (g_gamMan.m_dog != 0) ? g_gamMan.m_dog->m_oid : 0;
                unsigned int target = dogOid;
                if (emyWeaponHits((unsigned int)self->m_id, 3, dogOid, 20.0f) != 0) {
                    self->m_hitDog = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x1D, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
        }
        if (self->m_atkFrame == 0x10) {
            self->m_step = 3;
        }
        break;
    case 2:
        self->m_atkFrame++;
        if ((float)BdsInRange(self->m_atkFrame, 0xC, 0x10) != 0.0f ||
            (float)BdsInRange(self->m_atkFrame, 0x20, 0x23) != 0.0f ||
            (float)BdsInRange(self->m_atkFrame, 0x35, 0x38) != 0.0f) {
            if (self->m_hitPc == 0 && g_magSystem.getPcState() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (g_gamMan.m_pc != 0) ? g_gamMan.m_pc->m_oid : 0;
                unsigned int target = pcOid;
                if (emyWeaponHits((unsigned int)self->m_id, 3, pcOid, 20.0f) != 0) {
                    self->m_hitPc = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x1E, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
            if (self->m_hitDog == 0 && g_magSystem.getBwnState() != 0xA && g_magSystem.getBwnState() != 0xD) {
                unsigned int target = (g_gamMan.m_dog != 0) ? g_gamMan.m_dog->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 3, target, 20.0f) != 0) {
                    self->m_hitDog = 1;
                    damageHit(0xBU, self->m_id, 0, 0, 0x1E, target, 0);
                    emyOutPlaySound(self, 1);
                }
            }
        }
        if (self->m_atkFrame == 0x38) {
            self->m_step = 3;
        }
        break;
    case 3:
        if (BdsAnimDone(self) != 0) {
            self->m_hitDog = 0;
            self->m_hitPc = 0;
            self->m_owner->setThinkEnable(1);
            self->m_step = 0;
            emyOutMoveTo(self, self->m_targetOid, 75.0f);
            self->m_atkFrame = 0;
        }
        break;
    }
    return -1;
}

void BdsOutAtk::exit()
{
    emyOutReset(this);
}

void BdsOutWin::enter()
{
    BdsOutWin *self = this;
    int sndHandle;

    emyPlayMotion(self, 0x15, 0x100);
    sndHandle = emyOutPlaySound(self, 0xD);
    self->m_voiceHandle = sndHandle;
    sndSeSetLoop(&g_sndMan, sndHandle, 1);
    self->m_step = 1;
}

int BdsOutWin::exec()
{
    BdsOutWin *self = this;
    if ((self->m_step == 0) && (emyOutCheckReach(self, self->m_targetOid, 1, self->m_reachDist, 0.7853981405496597f) != 0)) {
        self->m_owner->m_moveTask->stop();
        self->m_step = 1;
    }
    return -1;
}

void BdsOutWin::exit()
{
    emyOutReset(this);
}

void BdsOutDead::enter()
{
    BdsOutDead *self = this;
    BdsDeadVec4 vec;
    BdsDeadEffParam param;

    achrGetValue((ACHRstat *)self->m_objStat, 5, &vec);
    {
        float rotX = -1.0f;
        long long xy = vec.xy;
        int z = vec.z;
        float rotZ = 100.0f;
        int kind = 3;

        param.m_pos.xy = xy;
        param.m_pos.z = z;
        param.m_kind = kind;
        param.m_rot[0] = rotX;
        param.m_rot[2] = rotZ;
    }
    register int num PS2_REG("$2") = 0x5A;
    param.m_num = num;
    param.m_pos.w = 0;
    param.m_rot[1] = 0.0f;
    param.m_delay = 0;
    effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    emyStopSounds(self->m_owner);
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x400;
    ((ACHRstat *)self->m_objStat)->m_flg |= 0x2000;
    emyOutPlayByKind(self, (self->m_owner->m_hitSide != 0) ? 0xA : 0xB, 0x100);
}

int BdsOutDead::exec()
{
    return -1;
}

void BdsOutDead::exit()
{
    emyOutReset(this);
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5C8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5D8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5E8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5F8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF608);
