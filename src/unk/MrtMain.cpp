#include "include_asm.h"
#include "mag/magsystem.h"
#include "unk/MrtMain.h"
#include "unk/00166AD0.h"
#include "unk/TskMsgMan.h"

extern "C" void mrtMainInit(MrtMain *self)
{
    self->m_stateModes[0] = 1;
    self->m_stateModes[1] = 1;
    self->m_stateModes[3] = 7;
    self->m_stateModes[7] = 7;
    self->m_stateModes[2] = 3;
    self->m_canSee = 0;

    EmyOut *o1 = (EmyOut *)::operator new(sizeof(MrtOutSerch));
    __6EmyOutiPvP7EmyMain(o1, self->m_id, self->m_objStat, self);
    o1->m_vtbl = &_vt$11MrtOutSerch;
    self->m_outs[2] = o1;

    EmyOut *o2 = (EmyOut *)::operator new(sizeof(MrtOutSerch));
    __6EmyOutiPvP7EmyMain(o2, self->m_id, self->m_objStat, self);
    o2->m_vtbl = &_vt$11MrtOutSerch;
    self->m_outs[3] = o2;

    EmyOut *o3 = (EmyOut *)::operator new(sizeof(MrtOutAtk));
    __6EmyOutiPvP7EmyMain(o3, self->m_id, self->m_objStat, self);
    o3->m_vtbl = &_vt$9MrtOutAtk;
    self->m_outs[4] = o3;

    EmyOut *o4 = (EmyOut *)::operator new(sizeof(MrtOutWin));
    __6EmyOutiPvP7EmyMain(o4, self->m_id, self->m_objStat, self);
    o4->m_vtbl = &_vt$9MrtOutWin;
    self->m_outs[1] = o4;

    self->m_canSee = 0;
    self->m_unk238 = 0;
}

MrtMain::~MrtMain()
{
    m_vtbl = &_vt$7MrtMain;
}

extern "C" void think__7MrtMain(MrtMain *self)
{
    if (self->m_thinkEnable == 0) {
        return;
    }
    if (self->m_actionDone == 0) {
        return;
    }
    if (self->m_nextState != -1) {
        return;
    }

    if (self->m_stateActive[4] != 0) {
        if (func_0014D320(self) != 0) {
            self->m_nextState = 4;
        }
    }
    if (self->m_stateActive[5] != 0) {
        if (mrtCheckPcState1(self) != 0) {
            self->m_nextState = 5;
        }
    }
    if (self->m_stateActive[6] != 0) {
        if (mrtCheckPcAiming(self) != 0) {
            self->m_nextState = 6;
        }
    }
    if (self->m_stateActive[7] != 0) {
        if (mrtCheckPcState7(self) != 0) {
            self->m_nextState = 7;
        }
    }
    if (self->m_stateActive[3] != 0) {
        if (mrtCheckPadTriangle(self) != 0) {
            self->m_nextState = 3;
        }
    }
    if (mrtCheckPadTriangle(self) == 1) {
        self->m_nextState = 3;
        return;
    }

    int see = mrtCheckNear(self);
    if (self->m_canSee != 0) {
        if ((unsigned char)(self->m_canSee = see) == 0) {
            if (self->m_stateActive[4] != 0) {
                self->m_nextState = 4;
            }
            return;
        }
        if (self->m_stateActive[4] != 0) {
            if (func_0014D320(self) != 0) {
                self->m_nextState = 4;
            }
        }
        if (self->m_stateActive[5] != 0) {
            if (mrtCheckPcState1(self) != 0) {
                self->m_nextState = 5;
            }
        }
        if (self->m_stateActive[6] != 0) {
            if (mrtCheckPcAiming(self) != 0) {
                self->m_nextState = 6;
            }
        }
        if (self->m_stateActive[7] != 0) {
            if (mrtCheckPcState7(self) != 0) {
                self->m_nextState = 7;
            }
        }
        if (self->m_stateActive[3] != 0) {
            if (mrtCheckPadTriangle(self) != 0) {
                self->m_nextState = 3;
            }
        }
    } else {
        if ((unsigned char)(self->m_canSee = see) != 0) {
            if (self->m_stateActive[2] != 0) {
                self->m_nextState = 2;
            }
        }
    }
}

extern "C" void MrtMain__vfunc_05(MrtMain *self)
{
    self->m_stateChanged = 0;
    if (self->m_flags30 & 2) {
        self->m_flags30 = 0;
        self->m_stateChanged = 1;
    } else {
        int next = self->m_nextState;
        if (next != -1) {
            self->m_flags30 = 0;
            int st = brainTake(self->m_brain, next);
            if (st >= 6) {
                goto zero;
            }
            if (st < 0) {
zero:
                st = 0;
            }
            if (st != 0) {
                self->m_curState = st;
                self->m_stateChanged = 1;
                self->m_canSee = 0;
            }
        }
    }
}

void MrtMain::execState()
{
    MrtMain *self = this;
    if (self->m_stateChanged != 0) {
        ((EmyOutVCall *)self->m_curOut)->exit();
        ((EmyMainVCall *)self)->stateChanged();
    }
    self->m_nextState = ((EmyOutVCall *)self->m_curOut)->exec();
}

int MrtMain::enterState()
{
    MrtMain *self = this;
    int v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 5) {
                EmyOut *obj = self->m_outs[v];
                self->m_curOut = obj;
                EmyVtblEntry *vt = (EmyVtblEntry *)obj->m_vtbl + 2;
                ((void (*)(char *))vt->m_pfn)((char *)obj + vt->m_delta);
            }
        }
    }
    int i = 0;
    register const _tagEnemyTransition *e8 PS2_REG("$3") = self->m_stateTable;
    int count = e8->m_count;
    register int v2 PS2_REG("$2") = self->m_curState;
    register signed char *base PS2_REG("$7") = e8->m_table + (v2 * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_stateActive[i] = 1;
        } else {
            self->m_stateActive[i] = 0;
        }
    }
    return 0;
}

extern "C" bool mrtCheckPadTriangle(MrtMain *)
{
    bool cond = (g_magSystem.m_pad[0].m_trigger & (1 << BEDPAD_BIT_TRIANGLE)) != 0;
    if (cond)
    {
        return true;
    }
    return false;
}

extern "C" int func_0014D320(MrtMain *)
{
    return 0;
}

extern "C" int mrtCheckPcState1(MrtMain *self)
{
    return emyIsPcState1(self);
}

extern "C" int mrtCheckPcAiming(MrtMain *self)
{
    return emyIsPcAimingAhead(self);
}

extern "C" int mrtCheckPcState7(MrtMain *self)
{
    return emyIsPcState7(self);
}

extern "C" int func_0014D364()
{
    return 0;
}

extern "C" int func_0014D36C()
{
    return 0;
}

extern "C" int func_0014D374()
{
    return 0;
}

extern "C" int func_0014D37C()
{
    return 0;
}

extern "C" int mrtCheckNear(MrtMain *self)
{
    int target = 0;
    if (g_gamMan.m_pc != 0) {
        target = g_gamMan.m_pc->m_oid;
    }
    return emyIsNearAhead(10.0f, 6.283185124397278f, 1, target, (ACHRstat *)self->m_objStat);
}

void MrtOutYyy::enter()
{
    EmyOut *self = this;
    emyPickTarget(self, 0x64);
    self->m_step = 0;
}

int MrtOutYyy::exec()
{
    return -1;
}

void MrtOutYyy::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

void MrtOutSerch::enter()
{
    EmyOut *self = this;
    switch (self->m_owner->m_curState) {
    case 2:
        emyPickTarget(self, 0);
        emyOutMoveTo(self, self->m_targetOid, 10.0f);
        break;
    case 3:
        emyPickTarget(self, 0x64);
        emyOutMoveTo(self, self->m_targetOid, 10.0f);
        break;
    }
}

int MrtOutSerch::exec()
{
    EmyOut *self = this;
    int ret = -1;
    switch (self->m_owner->m_curState) {
    case 2:
        ret = mrtSerchCheckReach(self);
        break;
    case 3:
        ret = mrtSerchCheckReach2(self);
        break;
    }
    return ret;
}

void MrtOutSerch::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

extern "C" int mrtSerchCheckReach(EmyOut *self)
{
    int ret = -1;
    switch (emyOutCheckReach(self, self->m_targetOid, 0, 100.0f, 3.1415926218032837f)) {
    case 0:
        break;
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 0;
        break;
    }
    return ret;
}

extern "C" int mrtSerchCheckReach2(EmyOut *self)
{
    int ret = -1;
    switch (emyOutCheckReach(self, self->m_targetOid, 0, 100.0f, 3.1415926218032837f)) {
    case 0:
        break;
    case 1:
        ret = 1;
        break;
    case 2:
        ret = 0;
        break;
    }
    return ret;
}

void MrtOutAtk::enter()
{
    MrtOutAtk *self = this;
    emyPickTarget(self, 0x64);
    self->m_hitPc = 0;
    self->m_hitDog = 0;
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF750);

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF760);

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF770);

static inline int chkMotionEnd(MrtOutAtk *self)
{
    int r = gamIsMotionDone(&g_gamMan, self->m_id);
    if (r != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline int chkMoveEnd(MrtOutAtk *self)
{
    int r = taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_objStat)->m_moveTaskID);
    int done = 0;
    if (r == 0) {
        done = 1;
        self->m_owner->m_actionDone = done;
    }
    return done;
}

int MrtOutAtk::exec()
{
    MrtOutAtk *self = this;
    int ret = -1;
    int *moveTaskId = &((ACHRstat *)self->m_objStat)->m_moveTaskID;
    int chrNo = gamGetChrID(&g_gamMan, self->m_id);

    switch (self->m_step) {
    case 0: {
        int r = emyOutCheckReach(self, self->m_targetOid, 1, 200.0f, 0.39269906282424927f);
        if (r != 0) {
            if (r == 1) {
                if (self->m_targetKind == 0) {
                    GamMan *gm = &g_gamMan;
                    objGetPos(gm->m_pc, self->m_targetPos);
                } else {
                    GamMan *gm = &g_gamMan;
                    objGetPos(gm->m_dog, self->m_targetPos);
                }
                float myPos[4];
                objGetPos((ACHRstat *)self->m_objStat, myPos);
                float ang = atan2f(self->m_targetPos[0] - myPos[0], self->m_targetPos[2] - myPos[2]);
                float myRot[4];
                objGetRot((ACHRstat *)self->m_objStat, myRot);
                ang -= myRot[1];
                if (ang < -3.14159265358979323846) {
                    ang += 6.28318530717958647692;
                }
                if (ang > 3.14159265358979323846) {
                    ang -= 6.28318530717958647692;
                }
                void *task = ::operator new(0x80);
                chrRotCtor(task, self->m_id, 0x10, -1, ang, 32769.0f, 1.0f, 1, 1);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, 0, 1);
                MagSystem *sys = &g_magSystem;
                scenePlayMotion(&sys->m_scene, chrNo, 0xB, 0, 0, self->m_id, 0.016666694f);
                self->m_step = 1;
            } else {
                return 0;
            }
        }
        break;
    }
    case 1:
        if (gamIsTurnDone(&g_gamMan, self->m_id) != 0) {
            MagSystem *sys = &g_magSystem;
            if (sceneGetMotionNo(&sys->m_scene, chrNo) != 0xB) {
                if (taskIsAlive(&g_gamTaskMan, *moveTaskId) != 0) {
                    taskKill(&g_gamTaskMan, *moveTaskId);
                    *moveTaskId = -1;
                }
                TskMoveTypeGen *task = new TskMoveTypeGen(self->m_id, 0xD, (int)self->m_targetPos, 7, 1.0f, 0.016666666f);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, moveTaskId, 0x11);
                self->m_step = 2;
            }
        }
        break;
    case 2:
        if (chkMoveEnd(self) == 0) {
            if (self->m_hitPc == 0) {
                ACHRstat *pc = g_gamMan.getPCPtr();
                register int pcOid PS2_REG("$5") = pc ? pc->getOID() : 0;
                int oid = pcOid;
                if (objIsNear(self->m_id, pcOid, 50.0f) != 0) {
                    self->m_hitPc = 1;
                    sndPlaySe(&g_sndMan, 0x30);
                    damageHit(0xB, self->m_id, 0, 0, 0x18, oid, 0);
                }
            }
            if (self->m_hitDog == 0) {
                ACHRstat *dog = g_gamMan.getDogPtr();
                int oid = dog ? dog->getOID() : 0;
                if (objIsNear(self->m_id, oid, 50.0f) != 0) {
                    self->m_hitDog = 1;
                    sndPlaySe(&g_sndMan, 0x19);
                    damageHit(0xB, self->m_id, 0, 0, 0x18, oid, 0);
                }
            }
        } else {
            emyPlayMotion(self, 0x14, 0);
            self->m_step = 3;
        }
        break;
    case 3:
        if (chkMotionEnd(self) != 0) {
            emyPlayMotion(self, 0x17, 0);
            self->m_step = 4;
        }
        break;
    case 4:
        if (chkMotionEnd(self) != 0) {
            emyPlayMotion(self, 0x16, 0);
            self->m_step = 5;
        }
        break;
    case 5:
        if (chkMotionEnd(self) != 0) {
            ret = 1;
        }
        break;
    }

    return ret;
}

void MrtOutAtk::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

void MrtOutWin::enter()
{
    MrtOutWin *self = this;
    self->m_stopDist = utlRandFloat(100.0f, 200.0f);
    emyOutMoveTo(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int MrtOutWin::exec()
{
    MrtOutWin *self = this;
    if ((self->m_step == 0) && (emyOutCheckReach(self, self->m_targetOid, 1, self->m_stopDist, 0.7853981405496597f) != 0)) {
        emyPlayMotion(self, 0x15, 0x100);
        self->m_step = 1;
    }
    return -1;
}

void MrtOutWin::exit()
{
    EmyOut *self = this;
    emyOutReset(self);
}

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7B8);
INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7C8);
INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7D8);
INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7E8);
