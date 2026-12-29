#include "include_asm.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "unk/DwfMain.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "game/gamtrg.h"
#include "unk/001D1BEC.h"
#include "sdk/stddef.h"
#include "unk/TskAttack.h"
#include "unk/00166AD0.h"
#include "mag/magsystem.h"
#include "mag/magscene.h"
#include "mag/magscenewin.h"

struct DwfOutWalk : public EmyOut {
    int m_type;                         // +0x38
    int m_timer;                        // +0x3C

    void enter();
    int exec();
    void exit();
};

struct DwfOutPickup : public EmyOut {
    int m_type;                         // +0x38
    int m_targetId;                     // +0x3C

    void enter();
    int exec();
    void exit();
};

struct DwfOutAtkNear : public EmyOut {
    int m_type;                         // +0x38
    int m_subMode;                      // +0x3C
    int m_tauntCount;                        // +0x40
    int m_hitCount;                     // +0x44
    int m_maxHits;                      // +0x48
    int m_sidestepCount;                        // +0x4C
    int m_grabFrame;                        // +0x50: frames of the grab's motion
    int m_grabSide;                     // +0x54: 0 from the front, 1 from behind
    int m_grabNode;                     // +0x58: the target's model node held
    int m_shakeTimer;                        // +0x5C
    int m_unk60;                        // +0x60
    int m_bodyFrame;                        // +0x64
    float m_range;                      // +0x68
    unsigned char m_pad6C[0x10];        // +0x6C
    int m_hitPc;                        // +0x7C
    int m_hitDog;                        // +0x80

    void enter();
    void exit();
    int exec();
};

struct DwfOutDisappear : public EmyOut {
    void enter();
    void exit();
};

struct DwfOutAppear : public EmyOut {
    void enter();
    int exec();
};

struct DwfOutWait : public EmyOut {
    void enter();
    int exec();
};

struct DwfOutSerch : public EmyOut {
    void enter();
    int exec();
    void exit();
};

extern int _vt$7DwfMain;
extern int _vt$10DwfOutDead;
extern int _vt$10DwfOutFort;
extern int _vt$10DwfOutTest;
extern int _vt$10DwfOutWait;
extern int _vt$10DwfOutWalk;
extern int _vt$11DwfOutParts;
extern int _vt$11DwfOutSerch;
extern int _vt$12DwfOutAppear;
extern int _vt$12DwfOutAtkFar;
extern int _vt$12DwfOutPickup;
extern int _vt$12DwfOutStared;
extern int _vt$13DwfOutAtkNear;
extern int _vt$14DwfOutIrritate;
extern int _vt$15DwfOutDisappear;
extern int _vt$9DwfOutWin;

extern float s_dwfLongAtkRange[];
extern float s_dwfStdAtkRange[];
extern float s_dwfMoveRandRange[];
extern float s_dwfNearAltApproachRanges[];
extern const int s_dwfAtkNextState[];
extern const int s_dwfIdleNextState[];
extern const int s_dwfPickupNextState[];
extern const int s_dwfAtkEscapeNextStates[];
struct EmyOutView;
extern GamTaskMan g_gamTaskMan;

extern "C" int utlRandRange(int, int);
extern "C" int utlRandHigh(int, int, int);
extern "C" float utlRandFloat(float, float);
extern "C" int getPcState__9MagSystem(void *);
extern "C" int dwfFindWeapon(ObjStat *);
extern "C" int dwfFindLimb(ACHRstat *);
extern "C" void dwfWalkSetStep(DwfOutWalk *, int);
extern "C" int dwfAtkWithWeapon(DwfOutAtkNear *);
extern "C" int dwfAtkSwing(DwfOutAtkNear *);
extern "C" int dwfAtkWithBody(DwfOutAtkNear *);
extern "C" int dwfAtkBodyStart(DwfOutAtkNear *);
extern "C" int dwfAtkGrab(DwfOutAtkNear *);
extern "C" int emyManHasGrabber(EmyManager *, int);
extern "C" int emyManIsItemTaken(EmyManager *, int);
extern "C" void emyManSetGrabber(EmyManager *, int, int);
extern "C" void emyManClearGrabber(EmyManager *, int);
extern "C" float emyOutGetTargetAngle(EmyOut *);
extern "C" void objSetRot(ObjStat *, float *);
extern const int s_dwfNearShakeLimits[];
extern const float s_dwfNearGrabRanges[];
extern const int s_dwfMainGrabMotions[];

extern "C" float gamGetGroundYAt(GamMan *, float *);
extern "C" void achrSetValue(ACHRstat *, int, void *);
extern "C" void fchrSetValue(FCHRstat *, int, void *);

extern "C" int dwfCheckStare(DwfMain *self);
extern "C" int dwfCheckNear(DwfMain *self);
extern "C" int dwfCheckPcState1(DwfMain *self);
extern "C" int dwfCheckPcAiming(DwfMain *self);
extern "C" int dwfCheckPcState2(DwfMain *self);
extern "C" int dwfCheckPcState7(DwfMain *self);
extern "C" int dwfCheckNearPc(DwfMain *self);
extern "C" int dwfCheckPcOrDogNear(DwfMain *self);
extern "C" int dwfCheckPcHeld(DwfMain *self);
extern "C" int dwfCheckHpQuarter(DwfMain *self);
extern "C" int dwfCheckHpHalf(DwfMain *self);
extern "C" int dwfCheckNoLegs(DwfMain *self);
extern "C" int dwfCheckNoArms(DwfMain *self);
extern "C" int dwfCheckNoHead(DwfMain *self);
extern "C" int dwfCheckArmLost(DwfMain *self);
extern "C" int dwfCheckLegLost(DwfMain *self);
extern "C" int dwfCheckPcState4(DwfMain *self);

static inline int DwfAnimDone(GamMan *world, EmyOut *obj)
{
    int done = gamIsMotionDone(world, obj->m_id);
    if (done) {
        obj->m_owner->m_actionDone = 1;
    }
    return done;
}

DwfMain::~DwfMain()
{
    m_vtbl = &_vt$7DwfMain;
}

extern "C" void dwfMainInit(DwfMain *self)
{
    struct {
        int sp0;
        int sp4;
        char pad8[40];
    } stack;
    EmyOut *out;

    register int three PS2_REG("$3") = 3;
    register int one PS2_REG("$18") = 1;
    register int mode46 PS2_REG("$8") = 46;
    register int mode36 PS2_REG("$9") = 36;
    register int eight PS2_REG("$10") = 8;
    register int nine PS2_REG("$11") = 9;
    register int fourteen PS2_REG("$12") = 14;
    register int fifteen PS2_REG("$13") = 15;
    register int seven PS2_REG("$5") = 7;
    register int eleven PS2_REG("$6") = 11;
    register int two PS2_REG("$7") = 2;
    register int ten PS2_REG("$2") = 10;

    self->m_stateModes[2] = three;
    self->m_stateModes[8] = mode46;
    self->m_stateModes[9] = mode36;
    self->m_stateModes[11] = eight;
    self->m_stateModes[12] = nine;
    self->m_stateModes[13] = fourteen;
    self->m_stateModes[14] = fifteen;
    self->m_stateModes[3] = seven;
    self->m_stateModes[4] = eleven;
    self->m_stateModes[6] = two;
    self->m_stateModes[1] = ten;
    self->m_stateModes[0] = one;
    self->m_stateModes[10] = one;
    self->m_stateFlags[0] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[7] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[11] = one;
    self->m_stateFlags[10] = one;
    self->m_stateFlags[12] = one;
    self->m_stateFlags[5] = one;
    self->m_isNear = 0;
    self->m_unk265 = 0;
    self->m_unk264 = 0;
    self->m_stateFlags[1] = 0;
    self->m_stateFlags[8] = 0;
    self->m_stateFlags[9] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[6] = 0;
    self->m_stateFlags[13] = 0;
    self->m_stateFlags[14] = one;
    self->m_stateFlags[15] = 0;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15DwfOutDisappear;
    self->m_outs[1] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAppear;
    self->m_outs[2] = out;

    out = (EmyOut *)__builtin_new(0x84);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13DwfOutAtkNear;
    self->m_outs[3] = out;

    out = (EmyOut *)__builtin_new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutDead;
    self->m_outs[4] = out;

    out = (EmyOut *)__builtin_new(0x48);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutStared;
    self->m_outs[5] = out;

    out = (EmyOut *)__builtin_new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9DwfOutWin;
    self->m_outs[6] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11DwfOutSerch;
    self->m_outs[7] = out;

    out = (EmyOut *)__builtin_new(0x50);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWalk;
    self->m_outs[8] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWait;
    self->m_outs[9] = out;

    out = (EmyOut *)__builtin_new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAtkFar;
    self->m_outs[10] = out;

    out = (EmyOut *)__builtin_new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutPickup;
    self->m_outs[11] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11DwfOutParts;
    self->m_outs[12] = out;

    out = (EmyOut *)__builtin_new(0x68);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutFort;
    self->m_outs[13] = out;

    out = (EmyOut *)__builtin_new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$14DwfOutIrritate;
    self->m_outs[14] = out;

    out = (EmyOut *)__builtin_new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutTest;
    self->m_outs[15] = out;

    achrGetValue((ACHRstat *)self->m_objStat, 0x18, &stack);
    {
        void *actor = self->m_objStat;
        stack.sp4 = one;
        achrSetValue((ACHRstat *)actor, 0x18, &stack);
    }
    self->m_variant = utlRandRange(0, 2);
    self->m_voiceIdx = utlRandRange(0, 3);
    self->m_hasWeapon = dwfFindWeapon((ObjStat *)self->m_objStat);
    self->m_hasLimb = dwfFindLimb((ACHRstat *)self->m_objStat);
}

extern "C" void think__7DwfMain(DwfMain *self)
{
    int brainState6;
    int brainState5;
    int brainState4;
    int brainState3;
    int brainState2;
    int dmgFlags6;
    int dmgFlags5;
    int dmgFlags4;
    int dmgFlags3;
    int dmgFlags2;
    int blocked6;
    int blocked5;
    int blocked4;
    int blocked3;
    int blocked2;
    int nearMask;

    if (g_gamMan.m_sysFlg & 0x40000) {
        self->m_hasWeapon = dwfFindWeapon((ObjStat *)self->m_objStat);
        self->m_hasLimb = dwfFindLimb((ACHRstat *)self->m_objStat);
    }
    if ((self->m_thinkEnable != 0) && (self->m_actionDone != 0) && (self->m_nextState == -1)) {
        if ((self->m_condFlags[21] != 0) && (dwfCheckPcState4(self) != 0)) {
            self->m_nextState = 0x15;
        }
        if ((self->m_condFlags[20] != 0) && (dwfCheckLegLost(self) != 0)) {
            self->m_nextState = 0x14;
        }
        if ((self->m_condFlags[19] != 0) && (dwfCheckArmLost(self) != 0)) {
            self->m_nextState = 0x13;
        }
        if ((self->m_condFlags[18] != 0) && (dwfCheckNoHead(self) != 0)) {
            self->m_nextState = 0x12;
        }
        if ((self->m_condFlags[17] != 0) && (dwfCheckNoArms(self) != 0)) {
            self->m_nextState = 0x11;
        }
        if ((self->m_condFlags[16] != 0) && (dwfCheckNoLegs(self) != 0)) {
            self->m_nextState = 0x10;
        }
        if ((self->m_condFlags[15] != 0) && (dwfCheckHpHalf(self) != 0)) {
            self->m_nextState = 0xF;
        }
        if ((self->m_condFlags[14] != 0) && (dwfCheckHpQuarter(self) != 0)) {
            self->m_nextState = 0xE;
        }
        if ((self->m_condFlags[13] != 0) && (dwfCheckPcHeld(self) != 0)) {
            self->m_nextState = 0xD;
        }
        nearMask = dwfCheckNear(self);
        if (self->m_isNear != 0) {
            brainState5 = nearMask;
            self->m_isNear = brainState5;
            if ((nearMask & 0xFF) == 0) {
                if (self->m_condFlags[6] != 0) {
                    brainState6 = brainPeek(self->m_brain, 6);
                    if ((brainState6 == 0xB) && (self->m_hasWeapon == 0)) {
                        blocked6 = 1;
                    } else if ((brainState6 == 0xC) && (self->m_hasLimb == 0)) {
                        blocked6 = 1;
                    } else if (brainState6 == 0xE) {
                        blocked6 = 0;
                        dmgFlags6 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                        if (dmgFlags6 & 8) {
                            blocked6 = 1;
                            if (!(dmgFlags6 & 0x10)) {
                                blocked6 = 0;
                            }
                        }
                    } else {
                        blocked6 = 0;
                    }
                    if (blocked6 == 0) {
                        self->m_nextState = 6;
                    }
                }
            } else {
                if ((self->m_condFlags[12] != 0) && (dwfCheckPcOrDogNear(self) != 0)) {
                    self->m_nextState = 0xC;
                }
                if ((self->m_condFlags[11] != 0) && (dwfCheckNearPc(self) != 0)) {
                    self->m_nextState = 0xB;
                }
                if ((self->m_condFlags[10] != 0) && (dwfCheckPcState7(self) != 0)) {
                    self->m_nextState = 0xA;
                }
                if ((self->m_condFlags[9] != 0) && (dwfCheckPcState2(self) != 0)) {
                    self->m_nextState = 9;
                }
                if ((self->m_condFlags[8] != 0) && (dwfCheckPcAiming(self) != 0)) {
                    self->m_nextState = 8;
                }
                if (self->m_condFlags[7] != 0) {
                    if (dwfCheckPcState1(self) != 0) {
                        self->m_nextState = 7;
                    }
                }
            }
        } else {
            self->m_isNear = nearMask;
            if (((nearMask & 0xFF) != 0) && (self->m_condFlags[5] != 0)) {
                brainState5 = brainPeek(self->m_brain, 5);
                if ((brainState5 == 0xB) && (self->m_hasWeapon == 0)) {
                    blocked5 = 1;
                } else if ((brainState5 == 0xC) && (self->m_hasLimb == 0)) {
                    blocked5 = 1;
                } else if (brainState5 == 0xE) {
                    blocked5 = 0;
                    dmgFlags5 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                    if (dmgFlags5 & 8) {
                        blocked5 = 1;
                        if (!(dmgFlags5 & 0x10)) {
                            blocked5 = 0;
                        }
                    }
                } else {
                    blocked5 = 0;
                }
                if (blocked5 == 0) {
                    self->m_nextState = 5;
                }
            }
        }
        if ((self->m_condFlags[4] != 0) && (self->m_flags30 & 1)) {
            brainState4 = brainPeek(self->m_brain, 4);
            if ((brainState4 == 0xB) && (self->m_hasWeapon == 0)) {
                blocked4 = 1;
            } else if ((brainState4 == 0xC) && (self->m_hasLimb == 0)) {
                blocked4 = 1;
            } else if (brainState4 == 0xE) {
                blocked4 = 0;
                dmgFlags4 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                if (dmgFlags4 & 8) {
                    blocked4 = 1;
                    if (!(dmgFlags4 & 0x10)) {
                        blocked4 = 0;
                    }
                }
            } else {
                blocked4 = 0;
            }
            if (blocked4 == 0) {
                self->m_nextState = 4;
            }
        }
        if ((self->m_condFlags[3] != 0) && (self->m_flags30 & 8)) {
            brainState3 = brainPeek(self->m_brain, 3);
            if ((brainState3 == 0xB) && (self->m_hasWeapon == 0)) {
                blocked3 = 1;
            } else {
                dmgFlags5 = brainState3;
                if ((dmgFlags5 == 0xC) && (self->m_hasLimb == 0)) {
                    blocked3 = 1;
                } else if (dmgFlags5 == 0xE) {
                    blocked3 = 0;
                    dmgFlags3 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                    if (dmgFlags3 & 8) {
                        blocked3 = 1;
                        if (!(dmgFlags3 & 0x10)) {
                            blocked3 = 0;
                        }
                    }
                } else {
                    blocked3 = 0;
                }
            }
            if (blocked3 == 0) {
                self->m_nextState = 3;
            }
        }
        if ((self->m_condFlags[2] != 0) && (self->m_flags30 & 4)) {
            brainState2 = brainPeek(self->m_brain, 2);
            if ((brainState2 == 0xB) && (self->m_hasWeapon == 0)) {
                blocked2 = 1;
            } else if ((brainState2 == 0xC) && (self->m_hasLimb == 0)) {
                blocked2 = 1;
            } else if (brainState2 == 0xE) {
                blocked2 = 0;
                dmgFlags2 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                if (dmgFlags2 & 8) {
                    blocked2 = 1;
                    if (!(dmgFlags2 & 0x10)) {
                        blocked2 = 0;
                    }
                }
            } else {
                blocked2 = 0;
            }
            if (blocked2 == 0) {
                self->m_nextState = 2;
            }
        }
        if ((self->m_condFlags[1] != 0) && (dwfCheckStare(self) != 0)) {
            self->m_nextState = 1;
        }
    }
}

void DwfMain::updateState()
{
    DwfMain *self = this;
    int flags30;
    int nextState;
    int takenState;

    self->m_stateChanged = 0;
    flags30 = self->m_flags30;
    if (flags30 & 2) {
        self->m_curState = 4;
        self->m_brain->m_state = 4;
        self->m_stateChanged = 1;
    } else {
        nextState = self->m_nextState;
        if (nextState != -1) {
            takenState = brainTake(self->m_brain, nextState);
            self->m_unk265 = 0;
            self->m_unk264 = 0;
            self->m_isNear = 0;
            if (takenState != 0) {
                self->m_curState = takenState;
                self->m_stateChanged = 1;
            } else {
                self->m_brain->m_state = self->m_curState;
            }
        } else if (flags30 & 1) {
            self->m_brain->m_state = self->m_curState;
            self->m_stateChanged = 1;
        }
    }
    self->m_flags30 = 0;
}

void DwfMain::execState()
{
    DwfMain *self = this;
    if (self->m_stateChanged != 0) {
        ((EmyOutVCall *)self->m_curOut)->exit();
        ((EmyMainVCall *)self)->stateChanged();
    }
    self->m_nextState = ((EmyOutVCall *)self->m_curOut)->exec();
}

int DwfMain::enterState()
{
    DwfMain *self = this;
    int curState;
    EmyOut *obj;
    EmyVtblEntry *enterVtbl;
    register const _tagEnemyTransition *transTable PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int stateRowIdx PS2_REG("$2");
    int i;

    curState = self->m_curState;
    if (curState != 0) {
        if (curState >= 0) {
            if (curState < 0x10) {
                obj = self->m_outs[curState];
                self->m_curOut = obj;
                enterVtbl = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
                ((void (*)(char *))enterVtbl->m_pfn)((char *)obj + enterVtbl->m_delta);
            }
        }
    }
    i = 0;
    transTable = self->m_stateTable;
    count = transTable->m_count;
    stateRowIdx = self->m_curState;
    base = transTable->m_table + (stateRowIdx * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int dwfIsInPcArea(DwfMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int dwfCheckStare(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 1);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyCheckStare(self);
}

// D_002F0DD8: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)
// D_002F0DE8: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)
// D_002F0DF8: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)
// D_002F0E08: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)

static inline int DwfHasBit0(ACHRstat *stat)
{
    int flagBit = stat->m_damageFlg[0] & 1;
    return flagBit != 0;
}

static inline int DwfHasPartObj(const ACHRstat *stat, int mask)
{
    return (stat->m_damageFlg[0] & mask) != 0;
}

static inline int DwfHasItemA2E(int oid)
{
    return gamGetUid(&g_gamMan, oid) == 0xA2E;
}

extern "C" int dwfCheckNear(DwfMain *self)
{
    float sightDist;
    float maxDist;
    int mode;
    int targetId;

    achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &sightDist);
    if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1) || self->m_curState == 1) {
        switch (g_magSystem.getPcState()) {
        case 2:
        case 3:
        case 7:
            maxDist = 200.0f;
            break;
        case 6:
            maxDist = 100.0f;
            break;
        case 0:
        case 12:
        default:
            maxDist = 60.0f;
            break;
        }
        mode = 0;
        if (maxDist < sightDist) {
            sightDist = maxDist;
        }
    } else {
        mode = 1;
    }
    if (g_gamMan.m_pc != 0) {
        targetId = g_gamMan.m_pc->m_oid;
    } else {
        targetId = 0;
    }
    int pcNear = emyIsNearAhead(sightDist, 3.1415926218032837f, mode, targetId, (ACHRstat *)self->m_objStat);
    if (g_gamMan.m_dog != 0) {
        targetId = g_gamMan.m_dog->m_oid;
    } else {
        targetId = 0;
    }
    int dogNear = emyIsNearAhead(sightDist, 3.1415926218032837f, mode, targetId, (ACHRstat *)self->m_objStat);
    return (pcNear != 0) | (dogNear != 0);
}

extern "C" int dwfCheckPcState1(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 7);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsPcState1(self);
}

extern "C" int dwfCheckPcAiming(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 8);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsPcAimingAhead(self);
}

extern "C" int dwfCheckPcState2(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 9);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsPcState2(self);
}

extern "C" int dwfCheckPcState7(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0xA);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsPcState7(self);
}

extern "C" int dwfCheckNearPc(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;
    int actionKey = 0xB;

    brainState = brainPeek(self->m_brain, actionKey);
    if (brainState == actionKey && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsNearPc(self);
}

extern "C" int dwfCheckPcOrDogNear(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0xC);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return self->isPlayerOrDogNear();
}

extern "C" int dwfCheckPcHeld(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 13);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsPcHeld(self);
}

extern "C" int dwfCheckHpQuarter(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0xE);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return self->isHpBelowQuarter();
}

extern "C" int dwfCheckHpHalf(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0xF);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return self->isHpBelowHalf();
}

extern "C" int dwfCheckNoLegs(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0x10);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked == 0) {
        ACHRstat *stat = (ACHRstat *)self->m_objStat;
        if (stat->hasDamageFlag(8) && stat->hasDamageFlag(0x10)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int dwfCheckNoArms(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0x11);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked == 0) {
        ACHRstat *stat = (ACHRstat *)self->m_objStat;
        if (stat->hasDamageFlag(2) && stat->hasDamageFlag(4)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int dwfCheckNoHead(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;
    int hasHeadFlag;

    brainState = brainPeek(self->m_brain, 0x12);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    hasHeadFlag = 0;
    if (blocked == 0) {
        hasHeadFlag = ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;
    }
    return hasHeadFlag;
}

extern "C" int dwfCheckArmLost(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0x13);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked == 0) {
        register ACHRstat *obj20 PS2_REG("$2") = (ACHRstat *)self->m_objStat;
        register int limbFlags PS2_REG("$3") = obj20->m_damageFlg[0];
        if (!(limbFlags & 2)) {
            if (!(limbFlags & 4)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" int dwfCheckLegLost(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 0x14);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked == 0) {
        register ACHRstat *obj20 PS2_REG("$2") = (ACHRstat *)self->m_objStat;
        register int limbFlags PS2_REG("$3") = obj20->m_damageFlg[0];
        if (!(limbFlags & 8)) {
            if (!(limbFlags & 0x10)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" int dwfCheckPcState4(DwfMain *self)
{
    int brainState;
    int dmgFlags;
    int blocked;

    brainState = brainPeek(self->m_brain, 21);
    if (brainState == 0xB && self->m_hasWeapon == 0) {
        blocked = 1;
    } else if (brainState == 0xC && self->m_hasLimb == 0) {
        blocked = 1;
    } else if (brainState == 0xE) {
        blocked = 0;
        dmgFlags = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (dmgFlags & 8) {
            blocked = 1;
            if (!(dmgFlags & 0x10)) {
                blocked = 0;
            }
        }
    } else {
        blocked = 0;
    }
    if (blocked) {
        return 0;
    }
    return emyIsPcState4(self);
}

extern "C" int dwfFindWeapon(ObjStat *obj)
{
    GamVec3 origin __attribute__((aligned(16)));
    GamVec3 bestDelta __attribute__((aligned(16)));
    GamVec3 delta __attribute__((aligned(16)));
    GamDynPool<ObjStat *> list(0x40);
    int bestOid = 0;
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;

    register float range PS2_REG("$f20") = 700.0f;
    objGetPos(obj, &origin.x);
    register GamList<ObjStat *> *candidates PS2_REG("$6") = &list;
    register GamVec3 *center PS2_REG("$5") = &origin;
    register GamMan *game PS2_REG("$4") = &g_gamMan;
    register float queryRange PS2_REG("$f12") = range;
    gamListFchrNear(game, center, candidates, 5, 0x800000U, 0x04000000U, queryRange);
    bestDelta.z = range;
    bestDelta.x = range;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        int oid = (*it)->m_oid;
        if (oid == 0 || gamCheckObjFlag(&g_gamMan, oid, 1)) {
            continue;
        }
        if (emyManIsItemTaken(&g_emyManager, oid) != 0) {
            continue;
        }

        fchrGetPos(*it, &delta.x);
        delta.x -= origin.x;
        delta.z -= origin.z;
        float absBestX = bestDelta.x < 0.0f ? -bestDelta.x : bestDelta.x;
        float absCurX = delta.x < 0.0f ? -delta.x : delta.x;
        float curZ = delta.z;
        float distance = curZ < 0.0f ? absCurX - curZ : absCurX + curZ;
        float bestZ = bestDelta.z;
        if (distance < (bestZ < 0.0f ? absBestX - bestZ : absBestX + bestZ)) {
            if (emyHasPath(&origin.x, &delta.x) != 0) {
                bestOid = oid;
                bestDelta.x = delta.x;
                bestDelta.z = delta.z;
            }
        }
    }
    return bestOid;
}

extern "C" int dwfFindLimb(ACHRstat *stat)
{
    struct {
        int oid;
        unsigned short firstUid;
        unsigned short secondUid;
    } lookup;
    GamVec3 origin __attribute__((aligned(16)));
    GamVec3 position __attribute__((aligned(16)));
    GamDynPool<ObjStat *> list(0x40);
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;

    achrGetValue(stat, 0x67, &lookup.oid);
    if (lookup.oid != 0) {
        return 0;
    }
    if (stat->hasDamageFlag(2) && stat->hasDamageFlag(4)) {
        return 0;
    }
    if (stat->hasDamageFlag(8) && stat->hasDamageFlag(0x10)) {
        return 0;
    }
    float bestZ = 490000.0f;
    objGetPos(stat, &origin.x);
    int bestOid = 0;
    gamListFchrNear(&g_gamMan, &origin, &list, 5, 0, 0, 700.0f);
    float bestX = bestZ;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        lookup.oid = (*it)->getOID();
        if (lookup.oid == 0 || emyManIsItemTaken(&g_emyManager, lookup.oid) != 0) {
            continue;
        }
        int uid = (*it)->getUID();
        if (uid == 0xBBF && stat->hasDamageFlag(1)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x4F, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x50, &lookup.secondUid);
        } else if (uid == 0xBC3 && stat->hasDamageFlag(2)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x51, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x52, &lookup.secondUid);
        } else if (uid == 0xBC1 && stat->hasDamageFlag(4)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x53, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x54, &lookup.secondUid);
        } else if (uid == 0xBC2 && stat->hasDamageFlag(8)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x55, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x56, &lookup.secondUid);
        } else if (uid == 0xBC0 && stat->hasDamageFlag(0x10)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x57, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x58, &lookup.secondUid);
        } else {
            continue;
        }
        if (lookup.firstUid == uid || lookup.secondUid == uid) {
            fchrGetPos(*it, &position.x);
            if (emyHasPath(&origin.x, &position.x) != 0) {
                float deltaX = position.x - origin.x;
                float deltaZ = position.z - origin.z;
                deltaX *= deltaX;
                deltaZ *= deltaZ;
                if (deltaX + deltaZ < bestX + bestZ) {
                    bestOid = lookup.oid;
                    bestX = deltaX;
                    bestZ = deltaZ;
                }
            }
        }
    }
    return bestOid;
}

void DwfOutDisappear::enter()
{
    EmyOut *self = this;
    gamSetHidden(&g_gamMan, self->m_id, 1);
    emyOutPlayByKind(self, 0x1D, 0x100);
    self->m_owner->m_canDamage = 0;
    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
    self->m_step = 0;
}

void DwfOutDisappear::exit()
{
    EmyOut *self = this;
    gamSetHidden(&g_gamMan, self->m_id, 0);
    self->m_owner->m_canDamage = 1;
    gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
    gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
    emyOutReset(self);
}

void DwfOutAppear::enter()
{
    EmyOut *self = this;
    ACHRstat *objStat;

    self->m_owner->m_canDamage = 0;
    objStat = (ACHRstat *)self->m_objStat;
    objStat->m_flg |= 0x400;
    self->m_step = 0;
}

int DwfOutAppear::exec()
{
    EmyOut *self = this;
    int nextState = -1;

    switch (self->m_step) {
    case 0:
        gamSetHidden(&g_gamMan, self->m_id, 0);
        gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        emyOutPlayByKind(self, g_emyManager.m_groups[self->m_owner->m_groupNo].m_unk0C, 0);
        self->m_step = 1;
        break;
    case 1:
        if (DwfAnimDone(&g_gamMan, self) != 0) {
            nextState = 0x16;
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            self->m_owner->m_canDamage = 1;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x2000;
        }
        break;
    }
    return nextState;
}

void DwfOutWait::enter()
{
    EmyOut *self = this;
    if (((EmyMainVCall *)self->m_owner)->getType() == 2) {
        emyPlayStandWithItem(self);
    } else {
        emyPlayStandMotion(self);
    }
    self->m_step = 0;
}

int DwfOutWait::exec()
{
    return -1;
}

void DwfOutWalk::enter()
{
    DwfOutWalk *self = this;
    int type;

    type = ((EmyMainVCall *)self->m_owner)->getType();
    switch ((unsigned int)type) {
    case 1:
        self->m_type = type;
        break;
    case 0:
        self->m_type = 0;
        break;
    case 2:
        self->m_type = type;
        break;
    }
    if (self->m_type == 2) {
        emyPlayStandWithItem(self);
    } else {
        emyPlayStandMotion(self);
    }
    emyPickTarget(self, 0x64);
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0E58);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0E68);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0E80);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0E90);

int DwfOutWalk::exec()
{
    DwfOutWalk *self = this;
    float basePos[4];
    float curPos[4];
    float targetPos[4];
    int held;

    self->m_timer++;
    switch (self->m_step) {
    case 0: {
        achrGetValue((ACHRstat *)self->m_objStat, 0x59, basePos);
        targetPos[0] = basePos[0] + (float)utlRandRange(-500, 500);
        {
            int randZ = utlRandRange(-500, 500);
            targetPos[1] = basePos[1];
            targetPos[2] = basePos[2] + (float)randZ;
        }
        targetPos[1] = gamGetGroundYAt(&g_gamMan, basePos);
        int hasPath;
        if (emyHasPath(basePos, targetPos) != 0) {
            emyOutGetPos(self, curPos);
            float deltaX = curPos[0] - targetPos[0];
            if ((deltaX < 0.0f ? -deltaX : deltaX) > 100.0f) {
                float deltaZ = curPos[2] - targetPos[2];
                if ((deltaZ < 0.0f ? -deltaZ : deltaZ) > 100.0f) {
                    hasPath = 1;
                } else {
                    hasPath = 0;
                }
            } else {
                hasPath = 0;
            }
        } else {
            hasPath = 0;
        }
        if (hasPath) {
            emyOutMoveToPos(self, targetPos, 0.0f);
            dwfWalkSetStep(self, 1);
        } else {
            if (self->m_type == 2) {
                emyPlayStandWithItem(self);
            } else {
                emyPlayStandMotion(self);
            }
            dwfWalkSetStep(self, 2);
        }
        break;
    }
    case 1:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            dwfWalkSetStep(self, 0);
            if (self->m_type == 2) {
                emyPlayStandWithItem(self);
            } else {
                emyPlayStandMotion(self);
            }
        }
        break;
    case 2:
        if (self->m_timer >= 20) {
            int roll = utlRandRange(0, 99);
            if (roll < 50) {
                dwfWalkSetStep(self, 0);
            } else if (roll < 60) {
                int mot;
                if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                    DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                    mot = 0xA;
                } else {
                    if (self->m_type == 2) {
                        achrGetValue((ACHRstat *)self->m_objStat, 0x67, &held);
                        if (DwfHasItemA2E(held)) {
                            mot = 0x4F;
                            goto play2;
                        }
                    }
                    mot = 0x14;
                }
            play2:
                emyOutPlayByKind(self, mot, 0);
                dwfWalkSetStep(self, 3);
            } else {
                self->m_timer = 10;
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&g_gamMan, self)) {
            dwfWalkSetStep(self, 0);
            if (self->m_type == 2) {
                emyPlayStandWithItem(self);
            } else {
                emyPlayStandMotion(self);
            }
        }
        break;
    case 4:
        if (DwfAnimDone(&g_gamMan, self)) {
            int mot;
            dwfWalkSetStep(self, 5);
            if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                mot = 0xA;
            } else {
                if (self->m_type == 2) {
                    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &held);
                    if (DwfHasItemA2E(held)) {
                        mot = 0x4D;
                        goto play4;
                    }
                }
                mot = 0x17;
            }
        play4:
            emyOutPlayByKind(self, mot, 0x100);
        }
        break;
    case 5:
        if (self->m_timer >= 60) {
            if (utlRandRange(0, 99) < 30) {
                int mot;
                dwfWalkSetStep(self, 6);
                if (self->m_type == 2) {
                    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &held);
                    if (DwfHasItemA2E(held)) {
                        mot = 0x4E;
                        goto play5;
                    }
                }
                mot = 0x18;
            play5:
                emyOutPlayByKind(self, mot, 0);
            } else {
                self->m_timer = 0;
            }
        }
        break;
    case 6:
        if (DwfAnimDone(&g_gamMan, self)) {
            dwfWalkSetStep(self, 0);
            if (self->m_type == 2) {
                emyPlayStandWithItem(self);
            } else {
                emyPlayStandMotion(self);
            }
        }
        break;
    }
    return -1;
}

void DwfOutWalk::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

extern "C" void dwfWalkSetStep(DwfOutWalk *self, int state)
{
    if (self->m_step != state) {
        self->m_step = state;
        self->m_timer = 0;
    }
}

void DwfOutSerch::enter()
{
    EmyOut *self = this;
    emyPickTarget(self, 0x64);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
}

int DwfOutSerch::exec()
{
    EmyOut *self = this;
    int nextState;
    int type;

    if (emyOutCheckReach(self, self->m_targetOid, 0, 200.0f, 3.141592562198639f) == 0) {
        nextState = -1;
    } else {
        type = ((EmyMainVCall *)self->m_owner)->getType();
        switch ((unsigned int)type) {
        case 1:
            nextState = 0x16;
            break;
        case 0:
            nextState = 0x16;
            break;
        case 2:
            nextState = 0x16;
            break;
        }
        self->m_owner->m_moveTask->stop();
    }
    return nextState;
}

void DwfOutSerch::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

void DwfOutPickup::enter()
{
    DwfOutPickup *self = this;
    int type;

    type = ((EmyMainVCall *)self->m_owner)->getType();
    switch ((unsigned int)type) {
    case 1:
        self->m_type = type;
        break;
    case 0:
        self->m_type = 0;
        break;
    case 2:
        self->m_type = type;
        break;
    }
    self->m_step = 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0EC0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0ED0);

int DwfOutPickup::exec()
{
    DwfOutPickup *self = this;
    unsigned short uid;
    int held;
    float zero[4];
    int held2;
    int nextState = -1;

    switch (self->m_step) {
    case 0:
        if (!DwfAnimDone(&g_gamMan, self)) {
            break;
        }
    case 1: {
        achrGetValue((ACHRstat *)self->m_objStat, 0x67, &held);
        if (held == 0) {
            ACHRstat *obj = (ACHRstat *)self->m_objStat;
            if (!(obj->m_damageFlg[0] & 2) && !DwfHasBit0(obj) &&
                !(DwfHasPartObj(obj, 8) && DwfHasPartObj(obj, 0x10))) {
                self->m_targetId = dwfFindWeapon((ObjStat *)obj);
                if (self->m_targetId != 0) {
                    emyOutMoveTo(self, self->m_targetId, 20.0f);
                    self->m_step = 2;
                    break;
                }
            }
        }
        int mot;
        if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
            DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
            mot = 0xA;
        } else if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) ||
                   DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
            mot = 1;
        } else {
            if (self->m_type == 2) {
                achrGetValue((ACHRstat *)self->m_objStat, 0x67, &held2);
                if (DwfHasItemA2E(held2)) {
                    mot = 0x4F;
                    goto play;
                }
            }
            mot = 0x14;
        }
    play:
        emyOutPlayByKind(self, mot, 0);
        self->m_step = 6;
        break;
    }
    case 2:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                emyOutPlayByKind(self, 0x19, 0);
                self->m_step = 3;
            } else {
                nextState = s_dwfPickupNextState[self->m_type];
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&g_gamMan, self)) {
            if (emyHoldItem(self->m_id, self->m_targetId) != 0) {
                uid = gamGetUid(&g_gamMan, self->m_targetId);
                achrSetValue((ACHRstat *)self->m_objStat, 0x66, &uid);
                achrSetValue((ACHRstat *)self->m_objStat, 0x67, &self->m_targetId);
                self->m_step = 4;
            } else {
                self->m_step = 6;
            }
            emyOutPlayByKind(self, 0x1A, 0);
        }
        break;
    case 4: {
        ObjStat *obj = g_gamMan.getObjStat(self->m_targetId);
        zero[0] = zero[1] = zero[2] = zero[3] = 0.0f;
        fchrSetValue((FCHRstat *)obj, 5, zero);
        fchrSetValue((FCHRstat *)obj, 6, zero);
        self->m_step = 5;
        break;
    }
    case 5:
        if (DwfAnimDone(&g_gamMan, self)) {
            nextState = s_dwfAtkEscapeNextStates[self->m_type];
        }
        break;
    case 6:
        if (DwfAnimDone(&g_gamMan, self)) {
            nextState = s_dwfPickupNextState[self->m_type];
        }
        break;
    default:
        break;
    }
    return nextState;
}

void DwfOutPickup::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

void DwfOutAtkNear::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

static inline int DwfHasFlags2Bit0(ACHRstat *stat)
{
    int flagBit = stat->m_damageFlg[1] & 1;
    return flagBit != 0;
}

static inline void DwfMoveRandRange(EmyOut *self, int target, float range)
{
    emyOutMoveTo(self, target, utlRandFloat(range * 0.7999999672174454f, range));
}

void DwfOutAtkNear::enter()
{
    DwfOutAtkNear *self = this;
    unsigned short attr1B;
    unsigned short attr28;
    unsigned short maxHitsVal;
    int heldOid;
    int type;

    type = ((EmyMainVCall *)self->m_owner)->getType();
    switch ((unsigned int)type) {
    case 1:
        self->m_type = type;
        break;
    case 0:
        self->m_type = 0;
        break;
    case 2:
        self->m_type = type;
        break;
    default:
        break;
    }

    self->m_sidestepCount = 0;
    self->m_tauntCount = 0;
    self->m_hitCount = 0;
    self->m_shakeTimer = 0;
    emyOutPickNearer(self, 0x64);

    achrGetValue((ACHRstat *)self->m_objStat, 0x6A, &maxHitsVal);
    if (maxHitsVal == 0) {
        self->m_maxHits = 2;
    } else {
        self->m_maxHits = utlRandHigh(1, maxHitsVal, 4);
    }

    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &heldOid);
    if (heldOid != 0) {
        int itemUid = gamGetUid(&g_gamMan, heldOid);
        GamUnqMan *unq = g_gamMan.getUnqMan();
        unqGetValue(unq, itemUid, 0x1B, &attr1B);
        unqGetValue(unq, itemUid, 0x28, &attr28);

        float baseRange;
        if (attr28 == 4) {
            baseRange = s_dwfLongAtkRange[self->m_type];
        } else {
            baseRange = s_dwfStdAtkRange[self->m_type];
        }

        if (self->m_type == 2) {
            if (itemUid == 0xA2E) {
                self->m_range = 197.0f;
            } else if (attr1B == 3) {
                self->m_range = baseRange + 70.0f;
            } else if (attr1B == 2) {
                self->m_range = baseRange + 50.0f;
            } else {
                self->m_range = baseRange + 20.0f;
            }
        } else {
            if (attr1B == 3) {
                self->m_range = baseRange + 70.0f;
            } else if (attr1B == 2) {
                self->m_range = baseRange + 50.0f;
            } else {
                self->m_range = baseRange + 20.0f;
            }
        }

        DwfMoveRandRange(self, self->m_targetOid, self->m_range);
        self->m_subMode = 0;
        self->m_step = 0;
        return;
    }

    if (!(emyManHasGrabber(&g_emyManager, 0) != 0 && emyManHasGrabber(&g_emyManager, 0) != 0) &&
        self->m_targetKind == 0 &&
        ((utlRandRange(0, 99) < 50 && (((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 0x800000)) ||
         DwfHasFlags2Bit0((ACHRstat *)self->m_objStat))) {
        DwfMoveRandRange(self, self->m_targetOid, s_dwfNearAltApproachRanges[self->m_type]);
        self->m_subMode = 2;
        self->m_step = 0;
        return;
    }

    DwfMoveRandRange(self, self->m_targetOid, s_dwfMoveRandRange[self->m_type]);
    self->m_hitDog = 0;
    self->m_hitPc = 0;
    self->m_subMode = 1;
    self->m_step = 0;
}

int DwfOutAtkNear::exec()
{
    DwfOutAtkNear *self = this;
    int nextState = -1;

    switch (self->m_subMode) {
    case 0:
        nextState = dwfAtkWithWeapon(self);
        break;
    case 1:
        nextState = dwfAtkWithBody(self);
        break;
    case 2:
        nextState = dwfAtkGrab(self);
        break;
    }
    return nextState;
}

static inline int DwfGetMot6(DwfOutAtkNear *self)
{
    if (self->m_type == 2) {
        int held;
        achrGetValue((ACHRstat *)self->m_objStat, 0x67, &held);
        if (DwfHasItemA2E(held)) {
            return 0xC;
        }
    }
    return 6;
}

extern "C" int dwfAtkWithWeapon(DwfOutAtkNear *self)
{
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                if (dwfAtkSwing(self) != 0) {
                    self->m_step = 1;
                } else {
                    return s_dwfAtkNextState[self->m_type];
                }
            } else {
                return s_dwfAtkNextState[self->m_type];
            }
        }
        break;
    case 1:
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            self->m_owner->setThinkEnable(1);
            int roll = utlRandRange(0, 99);
            if (self->m_hitCount <= 0 && roll < 60) {
                if (dwfAtkSwing(self) != 0) {
                    self->m_step = 1;
                } else {
                    return s_dwfAtkNextState[self->m_type];
                }
            } else {
                self->m_hitCount = 0;
                if (roll <= 100) {
                    if (utlRandRange(0, 99) < 20) {
                        if (self->m_type == 2) {
                            emyPlayStandWithItem(self);
                        } else {
                            emyOutWalkByLegs(self);
                        }
                        self->m_step = 2;
                    } else {
                        self->m_step = 0;
                        emyOutPickNearer(self, 100);
                        DwfMoveRandRange(self, self->m_targetOid, self->m_range);
                    }
                } else {
                    emyOutPlayByKind(self, DwfGetMot6(self), 0);
                    self->m_step = 3;
                }
            }
        }
        break;
    case 2: {
        register float range PS2_REG("$f12") = self->m_range;
        register float angle PS2_REG("$f13") = 0.7853981405496597f;
        if (emyIsNearAhead(range, angle, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            if (dwfAtkSwing(self) != 0) {
                self->m_step = 1;
            } else {
                return s_dwfAtkNextState[self->m_type];
            }
        } else if (DwfAnimDone(&g_gamMan, self)) {
            if (self->m_sidestepCount < 3 && utlRandRange(0, 99) < 5) {
                if (self->m_type == 2) {
                    emyPlayStandWithItem(self);
                } else {
                    emyOutWalkByLegs(self);
                }
                self->m_sidestepCount++;
            } else {
                self->m_step = 0;
                emyOutPickNearer(self, 100);
                DwfMoveRandRange(self, self->m_targetOid, self->m_range);
                self->m_sidestepCount = 0;
            }
        }
        break;
    }
    case 3:
        if (DwfAnimDone(&g_gamMan, self)) {
            int roll = utlRandRange(0, 99);
            if (self->m_tauntCount == 0 && roll < 20) {
                emyOutPlayByKind(self, 6, 0);
                self->m_step = 3;
                self->m_tauntCount++;
            } else {
                self->m_step = 0;
                emyOutPickNearer(self, 100);
                DwfMoveRandRange(self, self->m_targetOid, self->m_range);
                self->m_tauntCount = 0;
            }
        }
        break;
    }
    return -1;
}

extern "C" int dwfAtkSwing(DwfOutAtkNear *self)
{
    unsigned int weapon;
    TskAttackParam param;
    unsigned short atkType;
    unsigned short itemId;

    achrGetValue((ACHRstat *)self->m_objStat, 0x67, &weapon);
    if (weapon != 0) {
        self->m_hitCount++;
        self->m_owner->setThinkEnable(0);
        param.m_targetOid = self->m_targetOid;
        param.m_unk04 = self->m_type;
        itemId = gamGetUid(&g_gamMan, weapon);
        if (self->m_type == 2 && itemId == 0xA2E) {
            int hits = self->m_hitCount;
            param.m_weaponOid = weapon;
            switch (hits) {
            case 1:
                param.m_kind = 0x14;
                break;
            case 0:
                if (utlRandRange(0, 0x63) < 0x32) {
                    param.m_kind = 0x14;
                    self->m_hitCount = 1;
                } else {
                    param.m_kind = 0x13;
                }
                break;
            default:
                param.m_kind = 0x13;
                break;
            }
            param.m_hitRange = self->m_range;
        } else {
            param.m_kind = 0x12;
            unqGetValue(g_gamMan.getUnqMan(), itemId, 0x28, &atkType);
            if (atkType == 4) {
                param.m_hitRange = s_dwfLongAtkRange[self->m_type];
            } else {
                param.m_hitRange = s_dwfStdAtkRange[self->m_type];
            }
        }
        TskAttack::create(self->m_id, &param.m_targetOid);
        return 1;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0F00);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfPickupNextState);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfAtkEscapeNextStates);

static inline unsigned int DwfInRange(int frame, int minFrame, int maxFrame)
{
    if (frame < minFrame) return 0;
    if (frame > maxFrame) return 0;
    return 1;
}

static inline int DwfPartMot(ACHRstat *stat, int bothMot, int otherMot)
{
    if (DwfHasPartObj(stat, 8) && DwfHasPartObj(stat, 0x10)) {
        return bothMot;
    }
    return otherMot;
}

extern "C" int dwfAtkWithBody(DwfOutAtkNear *self)
{
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                if (dwfAtkBodyStart(self) != 0) {
                    self->m_step = 1;
                } else {
                    return s_dwfAtkNextState[self->m_type];
                }
            } else {
                return s_dwfAtkNextState[self->m_type];
            }
        }
        break;
    case 1:
        if (DwfAnimDone(&g_gamMan, self)) {
            int mot;
            if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                mot = 0x3D;
            } else {
                mot = 0x40;
            }
            emyOutPlayByKind(self, mot, 0);
            self->m_bodyFrame = 0;
            self->m_step = 2;
        }
        break;
    case 2:
        self->m_bodyFrame++;
        if ((float)DwfInRange(self->m_bodyFrame, 5, 15) != 0.0f) {
            if (self->m_hitPc == 0 && g_magSystem.getPcState() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (g_gamMan.m_pc != 0) ? g_gamMan.m_pc->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, pcOid, 12.0f) != 0) {
                    emyOutPlaySound(self, 5);
                    self->m_hitPc = 1;
                    self->m_hitCount++;
                    int dmg = 0xD;
                    if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                        DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                        self->m_hitCount = self->m_maxHits;
                        dmg = 0x11;
                    }
                    damageHit(0xB, self->m_id, 0, 0, dmg, self->m_targetOid, 0);
                }
            }
            if (self->m_hitDog == 0 &&
                g_magSystem.getBwnState() != 0xA &&
                g_magSystem.getBwnState() != 0xD) {
                register unsigned int dogOid PS2_REG("$6") = (g_gamMan.m_dog != 0) ? g_gamMan.m_dog->m_oid : 0;
                if (emyWeaponHits((unsigned int)self->m_id, 1, dogOid, 12.0f) != 0) {
                    emyOutPlaySound(self, 5);
                    self->m_hitDog = 1;
                    damageHit(0xB, self->m_id, 0, 0, 0xD, self->m_targetOid, 0);
                }
            }
        }
        if (DwfAnimDone(&g_gamMan, self)) {
            if (self->m_bodyFrame >= 15 && self->m_hitPc == 0) {
                self->m_hitCount = self->m_maxHits;
            }
            int mot;
            if (self->m_hitCount >= self->m_maxHits) {
                mot = DwfPartMot((ACHRstat *)self->m_objStat, 0x3E, 0x41);
                self->m_step = 3;
            } else {
                self->m_hitDog = 0;
                self->m_hitPc = 0;
                mot = DwfPartMot((ACHRstat *)self->m_objStat, 0x3D, 0x40);
                emyOutPlaySound(self, 0xB);
                self->m_bodyFrame = 0;
            }
            emyOutPlayByKind(self, mot, 0);
        }
        break;
    case 3:
        if (DwfAnimDone(&g_gamMan, self)) {
            self->m_hitCount = 0;
            int roll = utlRandRange(0, 99);
            if (roll < 50) {
                return s_dwfIdleNextState[self->m_type];
            } else if (roll < 70 &&
                       !DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                       DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                emyOutPlayByKind(self, 6, 0);
                self->m_step = 5;
            } else {
                emyOutWalkByLegs(self);
                self->m_sidestepCount++;
                self->m_step = 4;
            }
        }
        break;
    case 4: {
        register float dist PS2_REG("$f12") = 60.0f;
        register float angle PS2_REG("$f13") = 0.7853981405496597f;
        if (emyIsNearAhead(dist, angle, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            if (dwfAtkBodyStart(self) != 0) {
                self->m_step = 1;
            } else {
                return s_dwfAtkNextState[self->m_type];
            }
        } else if (DwfAnimDone(&g_gamMan, self)) {
            if (self->m_sidestepCount < 3 && utlRandRange(0, 99) < 10) {
                emyOutWalkByLegs(self);
                self->m_sidestepCount++;
            } else {
                emyOutPickNearer(self, 100);
                DwfMoveRandRange(self, self->m_targetOid, s_dwfMoveRandRange[self->m_type]);
                self->m_step = 0;
                self->m_sidestepCount = 0;
            }
        }
        break;
    }
    case 5:
        if (DwfAnimDone(&g_gamMan, self)) {
            register float dist PS2_REG("$f12") = 60.0f;
            register float angle PS2_REG("$f13") = 0.7853981405496597f;
            if (emyIsNearAhead(dist, angle, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
                if (dwfAtkBodyStart(self) != 0) {
                    self->m_step = 1;
                } else {
                    return s_dwfAtkNextState[self->m_type];
                }
            } else {
                int roll = utlRandRange(0, 99);
                if (self->m_tauntCount == 0 && roll < 20) {
                    emyOutPlayByKind(self, 6, 0);
                    self->m_step = 5;
                    self->m_tauntCount++;
                } else {
                    emyOutPickNearer(self, 100);
                    DwfMoveRandRange(self, self->m_targetOid, s_dwfMoveRandRange[self->m_type]);
                    self->m_step = 0;
                    self->m_tauntCount = 0;
                }
            }
        }
        break;
    }
    return -1;
}

extern "C" int dwfAtkBodyStart(DwfOutAtkNear *self)
{
    if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1)) {
        return 0;
    }
    int anim;
    if (((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) {
        anim = 0x3C;
    } else {
        anim = 0x3F;
    }
    emyOutPlayByKind(self, anim, 0);
    emyOutPlaySound(self, 0xB);
    return 1;
}

// The grab (DwfOutAtkNear::m_subMode 2): the dwarf gets hold of its target
// from the front or from behind, hangs from it (m_step 2, biting at times)
// and lets go. Returns the next state or -1.
extern "C" int dwfAtkGrab(DwfOutAtkNear *self)
{
    int next = -1;
    int chrId = gamGetChrID(&g_gamMan, self->m_id);
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult == 0) break;
        self->m_owner->m_moveTask->stop();
        if (self->m_moveResult == 1) {
            if ((((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) ||
                (((ACHRstat *)self->m_objStat)->hasDamageFlag(2) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(4))) {
                next = s_dwfAtkNextState[self->m_type];
            } else {
                emyOutPlaySound(self, 0xB);
                emyOutPlayByKind(self, 0x48, 0);
                self->m_grabFrame = 0;
                self->m_step = 1;
            }
        } else {
            next = s_dwfAtkNextState[self->m_type];
        }
        break;
    case 1:
        self->m_grabFrame++;
        if (!DwfAnimDone(&g_gamMan, self)) {
            if (self->m_grabFrame >= 17 && self->m_grabFrame <= 23) {
                if (emyIsNearAhead(s_dwfNearGrabRanges[self->m_type], 0.6283185482025146f, 0, self->m_targetOid, (ACHRstat *)self->m_objStat)) {
                    if (scenePcMessage(g_magSystem.getScene(), 0x16, 0)) break;
                    if (g_gamMan.m_sysFlg & 0x2000) break;
                    if (!(g_gamMan.m_sysFlg & 4)) break;
                    int target = gamGetChrID(&g_gamMan, self->m_targetOid);
                    float angle = emyOutGetTargetAngle(self);
                    if (angle < 3.14159265358979323846 / 4) {
                        self->m_grabSide = 0;
                        self->m_grabNode = g_magSystem.getScene()->getActor(target)->getNodeIndexByName("p_sp_f");
                    } else if (angle > 3.14159265358979323846 * 3 / 4) {
                        self->m_grabSide = 1;
                        self->m_grabNode = g_magSystem.getScene()->getActor(target)->getNodeIndexByName("p_sp_b");
                    } else {
                        break;
                    }
                    if (emyManHasGrabber(&g_emyManager, self->m_grabSide)) break;
                    self->m_owner->setThinkEnable(0);
                    gamClearObjFlag(&g_gamMan, self->m_id, 0x40);
                    gamSetObjFlag(&g_gamMan, self->m_id, 0x10000000);
                    gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
                    emyManSetGrabber(&g_emyManager, self->m_grabSide, self->m_id);
                    self->m_owner->m_hitPose = 1;
                    float pos[4];
                    float rot[4];
                    pos[0] = pos[1] = pos[2] = pos[3] = 0.0f;
                    rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
                    objSetPos((ObjStat *)self->m_objStat, pos);
                    objSetRot((ObjStat *)self->m_objStat, rot);
                    g_magSystem.attachActor(chrId, target, self->m_grabNode);
                    scenePcMessage(g_magSystem.getScene(), 0, 0);
                    emyOutPlayByKind(self, s_dwfMainGrabMotions[self->m_grabSide], 0x100);
                    self->m_step = 2;
                }
            }
        } else {
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x4000000);
            emyOutPlayByKind(self, 0x30, 0);
            self->m_owner->setThinkEnable(0);
            gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
            self->m_step = 7;
        }
        break;
    case 2:
        if (utlRandRange(0, 99) < 4) {
            emyOutPlaySound(self, 5);
            damageHit(0xB, self->m_id, 0, 0, 0xF, self->m_targetOid, 0);
            self->m_step = 3;
        }
        if (g_magSystem.getPcState() == 3) {
            self->m_shakeTimer++;
            if (self->m_shakeTimer > s_dwfNearShakeLimits[self->m_type]) {
                self->m_shakeTimer = 0;
                scenePcMessage(g_magSystem.getScene(), 1, 0);
                g_magSystem.attachActor(chrId, -1, 0);
                emyManClearGrabber(&g_emyManager, self->m_grabSide);
                self->m_owner->m_hitPose = 0;
                emyOutPutAtTarget(self, &self->m_grabNode, &self->m_grabSide);
                gamSetObjFlag(&g_gamMan, self->m_id, 0x4000000);
                if (self->m_grabSide == 0) {
                    emyOutPlayByKind(self, 0x3B, 0);
                } else {
                    emyOutPlayByKind(self, 0x3A, 0);
                }
                self->m_step = 4;
            }
        }
        break;
    case 3:
        if (taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            emyOutPlayByKind(self, s_dwfMainGrabMotions[self->m_grabSide], 0x100);
            self->m_step = 2;
        }
        break;
    case 4:
        if (DwfAnimDone(&g_gamMan, self)) {
            gamSetObjFlag(&g_gamMan, self->m_id, 0x40);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x10000000);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x4000000);
            emyOutPlayByKind(self, utlRandRange(0, 2) + 0x2B, 0);
            self->m_owner->m_noBite = 1;
            self->m_step = 5;
        }
        break;
    case 5:
        if (DwfAnimDone(&g_gamMan, self)) {
            emyOutPlayByKind(self, 0x34, 0);
            self->m_step = 6;
        }
        break;
    case 6:
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        if (DwfAnimDone(&g_gamMan, self)) {
            emyOutPlayByKind(self, 0x30, 0);
            self->m_owner->m_noBite = 0;
            self->m_step = 7;
        }
        break;
    case 7:
        self->m_owner->setThinkEnable(0);
        gamSetObjFlag(&g_gamMan, self->m_id, 0x400);
        if (DwfAnimDone(&g_gamMan, self)) {
            self->m_owner->setThinkEnable(1);
            next = s_dwfIdleNextState[self->m_type];
            self->m_owner->setThinkEnable(1);
            gamClearObjFlag(&g_gamMan, self->m_id, 0x400);
        }
        break;
    }
    return next;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0FB0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfLongAtkRange);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfStdAtkRange);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfMoveRandRange);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfNearAltApproachRanges);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfAtkNextState);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfIdleNextState);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfNearShakeLimits);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfNearGrabRanges);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", s_dwfMainGrabMotions);
