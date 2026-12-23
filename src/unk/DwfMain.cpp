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
    int m_unk40;                        // +0x40
    int m_hitCount;                     // +0x44
    int m_maxHits;                      // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50: frames of the grab's motion
    int m_grabSide;                     // +0x54: 0 from the front, 1 from behind
    int m_grabNode;                     // +0x58: the target's model node held
    int m_unk5C;                        // +0x5C
    int m_unk60;                        // +0x60
    int m_unk64;                        // +0x64
    float m_range;                      // +0x68
    unsigned char m_pad6C[0x10];        // +0x6C
    int m_unk7C;                        // +0x7C
    int m_unk80;                        // +0x80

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

extern float D_002F0FC0[];
extern float D_002F0FD0[];
extern float D_002F0FE0[];
extern float D_002F0FF0[];
extern const int D_002F1000[];
extern const int D_002F1010[];
extern const int D_002F0F10[];
extern const int D_002F0F20[];
struct EmyOutView;
extern GamTaskMan D_007A3D80;
extern int D_007A3208;

extern "C" int func_0010423C(int, int);
extern "C" int func_00104394(int, int, int);
extern "C" float func_001044B8(float, float);
extern "C" int func_00118FEC__9MagSystem(void *);
extern "C" int func_0015DAA8(ObjStat *);
extern "C" int func_0015DD74(ACHRstat *);
extern "C" void func_0015EAA8(DwfOutWalk *, int);
extern "C" int func_0015F37C(DwfOutAtkNear *);
extern "C" int func_0015F744(DwfOutAtkNear *);
extern "C" int func_0015F8AC(DwfOutAtkNear *);
extern "C" int func_0015FEE8(DwfOutAtkNear *);
extern "C" int func_0015FF54(DwfOutAtkNear *);
extern "C" int func_001636E4(EmyManager *, int);
extern "C" int func_001637CC(EmyManager *, int);
extern "C" void func_00163700(EmyManager *, int, int);
extern "C" void func_00163720(EmyManager *, int);
extern "C" float func_00167E38(EmyOut *);
extern "C" void func_001D8A8C(ObjStat *, float *);
extern const int D_002F1020[];
extern const float D_002F1030[];
extern const int D_002F1040[];

extern "C" int func_00166F50(EmyOut *, int, float);
extern "C" float func_001D7DE4(GamMan *, float *);
extern "C" void func_001DA740(ACHRstat *, int, void *);
extern "C" void func_001DB520(FCHRstat *, int, void *);

extern "C" int func_0015CE88(DwfMain *self);
extern "C" int func_0015CF30(DwfMain *self);
extern "C" int func_0015D08C(DwfMain *self);
extern "C" int func_0015D134(DwfMain *self);
extern "C" int func_0015D1DC(DwfMain *self);
extern "C" int func_0015D284(DwfMain *self);
extern "C" int func_0015D32C(DwfMain *self);
extern "C" int func_0015D3E0(DwfMain *self);
extern "C" int func_0015D488(DwfMain *self);
extern "C" int func_0015D530(DwfMain *self);
extern "C" int func_0015D5D8(DwfMain *self);
extern "C" int func_0015D680(DwfMain *self);
extern "C" int func_0015D738(DwfMain *self);
extern "C" int func_0015D7F0(DwfMain *self);
extern "C" int func_0015D890(DwfMain *self);
extern "C" int func_0015D948(DwfMain *self);
extern "C" int func_0015DA00(DwfMain *self);

static inline int DwfAnimDone(GamMan *world, EmyOut *obj)
{
    int r = func_001D19A8(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

DwfMain::~DwfMain()
{
    m_vtbl = &_vt$7DwfMain;
}

extern "C" void func_0015C304(DwfMain *self)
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
    self->m_unk266 = 0;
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

    func_001DA228((ACHRstat *)self->m_objStat, 0x18, &stack);
    {
        void *actor = self->m_objStat;
        stack.sp4 = one;
        func_001DA740((ACHRstat *)actor, 0x18, &stack);
    }
    self->m_variant = func_0010423C(0, 2);
    self->m_unk07 = func_0010423C(0, 3);
    self->m_unk26C = func_0015DAA8((ObjStat *)self->m_objStat);
    self->m_unk270 = func_0015DD74((ACHRstat *)self->m_objStat);
}

extern "C" void think__7DwfMain(DwfMain *self)
{
    int temp_v0_2;
    int temp_v0_3;
    int temp_v0_4;
    int temp_v0_5;
    int temp_v0_6;
    int temp_v1_2;
    int temp_v1_3;
    int temp_v1_4;
    int temp_v1_5;
    int temp_v1_6;
    int var_a0;
    int var_a0_2;
    int var_a0_3;
    int var_a0_4;
    int var_a0_5;
    int temp_v1;

    if (D_007A3208 & 0x40000) {
        self->m_unk26C = func_0015DAA8((ObjStat *)self->m_objStat);
        self->m_unk270 = func_0015DD74((ACHRstat *)self->m_objStat);
    }
    if ((self->m_thinkEnable != 0) && (self->m_actionDone != 0) && (self->m_nextState == -1)) {
        if ((self->m_condFlags[21] != 0) && (func_0015DA00(self) != 0)) {
            self->m_nextState = 0x15;
        }
        if ((self->m_condFlags[20] != 0) && (func_0015D948(self) != 0)) {
            self->m_nextState = 0x14;
        }
        if ((self->m_condFlags[19] != 0) && (func_0015D890(self) != 0)) {
            self->m_nextState = 0x13;
        }
        if ((self->m_condFlags[18] != 0) && (func_0015D7F0(self) != 0)) {
            self->m_nextState = 0x12;
        }
        if ((self->m_condFlags[17] != 0) && (func_0015D738(self) != 0)) {
            self->m_nextState = 0x11;
        }
        if ((self->m_condFlags[16] != 0) && (func_0015D680(self) != 0)) {
            self->m_nextState = 0x10;
        }
        if ((self->m_condFlags[15] != 0) && (func_0015D5D8(self) != 0)) {
            self->m_nextState = 0xF;
        }
        if ((self->m_condFlags[14] != 0) && (func_0015D530(self) != 0)) {
            self->m_nextState = 0xE;
        }
        if ((self->m_condFlags[13] != 0) && (func_0015D488(self) != 0)) {
            self->m_nextState = 0xD;
        }
        temp_v1 = func_0015CF30(self);
        if (self->m_unk266 != 0) {
            temp_v0_3 = temp_v1;
            self->m_unk266 = temp_v0_3;
            if ((temp_v1 & 0xFF) == 0) {
                if (self->m_condFlags[6] != 0) {
                    temp_v0_2 = func_001696FC(self->m_brain, 6);
                    if ((temp_v0_2 == 0xB) && (self->m_unk26C == 0)) {
                        var_a0 = 1;
                    } else if ((temp_v0_2 == 0xC) && (self->m_unk270 == 0)) {
                        var_a0 = 1;
                    } else if (temp_v0_2 == 0xE) {
                        var_a0 = 0;
                        temp_v1_2 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                        if (temp_v1_2 & 8) {
                            var_a0 = 1;
                            if (!(temp_v1_2 & 0x10)) {
                                var_a0 = 0;
                            }
                        }
                    } else {
                        var_a0 = 0;
                    }
                    if (var_a0 == 0) {
                        self->m_nextState = 6;
                    }
                }
            } else {
                if ((self->m_condFlags[12] != 0) && (func_0015D3E0(self) != 0)) {
                    self->m_nextState = 0xC;
                }
                if ((self->m_condFlags[11] != 0) && (func_0015D32C(self) != 0)) {
                    self->m_nextState = 0xB;
                }
                if ((self->m_condFlags[10] != 0) && (func_0015D284(self) != 0)) {
                    self->m_nextState = 0xA;
                }
                if ((self->m_condFlags[9] != 0) && (func_0015D1DC(self) != 0)) {
                    self->m_nextState = 9;
                }
                if ((self->m_condFlags[8] != 0) && (func_0015D134(self) != 0)) {
                    self->m_nextState = 8;
                }
                if (self->m_condFlags[7] != 0) {
                    if (func_0015D08C(self) != 0) {
                        self->m_nextState = 7;
                    }
                }
            }
        } else {
            self->m_unk266 = temp_v1;
            if (((temp_v1 & 0xFF) != 0) && (self->m_condFlags[5] != 0)) {
                temp_v0_3 = func_001696FC(self->m_brain, 5);
                if ((temp_v0_3 == 0xB) && (self->m_unk26C == 0)) {
                    var_a0_2 = 1;
                } else if ((temp_v0_3 == 0xC) && (self->m_unk270 == 0)) {
                    var_a0_2 = 1;
                } else if (temp_v0_3 == 0xE) {
                    var_a0_2 = 0;
                    temp_v1_3 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                    if (temp_v1_3 & 8) {
                        var_a0_2 = 1;
                        if (!(temp_v1_3 & 0x10)) {
                            var_a0_2 = 0;
                        }
                    }
                } else {
                    var_a0_2 = 0;
                }
                if (var_a0_2 == 0) {
                    self->m_nextState = 5;
                }
            }
        }
        if ((self->m_condFlags[4] != 0) && (self->m_flags30 & 1)) {
            temp_v0_4 = func_001696FC(self->m_brain, 4);
            if ((temp_v0_4 == 0xB) && (self->m_unk26C == 0)) {
                var_a0_3 = 1;
            } else if ((temp_v0_4 == 0xC) && (self->m_unk270 == 0)) {
                var_a0_3 = 1;
            } else if (temp_v0_4 == 0xE) {
                var_a0_3 = 0;
                temp_v1_4 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                if (temp_v1_4 & 8) {
                    var_a0_3 = 1;
                    if (!(temp_v1_4 & 0x10)) {
                        var_a0_3 = 0;
                    }
                }
            } else {
                var_a0_3 = 0;
            }
            if (var_a0_3 == 0) {
                self->m_nextState = 4;
            }
        }
        if ((self->m_condFlags[3] != 0) && (self->m_flags30 & 8)) {
            temp_v0_5 = func_001696FC(self->m_brain, 3);
            if ((temp_v0_5 == 0xB) && (self->m_unk26C == 0)) {
                var_a0_4 = 1;
            } else {
                temp_v1_3 = temp_v0_5;
                if ((temp_v1_3 == 0xC) && (self->m_unk270 == 0)) {
                    var_a0_4 = 1;
                } else if (temp_v1_3 == 0xE) {
                    var_a0_4 = 0;
                    temp_v1_5 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                    if (temp_v1_5 & 8) {
                        var_a0_4 = 1;
                        if (!(temp_v1_5 & 0x10)) {
                            var_a0_4 = 0;
                        }
                    }
                } else {
                    var_a0_4 = 0;
                }
            }
            if (var_a0_4 == 0) {
                self->m_nextState = 3;
            }
        }
        if ((self->m_condFlags[2] != 0) && (self->m_flags30 & 4)) {
            temp_v0_6 = func_001696FC(self->m_brain, 2);
            if ((temp_v0_6 == 0xB) && (self->m_unk26C == 0)) {
                var_a0_5 = 1;
            } else if ((temp_v0_6 == 0xC) && (self->m_unk270 == 0)) {
                var_a0_5 = 1;
            } else if (temp_v0_6 == 0xE) {
                var_a0_5 = 0;
                temp_v1_6 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
                if (temp_v1_6 & 8) {
                    var_a0_5 = 1;
                    if (!(temp_v1_6 & 0x10)) {
                        var_a0_5 = 0;
                    }
                }
            } else {
                var_a0_5 = 0;
            }
            if (var_a0_5 == 0) {
                self->m_nextState = 2;
            }
        }
        if ((self->m_condFlags[1] != 0) && (func_0015CE88(self) != 0)) {
            self->m_nextState = 1;
        }
    }
}

void DwfMain::updateState()
{
    DwfMain *self = this;
    int temp_a0;
    int temp_v0;
    int temp_v0_2;

    self->m_stateChanged = 0;
    temp_a0 = self->m_flags30;
    if (temp_a0 & 2) {
        self->m_curState = 4;
        self->m_brain->m_state = 4;
        self->m_stateChanged = 1;
    } else {
        temp_v0 = self->m_nextState;
        if (temp_v0 != -1) {
            temp_v0_2 = func_0016968C(self->m_brain, temp_v0);
            self->m_unk265 = 0;
            self->m_unk264 = 0;
            self->m_unk266 = 0;
            if (temp_v0_2 != 0) {
                self->m_curState = temp_v0_2;
                self->m_stateChanged = 1;
            } else {
                self->m_brain->m_state = self->m_curState;
            }
        } else if (temp_a0 & 1) {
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
    int v;
    EmyOut *obj;
    EmyMemFn *vt;
    register const _tagEnemyTransition *e8 PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 0x10) {
                obj = self->m_outs[v];
                self->m_curOut = obj;
                vt = (EmyMemFn *)&((EmyOutVtbl *)obj->m_vtbl)->m_enter;
                ((void (*)(char *))vt->m_pfn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    e8 = self->m_stateTable;
    count = e8->m_count;
    v2 = self->m_curState;
    base = e8->m_table + (v2 * count);
    for (; i < count; i++) {
        if (base[i] != 0) {
            self->m_condFlags[i] = 1;
        } else {
            self->m_condFlags[i] = 0;
        }
    }
    return 0;
}

extern "C" int func_0015CE74(DwfMain *self)
{
    return func_00165734(self);
}

extern "C" int func_0015CE88(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 1);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00165794(self);
}

// D_002F0DD8: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)
// D_002F0DE8: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)
// D_002F0DF8: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)
// D_002F0E08: the end of unk/PigMain's .rodata now (config/splits_manual.tsv)

static inline int DwfHasBit0(ACHRstat *s)
{
    int v = s->m_damageFlg[0] & 1;
    return v != 0;
}

static inline int DwfHasPartObj(const ACHRstat *s, int mask)
{
    return (s->m_damageFlg[0] & mask) != 0;
}

static inline int DwfHasItemA2E(int oid)
{
    return func_001CBEDC(&D_007812C0, oid) == 0xA2E;
}

extern "C" int func_0015CF30(DwfMain *self)
{
    float sp0;
    float maxDist;
    int mode;
    int targetId;

    func_001DA228((ACHRstat *)self->m_objStat, 0x5F, &sp0);
    if (((ACHRstat *)self->m_objStat)->hasDamageFlag(1) || self->m_curState == 1) {
        switch (D_006E9840.func_00118FEC()) {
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
        if (maxDist < sp0) {
            sp0 = maxDist;
        }
    } else {
        mode = 1;
    }
    if (D_007812C0.m_pc != 0) {
        targetId = D_007812C0.m_pc->m_oid;
    } else {
        targetId = 0;
    }
    int r1 = func_00169BAC(sp0, 3.1415926218032837f, mode, targetId, (ACHRstat *)self->m_objStat);
    if (D_007812C0.m_dog != 0) {
        targetId = D_007812C0.m_dog->m_oid;
    } else {
        targetId = 0;
    }
    int r2 = func_00169BAC(sp0, 3.1415926218032837f, mode, targetId, (ACHRstat *)self->m_objStat);
    return (r1 != 0) | (r2 != 0);
}

extern "C" int func_0015D08C(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 7);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00165A68(self);
}

extern "C" int func_0015D134(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 8);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00165AA8(self);
}

extern "C" int func_0015D1DC(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 9);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00165D38(self);
}

extern "C" int func_0015D284(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0xA);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00165D7C(self);
}

extern "C" int func_0015D32C(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;
    int k = 0xB;

    temp_v0 = func_001696FC(self->m_brain, k);
    if (temp_v0 == k && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00166004(self);
}

extern "C" int func_0015D3E0(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0xC);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return self->isPlayerOrDogNear();
}

extern "C" int func_0015D488(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 13);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00166128(self);
}

extern "C" int func_0015D530(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0xE);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return self->isHpBelowQuarter();
}

extern "C" int func_0015D5D8(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0xF);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return self->isHpBelowHalf();
}

extern "C" int func_0015D680(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0x10);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0 == 0) {
        ACHRstat *stat = (ACHRstat *)self->m_objStat;
        if (stat->hasDamageFlag(8) && stat->hasDamageFlag(0x10)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0015D738(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0x11);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0 == 0) {
        ACHRstat *stat = (ACHRstat *)self->m_objStat;
        if (stat->hasDamageFlag(2) && stat->hasDamageFlag(4)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0015D7F0(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;
    int var_v0;

    temp_v0 = func_001696FC(self->m_brain, 0x12);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    var_v0 = 0;
    if (var_a0 == 0) {
        var_v0 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 1;
    }
    return var_v0;
}

extern "C" int func_0015D890(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0x13);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0 == 0) {
        register ACHRstat *obj20 PS2_REG("$2") = (ACHRstat *)self->m_objStat;
        register int temp_v1_2 PS2_REG("$3") = obj20->m_damageFlg[0];
        if (!(temp_v1_2 & 2)) {
            if (!(temp_v1_2 & 4)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" int func_0015D948(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 0x14);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0 == 0) {
        register ACHRstat *obj20 PS2_REG("$2") = (ACHRstat *)self->m_objStat;
        register int temp_v1_2 PS2_REG("$3") = obj20->m_damageFlg[0];
        if (!(temp_v1_2 & 8)) {
            if (!(temp_v1_2 & 0x10)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" int func_0015DA00(DwfMain *self)
{
    int temp_v0;
    int temp_v1;
    int var_a0;

    temp_v0 = func_001696FC(self->m_brain, 21);
    if (temp_v0 == 0xB && self->m_unk26C == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xC && self->m_unk270 == 0) {
        var_a0 = 1;
    } else if (temp_v0 == 0xE) {
        var_a0 = 0;
        temp_v1 = ((ACHRstat *)self->m_objStat)->m_damageFlg[0];
        if (temp_v1 & 8) {
            var_a0 = 1;
            if (!(temp_v1 & 0x10)) {
                var_a0 = 0;
            }
        }
    } else {
        var_a0 = 0;
    }
    if (var_a0) {
        return 0;
    }
    return func_00166198(self);
}

extern "C" int func_0015DAA8(ObjStat *obj)
{
    GamVec3 origin __attribute__((aligned(16)));
    GamVec3 bestDelta __attribute__((aligned(16)));
    GamVec3 delta __attribute__((aligned(16)));
    GamDynPool<ObjStat *> list(0x40);
    int result = 0;
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;

    register float range PS2_REG("$f20") = 700.0f;
    func_001D890C(obj, &origin.x);
    register GamList<ObjStat *> *candidates PS2_REG("$6") = &list;
    register GamVec3 *center PS2_REG("$5") = &origin;
    register GamMan *game PS2_REG("$4") = &D_007812C0;
    register float queryRange PS2_REG("$f12") = range;
    func_001D35AC(game, center, candidates, 5, 0x800000U, 0x04000000U, queryRange);
    bestDelta.z = range;
    bestDelta.x = range;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        int oid = (*it)->m_oid;
        if (oid == 0 || func_001D1720(&D_007812C0, oid, 1)) {
            continue;
        }
        if (func_001637CC(&D_007B2140, oid) != 0) {
            continue;
        }

        func_001DB71C(*it, &delta.x);
        delta.x -= origin.x;
        delta.z -= origin.z;
        float bx = bestDelta.x < 0.0f ? -bestDelta.x : bestDelta.x;
        float dx = delta.x < 0.0f ? -delta.x : delta.x;
        float dz = delta.z;
        float distance = dz < 0.0f ? dx - dz : dx + dz;
        float bz = bestDelta.z;
        if (distance < (bz < 0.0f ? bx - bz : bx + bz)) {
            if (func_0016976C(&origin.x, &delta.x) != 0) {
                result = oid;
                bestDelta.x = delta.x;
                bestDelta.z = delta.z;
            }
        }
    }
    return result;
}

extern "C" int func_0015DD74(ACHRstat *stat)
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

    func_001DA228(stat, 0x67, &lookup.oid);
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
    func_001D890C(stat, &origin.x);
    int result = 0;
    func_001D35AC(&D_007812C0, &origin, &list, 5, 0, 0, 700.0f);
    float bestX = bestZ;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        lookup.oid = (*it)->getOID();
        if (lookup.oid == 0 || func_001637CC(&D_007B2140, lookup.oid) != 0) {
            continue;
        }
        int uid = (*it)->getUID();
        if (uid == 0xBBF && stat->hasDamageFlag(1)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            func_001DC48C(unq, stat->getUID(), 0x4F, &lookup.firstUid);
            func_001DC48C(unq, stat->getUID(), 0x50, &lookup.secondUid);
        } else if (uid == 0xBC3 && stat->hasDamageFlag(2)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            func_001DC48C(unq, stat->getUID(), 0x51, &lookup.firstUid);
            func_001DC48C(unq, stat->getUID(), 0x52, &lookup.secondUid);
        } else if (uid == 0xBC1 && stat->hasDamageFlag(4)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            func_001DC48C(unq, stat->getUID(), 0x53, &lookup.firstUid);
            func_001DC48C(unq, stat->getUID(), 0x54, &lookup.secondUid);
        } else if (uid == 0xBC2 && stat->hasDamageFlag(8)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            func_001DC48C(unq, stat->getUID(), 0x55, &lookup.firstUid);
            func_001DC48C(unq, stat->getUID(), 0x56, &lookup.secondUid);
        } else if (uid == 0xBC0 && stat->hasDamageFlag(0x10)) {
            GamUnqMan *unq = D_007812C0.getUnqMan();
            func_001DC48C(unq, stat->getUID(), 0x57, &lookup.firstUid);
            func_001DC48C(unq, stat->getUID(), 0x58, &lookup.secondUid);
        } else {
            continue;
        }
        if (lookup.firstUid == uid || lookup.secondUid == uid) {
            func_001DB71C(*it, &position.x);
            if (func_0016976C(&origin.x, &position.x) != 0) {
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

void DwfOutDisappear::enter()
{
    EmyOut *self = this;
    func_001D23F8(&D_007812C0, self->m_id, 1);
    func_001687BC(self, 0x1D, 0x100);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, self->m_id, 0x40);
    func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
    self->m_step = 0;
}

void DwfOutDisappear::exit()
{
    EmyOut *self = this;
    func_001D23F8(&D_007812C0, self->m_id, 0);
    self->m_owner->m_unk0C = 1;
    func_001D10D0(&D_007812C0, self->m_id, 0x40);
    func_001D1410(&D_007812C0, self->m_id, 0x10000000);
    func_001D1410(&D_007812C0, self->m_id, 0x400);
    func_00166AD0(self);
}

void DwfOutAppear::enter()
{
    EmyOut *self = this;
    ACHRstat *objStat;

    self->m_owner->m_unk0C = 0;
    objStat = (ACHRstat *)self->m_objStat;
    objStat->m_flg |= 0x400;
    self->m_step = 0;
}

int DwfOutAppear::exec()
{
    EmyOut *self = this;
    int ret = -1;

    switch (self->m_step) {
    case 0:
        func_001D23F8(&D_007812C0, self->m_id, 0);
        func_001D1410(&D_007812C0, self->m_id, 0x40);
        func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        func_001687BC(self, D_007B2294[self->m_owner->m_groupNo].m_anim, 0);
        self->m_step = 1;
        break;
    case 1:
        if (DwfAnimDone(&D_007812C0, self) != 0) {
            ret = 0x16;
            func_001D10D0(&D_007812C0, self->m_id, 0x40);
            func_001D1410(&D_007812C0, self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            self->m_owner->m_unk0C = 1;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x400;
            ((ACHRstat *)self->m_objStat)->m_flg &= ~0x2000;
        }
        break;
    }
    return ret;
}

void DwfOutWait::enter()
{
    EmyOut *self = this;
    if (((EmyMainVCall *)self->m_owner)->getType() == 2) {
        func_00168844(self);
    } else {
        func_001682B0(self);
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
        func_00168844(self);
    } else {
        func_001682B0(self);
    }
    func_00166DA4(self, 0x64);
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
        func_001DA228((ACHRstat *)self->m_objStat, 0x59, basePos);
        targetPos[0] = basePos[0] + (float)func_0010423C(-500, 500);
        {
            int rz = func_0010423C(-500, 500);
            targetPos[1] = basePos[1];
            targetPos[2] = basePos[2] + (float)rz;
        }
        targetPos[1] = func_001D7DE4(&D_007812C0, basePos);
        int ok;
        if (func_0016976C(basePos, targetPos) != 0) {
            func_00166B74(self, curPos);
            float dx = curPos[0] - targetPos[0];
            if ((dx < 0.0f ? -dx : dx) > 100.0f) {
                float dz = curPos[2] - targetPos[2];
                if ((dz < 0.0f ? -dz : dz) > 100.0f) {
                    ok = 1;
                } else {
                    ok = 0;
                }
            } else {
                ok = 0;
            }
        } else {
            ok = 0;
        }
        if (ok) {
            func_001670DC(self, targetPos, 0.0f);
            func_0015EAA8(self, 1);
        } else {
            if (self->m_type == 2) {
                func_00168844(self);
            } else {
                func_001682B0(self);
            }
            func_0015EAA8(self, 2);
        }
        break;
    }
    case 1:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            func_0015EAA8(self, 0);
            if (self->m_type == 2) {
                func_00168844(self);
            } else {
                func_001682B0(self);
            }
        }
        break;
    case 2:
        if (self->m_timer >= 20) {
            int r = func_0010423C(0, 99);
            if (r < 50) {
                func_0015EAA8(self, 0);
            } else if (r < 60) {
                int mot;
                if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                    DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                    mot = 0xA;
                } else {
                    if (self->m_type == 2) {
                        func_001DA228((ACHRstat *)self->m_objStat, 0x67, &held);
                        if (DwfHasItemA2E(held)) {
                            mot = 0x4F;
                            goto play2;
                        }
                    }
                    mot = 0x14;
                }
            play2:
                func_001687BC(self, mot, 0);
                func_0015EAA8(self, 3);
            } else {
                self->m_timer = 10;
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&D_007812C0, self)) {
            func_0015EAA8(self, 0);
            if (self->m_type == 2) {
                func_00168844(self);
            } else {
                func_001682B0(self);
            }
        }
        break;
    case 4:
        if (DwfAnimDone(&D_007812C0, self)) {
            int mot;
            func_0015EAA8(self, 5);
            if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                mot = 0xA;
            } else {
                if (self->m_type == 2) {
                    func_001DA228((ACHRstat *)self->m_objStat, 0x67, &held);
                    if (DwfHasItemA2E(held)) {
                        mot = 0x4D;
                        goto play4;
                    }
                }
                mot = 0x17;
            }
        play4:
            func_001687BC(self, mot, 0x100);
        }
        break;
    case 5:
        if (self->m_timer >= 60) {
            if (func_0010423C(0, 99) < 30) {
                int mot;
                func_0015EAA8(self, 6);
                if (self->m_type == 2) {
                    func_001DA228((ACHRstat *)self->m_objStat, 0x67, &held);
                    if (DwfHasItemA2E(held)) {
                        mot = 0x4E;
                        goto play5;
                    }
                }
                mot = 0x18;
            play5:
                func_001687BC(self, mot, 0);
            } else {
                self->m_timer = 0;
            }
        }
        break;
    case 6:
        if (DwfAnimDone(&D_007812C0, self)) {
            func_0015EAA8(self, 0);
            if (self->m_type == 2) {
                func_00168844(self);
            } else {
                func_001682B0(self);
            }
        }
        break;
    }
    return -1;
}

void DwfOutWalk::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
}

extern "C" void func_0015EAA8(DwfOutWalk *self, int state)
{
    if (self->m_step != state) {
        self->m_step = state;
        self->m_timer = 0;
    }
}

void DwfOutSerch::enter()
{
    EmyOut *self = this;
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_targetOid, 10.0f);
}

int DwfOutSerch::exec()
{
    EmyOut *self = this;
    int var_s1;
    int type;

    if (func_001679B4(self, self->m_targetOid, 0, 200.0f, 3.141592562198639f) == 0) {
        var_s1 = -1;
    } else {
        type = ((EmyMainVCall *)self->m_owner)->getType();
        switch ((unsigned int)type) {
        case 1:
            var_s1 = 0x16;
            break;
        case 0:
            var_s1 = 0x16;
            break;
        case 2:
            var_s1 = 0x16;
            break;
        }
        self->m_owner->m_moveTask->stop();
    }
    return var_s1;
}

void DwfOutSerch::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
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
    int ret = -1;

    switch (self->m_step) {
    case 0:
        if (!DwfAnimDone(&D_007812C0, self)) {
            break;
        }
    case 1: {
        func_001DA228((ACHRstat *)self->m_objStat, 0x67, &held);
        if (held == 0) {
            ACHRstat *obj = (ACHRstat *)self->m_objStat;
            if (!(obj->m_damageFlg[0] & 2) && !DwfHasBit0(obj) &&
                !(DwfHasPartObj(obj, 8) && DwfHasPartObj(obj, 0x10))) {
                self->m_targetId = func_0015DAA8((ObjStat *)obj);
                if (self->m_targetId != 0) {
                    func_00166F50(self, self->m_targetId, 20.0f);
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
                func_001DA228((ACHRstat *)self->m_objStat, 0x67, &held2);
                if (DwfHasItemA2E(held2)) {
                    mot = 0x4F;
                    goto play;
                }
            }
            mot = 0x14;
        }
    play:
        func_001687BC(self, mot, 0);
        self->m_step = 6;
        break;
    }
    case 2:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                func_001687BC(self, 0x19, 0);
                self->m_step = 3;
            } else {
                ret = D_002F0F10[self->m_type];
            }
        }
        break;
    case 3:
        if (DwfAnimDone(&D_007812C0, self)) {
            if (func_00169810(self->m_id, self->m_targetId) != 0) {
                uid = func_001CBEDC(&D_007812C0, self->m_targetId);
                func_001DA740((ACHRstat *)self->m_objStat, 0x66, &uid);
                func_001DA740((ACHRstat *)self->m_objStat, 0x67, &self->m_targetId);
                self->m_step = 4;
            } else {
                self->m_step = 6;
            }
            func_001687BC(self, 0x1A, 0);
        }
        break;
    case 4: {
        ObjStat *obj = D_007812C0.getObjStat(self->m_targetId);
        zero[0] = zero[1] = zero[2] = zero[3] = 0.0f;
        func_001DB520((FCHRstat *)obj, 5, zero);
        func_001DB520((FCHRstat *)obj, 6, zero);
        self->m_step = 5;
        break;
    }
    case 5:
        if (DwfAnimDone(&D_007812C0, self)) {
            ret = D_002F0F20[self->m_type];
        }
        break;
    case 6:
        if (DwfAnimDone(&D_007812C0, self)) {
            ret = D_002F0F10[self->m_type];
        }
        break;
    default:
        break;
    }
    return ret;
}

void DwfOutPickup::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
}

void DwfOutAtkNear::exit()
{
    EmyOut *self = this;
    func_00166AD0(self);
}

static inline int DwfHasFlags2Bit0(ACHRstat *s)
{
    int v = s->m_damageFlg[1] & 1;
    return v != 0;
}

static inline void DwfMoveRandRange(EmyOut *self, int target, float range)
{
    func_00166F50(self, target, func_001044B8(range * 0.7999999672174454f, range));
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

    self->m_unk4C = 0;
    self->m_unk40 = 0;
    self->m_hitCount = 0;
    self->m_unk5C = 0;
    func_00166EB4(self, 0x64);

    func_001DA228((ACHRstat *)self->m_objStat, 0x6A, &maxHitsVal);
    if (maxHitsVal == 0) {
        self->m_maxHits = 2;
    } else {
        self->m_maxHits = func_00104394(1, maxHitsVal, 4);
    }

    func_001DA228((ACHRstat *)self->m_objStat, 0x67, &heldOid);
    if (heldOid != 0) {
        int itemUid = func_001CBEDC(&D_007812C0, heldOid);
        GamUnqMan *unq = D_007812C0.getUnqMan();
        func_001DC48C(unq, itemUid, 0x1B, &attr1B);
        func_001DC48C(unq, itemUid, 0x28, &attr28);

        float baseRange;
        if (attr28 == 4) {
            baseRange = D_002F0FC0[self->m_type];
        } else {
            baseRange = D_002F0FD0[self->m_type];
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

    if (!(func_001636E4(&D_007B2140, 0) != 0 && func_001636E4(&D_007B2140, 0) != 0) &&
        self->m_targetKind == 0 &&
        ((func_0010423C(0, 99) < 50 && (((ACHRstat *)self->m_objStat)->m_damageFlg[0] & 0x800000)) ||
         DwfHasFlags2Bit0((ACHRstat *)self->m_objStat))) {
        DwfMoveRandRange(self, self->m_targetOid, D_002F0FF0[self->m_type]);
        self->m_subMode = 2;
        self->m_step = 0;
        return;
    }

    DwfMoveRandRange(self, self->m_targetOid, D_002F0FE0[self->m_type]);
    self->m_unk80 = 0;
    self->m_unk7C = 0;
    self->m_subMode = 1;
    self->m_step = 0;
}

int DwfOutAtkNear::exec()
{
    DwfOutAtkNear *self = this;
    int var_a2 = -1;

    switch (self->m_subMode) {
    case 0:
        var_a2 = func_0015F37C(self);
        break;
    case 1:
        var_a2 = func_0015F8AC(self);
        break;
    case 2:
        var_a2 = func_0015FF54(self);
        break;
    }
    return var_a2;
}

static inline int DwfGetMot6(DwfOutAtkNear *self)
{
    if (self->m_type == 2) {
        int held;
        func_001DA228((ACHRstat *)self->m_objStat, 0x67, &held);
        if (DwfHasItemA2E(held)) {
            return 0xC;
        }
    }
    return 6;
}

extern "C" int func_0015F37C(DwfOutAtkNear *self)
{
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                if (func_0015F744(self) != 0) {
                    self->m_step = 1;
                } else {
                    return D_002F1000[self->m_type];
                }
            } else {
                return D_002F1000[self->m_type];
            }
        }
        break;
    case 1:
        if (func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            self->m_owner->setThinkEnable(1);
            int r = func_0010423C(0, 99);
            if (self->m_hitCount <= 0 && r < 60) {
                if (func_0015F744(self) != 0) {
                    self->m_step = 1;
                } else {
                    return D_002F1000[self->m_type];
                }
            } else {
                self->m_hitCount = 0;
                if (r <= 100) {
                    if (func_0010423C(0, 99) < 20) {
                        if (self->m_type == 2) {
                            func_00168844(self);
                        } else {
                            func_001683E8(self);
                        }
                        self->m_step = 2;
                    } else {
                        self->m_step = 0;
                        func_00166EB4(self, 100);
                        DwfMoveRandRange(self, self->m_targetOid, self->m_range);
                    }
                } else {
                    func_001687BC(self, DwfGetMot6(self), 0);
                    self->m_step = 3;
                }
            }
        }
        break;
    case 2: {
        register float range PS2_REG("$f12") = self->m_range;
        register float angle PS2_REG("$f13") = 0.7853981405496597f;
        if (func_00169BAC(range, angle, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            if (func_0015F744(self) != 0) {
                self->m_step = 1;
            } else {
                return D_002F1000[self->m_type];
            }
        } else if (DwfAnimDone(&D_007812C0, self)) {
            if (self->m_unk4C < 3 && func_0010423C(0, 99) < 5) {
                if (self->m_type == 2) {
                    func_00168844(self);
                } else {
                    func_001683E8(self);
                }
                self->m_unk4C++;
            } else {
                self->m_step = 0;
                func_00166EB4(self, 100);
                DwfMoveRandRange(self, self->m_targetOid, self->m_range);
                self->m_unk4C = 0;
            }
        }
        break;
    }
    case 3:
        if (DwfAnimDone(&D_007812C0, self)) {
            int r = func_0010423C(0, 99);
            if (self->m_unk40 == 0 && r < 20) {
                func_001687BC(self, 6, 0);
                self->m_step = 3;
                self->m_unk40++;
            } else {
                self->m_step = 0;
                func_00166EB4(self, 100);
                DwfMoveRandRange(self, self->m_targetOid, self->m_range);
                self->m_unk40 = 0;
            }
        }
        break;
    }
    return -1;
}

// NON_MATCHING: 81/85 differ (size 0x154, game 0x168), 29 edits
#ifdef NON_MATCHING
extern "C" int func_0015F744(DwfOutAtkNear *self)
{
    struct {
        unsigned int sp0;
        char pad4[0xC];
        int sp10;
        int sp14;
        int sp18;
        char pad1C[0x8];
        unsigned int sp24;
        char pad28[0x10];
        float sp38;
        char pad3C[0x4];
        unsigned short sp40;
        char pad42[0xE];
    } stack;
    unsigned short itemId;

    func_001DA228((ACHRstat *)self->m_objStat, 0x67, &stack.sp0);
    if (stack.sp0 != 0) {
        self->m_hitCount++;
        self->m_owner->setThinkEnable(0);
        stack.sp10 = self->m_targetOid;
        stack.sp14 = self->m_type;
        itemId = func_001CBEDC(&D_007812C0, stack.sp0);
        if (self->m_type == 2 && itemId == 0xA2E) {
            int hits = self->m_hitCount;
            stack.sp24 = stack.sp0;
            if (hits == 0) {
                if (func_0010423C(0, 0x63) < 0x32) {
                    stack.sp18 = 0x14;
                    self->m_hitCount = 1;
                } else {
                    stack.sp18 = 0x13;
                }
            } else if (hits == 1) {
                stack.sp18 = 0x14;
            } else {
                stack.sp18 = 0x13;
            }
            stack.sp38 = self->m_range;
        } else {
            stack.sp18 = 0x12;
            func_001DC48C((GamUnqMan *)D_007812C0.m_unq, itemId, 0x28, &stack.sp40);
            if (stack.sp40 == 4) {
                stack.sp38 = D_002F0FC0[self->m_type];
            } else {
                stack.sp38 = D_002F0FD0[self->m_type];
            }
        }
        TskAttack::create(self->m_id, &stack.sp10);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/DwfMain", func_0015F744);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0F00);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0F10);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0F20);

static inline unsigned int DwfInRange(int n, int lo, int hi)
{
    if (n < lo) return 0;
    if (n > hi) return 0;
    return 1;
}

static inline int DwfPartMot(ACHRstat *s, int bothMot, int otherMot)
{
    if (DwfHasPartObj(s, 8) && DwfHasPartObj(s, 0x10)) {
        return bothMot;
    }
    return otherMot;
}

extern "C" int func_0015F8AC(DwfOutAtkNear *self)
{
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            if (self->m_moveResult == 1) {
                if (func_0015FEE8(self) != 0) {
                    self->m_step = 1;
                } else {
                    return D_002F1000[self->m_type];
                }
            } else {
                return D_002F1000[self->m_type];
            }
        }
        break;
    case 1:
        if (DwfAnimDone(&D_007812C0, self)) {
            int mot;
            if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                mot = 0x3D;
            } else {
                mot = 0x40;
            }
            func_001687BC(self, mot, 0);
            self->m_unk64 = 0;
            self->m_step = 2;
        }
        break;
    case 2:
        self->m_unk64++;
        if ((float)DwfInRange(self->m_unk64, 5, 15) != 0.0f) {
            if (self->m_unk7C == 0 && D_006E9840.func_00118FEC() != 9) {
                register unsigned int pcOid PS2_REG("$6") = (D_007A3350 != 0) ? D_007A3350->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 1, pcOid, 12.0f) != 0) {
                    func_001694CC(self, 5);
                    self->m_unk7C = 1;
                    self->m_hitCount++;
                    int dmg = 0xD;
                    if (DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                        DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                        self->m_hitCount = self->m_maxHits;
                        dmg = 0x11;
                    }
                    func_001FAC60(0xB, self->m_id, 0, 0, dmg, self->m_targetOid, 0);
                }
            }
            if (self->m_unk80 == 0 &&
                D_006E9840.func_00119090() != 0xA &&
                D_006E9840.func_00119090() != 0xD) {
                register unsigned int dogOid PS2_REG("$6") = (D_007A3354 != 0) ? D_007A3354->m_oid : 0;
                if (func_00169F94((unsigned int)self->m_id, 1, dogOid, 12.0f) != 0) {
                    func_001694CC(self, 5);
                    self->m_unk80 = 1;
                    func_001FAC60(0xB, self->m_id, 0, 0, 0xD, self->m_targetOid, 0);
                }
            }
        }
        if (DwfAnimDone(&D_007812C0, self)) {
            if (self->m_unk64 >= 15 && self->m_unk7C == 0) {
                self->m_hitCount = self->m_maxHits;
            }
            int mot;
            if (self->m_hitCount >= self->m_maxHits) {
                mot = DwfPartMot((ACHRstat *)self->m_objStat, 0x3E, 0x41);
                self->m_step = 3;
            } else {
                self->m_unk80 = 0;
                self->m_unk7C = 0;
                mot = DwfPartMot((ACHRstat *)self->m_objStat, 0x3D, 0x40);
                func_001694CC(self, 0xB);
                self->m_unk64 = 0;
            }
            func_001687BC(self, mot, 0);
        }
        break;
    case 3:
        if (DwfAnimDone(&D_007812C0, self)) {
            self->m_hitCount = 0;
            int r = func_0010423C(0, 99);
            if (r < 50) {
                return D_002F1010[self->m_type];
            } else if (r < 70 &&
                       !DwfHasPartObj((ACHRstat *)self->m_objStat, 8) &&
                       DwfHasPartObj((ACHRstat *)self->m_objStat, 0x10)) {
                func_001687BC(self, 6, 0);
                self->m_step = 5;
            } else {
                func_001683E8(self);
                self->m_unk4C++;
                self->m_step = 4;
            }
        }
        break;
    case 4: {
        register float dist PS2_REG("$f12") = 60.0f;
        register float angle PS2_REG("$f13") = 0.7853981405496597f;
        if (func_00169BAC(dist, angle, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
            if (func_0015FEE8(self) != 0) {
                self->m_step = 1;
            } else {
                return D_002F1000[self->m_type];
            }
        } else if (DwfAnimDone(&D_007812C0, self)) {
            if (self->m_unk4C < 3 && func_0010423C(0, 99) < 10) {
                func_001683E8(self);
                self->m_unk4C++;
            } else {
                func_00166EB4(self, 100);
                DwfMoveRandRange(self, self->m_targetOid, D_002F0FE0[self->m_type]);
                self->m_step = 0;
                self->m_unk4C = 0;
            }
        }
        break;
    }
    case 5:
        if (DwfAnimDone(&D_007812C0, self)) {
            register float dist PS2_REG("$f12") = 60.0f;
            register float angle PS2_REG("$f13") = 0.7853981405496597f;
            if (func_00169BAC(dist, angle, 1, self->m_targetOid, (ACHRstat *)self->m_objStat) != 0) {
                if (func_0015FEE8(self) != 0) {
                    self->m_step = 1;
                } else {
                    return D_002F1000[self->m_type];
                }
            } else {
                int r = func_0010423C(0, 99);
                if (self->m_unk40 == 0 && r < 20) {
                    func_001687BC(self, 6, 0);
                    self->m_step = 5;
                    self->m_unk40++;
                } else {
                    func_00166EB4(self, 100);
                    DwfMoveRandRange(self, self->m_targetOid, D_002F0FE0[self->m_type]);
                    self->m_step = 0;
                    self->m_unk40 = 0;
                }
            }
        }
        break;
    }
    return -1;
}

extern "C" int func_0015FEE8(DwfOutAtkNear *self)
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
    func_001687BC(self, anim, 0);
    func_001694CC(self, 0xB);
    return 1;
}

// The grab (DwfOutAtkNear::m_subMode 2): the dwarf gets hold of its target
// from the front or from behind, hangs from it (m_step 2, biting at times)
// and lets go. Returns the next state or -1.
extern "C" int func_0015FF54(DwfOutAtkNear *self)
{
    int next = -1;
    int no = func_001CBE38(&D_007812C0, self->m_id);
    switch (self->m_step) {
    case 0:
        if (self->m_moveResult == 0) break;
        self->m_owner->m_moveTask->stop();
        if (self->m_moveResult == 1) {
            if ((((ACHRstat *)self->m_objStat)->hasDamageFlag(8) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(0x10)) ||
                (((ACHRstat *)self->m_objStat)->hasDamageFlag(2) && ((ACHRstat *)self->m_objStat)->hasDamageFlag(4))) {
                next = D_002F1000[self->m_type];
            } else {
                func_001694CC(self, 0xB);
                func_001687BC(self, 0x48, 0);
                self->m_unk50 = 0;
                self->m_step = 1;
            }
        } else {
            next = D_002F1000[self->m_type];
        }
        break;
    case 1:
        self->m_unk50++;
        if (!DwfAnimDone(&D_007812C0, self)) {
            if (self->m_unk50 >= 17 && self->m_unk50 <= 23) {
                if (func_00169BAC(D_002F1030[self->m_type], 0.6283185482025146f, 0, self->m_targetOid, (ACHRstat *)self->m_objStat)) {
                    if (func_0013166C(D_006E9840.getScene(), 0x16, 0)) break;
                    if (D_007812C0.m_sysFlg & 0x2000) break;
                    if (!(D_007812C0.m_sysFlg & 4)) break;
                    int target = func_001CBE38(&D_007812C0, self->m_targetOid);
                    float angle = func_00167E38(self);
                    if (angle < 3.14159265358979323846 / 4) {
                        self->m_grabSide = 0;
                        self->m_grabNode = D_006E9840.getScene()->getActor(target)->getNodeIndexByName("p_sp_f");
                    } else if (angle > 3.14159265358979323846 * 3 / 4) {
                        self->m_grabSide = 1;
                        self->m_grabNode = D_006E9840.getScene()->getActor(target)->getNodeIndexByName("p_sp_b");
                    } else {
                        break;
                    }
                    if (func_001636E4(&D_007B2140, self->m_grabSide)) break;
                    self->m_owner->setThinkEnable(0);
                    func_001D1410(&D_007812C0, self->m_id, 0x40);
                    func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
                    func_001D10D0(&D_007812C0, self->m_id, 0x400);
                    func_00163700(&D_007B2140, self->m_grabSide, self->m_id);
                    self->m_owner->m_unk150 = 1;
                    float pos[4];
                    float rot[4];
                    pos[0] = pos[1] = pos[2] = pos[3] = 0.0f;
                    rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
                    func_001D89C4((ObjStat *)self->m_objStat, pos);
                    func_001D8A8C((ObjStat *)self->m_objStat, rot);
                    D_006E9840.attachActor(no, target, self->m_grabNode);
                    func_0013166C(D_006E9840.getScene(), 0, 0);
                    func_001687BC(self, D_002F1040[self->m_grabSide], 0x100);
                    self->m_step = 2;
                }
            }
        } else {
            func_001D10D0(&D_007812C0, self->m_id, 0x40);
            func_001D1410(&D_007812C0, self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            func_001D1410(&D_007812C0, self->m_id, 0x4000000);
            func_001687BC(self, 0x30, 0);
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
            self->m_step = 7;
        }
        break;
    case 2:
        if (func_0010423C(0, 99) < 4) {
            func_001694CC(self, 5);
            func_001FAC60(0xB, self->m_id, 0, 0, 0xF, self->m_targetOid, 0);
            self->m_step = 3;
        }
        if (D_006E9840.func_00118FEC() == 3) {
            self->m_unk5C++;
            if (self->m_unk5C > D_002F1020[self->m_type]) {
                self->m_unk5C = 0;
                func_0013166C(D_006E9840.getScene(), 1, 0);
                D_006E9840.attachActor(no, -1, 0);
                func_00163720(&D_007B2140, self->m_grabSide);
                self->m_owner->m_unk150 = 0;
                func_00168EA0(self, &self->m_grabNode, &self->m_grabSide);
                func_001D10D0(&D_007812C0, self->m_id, 0x4000000);
                if (self->m_grabSide == 0) {
                    func_001687BC(self, 0x3B, 0);
                } else {
                    func_001687BC(self, 0x3A, 0);
                }
                self->m_step = 4;
            }
        }
        break;
    case 3:
        if (func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_actionTaskID) == 0) {
            func_001687BC(self, D_002F1040[self->m_grabSide], 0x100);
            self->m_step = 2;
        }
        break;
    case 4:
        if (DwfAnimDone(&D_007812C0, self)) {
            func_001D10D0(&D_007812C0, self->m_id, 0x40);
            func_001D1410(&D_007812C0, self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            func_001D1410(&D_007812C0, self->m_id, 0x4000000);
            func_001687BC(self, func_0010423C(0, 2) + 0x2B, 0);
            self->m_owner->m_unk10 = 1;
            self->m_step = 5;
        }
        break;
    case 5:
        if (DwfAnimDone(&D_007812C0, self)) {
            func_001687BC(self, 0x34, 0);
            self->m_step = 6;
        }
        break;
    case 6:
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        if (DwfAnimDone(&D_007812C0, self)) {
            func_001687BC(self, 0x30, 0);
            self->m_owner->m_unk10 = 0;
            self->m_step = 7;
        }
        break;
    case 7:
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        if (DwfAnimDone(&D_007812C0, self)) {
            self->m_owner->setThinkEnable(1);
            next = D_002F1010[self->m_type];
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
        }
        break;
    }
    return next;
}

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0FB0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0FC0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0FD0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0FE0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F0FF0);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F1000);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F1010);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F1020);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F1030);

INCLUDE_RODATA("asm/nonmatchings/unk/DwfMain", D_002F1040);
