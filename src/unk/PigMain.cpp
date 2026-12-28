#include "include_asm.h"
#include "emy/emy.h"
#include "unk/PigMain.h"
#include "unk/TskEnemyMoveClass.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "unk/001D1BEC.h"
#include "unk/00166AD0.h"

extern int D_007A3208;
extern "C" int emyManIsItemTaken(EmyManager *, int);
extern "C" int utlRandRange(int, int);

struct PigOutParts : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct PigOutTackle : EmyOut {
    int m_hitPc;                        // +0x38
    int m_hitDog;                        // +0x3C
    int m_timer;                        // +0x40

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(PigOutTackle) == 0x44, PigOutTackle_size);

struct PigOutTest : EmyOut {
    void enter();
    int exec();
};

extern int _vt$7PigMain;


extern "C" int pigCheckStare(PigMain *);
extern "C" int pigCheckNear(PigMain *);
extern "C" int pigCheckPcState1(PigMain *);
extern "C" int pigCheckPcAiming(PigMain *);
extern "C" int pigCheckPcState2(PigMain *);
extern "C" int pigCheckPcState7(PigMain *);
extern "C" int pigCheckNearPc(PigMain *);
extern "C" int pigCheckPcOrDogNear(PigMain *);
extern "C" int pigCheckPcHeld(PigMain *);
extern "C" int pigCheckHpQuarter(PigMain *);
extern "C" int pigCheckHpHalf(PigMain *);
extern "C" int pigCheckNoLegs(PigMain *);
extern "C" int pigCheckNoArms(PigMain *);
extern "C" int pigCheckNoHead(PigMain *);
extern "C" int pigCheckArmLost(PigMain *);
extern "C" int pigCheckLegLost(PigMain *);
extern "C" int pigCheckPcState4(PigMain *);
extern "C" int pigFindWeapon(ObjStat *);
extern "C" int pigFindLimb(ACHRstat *);

static inline int PigCheckBlocked(PigMain *self, int idx)
{
    int next = brainPeek(self->m_brain, idx);
    if (next == 0xB && self->m_hasWeapon == 0) {
        return 1;
    }
    if (next == 0xC && self->m_hasLimb == 0) {
        return 1;
    }
    return 0;
}

extern int _vt$15DwfOutDisappear;
extern int _vt$12DwfOutAppear;
extern int _vt$13DwfOutAtkNear;
extern int _vt$10DwfOutDead;
extern int _vt$12DwfOutStared;
extern int _vt$9DwfOutWin;
extern int _vt$11DwfOutSerch;
extern int _vt$10DwfOutWalk;
extern int _vt$10DwfOutWait;
extern int _vt$12DwfOutAtkFar;
extern int _vt$12DwfOutPickup;
extern int _vt$11PigOutParts;
extern int _vt$12PigOutTackle;
extern int _vt$10DwfOutFort;
extern int _vt$14DwfOutIrritate;
extern int _vt$10PigOutTest;

extern "C" void pigMainInit(PigMain *self)
{
    register int ten PS2_REG("$3") = 10;
    register int two PS2_REG("$8") = 2;
    register int mode46 PS2_REG("$9") = 46;
    register int mode36 PS2_REG("$10") = 36;
    register int eight PS2_REG("$11") = 8;
    register int nine PS2_REG("$12") = 9;
    register int fourteen PS2_REG("$13") = 14;
    register int fifteen PS2_REG("$14") = 15;
    register int one PS2_REG("$2") = 1;
    register int three PS2_REG("$5") = 3;
    register int seven PS2_REG("$6") = 7;
    register int eleven PS2_REG("$7") = 11;

    self->m_stateModes[1] = ten;
    self->m_stateModes[6] = two;
    self->m_stateModes[8] = mode46;
    self->m_stateModes[9] = mode36;
    self->m_stateModes[11] = eight;
    self->m_stateModes[12] = nine;
    self->m_stateModes[13] = fourteen;
    self->m_stateModes[14] = fifteen;
    self->m_stateModes[2] = three;
    self->m_stateModes[3] = seven;
    self->m_stateModes[4] = eleven;
    self->m_stateModes[0] = one;
    self->m_stateModes[10] = one;
    self->m_stateFlags[0] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[7] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[11] = one;
    self->m_stateFlags[10] = one;
    self->m_stateFlags[12] = one;
    self->m_stateFlags[13] = one;
    self->m_stateFlags[5] = one;
    self->m_stateFlags[15] = one;
    self->m_isNear = 0;
    self->m_unk265 = 0;
    self->m_unk264 = 0;
    self->m_stateFlags[1] = 0;
    self->m_stateFlags[8] = 0;
    self->m_stateFlags[9] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[6] = 0;
    self->m_stateFlags[14] = 0;
    self->m_stateFlags[16] = 0;

    EmyOut *out;
    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15DwfOutDisappear;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAppear;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x84);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13DwfOutAtkNear;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutDead;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x48);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutStared;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9DwfOutWin;
    self->m_outs[6] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11DwfOutSerch;
    self->m_outs[7] = out;

    out = (EmyOut *)operator new(0x50);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWalk;
    self->m_outs[8] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWait;
    self->m_outs[9] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAtkFar;
    self->m_outs[10] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutPickup;
    self->m_outs[11] = out;

    out = (EmyOut *)operator new(0x3c);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11PigOutParts;
    self->m_outs[12] = out;

    out = (EmyOut *)operator new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12PigOutTackle;
    self->m_outs[13] = out;

    out = (EmyOut *)operator new(0x68);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutFort;
    self->m_outs[14] = out;

    out = (EmyOut *)operator new(0x44);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$14DwfOutIrritate;
    self->m_outs[15] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10PigOutTest;
    self->m_outs[16] = out;

    self->m_hasWeapon = pigFindWeapon((ObjStat *)self->m_objStat);
    self->m_hasLimb = pigFindLimb((ACHRstat *)self->m_objStat);
    self->m_variant = utlRandRange(0, 2);
}

PigMain::~PigMain()
{
    m_vtbl = &_vt$7PigMain;
}

extern "C" void think__7PigMain(PigMain *self)
{
    if (D_007A3208 & 0x40000) {
        self->m_hasWeapon = pigFindWeapon(static_cast<ObjStat *>(self->m_objStat));
        self->m_hasLimb = pigFindLimb((ACHRstat *)self->m_objStat);
    }
    if ((self->m_thinkEnable != 0) && (self->m_actionDone != 0) && (self->m_nextState == -1)) {
        if ((self->m_condFlags[21] != 0) && (pigCheckPcState4(self) != 0)) {
            self->m_nextState = 0x15;
        }
        if ((self->m_condFlags[20] != 0) && (pigCheckLegLost(self) != 0)) {
            self->m_nextState = 0x14;
        }
        if ((self->m_condFlags[19] != 0) && (pigCheckArmLost(self) != 0)) {
            self->m_nextState = 0x13;
        }
        if ((self->m_condFlags[18] != 0) && (pigCheckNoHead(self) != 0)) {
            self->m_nextState = 0x12;
        }
        if ((self->m_condFlags[17] != 0) && (pigCheckNoArms(self) != 0)) {
            self->m_nextState = 0x11;
        }
        if ((self->m_condFlags[16] != 0) && (pigCheckNoLegs(self) != 0)) {
            self->m_nextState = 0x10;
        }
        if ((self->m_condFlags[15] != 0) && (pigCheckHpHalf(self) != 0)) {
            self->m_nextState = 0xF;
        }
        if ((self->m_condFlags[14] != 0) && (pigCheckHpQuarter(self) != 0)) {
            self->m_nextState = 0xE;
        }
        if ((self->m_condFlags[13] != 0) && (pigCheckPcHeld(self) != 0)) {
            self->m_nextState = 0xD;
        }
        int result = pigCheckNear(self);
        int next;
        if (self->m_isNear != 0) {
            next = result;
            self->m_isNear = next;
            if ((result & 0xFF) == 0) {
                if (self->m_condFlags[6] != 0) {
                    int next = brainPeek(self->m_brain, 6);
                    int blocked;
                    if (next == 0xB && self->m_hasWeapon == 0) {
                        blocked = 1;
                    } else if (next == 0xC && self->m_hasLimb == 0) {
                        blocked = 1;
                    } else {
                        blocked = 0;
                    }
                    if (blocked == 0) {
                        self->m_nextState = 6;
                    }
                }
            } else {
                if ((self->m_condFlags[12] != 0) && (pigCheckPcOrDogNear(self) != 0)) {
                    self->m_nextState = 0xC;
                }
                if ((self->m_condFlags[11] != 0) && (pigCheckNearPc(self) != 0)) {
                    self->m_nextState = 0xB;
                }
                if ((self->m_condFlags[10] != 0) && (pigCheckPcState7(self) != 0)) {
                    self->m_nextState = 0xA;
                }
                if ((self->m_condFlags[9] != 0) && (pigCheckPcState2(self) != 0)) {
                    self->m_nextState = 9;
                }
                if ((self->m_condFlags[8] != 0) && (pigCheckPcAiming(self) != 0)) {
                    self->m_nextState = 8;
                }
                if (self->m_condFlags[7] != 0) {
                    if (pigCheckPcState1(self) != 0) {
                        self->m_nextState = 7;
                    }
                }
            }
        } else {
            self->m_isNear = result;
            if ((result & 0xFF) != 0 && self->m_condFlags[5] != 0) {
                next = brainPeek(self->m_brain, 5);
                int blocked;
                if (next == 0xB && self->m_hasWeapon == 0) {
                    blocked = 1;
                } else if (next == 0xC && self->m_hasLimb == 0) {
                    blocked = 1;
                } else {
                    blocked = 0;
                }
                if (blocked == 0) {
                    self->m_nextState = 5;
                }
            }
        }
        if ((self->m_condFlags[4] != 0) && (self->m_flags30 & 1)) {
            int targetState = brainPeek(self->m_brain, 4);
            int blocked;
            if ((targetState == 0xB) && (self->m_hasWeapon == 0)) {
                blocked = 1;
            } else if ((targetState == 0xC) && (self->m_hasLimb == 0)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 4;
            }
        }
        if ((self->m_condFlags[3] != 0) && (self->m_flags30 & 8)) {
            int targetState = brainPeek(self->m_brain, 3);
            int blocked;
            if ((targetState == 0xB) && (self->m_hasWeapon == 0)) {
                blocked = 1;
            } else {
                if ((targetState == 0xC) && (self->m_hasLimb == 0)) {
                    blocked = 1;
                } else {
                    blocked = 0;
                }
            }
            if (blocked == 0) {
                self->m_nextState = 3;
            }
        }
        if ((self->m_condFlags[2] != 0) && (self->m_flags30 & 4)) {
            int targetState = brainPeek(self->m_brain, 2);
            int blocked;
            if ((targetState == 0xB) && (self->m_hasWeapon == 0)) {
                blocked = 1;
            } else if ((targetState == 0xC) && (self->m_hasLimb == 0)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 2;
            }
        }
        if ((self->m_condFlags[1] != 0) && (pigCheckStare(self) != 0)) {
            self->m_nextState = 1;
        }
    }
}

void PigMain::updateState()
{
    PigMain *self = this;
    int flags;
    int next;
    int res;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 4;
        self->m_brain->m_state = 4;
        self->m_stateChanged = 1;
        self->m_flags30 = 0;
    } else {
        next = self->m_nextState;
        if (next != -1) {
            self->m_flags30 = 0;
            res = brainTake(self->m_brain, next);
            self->m_unk265 = 0;
            self->m_unk264 = 0;
            self->m_isNear = 0;
            if (res != 0) {
                self->m_curState = res;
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

void PigMain::execState()
{
    PigMain *self = this;
    EmyOut *curOut;
    EmyVtblEntry *vt;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exit;
        ((void (*)(void *))vt->m_pfn)((char *)curOut + vt->m_delta);
        vt = (EmyVtblEntry *)&((EmyMainVtbl *)self->m_vtbl)->m_vfunc2;
        ((void (*)(void *))vt->m_pfn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (EmyVtblEntry *)&((EmyOutVtbl *)curOut->m_vtbl)->m_exec;
    self->m_nextState = ((int (*)(void *))vt->m_pfn)((char *)curOut + vt->m_delta);
}

int PigMain::enterState()
{
    PigMain *self = this;
    int v;
    EmyOut *obj;
    EmyVtblEntry *vt;
    register const _tagEnemyTransition *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 0x11) {
                obj = self->m_outs[v];
                self->m_curOut = obj;
                vt = (EmyVtblEntry *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
                ((void (*)(void *))vt->m_pfn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    tbl = self->m_stateTable;
    count = tbl->m_count;
    v2 = self->m_curState;
    base = tbl->m_table + (v2 * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int pigIsInPcArea(PigMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int pigCheckStare(PigMain *self)
{
    if (PigCheckBlocked(self, 1) == 0) {
        return emyCheckStare(self);
    }
    return 0;
}

// D_002F0D68..D_002F0D88: the end of unk/GotMain's .rodata now (config/splits_manual.tsv)

static inline int PigHasBit0(ACHRstat *s)
{
    int v = s->m_damageFlg[0] & 1;
    return v != 0;
}

extern "C" int pigCheckNear(PigMain *self)
{
    if (pigIsInPcArea(self) == 0) {
        return 0;
    }
    float dist;
    int mode;
    int one = 1;
    if (!PigHasBit0((ACHRstat *)self->m_objStat) && one != self->m_curState) {
        achrGetValue(static_cast<ACHRstat *>(self->m_objStat), 0x5F, &dist);
        mode = 1;
    } else {
        switch (D_006E9840.getPcState()) {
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
    }
    int pcOid = D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0;
    int r1 = emyIsNearAhead(dist, 3.1415926218032837f, mode, pcOid, (ACHRstat *)self->m_objStat);
    int dogOid = D_007812C0.m_dog ? D_007812C0.m_dog->m_oid : 0;
    int r2 = emyIsNearAhead(dist, 3.1415926218032837f, mode, dogOid, (ACHRstat *)self->m_objStat);
    return (r1 != 0) | (r2 != 0);
}

extern "C" int pigCheckPcState1(PigMain *self)
{
    if (PigCheckBlocked(self, 7) == 0) {
        return emyIsPcState1(self);
    }
    return 0;
}

extern "C" int pigCheckPcAiming(PigMain *self)
{
    if (PigCheckBlocked(self, 8) == 0) {
        return emyIsPcAimingAhead(self);
    }
    return 0;
}

extern "C" int pigCheckPcState2(PigMain *self)
{
    if (PigCheckBlocked(self, 9) == 0) {
        return emyIsPcState2(self);
    }
    return 0;
}

extern "C" int pigCheckPcState7(PigMain *self)
{
    if (PigCheckBlocked(self, 0xA) == 0) {
        return emyIsPcState7(self);
    }
    return 0;
}

extern "C" int pigCheckNearPc(PigMain *self)
{
    if (PigCheckBlocked(self, 0xB) == 0) {
        return emyIsNearPc(self);
    }
    return 0;
}

extern "C" int pigCheckPcOrDogNear(PigMain *self)
{
    if (PigCheckBlocked(self, 0xC) == 0) {
        return self->isPlayerOrDogNear();
    }
    return 0;
}

extern "C" int pigCheckPcHeld(PigMain *self)
{
    if (PigCheckBlocked(self, 0xD) == 0) {
        return emyIsPcHeld(self);
    }
    return 0;
}

extern "C" int pigCheckHpQuarter(PigMain *self)
{
    if (PigCheckBlocked(self, 0xE) == 0) {
        return self->isHpBelowQuarter();
    }
    return 0;
}

extern "C" int pigCheckHpHalf(PigMain *self)
{
    if (PigCheckBlocked(self, 0xF) == 0) {
        return self->isHpBelowHalf();
    }
    return 0;
}

extern "C" int pigCheckNoLegs(PigMain *self)
{
    if (PigCheckBlocked(self, 0x10) != 0) {
        return 0;
    }
    int f = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (f & 8) {
        if (f & 0x10) {
            return 1;
        }
    }
    return 0;
}

extern "C" int pigCheckNoArms(PigMain *self)
{
    if (PigCheckBlocked(self, 0x11) != 0) {
        return 0;
    }
    int f = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (f & 2) {
        if (f & 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int pigCheckNoHead(PigMain *self)
{
    if (PigCheckBlocked(self, 0x12) != 0) {
        return 0;
    }
    return ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;
}

extern "C" int pigCheckArmLost(PigMain *self)
{
    if (PigCheckBlocked(self, 0x13) != 0) {
        return 0;
    }
    int f = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (!(f & 2)) {
        if (!(f & 4)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int pigCheckLegLost(PigMain *self)
{
    if (PigCheckBlocked(self, 0x14) != 0) {
        return 0;
    }
    int f = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (!(f & 8)) {
        if (!(f & 0x10)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int pigCheckPcState4(PigMain *self)
{
    if (PigCheckBlocked(self, 0x15) == 0) {
        return emyIsPcState4(self);
    }
    return 0;
}

extern "C" int pigFindWeapon(ObjStat *obj)
{
    GamVec3 origin __attribute__((aligned(16)));
    GamVec3 bestDelta __attribute__((aligned(16)));
    GamVec3 delta __attribute__((aligned(16)));
    GamDynPool<ObjStat *> list(0x40);
    int result = 0;
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;

    register float range PS2_REG("$f20") = 700.0f;
    objGetPos(obj, &origin.x);
    register GamList<ObjStat *> *candidates PS2_REG("$6") = &list;
    register GamVec3 *center PS2_REG("$5") = &origin;
    register GamMan *game PS2_REG("$4") = &D_007812C0;
    register float queryRange PS2_REG("$f12") = range;
    gamListFchrNear(game, center, candidates, 5, 0x800000U, 0x04000000U, queryRange);
    bestDelta.z = range;
    bestDelta.x = range;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        int oid = (*it)->m_oid;
        if (oid == 0 || gamCheckObjFlag(&D_007812C0, oid, 1)) {
            continue;
        }
        if (emyManIsItemTaken(&D_007B2140, oid) != 0) {
            continue;
        }

        fchrGetPos(*it, &delta.x);
        delta.x -= origin.x;
        delta.z -= origin.z;
        float bx = bestDelta.x < 0.0f ? -bestDelta.x : bestDelta.x;
        float dx = delta.x < 0.0f ? -delta.x : delta.x;
        float dz = delta.z;
        float distance = dz < 0.0f ? dx - dz : dx + dz;
        float bz = bestDelta.z;
        if (distance < (bz < 0.0f ? bx - bz : bx + bz)) {
            if (emyHasPath(&origin.x, &delta.x) != 0) {
                result = oid;
                bestDelta.x = delta.x;
                bestDelta.z = delta.z;
            }
        }
    }
    return result;
}

extern "C" int pigFindLimb(ACHRstat *stat)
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
    int result = 0;
    gamListFchrNear(&D_007812C0, &origin, &list, 5, 0, 0, 700.0f);
    float bestX = bestZ;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        lookup.oid = (*it)->getOID();
        if (lookup.oid == 0 || emyManIsItemTaken(&D_007B2140, lookup.oid) != 0) {
            continue;
        }
        int uid = (*it)->getUID();
        if (uid == 0xBD3 && stat->hasDamageFlag(1)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x4F, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x50, &lookup.secondUid);
        } else if (uid == 0xBD7 && stat->hasDamageFlag(2)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x51, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x52, &lookup.secondUid);
        } else if (uid == 0xBD5 && stat->hasDamageFlag(4)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x53, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x54, &lookup.secondUid);
        } else if (uid == 0xBD6 && stat->hasDamageFlag(8)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x55, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x56, &lookup.secondUid);
        } else if (uid == 0xBD4 && stat->hasDamageFlag(0x10)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x57, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x58, &lookup.secondUid);
        } else {
            continue;
        }
        if (lookup.firstUid == uid || lookup.secondUid == uid) {
            fchrGetPos(*it, &position.x);
            if (emyHasPath(&origin.x, &position.x) != 0) {
                float dx = position.x - origin.x;
                float dz = position.z - origin.z;
                dx *= dx;
                dz *= dz;
                if (dx + dz < bestX + bestZ) {
                    result = lookup.oid;
                    bestX = dx;
                    bestZ = dz;
                }
            }
        }
    }
    return result;
}

void PigOutParts::enter()
{
    PigOutParts *self = this;
  ACHRstat *stat = (ACHRstat *) self->m_objStat;
  int motion;
  if (stat->m_damageFlg[0] & 8)
  {
    if (((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 0x10)
    {
      motion = 0xA;
      goto done;
    }
  }
  if (!(((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 8))
  {
    if ((((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 0x10) == 0)
    {
      motion = 0x14;
      goto done;
    }
  }
  motion = 1;
  done:
  self->m_step = 0;

  emyPlayMotion(self, motion, 0);
}

int PigOutParts::exec()
{
    return -1;
}

void PigOutParts::exit()
{
    emyOutReset(this);
}

void PigOutTackle::enter()
{
    PigOutTackle *self = this;
    emyOutPickNearer(self, 0x64);
    self->m_hitPc = 0;
    self->m_hitDog = 0;
    emyOutMoveTo(self, self->m_targetOid, 300.0f);
    self->m_step = 0;
}

static inline int PigAnimDone(EmyOut *self)
{
    int ret = gamIsMotionDone(&D_007812C0, self->m_id);
    if (ret != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return ret;
}

static inline unsigned int pigOidOf(ObjStat *theObj)
{
    return theObj ? theObj->m_oid : 0;
}
static inline void pigHit(PigOutTackle *self, unsigned int target, int *flag)
{
    if (emyWeaponHits(self->m_id, 1, target, 50.0f)) {
        *flag = 1;
        emyOutPlaySound(self, 0);
        damageHit(0xB, self->m_id, 0, 0, 0x18, target, 0);
    }
}
class TskEnemyMove;
extern "C" int PigOutTackle__vfunc_03(PigOutTackle *self)
{
    int state = self->m_step;
    int result = -1;
    unsigned int target;
    switch (state) {
    case 0: {
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            int arrived = self->m_moveResult;
            if (arrived == 1) {
                emyPlayMotion(self, 0x4D, 0);
                int sound = emyOutPlaySound(self, 0xB);
                self->m_step = arrived;
                self->m_voiceHandle = sound;
            } else {
                return 0x17;
            }
        }
        break;
    }
    case 1: {
        if (PigAnimDone(self)) {
            emyPlayMotion(self, 0x4C, 0x100);
            if (utlRandRange(0, 0x63) < 0x46) {
                self->m_timer = 0x1C;
            } else {
                self->m_timer = 0x2A;
            }
            GamMan *game = &D_007812C0;
            gamClearObjFlag(game, self->m_id, 0x40);
            gamSetObjFlag(game, self->m_id, 0x10000000);
            gamSetObjFlag(game, self->m_id, 0x400);
            gamSetObjFlag(game, self->m_id, 0x04000000);
            self->m_step = 2;
        }
        break;
    }
    case 2: {
        if (--self->m_timer == 0) {
            GamMan *game = &D_007812C0;
            gamSetObjFlag(game, self->m_id, 0x40);
            gamClearObjFlag(game, self->m_id, 0x10000000);
            gamClearObjFlag(game, self->m_id, 0x400);
            gamClearObjFlag(game, self->m_id, 0x04000000);
            emyPlayMotion(self, 0x4E, 0);
            self->m_step = 3;
        } else {
            if (!self->m_hitPc) {
                if (D_006E9840.getPcState() != 9) {
                    unsigned int pc = D_007A3350 ? D_007A3350->m_oid : 0;
                    target = pc;
                    if (emyWeaponHits(self->m_id, 1, target, 50.0f)) {
                        self->m_hitPc = 1;
                        emyOutPlaySound(self, 0);
                        damageHit(0xB, self->m_id, 0, 0, 0x18, target, 0);
                    }
                }
            }
            if (!self->m_hitDog) {
                if (D_006E9840.getBwnState() != 0xA && D_006E9840.getBwnState() != 0xD) {
                    target = 0;
                    if (D_007A3354 != 0) {
                        target = D_007A3354->m_oid;
                    }
                    if (emyWeaponHits(self->m_id, 1, target, 50.0f)) {
                        self->m_hitDog = 1;
                        emyOutPlaySound(self, 0);
                        damageHit(0xB, self->m_id, 0, 0, 0x18, target, 0);
                    }
                }
            }
        }
        break;
    }
    case 3: {
        int done = PigAnimDone(self);
        result = done ? 0x16 : result;
        break;
    }
    default:
        break;
    }
    return result;
}

void PigOutTackle::exit()
{
    emyOutReset(this);
}

void PigOutTest::enter()
{
    PigOutTest *self = this;
    self->m_step = 0;
}

int PigOutTest::exec()
{
    PigOutTest *self = this;
    switch (self->m_step) {
    case 0:
        emyPlayMotion(self, 0x36, 0);
        self->m_step = 1;
        break;
    case 1:
        if (PigAnimDone(self) != 0) {
            emyPlayMotion(self, 0x36, 0);
            self->m_step = 1;
        }
        break;
    case 2:
        if (PigAnimDone(self) != 0) {
            emyPlayMotion(self, 0x34, 0);
            self->m_step = 3;
        }
        break;
    case 3:
        if (PigAnimDone(self) != 0) {
            emyPlayMotion(self, 0x30, 0);
            self->m_step = 1;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0DD8);
INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0DE8);
INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0DF8);
INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0E08);
