#include "include_asm.h"
#include "unk/GotMain.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "unk/001D1BEC.h"
#include "unk/00166AD0.h"

STATIC_ASSERT(sizeof(GotMain) == 0x270, GotMain_size);

extern int _vt$7GotMain;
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
extern int _vt$10DwfOutFort;
extern int _vt$14DwfOutIrritate;
extern int _vt$11GotOutParts;
extern int _vt$10GotOutTest;

extern "C" int emyManIsItemTaken(EmyManager *, int);

extern "C" int utlRandRange(int, int);
extern "C" int gotCheckStare(GotMain *);
extern "C" int gotCheckNear(GotMain *);
extern "C" int gotCheckPcState1(GotMain *);
extern "C" int gotCheckPcAiming(GotMain *);
extern "C" int gotCheckPcState2(GotMain *);
extern "C" int gotCheckPcState7(GotMain *);
extern "C" int gotCheckNearPc(GotMain *);
extern "C" int gotCheckPcOrDogNear(GotMain *);
extern "C" int gotCheckPcHeld(GotMain *);
extern "C" int gotCheckHpQuarter(GotMain *);
extern "C" int gotCheckHpHalf(GotMain *);
extern "C" int gotCheckNoLegs(GotMain *);
extern "C" int gotCheckNoArms(GotMain *);
extern "C" int gotCheckNoHead(GotMain *);
extern "C" int gotCheckArmLost(GotMain *);
extern "C" int gotCheckLegLost(GotMain *);
extern "C" int gotCheckPcState4(GotMain *);
extern "C" int gotFindWeapon(ACHRstat *);
extern "C" int gotFindLimb(ACHRstat *);

extern int D_007A3208;

inline GotOutTest::GotOutTest(GotMain *owner)
{
    __6EmyOutiPvP7EmyMain(this, owner->m_id, owner->m_objStat, owner);
    m_vtbl = &_vt$10GotOutTest;
}

static inline int GotCheckBlocked(GotMain *self, int idx)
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

extern "C" void gotMainInit(GotMain *self)
{
    EmyOut *out;
    register int eight PS2_REG("$11") = 8;
    register int nine PS2_REG("$12") = 9;
    register int ten PS2_REG("$3") = 10;
    register int two PS2_REG("$8") = 2;
    register int mode46 PS2_REG("$9") = 46;
    register int mode36 PS2_REG("$10") = 36;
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
    self->m_stateModes[13] = eight;
    self->m_stateModes[14] = nine;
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
    self->m_stateFlags[5] = one;
    self->m_stateFlags[14] = one;
    self->m_isNear = 0;
    self->m_unk264 = 0;
    self->m_stateFlags[1] = 0;
    self->m_stateFlags[8] = 0;
    self->m_stateFlags[9] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[6] = 0;
    self->m_stateFlags[13] = 0;
    self->m_stateFlags[15] = 0;

    out = static_cast<EmyOut *>(operator new(0x38));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15DwfOutDisappear;
    self->m_outs[1] = out;

    out = static_cast<EmyOut *>(operator new(0x38));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAppear;
    self->m_outs[2] = out;

    out = static_cast<EmyOut *>(operator new(0x84));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13DwfOutAtkNear;
    self->m_outs[3] = out;

    out = static_cast<EmyOut *>(operator new(0x40));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutDead;
    self->m_outs[4] = out;

    out = static_cast<EmyOut *>(operator new(0x48));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutStared;
    self->m_outs[5] = out;

    out = static_cast<EmyOut *>(operator new(0x40));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9DwfOutWin;
    self->m_outs[6] = out;

    out = static_cast<EmyOut *>(operator new(0x38));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11DwfOutSerch;
    self->m_outs[7] = out;

    out = static_cast<EmyOut *>(operator new(0x50));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWalk;
    self->m_outs[8] = out;

    out = static_cast<EmyOut *>(operator new(0x38));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWait;
    self->m_outs[9] = out;

    out = static_cast<EmyOut *>(operator new(0x40));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAtkFar;
    self->m_outs[10] = out;

    out = static_cast<EmyOut *>(operator new(0x40));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutPickup;
    self->m_outs[11] = out;

    out = static_cast<EmyOut *>(operator new(0x68));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutFort;
    self->m_outs[13] = out;

    out = static_cast<EmyOut *>(operator new(0x44));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$14DwfOutIrritate;
    self->m_outs[14] = out;

    out = static_cast<EmyOut *>(operator new(0x3C));
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11GotOutParts;
    self->m_outs[12] = out;

    self->m_outs[15] = new GotOutTest(self);

    self->m_hasWeapon = gotFindWeapon(static_cast<ACHRstat *>(self->m_objStat));
    self->m_hasLimb = gotFindLimb(static_cast<ACHRstat *>(self->m_objStat));
    self->m_variant = utlRandRange(0, 2);
}

GotMain::~GotMain()
{
    m_vtbl = &_vt$7GotMain;
}

extern "C" void think__7GotMain(GotMain *self)
{
    if (D_007A3208 & 0x40000) {
        self->m_hasWeapon = gotFindWeapon(static_cast<ACHRstat *>(self->m_objStat));
        self->m_hasLimb = gotFindLimb(static_cast<ACHRstat *>(self->m_objStat));
    }
    if (self->m_thinkEnable != 0 && self->m_actionDone != 0 && self->m_nextState == -1) {
        if (self->m_condFlags[21] != 0 && gotCheckPcState4(self) != 0) {
            self->m_nextState = 21;
        }
        if (self->m_condFlags[20] != 0 && gotCheckLegLost(self) != 0) {
            self->m_nextState = 20;
        }
        if (self->m_condFlags[19] != 0 && gotCheckArmLost(self) != 0) {
            self->m_nextState = 19;
        }
        if (self->m_condFlags[18] != 0 && gotCheckNoHead(self) != 0) {
            self->m_nextState = 18;
        }
        if (self->m_condFlags[17] != 0 && gotCheckNoArms(self) != 0) {
            self->m_nextState = 17;
        }
        if (self->m_condFlags[16] != 0 && gotCheckNoLegs(self) != 0) {
            self->m_nextState = 16;
        }
        if (self->m_condFlags[15] != 0 && gotCheckHpHalf(self) != 0) {
            self->m_nextState = 15;
        }
        if (self->m_condFlags[14] != 0 && gotCheckHpQuarter(self) != 0) {
            self->m_nextState = 14;
        }
        if (self->m_condFlags[13] != 0 && gotCheckPcHeld(self) != 0) {
            self->m_nextState = 13;
        }
        int nearResult = gotCheckNear(self);
        int next;
        if (self->m_isNear != 0) {
            next = nearResult;
            self->m_isNear = next;
            if ((nearResult & 0xFF) == 0) {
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
                if (self->m_condFlags[12] != 0 && gotCheckPcOrDogNear(self) != 0) {
                    self->m_nextState = 12;
                }
                if (self->m_condFlags[11] != 0 && gotCheckNearPc(self) != 0) {
                    self->m_nextState = 11;
                }
                if (self->m_condFlags[10] != 0 && gotCheckPcState7(self) != 0) {
                    self->m_nextState = 10;
                }
                if (self->m_condFlags[9] != 0 && gotCheckPcState2(self) != 0) {
                    self->m_nextState = 9;
                }
                if (self->m_condFlags[8] != 0 && gotCheckPcAiming(self) != 0) {
                    self->m_nextState = 8;
                }
                if (self->m_condFlags[7] != 0) {
                    if (gotCheckPcState1(self) != 0) {
                        self->m_nextState = 7;
                    }
                }
            }
        } else {
            self->m_isNear = nearResult;
            if ((nearResult & 0xFF) != 0 && self->m_condFlags[5] != 0) {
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
        if (self->m_condFlags[4] != 0 && (self->m_flags30 & 1)) {
            int next = brainPeek(self->m_brain, 4);
            int blocked;
            if (next == 0xB && self->m_hasWeapon == 0) {
                blocked = 1;
            } else if (next == 0xC && self->m_hasLimb == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 4;
            }
        }
        if (self->m_condFlags[3] != 0 && (self->m_flags30 & 8)) {
            int next = brainPeek(self->m_brain, 3);
            int blocked;
            if (next == 0xB && self->m_hasWeapon == 0) {
                blocked = 1;
            } else if (next == 0xC && self->m_hasLimb == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 3;
            }
        }
        if (self->m_condFlags[2] != 0 && (self->m_flags30 & 4)) {
            int next = brainPeek(self->m_brain, 2);
            int blocked;
            if (next == 0xB && self->m_hasWeapon == 0) {
                blocked = 1;
            } else if (next == 0xC && self->m_hasLimb == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 2;
            }
        }
        if (self->m_condFlags[1] != 0 && gotCheckStare(self) != 0) {
            self->m_nextState = 1;
        }
    }
}

void GotMain::updateState()
{
    GotMain *self = this;
    int flags;
    int next;
    int takenState;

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
            takenState = brainTake(self->m_brain, next);
            self->m_unk264 = 0;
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
    }
    self->m_flags30 = 0;
}

void GotMain::execState()
{
    GotMain *self = this;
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

int GotMain::enterState()
{
    GotMain *self = this;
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
            if (curState < 0x10) {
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

extern "C" int gotIsInPcArea(GotMain *self)
{
    return emyIsInPcArea(self);
}

extern "C" int gotCheckStare(GotMain *self)
{
    if (GotCheckBlocked(self, 1) == 0) {
        return emyCheckStare(self);
    }
    return 0;
}

// D_002F0D08..D_002F0D18: the end of unk/FshMain's .rodata now (config/splits_manual.tsv)

extern "C" int gotCheckNear(GotMain *self)
{
    if (gotIsInPcArea(self) == 0) {
        return 0;
    }
    float dist;
    int mode;
    int oid;
    int nearPc;
    int nearDog;
    if (!((ACHRstat *)self->m_objStat)->hasDamageFlag(1) && self->m_curState != 1) {
        achrGetValue((ACHRstat *)self->m_objStat, 0x5F, &dist);
        mode = 1;
    } else {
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
    }
    if (g_gamMan.m_pc != 0) {
        oid = g_gamMan.m_pc->m_oid;
    } else {
        oid = 0;
    }
    nearPc = emyIsNearAhead(dist, 3.1415926218032837f, mode, oid, (ACHRstat *)self->m_objStat);
    if (g_gamMan.m_dog != 0) {
        oid = g_gamMan.m_dog->m_oid;
    } else {
        oid = 0;
    }
    nearDog = emyIsNearAhead(dist, 3.1415926218032837f, mode, oid, (ACHRstat *)self->m_objStat);
    return (nearPc != 0) | (nearDog != 0);
}

extern "C" int gotCheckPcState1(GotMain *self)
{
    if (GotCheckBlocked(self, 7) == 0) {
        return emyIsPcState1(self);
    }
    return 0;
}

extern "C" int gotCheckPcAiming(GotMain *self)
{
    if (GotCheckBlocked(self, 8) == 0) {
        return emyIsPcAimingAhead(self);
    }
    return 0;
}

extern "C" int gotCheckPcState2(GotMain *self)
{
    if (GotCheckBlocked(self, 9) == 0) {
        return emyIsPcState2(self);
    }
    return 0;
}

extern "C" int gotCheckPcState7(GotMain *self)
{
    if (GotCheckBlocked(self, 0xA) == 0) {
        return emyIsPcState7(self);
    }
    return 0;
}

extern "C" int gotCheckNearPc(GotMain *self)
{
    if (GotCheckBlocked(self, 0xB) == 0) {
        return emyIsNearPc(self);
    }
    return 0;
}

extern "C" int gotCheckPcOrDogNear(GotMain *self)
{
    if (GotCheckBlocked(self, 0xC) == 0) {
        return self->isPlayerOrDogNear();
    }
    return 0;
}

extern "C" int gotCheckPcHeld(GotMain *self)
{
    if (GotCheckBlocked(self, 0xD) == 0) {
        return emyIsPcHeld(self);
    }
    return 0;
}

extern "C" int gotCheckHpQuarter(GotMain *self)
{
    if (GotCheckBlocked(self, 0xE) == 0) {
        return self->isHpBelowQuarter();
    }
    return 0;
}

extern "C" int gotCheckHpHalf(GotMain *self)
{
    if (GotCheckBlocked(self, 0xF) == 0) {
        return self->isHpBelowHalf();
    }
    return 0;
}

extern "C" int gotCheckNoLegs(GotMain *self)
{
    if (GotCheckBlocked(self, 0x10) != 0) {
        return 0;
    }
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (dmgFlg & 8) {
        if (dmgFlg & 0x10) {
            return 1;
        }
    }
    return 0;
}

extern "C" int gotCheckNoArms(GotMain *self)
{
    if (GotCheckBlocked(self, 0x11) != 0) {
        return 0;
    }
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (dmgFlg & 2) {
        if (dmgFlg & 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int gotCheckNoHead(GotMain *self)
{
    if (GotCheckBlocked(self, 0x12) != 0) {
        return 0;
    }
    return ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;
}

extern "C" int gotCheckArmLost(GotMain *self)
{
    if (GotCheckBlocked(self, 0x13) != 0) {
        return 0;
    }
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (!(dmgFlg & 2)) {
        if (!(dmgFlg & 4)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int gotCheckLegLost(GotMain *self)
{
    if (GotCheckBlocked(self, 0x14) != 0) {
        return 0;
    }
    int dmgFlg = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    if (!(dmgFlg & 8)) {
        if (!(dmgFlg & 0x10)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int gotCheckPcState4(GotMain *self)
{
    if (GotCheckBlocked(self, 0x15) == 0) {
        return emyIsPcState4(self);
    }
    return 0;
}

extern "C" int gotFindWeapon(ACHRstat *stat)
{
    float selfPos[4];
    float bestDelta[4];
    float pos[4];
    GamDynPool<ObjStat *> list(0x40);
    int bestOid = 0;
    float range = 700.0f;
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;

    objGetPos(reinterpret_cast<ObjStat *>(stat), selfPos);
    {
        register GamMan *game PS2_REG("$4") = &g_gamMan;
        register float queryRange PS2_REG("$f12") = range;
        gamListFchrNear(game, reinterpret_cast<GamVec3 *>(selfPos), &list, 5, 0x800000U, 0x04000000U, queryRange);
    }
    bestDelta[2] = range;
    bestDelta[0] = range;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        int oid = (*it)->m_oid;
        if (oid == 0) {
            continue;
        }
        if (emyManIsItemTaken(&g_emyManager, oid) != 0) {
            continue;
        }
        if (gamGetUid(&g_gamMan, oid) == 0xA2E) {
            int dmgFlg = stat->m_damageFlg[0];
            if (!(dmgFlg & 2)) {
                if (!(dmgFlg & 4)) {
                    continue;
                }
            }
        }
        fchrGetPos(*it, pos);
        pos[0] -= selfPos[0];
        pos[2] -= selfPos[2];
        float bestAbsX = bestDelta[0] < 0.0f ? -bestDelta[0] : bestDelta[0];
        float absX = pos[0] < 0.0f ? -pos[0] : pos[0];
        float candZ = pos[2];
        float candDist = (candZ < 0.0f) ? (absX - candZ) : (absX + candZ);
        float bestZ = bestDelta[2];
        if (candDist < ((bestZ < 0.0f) ? (bestAbsX - bestZ) : (bestAbsX + bestZ))) {
            if (emyHasPath(selfPos, pos) != 0) {
                bestOid = oid;
                bestDelta[0] = pos[0];
                bestDelta[2] = pos[2];
            }
        }
    }
    return bestOid;
}

extern "C" int gotFindLimb(ACHRstat *stat)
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

    achrGetValue((ACHRstat *)stat, 0x67, &lookup.oid);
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
        if (uid == 0xBCE && stat->hasDamageFlag(1)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x4F, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x50, &lookup.secondUid);
        } else if (uid == 0xBD2 && stat->hasDamageFlag(2)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x51, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x52, &lookup.secondUid);
        } else if (uid == 0xBD0 && stat->hasDamageFlag(4)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x53, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x54, &lookup.secondUid);
        } else if (uid == 0xBD1 && stat->hasDamageFlag(8)) {
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, stat->getUID(), 0x55, &lookup.firstUid);
            unqGetValue(unq, stat->getUID(), 0x56, &lookup.secondUid);
        } else if (uid == 0xBCF && stat->hasDamageFlag(0x10)) {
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

void GotOutParts::enter()
{
    GotOutParts *self = this;
    unsigned short anim;
    ACHRstat *stat = (ACHRstat *)self->m_objStat;

    int& cached1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
    unsigned int cached = cached1;
    if ((cached & 8) != 0 && (stat->m_damageFlg[0] & 0x10) != 0) {
        anim = 0xA;
    } else if ((((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 8) != 0 || (stat->m_damageFlg[0] & 0x10) != 0) {
        anim = 1;
    } else {
        int itemOid;
        achrGetValue((ACHRstat *)stat, 0x67, &itemOid);
        if (gamGetUid(&g_gamMan, itemOid) == 0xA2E)
        {
            anim = 0x4F;
        }
        else
        {
            anim = 0x14;
        }
    }
    emyPlayMotionWithItem(self, anim, 0);
    self->m_step = 0;
}

int GotOutParts::exec()
{
    return -1;
}

void GotOutParts::exit()
{
    emyOutReset(this);
}

void GotOutTest::enter()
{
    GotOutTest *self = this;
    self->m_step = 0;
}

static inline int GotAnimDone(EmyOut *self)
{
    int done = gamIsMotionDone(&g_gamMan, self->m_id);
    if (done != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}

int GotOutTest::exec()
{
    GotOutTest *self = this;
    switch (self->m_step) {
    case 0:
        emyPlayMotionWithItem(self, 0x36, 0);
        self->m_step = 1;
        break;
    case 1:
        if (GotAnimDone(self) != 0) {
            emyPlayMotionWithItem(self, 0x36, 0);
            self->m_step = 1;
        }
        break;
    case 2:
        if (GotAnimDone(self) != 0) {
            emyPlayMotionWithItem(self, 0x34, 0);
            self->m_step = 3;
        }
        break;
    case 3:
        if (GotAnimDone(self) != 0) {
            emyPlayMotionWithItem(self, 0x30, 0);
            self->m_step = 1;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/GotMain", D_002F0D68);
INCLUDE_RODATA("asm/nonmatchings/unk/GotMain", D_002F0D78);
INCLUDE_RODATA("asm/nonmatchings/unk/GotMain", D_002F0D88);
