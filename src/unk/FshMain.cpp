#include "include_asm.h"
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "mag/magsystem.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
extern "C" void func_00166B74(EmyOut *, float *);
extern "C" float func_0026CB00(float, float);
static inline float fshWrapAngle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 2.0 * 3.14159265358979323846;
    }
    if (a > 3.14159265358979323846) {
        a -= 2.0 * 3.14159265358979323846;
    }
    return a;
}
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

struct FshVtblEntry {
    short m_delta;
    short m_pad;
    int m_fn;
};

struct FshStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_table;
};

struct FshActorPtr {
    unsigned char m_pad00[0x100];
    void *m_objStat100;                 // +0x100 (ACHRstat::m_oid)
};

struct FshWrdGlobal {
    unsigned char m_pad00[0x22090];
    FshActorPtr *m_pc;                  // +0x22090 (GamMan::m_pc)
    FshActorPtr *m_dog;                 // +0x22094 (GamMan::m_dog)
};

struct FshGlobalB {
    int m_unk00[0x33];
    int m_killCounts[1];                // +0xCC
};

struct FshObjStatView {
    unsigned char m_pad00[0x120];
    int m_flags;                        // +0x120
    unsigned char m_pad124[0x18];
    int m_unk13C;                       // +0x13C
    unsigned char m_pad140[0x2AC];
    int m_partsFlags;                   // +0x3EC
};

struct FshMain : EmyMain {
    int m_unk204;                       // +0x204
    int m_unk208;                       // +0x208
    int m_unk20C;                       // +0x20C
    int m_unk210;                       // +0x210
    int m_unk214;                       // +0x214
    int m_unk218;                       // +0x218
    int m_unk21C;                       // +0x21C
    int m_unk220;                       // +0x220
    int m_unk224;                       // +0x224
    int m_unk228;                       // +0x228
    int m_unk22C;                       // +0x22C
    int m_unk230;                       // +0x230
    int m_unk234;                       // +0x234
    int m_unk238;                       // +0x238
    int m_unk23C;                       // +0x23C
    int m_unk240;                       // +0x240
    int m_unk244;                       // +0x244
    int m_unk248;                       // +0x248
    int m_unk24C;                       // +0x24C
    unsigned char m_pad250[8];          // +0x250..+0x257
    signed char m_unk258;               // +0x258
    unsigned char m_unk259;             // +0x259
    unsigned char m_pad25A[2];          // +0x25A..+0x25B

    ~FshMain();
    void updateState();
    void execState();
    int enterState();
};
STATIC_ASSERT(sizeof(FshMain) == 0x25C, FshMain_size);

struct FshOutDisappear : EmyOut {
    void enter();
    void exit();
};

struct FshOutAppear : EmyOut {
    void enter();
};

struct FshOutAtk : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    unsigned short m_unk40;             // +0x40
    unsigned short m_unk42;             // +0x42
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
    int m_unk54;                        // +0x54
    int m_unk58;                        // +0x58

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutAtk) == 0x5C, FshOutAtk_size);

struct FshOutWait : EmyOut {
    void enter();
    int exec();
};

struct FshOutWalk : EmyOut {
    int m_unk38;                        // +0x38

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutWalk) == 0x3C, FshOutWalk_size);

struct FshOutSerch : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct FshOutRound : EmyOut {
    void enter();
    int exec();
    void exit();
};

struct FshOutStared : EmyOut {
    unsigned short m_unk38;             // +0x38
    unsigned short m_unk3A;             // +0x3A
    int m_unk3C;                        // +0x3C

    void enter();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutStared) == 0x40, FshOutStared_size);

struct FshOutCollision : EmyOut {
    void enter();
    int exec();
};

struct FshOutWin : EmyOut {
    float m_unk38;                      // +0x38

    void enter();
    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutWin) == 0x3C, FshOutWin_size);

struct FshOutTest : EmyOut {
    void enter();
    int exec();
};

struct FshOutDead : EmyOut {
    int m_unk38;                        // +0x38

    int exec();
    void exit();
};
STATIC_ASSERT(sizeof(FshOutDead) == 0x3C, FshOutDead_size);

extern int _vt$7FshMain;
extern int _vt$15FshOutDisappear;
extern int _vt$12FshOutAppear;
extern int _vt$9FshOutAtk;
extern int _vt$10FshOutDead;
extern int _vt$12FshOutStared;
extern int _vt$15FshOutCollision;
extern int _vt$9FshOutWin;
extern int _vt$11FshOutSerch;
extern int _vt$11FshOutRound;
extern int _vt$10FshOutWalk;
extern int _vt$10FshOutWait;
extern int _vt$10FshOutTest;
void *operator new(unsigned int size);

extern "C" int X_dtor_7EmyMain(EmyMain *, int) asm("_$_7EmyMain");
extern "C" int func_0010423C(int, int);
extern "C" float func_001044B8(float, float);
extern "C" int func_00169BAC(int, int, void *, float, float);
extern "C" void func_001DA228(ACHRstat *, int, void *);
extern "C" int func_001442A4(void);
extern "C" int func_00144244(void);
extern "C" int func_001693EC(EmyOut *, int, int, int);
extern "C" void func_001570FC(FshOutAtk *self);
extern "C" int func_00157230(FshOutAtk *, int, void *);
extern "C" int func_00165280(FshMain *, void *);
extern "C" int func_00165398(EmyMain *, int, int, int);
extern "C" int func_00165734(...);
extern "C" int func_00165794(...);
extern "C" int func_00165A68(...);
extern "C" int func_00165AA8(...);
extern "C" int func_00165D38(...);
extern "C" int func_00165D7C(...);
extern "C" int func_00166004(...);
extern "C" int func_00166198(...);
extern "C" int func_00166AD0(...);
extern "C" int func_00166DA4(EmyOut *, int);
extern "C" int func_00166F50(EmyOut *, int, float);
extern "C" int func_00167230(EmyOut *, int, float);
extern "C" int func_001679B4(EmyOut *, int, int, float, float);
extern "C" int func_001680A0(EmyOut *, int, int);
extern "C" int func_001682B0(...);
extern "C" int func_001689E8(EmyOut *);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" int func_0016968C(void *, int);
extern "C" int func_00169A98(void *, void *, float);
extern "C" int func_0016A6B4(void *);
struct SndMan;
extern "C" int func_00180CA8(SndMan *, int);
extern "C" int func_00180EEC(void *, int, int);
extern "C" int func_001D19A8(void *, int);
extern "C" int func_001D23F8(void *, int, int);
extern "C" float func_001D4A3C(void *, int, int);
extern "C" void func_001DA740(ACHRstat *, int, void *);
extern "C" int func_001FAC60(unsigned int, int, int, int, int, unsigned int, int);

extern FshGlobalB *D_007B205C;
extern int D_007B2580;
extern const int D_002F0BF8[];
extern const int D_002F0C08[];
extern const int D_002F0C18[];
extern const unsigned short D_002F0C78[];

static inline int FshAnimDone(EmyOut *self)
{
    int r = func_001D19A8(&D_007812C0, self->m_id);
    if (r != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return r;
}

FshMain::~FshMain()
{
    m_vtbl = &_vt$7FshMain;
    X_dtor_7EmyMain(this, 0);
}

extern "C" int func_00156298(FshMain *self);
extern "C" int func_001562AC(FshMain *self);
extern "C" int func_0015640C(FshMain *self);
extern "C" int func_001564C0(FshMain *self);
extern "C" int func_001564D4(FshMain *self);
extern "C" int func_001564E8(FshMain *self);
extern "C" int func_001564FC(FshMain *self);
extern "C" int func_00156510(FshMain *self);
extern "C" int func_00156524(FshMain *self);
extern "C" int func_00156538(FshMain *self);
extern "C" int func_0015654C(FshMain *self);
extern "C" int func_00156578(FshMain *self);
extern "C" int func_001565A4(FshMain *self);
extern "C" int func_001565B4(FshMain *self);
extern "C" int func_001565E0(FshMain *self);
extern "C" int func_0015660C(void);

extern "C" void FshMain__vfunc_04(FshMain *self)
{
    unsigned char temp_v0;
    int temp_v1;

    if ((self->m_thinkEnable != 0) && (self->m_actionDone != 0) && (self->m_nextState == -1)) {
        if ((self->m_unk24C != 0) && (func_0015660C() != 0)) {
            self->m_nextState = 0x12;
        }
        if ((self->m_unk248 != 0) && (func_001565E0(self) != 0)) {
            self->m_nextState = 0x11;
        }
        if ((self->m_unk244 != 0) && (func_001565B4(self) != 0)) {
            self->m_nextState = 0x10;
        }
        if ((self->m_unk240 != 0) && (func_001565A4(self) != 0)) {
            self->m_nextState = 0xF;
        }
        if ((self->m_unk23C != 0) && (func_00156578(self) != 0)) {
            self->m_nextState = 0xE;
        }
        if ((self->m_unk238 != 0) && (func_0015654C(self) != 0)) {
            self->m_nextState = 0xD;
        }
        if ((self->m_unk234 != 0) && (func_00156538(self) != 0)) {
            self->m_nextState = 0xC;
        }
        if ((self->m_unk230 != 0) && (func_00156524(self) != 0)) {
            self->m_nextState = 0xB;
        }
        temp_v1 = func_001562AC(self);
        if (self->m_unk259 != 0) {
            temp_v0 = (unsigned char)(self->m_unk259 = temp_v1);
            if (temp_v0 == 0) {
                if (self->m_unk218 != 0) {
                    self->m_nextState = 5;
                }
            } else {
                if ((self->m_unk22C != 0) && (func_00156510(self) != 0)) {
                    self->m_nextState = 0xA;
                }
                if ((self->m_unk228 != 0) && (func_001564FC(self) != 0)) {
                    self->m_nextState = 9;
                }
                if ((self->m_unk224 != 0) && (func_001564E8(self) != 0)) {
                    self->m_nextState = 8;
                }
                if ((self->m_unk220 != 0) && (func_001564D4(self) != 0)) {
                    self->m_nextState = 7;
                }
                if (self->m_unk21C != 0) {
                    if (func_001564C0(self) != 0) {
                        self->m_nextState = 6;
                    }
                }
            }
        } else {
            temp_v0 = (unsigned char)(self->m_unk259 = temp_v1);
            if (temp_v0 != 0) {
                if (self->m_unk214 != 0) {
                    self->m_nextState = 4;
                }
            }
        }
        if ((self->m_unk210 != 0) && (func_0015640C(self) != 0)) {
            self->m_nextState = 3;
        }
        if ((self->m_unk20C != 0) && (self->m_flags30 & 1)) {
            self->m_nextState = 2;
        }
        if ((self->m_unk208 != 0) && (func_00156298(self) != 0)) {
            self->m_nextState = 1;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0AF0);

void FshMain::updateState()
{
    FshMain *self = this;
    int next;
    int flags;
    int res;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 4;
        self->m_brain->m_state = 4;
        self->m_stateChanged = 1;
        self->m_flags30 = 0;
    } else if ((next = self->m_nextState) != -1) {
        self->m_flags30 = 0;
        res = func_0016968C(self->m_brain, next);
        switch (res) {
            case 0:
            case 1:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                break;
            case 2:
                if (self->m_unk0C != 0) {
                    res = func_0016968C(self->m_brain, 0x14);
                }
                break;
        }
        self->m_unk258 = 0;
        self->m_unk259 = 0;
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
    self->m_flags30 = 0;
}

void FshMain::execState()
{
    FshMain *self = this;
    EmyOut *curOut;
    FshVtblEntry *vt;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (FshVtblEntry *)((char *)curOut->m_vtbl + 0x20);
        ((void (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
        vt = (FshVtblEntry *)((char *)self->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (FshVtblEntry *)((char *)curOut->m_vtbl + 0x18);
    self->m_nextState = ((int (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
}

int FshMain::enterState()
{
    FshMain *self = this;
    int v;
    EmyOut *obj;
    FshVtblEntry *vt;
    register FshStateTable *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;
    int *dst;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 0xD) {
                obj = ((EmyOut **)self->m_outs)[v];
                self->m_curOut = obj;
                vt = (FshVtblEntry *)((char *)obj->m_vtbl + 0x10);
                ((void (*)(void *))vt->m_fn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    tbl = (FshStateTable *)self->m_stateTable;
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

extern "C" int func_00156284(void)
{
    return func_00165734();
}

extern "C" int func_00156298(FshMain *self)
{
    return func_00165794();
}

static inline int FshHasBit0(FshObjStatView *s)
{
    int v = s->m_partsFlags & 1;
    return v != 0;
}

// NON_MATCHING: 54/88 differ, 8 relocs differ (size 0x160), 20 edits
// Blocker: game has a plain `bnez` with `addiu $v1,$0,1` in the delay slot;
// ours picks `bnel` with the switch's `lui $a0` there, and keeps the full
// D_007812C0 base in $s3 where the game keeps only %hi and re-adds %lo.
#ifdef NON_MATCHING
extern "C" int func_001562AC(FshMain *self)
{
    float dist;
    int mode;
    int oid;
    int r1;
    int r2;

    if (func_00156284() == 0) {
        return 0;
    }
    if (FshHasBit0((FshObjStatView *)self->m_objStat)) {
        goto do_switch;
    }
    if (self->m_curState == 1) {
        goto do_switch;
    }
    func_001DA228((ACHRstat *)self->m_objStat, 0x5F, &dist);
    mode = 1;
    goto call_trg;
do_switch:
    switch (D_006E9840.func_00118FEC()) {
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
call_trg:
    oid = 0;
    if (((FshWrdGlobal *)&D_007812C0)->m_pc != 0) {
        oid = (int)((FshWrdGlobal *)&D_007812C0)->m_pc->m_objStat100;
    }
    {
        register float pi1 PS2_REG("$f13") = 3.1415926218032837f;
        r1 = func_00169BAC(mode, oid, self->m_objStat, dist, pi1);
    }
    oid = 0;
    if (((FshWrdGlobal *)&D_007812C0)->m_dog != 0) {
        oid = (int)((FshWrdGlobal *)&D_007812C0)->m_dog->m_objStat100;
    }
    {
        register float pi2 PS2_REG("$f13") = 3.1415926218032837f;
        r2 = func_00169BAC(mode, oid, self->m_objStat, dist, pi2);
    }
    return (r1 != 0) | (r2 != 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", func_001562AC);
#endif

extern "C" int func_0015640C(FshMain *self)
{
    struct {
        char pad0[16];
        float sp10;
    } stack;
    float radius;
    int target;
    FshActorPtr *pc;

    func_00165280(self, &stack);
    func_0016A6B4(&stack.sp10);
    radius = func_001D4A3C(&D_007812C0, self->m_id, 0);
    pc = ((FshWrdGlobal *)&D_007812C0)->m_pc;
    target = (pc != 0) ? (int)pc->m_objStat100 : 0;
    return func_00169A98(&stack, &stack.sp10, radius + func_001D4A3C(&D_007812C0, target, 0) + 10.0f);
}

extern "C" int func_001564C0(FshMain *self)
{
    return func_00165A68();
}

extern "C" int func_001564D4(FshMain *self)
{
    return func_00165AA8();
}

extern "C" int func_001564E8(FshMain *self)
{
    return func_00165D38();
}

extern "C" int func_001564FC(FshMain *self)
{
    return func_00165D7C();
}

extern "C" int func_00156510(FshMain *self)
{
    return func_00166004();
}

extern "C" int func_00156524(FshMain *self)
{
    return self->isHpBelowQuarter();
}

extern "C" int func_00156538(FshMain *self)
{
    return self->isHpBelowHalf();
}

extern "C" int func_0015654C(FshMain *self)
{
    int f = ((FshObjStatView *)self->m_objStat)->m_partsFlags;
    if (f & 8) {
        if (f & 0x10) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_00156578(FshMain *self)
{
    int f = ((FshObjStatView *)self->m_objStat)->m_partsFlags;
    if (f & 2) {
        if (f & 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_001565A4(FshMain *self)
{
    return ((FshObjStatView *)self->m_objStat)->m_partsFlags & 1;
}

extern "C" int func_001565B4(FshMain *self)
{
    int f = ((FshObjStatView *)self->m_objStat)->m_partsFlags;
    if (!(f & 2)) {
        if (!(f & 4)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int func_001565E0(FshMain *self)
{
    int f = ((FshObjStatView *)self->m_objStat)->m_partsFlags;
    if (!(f & 8)) {
        if (!(f & 0x10)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int func_0015660C(void)
{
    return func_00166198();
}

// NON_MATCHING: 16/203 differ, 6 edits
#ifdef NON_MATCHING
extern "C" void func_00156620(FshMain *self)
{
    register float fzero PS2_REG("$f0") = 0.0f;
    register float ften PS2_REG("$f1") = 10.0f;
    register int one PS2_REG("$2") = 1;
    register int c18 PS2_REG("$5") = 0x18;
    EmyOut *out;
    tagColParam::Quad param;

    {
        register int c3 PS2_REG("$3") = 3;
        register int c8 PS2_REG("$7") = 8;
        register int c9 PS2_REG("$8") = 9;
        self->m_stateModes[8] = 0x28;
        self->m_stateModes[2] = c3;
        self->m_stateModes[11] = c8;
        self->m_stateModes[12] = c9;
        self->m_stateModes[9] = c18;
    }
    self->m_stateFlags[5] = one;
    self->m_stateModes[0] = one;
    self->m_stateModes[1] = one;
    self->m_stateModes[3] = one;
    self->m_stateModes[4] = one;
    self->m_stateModes[5] = one;
    self->m_stateModes[6] = one;
    self->m_stateModes[7] = one;
    self->m_stateModes[10] = one;
    self->m_stateFlags[0] = one;
    self->m_stateFlags[2] = one;
    self->m_stateFlags[8] = one;
    self->m_unk259 = 0;
    self->m_unk258 = 0;
    self->m_stateFlags[1] = 0;
    self->m_stateFlags[10] = 0;
    self->m_stateFlags[11] = 0;
    self->m_stateFlags[4] = 0;
    self->m_stateFlags[7] = 0;
    self->m_stateFlags[12] = 0;

    {
        register int c2 PS2_REG("$7") = 2;
        register int c4 PS2_REG("$3") = 4;
        param.m_type = c2;
        param.m_count = c4;
        param.m_bottom = fzero;
        *(float *)&param.m_unk14 = fzero;
        param.m_size = ften;
        param.m_top = fzero;
    }
    func_001DA740((ACHRstat *)self->m_objStat, c18, &param);

    self->m_variant = func_0010423C(0, 2);

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15FshOutDisappear;
    self->m_outs[1] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12FshOutAppear;
    self->m_outs[2] = out;

    out = (EmyOut *)operator new(0x5C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9FshOutAtk;
    self->m_outs[3] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutDead;
    self->m_outs[4] = out;

    out = (EmyOut *)operator new(0x40);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12FshOutStared;
    self->m_outs[5] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15FshOutCollision;
    self->m_outs[6] = out;

    out = (EmyOut *)operator new(0x3C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9FshOutWin;
    self->m_outs[7] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11FshOutSerch;
    self->m_outs[8] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11FshOutRound;
    self->m_outs[9] = out;

    out = (EmyOut *)operator new(0x4C);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutWalk;
    self->m_outs[10] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutWait;
    self->m_outs[11] = out;

    out = (EmyOut *)operator new(0x38);
    __6EmyOutiPvP7EmyMain(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10FshOutTest;
    self->m_outs[12] = out;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", func_00156620);
#endif

void FshOutDisappear::enter()
{
    FshOutDisappear *self = this;
    func_001D23F8(&D_007812C0, self->m_id, 1);
    func_001680A0(self, 0x16, 0x100);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, self->m_id, 0x40);
    func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
    self->m_step = 0;
}

void FshOutDisappear::exit()
{
    FshOutDisappear *self = this;
    func_001D23F8(&D_007812C0, self->m_id, 0);
    self->m_owner->m_unk0C = 1;
    func_001D10D0(&D_007812C0, self->m_id, 0x40);
    func_001D1410(&D_007812C0, self->m_id, 0x10000000);
    func_001D1410(&D_007812C0, self->m_id, 0x400);
    func_00166AD0(self);
}

void FshOutAppear::enter()
{
    FshOutAppear *self = this;
    FshObjStatView *stat;

    self->m_owner->m_unk0C = 0;
    stat = (FshObjStatView *)self->m_objStat;
    stat->m_flags |= 0x400;
    self->m_step = 0;
}

// NON_MATCHING: 21/48 differ (size 0xC0, game 0xCC), 13 edits. The state-1 path
// in the game keeps a dead second `beqz` on the check result and pre-loads the
// return value into $2, which gcc here folds away.
#ifdef NON_MATCHING
extern "C" int FshOutAppear__vfunc_03(FshOutAppear *self)
{
    int state;
    int ret;
    int res;

    state = self->m_step;
    ret = -1;
    switch (state) {
        case 0:
            func_001D23F8(&D_007812C0, self->m_id, 0);
            func_001680A0(self, 0x17, 0);
            self->m_step = 1;
            break;
        case 1:
            res = func_001D19A8(&D_007812C0, self->m_id);
            if (res != 0) {
                self->m_owner->m_actionDone = state;
                if (res != 0) {
                    ret = 0x13;
                    self->m_owner->m_unk0C = state;
                    ((FshObjStatView *)self->m_objStat)->m_flags &= ~0x400;
                }
            }
            break;
        default:
            return -1;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", FshOutAppear__vfunc_03);
#endif

void FshOutAtk::enter()
{
    FshOutAtk *self = this;
    int val;
    int entry;

    self->m_unk38 = func_0010423C(0x32, 0x50);
    self->m_unk3C = 0;
    val = ((FshObjStatView *)self->m_objStat)->m_unk13C;
    if (val == 0x20 || val == 0x23 || val == 0x1C || val == 0x20 || val == 0x1E || val == 0x2A || val == 0x2B) {
        self->m_unk42 = 1;
        self->m_unk40 = 1;
    } else {
        self->m_unk42 = 0;
        self->m_unk40 = 0;
    }
    entry = D_002F0BF8[self->m_unk40];
    self->m_step = 0;
    func_001680A0(self, entry, 0x100);
    self->m_unk54 = 0;
    self->m_unk58 = 0;
}

// NON_MATCHING: 215/314 differ, 30 relocs differ (size 0x4E8, game 0x4E0), 16 edits
#ifdef NON_MATCHING
extern "C" int FshOutAtk__vfunc_03(FshOutAtk *self)
{
    switch (self->m_step) {
    case 0:
        self->m_unk3C++;
        if ((unsigned int)self->m_unk3C < (unsigned int)self->m_unk38) {
            func_001570FC(self);
        } else {
            self->m_unk3C = 0;
            if (func_0010423C(0, 0x63) < 0x1E) {
                func_001680A0(self, D_002F0C08[self->m_unk40], 0);
                self->m_voiceHandle = func_001694CC(self, 0xB);
                self->m_step = 1;
            } else {
                if (func_00180CA8((SndMan *)&D_007B2580, self->m_voiceHandle) == -1) {
                    self->m_voiceHandle = func_001694CC(self, 0xC);
                }
                self->m_unk40 = func_0010423C(0, 3);
                self->m_unk38 = func_0010423C(0x1E, 0x96);
                if (self->m_unk42 != 0) {
                    if (self->m_unk40 == 0) {
                        func_001680A0(self, 0x22, 0);
                        self->m_unk42 = 0;
                        goto turn0;
                    }
                } else if (self->m_unk40 != 0) {
                    func_001680A0(self, 0x23, 0);
                    self->m_unk42 = 1;
                    goto turn0;
                }
                func_001680A0(self, D_002F0C18[self->m_unk40], 0x100);
                self->m_step = 2;
                break;
            turn0:
                self->m_unk48 = D_002F0C18[self->m_unk40];
                self->m_unk44 = 2;
                self->m_step = 3;
                self->m_unk50 = 0xC;
                self->m_unk4C = 0x100;
            }
        }
        break;
    case 1:
        if (!FshAnimDone(self)) {
            func_001570FC(self);
        } else {
            self->m_unk3C = 0;
            self->m_unk40 = func_0010423C(0, 3);
            self->m_unk38 = func_0010423C(0x1E, 0x3C);
            if (self->m_unk42 != 0) {
                if (self->m_unk40 == 0) {
                    func_001680A0(self, 0x22, 0);
                    self->m_unk42 = 0;
                    goto turn1;
                }
            } else if (self->m_unk40 != 0) {
                func_001680A0(self, 0x23, 0);
                self->m_unk42 = 1;
                goto turn1;
            }
            func_001680A0(self, D_002F0C18[self->m_unk40], 0x100);
            self->m_step = 2;
            break;
        turn1:
            self->m_step = 3;
            if (func_00180CA8((SndMan *)&D_007B2580, self->m_voiceHandle) == -1) {
                self->m_voiceHandle = func_001694CC(self, 0xC);
            }
            self->m_unk48 = D_002F0C18[self->m_unk40];
            self->m_unk44 = 2;
            self->m_unk50 = 0xC;
            self->m_unk4C = 0x100;
        }
        break;
    case 2:
        self->m_unk3C++;
        if ((unsigned int)self->m_unk3C >= (unsigned int)self->m_unk38) {
            int nextAnim;
            int nextStep;

            self->m_unk40 = func_0010423C(0, 3);
            if (func_0010423C(0, 0x63) < 0x1E) {
                self->m_unk4C = 0;
                nextAnim = D_002F0C08[self->m_unk40];
                nextStep = 1;
            } else {
                self->m_unk4C = 0x100;
                nextStep = 0;
                self->m_unk3C = 0;
                nextAnim = D_002F0BF8[self->m_unk40];
            }
            self->m_unk38 = func_0010423C(0x32, 0x50);
            if (self->m_unk42 != 0) {
                if (self->m_unk40 == 0) {
                    func_001680A0(self, 0x22, 0);
                    self->m_unk42 = 0;
                    goto turn2;
                }
            } else if (self->m_unk40 != 0) {
                func_001680A0(self, 0x23, 0);
                self->m_unk42 = 1;
                goto turn2;
            }
            if (nextStep == 1) {
                func_001680A0(self, nextAnim, 0);
            } else {
                func_001680A0(self, nextAnim, 0x100);
            }
            self->m_step = nextStep;
            self->m_voiceHandle = func_001694CC(self, 0xB);
            break;
        turn2:
            self->m_step = 3;
            if (func_00180CA8((SndMan *)&D_007B2580, self->m_voiceHandle) == -1) {
                self->m_voiceHandle = func_001694CC(self, 0xC);
            }
            self->m_unk44 = nextStep;
            self->m_unk48 = nextAnim;
            self->m_unk50 = 0xB;
        }
        break;
    case 3:
        if (FshAnimDone(self)) {
            func_001680A0(self, self->m_unk48, self->m_unk4C);
            if (func_00180CA8((SndMan *)&D_007B2580, self->m_voiceHandle) == -1) {
                self->m_voiceHandle = func_001694CC(self, self->m_unk50);
            }
            self->m_step = self->m_unk44;
        }
        break;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", FshOutAtk__vfunc_03);
#endif

void FshOutAtk::exit()
{
    func_00166AD0();
}

extern "C" void func_001570FC(FshOutAtk *self)
{
    void *target;
    void *target2;

    if ((D_006E9840.func_00118FEC() != 9) && (self->m_unk54 < 2)) {
        target = 0;
        if (D_007A3350 != 0) {
            target = (void *)D_007A3350->m_oid;
        }
        target2 = target;
        if (func_00157230(self, 0, target2) != 0) {
            self->m_unk54 = self->m_unk54 + 1;
            self->m_voiceHandle = func_001694CC(self, 0);
            func_001FAC60(0xBU, self->m_id, 0, 0, 0x17, (unsigned int)target2, 0);
        }
    }
    if ((func_001442A4() == 0) && (self->m_unk58 < 2)) {
        target2 = 0;
        if (D_007A3354 != 0) {
            target2 = (void *)D_007A3354->m_oid;
        }
        if (func_00157230(self, 1, target2) != 0) {
            self->m_unk58 = self->m_unk58 + 1;
            self->m_voiceHandle = func_001694CC(self, 0);
            func_001FAC60(0xBU, self->m_id, 0, 0, 0x17, (unsigned int)target2, 0);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0B78);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0B88);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0BA0);

// NON_MATCHING: 93/172 differ, 6 relocs differ (size 0x2B0, game 0x2B4), 54 edits
#ifdef NON_MATCHING
#include "sdk/math.h"
extern char D_006FBD80[];
extern "C" int func_001CBE38(GamMan *, unsigned int);
extern "C" void func_001442CC(void *);

#define FSH_OFFSET_POS(dst, src, dx, dy, dz) \
    do { \
        (dst)[0] = (src)[0] + (dx); \
        (dst)[1] = (src)[1] + (dy); \
        (dst)[2] = (src)[2] + (dz); \
    } while (0)

extern "C" int func_00157230(FshOutAtk *self, int arg1, void *arg2)
{
    const char *nodeName = "Bip01 Spine1";
    float rot[4];
    float pos[4];
    float selfPos[4];
    float pos2[4];
    float mat[4][4];
    int hit1;
    int hit2;
    int i;
    int idx = func_001CBE38(&D_007812C0, (unsigned int)arg2);
    MagScene *scene = (MagScene *)D_006FBD80;
    DogActor *targetActor = &scene->m_actor[idx];
    int node = targetActor->getNodeIndexByName(nodeName);

    hit1 = 0;
    i = 0;
    targetActor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[2] = mat[3][2];
    pos2[1] = mat[3][1];
    rot[1] = scene->m_actor[func_001CBE38(&D_007812C0, (unsigned int)self->m_id)].func_0010A650();
    func_00166B74(self, selfPos);
    do {
        float dist = (float)(i++) * 20.0f + -30.0f;
        FSH_OFFSET_POS(pos, selfPos, sinf(rot[1]) * dist, 0.0f, cosf(rot[1]) * dist);
        hit1 |= func_00169A98(pos, pos2, func_001D4A3C(&D_007812C0, (int)arg2, 0) + 10.0f);
    } while (i < 4);
    hit2 = 0;
    if (arg1 == 1) {
        func_001442CC(mat);
        i = 0;
        do {
            float dist = (float)(i++) * 20.0f + -30.0f;
            FSH_OFFSET_POS(pos, selfPos, sinf(rot[1]) * dist, 0.0f, cosf(rot[1]) * dist);
            hit2 |= func_00169A98(pos, mat[0], mat[0][3] + 10.0f);
        } while (i < 4);
    }
    return (hit1 | hit2) != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", func_00157230);
#endif

void FshOutWait::enter()
{
    FshOutWait *self = this;
    func_001682B0();
    self->m_step = 0;
}

int FshOutWait::exec()
{
    return -1;
}

void FshOutWalk::enter()
{
    FshOutWalk *self = this;
    func_001682B0();
    func_00166DA4(self, 0x64);
    self->m_step = 0;
}

// NON_MATCHING: 96/161 differ, 14 relocs differ (size 0x284, game 0x294), 23 edits
#ifdef NON_MATCHING
extern "C" void func_001577F8(FshOutWalk *, int);
extern "C" void func_001670DC(FshOutWalk *, float *, float);
extern "C" int func_0016976C(const float *, const float *);
extern "C" float func_001D7DE4(void *, float *);

extern "C" int FshOutWalk__vfunc_03(FshOutWalk *self)
{
    int count = self->m_unk38 + 1;
    self->m_unk38 = count;

    switch (self->m_step) {
    case 0: {
        float pos[4];
        float selfPos[4];
        float target[4];

        func_001DA228((ACHRstat *)self->m_objStat, 0x59, pos);
        target[0] = pos[0] + (float)func_0010423C(-500, 500);
        {
            int rz = func_0010423C(-500, 500);
            target[1] = pos[1];
            target[2] = pos[2] + (float)rz;
        }
        target[1] = func_001D7DE4(&D_007812C0, pos);
        if (func_0016976C(pos, target) != 0 &&
            (func_00166B74(self, selfPos),
             ABS_F(selfPos[0] - target[0]) > 100.0f &&
             ABS_F(selfPos[2] - target[2]) > 100.0f)) {
            func_001670DC(self, target, 0.0f);
            func_001577F8(self, 1);
        } else {
            func_001682B0(self);
            func_001577F8(self, 2);
        }
        break;
    }
    case 1:
        if (self->m_moveResult != 0) {
            self->m_owner->m_moveTask->stop();
            func_001577F8(self, 0);
            func_001682B0(self);
        }
        break;
    case 2:
        if (count >= 0x14) {
            if (func_0010423C(0, 99) < 50) {
                func_001577F8(self, 0);
            } else {
                self->m_unk38 = 10;
            }
        }
        break;
    case 3:
        if (FshAnimDone(self) != 0) {
            func_001577F8(self, 0);
            func_001682B0(self);
        }
        break;
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", FshOutWalk__vfunc_03);
#endif

void FshOutWalk::exit()
{
    func_00166AD0();
}

extern "C" void func_001577F8(FshOutWalk *self, int state)
{
    if (self->m_step != state) {
        self->m_step = state;
        self->m_unk38 = 0;
    }
}

void FshOutSerch::enter()
{
    FshOutSerch *self = this;
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_targetOid, 10.0f);
    func_00165398(self->m_owner, 1, 2, 0x5A);
}

int FshOutSerch::exec()
{
    FshOutSerch *self = this;
    int ret;
    int res = func_001679B4(self, self->m_targetOid, 0, 10.0f, 3.1415926218032837f);
    switch (res) {
        case 0:
            ret = -1;
            break;
        case 1:
            ret = 0x13;
            break;
        case 2:
        default:
            ret = 0x14;
            break;
    }
    return ret;
}

void FshOutSerch::exit()
{
    func_00166AD0();
}

void FshOutRound::enter()
{
    FshOutRound *self = this;
    func_00165398(self->m_owner, 1, 2, 0x5A);
    func_00166DA4(self, 0x64);
    func_00166F50(self, self->m_targetOid, 10.0f);
}

int FshOutRound::exec()
{
    FshOutRound *arg0 = this;
    register int res PS2_REG("$2");
    register FshOutRound *self PS2_REG("$17");
    register int ret PS2_REG("$16");
    register int one PS2_REG("$3");

    self = arg0;
    ret = -1;
    res = func_001679B4(self, self->m_targetOid, 0, 30.0f, 3.141592562198639f);
    if (res != 0) {
        one = 1;
        if (res == one) {
            self->m_owner->m_moveTask->stop();
            ret = 0x13;
        } else {
            self->m_owner->m_moveTask->stop();
            ret = 0x14;
        }
    }
    return ret;
}

void FshOutRound::exit()
{
    func_00166AD0();
}

void FshOutStared::enter()
{
    FshOutStared *self = this;
    func_00167230(self, 1, 0.39269906282424927f);
    self->m_step = 0;
    self->m_unk38 = 0;
    self->m_unk3C = 0;
    self->m_unk3A = D_002F0C78[func_0010423C(0, 2)];
}

// NON_MATCHING: 62/80 differ, 6 relocs differ (size 0x140, game 0x144), 12 edits
#ifdef NON_MATCHING
extern "C" int FshOutStared__vfunc_03(FshOutStared *self)
{
    int ret = -1;
    int state = self->m_step;
    int sel;
    FshObjStatView *stat;
    unsigned short n;

    switch (state) {
    case 0:
        if (self->m_unk28 == 0) {
            return ret;
        }
        ((EmyOut *)self->m_owner->m_turnTask)->m_step = 0;
        stat = (FshObjStatView *)self->m_objStat;
        sel = 0x63;
        if (stat->m_partsFlags & 8) {
            if (stat->m_partsFlags & 0x10) {
                sel = 0x1A;
                goto play;
            }
        }
        sel = (func_0010423C(0, sel) < 0x1E) ? 0x19 : 0x2E;
    play:
        func_001680A0(self, sel, 0x100);
        self->m_step = 1;
        break;
    case 1:
        func_001693EC(self, 8, 0x18, 9);
        if (func_00144244() == 0) {
            if (self->m_unk3C == 0) {
                self->m_unk3C = state;
                self->m_unk38 = 0;
            }
            n = self->m_unk38 + 1;
            self->m_unk38 = n;
            if (n > self->m_unk3A) {
                self->stopVoice();
                ret = 0x13;
            }
        } else {
            n = self->m_unk38 + 1;
            self->m_unk38 = n;
            if (n >= 0x65) {
                self->stopVoice();
                ret = 0x13;
            }
        }
        break;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", FshOutStared__vfunc_03);
#endif

void FshOutStared::exit()
{
    func_00166AD0();
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0BE8);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0BF8);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C08);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C18);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C28);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C38);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C48);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C58);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C68);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0C78);

void FshOutCollision::enter()
{
    FshOutCollision *self = this;
    float rot[4];
    float selfPos[4];
    float targetPos[4];
    float yaw;
    int mtn;

    func_0016A6B4(targetPos);
    func_00166B74(self, selfPos);
    yaw = func_0026CB00(targetPos[0] - selfPos[0], targetPos[2] - selfPos[2]);
    func_001D8964((ObjStat *)self->m_objStat, rot);
    mtn = (ABS_F(fshWrapAngle(yaw - rot[1])) < 3.14159265358979323846 / 2.0) ? 0x1D : 0x20;
    func_001694CC(self, 8);
    func_001680A0(self, mtn, 0);
}

int FshOutCollision::exec()
{
    FshOutCollision *self = this;
    register int r PS2_REG("$4") = func_001D19A8(&D_007812C0, self->m_id);
    register int ret PS2_REG("$2") = (r != 0) ? 0x13 : -1;
    if (r != 0) {
        self->m_owner->m_actionDone = 1;
    }
    return ret;
}

void FshOutWin::enter()
{
    FshOutWin *self = this;
    if ((unsigned int)self->m_targetKind >= 2U) {
        func_00166DA4(self, 0x64);
    }
    self->m_unk38 = func_001044B8(100.0f, 200.0f);
    func_00166F50(self, self->m_targetOid, 10.0f);
    self->m_step = 0;
}

int FshOutWin::exec()
{
    FshOutWin *self = this;
    int id;

    if ((self->m_step == 0) && (func_001679B4(self, self->m_targetOid, 1, self->m_unk38, 0.7853981405496597f) != 0)) {
        func_001680A0(self, 1, 0x100);
        id = func_001694CC(self, 0xD);
        self->m_voiceHandle = id;
        func_00180EEC(&D_007B2580, id, 1);
        self->m_step = 1;
    }
    return -1;
}

void FshOutWin::exit()
{
    func_00166AD0();
}

void FshOutTest::enter()
{
    FshOutTest *self = this;
    self->m_step = 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0CC8);

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0CE0);

int FshOutTest::exec()
{
    FshOutTest *self = this;
    int animDone;
    int tries;

    switch (self->m_step) {
    case 1:
        animDone = func_001D19A8(&D_007812C0, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                func_001680A0(self, 0x2C, 0);
                self->m_step = 2;
            }
        }
        break;
    case 2:
        animDone = func_001D19A8(&D_007812C0, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                func_001680A0(self, 0x2D, 0);
                self->m_step = 3;
            }
        }
        break;
    case 3:
        animDone = func_001D19A8(&D_007812C0, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                func_001680A0(self, 0x28, 0);
                self->m_step = 4;
            }
        }
        break;
    case 4:
        animDone = func_001D19A8(&D_007812C0, self->m_id);
        if (animDone != 0) {
            tries = animDone != 0;
            self->m_owner->m_actionDone = 1;
            if (tries) {
                goto test_done;
            }
        }
        break;
    case 0:
    test_done:
        func_001680A0(self, 0x2A, 0);
        self->m_step = 1;
        break;
    }
    return -1;
}

int FshOutDead::exec()
{
    FshOutDead *self = this;
    int ret = -1;
    int buf[4];

    switch (self->m_step) {
        case 0:
            if (--self->m_unk38 == 0) {
                ret = 0x13;
                ((FshObjStatView *)self->m_objStat)->m_flags &= ~0x400;
                buf[0] = self->m_owner->m_maxHp;
                func_001DA740((ACHRstat *)self->m_objStat, 0x1B, buf);
                self->m_owner->m_unk0C = 1;
                ((FshObjStatView *)self->m_objStat)->m_flags &= ~0x2000;
                func_001D10D0(&D_007812C0, self->m_id, 0x40);
                func_001D1410(&D_007812C0, self->m_id, 0x10000000);
                func_001D1410(&D_007812C0, self->m_id, 0x400);
            }
            break;
        case 1:
            func_001689E8(self);
            {
                unsigned int idx = self->m_owner->m_unk04 + 0x33;
                ((int *)D_007B205C)[idx]++;
            }
            self->m_step = 2;
            break;
        case 2:
            break;
    }
    return ret;
}

void FshOutDead::exit()
{
    FshOutDead *self = this;
    FshObjStatView *stat = (FshObjStatView *)self->m_objStat;
    stat->m_flags &= ~0x400;
    func_00166AD0(self);
}

// NON_MATCHING: 11/111 differ, 3 edits
#ifdef NON_MATCHING
struct FshDeadEffParam { int m_kind; int m_unk04; int m_unk08; int m_unk0C; float m_pos[3]; int m_posW; float m_rot[3]; int m_num; int m_pad[20]; };
extern char D_006FBD80[];
extern "C" float func_001D7DE4(void *, float *);
extern "C" void func_00176CC8(void *, void *);
extern "C" void func_00165570(void *);
extern "C" int func_001042EC(int, int, int);
extern "C" void FshOutDead__vfunc_02(FshOutDead *self)
{
    unsigned short sp0;
    float pos[4];
    FshDeadEffParam param;
    int off = 0x837E0;

    func_001D890C((ObjStat *)self->m_objStat, pos);
    {
        float y = func_001D7DE4(&D_007812C0, pos);
        param.m_pos[0] = pos[0];
        param.m_pos[1] = y;
        param.m_pos[2] = pos[2];
        param.m_rot[0] = -1.0f;
        param.m_rot[2] = 100.0f;
        param.m_num = 0x5A;
        param.m_posW = 0;
        param.m_rot[1] = 0.0f;
        param.m_kind = 3;
        param.m_unk08 = 0;
    }
    func_00176CC8(D_006FBD80 + off, &param);
    self->m_owner->m_unk0C = 0;
    func_001D1410(&D_007812C0, self->m_id, 0x40);
    func_001D10D0(&D_007812C0, self->m_id, 0x10000000);
    func_001D10D0(&D_007812C0, self->m_id, 0x400);
    self->m_unk38 = 0;
    func_00165570(self->m_owner);
    ((FshObjStatView *)self->m_objStat)->m_flags |= 0x400;
    ((FshObjStatView *)self->m_objStat)->m_flags |= 0x2000;
    func_001680A0(self, (self->m_owner->m_unk18 != 0) ? 0xB : 0xA, 0x100);
    func_001DA228((ACHRstat *)self->m_objStat, 0x5E, &sp0);
    if (sp0 != 0 && self->m_owner->m_groupNo == 0) {
        self->m_step = 0;
        sp0 -= func_001042EC(1, sp0, 4);
        func_001DA740((ACHRstat *)self->m_objStat, 0x5E, &sp0);
        self->m_unk38 = func_001042EC(0xFA, 0x1D4C, 4);
    } else {
        self->m_step = 1;
    }
    self->m_step = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/FshMain", FshOutDead__vfunc_02);
#endif

INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0D08);
INCLUDE_RODATA("asm/nonmatchings/unk/FshMain", D_002F0D18);
