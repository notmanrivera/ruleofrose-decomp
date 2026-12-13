#include "include_asm.h"
#include "emy/emy.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
struct BdsDeadVec4 {
    long long xy;
    int z;
    int w;
};
struct BdsDeadEffParam {
    int m_kind;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    BdsDeadVec4 m_pos;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
struct BdsOutDead : EmyOut {
    void enter();
    int exec();
    void exit();
};
extern char D_006FBD80[];
extern "C" int func_00176CC8(void *, void *);
extern "C" void func_00165570(void *);
extern "C" void func_001687BC(EmyOut *, int, int);
extern "C" void func_00166A1C(EmyOut *, int, void *, EmyMain *);
extern int _vt$10BdsOutWalk;
extern int _vt$12BdsOutSearch;
extern int _vt$9BdsOutAtk;
extern int _vt$9BdsOutWin;
extern int _vt$12BdsOutStared;
extern int _vt$10BdsOutDead;

struct BdsVtblEntry {
    short m_delta;
    short m_pad;
    int m_fn;
};

struct BdsStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_table;
};

struct BdsDogSlot {
    unsigned char m_pad00[0x4D0];
};
STATIC_ASSERT(sizeof(BdsDogSlot) == 0x4D0, BdsDogSlot_size);

struct BdsMagSystem {
    unsigned char m_pad00[0x14E60];
    BdsDogSlot m_actors[1];
};

struct BdsMain : EmyMain {
    unsigned char m_unk204;             // +0x204
    unsigned char m_unk205;             // +0x205
    unsigned char m_pad206[2];          // +0x206..+0x207
    int m_unk208;                       // +0x208
    int m_unk20C;                       // +0x20C
    int m_unk210;                       // +0x210
    int m_unk214;                       // +0x214
    int m_unk218;                       // +0x218
    int m_unk21C;                       // +0x21C

    ~BdsMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(BdsMain) == 0x220, BdsMain_size);

struct BdsOutWalk : EmyOut {
    int m_unk38;                        // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutWalk) == 0x3C, BdsOutWalk_size);

struct BdsOutStared : EmyOut {
    unsigned short m_unk38;             // +0x38
    unsigned short m_pad3A;             // +0x3A

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutStared) == 0x3C, BdsOutStared_size);

struct BdsOutSearch : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct BdsOutAtk : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutAtk) == 0x44, BdsOutAtk_size);

struct BdsOutWin : EmyOut {
    float m_unk38;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(BdsOutWin) == 0x3C, BdsOutWin_size);

extern int _vt$7BdsMain;
extern BdsMagSystem *g_magSystem asm("_9MagSystem$m_current_system");

extern "C" int X_EmyMain__vfunc_01(EmyMain *, int) asm("EmyMain__vfunc_01");
extern "C" int func_0010423C(int, int);
extern "C" float func_0010A650__8DogActor(void *);
extern "C" int func_00118FEC__9MagSystem(void *);
extern "C" int func_00144244(void);
extern "C" int func_0014A21C(BdsMain *);
extern "C" int func_0014A230(BdsMain *);
extern "C" int func_0014A240(BdsMain *);
extern "C" int func_0014A268(BdsMain *);
extern "C" void func_0014A450(BdsOutWalk *, float *);
extern "C" void func_0014A700(BdsOutWalk *, int);
extern "C" void func_0014A78C(BdsOutWalk *, int);
extern "C" void func_0014A814(BdsOutWalk *, int);
extern "C" int func_0014A9E8(BdsOutStared *, float *, float);
extern "C" void func_001670DC(BdsOutWalk *, float *, float);
extern "C" float func_00169A14(float *);
extern "C" int func_001D19A8(void *, unsigned int);
extern "C" int func_00165734(...);
extern "C" int func_00166AD0(...);
extern "C" int func_00166B74(EmyOut *, void *);
extern "C" int func_00166DA4(EmyOut *, int);
extern "C" int func_00166F50(EmyOut *, int, float);
extern "C" int func_001679B4(EmyOut *, int, int, float, float);
extern "C" int func_001680A0(EmyOut *, int, int);
extern "C" int func_001693EC(EmyOut *, int, int, int);
extern "C" int func_0016947C(EmyOut *);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" int func_0016968C(void *, int);
extern "C" int func_00169BAC(float, float, int, void *, void *);
extern "C" int func_0016A7AC(void *);
extern "C" int func_00180EEC(void *, int, int);
extern "C" int func_001DA228(void *, int, void *);
extern "C" int func_001F13A8(int, int, int, int, float, float, float);
extern "C" int func_001F603C(int, int, int, int, float, float, int);
extern "C" int func_00202F10(void *);
extern "C" float func_0026CB00(float, float);

extern int D_007B2580;

extern "C" void func_00149D18(BdsMain *self)
{
    register int c20 PS2_REG("$3") = 0x20;
    register int one PS2_REG("$2") = 1;
    register int three PS2_REG("$5") = 3;
    EmyOut *out;

    ((int *)self->m_padEC)[7] = c20;
    ((int *)self->m_padEC)[2] = three;
    ((int *)self->m_padEC)[3] = three;
    ((int *)self->m_padEC)[4] = three;
    ((int *)self->m_padEC)[5] = three;
    self->m_unk204 = 0;
    self->m_unk205 = 0;
    ((int *)self->m_padEC)[0] = one;
    ((int *)self->m_padEC)[1] = one;
    ((int *)self->m_padEC)[8] = one;
    ((int *)self->m_padEC)[9] = one;
    self->m_stateFlags[5] = one;
    self->m_stateFlags[3] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[6] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[1] = 0;

    out = (EmyOut *)__builtin_new(0x4C);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10BdsOutWalk;
    self->m_unk48[1] = out;

    out = (EmyOut *)__builtin_new(0x38);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12BdsOutSearch;
    self->m_unk48[2] = out;

    out = (EmyOut *)__builtin_new(0x44);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9BdsOutAtk;
    self->m_unk48[3] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9BdsOutWin;
    self->m_unk48[4] = out;

    out = (EmyOut *)__builtin_new(0x3C);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12BdsOutStared;
    self->m_unk48[5] = out;

    out = (EmyOut *)__builtin_new(0x38);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10BdsOutDead;
    self->m_unk48[6] = out;
}

BdsMain::~BdsMain()
{
    m_vtbl = &_vt$7BdsMain;
    X_EmyMain__vfunc_01(this, 0);
}

extern "C" void BdsMain__vfunc_04(BdsMain *self)
{
    if (self->m_unk28 && self->m_unk2C && self->m_nextState == -1) {
        if (self->m_unk208) {
            if (!func_0014A21C(self)) {
                if (self->m_unk205) {
                    self->m_nextState = 0;
                    self->m_unk205 = 0;
                }
                return;
            }
            self->m_unk205 = 1;
        }
        if (self->m_unk20C && func_0014A230(self)) {
            self->m_nextState = 1;
        } else if (self->m_unk210 && (self->m_flags30 & 1)) {
            self->m_nextState = 2;
        } else {
            int result = func_0014A268(self);
            if (self->m_unk204) {
                if (!result) {
                    self->m_unk204 = 0;
                    if (self->m_unk218) {
                        self->m_nextState = 4;
                        return;
                    }
                }
            } else if (result) {
                self->m_unk204 = 1;
                if (self->m_unk214) {
                    self->m_nextState = 3;
                    return;
                }
                goto fallback;
            }
fallback:
            if (self->m_unk21C && func_0014A240(self)) {
                self->m_nextState = 5;
            } else {
                return;
            }
        }
    }
}

void BdsMain::updateState()
{
    BdsMain *self = this;
    self->m_stateChanged = 0;
    int flags = self->m_flags30;
    if (flags & 2) {
        int next = 6;
        EmyBrainView *brain = (EmyBrainView *)self->m_brain;
        self->m_curState = next;
        brain->m_state = next;
        self->m_stateChanged = 1;
    } else if (self->m_nextState != -1) {
        int next = func_0016968C(self->m_brain, self->m_nextState);
        self->m_unk205 = 0;
        self->m_unk204 = 0;
        if (next != 0) {
            self->m_curState = next;
            self->m_stateChanged = 1;
        } else {
            ((EmyBrainView *)self->m_brain)->m_state = self->m_curState;
        }
    } else if (flags & 1) {
        ((EmyBrainView *)self->m_brain)->m_state = self->m_curState;
        self->m_stateChanged = 1;
    }
    self->m_flags30 = 0;
}

void BdsMain::execState()
{
    BdsMain *self = this;
    EmyOut *curOut;
    BdsVtblEntry *vt;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (BdsVtblEntry *)((char *)curOut->m_vtbl + 0x20);
        ((void (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
        vt = (BdsVtblEntry *)((char *)self->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (BdsVtblEntry *)((char *)curOut->m_vtbl + 0x18);
    self->m_nextState = ((int (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
}

static inline bool BdsStateBelowLimit(int state) { return state < 7; }
static inline void BdsWriteFlag(char *slot, int value) { *(int *)(slot + 0x200) = value; }
static inline void BdsWriteStateFlag(int self, int index, int value) { char *slot = (char *)((index * 4) + self); BdsWriteFlag(slot, value); }

int BdsMain::enterState()
{
    BdsMain *self = this;
    int cur;
    EmyOut *obj;
    BdsVtblEntry *vt;
    BdsStateTable *tbl;
    unsigned char count;
    register signed char *base PS2_REG("$7");

    cur = self->m_curState;
    if (BdsStateBelowLimit(cur) && (cur > 0)) {
        obj = ((EmyOut **)self->m_unk48)[cur];
        self->m_curOut = obj;
        vt = (BdsVtblEntry *)((char *)obj->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)obj + vt->m_delta);
    }
    tbl = (BdsStateTable *)self->m_unkE8;
    count = tbl->m_count;
    base = tbl->m_table;
    base += self->m_curState * count;
    for (int i = 0; i < count; ++i) {
        if (base[i] != 0) {
            BdsWriteStateFlag((int)((char *)self + 8), i, 1);
        } else {
            BdsWriteStateFlag((int)((char *)self + 8), i, 0);
        }
    }
    return 0;
}

extern "C" int func_0014A21C(BdsMain *)
{
    return func_00165734();
}

extern "C" int func_0014A230(BdsMain *)
{
    volatile int unused[12];
    (void)unused;
    return 0;
}

extern "C" int func_0014A240(BdsMain *)
{
    return func_00118FEC__9MagSystem(&D_006E9840) == 4;
}

extern "C" int func_0014A268(BdsMain *self)
{
    float dist = 0.0f;
    void *obj;

    func_001DA228(self->m_objStat, 0x5F, &dist);
    obj = (D_007A3350 != 0) ? (void *)D_007A3350->m_oid : 0;
    return func_00169BAC(dist, 3.1415926218032837f, 1, obj, self->m_objStat);
}

void BdsOutWalk::enter()
{
    BdsOutWalk *self = this;
    func_0014A78C(self, 1);
    self->m_unk04 = 0;
}

static inline int checkHitWalk(BdsOutWalk *self)
{
    int r = func_001D19A8(&D_007812C0, self->m_unk00);
    if (r) {
        self->m_owner->m_unk2C = 1;
    }
    return r;
}

int BdsOutWalk::exec()
{
    BdsOutWalk *self = this;
    float vec[4];
    int step = self->m_unk04;
    self->m_unk38++;

    switch (step) {
    case 0: {
        int r = func_0010423C(1, 0x64);
        if (r < 0x51) {
            func_0014A450(self, vec);
            if (func_00169A14(vec) >= 100.0f) {
                func_001670DC(self, vec, 0.0f);
                func_0014A814(self, 1);
                break;
            }
        }
        func_0014A700(self, r);
        break;
    }
    case 1:
        if (self->m_unk24 != 0) {
            func_00202F10(self->m_owner->m_unk1F0);
            func_0014A814(self, 0);
        }
        break;
    case 2:
        if (self->m_unk38 >= 0x1E) {
            func_0014A814(self, 0);
        }
        break;
    case 3:
        if (checkHitWalk(self) != 0) {
            func_0014A814(self, 0);
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF568);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF578);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF588);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF598);

// NON_MATCHING: 2/172 differ, 5 edits
#ifdef NON_MATCHING
extern "C" float func_001044B8(float, float);
extern "C" int func_0016976C(const float *, const float *);
static inline void BdsCopyVec4(float *dst, const float *src) { int n = 4; while (n--) *dst++ = *src++; }
extern "C" void func_0014A450(BdsOutWalk *self, float *out)
{
    float scales[4] = { 1.0f, 0.7f, 0.4f, 0.1f };
    float pos[4];
    float selfPos[4];
    register float *pSelfPos PS2_REG("$19") = selfPos;
    float cand[4];
    float rx[4];
    float rz[4];
    int i;
    float *pScales;
    register float minR PS2_REG("$f20");
    register float maxR PS2_REG("$f21");

    func_00166B74(self, pSelfPos);
    minR = -500.0f;
    maxR = 500.0f;
    func_001DA228((void *)self->m_unk08, 0x59, pos);
    rx[0] = func_001044B8(minR, maxR);
    rz[0] = func_001044B8(minR, maxR);
    for (i = 0; i < 4; i++) {
        rx[1] = rx[0] * scales[i];
        rz[1] = rz[0] * scales[i];
        BdsCopyVec4(cand, pos);
        cand[0] += rx[1];
        cand[2] += rz[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] - rx[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
        cand[2] = pos[2] - rz[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
        cand[0] = pos[0] + rx[1];
        if (func_0016976C(pSelfPos, cand) != 0) {
            BdsCopyVec4(out, cand);
            return;
        }
    }
    BdsCopyVec4(out, pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/BdsMain", func_0014A450);
#endif

extern "C" void func_0014A700(BdsOutWalk *self, int arg1)
{
    if (arg1 < 0x56) {
        int r = func_0010423C(1, 0x64);
        func_0014A78C(self, (r < 0x1F) ? 1 : ((r < 0x3D) ? 0x1C : 0x1D));
        return func_0014A814(self, 2);
    }
    func_001680A0(self, 0x14, 0);
    func_0014A814(self, 3);
}

extern "C" void func_0014A78C(BdsOutWalk *self, int anim)
{
    float v;

    v = self->m_owner->m_unk1C4;
    if (v != 0.0f) {
        v = v * 0.016666666f;
    } else {
        v = 0.016666666f;
    }
    func_001F603C(self->m_unk00, anim, -1, 0x100, v, 32769.0f, 1);
}

void BdsOutWalk::exit()
{
    func_00166AD0();
}

extern "C" void func_0014A814(BdsOutWalk *self, int state)
{
    if (self->m_unk04 != state) {
        self->m_unk04 = state;
        self->m_unk38 = 0;
    }
}

void BdsOutStared::enter()
{
    BdsOutStared *self = this;
    BdsVtblEntry *vt;

    self->m_unk04 = 0;
    vt = (BdsVtblEntry *)((char *)self->m_vtbl + 0x18);
    ((int (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
}

int BdsOutStared::exec()
{
    BdsOutStared *self = this;
    float ang;

    switch (self->m_unk04) {
        case 0:
            if (func_0014A9E8(self, &ang, 0.52359876f) == 0) {
                func_001F13A8(self->m_unk00, (ang >= 0.0f) ? 9 : 8, 0, 1, ang, 1.5f, 32769.0f);
                self->m_unk04 = 1;
            } else {
                func_001680A0(self, 0x17, 0x100);
                self->m_unk04 = 2;
            }
            break;
        case 1:
            if (func_00144244() == 0) {
                return 6;
            }
            if (self->m_unk24 != 0) {
                func_001680A0(self, 0x17, 0x100);
                self->m_unk04 = 2;
            }
            break;
        case 2:
            if (func_00144244() != 0) {
                return -1;
            }
            self->m_unk38 = 0;
            self->m_unk04 = 3;
            break;
        case 3:
            func_001693EC(self, 8, 0x18, 9);
            if (func_00144244() == 0) {
                self->m_unk04 = 0;
                break;
            }
            if (++self->m_unk38 >= 0x3C) {
                func_0016947C(self);
                return 6;
            }
            break;
    }
    return -1;
}

void BdsOutStared::exit()
{
    func_00166AD0();
}

extern "C" int func_0014A9E8(BdsOutStared *self, float *outAngle, float limit)
{
    float posA[4];
    float posB[4];
    float yaw;
    float ang;
    float half;

    func_00166B74(self, posA);
    func_0016A7AC(posB);
    yaw = func_0010A650__8DogActor(&g_magSystem->m_actors[((EmyObjStatView *)self->m_unk08)->m_actorId]);
    ang = func_0026CB00(posB[0] - posA[0], posB[2] - posA[2]) - yaw;
    if (ang < -3.14159265358979323846) {
        ang += 6.28318530717958647692;
    }
    if (ang > 3.14159265358979323846) {
        ang -= 6.28318530717958647692;
    }
    if (outAngle != 0) {
        *outAngle = ang;
    }
    half = limit * 0.5f;
    {
        int ret = 0;
        if (-half <= ang && ang <= half) {
            ret = 1;
        }
        return ret;
    }
}

void BdsOutSearch::enter()
{
    BdsOutSearch *self = this;
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_unk14, 10.0f);
}

int BdsOutSearch::exec()
{
    BdsOutSearch *self = this;
    int next;
    int result = func_001679B4(self, self->m_unk14, 0, 200.0f, 3.1415926218032837f);
    switch (result) {
        case 0:
            next = -1;
            break;
        case 1:
            next = 6;
            func_00202F10(self->m_owner->m_unk1F0);
            break;
        case 2:
            next = 4;
            func_00202F10(self->m_owner->m_unk1F0);
            break;
        default:
            next = 7;
            func_00202F10(self->m_owner->m_unk1F0);
            break;
    }
    return next;
}

void BdsOutSearch::exit()
{
    func_00166AD0();
}

void BdsOutAtk::enter()
{
    BdsOutAtk *self = this;
    self->m_unk40 = 0;
    self->m_unk3C = 0;
    func_00166DA4(self, 0x64);
    self->m_unk04 = 0;
    func_00166F50(self, self->m_unk14, 75.0f);
    self->m_unk38 = 0;
    func_001694CC(self, 0xB);
}

INCLUDE_ASM("asm/nonmatchings/unk/BdsMain", BdsOutAtk__vfunc_03);

void BdsOutAtk::exit()
{
    func_00166AD0();
}

void BdsOutWin::enter()
{
    BdsOutWin *self = this;
    int id;

    func_001680A0(self, 0x15, 0x100);
    id = func_001694CC(self, 0xD);
    self->m_unk2C = id;
    func_00180EEC(&D_007B2580, id, 1);
    self->m_unk04 = 1;
}

int BdsOutWin::exec()
{
    BdsOutWin *self = this;
    if ((self->m_unk04 == 0) && (func_001679B4(self, self->m_unk14, 1, self->m_unk38, 0.7853981405496597f) != 0)) {
        func_00202F10(self->m_owner->m_unk1F0);
        self->m_unk04 = 1;
    }
    return -1;
}

void BdsOutWin::exit()
{
    func_00166AD0();
}

void BdsOutDead::enter()
{
    BdsOutDead *self = this;
    BdsDeadVec4 vec;
    BdsDeadEffParam param;
    int off = 0x837E0;

    func_001DA228((void *)self->m_unk08, 5, &vec);
    {
        float f1 = -1.0f;
        long long xy = vec.xy;
        int z = vec.z;
        float f0 = 100.0f;
        int kind = 3;

        param.m_pos.xy = xy;
        param.m_pos.z = z;
        param.m_kind = kind;
        param.m_rot[0] = f1;
        param.m_rot[2] = f0;
    }
    register int num PS2_REG("$2") = 0x5A;
    param.m_num = num;
    param.m_pos.w = 0;
    param.m_rot[1] = 0.0f;
    param.m_unk08 = 0;
    func_00176CC8(D_006FBD80 + off, &param);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, (unsigned int)self->m_unk00, 0x40);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x10000000);
    func_001D10D0(&D_007812C0, (unsigned int)self->m_unk00, 0x400);
    func_00165570(self->m_owner);
    ((EmyObjStatView *)self->m_unk08)->m_flags |= 0x400;
    ((EmyObjStatView *)self->m_unk08)->m_flags |= 0x2000;
    func_001687BC(self, (self->m_owner->m_unk18 != 0) ? 0xA : 0xB, 0x100);
}

int BdsOutDead::exec()
{
    return -1;
}

void BdsOutDead::exit()
{
    func_00166AD0();
}

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5C8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5D8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5E8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF5F8);

INCLUDE_RODATA("asm/nonmatchings/unk/BdsMain", D_002EF608);
