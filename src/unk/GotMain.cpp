#include "include_asm.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"

struct GotVtblEntry {
    short m_delta;
    short m_pad;
    int m_fn;
};

struct GotStateTable {
    unsigned char m_unk00;
    unsigned char m_count;
    unsigned char m_pad02[0xA];
    signed char *m_table;
};

struct GotObjStatView {
    unsigned char m_pad00[0x3EC];
    int m_partsFlags;                   // +0x3EC
};

struct GotMain : EmyMain {
    int m_condFlags[0x18];              // +0x204..+0x263
    signed char m_unk264;               // +0x264
    unsigned char m_unk265;             // +0x265
    unsigned char m_pad266[2];          // +0x266..+0x267
    int m_unk268;                       // +0x268
    int m_unk26C;                       // +0x26C
};
STATIC_ASSERT(sizeof(GotMain) == 0x270, GotMain_size);

struct GotOutParts : EmyOut {
};

struct GotOutTest : EmyOut {
};

extern int _vt$7GotMain;

extern "C" void Xv___builtin_delete(void *) asm("__builtin_delete");
extern "C" int X_EmyMain__vfunc_01(EmyMain *, int) asm("EmyMain__vfunc_01");
extern "C" int func_001637CC(void *, int);
extern "C" int func_00165734(...);
extern "C" int func_00165794(GotMain *);
extern "C" int func_00165A68(GotMain *);
extern "C" int func_00165AA8(GotMain *);
extern "C" int func_00165D38(GotMain *);
extern "C" int func_00165D7C(GotMain *);
extern "C" int func_00166004(GotMain *);
extern "C" int func_00166048(GotMain *);
extern "C" int func_00166108(GotMain *);
extern "C" int func_00166128(GotMain *);
extern "C" int func_00166178(GotMain *);
extern "C" int func_00166198(GotMain *);
extern "C" int func_00166AD0(...);
extern "C" int func_001685C0(EmyOut *, int, int);
extern "C" int func_0016968C(void *, int);
extern "C" int func_001696FC(void *, int);
extern "C" int func_0016976C(const float *, const float *);
extern "C" int func_00169BAC(float, float, int, int, void *);
extern "C" int func_001CBEDC(void *, int);
extern "C" int func_001D19A8(void *, unsigned int);
extern "C" int func_001D35AC(void *, const float *, void *, int, unsigned int, unsigned int, float);
extern "C" int func_001D890C(void *, float *);
extern "C" int func_001DA228(void *, int, void *);
extern "C" int func_00158EB4(GotMain *);
extern "C" int func_00158F2C(GotMain *);
extern "C" int func_0015908C(GotMain *);
extern "C" int func_00159104(GotMain *);
extern "C" int func_0015917C(GotMain *);
extern "C" int func_001591F4(GotMain *);
extern "C" int func_0015926C(GotMain *);
extern "C" int func_001592F0(GotMain *);
extern "C" int func_00159368(GotMain *);
extern "C" int func_001593E0(GotMain *);
extern "C" int func_00159458(GotMain *);
extern "C" int func_001594D0(GotMain *);
extern "C" int func_00159560(GotMain *);
extern "C" int func_001595F0(GotMain *);
extern "C" int func_00159668(GotMain *);
extern "C" int func_001596F8(GotMain *);
extern "C" int func_00159788(GotMain *);
extern "C" int func_00159800(GotObjStatView *);
extern "C" int func_00159AF8(ACHRstat *);

extern MagSystem D_006E9840;
extern int D_007A3208;
extern int D_007B2140;

static inline int GotCheckBlocked(GotMain *self, int idx)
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

INCLUDE_ASM("asm/nonmatchings/unk/GotMain", func_001583D4);

extern "C" void GotMain__vfunc_01(GotMain *self, int flags)
{
    self->m_vtbl = &_vt$7GotMain;
    X_EmyMain__vfunc_01(self, 0);
    if (flags & 1) {
        return Xv___builtin_delete(self);
    }
}

extern "C" void GotMain__vfunc_04(GotMain *self)
{
    if (D_007A3208 & 0x40000) {
        self->m_unk268 = func_00159800(static_cast<GotObjStatView *>(self->m_objStat));
        self->m_unk26C = func_00159AF8(static_cast<ACHRstat *>(self->m_objStat));
    }
    if (self->m_unk28 != 0 && self->m_unk2C != 0 && self->m_nextState == -1) {
        if (self->m_condFlags[21] != 0 && func_00159788(self) != 0) {
            self->m_nextState = 21;
        }
        if (self->m_condFlags[20] != 0 && func_001596F8(self) != 0) {
            self->m_nextState = 20;
        }
        if (self->m_condFlags[19] != 0 && func_00159668(self) != 0) {
            self->m_nextState = 19;
        }
        if (self->m_condFlags[18] != 0 && func_001595F0(self) != 0) {
            self->m_nextState = 18;
        }
        if (self->m_condFlags[17] != 0 && func_00159560(self) != 0) {
            self->m_nextState = 17;
        }
        if (self->m_condFlags[16] != 0 && func_001594D0(self) != 0) {
            self->m_nextState = 16;
        }
        if (self->m_condFlags[15] != 0 && func_00159458(self) != 0) {
            self->m_nextState = 15;
        }
        if (self->m_condFlags[14] != 0 && func_001593E0(self) != 0) {
            self->m_nextState = 14;
        }
        if (self->m_condFlags[13] != 0 && func_00159368(self) != 0) {
            self->m_nextState = 13;
        }
        int result = func_00158F2C(self);
        int next;
        if (self->m_unk265 != 0) {
            next = result;
            self->m_unk265 = next;
            if ((result & 0xFF) == 0) {
                if (self->m_condFlags[6] != 0) {
                    int next = func_001696FC(self->m_brain, 6);
                    int blocked;
                    if (next == 0xB && self->m_unk268 == 0) {
                        blocked = 1;
                    } else if (next == 0xC && self->m_unk26C == 0) {
                        blocked = 1;
                    } else {
                        blocked = 0;
                    }
                    if (blocked == 0) {
                        self->m_nextState = 6;
                    }
                }
            } else {
                if (self->m_condFlags[12] != 0 && func_001592F0(self) != 0) {
                    self->m_nextState = 12;
                }
                if (self->m_condFlags[11] != 0 && func_0015926C(self) != 0) {
                    self->m_nextState = 11;
                }
                if (self->m_condFlags[10] != 0 && func_001591F4(self) != 0) {
                    self->m_nextState = 10;
                }
                if (self->m_condFlags[9] != 0 && func_0015917C(self) != 0) {
                    self->m_nextState = 9;
                }
                if (self->m_condFlags[8] != 0 && func_00159104(self) != 0) {
                    self->m_nextState = 8;
                }
                if (self->m_condFlags[7] != 0) {
                    if (func_0015908C(self) != 0) {
                        self->m_nextState = 7;
                    }
                }
            }
        } else {
            self->m_unk265 = result;
            if ((result & 0xFF) != 0 && self->m_condFlags[5] != 0) {
                next = func_001696FC(self->m_brain, 5);
                int blocked;
                if (next == 0xB && self->m_unk268 == 0) {
                    blocked = 1;
                } else if (next == 0xC && self->m_unk26C == 0) {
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
            int next = func_001696FC(self->m_brain, 4);
            int blocked;
            if (next == 0xB && self->m_unk268 == 0) {
                blocked = 1;
            } else if (next == 0xC && self->m_unk26C == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 4;
            }
        }
        if (self->m_condFlags[3] != 0 && (self->m_flags30 & 8)) {
            int next = func_001696FC(self->m_brain, 3);
            int blocked;
            if (next == 0xB && self->m_unk268 == 0) {
                blocked = 1;
            } else if (next == 0xC && self->m_unk26C == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 3;
            }
        }
        if (self->m_condFlags[2] != 0 && (self->m_flags30 & 4)) {
            int next = func_001696FC(self->m_brain, 2);
            int blocked;
            if (next == 0xB && self->m_unk268 == 0) {
                blocked = 1;
            } else if (next == 0xC && self->m_unk26C == 0) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (blocked == 0) {
                self->m_nextState = 2;
            }
        }
        if (self->m_condFlags[1] != 0 && func_00158EB4(self) != 0) {
            self->m_nextState = 1;
        }
    }
}

extern "C" void GotMain__vfunc_05(GotMain *self)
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
            self->m_unk264 = 0;
            self->m_unk265 = 0;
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

extern "C" void GotMain__vfunc_06(GotMain *self)
{
    EmyOut *curOut;
    GotVtblEntry *vt;

    if (self->m_stateChanged != 0) {
        curOut = self->m_curOut;
        vt = (GotVtblEntry *)((char *)curOut->m_vtbl + 0x20);
        ((void (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
        vt = (GotVtblEntry *)((char *)self->m_vtbl + 0x10);
        ((void (*)(void *))vt->m_fn)((char *)self + vt->m_delta);
    }
    curOut = self->m_curOut;
    vt = (GotVtblEntry *)((char *)curOut->m_vtbl + 0x18);
    self->m_nextState = ((int (*)(void *))vt->m_fn)((char *)curOut + vt->m_delta);
}

extern "C" int GotMain__vfunc_02(GotMain *self)
{
    int v;
    EmyOut *obj;
    GotVtblEntry *vt;
    register GotStateTable *tbl PS2_REG("$3");
    int count;
    register signed char *base PS2_REG("$7");
    register int v2 PS2_REG("$2");
    int i;
    int *dst;

    v = self->m_curState;
    if (v != 0) {
        if (v >= 0) {
            if (v < 0x10) {
                obj = ((EmyOut **)self->m_unk48)[v];
                self->m_curOut = obj;
                vt = (GotVtblEntry *)((char *)obj->m_vtbl + 0x10);
                ((void (*)(void *))vt->m_fn)((char *)obj + vt->m_delta);
            }
        }
    }
    i = 0;
    tbl = (GotStateTable *)self->m_unkE8;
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

extern "C" int func_00158EA0(void)
{
    return func_00165734();
}

extern "C" int func_00158EB4(GotMain *self)
{
    if (GotCheckBlocked(self, 1) == 0) {
        return func_00165794(self);
    }
    return 0;
}

// D_002F0D08..D_002F0D18: the end of unk/FshMain's .rodata now (config/splits_manual.tsv)

// NON_MATCHING: 76/89 differ, 9 relocs differ (size 0x164, game 0x160), 6 edits
#ifdef NON_MATCHING
static inline int GotHasBit0(GotObjStatView *s)
{
    int v = s->m_partsFlags & 1;
    return v != 0;
}

extern "C" int func_00158F2C(GotMain *self)
{
    if (func_00158EA0() == 0) {
        return 0;
    }
    float dist;
    int mode;
    int oid;
    int r1;
    int r2;
    if (GotHasBit0((GotObjStatView *)self->m_objStat)) {
        goto do_switch;
    }
    if (self->m_curState == 1) {
        goto do_switch;
    }
    func_001DA228(self->m_objStat, 0x5F, &dist);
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
    if (D_007812C0.m_pc != 0) {
        oid = D_007812C0.m_pc->m_oid;
    } else {
        oid = 0;
    }
    r1 = func_00169BAC(dist, 3.1415926218032837f, mode, oid, self->m_objStat);
    if (D_007812C0.m_dog != 0) {
        oid = D_007812C0.m_dog->m_oid;
    } else {
        oid = 0;
    }
    r2 = func_00169BAC(dist, 3.1415926218032837f, mode, oid, self->m_objStat);
    return (r1 != 0) | (r2 != 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/GotMain", func_00158F2C);
#endif

extern "C" int func_0015908C(GotMain *self)
{
    if (GotCheckBlocked(self, 7) == 0) {
        return func_00165A68(self);
    }
    return 0;
}

extern "C" int func_00159104(GotMain *self)
{
    if (GotCheckBlocked(self, 8) == 0) {
        return func_00165AA8(self);
    }
    return 0;
}

extern "C" int func_0015917C(GotMain *self)
{
    if (GotCheckBlocked(self, 9) == 0) {
        return func_00165D38(self);
    }
    return 0;
}

extern "C" int func_001591F4(GotMain *self)
{
    if (GotCheckBlocked(self, 0xA) == 0) {
        return func_00165D7C(self);
    }
    return 0;
}

extern "C" int func_0015926C(GotMain *self)
{
    if (GotCheckBlocked(self, 0xB) == 0) {
        return func_00166004(self);
    }
    return 0;
}

extern "C" int func_001592F0(GotMain *self)
{
    if (GotCheckBlocked(self, 0xC) == 0) {
        return func_00166048(self);
    }
    return 0;
}

extern "C" int func_00159368(GotMain *self)
{
    if (GotCheckBlocked(self, 0xD) == 0) {
        return func_00166128(self);
    }
    return 0;
}

extern "C" int func_001593E0(GotMain *self)
{
    if (GotCheckBlocked(self, 0xE) == 0) {
        return func_00166108(self);
    }
    return 0;
}

extern "C" int func_00159458(GotMain *self)
{
    if (GotCheckBlocked(self, 0xF) == 0) {
        return func_00166178(self);
    }
    return 0;
}

extern "C" int func_001594D0(GotMain *self)
{
    if (GotCheckBlocked(self, 0x10) != 0) {
        return 0;
    }
    int f = ((GotObjStatView *)self->m_objStat)->m_partsFlags;
    if (f & 8) {
        if (f & 0x10) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_00159560(GotMain *self)
{
    if (GotCheckBlocked(self, 0x11) != 0) {
        return 0;
    }
    int f = ((GotObjStatView *)self->m_objStat)->m_partsFlags;
    if (f & 2) {
        if (f & 4) {
            return 1;
        }
    }
    return 0;
}

extern "C" int func_001595F0(GotMain *self)
{
    if (GotCheckBlocked(self, 0x12) != 0) {
        return 0;
    }
    return ((GotObjStatView *)self->m_objStat)->m_partsFlags & 1;
}

extern "C" int func_00159668(GotMain *self)
{
    if (GotCheckBlocked(self, 0x13) != 0) {
        return 0;
    }
    int f = ((GotObjStatView *)self->m_objStat)->m_partsFlags;
    if (!(f & 2)) {
        if (!(f & 4)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int func_001596F8(GotMain *self)
{
    if (GotCheckBlocked(self, 0x14) != 0) {
        return 0;
    }
    int f = ((GotObjStatView *)self->m_objStat)->m_partsFlags;
    if (!(f & 8)) {
        if (!(f & 0x10)) {
            return 0;
        }
    }
    return 1;
}

extern "C" int func_00159788(GotMain *self)
{
    if (GotCheckBlocked(self, 0x15) == 0) {
        return func_00166198(self);
    }
    return 0;
}

// NON_MATCHING: 4/190 differ, 3 edits
#ifdef NON_MATCHING
extern "C" int func_00159800(GotObjStatView *arg0)
{
    float selfPos[4];
    float bestDelta[4];
    float pos[4];
    GamDynPool<ObjStat *> list(0x40);
    int result = 0;
    GamDynPool<ObjStat *>::iterator it;
    GamDynPool<ObjStat *>::iterator end;

    func_001D890C(arg0, selfPos);
    func_001D35AC(&D_007812C0, selfPos, &list, 5, 0x800000U, 0x04000000U, 700.0f);
    bestDelta[2] = 700.0f;
    bestDelta[0] = 700.0f;

    it = list.begin();
    end = list.end();
    for (; it != end; it++) {
        int oid = (*it)->m_oid;
        if (oid == 0) {
            continue;
        }
        if (func_001637CC(&D_007B2140, oid) != 0) {
            continue;
        }
        if (func_001CBEDC(&D_007812C0, oid) == 0xA2E) {
            int f = arg0->m_partsFlags;
            if (!(f & 2)) {
                if (!(f & 4)) {
                    continue;
                }
            }
        }
        func_001DB71C(*it, pos);
        pos[0] -= selfPos[0];
        pos[2] -= selfPos[2];
        float bx = bestDelta[0] < 0.0f ? -bestDelta[0] : bestDelta[0];
        float dx = pos[0] < 0.0f ? -pos[0] : pos[0];
        float dz = pos[2];
        float d = (dz < 0.0f) ? (dx - dz) : (dx + dz);
        float bz = bestDelta[2];
        if (d < ((bz < 0.0f) ? (bx - bz) : (bx + bz))) {
            if (func_0016976C(selfPos, pos) != 0) {
                result = oid;
                bestDelta[0] = pos[0];
                bestDelta[2] = pos[2];
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/GotMain", func_00159800);
#endif

INCLUDE_ASM("asm/nonmatchings/unk/GotMain", func_00159AF8);

#ifdef NON_MATCHING
extern "C" void GotOutParts__vfunc_02(GotOutParts *self)
{
    GotObjStatView *stat = (GotObjStatView *)self->m_unk08;
    int anim;

    if ((stat->m_partsFlags & 8) != 0 && (stat->m_partsFlags & 0x10) != 0) {
        anim = 0xA;
    } else if ((stat->m_partsFlags & 8) != 0 || (stat->m_partsFlags & 0x10) != 0) {
        anim = 1;
    } else {
        int val;
        func_001DA228(stat, 0x67, &val);
        anim = (func_001CBEDC(&D_007812C0, val) == 0xA2E) ? 0x4F : 0x14;
    }
    func_001685C0(self, anim, 0);
    self->m_unk04 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/GotMain", GotOutParts__vfunc_02);
#endif

extern "C" int GotOutParts__vfunc_03(void)
{
    return -1;
}

extern "C" void GotOutParts__vfunc_04(void)
{
    func_00166AD0();
}

extern "C" void GotOutTest__vfunc_02(GotOutTest *self)
{
    self->m_unk04 = 0;
}

static inline int GotAnimDone(EmyOut *self)
{
    int ret = func_001D19A8(&D_007812C0, self->m_unk00);
    if (ret != 0) {
        self->m_owner->m_unk2C = 1;
    }
    return ret;
}

extern "C" int GotOutTest__vfunc_03(GotOutTest *self)
{
    switch (self->m_unk04) {
    case 0:
        func_001685C0(self, 0x36, 0);
        self->m_unk04 = 1;
        break;
    case 1:
        if (GotAnimDone(self) != 0) {
            func_001685C0(self, 0x36, 0);
            self->m_unk04 = 1;
        }
        break;
    case 2:
        if (GotAnimDone(self) != 0) {
            func_001685C0(self, 0x34, 0);
            self->m_unk04 = 3;
        }
        break;
    case 3:
        if (GotAnimDone(self) != 0) {
            func_001685C0(self, 0x30, 0);
            self->m_unk04 = 1;
        }
        break;
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/GotMain", D_002F0D68);
INCLUDE_RODATA("asm/nonmatchings/unk/GotMain", D_002F0D78);
INCLUDE_RODATA("asm/nonmatchings/unk/GotMain", D_002F0D88);
