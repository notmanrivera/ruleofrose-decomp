#include "include_asm.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "ror.h"
#include "sdk/string.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magscene.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
struct EmyOutView;
extern SndMan D_007B2580;
extern const int D_002EF898[];
extern const int D_002EF8B0[];
extern "C" void func_00166C8C(EmyOutView *, float *);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" int func_001693EC(int, int, int, int);
extern "C" int func_00180EA8(SndMan *, int);
extern "C" int func_001D19A8(int, unsigned int);
extern "C" void func_001F627C(unsigned int, int, int, int, float, float, const char *);
extern "C" int func_0016A424(float (*)[3], int, unsigned int, float);
extern "C" void func_001FAC60(unsigned int, void *, int, int, int, unsigned int, int);
extern "C" float func_001D4A3C(GamMan *, unsigned int, int *);
extern "C" int func_00169B0C(const float *, const float *, float);
extern int D_00298DD0;

struct ClrVtblEntry {
    short m_delta;
    short m_index;
    void *m_fn;
};

struct ClrStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_flags;
};

struct ClrDmgEntry {
    int m_active;
    int m_delay;
    int m_duration;
    int m_kind;
    float m_radius;
    float m_pos[3];
};

struct ClrMain : public EmyMain {
    unsigned char m_unk204;             // +0x204
    unsigned char m_pad205[3];
    int m_condFlags[14];                // +0x208..+0x23F
    int m_unk240;                       // +0x240
    unsigned char m_unk244;             // +0x244
    unsigned char m_pad245[3];
    int m_unk248;                       // +0x248
    int m_unk24C;                       // +0x24C
    float m_pos[4];                     // +0x250..+0x25F
    int m_phase;                        // +0x260
    int m_heightMode;                   // +0x264
    int m_unk268;                       // +0x268
    int m_unk26C;                       // +0x26C
    int m_dmgCursor;                    // +0x270
    ClrDmgEntry m_dmgList[64];          // +0x274..+0xA73

    ~ClrMain();
    void execState();
    int enterState();
};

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
    int m_unkA8;                        // +0xA8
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
    void exit();
}; // size 0x100

struct ClrOutAtk : public EmyOut {
    float m_effPos[10][4];              // +0x38..+0xD7
    float m_effDir[10][4];              // +0xD8..+0x177
    int m_unk178;                       // +0x178
    int m_unk17C;                       // +0x17C
    int m_unk180;                       // +0x180
    int m_unk184;                       // +0x184
    float m_yawSpeed;                   // +0x188
    int m_unk18C;                       // +0x18C
    int m_unk190;                       // +0x190
    int m_unk194;                       // +0x194
    int m_unk198;                       // +0x198

    void enter();
    void exit();
}; // size 0x19C

struct ClrOutWin : public EmyOut {
    float m_dist;                       // +0x38

    void enter();
    int exec();
    void exit();
};

struct ClrOutVtbl {
    unsigned char m_pad00[0x34];
    virtual void v1();
    virtual void v2();
    virtual int v3();
    virtual void v4();
};

struct ClrMainVtbl {
    unsigned char m_pad00[0x200];
    virtual void v1();
    virtual int v2();
};

struct ClrGlobal7B205C {
    unsigned char m_pad00[0x788];
    int m_effId;                        // +0x788
};

struct ClrEffParamA {
    int m_kind;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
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
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    float m_pos[3];                     // +0x10..+0x1B
    float m_unk1C;                      // +0x1C
    float m_col[4];                     // +0x20..+0x2F
    int m_dur;                          // +0x30
    int m_pad[19];                      // +0x34..+0x7F
};

extern int _vt$7ClrMain;
extern int _vt$8ClrOutUp;
extern int _vt$13ClrOutDeathUp;
extern int _vt$10ClrOutMove;
extern int _vt$9ClrOutAtk;

extern char D_006FBD80[];
extern char D_006FE6A0[];
extern int D_00724EA0[];
extern ClrGlobal7B205C *D_007B205C;
extern GamTaskMan D_007A3D80;

extern "C" void X_dtor_7EmyMain(void *, int) asm("_$_7EmyMain");
extern "C" int func_0010423C(int, int);
extern "C" float func_001044B8(float, float);
extern "C" float func_0010A650__8DogActor(void *);
extern "C" int func_0014E4D4(ClrMain *);
extern "C" int func_0014E850(ClrOutUp *, int);
extern "C" int func_0014FEBC(ClrOutAtk *, int);
extern "C" void func_00150290(ClrOutAtk *);
extern "C" int func_00150804(ClrOutAtk *, unsigned int);
extern "C" int func_00150A1C(ClrOutAtk *, int);
extern "C" int func_00165A68(ClrMain *);
extern "C" int func_00165AA8(EmyMain *);
extern "C" int func_00165D7C(EmyMain *);
extern "C" void func_00166AD0(void);
extern "C" void func_00166B74(EmyOut *, float *);
extern "C" void func_00166DA4(EmyOut *, int);
extern "C" int func_00166F50(EmyOut *, int, float);
extern "C" int func_001679B4(EmyOut *, int, int, float, float);
extern "C" void func_001680A0(EmyOut *, int, int);
extern "C" int func_0016968C(void *, int);
extern "C" int func_00169BAC(int, int, void *, float, float);
extern "C" void func_0016A6B4(float *);
extern "C" void func_00176CC8(void *, void *);
extern "C" int func_001CBE38(void *, int);
extern "C" void func_001D89C4(void *, float *);
extern "C" void func_001D8A8C(void *, float *);
extern "C" float func_0026CB00(float, float);

extern "C" int func_0014E2EC(ClrMain *self);
extern "C" int func_0014E300(ClrMain *self);
extern "C" int func_0014E314(ClrMain *self);
extern "C" int func_0014E328(ClrMain *self);
extern "C" int func_0014E33C(ClrMain *self);
extern "C" int func_0014E350(ClrMain *self);
extern "C" int func_0014E364(void);
extern "C" int func_0014E36C(ClrMain *self);
extern "C" int func_0014E374(ClrMain *self);
extern "C" int func_0014E37C(ClrMain *self);
extern "C" int func_0014E384(ClrMain *self);
extern "C" int func_0014E38C(ClrMain *self);
extern "C" int func_0014E3D0(ClrMain *self, float *pos, int delay, int duration, int kind, float radius);
extern "C" int func_0014ED10(ClrOutDeathUp *self, int reset);

// NON_MATCHING: 78/118 differ, 3 relocs differ (size 0x1D8 == game 0x1D8), 86 edits
#ifdef NON_MATCHING
extern "C" void ClrMain__vfunc_07(ClrMain *self)
{
    int i;
    EmyOut *out;

    *(int *)(self->m_padEC + 0x08) = 6;
    *(int *)(self->m_padEC + 0x28) = 0xC;
    self->m_phase = 5;
    *(int *)(self->m_padEC + 0x04) = 5;
    *(int *)(self->m_padEC + 0x24) = 0xC;
    *(int *)(self->m_padEC + 0x1C) = 0x12;
    self->m_heightMode = 1;
    self->m_unk204 = 0;
    self->m_unk244 = 0;
    *(int *)(self->m_padEC + 0x00) = 1;
    self->m_stateFlags[0] = 0;
    self->m_stateFlags[1] = 1;
    self->m_stateFlags[2] = 1;
    self->m_stateFlags[3] = 1;
    self->m_stateFlags[4] = 1;
    self->m_stateFlags[5] = 1;
    self->m_unk26C = func_0010423C(0x5A, 0xD2);
    func_001D890C((ObjStat *)self->m_objStat, self->m_pos);
    self->m_pos[1] = -52.652984619140625f;
    func_001D89C4(self->m_objStat, self->m_pos);

    out = (EmyOut *)__builtin_new(0x100);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10ClrOutMove;
    ((EmyOut **)self->m_outs)[1] = out;

    out = (EmyOut *)__builtin_new(0x19C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9ClrOutAtk;
    ((EmyOut **)self->m_outs)[2] = out;

    out = (EmyOut *)__builtin_new(0xE0);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$8ClrOutUp;
    ((EmyOut **)self->m_outs)[3] = out;

    out = (EmyOut *)__builtin_new(0xB0);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13ClrOutDeathUp;
    ((EmyOut **)self->m_outs)[4] = out;

    out = (EmyOut *)__builtin_new(0xE0);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$8ClrOutUp;
    ((EmyOut **)self->m_outs)[5] = out;

    self->m_dmgCursor = 0;
    for (i = 0; i < 0x40; i++) {
        self->m_dmgList[i].m_active = 0;
    }
    self->m_unk24C = 0;
    self->m_unk248 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/ClrMain", ClrMain__vfunc_07);
#endif

ClrMain::~ClrMain()
{
    m_vtbl = &_vt$7ClrMain;
    X_dtor_7EmyMain(this, 0);
}

extern "C" void ClrMain__vfunc_04(ClrMain *self)
{
    int temp_v0;
    int temp_v1;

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
        temp_v1 = func_0014E38C(self);
        if (self->m_unk204 != 0) {
            temp_v0 = (unsigned char)(self->m_unk204 = temp_v1);
            if (temp_v0 == 0) {
                if (self->m_condFlags[2] != 0) {
                    self->m_nextState = 2;
                }
            } else {
                if ((self->m_condFlags[3] != 0) && (func_0014E2EC(self) != 0)) {
                    self->m_nextState = 3;
                }
                if ((self->m_condFlags[4] != 0) && (func_0014E300(self) != 0)) {
                    self->m_nextState = 4;
                }
                if ((self->m_condFlags[5] != 0) && (func_0014E314(self) != 0)) {
                    self->m_nextState = 5;
                }
                if ((self->m_condFlags[6] != 0) && (func_0014E328(self) != 0)) {
                    self->m_nextState = 6;
                }
                if ((self->m_condFlags[7] != 0) && (func_0014E33C(self) != 0)) {
                    self->m_nextState = 7;
                }
                if (self->m_condFlags[8] != 0) {
                    if (func_0014E350(self) != 0) {
                        self->m_nextState = 8;
                    }
                }
            }
        } else {
            temp_v0 = (unsigned char)(self->m_unk204 = temp_v1);
            if (temp_v0 != 0) {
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

// NON_MATCHING: 17/46 differ (beql+bltzl clamp vs movz+movn), 13 edits
#ifdef NON_MATCHING
static inline int ClrClampState(int v)
{
    if (v >= 6) {
        return 0;
    }
    if (v < 0) {
        return 0;
    }
    return v;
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
            int next = ClrClampState(func_0016968C(self->m_brain, nextState));
            if (next != 0) {
                self->m_curState = next;
                self->m_stateChanged = 1;
                self->m_unk24C = 0;
                self->m_unk204 = 0;
            }
        } else if (flags & 1) {
            self->m_brain->m_state = self->m_curState;
            self->m_stateChanged = 1;
            self->m_unk24C++;
        }
    }
    self->m_flags30 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/ClrMain", ClrMain__vfunc_05);
#endif

void ClrMain::execState()
{
    ClrMain *self = this;
    int idx = func_001CBE38(&D_007812C0, self->m_id) & 0xFFFF;
    D_00724EA0[idx] &= ~0x60;
    func_0014E4D4(self);
    if (self->m_stateChanged != 0) {
        ((ClrOutVtbl *)self->m_curOut)->v4();
        ((ClrMainVtbl *)self)->v2();
    }
    self->m_nextState = ((ClrOutVtbl *)self->m_curOut)->v3();
}

int ClrMain::enterState()
{
    ClrMain *self = this;
    int v;
    EmyOut *obj;
    ClrVtblEntry *vt;
    register ClrStateTable *e8 PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;
    int *dst;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 6) {
                char *slot = (char *)((v * 4) + (int)self);
                obj = ((EmyOut **)(slot + 0x48))[0];
                self->m_curOut = obj;
                vt = (ClrVtblEntry *)((char *)obj->m_vtbl + 0x10);
                ((void (*)(char *))vt->m_fn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    e8 = (ClrStateTable *)self->m_stateTable;
    count = e8->m_count;
    v2 = self->m_curState;
    base = e8->m_flags + (v2 * count);
    for (; i < count; i++) {
        dst = (int *)((char *)self + 8);
        if (base[i] != 0) {
            ((int *)((char *)(dst + i) + 0x200))[0] = 1;
        } else {
            ((int *)((char *)(dst + i) + 0x200))[0] = 0;
        }
    }
    return 0;
}

extern "C" int func_0014E2EC(ClrMain *self)
{
    return func_00165A68(self);
}

extern "C" int func_0014E300(ClrMain *self)
{
    return func_00165A68(self);
}

extern "C" int func_0014E314(ClrMain *self)
{
    return func_00165AA8(self);
}

extern "C" int func_0014E328(ClrMain *self)
{
    return func_00165AA8(self);
}

extern "C" int func_0014E33C(ClrMain *self)
{
    return func_00165D7C(self);
}

extern "C" int func_0014E350(ClrMain *self)
{
    return func_00165D7C(self);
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

extern "C" int func_0014E38C(ClrMain *self)
{
    int var_a1;

    var_a1 = 0;
    if (D_007A3350 != 0) {
        var_a1 = D_007A3350->m_oid;
    }
    return func_00169BAC(1, var_a1, self->m_objStat, 0.0f, 2.356194317340851f);
}

extern "C" int func_0014E3D0(ClrMain *self, float *pos, int delay, int duration, int kind, float radius)
{
    int ret = -1;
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
                ret = i;
                break;
            }
        }
        if (ret >= 0) {
            break;
        }
    }
    return ret;
}

extern "C" int func_0014E4D4(ClrMain *self)
{
    int ret = 0;
    unsigned int pcOid = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
    unsigned int dogOid = D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0;

    for (int i = 0; i < 64; i++) {
        if (self->m_dmgList[i].m_active != 0) {
            if (self->m_dmgList[i].m_delay == 1) {
                if (self->m_dmgList[i].m_kind == 0) {
                    if (i % 20 == 0) {
                        func_001E4EBC(D_007812C0.getGamSnd(), 0x1F010594, 0, 0, 0);
                    }
                } else {
                    func_001E4EBC(D_007812C0.getGamSnd(), 0x1F010594, 0, 0, 0);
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
                if (func_0016A424(&self->m_dmgList[i].m_pos, 1, pcOid, self->m_dmgList[i].m_radius) == 1) {
                    ret = 1;
                    self->m_dmgList[i].m_active = 0;
                }
                if (func_0016A424(&self->m_dmgList[i].m_pos, 1, dogOid, self->m_dmgList[i].m_radius) == 1) {
                    ret = 2;
                    self->m_dmgList[i].m_active = 0;
                }
            }
        }
    }

    if (ret & 1) {
        func_001FAC60(0xB, (void *)self->m_id, 0, 0, 0x32, pcOid, 0);
    }
    if (ret & 2) {
        func_001FAC60(0xB, (void *)self->m_id, 0, 0, 0x32, dogOid, 0);
    }
    return ret;
}

void ClrOutUp::enter()
{
    ClrOutUp *self = this;
    self->m_effId = D_007B205C->m_effId;
}

int ClrOutUp::exec()
{
    ClrOutUp *self = this;
    int ret = -1;
    ClrMain *owner = (ClrMain *)self->m_owner;

    switch (owner->m_phase) {
    case 5:
        owner->m_phase = 6;
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
    case 6:
        func_0014E850(self, 1);
        ((ClrMain *)self->m_owner)->m_phase = 7;
        break;
    case 7:
        if (func_0014E850(self, 0) == 1) {
            ClrMain *o;
            ((ClrMain *)self->m_owner)->m_phase = 0;
            ret = 0xD;
            o = (ClrMain *)self->m_owner;
            o->m_unk26C = func_0010423C(0x1E, 0x96);
        }
        break;
    }
    return ret;
}

void ClrOutUp::exit()
{
    func_00166AD0();
}

static inline int ClrAnimDone(GamMan *world, EmyOut *obj)
{
    int r = func_001D19A8((int)world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

extern "C" int func_0014E850(ClrOutUp *self, int reset)
{
    int ret = 0;

    self->m_owner->setThinkEnable(0);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
    if (reset == 1) {
        self->m_step = 0;
    }
    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        self->m_unkA8 = 0;
        self->m_unk90 = 0;
        func_001680A0(self, 0xA, 0x100);
        self->m_timer = 0.0f;
    case 1:
        if (ClrAnimDone(&D_007812C0, self)) {
            func_001680A0(self, 0xA, 0x100);
        }
        func_001D890C((ObjStat *)self->m_objStat, self->m_pos);
        self->m_timer += 1.0f;
        if (((int)self->m_timer & 3) == 0) {
            func_001F627C(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        }
        if ((int)self->m_timer % 20 == 0) {
            func_001E4EBC(D_007812C0.getGamSnd(), 0x1F010596, 0, 0, 0);
        }
        self->m_pos[1] -= 4.0f;
        if (self->m_pos[1] <= -347.345977783203125f) {
            self->m_pos[0] = -800.0f;
            self->m_pos[1] = -347.345977783203125f;
            self->m_pos[2] = -800.0f;
            func_001680A0(self, 1, 0x100);
            self->m_step = 2;
            self->m_timer = 0.0f;
            ret = 1;
        }
        func_001D89C4((void *)self->m_objStat, self->m_pos);
        break;
    case 2:
        if ((int)self->m_timer % 3 == 0) {
            func_001F627C(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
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
        ret = 1;
        break;
    }
    if (self->m_unkA8 == 1) {
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
    }
    if (self->m_unkA8 == 0) {
        if (self->m_owner->m_flags30 & 1) {
            self->m_unkA8 = 1;
        }
    }
    return ret;
}

void ClrOutDeathUp::enter()
{
    ClrOutDeathUp *self = this;
    ClrMain *owner;

    func_001D1410(&D_007812C0, self->m_id, 0x40);
    func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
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
        func_001D1410(&D_007812C0, self->m_id, 0x40);
        func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        ((ClrMain *)self->m_owner)->m_phase = 6;
        break;
    case 6:
        func_0014ED10(self, 1);
        ((ClrMain *)self->m_owner)->m_phase = 7;
        break;
    case 7:
        func_001D1410(&D_007812C0, self->m_id, 0x40);
        func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        if (func_0014ED10(self, 0) == 1) {
            ClrMain *o;
            ((ClrMain *)self->m_owner)->m_phase = 0;
            o = (ClrMain *)self->m_owner;
            o->m_unk26C = func_0010423C(0x1E, 0x96);
        }
        break;
    }
    return -1;
}

void ClrOutDeathUp::exit()
{
    func_00166AD0();
}

extern "C" int func_0014ED10(ClrOutDeathUp *self, int reset)
{
    int ret = 0;

    self->m_owner->setThinkEnable(0);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
    if (reset == 1) {
        self->m_step = 0;
    }
    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        self->m_unk90 = 0;
        func_001680A0(self, 0xA, 0x100);
    case 1:
        func_001D890C((ObjStat *)self->m_objStat, self->m_pos);
        self->m_pos[1] -= 2.0f;
        if (self->m_pos[1] <= -347.345977783203125f) {
            self->m_pos[1] = -347.345977783203125f;
            func_001680A0(self, 1, 0x100);
            self->m_step = 2;
            ret = 1;
        }
        func_001D89C4((void *)self->m_objStat, self->m_pos);
        break;
    case 2:
        self->m_step = 9999;
    case 9999:
        ret = 1;
        break;
    }
    return ret;
}

void ClrOutMove::enter()
{
    ClrOutMove *self = this;
    self->m_owner->setThinkEnable(1);
    func_001D1410(&D_007812C0, self->m_id, 0x400);
    func_00166DA4(self, 0x64);
    self->m_effId = D_007B205C->m_effId;
}

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", D_002EF828);

extern "C" int func_0014F23C(ClrOutMove *, int);
extern "C" int func_0014F360(ClrOutMove *, int);
extern "C" void func_0014F72C(ClrOutMove *);

extern "C" int ClrOutMove__vfunc_03(ClrOutMove *self)
{
    int ret = -1;

    switch (((ClrMain *)self->m_owner)->m_phase) {
    case 0: {
        float pcPos[4];
        self->m_owner->setThinkEnable(1);
        func_001D1410(&D_007812C0, self->m_id, 0x400);
        ((ClrMain *)self->m_owner)->m_unk248 = 1;
        if (func_0010423C(0, 100) < 50) {
            func_001D890C((ObjStat *)self->m_objStat, self->m_pos);
            self->m_pos[0] = func_001044B8(-340.0f, 340.0f);
            self->m_pos[2] = func_001044B8(-340.0f, 340.0f);
        } else {
            func_00166C8C((EmyOutView *)self, pcPos);
            func_001D890C((ObjStat *)D_007812C0.getPCPtr(), pcPos);
            func_001D890C((ObjStat *)self->m_objStat, self->m_pos);
            self->m_pos[0] = pcPos[0] + func_001044B8(-60.0f, 60.0f);
            self->m_pos[2] = pcPos[2] + func_001044B8(-60.0f, 60.0f);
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
        func_001D89C4((void *)self->m_objStat, self->m_pos);
        self->m_rot[1] = 0.0f;
        func_001D8A8C((void *)self->m_objStat, self->m_rot);
        func_0014F23C(self, 1);
        self->m_waitTimer = func_0010423C(0x3C, 0x96);
        ((ClrMain *)self->m_owner)->m_phase = 1;
        break;
    }
    case 1:
        self->m_waitTimer--;
        if (self->m_waitTimer == 10) {
            self->stopVoice();
            self->m_seHandle = func_001694CC(self, D_002EF8B0[func_0010423C(0, 3)]);
        } else if (self->m_waitTimer > 10) {
            func_001693EC((int)self, 4, 20, D_002EF898[func_0010423C(0, 5)]);
        }
        if (self->m_waitTimer < 0) {
            ((ClrMain *)self->m_owner)->m_phase = 2;
            self->m_timer = 10.0f;
            func_0014F72C(self);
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
        func_0014F360(self, 1);
        ((ClrMain *)self->m_owner)->m_phase = 4;
        break;
    case 4:
        if (func_0014F360(self, 0) == 1) {
            ((ClrMain *)self->m_owner)->m_phase = 5;
        }
        break;
    case 5:
        func_00180EA8(&D_007B2580, self->m_seHandle);
        ret = 0xD;
        break;
    case 6:
    case 7:
        break;
    case 8:
        ((ClrMain *)self->m_owner)->m_phase = 5;
        ret = 0xD;
        break;
    default:
        break;
    }
    return ret;
}

void ClrOutMove::exit()
{
    func_00166AD0();
}

extern "C" int func_0014F23C(ClrOutMove *self, int)
{
    float targetPos[4];
    float selfPos[4];
    float rot[4];
    float yaw;

    func_001D890C(D_007A3350, targetPos);
    func_001D890C((ObjStat *)self->m_objStat, selfPos);
    yaw = func_0026CB00(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]);
    func_001D8964((ObjStat *)self->m_objStat, rot);
    yaw -= rot[1];
    if ((double)yaw < -3.14159265358979323846) {
        yaw = (float)((double)yaw + 6.28318530717958647692);
    }
    if ((double)yaw > 3.14159265358979323846) {
        yaw = (float)((double)yaw - 6.28318530717958647692);
    }
    rot[1] = yaw;
    func_001D8A8C((void *)self->m_objStat, rot);
    return 0;
}

// NON_MATCHING: 3/243 differ, 3 edits
#ifdef NON_MATCHING
extern "C" int func_001F5350(unsigned int, unsigned int, float);
extern "C" int func_0014F360(ClrOutMove *self, int reset)
{
    int ret = 0;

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
        func_001D890C((ObjStat *)self->m_objStat, self->m_basePos);
        self->m_timer = 0.0f;
        self->m_hit0 = 0;
        self->m_hit1 = 0;
        func_001F627C(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        break;
    }
    case 1: {
        func_001D890C((ObjStat *)self->m_objStat, self->m_pos);
        float t = self->m_timer;
        float a = t * 0.8f;
        self->m_pos[1] = self->m_basePos[1] + a * a + t + 1.0f;
        self->m_timer += 1.0f;
        if ((int)self->m_timer % 3 == 0) {
            func_001F627C(self->m_effId, 2, -1, 0, 0.016666666f, 32769.0f, 0);
        }
        if ((int)self->m_timer % 10 == 0) {
            func_001E4EBC(D_007812C0.getGamSnd(), 0x1F010597, 0, 0, 0);
        }
        if (self->m_pos[1] >= self->m_targetY) {
            self->m_pos[1] = self->m_targetY;
            func_001680A0(self, 9, 0);
            self->m_step = 2;
            self->m_timer = 0.0f;
        }
        func_001D89C4((void *)self->m_objStat, self->m_pos);
        if (self->m_hit0 == 0) {
            register unsigned int pcOid PS2_REG("$5") = D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0;
            unsigned int target = pcOid;
            if (func_001F5350(self->m_id, pcOid, 60.0f) != 0) {
                func_001FAC60(0xB, (void *)self->m_id, 0, 0, 0x31, target, 0);
                self->m_hit0 = 1;
                func_001E4EBC(D_007812C0.getGamSnd(), 0x1F0105AC, 0, 0, 0);
            }
        }
        if (self->m_hit1 == 0) {
            unsigned int dogOid = D_007A3354 ? D_007A3354->getOID() : 0;
            if (func_001F5350(self->m_id, dogOid, 60.0f) != 0) {
                func_001FAC60(0xB, (void *)self->m_id, 0, 0, 0x31, dogOid, 0);
                self->m_hit1 = 1;
            }
        }
        break;
    }
    case 2:
        if (ClrAnimDone(&D_007812C0, self)) {
            self->m_hit0 = 0;
            self->m_step = 9999;
            ret = 1;
            func_001680A0(self, 1, 0x100);
        }
        break;
    case 9999:
        ret = 1;
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/ClrMain", func_0014F360);
#endif

// NON_MATCHING: 19/88 differ (size 0x160 == game 0x160, store scheduling), 15 edits
#ifdef NON_MATCHING
extern "C" void func_0014F72C(ClrOutMove *self)
{
    ClrEffParamA param0;
    ClrEffParamC param1;
    int off = 0x837E0;
    char *effMgr = D_006FBD80 + off;
    float one = 1.0f;
    float half = 0.5f;

    {
        register float x PS2_REG("$f2") = self->m_pos[0];
        register float y PS2_REG("$f0") = self->m_pos[1];
        register float z PS2_REG("$f1") = self->m_pos[2];
        self->m_effPos[0] = x;
        self->m_effPos[1] = y;
        self->m_effPos[2] = z;
    }
    self->m_effPos[3] = 0.0f;
    self->m_effDir[0] = 0.0f;
    self->m_effDir[1] = one;
    self->m_effDir[2] = 0.0f;
    self->m_effDir[3] = 0.0f;

    memset(&param0, 0, sizeof(param0));
    param0.m_kind = 0xA;
    param0.m_p0 = self->m_effPos;
    param0.m_p1 = self->m_effDir;
    param0.m_f18 = half;
    param0.m_f1C = one;
    param0.m_f20 = one;
    param0.m_f24 = one;
    param0.m_f28 = one;
    param0.m_f2C = one;
    param0.m_f30 = one;
    param0.m_i34 = 8;
    param0.m_unk08 = 0;
    func_00176CC8(effMgr, &param0);

    param1.m_col[2] = one;
    param1.m_col[3] = half;
    param1.m_dur = 0x64;
    param1.m_col[0] = one;
    param1.m_col[1] = one;
    param1.m_kind = 0xC;
    param1.m_unk08 = 0x14;
    param1.m_pos[0] = self->m_pos[0];
    param1.m_pos[1] = -10.0f;
    param1.m_pos[2] = self->m_pos[2];
    param1.m_unk1C = 100.0f;
    func_00176CC8(effMgr, &param1);

    func_0014E3D0((ClrMain *)self->m_owner, param1.m_pos, param1.m_unk08, param1.m_dur, 1, 25.0f);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/ClrMain", func_0014F72C);
#endif

void ClrOutAtk::enter()
{
    ClrOutAtk *self = this;
    func_00166DA4(self, 0x64);
    func_0014FEBC(self, 1);
    self->m_owner->setThinkEnable(1);
    func_001D1410(&D_007812C0, self->m_id, 0x400);
    self->m_unk184 = -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", D_002EF888);

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", D_002EF898);

INCLUDE_RODATA("asm/nonmatchings/unk/ClrMain", D_002EF8B0);

static inline float ClrInFrame(int cur, int start, int end)
{
    return (unsigned int)(cur >= start && cur <= end);
}

extern "C" int ClrOutAtk__vfunc_03(ClrOutAtk *self)
{
    int ret = -1;

    switch (self->m_step) {
    case 1:
        if (((ClrMain *)self->m_owner)->m_unk24C > 0) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
        }
        if (func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_unk3E0) == 0) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
            ret = func_0014FEBC(self, 0);
        }
        break;
    case 2:
        self->m_unk178--;
        if (self->m_unk178 <= 0) {
            self->m_step = 3;
            self->m_unk178 = 0;
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            func_001E4EBC(D_007812C0.getGamSnd(), 0x1F0105A7, 0, 0, 0);
        }
        if (func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_unk3E0) == 0) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
            ret = func_0014FEBC(self, 0);
        }
        if (self->m_owner->m_flags30 & 1) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
            ret = func_0014FEBC(self, 0);
            self->m_unk184 = self->m_unk180;
        }
        break;
    case 3:
        if (((ClrMain *)self->m_owner)->m_unk24C > 0) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
        }
        self->m_unk17C--;
        if (self->m_unk17C <= 0) {
            self->m_step = 4;
        }
        if (func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_unk3E0) == 0) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
            ret = func_0014FEBC(self, 0);
        } else {
            self->m_unk178++;
            func_00150290(self);
        }
        break;
    case 4:
        if (((ClrMain *)self->m_owner)->m_unk24C > 0) {
            self->m_owner->setThinkEnable(0);
            func_001D10D0(&D_007812C0, self->m_id, 0x400);
        }
        if (func_001E7D7C(&D_007A3D80, ((ACHRstat *)self->m_objStat)->m_unk3E0) == 0) {
            ret = func_0014FEBC(self, 0);
        } else if (ClrAnimDone(&D_007812C0, self)) {
            ret = func_0014FEBC(self, 0);
        }
        break;
    case 5: {
        float rot[4];
        DogActor *actor = &((DogActor *)D_006FE6A0)[func_001CBE38(&D_007812C0, self->m_id)];
        rot[0] = rot[2] = 0.0f;
        rot[1] = func_0010A650__8DogActor(actor);
        float yaw = rot[1] + self->m_yawSpeed;
        if ((double)yaw < -3.14159265358979323846) {
            yaw = (float)((double)yaw + 6.28318530717958647692);
        }
        if ((double)yaw > 3.14159265358979323846) {
            yaw = (float)((double)yaw - 6.28318530717958647692);
        }
        rot[1] = yaw;
        func_001D8A8C((void *)self->m_objStat, rot);
        self->m_unk18C++;
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        if (ClrInFrame(self->m_unk18C, 11, 28) != 0.0f) {
            if (self->m_unk190 == 0) {
                if (func_00150804(self, D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0) != 0) {
                    self->m_unk190 = 1;
                    func_001694CC(self, 7);
                    func_001FAC60(0xB, (void *)self->m_id, 0, 0, 0x33, D_007812C0.getPCPtr() ? D_007812C0.getPCPtr()->getOID() : 0, 0);
                }
            }
            if (self->m_unk194 == 0) {
                if (func_00150804(self, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0) != 0) {
                    self->m_unk190 = 1;
                    func_001694CC(self, 7);
                    func_001FAC60(0xB, (void *)self->m_id, 0, 0, 0x33, D_007812C0.getDogPtr() ? D_007812C0.getDogPtr()->getOID() : 0, 0);
                }
            }
        }
        if (ClrAnimDone(&D_007812C0, self)) {
            self->m_owner->setThinkEnable(1);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            func_001D10D0(&D_007812C0, self->m_id, 0x40);
            func_001D1410(&D_007812C0, self->m_id, 0x10000000);
            func_001D1410(&D_007812C0, self->m_id, 0x400);
            ret = func_0014FEBC(self, 0);
        }
        break;
    }
    default:
        break;
    }
    func_00150A1C(self, 1);
    return ret;
}

// NON_MATCHING: 8/245 differ, 8 edits
#ifdef NON_MATCHING
#include "unk/TskAttack.h"
extern "C" int func_001506A0(ClrOutAtk *);

extern "C" int func_0014FEBC(ClrOutAtk *self, int flag)
{
    TskAttackParam param;
    int prob;

    self->m_unk194 = 0;
    self->m_unk190 = 0;
    int mode = ((ClrMain *)self->m_owner)->m_unk24C;
    if (mode >= 2) {
        prob = 90;
    } else if (mode != 0) {
        prob = 70;
    } else if (flag != 0) {
        goto select_atk;
    } else {
        prob = 40;
    }
    if (func_0010423C(0, 99) < prob) {
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        self->m_unk184 = -1;
        return 0xD;
    }

select_atk:
    int r = func_0010423C(0, 99);
    int atk;
    if (r < 40) {
        atk = 20;
    } else if (r < 80) {
        atk = 18;
    } else {
        atk = 19;
    }
    if (self->m_unk184 >= 0 && self->m_unk184 != 20) {
        atk = 20;
    }
    if (self->m_owner->m_unk14 != 0) {
        if (func_0010423C(0, 99) < 80) {
            int dir = func_001506A0(self);
            if (dir == 2) {
                atk = 4;
            } else if (dir == 1) {
                atk = 3;
            }
        }
    }
    self->m_unk180 = atk;
    switch (atk) {
    case 18: {
        param.m_kind = 0x2F;
        param.m_mtnNo = 0x12;
        {
            register int unk1C PS2_REG("$6") = 0xF;
            param.m_unk1C = unk1C;
        }
        param.m_unk28 = 25.0f;
        param.m_unk20 = 1;
        param.m_unk24 = 5;
        param.m_targetOid = self->m_targetOid;
        TskAttack::create(self->m_id, &param);
        self->m_unk178 = 0xA;
        self->m_unk17C = 0x78;
        self->m_step = 2;
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        break;
    }
    case 19: {
        param.m_kind = 0x30;
        param.m_mtnNo = 0x13;
        {
            register int unk1C PS2_REG("$6") = 0xF;
            param.m_unk1C = unk1C;
        }
        param.m_unk28 = 25.0f;
        param.m_unk20 = 1;
        param.m_unk24 = 5;
        param.m_targetOid = self->m_targetOid;
        TskAttack::create(self->m_id, &param);
        self->m_unk178 = 0xA;
        self->m_unk17C = 0x12C;
        self->m_step = 2;
        self->m_owner->setThinkEnable(0);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        break;
    }
    case 20: {
        self->m_owner->setThinkEnable(1);
        func_001D1410(&D_007812C0, self->m_id, 0x400);
        register int kind PS2_REG("$7") = 0x2E;
        param.m_kind = kind;
        {
            register int mtnNo PS2_REG("$6") = 0x14;
            param.m_mtnNo = mtnNo;
        }
        param.m_targetOid = self->m_targetOid;
        param.m_unk28 = 80.0f;
        param.m_unk1C = 0xA;
        param.m_unk24 = 5;
        param.m_unk20 = 1;
        TskAttack::create(self->m_id, &param);
        func_001E4EBC(D_007812C0.getGamSnd(), 0x1F0105AC, 0, 0, 0);
        self->m_unk178 = 0;
        self->m_step = 1;
        break;
    }
    case 4:
        self->m_unk198 = 0;
        self->m_step = 5;
        func_001680A0(self, atk, 0);
        self->m_yawSpeed = 0.095199775f;
        func_001D1410(&D_007812C0, self->m_id, 0x40);
        func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        break;
    case 3:
        self->m_unk198 = 1;
        self->m_step = 5;
        func_001680A0(self, atk, 0);
        self->m_yawSpeed = -0.095199775f;
        func_001D1410(&D_007812C0, self->m_id, 0x40);
        func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
        func_001D10D0(&D_007812C0, self->m_id, 0x400);
        break;
    default:
        break;
    }
    self->m_owner->setThinkEnable(1);
    func_001D1410(&D_007812C0, self->m_id, 0x400);
    self->m_unk184 = self->m_unk180;
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/ClrMain", func_0014FEBC);
#endif

extern "C" void func_00150290(ClrOutAtk *self)
{
    float mat0[4][4];
    float mat1[4][4];
    ClrEffParamA param0;
    ClrEffParamC param1;

    int actorId = ((EmyObjStatView *)self->m_objStat)->m_actorId;
    if (actorId < 0) {
        return;
    }

    if (D_00298DD0 < 8) {
        D_00298DD0++;
    } else {
        D_00298DD0 = 0;
    }

    MagScene *scene = (MagScene *)D_006FBD80;
    DogActor *actor = scene->getActor(actorId);
    int node = actor->getNodeIndexByName("p_eff");
    if (node >= 0) {
        actor->vfunc17(mat0, node);
        self->m_effPos[D_00298DD0][0] = mat0[3][0];
        self->m_effPos[D_00298DD0][1] = mat0[3][1];
        self->m_effPos[D_00298DD0][2] = mat0[3][2];
        self->m_effPos[D_00298DD0][3] = mat0[3][3];
        self->m_effDir[D_00298DD0][0] = mat0[2][0];
        self->m_effDir[D_00298DD0][1] = mat0[2][1];
        self->m_effDir[D_00298DD0][2] = mat0[2][2];
        self->m_effDir[D_00298DD0][3] = mat0[2][3];
        memset(&param0, 0, sizeof(param0));
        param0.m_kind = 0xA;
        param0.m_p0 = self->m_effPos[D_00298DD0];
        param0.m_p1 = self->m_effDir[D_00298DD0];
        param0.m_f18 = 0.5f;
        param0.m_unk08 = 0;
        param0.m_f1C = 1.0f;
        param0.m_f20 = 1.0f;
        param0.m_f24 = 1.0f;
        param0.m_f28 = 1.0f;
        param0.m_f2C = 1.0f;
        param0.m_f30 = 1.0f;
        param0.m_i34 = 8;
        if (D_00298DD0 == 0 || D_00298DD0 == 4) {
            func_00176CC8(scene->getEffMan(), &param0);
        }
    }

    if (D_00298DD0 == 1 || D_00298DD0 == 4 || D_00298DD0 == 7) {
        int node2 = ((MagScene *)D_006FBD80)->getActor(actorId)->getNodeIndexByName("p_gero3");
        if (node2 >= 0) {
            float y = -3.0f;
            float g = 1.0f;
            float b = 1.0f;
            float r = 1.0f;
            actor->vfunc17(mat1, node2);
            if (mat1[3][0] > -380.0f && mat1[3][0] < -190.0f && mat1[3][2] > -15.0f && mat1[3][2] < 15.0f) {
                y = -65.0f;
            }
            param1.m_kind = 0xC;
            param1.m_unk08 = 0xA;
            param1.m_pos[0] = mat1[3][0];
            param1.m_pos[1] = y;
            param1.m_pos[2] = mat1[3][2];
            param1.m_col[0] = r;
            param1.m_col[1] = g;
            param1.m_col[2] = b;
            param1.m_col[3] = 0.5f;
            param1.m_unk1C = 100.0f;
            param1.m_dur = 0xC8;
            func_00176CC8(((MagScene *)D_006FBD80)->getEffMan(), &param1);
            func_0014E3D0((ClrMain *)self->m_owner, param1.m_pos, param1.m_unk08, param1.m_dur, 0, 80.0f);
        }
    }
}

extern "C" int func_001506A0(ClrOutAtk *self)
{
    float selfPos[4];
    float targetPos[4];
    char *actor;
    float yaw;
    register int ret PS2_REG("$2");

    actor = D_006FE6A0 + func_001CBE38(&D_007812C0, self->m_id) * 0x4D0;
    func_00166B74(self, selfPos);
    func_0016A6B4(targetPos);
    yaw = func_0026CB00(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]);
    yaw -= func_0010A650__8DogActor(actor);
    if ((double)yaw < -3.14159265358979323846) {
        yaw = (float)((double)yaw + 6.28318530717958647692);
    }
    if ((double)yaw > 3.14159265358979323846) {
        yaw = (float)((double)yaw - 6.28318530717958647692);
    }
    if ((double)yaw < (3.14159265358979323846 / 3.0) && (double)yaw > (-3.14159265358979323846 / 3.0)) {
        ret = 0;
    } else if (yaw > 0.0f) {
        ret = 2;
    } else {
        ret = 1;
    }
    return ret;
}

static inline void ClrGetBonePos(unsigned int id, const char *name, float *out)
{
    float mat[4][4];
    int idx = func_001CBE38(&D_007812C0, id);
    MagScene *scene = (MagScene *)D_006FBD80;
    DogActor *actor = scene->getActor(idx);
    actor->vfunc17(mat, actor->getNodeIndexByName(name));
    out[0] = mat[3][0];
    out[1] = mat[3][1];
    out[2] = mat[3][2];
}

extern "C" int func_00150804(ClrOutAtk *self, unsigned int target)
{
    float pos1[4];
    float pos2[4];

    ClrGetBonePos(target, "Bip01 Spine1", pos1);
    float radius = func_001D4A3C(&D_007812C0, target, 0) + 32.0f;

    if (self->m_unk198 != 0) {
        ClrGetBonePos(self->m_id, "nodel_p_arm_r", pos2);
    } else {
        ClrGetBonePos(self->m_id, "nodel_p_arm_l", pos2);
    }

    return func_00169B0C(pos2, pos1, radius) != 0;
}

extern "C" int func_00150A1C(ClrOutAtk *self, int)
{
    return 0;
}

void ClrOutAtk::exit()
{
    func_00166AD0();
}

void ClrOutWin::enter()
{
    ClrOutWin *self = this;
    self->m_dist = func_001044B8(100.0f, 200.0f);
    func_00166F50(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int ClrOutWin::exec()
{
    ClrOutWin *self = this;
    if ((self->m_step == 0) && (func_001679B4(self, self->m_targetOid, 1, self->m_dist, 0.7853981405496597f) != 0)) {
        self->m_owner->m_moveTask->stop();
        func_001680A0(self, 0x15, 0x100);
        self->m_step = 1;
    }
    return -1;
}

void ClrOutWin::exit()
{
    func_00166AD0();
}
