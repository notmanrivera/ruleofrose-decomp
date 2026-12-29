#include "include_asm.h"
#include "mag/magsystem.h"
#include "emy/emy.h"
#include "unk/ClrMain.h"
#include "unk/TskEnemyMoveClass.h"
#include "ror.h"
#include "sdk/string.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamflags.h"
#include "mag/magscene.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
#include "unk/EffMan.h"
#include "unk/00166AD0.h"
#include "snd/rxmpeg.h"
struct EmyOutView;
extern const int s_clrWaitVoices[];
extern const int s_clrSplashVoices[];
extern "C" void objPlayMotionPlain(unsigned int, int, int, int, float, float, const char *);
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
extern int g_clrTrailIdx;

struct ClrOutUp : public EmyOut {
    unsigned char m_pad38[0x08];        // +0x38
    float m_pos[4];                     // +0x40
    unsigned char m_pad50[0x40];        // +0x50
    int m_unk90;                        // +0x90
    float m_timer;                      // +0x94
    int m_unk98;                        // +0x98
    int m_step;                         // +0x9C
    int m_unkA0;                        // +0xA0
    int m_unkA4;                        // +0xA4
    int m_hitLocked;                        // +0xA8
    int m_effId;                        // +0xAC
    unsigned char m_padB0[0x30];        // +0xB0

    void enter();
    int exec();
    void exit();
}; // size 0xE0

struct ClrOutDeathUp : public EmyOut {
    unsigned char m_pad38[0x08];        // +0x38
    float m_pos[4];                     // +0x40
    unsigned char m_pad50[0x40];        // +0x50
    int m_unk90;                        // +0x90
    int m_unk94;                        // +0x94
    int m_unk98;                        // +0x98
    int m_step;                         // +0x9C
    unsigned char m_padA0[0x10];        // +0xA0

    void enter();
    int exec();
    void exit();
}; // size 0xB0

struct ClrOutMove : public EmyOut {
    unsigned char m_pad38[0x08];        // +0x38
    float m_pos[4];                     // +0x40
    float m_basePos[4];                 // +0x50
    unsigned char m_pad60[0x10];        // +0x60
    float m_rot[4];                     // +0x70
    unsigned char m_pad80[0x10];        // +0x80
    int m_unk90;                        // +0x90
    float m_timer;                      // +0x94
    float m_targetY;                    // +0x98
    int m_step;                         // +0x9C
    int m_hit0;                         // +0xA0
    int m_hit1;                         // +0xA4
    int m_waitTimer;                    // +0xA8
    int m_seHandle;                     // +0xAC
    int m_effId;                        // +0xB0
    unsigned char m_padB4[0x24];        // +0xB4
    float m_effPos[4];                  // +0xD8
    float m_effDir[4];                  // +0xE8
    unsigned char m_padF8[0x08];        // +0xF8

    void enter();
    int exec();
    void exit();
}; // size 0x100

struct ClrOutAtk : public EmyOut {
    float m_effPos[10][4];              // +0x38..+0xD7
    float m_effDir[10][4];              // +0xD8..+0x177
    int m_chargeTimer;                       // +0x178
    int m_trailTimer;                       // +0x17C
    int m_curAtk;                       // +0x180
    int m_lastAtk;                       // +0x184
    float m_yawSpeed;                   // +0x188
    int m_atkFrame;                       // +0x18C
    int m_hitPc;                       // +0x190
    int m_hitDog;                       // +0x194
    int m_useRightArm;                       // +0x198

    void enter();
    int exec();
    void exit();
}; // size 0x19C

struct ClrOutWin : public EmyOut {
    float m_dist;                       // +0x38

    void enter();
    int exec();
    void exit();
};

struct ClrEffParamA {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_delay;                        // +0x08
    int m_parent;                        // +0x0C
    float *m_p0;                        // +0x10
    float *m_p1;                        // +0x14
    float m_f18;                        // +0x18
    float m_f1C;                        // +0x1C
    float m_f20;                        // +0x20
    float m_f24;                        // +0x24
    float m_f28;                        // +0x28
    float m_f2C;                        // +0x2C
    float m_f30;                        // +0x30
    int m_i34;                          // +0x34
    int m_pad[18];                      // +0x38..+0x7F
};

struct ClrEffParamC {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_delay;                        // +0x08
    int m_parent;                        // +0x0C
    float m_pos[3];                     // +0x10..+0x1B
    float m_scale;                      // +0x1C
    float m_col[4];                     // +0x20..+0x2F
    int m_dur;                          // +0x30
    int m_pad[19];                      // +0x34..+0x7F
};

extern int _vt$7ClrMain;
extern int _vt$8ClrOutUp;
extern int _vt$13ClrOutDeathUp;
extern int _vt$10ClrOutMove;
extern int _vt$9ClrOutAtk;

extern GamTaskMan g_gamTaskMan;

extern "C" int utlRandRange(int, int);
extern "C" float utlRandFloat(float, float);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" int clrStepDmgList(ClrMain *);
extern "C" int clrUpStep(ClrOutUp *, int);
extern "C" int clrAtkPick(ClrOutAtk *, int);
extern "C" void clrAtkTrail(ClrOutAtk *);
extern "C" int clrAtkReaches(ClrOutAtk *, unsigned int);
extern "C" int func_00150A1C(ClrOutAtk *, int);
extern "C" void objSetRot(ObjStat *, float *);   // game/gamtrg.cpp
extern "C" float atan2f(float, float);

extern "C" int clrCheckPcState1(ClrMain *self);
extern "C" int clrCheckPcState1b(ClrMain *self);
extern "C" int clrCheckPcAiming(ClrMain *self);
extern "C" int clrCheckPcAimingB(ClrMain *self);
extern "C" int clrCheckPcState7(ClrMain *self);
extern "C" int clrCheckPcState7b(ClrMain *self);
extern "C" int func_0014E364(void);
extern "C" int func_0014E36C(ClrMain *self);
extern "C" int func_0014E374(ClrMain *self);
extern "C" int func_0014E37C(ClrMain *self);
extern "C" int func_0014E384(ClrMain *self);
extern "C" int clrCheckAhead(ClrMain *self);
extern "C" int clrAddDmg(ClrMain *self, float *pos, int delay, int duration, int kind, float radius);
extern "C" int clrDeathUpStep(ClrOutDeathUp *self, int reset);

extern "C" void ClrMain__vfunc_07(ClrMain *self)
{
    int i;

    self->m_stateModes[2] = 6;
    self->m_stateModes[7] = 0x12;
    self->m_stateModes[1] = 5;
    self->m_stateModes[9] = 0xC;
    self->m_isAhead = 0;
    self->m_unk244 = 0;
    self->m_stateModes[0] = 1;
    self->m_stateFlags[0] = 0;
    self->m_stateFlags[1] = 1;
    self->m_stateModes[10] = 0xC;
    self->m_stateFlags[2] = 1;
    self->m_stateFlags[3] = 1;
    self->m_stateFlags[4] = 1;
    self->m_phase = 5;
    self->m_stateFlags[5] = 1;
    self->m_heightMode = 1;
    self->m_unk26C = utlRandRange(0x5A, 0xD2);
    objGetPos((ObjStat *)self->m_objStat, self->m_pos);
    self->m_pos[1] = -52.652984619140625f;
    objSetPos((ObjStat *)self->m_objStat, self->m_pos);
    {
        EmyOut *out = (EmyOut *)__builtin_new(0x100);
        __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
        out->m_vtbl = &_vt$10ClrOutMove;
        self->m_outs[1] = out;
    }
    {
        EmyOut *out = (EmyOut *)__builtin_new(0x19C);
        __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
        out->m_vtbl = &_vt$9ClrOutAtk;
        self->m_outs[2] = out;
    }
    {
        EmyOut *out = (EmyOut *)__builtin_new(0xE0);
        __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
        out->m_vtbl = &_vt$8ClrOutUp;
        self->m_outs[3] = out;
    }
    {
        EmyOut *out = (EmyOut *)__builtin_new(0xB0);
        __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
        out->m_vtbl = &_vt$13ClrOutDeathUp;
        self->m_outs[4] = out;
    }
    {
        EmyOut *out = (EmyOut *)__builtin_new(0xE0);
        __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
        out->m_vtbl = &_vt$8ClrOutUp;
        self->m_outs[5] = out;
    }
    self->m_dmgCursor = 0;
    for (i = 0; i < 0x40; i++) {
        self->m_dmgList[i].m_active = 0;
    }
    self->m_unk248 = 0;
    self->m_atkChain = 0;
}

ClrMain::~ClrMain()
{
    m_vtbl = &_vt$7ClrMain;
}

extern "C" void think__7ClrMain(ClrMain *self)
{
    int isAhead;
    int ahead;

    if ((self->m_thinkEnable != 0) && (self->m_actionDone != 0) && (self->m_nextState == -1)) {
        if ((self->m_condFlags[13] != 0) && (func_0014E364() != 0)) {
            self->m_nextState = 0xD;
        }
        if ((self->m_condFlags[12] != 0) && (func_0014E36C(self) != 0)) {
            self->m_nextState = 0xC;
        }
        if ((self->m_condFlags[11] != 0) && (func_0014E374(self) != 0)) {
            self->m_nextState = 0xB;
        }
        if ((self->m_condFlags[10] != 0) && (func_0014E37C(self) != 0)) {
            self->m_nextState = 0xA;
        }
        if ((self->m_condFlags[9] != 0) && (func_0014E384(self) != 0)) {
            self->m_nextState = 9;
        }
        ahead = clrCheckAhead(self);
        if (self->m_isAhead != 0) {
            isAhead = (unsigned char)(self->m_isAhead = ahead);
            if (isAhead == 0) {
                if (self->m_condFlags[2] != 0) {
                    self->m_nextState = 2;
                }
            } else {
                if ((self->m_condFlags[3] != 0) && (clrCheckPcState1(self) != 0)) {
                    self->m_nextState = 3;
                }
                if ((self->m_condFlags[4] != 0) && (clrCheckPcState1b(self) != 0)) {
                    self->m_nextState = 4;
                }
                if ((self->m_condFlags[5] != 0) && (clrCheckPcAiming(self) != 0)) {
                    self->m_nextState = 5;
                }
                if ((self->m_condFlags[6] != 0) && (clrCheckPcAimingB(self) != 0)) {
                    self->m_nextState = 6;
                }
                if ((self->m_condFlags[7] != 0) && (clrCheckPcState7(self) != 0)) {
                    self->m_nextState = 7;
                }
                if (self->m_condFlags[8] != 0) {
                    if (clrCheckPcState7b(self) != 0) {
                        self->m_nextState = 8;
                    }
                }
            }
        } else {
            isAhead = (unsigned char)(self->m_isAhead = ahead);
            if (isAhead != 0) {
                if (self->m_condFlags[0] != 0) {
                    self->m_nextState = 0;
                }
                if (self->m_condFlags[1] != 0) {
                    self->m_nextState = 1;
                }
            }
        }
    }
}

extern "C" void ClrMain__vfunc_05(ClrMain *self)
{
    int flags;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_stateChanged = 1;
        self->m_curState = 4;
    } else {
        int nextState = self->m_nextState;
        if (nextState != -1) {
            int next = brainTake(self->m_brain, nextState);
            if (next >= 6) {
                goto zero;
            }
            if (next < 0) {
zero:
                next = 0;
            }
            if (next != 0) {
                self->m_curState = next;
                self->m_stateChanged = 1;
                self->m_atkChain = 0;
                self->m_isAhead = 0;
            }
        } else if (flags & 1) {
            self->m_brain->m_state = self->m_curState;
            self->m_stateChanged = 1;
            self->m_atkChain++;
        }
    }
    self->m_flags30 = 0;
}

void ClrMain::execState()
{
    ClrMain *self = this;
    int idx = gamGetChrID(&g_gamMan, self->m_id) & 0xFFFF;
    g_magSystem.m_scene.m_actorFlags[idx] &= ~0x60;
    clrStepDmgList(self);
    if (self->m_stateChanged != 0) {
        ((EmyOutVCall *)self->m_curOut)->exit();
        ((EmyMainVCall *)self)->stateChanged();
    }
    self->m_nextState = ((EmyOutVCall *)self->m_curOut)->exec();
}

int ClrMain::enterState()
{
    ClrMain *self = this;
    int curState;
    EmyOut *obj;
    EmyVtblEntry *vtbl;
    register const _tagEnemyTransition *transTable PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int stateIdx PS2_REG("$2");
    int i;

    curState = self->m_curState;
    if (curState != 0) {
        if (curState >= 0) {
            if (curState < 6) {
                char *slot = (char *)((curState * 4) + (int)self);
                obj = ((ClrMain *)slot)->m_outs[0];
                self->m_curOut = obj;
                vtbl = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
                ((void (*)(char *))vtbl->m_pfn)((char *)obj + vtbl->m_delta);
            }
        }
    }
    i = 0;
    transTable = self->m_stateTable;
    count = transTable->m_count;
    stateIdx = self->m_curState;
    base = transTable->m_table + (stateIdx * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int clrCheckPcState1(ClrMain *self)
{
    return emyIsPcState1(self);
}

extern "C" int clrCheckPcState1b(ClrMain *self)
{
    return emyIsPcState1(self);
}

extern "C" int clrCheckPcAiming(ClrMain *self)
{
    return emyIsPcAimingAhead(self);
}

extern "C" int clrCheckPcAimingB(ClrMain *self)
{
    return emyIsPcAimingAhead(self);
}

extern "C" int clrCheckPcState7(ClrMain *self)
{
    return emyIsPcState7(self);
}

extern "C" int clrCheckPcState7b(ClrMain *self)
{
    return emyIsPcState7(self);
}

extern "C" int func_0014E364(void)
{
    return 0;
}

extern "C" int func_0014E36C(ClrMain *self)
{
    (void)self;
    return 0;
}

extern "C" int func_0014E374(ClrMain *self)
{
    (void)self;
    return 0;
}

extern "C" int func_0014E37C(ClrMain *self)
{
    (void)self;
    return 0;
}

extern "C" int func_0014E384(ClrMain *self)
{
    (void)self;
    return 0;
}

extern "C" int clrCheckAhead(ClrMain *self)
{
    int pcOid;

    pcOid = 0;
    if (g_gamMan.m_pc != 0) {
        pcOid = g_gamMan.m_pc->m_oid;
    }
    return emyIsNearAhead(0.0f, 2.356194317340851f, 1, pcOid, (ACHRstat *)self->m_objStat);
}

extern "C" int clrAddDmg(ClrMain *self, float *pos, int delay, int duration, int kind, float radius)
{
    int slotIdx = -1;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        int start = self->m_dmgCursor;
        int end = 0x40;
        int i;

        if (pass != 0) {
            end = start;
            start = 0;
        }
        for (i = start; i < end; i++) {
            if (self->m_dmgList[i].m_active == 0) {
                self->m_dmgList[i].m_active = 1;
                self->m_dmgList[i].m_delay = delay;
                self->m_dmgList[i].m_duration = duration;
                self->m_dmgList[i].m_kind = kind;
                self->m_dmgList[i].m_radius = radius;
                self->m_dmgList[i].m_pos[0] = pos[0];
                self->m_dmgList[i].m_pos[1] = pos[1];
                self->m_dmgList[i].m_pos[2] = pos[2];
                self->m_dmgCursor = i + 1;
                if (i + 1 >= 0x40) {
                    self->m_dmgCursor = 0;
                }
                slotIdx = i;
                break;
            }
        }
        if (slotIdx >= 0) {
            break;
        }
    }
    return slotIdx;
}

extern "C" int clrStepDmgList(ClrMain *self)
{
    int hitMask = 0;
    unsigned int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
    unsigned int dogOid = g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0;

    for (int i = 0; i < 64; i++) {
        if (self->m_dmgList[i].m_active != 0) {
            if (self->m_dmgList[i].m_delay == 1) {
                if (self->m_dmgList[i].m_kind == 0) {
                    if (i % 20 == 0) {
                        gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F010594, 0, 0, 0);
                    }
                } else {
                    gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F010594, 0, 0, 0);
                }
            }
            if (self->m_dmgList[i].m_delay > 0) {
                self->m_dmgList[i].m_delay--;
            } else {
                if (self->m_dmgList[i].m_duration <= 0) {
                    self->m_dmgList[i].m_active = 0;
                } else {
                    self->m_dmgList[i].m_duration--;
                }
                if (emyPointsHit(&self->m_dmgList[i].m_pos, 1, pcOid, self->m_dmgList[i].m_radius) == 1) {
                    hitMask = 1;
                    self->m_dmgList[i].m_active = 0;
                }
                if (emyPointsHit(&self->m_dmgList[i].m_pos, 1, dogOid, self->m_dmgList[i].m_radius) == 1) {
                    hitMask = 2;
                    self->m_dmgList[i].m_active = 0;
                }
            }
        }
    }

    if (hitMask & 1) {
        damageHit(0xB, self->m_id, 0, 0, 0x32, pcOid, 0);
    }
    if (hitMask & 2) {
        damageHit(0xB, self->m_id, 0, 0, 0x32, dogOid, 0);
    }
    return hitMask;
}

void ClrOutUp::enter()
{
    ClrOutUp *self = this;
    self->m_effId = g_gamSysWork->m_effId;
}

int ClrOutUp::exec()
{
    ClrOutUp *self = this;
    int nextState = -1;
    ClrMain *owner = (ClrMain *)self->m_owner;

    switch (owner->m_phase) {
    case 5:
        owner->m_phase = 6;
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    case 6:
        clrUpStep(self, 1);
        ((ClrMain *)self->m_owner)->m_phase = 7;
        break;
    case 7:
        if (clrUpStep(self, 0) == 1) {
            ClrMain *clrOwner;
            ((ClrMain *)self->m_owner)->m_phase = 0;
            nextState = 0xD;
            clrOwner = (ClrMain *)self->m_owner;
            clrOwner->m_unk26C = utlRandRange(0x1E, 0x96);
        }
        break;
    }
    return nextState;
}

void ClrOutUp::exit()
{
    emyOutReset(this);
}

static inline int ClrAnimDone(GamMan *world, EmyOut *obj)
{
    int done = gamIsMotionDone(world, obj->m_id);
    if (done) {
        obj->m_owner->m_actionDone = 1;
    }
    return done;
}

extern "C" int clrUpStep(ClrOutUp *self, int reset)
{
    int done = 0;

    self->m_owner->setThinkEnable(0);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    if (reset == 1) {
        self->m_step = 0;
    }
    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        self->m_hitLocked = 0;
        self->m_unk90 = 0;
        emyPlayMotion(self, 0xA, 0x100);
        self->m_timer = 0.0f;
    case 1:
        if (ClrAnimDone(&g_gamMan, self)) {
            emyPlayMotion(self, 0xA, 0x100);
        }
        objGetPos((ObjStat *)self->m_objStat, self->m_pos);
        self->m_timer += 1.0f;
        if (((int)self->m_timer & 3) == 0) {
            objPlayMotionPlain(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        }
        if ((int)self->m_timer % 20 == 0) {
            gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F010596, 0, 0, 0);
        }
        self->m_pos[1] -= 4.0f;
        if (self->m_pos[1] <= -347.345977783203125f) {
            self->m_pos[0] = -800.0f;
            self->m_pos[1] = -347.345977783203125f;
            self->m_pos[2] = -800.0f;
            emyPlayMotion(self, 1, 0x100);
            self->m_step = 2;
            self->m_timer = 0.0f;
            done = 1;
        }
        objSetPos((ObjStat *)self->m_objStat, self->m_pos);
        break;
    case 2:
        if ((int)self->m_timer % 3 == 0) {
            objPlayMotionPlain(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        }
        if ((int)self->m_timer >= 121) {
            self->m_step = 3;
        }
        self->m_timer += 1.0f;
        break;
    case 3:
        self->m_step = 9999;
        break;
    case 9999:
        done = 1;
        break;
    }
    if (self->m_hitLocked == 1) {
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    }
    if (self->m_hitLocked == 0) {
        if (self->m_owner->m_flags30 & 1) {
            self->m_hitLocked = 1;
        }
    }
    return done;
}

void ClrOutDeathUp::enter()
{
    ClrOutDeathUp *self = this;
    ClrMain *owner;

    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    owner = (ClrMain *)self->m_owner;
    if (owner->m_phase == 5) {
        owner->m_phase = 6;
    }
}

// D_002EF7B8: the end of unk/MrtMain's .rodata now (config/splits_manual.tsv)
// D_002EF7C8: the end of unk/MrtMain's .rodata now (config/splits_manual.tsv)
// D_002EF7D8: the end of unk/MrtMain's .rodata now (config/splits_manual.tsv)
// D_002EF7E8: the end of unk/MrtMain's .rodata now (config/splits_manual.tsv)

int ClrOutDeathUp::exec()
{
    ClrOutDeathUp *self = this;
    switch (((ClrMain *)self->m_owner)->m_phase) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 8:
        break;
    case 5:
        gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        ((ClrMain *)self->m_owner)->m_phase = 6;
        break;
    case 6:
        clrDeathUpStep(self, 1);
        ((ClrMain *)self->m_owner)->m_phase = 7;
        break;
    case 7:
        gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        if (clrDeathUpStep(self, 0) == 1) {
            ClrMain *owner;
            ((ClrMain *)self->m_owner)->m_phase = 0;
            owner = (ClrMain *)self->m_owner;
            owner->m_unk26C = utlRandRange(0x1E, 0x96);
        }
        break;
    }
    return -1;
}

void ClrOutDeathUp::exit()
{
    emyOutReset(this);
}

extern "C" int clrDeathUpStep(ClrOutDeathUp *self, int reset)
{
    int done = 0;

    self->m_owner->setThinkEnable(0);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    if (reset == 1) {
        self->m_step = 0;
    }
    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        self->m_unk90 = 0;
        emyPlayMotion(self, 0xA, 0x100);
    case 1:
        objGetPos((ObjStat *)self->m_objStat, self->m_pos);
        self->m_pos[1] -= 2.0f;
        if (self->m_pos[1] <= -347.345977783203125f) {
            self->m_pos[1] = -347.345977783203125f;
            emyPlayMotion(self, 1, 0x100);
            self->m_step = 2;
            done = 1;
        }
        objSetPos((ObjStat *)self->m_objStat, self->m_pos);
        break;
    case 2:
        self->m_step = 9999;
    case 9999:
        done = 1;
        break;
    }
    return done;
}

void ClrOutMove::enter()
{
    ClrOutMove *self = this;
    self->m_owner->setThinkEnable(1);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
    emyPickTarget(self, 0x64);
    self->m_effId = g_gamSysWork->m_effId;
}

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", D_002EF828);

extern "C" int clrMoveTurnToPc(ClrOutMove *, int);
extern "C" int clrFallStep(ClrOutMove *, int);
extern "C" void clrFallSplash(ClrOutMove *);

int ClrOutMove::exec()
{
    ClrOutMove *self = this;
    int nextState = -1;

    switch (((ClrMain *)self->m_owner)->m_phase) {
    case 0: {
        float pcPos[4];
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
        ((ClrMain *)self->m_owner)->m_unk248 = 1;
        if (utlRandRange(0, 100) < 50) {
            objGetPos((ObjStat *)self->m_objStat, self->m_pos);
            self->m_pos[0] = utlRandFloat(-340.0f, 340.0f);
            self->m_pos[2] = utlRandFloat(-340.0f, 340.0f);
        } else {
            emyOutGetTargetPos((EmyOut *)((EmyOutView *)self), pcPos);
            objGetPos((ObjStat *)g_gamMan.getPCPtr(), pcPos);
            objGetPos((ObjStat *)self->m_objStat, self->m_pos);
            self->m_pos[0] = pcPos[0] + utlRandFloat(-60.0f, 60.0f);
            self->m_pos[2] = pcPos[2] + utlRandFloat(-60.0f, 60.0f);
            if (self->m_pos[0] < -340.0f) {
                self->m_pos[0] = -340.0f;
            } else if (self->m_pos[0] > 340.0f) {
                self->m_pos[0] = 340.0f;
            }
            if (self->m_pos[2] < -340.0f) {
                self->m_pos[2] = -340.0f;
            } else if (self->m_pos[2] > 340.0f) {
                self->m_pos[2] = 340.0f;
            }
        }
        objSetPos((ObjStat *)self->m_objStat, self->m_pos);
        self->m_rot[1] = 0.0f;
        objSetRot((ObjStat *)self->m_objStat, self->m_rot);
        clrMoveTurnToPc(self, 1);
        self->m_waitTimer = utlRandRange(0x3C, 0x96);
        ((ClrMain *)self->m_owner)->m_phase = 1;
        break;
    }
    case 1:
        self->m_waitTimer--;
        if (self->m_waitTimer == 10) {
            self->stopVoice();
            self->m_seHandle = emyOutPlaySound(self, s_clrSplashVoices[utlRandRange(0, 3)]);
        } else if (self->m_waitTimer > 10) {
            emyTickVoice(self, 4, 20, s_clrWaitVoices[utlRandRange(0, 5)]);
        }
        if (self->m_waitTimer < 0) {
            ((ClrMain *)self->m_owner)->m_phase = 2;
            self->m_timer = 10.0f;
            clrFallSplash(self);
        }
        break;
    case 2:
        self->m_timer -= 1.0f;
        if (self->m_timer < 0.0f) {
            self->m_timer = 0.0f;
            ((ClrMain *)self->m_owner)->m_phase = 3;
            ((ClrMain *)self->m_owner)->m_heightMode = 1;
        }
        break;
    case 3:
        clrFallStep(self, 1);
        ((ClrMain *)self->m_owner)->m_phase = 4;
        break;
    case 4:
        if (clrFallStep(self, 0) == 1) {
            ((ClrMain *)self->m_owner)->m_phase = 5;
        }
        break;
    case 5:
        sndSeStop(&g_sndMan, self->m_seHandle);
        nextState = 0xD;
        break;
    case 6:
    case 7:
        break;
    case 8:
        ((ClrMain *)self->m_owner)->m_phase = 5;
        nextState = 0xD;
        break;
    default:
        break;
    }
    return nextState;
}

void ClrOutMove::exit()
{
    emyOutReset(this);
}

extern "C" int clrMoveTurnToPc(ClrOutMove *self, int)
{
    float targetPos[4];
    float selfPos[4];
    float rot[4];
    float yaw;

    objGetPos(g_gamMan.m_pc, targetPos);
    objGetPos((ObjStat *)self->m_objStat, selfPos);
    yaw = atan2f(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]);
    objGetRot((ObjStat *)self->m_objStat, rot);
    yaw -= rot[1];
    if ((double)yaw < -3.14159265358979323846) {
        yaw = (float)((double)yaw + 6.28318530717958647692);
    }
    if ((double)yaw > 3.14159265358979323846) {
        yaw = (float)((double)yaw - 6.28318530717958647692);
    }
    rot[1] = yaw;
    objSetRot((ObjStat *)self->m_objStat, rot);
    return 0;
}

extern "C" int objIsNear(unsigned int, unsigned int, float);
extern "C" int clrFallStep(ClrOutMove *self, int reset)
{
    int done = 0;

    if (reset == 1) {
        self->m_step = 0;
    }
    switch (self->m_step) {
    case 0: {
        self->m_unk90 = 0;
        self->m_step = 1;
        ClrMain *owner = (ClrMain *)self->m_owner;
        switch (owner->m_heightMode) {
        case 0:
            self->m_targetY = 0.0f;
            break;
        case 1:
            self->m_targetY = -52.652984619140625f;
            break;
        case 2:
            self->m_targetY = -97.345977783203125f;
            break;
        }
        owner->m_unk268 = 4;
        objGetPos((ObjStat *)self->m_objStat, self->m_basePos);
        self->m_timer = 0.0f;
        self->m_hit0 = 0;
        self->m_hit1 = 0;
        objPlayMotionPlain(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        break;
    }
    case 1: {
        objGetPos((ObjStat *)self->m_objStat, self->m_pos);
        float elapsed = self->m_timer;
        float accel = elapsed * 0.8f;
        self->m_pos[1] = self->m_basePos[1] + accel * accel + elapsed + 1.0f;
        self->m_timer += 1.0f;
        if ((int)self->m_timer % 3 == 0) {
            objPlayMotionPlain(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        }
        if ((int)self->m_timer % 10 == 0) {
            gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F010597, 0, 0, 0);
        }
        if (self->m_pos[1] >= self->m_targetY) {
            self->m_pos[1] = self->m_targetY;
            emyPlayMotion(self, 9, 0);
            self->m_step = 2;
            self->m_timer = 0.0f;
        }
        objSetPos((ObjStat *)self->m_objStat, self->m_pos);
        if (self->m_hit0 == 0) {
            register unsigned int pcOid PS2_REG("$5") = ((&g_gamMan)->m_pc) ? g_gamMan.getPCPtr()->getOID() : 0;
            unsigned int target = pcOid;
            if (objIsNear(self->m_id, pcOid, 60.0f) != 0) {
                damageHit(0xB, self->m_id, 0, 0, 0x31, target, 0);
                self->m_hit0 = 1;
                gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F0105AC, 0, 0, 0);
            }
        }
        if (self->m_hit1 == 0) {
            unsigned int dogOid = g_gamMan.m_dog ? g_gamMan.m_dog->getOID() : 0;
            if (objIsNear(self->m_id, dogOid, 60.0f) != 0) {
                damageHit(0xB, self->m_id, 0, 0, 0x31, dogOid, 0);
                self->m_hit1 = 1;
            }
        }
        break;
    }
    case 2:
        if (ClrAnimDone(&g_gamMan, self)) {
            self->m_hit0 = 0;
            self->m_step = 9999;
            done = 1;
            emyPlayMotion(self, 1, 0x100);
        }
        break;
    case 9999:
        done = 1;
        break;
    }
    return done;
}

extern "C" void clrFallSplash(ClrOutMove *self)
{
    ClrEffParamA param0;
    ClrEffParamC param1;
    self->m_effPos[0] = self->m_pos[0];
    self->m_effPos[1] = self->m_pos[1];
    self->m_effPos[2] = self->m_pos[2];
    self->m_effPos[3] = 0.0f;
    self->m_effDir[0] = 0.0f;
    self->m_effDir[1] = 1.0f;
    self->m_effDir[2] = 0.0f;
    self->m_effDir[3] = 0.0f;

    memset(&param0, 0, sizeof(param0));
    param0.m_kind = 0xA;
    param0.m_p0 = self->m_effPos;
    param0.m_p1 = self->m_effDir;
    param0.m_delay = 0;
    param0.m_f18 = 0.5f;
    param0.m_f1C = 1.0f;
    param0.m_f20 = 1.0f;
    param0.m_f24 = 1.0f;
    param0.m_f28 = 1.0f;
    param0.m_f2C = 1.0f;
    param0.m_f30 = 1.0f;
    param0.m_i34 = 8;
    effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param0);

    param1.m_kind = 0xC;
    param1.m_delay = 0x14;
    param1.m_pos[0] = self->m_pos[0];
    param1.m_pos[1] = -10.0f;
    param1.m_pos[2] = self->m_pos[2];
    param1.m_scale = 100.0f;
    param1.m_col[0] = 1.0f;
    param1.m_col[1] = 1.0f;
    param1.m_col[2] = 1.0f;
    param1.m_col[3] = 0.5f;
    param1.m_dur = 0x64;
    effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param1);

    clrAddDmg((ClrMain *)self->m_owner, param1.m_pos, param1.m_delay, param1.m_dur, 1, 25.0f);
}

void ClrOutAtk::enter()
{
    ClrOutAtk *self = this;
    emyPickTarget(self, 0x64);
    clrAtkPick(self, 1);
    self->m_owner->setThinkEnable(1);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
    self->m_lastAtk = -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", D_002EF888);

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", s_clrWaitVoices);

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", s_clrSplashVoices);

static inline float ClrInFrame(int cur, int start, int end)
{
    return (unsigned int)(cur >= start && cur <= end);
}

int ClrOutAtk::exec()
{
    ClrOutAtk *self = this;
    int nextState = -1;

    switch (self->m_step) {
    case 1:
        if (((ClrMain *)self->m_owner)->m_atkChain > 0) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        }
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
            nextState = clrAtkPick(self, 0);
        }
        break;
    case 2:
        self->m_chargeTimer--;
        if (self->m_chargeTimer <= 0) {
            self->m_step = 3;
            self->m_chargeTimer = 0;
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F0105A7, 0, 0, 0);
        }
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
            nextState = clrAtkPick(self, 0);
        }
        if (self->m_owner->m_flags30 & 1) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
            nextState = clrAtkPick(self, 0);
            self->m_lastAtk = self->m_curAtk;
        }
        break;
    case 3:
        if (((ClrMain *)self->m_owner)->m_atkChain > 0) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        }
        self->m_trailTimer--;
        if (self->m_trailTimer <= 0) {
            self->m_step = 4;
        }
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
            nextState = clrAtkPick(self, 0);
        } else {
            self->m_chargeTimer++;
            clrAtkTrail(self);
        }
        break;
    case 4:
        if (((ClrMain *)self->m_owner)->m_atkChain > 0) {
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        }
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            nextState = clrAtkPick(self, 0);
        } else if (ClrAnimDone(&g_gamMan, self)) {
            nextState = clrAtkPick(self, 0);
        }
        break;
    case 5: {
        float rot[4];
        DogActor *actor = &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_id)];
        rot[0] = rot[2] = 0.0f;
        rot[1] = getCurRotY__8DogActor(actor);
        float yaw = rot[1] + self->m_yawSpeed;
        if ((double)yaw < -3.14159265358979323846) {
            yaw = (float)((double)yaw + 6.28318530717958647692);
        }
        if ((double)yaw > 3.14159265358979323846) {
            yaw = (float)((double)yaw - 6.28318530717958647692);
        }
        rot[1] = yaw;
        objSetRot((ObjStat *)self->m_objStat, rot);
        self->m_atkFrame++;
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        if (ClrInFrame(self->m_atkFrame, 11, 28) != 0.0f) {
            if (self->m_hitPc == 0) {
                if (clrAtkReaches(self, g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0) != 0) {
                    self->m_hitPc = 1;
                    emyOutPlaySound(self, 7);
                    damageHit(0xB, self->m_id, 0, 0, 0x33, g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0, 0);
                }
            }
            if (self->m_hitDog == 0) {
                if (clrAtkReaches(self, g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0) != 0) {
                    self->m_hitPc = 1;
                    emyOutPlaySound(self, 7);
                    damageHit(0xB, self->m_id, 0, 0, 0x33, g_gamMan.getDogPtr() ? g_gamMan.getDogPtr()->getOID() : 0, 0);
                }
            }
        }
        if (ClrAnimDone(&g_gamMan, self)) {
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            nextState = clrAtkPick(self, 0);
        }
        break;
    }
    default:
        break;
    }
    func_00150A1C(self, 1);
    return nextState;
}

#include "unk/TskAttack.h"
extern "C" int clrAtkGetPcSide(ClrOutAtk *);

extern "C" int clrAtkPick(ClrOutAtk *self, int flag)
{
    TskAttackParam param;
    int prob;

    self->m_hitDog = 0;
    self->m_hitPc = 0;
    int mode = ((ClrMain *)self->m_owner)->m_atkChain;
    if (mode >= 2) {
        prob = 90;
    } else if (mode != 0) {
        prob = 70;
    } else if (flag != 0) {
        goto select_atk;
    } else {
        prob = 40;
    }
    if (utlRandRange(0, 99) < prob) {
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        self->m_lastAtk = -1;
        return 0xD;
    }

select_atk:
    int roll = utlRandRange(0, 99);
    int atk;
    if (roll < 40) {
        atk = 20;
    } else if (roll < 80) {
        atk = 18;
    } else {
        atk = 19;
    }
    if (self->m_lastAtk >= 0 && self->m_lastAtk != 20) {
        atk = 20;
    }
    if (self->m_owner->m_wasHit != 0) {
        if (utlRandRange(0, 99) < 80) {
            int dir = clrAtkGetPcSide(self);
            if (dir == 2) {
                atk = 4;
            } else if (dir == 1) {
                atk = 3;
            }
        }
    }
    self->m_curAtk = atk;
    switch (atk) {
    case 18: {
        param.m_kind = 0x2F;
        param.m_hitRange = 25.0f;
        param.m_mtnNo = 0x12;
        param.m_unk1C = 0xF;
        param.m_unk20 = 1;
        param.m_unk24 = 5;
        param.m_targetOid = self->m_targetOid;
        TskAttack::create(self->m_id, &param);
        self->m_chargeTimer = 0xA;
        self->m_trailTimer = 0x78;
        self->m_step = 2;
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        break;
    }
    case 19: {
        param.m_kind = 0x30;
        param.m_hitRange = 25.0f;
        param.m_mtnNo = 0x13;
        param.m_unk1C = 0xF;
        param.m_unk20 = 1;
        param.m_unk24 = 5;
        param.m_targetOid = self->m_targetOid;
        TskAttack::create(self->m_id, &param);
        self->m_chargeTimer = 0xA;
        self->m_trailTimer = 0x12C;
        self->m_step = 2;
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        break;
    }
    case 20: {
        self->m_owner->setThinkEnable(1);
        gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
        param.m_kind = 0x2E;
        param.m_hitRange = 80.0f;
        param.m_mtnNo = 0x14;
        param.m_unk1C = 0xA;
        param.m_unk24 = 5;
        param.m_targetOid = self->m_targetOid;
        param.m_unk20 = 1;
        TskAttack::create(self->m_id, &param);
        gamSndPlaySeAt(g_gamMan.getGamSnd(), 0x1F0105AC, 0, 0, 0);
        self->m_chargeTimer = 0;
        self->m_step = 1;
        break;
    }
    case 4:
        self->m_useRightArm = 0;
        self->m_step = 5;
        emyPlayMotion(self, atk, 0);
        self->m_yawSpeed = 0.095199775f;
        gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        break;
    case 3:
        self->m_useRightArm = 1;
        self->m_step = 5;
        emyPlayMotion(self, atk, 0);
        self->m_yawSpeed = -0.095199775f;
        gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        break;
    default:
        break;
    }
    self->m_owner->setThinkEnable(1);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
    self->m_lastAtk = self->m_curAtk;
    return -1;
}

extern "C" void clrAtkTrail(ClrOutAtk *self)
{
    float mat0[4][4];
    float mat1[4][4];
    ClrEffParamA param0;
    ClrEffParamC param1;

    int actorId = ((ACHRstat *)self->m_objStat)->m_chrID;
    if (actorId < 0) {
        return;
    }

    if (g_clrTrailIdx < 8) {
        g_clrTrailIdx++;
    } else {
        g_clrTrailIdx = 0;
    }

    MagScene *scene = &g_magSystem.m_scene;
    DogActor *actor = scene->getActor(actorId);
    int node = actor->getNodeIndexByName("p_eff");
    if (node >= 0) {
        actor->vfunc17(mat0, node);
        self->m_effPos[g_clrTrailIdx][0] = mat0[3][0];
        self->m_effPos[g_clrTrailIdx][1] = mat0[3][1];
        self->m_effPos[g_clrTrailIdx][2] = mat0[3][2];
        self->m_effPos[g_clrTrailIdx][3] = mat0[3][3];
        self->m_effDir[g_clrTrailIdx][0] = mat0[2][0];
        self->m_effDir[g_clrTrailIdx][1] = mat0[2][1];
        self->m_effDir[g_clrTrailIdx][2] = mat0[2][2];
        self->m_effDir[g_clrTrailIdx][3] = mat0[2][3];
        memset(&param0, 0, sizeof(param0));
        param0.m_kind = 0xA;
        param0.m_p0 = self->m_effPos[g_clrTrailIdx];
        param0.m_p1 = self->m_effDir[g_clrTrailIdx];
        param0.m_f18 = 0.5f;
        param0.m_delay = 0;
        param0.m_f1C = 1.0f;
        param0.m_f20 = 1.0f;
        param0.m_f24 = 1.0f;
        param0.m_f28 = 1.0f;
        param0.m_f2C = 1.0f;
        param0.m_f30 = 1.0f;
        param0.m_i34 = 8;
        if (g_clrTrailIdx == 0 || g_clrTrailIdx == 4) {
            effSpawn(scene->getEffMan(), (Eff0Arg *)&param0);
        }
    }

    if (g_clrTrailIdx == 1 || g_clrTrailIdx == 4 || g_clrTrailIdx == 7) {
        int node2 = (&g_magSystem.m_scene)->getActor(actorId)->getNodeIndexByName("p_gero3");
        if (node2 >= 0) {
            float posY = -3.0f;
            float green = 1.0f;
            float blue = 1.0f;
            float red = 1.0f;
            actor->vfunc17(mat1, node2);
            if (mat1[3][0] > -380.0f && mat1[3][0] < -190.0f && mat1[3][2] > -15.0f && mat1[3][2] < 15.0f) {
                posY = -65.0f;
            }
            param1.m_kind = 0xC;
            param1.m_delay = 0xA;
            param1.m_pos[0] = mat1[3][0];
            param1.m_pos[1] = posY;
            param1.m_pos[2] = mat1[3][2];
            param1.m_col[0] = red;
            param1.m_col[1] = green;
            param1.m_col[2] = blue;
            param1.m_col[3] = 0.5f;
            param1.m_scale = 100.0f;
            param1.m_dur = 0xC8;
            effSpawn((&g_magSystem.m_scene)->getEffMan(), (Eff0Arg *)&param1);
            clrAddDmg((ClrMain *)self->m_owner, param1.m_pos, param1.m_delay, param1.m_dur, 0, 80.0f);
        }
    }
}

extern "C" int clrAtkGetPcSide(ClrOutAtk *self)
{
    float selfPos[4];
    float targetPos[4];
    char *actor;
    float yaw;
    register int side PS2_REG("$2");

    actor = (char *)&g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_id)];
    emyOutGetPos(self, selfPos);
    gamGetPcBodyPos(targetPos);
    yaw = atan2f(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]);
    yaw -= getCurRotY__8DogActor(actor);
    if ((double)yaw < -3.14159265358979323846) {
        yaw = (float)((double)yaw + 6.28318530717958647692);
    }
    if ((double)yaw > 3.14159265358979323846) {
        yaw = (float)((double)yaw - 6.28318530717958647692);
    }
    if ((double)yaw < (3.14159265358979323846 / 3.0) && (double)yaw > (-3.14159265358979323846 / 3.0)) {
        side = 0;
    } else if (yaw > 0.0f) {
        side = 2;
    } else {
        side = 1;
    }
    return side;
}

static inline void ClrGetBonePos(unsigned int id, const char *name, float *out)
{
    float mat[4][4];
    int idx = gamGetChrID(&g_gamMan, id);
    MagScene *scene = &g_magSystem.m_scene;
    DogActor *actor = scene->getActor(idx);
    actor->vfunc17(mat, actor->getNodeIndexByName(name));
    out[0] = mat[3][0];
    out[1] = mat[3][1];
    out[2] = mat[3][2];
}

extern "C" int clrAtkReaches(ClrOutAtk *self, unsigned int target)
{
    float pos1[4];
    float pos2[4];

    ClrGetBonePos(target, "Bip01 Spine1", pos1);
    float radius = gamGetRadius(&g_gamMan, target, 0) + 32.0f;

    if (self->m_useRightArm != 0) {
        ClrGetBonePos(self->m_id, "nodel_p_arm_r", pos2);
    } else {
        ClrGetBonePos(self->m_id, "nodel_p_arm_l", pos2);
    }

    return isNearXZHeight(pos2, pos1, radius) != 0;
}

extern "C" int func_00150A1C(ClrOutAtk *self, int)
{
    return 0;
}

void ClrOutAtk::exit()
{
    emyOutReset(this);
}

void ClrOutWin::enter()
{
    ClrOutWin *self = this;
    self->m_dist = utlRandFloat(100.0f, 200.0f);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int ClrOutWin::exec()
{
    ClrOutWin *self = this;
    if ((self->m_step == 0) && (emyOutCheckReach(self, self->m_targetOid, 1, self->m_dist, 0.7853981405496597f) != 0)) {
        self->m_owner->m_moveTask->stop();
        emyPlayMotion(self, 0x15, 0x100);
        self->m_step = 1;
    }
    return -1;
}

void ClrOutWin::exit()
{
    emyOutReset(this);
}
