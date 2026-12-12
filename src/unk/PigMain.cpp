#include "include_asm.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "unk/001D1BEC.h"

extern EmyManager D_007B2140;
extern int D_007A3208;
extern "C" int func_001637CC(EmyManager *, int);
extern "C" int func_0016976C(const float *, const float *);
extern "C" int func_001D1720(GamMan *, unsigned int, int);
extern "C" void func_001D890C(ObjStat *, float *);
extern "C" int func_0010423C(int, int);
extern "C" int func_001D19A8(GamMan *, unsigned int);
extern "C" void func_001DA228(ACHRstat *, int, void *);

struct PigVtblEntry {
    short m_delta;
    short m_pad;
    int m_fn;
};

struct PigStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_table;
};

struct PigObjStatView {
    unsigned char m_pad00[0x3EC];
    int m_partsFlags;                   // +0x3EC
};

struct PigMain : EmyMain {
    int m_condFlags[22];                // +0x204..+0x25B
    unsigned char m_pad25C[8];          // +0x25C..+0x263
    signed char m_unk264;               // +0x264
    signed char m_unk265;               // +0x265
    unsigned char m_unk266;             // +0x266
    unsigned char m_pad267;             // +0x267
    int m_unk268;                       // +0x268
    int m_unk26C;                       // +0x26C
};
STATIC_ASSERT(sizeof(PigMain) == 0x270, PigMain_size);

struct PigOutParts : EmyOut {
};

struct PigOutTackle : EmyOut {
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_timer;                        // +0x40
};
STATIC_ASSERT(sizeof(PigOutTackle) == 0x44, PigOutTackle_size);

struct PigOutTest : EmyOut {
};

extern int _vt$7PigMain;

extern "C" int X_EmyMain__vfunc_01(void *, int) asm("EmyMain__vfunc_01");
extern "C" int func_00165734(...);
extern "C" int func_00165794(PigMain *);
extern "C" int func_00165A68(PigMain *);
extern "C" int func_00165AA8(PigMain *);
extern "C" int func_00165D38(PigMain *);
extern "C" int func_00165D7C(PigMain *);
extern "C" int func_00166004(PigMain *);
extern "C" int func_00166048(PigMain *);
extern "C" int func_00166108(PigMain *);
extern "C" int func_00166128(PigMain *);
extern "C" int func_00166178(PigMain *);
extern "C" int func_00166198(PigMain *);
extern "C" int func_00166AD0(...);
extern "C" int func_00166EB4(void *, int);
extern "C" int func_00166F50(void *, int, float);
extern "C" int func_0016968C(void *, int);
extern "C" int func_001696FC(void *, int);
extern "C" void func_001680A0(EmyOut *, int, int);
extern "C" int func_0015ACA0(PigMain *);
extern "C" int func_0015AD18(PigMain *);
extern "C" int func_0015AE78(PigMain *);
extern "C" int func_0015AEF0(PigMain *);
extern "C" int func_0015AF68(PigMain *);
extern "C" int func_0015AFE0(PigMain *);
extern "C" int func_0015B058(PigMain *);
extern "C" int func_0015B0DC(PigMain *);
extern "C" int func_0015B154(PigMain *);
extern "C" int func_0015B1CC(PigMain *);
extern "C" int func_0015B244(PigMain *);
extern "C" int func_0015B2BC(PigMain *);
extern "C" int func_0015B34C(PigMain *);
extern "C" int func_0015B3DC(PigMain *);
extern "C" int func_0015B454(PigMain *);
extern "C" int func_0015B4E4(PigMain *);
extern "C" int func_0015B574(PigMain *);
extern "C" int func_0015B5EC(ObjStat *);
extern "C" int func_0015B8B8(ObjStat *);

static inline int PigCheckBlocked(PigMain *self, int idx)
{
    int next = func_001696FC(self->m_brain, idx);
    if (next == 0xB && self->m_unk268 == 0) {
        return 1;
    }
    if (next == 0xC && self->m_unk26C == 0) {
        return 1;
    }
    return 0;
}

// NON_MATCHING: 2/257 differ, 2 edits
#ifdef NON_MATCHING
extern "C" void func_00166A1C(EmyOut *, int, void *, EmyMain *);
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

extern "C" void func_0015A17C(PigMain *self)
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
    self->m_unk266 = 0;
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
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$15DwfOutDisappear;
    self->m_unk48[1] = out;

    out = (EmyOut *)operator new(0x38);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAppear;
    self->m_unk48[2] = out;

    out = (EmyOut *)operator new(0x84);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$13DwfOutAtkNear;
    self->m_unk48[3] = out;

    out = (EmyOut *)operator new(0x40);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutDead;
    self->m_unk48[4] = out;

    out = (EmyOut *)operator new(0x48);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutStared;
    self->m_unk48[5] = out;

    out = (EmyOut *)operator new(0x40);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$9DwfOutWin;
    self->m_unk48[6] = out;

    out = (EmyOut *)operator new(0x38);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11DwfOutSerch;
    self->m_unk48[7] = out;

    out = (EmyOut *)operator new(0x50);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWalk;
    self->m_unk48[8] = out;

    out = (EmyOut *)operator new(0x38);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutWait;
    self->m_unk48[9] = out;

    out = (EmyOut *)operator new(0x40);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutAtkFar;
    self->m_unk48[10] = out;

    out = (EmyOut *)operator new(0x40);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12DwfOutPickup;
    self->m_unk48[11] = out;

    out = (EmyOut *)operator new(0x3c);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$11PigOutParts;
    self->m_unk48[12] = out;

    out = (EmyOut *)operator new(0x44);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$12PigOutTackle;
    self->m_unk48[13] = out;

    out = (EmyOut *)operator new(0x68);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10DwfOutFort;
    self->m_unk48[14] = out;

    out = (EmyOut *)operator new(0x44);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$14DwfOutIrritate;
    self->m_unk48[15] = out;

    out = (EmyOut *)operator new(0x38);
    func_00166A1C(out, self->m_id, self->m_objStat, self);
    out->m_vtbl = &_vt$10PigOutTest;
    self->m_unk48[16] = out;

    self->m_unk268 = func_0015B5EC((ObjStat *)self->m_objStat);
    self->m_unk26C = func_0015B8B8((ObjStat *)self->m_objStat);
    self->m_unk06 = func_0010423C(0, 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/PigMain", func_0015A17C);
#endif

extern "C" void PigMain__vfunc_01(PigMain *self, int flags)
{
    self->m_vtbl = &_vt$7PigMain;
    X_EmyMain__vfunc_01(self, 0);
    if (flags & 1) {
        return operator delete(self);
    }
}

// NON_MATCHING: 3/299 differ, 3 edits
#ifdef NON_MATCHING
extern "C" void PigMain__vfunc_04(PigMain *self)
{
    if (D_007A3208 & 0x40000) {
        self->m_unk268 = func_0015B5EC(static_cast<ObjStat *>(self->m_objStat));
        self->m_unk26C = func_0015B8B8(static_cast<ObjStat *>(self->m_objStat));
    }
    if ((self->m_unk28 != 0) && (self->m_unk2C != 0) && (self->m_nextState == -1)) {
        if ((self->m_condFlags[21] != 0) && (func_0015B574(self) != 0)) {
            self->m_nextState = 0x15;
        }
        if ((self->m_condFlags[20] != 0) && (func_0015B4E4(self) != 0)) {
            self->m_nextState = 0x14;
        }
        if ((self->m_condFlags[19] != 0) && (func_0015B454(self) != 0)) {
            self->m_nextState = 0x13;
        }
        if ((self->m_condFlags[18] != 0) && (func_0015B3DC(self) != 0)) {
            self->m_nextState = 0x12;
        }
        if ((self->m_condFlags[17] != 0) && (func_0015B34C(self) != 0)) {
            self->m_nextState = 0x11;
        }
        if ((self->m_condFlags[16] != 0) && (func_0015B2BC(self) != 0)) {
            self->m_nextState = 0x10;
        }
        if ((self->m_condFlags[15] != 0) && (func_0015B244(self) != 0)) {
            self->m_nextState = 0xF;
        }
        if ((self->m_condFlags[14] != 0) && (func_0015B1CC(self) != 0)) {
            self->m_nextState = 0xE;
        }
        if ((self->m_condFlags[13] != 0) && (func_0015B154(self) != 0)) {
            self->m_nextState = 0xD;
        }
        register int alert PS2_REG("$3") = func_0015AD18(self);
        unsigned char alertByte = alert;
        if (self->m_unk266 != 0) {
            self->m_unk266 = alertByte;
            if (alertByte == 0) {
                if (self->m_condFlags[6] != 0) {
                    int targetState = func_001696FC(self->m_brain, 6);
                    int blocked;
                    if ((targetState == 0xB) && (self->m_unk268 == 0)) {
                        blocked = 1;
                    } else if ((targetState == 0xC) && (self->m_unk26C == 0)) {
                        blocked = 1;
                    } else {
                        blocked = 0;
                    }
                    if (blocked == 0) {
                        self->m_nextState = 6;
                    }
                }
            } else {
                if ((self->m_condFlags[12] != 0) && (func_0015B0DC(self) != 0)) {
                    self->m_nextState = 0xC;
                }
                if ((self->m_condFlags[11] != 0) && (func_0015B058(self) != 0)) {
                    self->m_nextState = 0xB;
                }
                if ((self->m_condFlags[10] != 0) && (func_0015AFE0(self) != 0)) {
                    self->m_nextState = 0xA;
                }
                if ((self->m_condFlags[9] != 0) && (func_0015AF68(self) != 0)) {
                    self->m_nextState = 9;
                }
                if ((self->m_condFlags[8] != 0) && (func_0015AEF0(self) != 0)) {
                    self->m_nextState = 8;
                }
                if (self->m_condFlags[7] != 0) {
                    if (func_0015AE78(self) != 0) {
                        self->m_nextState = 7;
                    }
                }
            }
        } else {
            self->m_unk266 = alertByte;
            if ((alertByte != 0) && (self->m_condFlags[5] != 0)) {
                int targetState = func_001696FC(self->m_brain, 5);
                int blocked;
                if ((targetState == 0xB) && (self->m_unk268 == 0)) {
                    blocked = 1;
                } else if ((targetState == 0xC) && (self->m_unk26C == 0)) {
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
            int targetState = func_001696FC(self->m_brain, 4);
            int blocked;
            if ((targetState == 0xB) && (self->m_unk268 == 0)) {
                blocked = 1;
            } else if ((targetState == 0xC) && (self->m_unk26C == 0)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 4;
            }
        }
        if ((self->m_condFlags[3] != 0) && (self->m_flags30 & 8)) {
            int targetState = func_001696FC(self->m_brain, 3);
            int blocked;
            if ((targetState == 0xB) && (self->m_unk268 == 0)) {
                blocked = 1;
            } else {
                if ((targetState == 0xC) && (self->m_unk26C == 0)) {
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
            int targetState = func_001696FC(self->m_brain, 2);
            int blocked;
            if ((targetState == 0xB) && (self->m_unk268 == 0)) {
                blocked = 1;
            } else if ((targetState == 0xC) && (self->m_unk26C == 0)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 2;
            }
        }
        if ((self->m_condFlags[1] != 0) && (func_0015ACA0(self) != 0)) {
            self->m_nextState = 1;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/PigMain", PigMain__vfunc_04);
#endif

extern "C" void PigMain__vfunc_05(PigMain *self)
{
    int flags;
    int next;
    int res;

    self->m_stateChanged = 0;
    flags = self->m_flags30;
    if (flags & 2) {
        self->m_curState = 4;
        ((EmyBrainView *)self->m_brain)->m_state = 4;
        self->m_stateChanged = 1;
        self->m_flags30 = 0;
    } else {
        next = self->m_nextState;
        if (next != -1) {
            self->m_flags30 = 0;
            res = func_0016968C(self->m_brain, next);
            self->m_unk265 = 0;
            self->m_unk264 = 0;
            self->m_unk266 = 0;
            if (res != 0) {
                self->m_curState = res;
                self->m_stateChanged = 1;
            } else {
                ((EmyBrainView *)self->m_brain)->m_state = self->m_curState;
            }
        } else if (flags & 1) {
            ((EmyBrainView *)self->m_brain)->m_state = self->m_curState;
            self->m_stateChanged = 1;
        }
    }
    self->m_flags30 = 0;
}

extern "C" void PigMain__vfunc_06(PigMain *self)
{
    EmyOut *curOut;
    PigVtblEntry *vt;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (PigVtblEntry *)((char *)curOut->m_vtbl + 0x20);
        ((void (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
        vt = (PigVtblEntry *)((char *)self->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (PigVtblEntry *)((char *)curOut->m_vtbl + 0x18);
    self->m_nextState = ((int (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
}

extern "C" int PigMain__vfunc_02(PigMain *self)
{
    int v;
    EmyOut *obj;
    PigVtblEntry *vt;
    register PigStateTable *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;
    int *dst;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 0x11) {
                obj = ((EmyOut **)self->m_unk48)[v];
                self->m_curOut = obj;
                vt = (PigVtblEntry *)((char *)obj->m_vtbl + 0x10);
                ((void (*)(void *))vt->m_fn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    tbl = (PigStateTable *)self->m_unkE8;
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

extern "C" int func_0015AC8C(void)
{
    return func_00165734();
}

extern "C" int func_0015ACA0(PigMain *self)
{
    if (PigCheckBlocked(self, 1) == 0) {
        return func_00165794(self);
    }
    return 0;
}

// D_002F0D68..D_002F0D88: the end of unk/GotMain's .rodata now (config/splits_manual.tsv)

// NON_MATCHING: 76/89 differ, 9 relocs differ (size 0x164, game 0x160), 8 edits
#ifdef NON_MATCHING
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" int Xiiii_func_001680A0(int, int, int) asm("func_001680A0");
extern "C" int func_00169BAC(int, int, void *, float, float);
static inline int PigHasBit0(PigObjStatView *s)
{
    int v = s->m_partsFlags & 1;
    return v != 0;
}

extern "C" int func_0015AD18(PigMain *self)
{
    if (func_0015AC8C() == 0) {
        return 0;
    }
    float dist;
    int mode;
    if (!PigHasBit0((PigObjStatView *)self->m_objStat)) {
        int state = self->m_curState;
        if (state != 1) {
            func_001DA228(static_cast<ACHRstat *>(self->m_objStat), 0x5F, &dist);
            mode = 1;
            goto call_trg;
        }
    }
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
    int r1 = func_00169BAC(mode, D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0, self->m_objStat, dist, 3.1415926218032837f);
    int r2 = func_00169BAC(mode, D_007812C0.m_dog ? D_007812C0.m_dog->m_oid : 0, self->m_objStat, dist, 3.1415926218032837f);
    return (r1 != 0) | (r2 != 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/PigMain", func_0015AD18);
#endif

extern "C" int func_0015AE78(PigMain *self)
{
    if (PigCheckBlocked(self, 7) == 0) {
        return func_00165A68(self);
    }
    return 0;
}

extern "C" int func_0015AEF0(PigMain *self)
{
    if (PigCheckBlocked(self, 8) == 0) {
        return func_00165AA8(self);
    }
    return 0;
}

extern "C" int func_0015AF68(PigMain *self)
{
    if (PigCheckBlocked(self, 9) == 0) {
        return func_00165D38(self);
    }
    return 0;
}

extern "C" int func_0015AFE0(PigMain *self)
{
    if (PigCheckBlocked(self, 0xA) == 0) {
        return func_00165D7C(self);
    }
    return 0;
}

extern "C" int func_0015B058(PigMain *self)
{
    if (PigCheckBlocked(self, 0xB) == 0) {
        return func_00166004(self);
    }
    return 0;
}

extern "C" int func_0015B0DC(PigMain *self)
{
    if (PigCheckBlocked(self, 0xC) == 0) {
        return func_00166048(self);
    }
    return 0;
}

extern "C" int func_0015B154(PigMain *self)
{
    if (PigCheckBlocked(self, 0xD) == 0) {
        return func_00166128(self);
    }
    return 0;
}

extern "C" int func_0015B1CC(PigMain *self)
{
    if (PigCheckBlocked(self, 0xE) == 0) {
        return func_00166108(self);
    }
    return 0;
}

extern "C" int func_0015B244(PigMain *self)
{
    if (PigCheckBlocked(self, 0xF) == 0) {
        return func_00166178(self);
    }
    return 0;
}

extern "C" int func_0015B2BC(PigMain *self)
{
    if (PigCheckBlocked(self, 0x10) != 0) {
        return 0;
    }
    int f = ((PigObjStatView *)self->m_objStat)->m_partsFlags;
    if (f & 8) {
        if (f & 0x10) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0015B34C(PigMain *self)
{
    if (PigCheckBlocked(self, 0x11) != 0) {
        return 0;
    }
    int f = ((PigObjStatView *)self->m_objStat)->m_partsFlags;
    if (f & 2) {
        if (f & 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_0015B3DC(PigMain *self)
{
    if (PigCheckBlocked(self, 0x12) != 0) {
        return 0;
    }
    return ((PigObjStatView *)self->m_objStat)->m_partsFlags & 1;
}

extern "C" int func_0015B454(PigMain *self)
{
    if (PigCheckBlocked(self, 0x13) != 0) {
        return 0;
    }
    int f = ((PigObjStatView *)self->m_objStat)->m_partsFlags;
    if (!(f & 2)) {
        if (!(f & 4)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int func_0015B4E4(PigMain *self)
{
    if (PigCheckBlocked(self, 0x14) != 0) {
        return 0;
    }
    int f = ((PigObjStatView *)self->m_objStat)->m_partsFlags;
    if (!(f & 8)) {
        if (!(f & 0x10)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int func_0015B574(PigMain *self)
{
    if (PigCheckBlocked(self, 0x15) == 0) {
        return func_00166198(self);
    }
    return 0;
}

extern "C" int func_0015B5EC(ObjStat *obj)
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

// NON_MATCHING: 221/291 differ, 19 relocs differ (size 0x48C, game 0x4A0), 33 edits
#ifdef NON_MATCHING
extern "C" int func_001DC48C(void *, unsigned short, int, void *);
static inline int PigHasPartZero(ACHRstat *stat)
{
    return (stat->m_unk3EC[0] & 1) != 0;
}

extern "C" int func_0015B8B8(ObjStat *obj)
{
    register ACHRstat *stat PS2_REG("$17") = static_cast<ACHRstat *>(obj);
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
        goto unavailable;
    }
    {
        int *flags = stat->m_unk3EC;
        if (*flags & 2) {
            if (*flags & 4) {
                goto unavailable;
            }
        }
        if (*flags & 8) {
            if (*flags & 0x10) {
                goto unavailable;
            }
        }
    }
    goto search;
unavailable:
    return 0;

search:

    float bestZ = 490000.0f;
    func_001D890C(stat, &origin.x);
    int result = 0;
    func_001D35AC(&D_007812C0, &origin, &list, 5, 0, 0, 700.0f);
    float bestX = bestZ;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        lookup.oid = (*it)->m_oid;
        if (lookup.oid == 0 || func_001637CC(&D_007B2140, lookup.oid) != 0) {
            continue;
        }

        unsigned short uid = (*it)->m_uid;
        if (uid == 0xBD3 && __builtin_expect(PigHasPartZero(stat), 0)) {
            char *base = reinterpret_cast<char *>(&D_007812C0);
            void *unq = base + offsetof(GamMan, m_unq);
            func_001DC48C(unq, stat->m_uid, 0x4F, &lookup.firstUid);
            func_001DC48C(unq, stat->m_uid, 0x50, &lookup.secondUid);
        } else if (uid == 0xBD7 && __builtin_expect(stat->m_unk3EC[0] & 2, 0)) {
            char *base = reinterpret_cast<char *>(&D_007812C0);
            void *unq = base + offsetof(GamMan, m_unq);
            func_001DC48C(unq, stat->m_uid, 0x51, &lookup.firstUid);
            func_001DC48C(unq, stat->m_uid, 0x52, &lookup.secondUid);
        } else if (uid == 0xBD5 && __builtin_expect(stat->m_unk3EC[0] & 4, 0)) {
            char *base = reinterpret_cast<char *>(&D_007812C0);
            void *unq = base + offsetof(GamMan, m_unq);
            func_001DC48C(unq, stat->m_uid, 0x53, &lookup.firstUid);
            func_001DC48C(unq, stat->m_uid, 0x54, &lookup.secondUid);
        } else if (uid == 0xBD6 && __builtin_expect(stat->m_unk3EC[0] & 8, 0)) {
            char *base = reinterpret_cast<char *>(&D_007812C0);
            void *unq = base + offsetof(GamMan, m_unq);
            func_001DC48C(unq, stat->m_uid, 0x55, &lookup.firstUid);
            func_001DC48C(unq, stat->m_uid, 0x56, &lookup.secondUid);
        } else if (uid == 0xBD4 && __builtin_expect(stat->m_unk3EC[0] & 0x10, 0)) {
            char *base = reinterpret_cast<char *>(&D_007812C0);
            void *unq = base + offsetof(GamMan, m_unq);
            func_001DC48C(unq, stat->m_uid, 0x57, &lookup.firstUid);
            func_001DC48C(unq, stat->m_uid, 0x58, &lookup.secondUid);
        } else {
            continue;
        }
        if (lookup.firstUid == uid || lookup.secondUid == uid) {
            func_001DB71C(*it, &position.x);
            if (func_0016976C(&origin.x, &position.x) != 0) {
                float dx = position.x - origin.x;
                float dz = position.z - origin.z;
                float dxSquared = dx * dx;
                float dzSquared = dz * dz;
                if (dxSquared + dzSquared < bestX + bestZ) {
                    result = lookup.oid;
                    bestX = dxSquared;
                    bestZ = dzSquared;
                }
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/PigMain", func_0015B8B8);
#endif

extern "C" void PigOutParts__vfunc_02(PigOutParts *self)
{
  PigObjStatView *stat = (PigObjStatView *) self->m_unk08;
  int motion;
  if (stat->m_partsFlags & 8)
  {
    if (((PigObjStatView *) self->m_unk08)->m_partsFlags & 0x10)
    {
      motion = 0xA;
      goto done;
    }
  }
  if (!(((PigObjStatView *) self->m_unk08)->m_partsFlags & 8))
  {
    if ((((PigObjStatView *) self->m_unk08)->m_partsFlags & 0x10) == 0)
    {
      motion = 0x14;
      goto done;
    }
  }
  motion = 1;
  done:
  self->m_unk04 = 0;

  func_001680A0(self, motion, 0);
}

extern "C" int PigOutParts__vfunc_03(void)
{
    return -1;
}

extern "C" void PigOutParts__vfunc_04(void)
{
    func_00166AD0();
}

extern "C" void PigOutTackle__vfunc_02(PigOutTackle *self)
{
    func_00166EB4(self, 0x64);
    self->m_unk38 = 0;
    self->m_unk3C = 0;
    func_00166F50(self, self->m_unk14, 300.0f);
    self->m_unk04 = 0;
}

static inline int PigAnimDone(EmyOut *self)
{
    int ret = func_001D19A8(&D_007812C0, self->m_unk00);
    if (ret != 0) {
        self->m_owner->m_unk2C = 1;
    }
    return ret;
}

// NON_MATCHING: 97/206 differ, 11 relocs differ (size 0x338, game 0x33C), 34 edits
#ifdef NON_MATCHING
class TskEnemyMove;
extern ObjStat *D_007A3350;
extern ObjStat *D_007A3354;
extern "C" int func_001694CC(EmyOut *, int);
extern "C" int func_00169F94(unsigned int, int, unsigned int, float);
extern "C" void func_001D10D0(GamMan *, unsigned int, int);
extern "C" void func_001D1410(GamMan *, unsigned int, int);
extern "C" void func_001FAC60(unsigned int, void *, int, int, int, unsigned int, int);
extern "C" void func_00202F10(TskEnemyMove *);
extern "C" int PigOutTackle__vfunc_03(PigOutTackle *self)
{
    int state = self->m_unk04;
    int result = -1;
    switch (state) {
    case 0: {
        if (self->m_unk24 != 0) {
            func_00202F10((TskEnemyMove *)self->m_owner->m_unk1F0);
            int arrived = self->m_unk24;
            if (arrived == 1) {
                func_001680A0(self, 0x4D, 0);
                int sound = func_001694CC(self, 0xB);
                self->m_unk04 = arrived;
                self->m_unk2C = sound;
            } else {
                return 0x17;
            }
        }
        break;
    }
    case 1: {
        if (PigAnimDone(self)) {
            func_001680A0(self, 0x4C, 0x100);
            if (func_0010423C(0, 0x63) < 0x46) {
                self->m_timer = 0x1C;
            } else {
                self->m_timer = 0x2A;
            }
            GamMan *game = &D_007812C0;
            func_001D1410(game, self->m_unk00, 0x40);
            func_001D10D0(game, self->m_unk00, 0x10000000);
            func_001D10D0(game, self->m_unk00, 0x400);
            func_001D10D0(game, self->m_unk00, 0x04000000);
            self->m_unk04 = 2;
        }
        break;
    }
    case 2: {
        if (--self->m_timer == 0) {
            GamMan *game = &D_007812C0;
            func_001D10D0(game, self->m_unk00, 0x40);
            func_001D1410(game, self->m_unk00, 0x10000000);
            func_001D1410(game, self->m_unk00, 0x400);
            func_001D1410(game, self->m_unk00, 0x04000000);
            func_001680A0(self, 0x4E, 0);
            self->m_unk04 = 3;
            break;
        }
        if (!self->m_unk38 && D_006E9840.func_00118FEC() != 9) {
            register unsigned int target PS2_REG("$6") = 0;
            if (D_007A3350) {
                target = D_007A3350->m_oid;
            }
            register unsigned int player PS2_REG("$16") = target;
            if (func_00169F94(self->m_unk00, 1, target, 50.0f)) {
                register int hit PS2_REG("$2") = 1;
                self->m_unk38 = hit;
                func_001694CC(self, 0);
                func_001FAC60(0xB, (void *)self->m_unk00, 0, 0, 0x18, player, 0);
            }
        }
        if (self->m_unk3C) {
            return result;
        }
        if (D_006E9840.func_00119090() == 0xA) {
            return result;
        }
        if (D_006E9840.func_00119090() != 0xD) {
            register unsigned int dog PS2_REG("$16") = 0;
            if (D_007A3354) {
                dog = D_007A3354->m_oid;
            }
            if (func_00169F94(self->m_unk00, 1, dog, 50.0f)) {
                register int hit PS2_REG("$2") = 1;
                self->m_unk3C = hit;
                func_001694CC(self, 0);
                func_001FAC60(0xB, (void *)self->m_unk00, 0, 0, 0x18, dog, 0);
                return result;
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
#else
INCLUDE_ASM("asm/nonmatchings/unk/PigMain", PigOutTackle__vfunc_03);
#endif

extern "C" void PigOutTackle__vfunc_04(void)
{
    func_00166AD0();
}

extern "C" void PigOutTest__vfunc_02(PigOutTest *self)
{
    self->m_unk04 = 0;
}

extern "C" int PigOutTest__vfunc_03(PigOutTest *self)
{
    switch (self->m_unk04) {
    case 0:
        func_001680A0(self, 0x36, 0);
        self->m_unk04 = 1;
        break;
    case 1:
        if (PigAnimDone(self) != 0) {
            func_001680A0(self, 0x36, 0);
            self->m_unk04 = 1;
        }
        break;
    case 2:
        if (PigAnimDone(self) != 0) {
            func_001680A0(self, 0x34, 0);
            self->m_unk04 = 3;
        }
        break;
    case 3:
        if (PigAnimDone(self) != 0) {
            func_001680A0(self, 0x30, 0);
            self->m_unk04 = 1;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0DD8);
INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0DE8);
INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0DF8);
INCLUDE_RODATA("asm/nonmatchings/unk/PigMain", D_002F0E08);
