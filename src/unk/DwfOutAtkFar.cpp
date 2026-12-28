#include "include_asm.h"
#include "unk/TskEnemyTurn.h"
#include "unk/DwfOutAtkFar.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "unk/DwfMain.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
#include "unk/00166AD0.h"
extern float s_dwfFallResetPos[];
struct EmyOutView;
extern GamTaskMan g_gamTaskMan;
extern "C" void dwfAtkFarThrow(DwfOutAtkFar *, int *);
extern "C" void achrSetValue(ACHRstat *, int, void *);
static inline int DwfAnimDone(GamMan *world, EmyOut *obj)
{
    int r = gamIsMotionDone(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}
#include "unk/TskAttack.h"
extern const unsigned short s_dwfStaredWaitLimits[];

struct DwfAtkFarParam {
    int m_target;                       // +0x00
    int m_unk04;                        // +0x04
    int m_kind;                        // +0x08
    float m_angle;                      // +0x0C
    float m_dist;                       // +0x10
    unsigned char m_pad14[0x1C];        // +0x14..+0x2F
};


extern "C" int utlRandRange(int, int);
extern "C" float utlRandFloat(float, float);
extern "C" void dwfWinStart(DwfOutWin *);
extern "C" void dwfWinThrow(DwfOutWin *);

extern "C" void DwfOutAtkFar__vfunc_02(DwfOutAtkFar *self)
{
    int val;
    self->m_unk38 = utlRandRange(0x5A, 0x96);
    emyOutPickNearer(self, 0x64);
    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &val);
    if ((((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) || val == 0) {
        self->m_step = 3;
    } else {
        self->m_step = 0;
        emyOutMoveTo(self, self->m_targetOid, 150.0f);
    }
}

int DwfOutAtkFar::exec()
{
    DwfOutAtkFar *self = this;
    unsigned short s;
    int ret = -1;

    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                dwfAtkFarThrow(self, &ret);
            } else {
                return 0x17;
            }
        }
        break;
    case 1:
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            int val;
            achrGetValue((ACHRstat *)self->m_objStat, 0x67, &val);
            gamClearObjFlag(&g_gamMan, (unsigned int)val, 0x04000000);
            self->m_owner->setThinkEnable(1);
            s = 0xA00;
            achrSetValue((ACHRstat *)self->m_objStat, 0x66, &s);
            val = 0;
            achrSetValue((ACHRstat *)self->m_objStat, 0x67, &val);
            ret = 0x16;
        }
        break;
    case 2:
        {
            register float dist PS2_REG("$f12") = 150.0f;
            register int mode PS2_REG("$4") = 1;
            register float angle PS2_REG("$f13") = 0.39269906282424927f;
            if (emyIsNearAhead(dist, angle, mode, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
                dwfAtkFarThrow(self, &ret);
            } else if (DwfAnimDone(&g_gamMan, self)) {
                if (self->m_stepCount >= 3 || utlRandRange(0, 0x63) >= 0x28) {
                    self->m_step = 0;
                    emyOutPickNearer(self, 0x64);
                    emyOutMoveTo(self, self->m_targetOid, 150.0f);
                    self->m_stepCount = 0;
                } else {
                    emyOutWalkByLegs((EmyOut *)((EmyOutView *)self));
                    self->m_stepCount++;
                }
            }
        }
        break;
    case 3:
        ret = 0x17;
        break;
    }

    return ret;
}

void DwfOutAtkFar::exit()
{
    emyOutReset(this);
}

extern "C" void dwfAtkFarThrow(DwfOutAtkFar *self, int *outState)
{
    int val;
    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &val);
    if (val != 0) {
        DwfAtkFarParam arg;
        self->m_step = 1;
        arg.m_angle = 1.5707963109016418f;
        arg.m_kind = 0x15;
        arg.m_dist = 20.0f;
        arg.m_target = self->m_targetOid;
        self->m_owner->setThinkEnable(0);
        TskAttack::create(self->m_id, &arg);
        emyOutPlaySound(self, 0xB);
    } else {
        *outState = 0x16;
    }
}

void DwfOutStared::enter()
{
    DwfOutStared *self = this;
    switch ((unsigned int)((EmyMainVCall *)self->m_owner)->getType()) {
    case 0:
        self->m_dwfType = 0;
        self->m_stareMotion = 0x56;
        break;
    case 1:
        self->m_dwfType = 1;
        self->m_stareMotion = 0x4F;
        break;
    case 2:
        self->m_dwfType = 2;
        self->m_stareMotion = 0x53;
        break;
    }
    emyOutTurnTo(self, 1, 0.39269907027482986f);
    self->m_step = 0;
    self->m_waitTimer = 0;
    self->m_barkStopped = 0;
    int idx = utlRandRange(0, 2);
    self->m_voiceWait = 0;
    self->m_waitLimit = s_dwfStaredWaitLimits[idx];
}

extern const int s_dwfStaredNextState[];
static inline int stIsA2E(int oid) { return gamGetUid(&g_gamMan, oid) == 0xA2E; }
extern "C" int bwnIsBarking(void);
extern "C" int DwfOutStared__vfunc_03(DwfOutStared *self)
{
    int ret = -1;

    switch (self->m_step) {
    case 0:
        if (self->m_turnResult != 0) {
            self->m_owner->m_turnTask->m_active = 0;
            ACHRstat *achr = (ACHRstat *)self->m_objStat;
            int motion;
            if (achr->hasDamageFlag(8) && achr->hasDamageFlag(0x10)) {
                motion = 0x26;
                goto play;
            }
            if (self->m_dwfType == 2) {
                int id;
                achrGetValue((ACHRstat *)achr, 0x67, &id);
                if (stIsA2E(id)) {
                    motion = 0x50;
                    goto play;
                }
            }
            if (utlRandRange(0, 0x63) < 0x1E) {
                motion = 0x25;
            } else {
                motion = self->m_stareMotion;
            }
        play:
            emyOutPlayByKind(self, motion, 0x100);
            self->m_step = 1;
        }
        break;
    case 1:
        emyTickVoice(self, 8, 0x18, 9);
        if (bwnIsBarking() == 0) {
            if (self->m_barkStopped == 0) {
                self->m_barkStopped = 1;
                self->m_waitTimer = 0;
            }
            self->m_waitTimer++;
            if ((unsigned short)self->m_waitTimer > (unsigned int)self->m_waitLimit / 10U) {
                self->stopVoice();
                ret = s_dwfStaredNextState[self->m_dwfType];
            }
        } else {
            self->m_waitTimer++;
            if ((unsigned short)self->m_waitTimer > (unsigned int)self->m_waitLimit) {
                self->stopVoice();
                ret = s_dwfStaredNextState[self->m_dwfType];
            }
        }
        break;
    }

    return ret;
}

void DwfOutStared::exit()
{
    emyOutReset(this);
}

void DwfOutWin::enter()
{
    DwfOutWin *self = this;
    if (g_gamSysWork->m_dwfHold != 0) {
        emyOutPlayByKind(self, 0x44, 0);
        emyOutPickNearer(self, 0x64);
        self->m_soundTimer = 0;
        return;
    }
    if ((unsigned int)self->m_targetKind >= 2U) {
        emyPickTarget(self, 0x64);
    }
    float dist = utlRandFloat(100.0f, 200.0f);
    self->m_unk3C = dist;
    emyOutMoveTo(self, self->m_targetOid, dist);
    self->m_step = 0;
}

int DwfOutWin::exec()
{
    DwfOutWin *self = this;
    if (g_gamSysWork->m_dwfHold != 0) {
        dwfWinThrow(self);
    } else {
        dwfWinStart(self);
    }
    return -1;
}

extern "C" void dwfWinStart(DwfOutWin *self)
{
    if (self->m_step == 0 && self->m_moveResult != 0) {
        self->m_owner->m_moveTask->stop();
        register EmyOut *receiver PS2_REG("$4") = self;
        ACHRstat *obj = (ACHRstat *)self->m_objStat;
        register int animFlags PS2_REG("$6") = 0x100;
        int f;
        int b1;
        do {
            f = obj->m_damageFlg[0];
            b1 = f & 0x10;
        } while (0);
        int b0 = f & 8;
        if (b0 && b1) {
            emyOutPlayByKind(receiver, 0xA, animFlags);
        } else {
            emyOutPlayByKind(receiver, 0x15, animFlags);
            int snd = emyOutPlaySound(self, 0xD);
            self->m_voiceHandle = snd;
            sndSeSetLoop(&g_sndMan, snd, 1);
        }
        self->m_step = 1;
    }
}

static inline void DwfWinClearFlags(DwfOutWin *self)
{
    self->m_owner->setThinkEnable(0);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
    gamClearObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, (unsigned int)self->m_id, 0x400);
}

extern "C" void dwfWinThrow(DwfOutWin *self)
{
    unsigned short s;
    int val;
    switch (self->m_step) {
    case 0:
        if (g_gamSysWork->m_dwfAbort != 0 || self->m_owner->m_wasHit != 0) {
            emyOutPlayByKind(self, 8, 0);
            self->m_step = 1;
        } else if (!DwfAnimDone(&g_gamMan, self)) {
            if (++self->m_soundTimer == 0x11) {
                emyOutPlaySound(self, 2);
            }
        } else {
            self->m_soundTimer = 0;
            emyOutPlayByKind(self, 0x44, 0);
            objSetPos((ObjStat *)self->m_objStat, s_dwfFallResetPos);
        }
        break;
    case 1:
        DwfWinClearFlags(self);
        self->m_owner->setThinkEnable(0);
        if (DwfAnimDone(&g_gamMan, self)) {
            DwfAtkFarParam arg;
            arg.m_target = self->m_targetOid;
            arg.m_kind = 0x15;
            arg.m_angle = 1.5707963109016418f;
            arg.m_dist = 20.0f;
            TskAttack::create(self->m_id, &arg);
            emyOutPlaySound(self, 0xB);
            self->m_step = 2;
        }
        break;
    case 2:
        DwfWinClearFlags(self);
        {
            int taskId = ((ACHRstat *)self->m_objStat)->m_actionTaskID;
            if (taskIsAlive(&g_gamTaskMan, taskId) == 0) {
            achrGetValue((ACHRstat *)self->m_objStat, 0x67, &val);
            gamClearObjFlag(&g_gamMan, (unsigned int)val, 0x04000000);
            s = 0xA00;
            achrSetValue((ACHRstat *)self->m_objStat, 0x66, &s);
            val = 0;
            achrSetValue((ACHRstat *)self->m_objStat, 0x67, &val);
            self->m_step = 4;
            emyOutPlayByKind(self, 0xD, 0);
            }
        }
        break;
    case 4:
        DwfWinClearFlags(self);
        break;
    }
}

void DwfOutWin::exit()
{
    emyOutReset(this);
}

extern "C" void DwfOutParts__vfunc_02(EmyOut *self)
{
    int motion;
    if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
        motion = 0xA;
    } else if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) || ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
        motion = 1;
    } else {
        motion = 0x14;
    }
    self->m_step = 0;
    emyOutPlayByKind(self, motion, 0);
}

int DwfOutParts::exec()
{
    return -1;
}

void DwfOutParts::exit()
{
    emyOutReset(this);
}

void DwfOutTest::enter()
{
    DwfOutTest *self = this;
    self->m_step = 0;
    emyPlayMotion(self, 6, 0);
}

int DwfOutTest::exec()
{
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1048);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1058);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", s_dwfStaredWaitLimits);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", s_dwfStaredNextState);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F1080);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", s_dwfFallResetPos);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F10A0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfOutAtkFar", D_002F10B0);
