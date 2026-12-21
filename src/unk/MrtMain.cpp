#include "include_asm.h"
#include "unk/MrtMain.h"
#include "unk/00166AD0.h"

extern "C" void func_0014CDE4(MrtMain *self)
{
    ((int *)self->m_padEC)[0] = 1;
    ((int *)self->m_padEC)[1] = 1;
    ((int *)self->m_padEC)[3] = 7;
    ((int *)self->m_padEC)[7] = 7;
    ((int *)self->m_padEC)[2] = 3;
    self->m_unk204 = 0;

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

    self->m_unk204 = 0;
    self->m_unk238 = 0;
}

MrtMain::~MrtMain()
{
    m_vtbl = &_vt$7MrtMain;
    _$_7EmyMain(this, 0);
}

extern "C" void MrtMain__vfunc_04(MrtMain *self)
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
        if (func_0014D328(self) != 0) {
            self->m_nextState = 5;
        }
    }
    if (self->m_stateActive[6] != 0) {
        if (func_0014D33C(self) != 0) {
            self->m_nextState = 6;
        }
    }
    if (self->m_stateActive[7] != 0) {
        if (func_0014D350(self) != 0) {
            self->m_nextState = 7;
        }
    }
    if (self->m_stateActive[3] != 0) {
        if (func_0014D308(self) != 0) {
            self->m_nextState = 3;
        }
    }
    if (func_0014D308(self) == 1) {
        self->m_nextState = 3;
        return;
    }

    int see = func_0014D384(self);
    if (self->m_unk204 != 0) {
        if ((unsigned char)(self->m_unk204 = see) == 0) {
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
            if (func_0014D328(self) != 0) {
                self->m_nextState = 5;
            }
        }
        if (self->m_stateActive[6] != 0) {
            if (func_0014D33C(self) != 0) {
                self->m_nextState = 6;
            }
        }
        if (self->m_stateActive[7] != 0) {
            if (func_0014D350(self) != 0) {
                self->m_nextState = 7;
            }
        }
        if (self->m_stateActive[3] != 0) {
            if (func_0014D308(self) != 0) {
                self->m_nextState = 3;
            }
        }
    } else {
        if ((unsigned char)(self->m_unk204 = see) != 0) {
            if (self->m_stateActive[2] != 0) {
                self->m_nextState = 2;
            }
        }
    }
}

#ifdef NON_MATCHING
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
            int st = func_0016968C(self->m_brain, next);
            if (st >= 6) {
                st = 0;
            } else if (st < 0) {
                st = 0;
            }
            if (st != 0) {
                self->m_curState = st;
                self->m_stateChanged = 1;
                self->m_unk204 = 0;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/MrtMain", MrtMain__vfunc_05);
#endif

void MrtMain::execState()
{
    MrtMain *self = this;
    if (self->m_stateChanged != 0) {
        ((MrtOutVtbl4 *)self->m_curOut)->v4();
        ((MrtMainVtbl2 *)self)->v2();
    }
    self->m_nextState = ((MrtOutVtbl3 *)self->m_curOut)->v3();
}

int MrtMain::enterState()
{
    MrtMain *self = this;
    int v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 5) {
                EmyOut *obj = ((EmyOut **)self->m_outs)[v];
                self->m_curOut = obj;
                MrtVtblEntry *vt = (MrtVtblEntry *)obj->m_vtbl + 2;
                ((void (*)(char *))vt->m_fn)((char *)obj + vt->m_delta);
            }
        }
    }
    int i = 0;
    register MrtStateTable *e8 PS2_REG("$3") = (MrtStateTable *)self->m_stateTable;
    int count = e8->m_count;
    register int v2 PS2_REG("$2") = self->m_curState;
    register signed char *base PS2_REG("$7") = e8->m_matrix + (v2 * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_stateActive[i] = 1;
        } else {
            self->m_stateActive[i] = 0;
        }
    }
    return 0;
}

extern "C" bool func_0014D308(MrtMain *)
{
    bool cond = D_006E98FA.m_b12 != 0;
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

extern "C" int func_0014D328(MrtMain *self)
{
    return func_00165A68(self);
}

extern "C" int func_0014D33C(MrtMain *self)
{
    return func_00165AA8(self);
}

extern "C" int func_0014D350(MrtMain *self)
{
    return func_00165D7C(self);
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

extern "C" int func_0014D384(MrtMain *self)
{
    int target = 0;
    if (D_007A3350 != 0) {
        target = D_007A3350->m_oid;
    }
    return func_00169BAC(10.0f, 6.283185124397278f, 1, target, (ACHRstat *)self->m_objStat);
}

void MrtOutYyy::enter()
{
    EmyOut *self = this;
    func_00166DA4(self, 0x64);
    self->m_step = 0;
}

int MrtOutYyy::exec()
{
    return -1;
}

void MrtOutYyy::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
}

int MrtOutSerch::enter()
{
    EmyOut *self = this;
    switch (self->m_owner->m_curState) {
    case 2:
        func_00166DA4(self, 0);
        return func_00166F50(self, self->m_targetOid, 10.0f);
    case 3:
        func_00166DA4(self, 0x64);
        return func_00166F50(self, self->m_targetOid, 10.0f);
    }
}

int MrtOutSerch::exec()
{
    EmyOut *self = this;
    int ret = -1;
    switch (self->m_owner->m_curState) {
    case 2:
        ret = func_0014D51C(self);
        break;
    case 3:
        ret = func_0014D598(self);
        break;
    }
    return ret;
}

void MrtOutSerch::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
}

extern "C" int func_0014D51C(EmyOut *self)
{
    int ret = -1;
    switch (func_001679B4(self, self->m_targetOid, 0, 100.0f, 3.1415926218032837f)) {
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

extern "C" int func_0014D598(EmyOut *self)
{
    int ret = -1;
    switch (func_001679B4(self, self->m_targetOid, 0, 100.0f, 3.1415926218032837f)) {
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
    func_00166DA4(self, 0x64);
    self->m_unk38 = 0;
    self->m_unk3C = 0;
    func_00166F50(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF750);

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF760);

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF770);

static inline int chkMotionEnd(MrtOutAtk *self)
{
    int r = func_001D19A8(&D_007812C0, self->m_id);
    if (r != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline int chkMoveEnd(MrtOutAtk *self)
{
    int r = func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_moveTaskID);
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
    int chrNo = func_001CBE38(&D_007812C0, self->m_id);

    switch (self->m_step) {
    case 0: {
        int r = func_001679B4(self, self->m_targetOid, 1, 200.0f, 0.39269906282424927f);
        if (r != 0) {
            if (r == 1) {
                if (self->m_targetKind == 0) {
                    GamMan *gm = &D_007812C0;
                    func_001D890C(gm->m_pc, self->m_unk40);
                } else {
                    GamMan *gm = &D_007812C0;
                    func_001D890C(gm->m_dog, self->m_unk40);
                }
                float myPos[4];
                func_001D890C((ACHRstat *)self->m_objStat, myPos);
                float ang = func_0026CB00(self->m_unk40[0] - myPos[0], self->m_unk40[2] - myPos[2]);
                float myRot[4];
                func_001D8964((ACHRstat *)self->m_objStat, myRot);
                ang -= myRot[1];
                if (ang < -3.14159265358979323846) {
                    ang += 6.28318530717958647692;
                }
                if (ang > 3.14159265358979323846) {
                    ang -= 6.28318530717958647692;
                }
                void *task = ::operator new(0x80);
                func_001F0434(task, self->m_id, 0x10, -1, ang, 32769.0f, 1.0f, 1, 1);
                func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, 0, 1);
                MagSystem *sys = &D_006E9840;
                func_00133144(&sys->m_scene, chrNo, 0xB, 0, 0, self->m_id, 0.016666694f);
                self->m_step = 1;
            } else {
                return 0;
            }
        }
        break;
    }
    case 1:
        if (func_001D19F8(&D_007812C0, self->m_id) != 0) {
            MagSystem *sys = &D_006E9840;
            if (func_001330F4(&sys->m_scene, chrNo) != 0xB) {
                if (func_001E7D7C(&D_007A3D80, *moveTaskId) != 0) {
                    func_001E7724(&D_007A3D80, *moveTaskId);
                    *moveTaskId = -1;
                }
                void *task = ::operator new(0xC0);
                func_001E9A3C(task, self->m_id, 0xD, self->m_unk40, 7, 1.0f, 0.016666666f);
                func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, moveTaskId, 0x11);
                self->m_step = 2;
            }
        }
        break;
    case 2:
        if (chkMoveEnd(self) == 0) {
            if (self->m_unk38 == 0) {
                ACHRstat *pc = D_007812C0.getPCPtr();
                register int pcOid PS2_REG("$5") = pc ? pc->getOID() : 0;
                int oid = pcOid;
                if (func_001F5350(self->m_id, pcOid, 50.0f) != 0) {
                    self->m_unk38 = 1;
                    func_0017F8FC(&D_007B2580, 0x30);
                    func_001FAC60(0xB, self->m_id, 0, 0, 0x18, oid, 0);
                }
            }
            if (self->m_unk3C == 0) {
                ACHRstat *dog = D_007812C0.getDogPtr();
                int oid = dog ? dog->getOID() : 0;
                if (func_001F5350(self->m_id, oid, 50.0f) != 0) {
                    self->m_unk3C = 1;
                    func_0017F8FC(&D_007B2580, 0x19);
                    func_001FAC60(0xB, self->m_id, 0, 0, 0x18, oid, 0);
                }
            }
        } else {
            func_001680A0(self, 0x14, 0);
            self->m_step = 3;
        }
        break;
    case 3:
        if (chkMotionEnd(self) != 0) {
            func_001680A0(self, 0x17, 0);
            self->m_step = 4;
        }
        break;
    case 4:
        if (chkMotionEnd(self) != 0) {
            func_001680A0(self, 0x16, 0);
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
    func_00166AD0(self);
}

void MrtOutWin::enter()
{
    MrtOutWin *self = this;
    self->m_unk38 = func_001044B8(100.0f, 200.0f);
    func_00166F50(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int MrtOutWin::exec()
{
    MrtOutWin *self = this;
    if ((self->m_step == 0) && (func_001679B4(self, self->m_targetOid, 1, self->m_unk38, 0.7853981405496597f) != 0)) {
        func_001680A0(self, 0x15, 0x100);
        self->m_step = 1;
    }
    return -1;
}

void MrtOutWin::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
}

INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7B8);
INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7C8);
INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7D8);
INCLUDE_RODATA("asm/nonmatchings/unk/MrtMain", D_002EF7E8);
