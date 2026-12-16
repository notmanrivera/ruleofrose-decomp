#include "include_asm.h"
#include "emy/emy.h"
#include "sdk/math.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "unk/0020ED9C.h"
extern const signed char D_002F08B0[][64];
extern const float D_002F0430[][8][4];
// unk/001D1BEC.h's GamVec3, repeated: including that header conflicts with
// this file's own func_001D23F8 / D_007B205C declarations.
struct GamVec3 {
    float x;
    float y;
    float z;
};
extern "C" void func_001D35AC(GamMan *, GamVec3 *, GamList<ObjStat *> *, int, unsigned int, unsigned int, float);
struct GrgMain;
extern "C" int func_00154474(GrgMain *);
extern "C" int func_001544C8(GrgMain *);
extern "C" int func_001544D0(GrgMain *);
extern "C" int func_00154584(GrgMain *);
extern "C" int func_00154668(GrgMain *);
struct GrgOutDisappear;
extern const float D_002EFC98[][8][4];
extern "C" int func_00154D78(GrgOutDisappear *);
struct GrgOutWalk;
extern const float D_002F01D0[][4][4];
extern const signed char D_002F0410[][3];
extern "C" int func_00155498(GrgOutWalk *);
extern "C" int func_00155648(GrgOutWalk *);
extern "C" int func_0015582C(GrgOutWalk *);
extern "C" int func_00155BB4(GrgOutWalk *);

struct GrgVtblEntry {
    short m_delta;
    short m_pad;
    int m_fn;
};

struct GrgStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_table;
};

struct GrgGlobalB {
    unsigned char m_pad00[0x14C];
    int m_unk14C;
    int m_unk150;
    int m_unk154;
};

struct GrgGlobalA {
    unsigned char m_pad00[0xDC1C];
    GrgGlobalB *m_unkDC1C;
};

struct GrgWrdActor {
    unsigned char m_pad00[0x100];
    void *m_objStat100;
};

struct GrgWrdGlobal {
    unsigned char m_pad00[0x22090];
    GrgWrdActor *m_unk22090;
    GrgWrdActor *m_unk22094;
};

struct GrgAreaInfo {
    int m_id;
    int m_unk04[5];
    float m_unk18;
    int m_unk1C;
};

struct GrgMain : EmyMain {
    int m_unk204[0x0C];                 // +0x204..+0x233
    unsigned char m_unk234;             // +0x234
    unsigned char m_unk235;             // +0x235
    unsigned char m_unk236;             // +0x236
    unsigned char m_unk237;             // +0x237
    int m_unk238;                       // +0x238
    int m_unk23C;                       // +0x23C
    int m_unk240;                       // +0x240

    ~GrgMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(GrgMain) == 0x244, GrgMain_size);

struct GrgOutCatch : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct GrgOutBitten : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(GrgOutBitten) == 0x40, GrgOutBitten_size);

struct GrgOutDisappear : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(GrgOutDisappear) == 0x4C, GrgOutDisappear_size);

struct GrgOutEvent : EmyOut {
    void enter();
    int exec();
};

struct GrgOutWalk : EmyOut {
    signed char m_unk38;                // +0x38
    signed char m_unk39;                // +0x39
    short m_unk3A;                      // +0x3A
    int m_unk3C;                        // +0x3C

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(GrgOutWalk) == 0x40, GrgOutWalk_size);

struct GrgOutTest : EmyOut {
    void enter();
    int exec();
};

extern int _vt$7GrgMain;
extern int _vt$11GrgOutCatch;
extern int _vt$10GrgOutWalk;
extern int _vt$12GrgOutBitten;
extern int _vt$15GrgOutDisappear;
extern int _vt$11GrgOutEvent;
extern int _vt$10GrgOutTest;

extern "C" int X_dtor_7EmyMain(EmyMain *, int) asm("_$_7EmyMain");
extern "C" int func_0010423C(int, int);
extern "C" int func_00118FEC__9MagSystem(void *);
extern "C" int func_001679B4(EmyOut *, int, int, float, float);
extern "C" int func_0016976C(const float *, const float *);
extern "C" int *func_001D7F48(void *, float *, int);
extern "C" void func_001E9A3C(void *, int, int, float *, int, float, float);
extern "C" int func_00154408(GrgMain *);
extern "C" int func_00154E20(GrgOutDisappear *);
extern "C" short func_0015558C(GrgOutWalk *);
extern "C" int func_00166AD0(...);
extern "C" int func_00166DA4(EmyOut *, int);
extern "C" int func_00166F50(EmyOut *, int, float);
extern "C" int func_001680A0(EmyOut *, int, int);
extern "C" int func_0016968C(void *, int);
extern "C" int func_00169BAC(float, float, int, void *, void *);
extern "C" int func_001C6CCC(void *, int, void *);
extern "C" int func_001CBE38(int, unsigned int);
extern "C" int func_001D19A8(void *, int);
extern "C" void func_001D23F8(GamMan *, unsigned int, int);
extern "C" void func_001DA228(ACHRstat *, int, void *);
extern "C" void func_001DA740(ACHRstat *, int, void *);
extern "C" void func_00133144(MagScene *, int, int, int, int, int, float);
extern "C" void func_001F13A8(int, int, int, int, float, float, float);
extern "C" float func_0026CB00(float, float);

extern MagScene D_006FBD80;
extern GamTaskMan D_007A3D80;
extern GrgGlobalB *D_007B205C;

static inline int GrgAnimDone(void *world, EmyOut *obj)
{
    int r = func_001D19A8(world, obj->m_id);
    if (r) {
        obj->m_owner->m_actionDone = 1;
    }
    return r;
}

static inline int GrgMoveDone(EmyOut *obj)
{
    int r = func_001E7D7C(&D_007A3D80, ((ACHRstat *)obj->m_objStat)->m_moveTaskID);
    int done = 0;
    if (r == 0) {
        done = 1;
        obj->m_owner->m_actionDone = done;
    }
    return done;
}

static inline MagScene *GrgGetScene(MagSystem *sys)
{
    return &sys->m_scene;
}

static inline float GrgWrapAngle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 6.28318530717958647692;
    }
    if (a > 3.14159265358979323846) {
        a -= 6.28318530717958647692;
    }
    return a;
}

// NON_MATCHING: 16/124 differ, 2 edits
#ifdef NON_MATCHING
extern "C" void func_00153E40(GrgMain *self)
{
    int val = -1;
    EmyOut *out;

    self->m_unk234 = 1;
    self->m_unk237 = 0;
    self->m_unk235 = 0;
    self->m_unk236 = 0;
    func_001DA740((ACHRstat *)self->m_objStat, 8, &val);
    register int one PS2_REG("$2") = 1;
    self->m_unk238 = one;
    ((int *)self->m_padEC)[0] = one;
    ((int *)self->m_padEC)[1] = one;
    ((int *)self->m_padEC)[2] = 2;
    ((int *)self->m_padEC)[3] = 5;
    ((int *)self->m_padEC)[4] = one;
    ((int *)self->m_padEC)[5] = one;
    ((int *)self->m_padEC)[6] = one;
    ((int *)self->m_padEC)[7] = 0xD;
    ((int *)self->m_padEC)[8] = one;
    ((int *)self->m_padEC)[9] = 0x15;
    ((int *)self->m_padEC)[10] = 0x13;
    self->m_stateFlags[0] = one;
    self->m_stateFlags[1] = one;
    self->m_stateFlags[2] = 0;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[5] = 0;
    self->m_stateFlags[6] = 0;
    self->m_unk240 = 0;
    self->m_unk234 = one;
    self->m_unk235 = 0;
    self->m_unk236 = 0;
    self->m_unk237 = 0;
    self->m_unk23C = 0;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11GrgOutCatch;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10GrgOutWalk;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12GrgOutBitten;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x5C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15GrgOutDisappear;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11GrgOutEvent;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10GrgOutTest;
    self->m_outs[6] = out;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/GrgMain", func_00153E40);
#endif

GrgMain::~GrgMain()
{
    m_vtbl = &_vt$7GrgMain;
    X_dtor_7EmyMain(this, 0);
}

extern "C" void GrgMain__vfunc_04(GrgMain *self)
{
    if (self->m_thinkEnable == 0 || self->m_actionDone == 0 || self->m_nextState != -1) {
        return;
    }
    if (self->m_unk204[8] != 0 && self->m_unk240 != 0) {
        self->m_unk240 = 0;
        self->m_nextState = 8;
    }
    if (self->m_unk204[7] != 0 && func_001544C8(self) != 0) {
        self->m_nextState = 7;
    }
    int r = func_00154668(self);
    if (self->m_unk236 != 0) {
        self->m_unk236 = r;
        if (self->m_unk236 == 0 && self->m_unk204[6] != 0) {
            self->m_nextState = 6;
        }
    } else {
        self->m_unk236 = r;
        if (self->m_unk236 != 0 && self->m_unk204[5] != 0) {
            self->m_nextState = 5;
        }
    }
    if (func_00154474(self) == 0) {
        if (self->m_unk235 != 0 && self->m_unk204[4] != 0) {
            self->m_unk235 = 0;
            self->m_nextState = 4;
        }
    } else if (self->m_unk235 == 0) {
        self->m_unk235 = 1;
    }
    if (self->m_unk204[1] != 0 && func_001544D0(self) != 0) {
        self->m_nextState = 1;
    }
    if (self->m_unk204[0] != 0 && func_00154584(self) != 0) {
        ((EmyObjStatView *)self->m_objStat)->m_flags &= ~0x10000000;
        ((EmyObjStatView *)self->m_objStat)->m_flags &= ~0x80;
        self->m_nextState = 0;
    }
}

void GrgMain::updateState()
{
    GrgMain *self = this;
    int next;
    int res;

    self->m_stateChanged = 0;
    next = self->m_nextState;
    if (next != -1) {
        self->m_flags30 = 0;
        res = func_0016968C(self->m_brain, next);
        self->m_unk236 = 0;
        if (res != 0) {
            self->m_curState = res;
            self->m_stateChanged = 1;
            return;
        }
        self->m_brain->m_state = self->m_curState;
    }
}

void GrgMain::execState()
{
    GrgMain *self = this;
    int val;
    int pos[4];
    int neg1;
    EmyOut *curOut;
    GrgVtblEntry *vt;

    func_001DA228((ACHRstat *)self->m_objStat, 8, &val);
    ((GrgGlobalA *)&D_007A4440)->m_unkDC1C->m_unk150 = val;
    func_001D890C((ObjStat *)self->m_objStat, (float *)pos);
    neg1 = -1;
    ((GrgGlobalA *)&D_007A4440)->m_unkDC1C->m_unk154 = neg1;
    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (GrgVtblEntry *)((char *)curOut->m_vtbl + 0x20);
        ((void (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
        vt = (GrgVtblEntry *)((char *)self->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (GrgVtblEntry *)((char *)curOut->m_vtbl + 0x18);
    self->m_nextState = ((int (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
}

int GrgMain::enterState()
{
    GrgMain *self = this;
    int v;
    EmyOut *obj;
    GrgVtblEntry *vt;
    register GrgStateTable *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;
    int *dst;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 7) {
                obj = ((EmyOut **)self->m_outs)[v];
                self->m_curOut = obj;
                vt = (GrgVtblEntry *)((char *)obj->m_vtbl + 0x10);
                ((void (*)(void *))vt->m_fn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    tbl = (GrgStateTable *)self->m_stateTable;
    count = tbl->m_count;
    v2 = self->m_curState;
    base = tbl->m_table + (v2 * count);
    for (; i < count; i++) {
        dst = (int *)((char *)self + 4);
        if (base[i] != 0) {
            *(int *)((char *)(dst + i) + 0x200) = 1;
        } else {
            *(int *)((char *)(dst + i) + 0x200) = 0;
        }
    }
    return 0;
}

extern "C" int func_00154408(GrgMain *self)
{
    int a;
    int b;

    if (((GrgWrdGlobal *)&D_007812C0)->m_unk22090 == 0) {
        return 0;
    }
    func_001C6CCC(&D_007812C0, 5, &a);
    func_001DA228((ACHRstat *)self->m_objStat, 8, &b);
    return a == b;
}

extern "C" int func_00154474(GrgMain *self)
{
    int a;
    int b;

    func_001C6CCC(&D_007812C0, 5, &a);
    func_001DA228((ACHRstat *)self->m_objStat, 8, &b);
    return a == b;
}

extern "C" int func_001544C8(GrgMain *self)
{
    (void)self;
    return 0;
}

extern "C" int func_001544D0(GrgMain *self)
{
    int a;
    int b;

    if (self->m_unk234 != 0) {
        return 0;
    }
    func_001C6CCC(&D_007812C0, 5, &a);
    if (a == 0x81) {
        self->m_unk234 = 1;
        return 1;
    }
    if (self->m_unk237 >= 0x10) {
        func_001DA228((ACHRstat *)self->m_objStat, 8, &b);
        if (b != a) {
            if (func_00118FEC__9MagSystem(&D_006E9840) != 10) {
                self->m_unk234 = 1;
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int func_00154584(GrgMain *self)
{
    int a;
    int b;
    float dist;
    void *obj;

    if (self->m_unk234 == 0) {
        return 0;
    }
    if (self->m_unk238 == 2 || self->m_unk238 == 3) {
        return 0;
    }
    func_001C6CCC(&D_007812C0, 5, &a);
    func_001DA228((ACHRstat *)self->m_objStat, 8, &b);
    if (a == b) {
        if (self->m_unk238 == 1) {
            func_001DA228((ACHRstat *)self->m_objStat, 0x5F, &dist);
            obj = (((GrgWrdGlobal *)&D_007812C0)->m_unk22090 != 0) ? ((GrgWrdGlobal *)&D_007812C0)->m_unk22090->m_objStat100 : 0;
            if (func_00169BAC(dist, 3.1415926218032837f, 1, obj, self->m_objStat) != 0) {
                self->m_unk234 = 0;
                return 1;
            }
        } else {
            self->m_unk234 = 0;
            return 1;
        }
    }
    return 0;
}

extern "C" int func_00154668(GrgMain *self)
{
    float dist;
    void *obj0;
    void *obj1;
    int r0;
    int r1;

    if (func_00154408(self) == 0) {
        return 0;
    }
    func_001DA228((ACHRstat *)self->m_objStat, 0x5F, &dist);
    obj0 = (((GrgWrdGlobal *)&D_007812C0)->m_unk22090 != 0) ? ((GrgWrdGlobal *)&D_007812C0)->m_unk22090->m_objStat100 : 0;
    r0 = func_00169BAC(dist, 3.1415926218032837f, 1, obj0, self->m_objStat);
    obj1 = (((GrgWrdGlobal *)&D_007812C0)->m_unk22094 != 0) ? ((GrgWrdGlobal *)&D_007812C0)->m_unk22094->m_objStat100 : 0;
    r1 = func_00169BAC(dist, 3.1415926218032837f, 1, obj1, self->m_objStat);
    return (r0 != 0) | (r1 != 0);
}

extern "C" int func_00154734(EmyMain *self)
{
    return func_00154668((GrgMain *)self);
}

extern "C" void func_00154748(GrgMain *self)
{
    EmyObjStatView *stat0;
    EmyObjStatView *stat1;

    stat0 = (EmyObjStatView *)self->m_objStat;
    stat0->m_flags &= 0xEFFFFFFF;
    stat1 = (EmyObjStatView *)self->m_objStat;
    stat1->m_flags &= ~0x80;
    self->m_unk240 = 1;
}

void GrgOutCatch::enter()
{
    GrgOutCatch *self = this;
    D_007B205C->m_unk14C = 1;
    func_001D23F8(&D_007812C0, self->m_id, 0);
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int GrgOutCatch::exec()
{
    GrgOutCatch *self = this;
    GrgWrdActor *pc = ((GrgWrdGlobal *)&D_007812C0)->m_unk22090;
    int ret = -1;
    switch (self->m_step) {
    case 0:
        switch (func_001679B4(self, self->m_targetOid, 0, 80.0f, 3.1415926218032837f)) {
        case 0:
            break;
        case 1: {
            float selfPos[4];
            float pcPos[4];
            func_001D890C((ObjStat *)pc, pcPos);
            func_001D890C((ObjStat *)self->m_objStat, selfPos);
            int *sect = func_001D7F48(&D_007812C0, selfPos, 0);
            if (sect == 0) {
                return 0xA;
            }
            int anim;
            if (sect[2] & 0x20000) {
                anim = (selfPos[1] > pcPos[1]) ? 0xB : 0xC;
            } else {
                anim = 0xD;
            }
            if (func_00169BAC(50.0f, 0.7853981405496597f, 0, (void *)self->m_targetOid, (void *)self->m_objStat) != 0) {
                func_001680A0(self, anim, 0);
                ret = 9;
                self->m_step = 1;
            } else {
                func_001680A0(self, 0xE, 0);
                self->m_step = 3;
            }
            break;
        }
        case 2:
            ret = 0xA;
            break;
        }
        break;
    case 1:
        if (GrgAnimDone(&D_007812C0, self)) {
            func_001680A0(self, 0xF, 0x100);
            self->m_step = 2;
        }
        break;
    case 2:
        break;
    case 3:
        if (GrgAnimDone(&D_007812C0, self)) {
            func_00166F50(self, self->m_targetOid, 10.0f);
            self->m_step = 0;
        }
        break;
    }
    return ret;
}

void GrgOutCatch::exit()
{
    func_00166AD0();
}

void GrgOutBitten::enter()
{
    GrgOutBitten *self = this;
    int rnd;

    D_007B205C->m_unk14C = 1;
    rnd = func_0010423C(0x3C, 0xB4);
    self->m_unk38 = 1;
    self->m_unk3C = rnd;
    func_001680A0(self, 0x13, 0x100);
    self->m_step = 0;
}

int GrgOutBitten::exec()
{
    GrgOutBitten *self = this;
    int ret = -1;

    switch (self->m_step) {
        case 0:
            if (--self->m_unk3C != 0) {
                return -1;
            }
            func_001680A0(self, self->m_unk38 == 0 ? 0x16 : 0x14, 0);
            self->m_step = 1;
            break;
        case 1: {
            int res = func_001D19A8(&D_007812C0, self->m_id);
            if (res != 0) {
                ret = 9;
            }
            if (res != 0) {
                self->m_owner->m_actionDone = 1;
            }
            break;
        }
    }
    return ret;
}

void GrgOutBitten::exit()
{
    func_00166AD0();
}

void GrgOutDisappear::enter()
{
    GrgOutDisappear *self = this;
    int res;

    D_007B205C->m_unk14C = 1;
    func_001D23F8(&D_007812C0, self->m_id, 1);
    self->m_unk3C = 0;
    func_001C6CCC(&D_007812C0, 5, &self->m_unk44);
    self->m_unk48 = 0;
    res = func_00154E20(self);
    self->m_step = 0;
    self->m_unk40 = res;
}

// NON_MATCHING: 11/104 differ, 17 edits
#ifdef NON_MATCHING
extern "C" int GrgOutDisappear__vfunc_03(GrgOutDisappear *self)
{
    int area[4];
    float pos[4];
    float rot[4];

    switch (self->m_step) {
    case 0:
        self->m_unk3C++;
        func_001C6CCC(&D_007812C0, 5, area);
        if (self->m_unk48 != 0 || area[0] != self->m_unk44) {
            self->m_unk48 = 0;
            self->m_unk40 = func_00154E20(self);
        }
        if (self->m_unk3C > self->m_unk40) {
            int a = func_00154D78(self);
            int idx = self->m_unk48;
            pos[3] = 0.0f;
            pos[0] = D_002EFC98[a][idx][0];
            pos[1] = D_002EFC98[a][idx][1];
            pos[2] = D_002EFC98[a][idx][2];
            func_001DA740((ACHRstat *)self->m_objStat, 5, pos);
            rot[0] = rot[2] = rot[3] = 0.0f;
            rot[1] = D_002EFC98[a][0][3];
            func_001DA740((ACHRstat *)self->m_objStat, 6, rot);
            func_001D23F8(&D_007812C0, self->m_id, 0);
            self->m_step = 1;
        }
        break;
    case 1:
        if (GrgAnimDone(&D_007812C0, self)) {
            ((GrgMain *)self->m_owner)->m_unk237++;
            return 9;
        }
        break;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/GrgMain", GrgOutDisappear__vfunc_03);
#endif

// D_002EFBC8..D_002EFC48: the end of unk/NorOutAttack's .rodata now (config/splits_manual.tsv)

extern "C" int func_00154D78(GrgOutDisappear *self)
{
    GrgAreaInfo info;
    (void)self;

    func_001C6CCC(&D_007812C0, 5, &info);
    switch (info.m_id) {
        case 0x88:
            return 3;
        case 0x87:
            return 4;
        case 0x89:
            if (info.m_unk18 < 255.0f) {
                return 5;
            }
            return 6;
        case 0x8A:
            return 7;
        case 0x86:
            return 1;
        case 0x85:
            return 2;
        case 0x8B:
            return 8;
        case 0x84:
            return 0;
        default:
            return 0;
    }
}

extern "C" int func_00154E20(GrgOutDisappear *self)
{
    float target[4];
    float pos[4];
    int area = func_00154D78(self);
    int idx = self->m_unk48;
    target[3] = 0.0f;
    target[0] = D_002EFC98[area][idx][0];
    target[1] = D_002EFC98[area][idx][1];
    target[2] = D_002EFC98[area][idx][2];
    func_001D890C((ObjStat *)self->m_objStat, pos);
    float dx = target[0] - pos[0];
    float dz = target[2] - pos[2];
    float half = sqrtf(dx * dx + dz * dz) * 0.5f;
    return func_0010423C((int)(half * 0.7f), (int)(half * 1.3f));
}

void GrgOutDisappear::exit()
{
    GrgOutDisappear *self = this;
    func_00166AD0();
    func_001D23F8(&D_007812C0, self->m_id, 0);
}

void GrgOutEvent::enter()
{
    GrgOutEvent *self = this;
    D_007B205C->m_unk14C = 0;
    func_001D23F8(&D_007812C0, self->m_id, 1);
}

int GrgOutEvent::exec()
{
    return -1;
}

void GrgOutWalk::enter()
{
    GrgOutWalk *self = this;
    short val;

    D_007B205C->m_unk14C = 1;
    val = func_0015558C(self);
    self->m_unk38 = 0;
    self->m_unk3A = val;
    func_00155648(self);
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002EFC80);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002EFC98);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F0118);

extern "C" int GrgOutWalk__vfunc_03(GrgOutWalk *self)
{
    float targetRot[4];
    float pos[4];
    float target[4];
    float rot[4];
    int ret = -1;

    switch (self->m_step) {
    case 0:
        if (GrgMoveDone(self) != 0) {
            self->m_step = func_00155498(self);
        }
        break;
    case 1:
        if (GrgMoveDone(self) != 0) {
            func_001DB71C(D_007812C0.getObjStat(self->m_unk3C), target);
            func_001D890C((ObjStat *)self->m_objStat, pos);
            float yaw = func_0026CB00(target[0] - pos[0], target[2] - pos[2]);
            rot[1] = D_006FBD80.getActor(func_001CBE38((int)&D_007812C0, self->m_id))->func_0010A650();
            float diff = GrgWrapAngle(yaw - rot[1]);
            int dir = (diff < 0.0f) ? 3 : 4;
            func_001F13A8(self->m_id, dir, 0, 1, (diff < 0.0f) ? -diff : diff, 1.0f, 32769.0f);
            self->m_step = 2;
        }
        break;
    case 2:
        if (GrgMoveDone(self) != 0) {
            targetRot[1] = D_006FBD80.getActor(func_001CBE38((int)&D_007812C0, self->m_unk3C))->func_0010A650();
            rot[1] = D_006FBD80.getActor(func_001CBE38((int)&D_007812C0, self->m_id))->func_0010A650();
            float diff = GrgWrapAngle(targetRot[1] - rot[1]);
            int anim;
            if (diff > -1.5707963267948966 && diff < 1.5707963267948966) {
                anim = 0x21;
            } else {
                anim = 0x23;
            }
            func_001680A0(self, anim, 0);
            int chrNo = func_001CBE38((int)&D_007812C0, self->m_unk3C);
            func_00133144(GrgGetScene(&D_006E9840), chrNo, 1, 0, 0, self->m_unk3C, 0.016666694f);
            self->m_step = 3;
        }
        break;
    case 3:
        if (GrgAnimDone(&D_007812C0, self)) {
            ret = 3;
            func_001D23F8(&D_007812C0, self->m_id, 1);
            self->m_step = 6;
        }
        break;
    case 4:
        if (GrgAnimDone(&D_007812C0, self)) {
            if (--self->m_unk39 != 0) {
                func_001680A0(self, func_0010423C(0x2A, 0x2B), 0);
            } else {
                func_001680A0(self, 0x29, 0);
                self->m_step = 5;
            }
        }
        break;
    case 5:
        if (GrgAnimDone(&D_007812C0, self)) {
            self->m_step = func_00155498(self);
        }
        break;
    case 6:
        break;
    }
    return ret;
}

extern "C" int func_00155498(GrgOutWalk *self)
{
    int r = func_0010423C(0, D_002F0410[(unsigned short)self->m_unk3A][2]);
    unsigned short idx = (unsigned short)self->m_unk3A;
    if (r < D_002F0410[idx][0]) {
        if (func_00155648(self) != 0) {
            return 0;
        }
        return func_00155BB4(self);
    }
    if (r < D_002F0410[idx][1]) {
        if (func_0015582C(self) != 0) {
            return 1;
        }
        if (func_00155648(self) != 0) {
            return 0;
        }
        return func_00155BB4(self);
    }
    return func_00155BB4(self);
}

extern "C" short func_0015558C(GrgOutWalk *self)
{
    int id;
    float pos[4];

    func_001DA228((ACHRstat *)self->m_objStat, 8, &id);
    func_001D890C((ObjStat *)self->m_objStat, pos);
    switch (id) {
        case 0x88:
            return 3;
        case 0x87:
            return 4;
        case 0x89:
            if (pos[2] < 260.0f) {
                return 5;
            }
            return 6;
        case 0x8A:
            return 7;
        case 0x86:
            return 1;
        case 0x85:
            return 2;
        case 0x8B:
            return 8;
        case 0x84:
            return 0;
        default:
            return 0;
    }
}

extern "C" int func_00155648(GrgOutWalk *self)
{
    float target[4];
    float pos[4];
    int r = func_0010423C(0, 2);
    if ((signed char)r >= self->m_unk38) {
        r++;
    }
    self->m_unk38 = r;
    target[0] = D_002F01D0[(unsigned short)self->m_unk3A][r][0];
    target[1] = D_002F01D0[(unsigned short)self->m_unk3A][r][1];
    target[2] = D_002F01D0[(unsigned short)self->m_unk3A][r][2];
    target[3] = D_002F01D0[(unsigned short)self->m_unk3A][r][3];
    func_001D890C((ObjStat *)self->m_objStat, pos);
    if (func_0016976C(target, pos) == 0) {
        return 0;
    }
    ACHRstat *obj = (ACHRstat *)self->m_objStat;
    int *taskId = &obj->m_moveTaskID;
    int a = 2;
    int b = 3;
    int c = 4;
    float d = 1.0f;
    float e = 1.0f;
    func_001DA740(obj, 0x1100, &a);
    func_001DA740(obj, 0x1102, &b);
    func_001DA740(obj, 0x1101, &c);
    func_001DA740(obj, 0x1103, &d);
    func_001DA740(obj, 0x1104, &e);
    if (func_001E7D7C(&D_007A3D80, *taskId) != 0) {
        func_001E7724(&D_007A3D80, *taskId);
        *taskId = -1;
    }
    void *task = operator new(0xC0);
    func_001E9A3C(task, self->m_id, 0xD, target, 0, 1.0f, 1.0f / 60.0f);
    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, taskId, 0x11);
    return 1;
}

extern "C" int func_0015582C(GrgOutWalk *self)
{
    float target[4];
    GamVec3 pos;
    GamDynPool<ObjStat *> list(0x40);
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;
    int count;
    int limit;

    func_001D35AC(&D_007812C0, &pos, &list, 9, 0, 0, 1000.0f);
    it = list.begin();
    end = list.end();
    limit = D_002F08B0[(unsigned short)self->m_unk3A][func_0010423C(0, 0x40)];
    count = 0;
    for (; it != end; it++) {
        if ((*it)->m_oid == 0) {
            continue;
        }
        if (count == limit) {
            break;
        }
        count++;
    }
    self->m_unk3C = (*it)->m_oid;
    if (self->m_unk3C == 0) {
        return 0;
    }
    target[0] = D_002F0430[(unsigned short)self->m_unk3A][limit][0];
    target[1] = D_002F0430[(unsigned short)self->m_unk3A][limit][1];
    target[2] = D_002F0430[(unsigned short)self->m_unk3A][limit][2];
    target[3] = D_002F0430[(unsigned short)self->m_unk3A][limit][3];

    ACHRstat *obj = (ACHRstat *)self->m_objStat;
    int *taskId = &obj->m_moveTaskID;
    int a = 2;
    int b = 3;
    int c = 4;
    float d = 1.0f;
    float e = 1.0f;
    func_001DA740(obj, 0x1100, &a);
    func_001DA740(obj, 0x1102, &b);
    func_001DA740(obj, 0x1101, &c);
    func_001DA740(obj, 0x1103, &d);
    func_001DA740(obj, 0x1104, &e);
    if (func_001E7D7C(&D_007A3D80, *taskId) != 0) {
        func_001E7724(&D_007A3D80, *taskId);
        *taskId = -1;
    }
    void *task = operator new(0xC0);
    func_001E9A3C(task, self->m_id, 0xD, target, 0, 1.0f, 1.0f / 60.0f);
    func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)task, 0, taskId, 0x11);
    return 1;
}

extern "C" int func_00155BB4(GrgOutWalk *self)
{
    self->m_unk39 = func_0010423C(2, 6);
    func_001680A0(self, 0x28, 0);
    return 4U;
}

void GrgOutWalk::exit()
{
    func_00166AD0();
}

void GrgOutTest::enter()
{
    GrgOutTest *self = this;
    D_007B205C->m_unk14C = 1;
    self->m_step = 0;
}

int GrgOutTest::exec()
{
    GrgOutTest *self = this;
    switch (self->m_step) {
    case 0:
        func_001680A0(self, 0x15, 0);
        self->m_step = 1;
        break;
    case 1:
        if (GrgAnimDone(&D_007812C0, self)) {
            func_001680A0(self, 0x16, 0);
            self->m_step = 2;
        }
        break;
    case 2:
        if (GrgAnimDone(&D_007812C0, self)) {
            func_001680A0(self, 0x15, 0);
            self->m_step = 1;
        }
        break;
    case 3:
        if (GrgAnimDone(&D_007812C0, self)) {
            self->m_step = 1;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F01C0);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F01D0);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F0410);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F0430);

INCLUDE_RODATA("asm/nonmatchings/unk/GrgMain", D_002F08B0);
