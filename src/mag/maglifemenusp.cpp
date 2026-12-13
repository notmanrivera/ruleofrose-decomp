#include "ror.h"
#include "include_asm.h"
#include "bed/bedpad.h"
#include "dog/dogactor.h"
extern void *_vt$8MagLife0[];
struct Tbl4s_v09 {
    short m_a[4];
};
struct Tbl3s_v09 {
    short m_a[3];
};
extern const Tbl4s_v09 D_002ED0F0;
extern const Tbl3s_v09 D_002ED0F8;
struct MagSceneSp {
    unsigned char m_pad00[0x2920];
    DogActor m_actor[0x80];         // +0x2920
    int m_unk29120[0x100];          // +0x29120

    DogActor *getActor(int n) { return &m_actor[n]; }
};
struct Tbl5_v09 {
    int m_a[5];
};
extern const Tbl5_v09 D_002ED090;
extern "C" int func_00138ED0__8MagSceneP7I3dDrawiPCc(void *, void *, int, const char *);
extern "C" void func_0013C930(void *);
extern "C" void func_001026B0(int theN, int theFade, int theA);
struct MagMenuSp2 {
    int m_mode;                     // +0x00
    int m_unk04;                    // +0x04
    int m_unk08;                    // +0x08
    int m_unk0C;                    // +0x0C
    int m_unk10;                    // +0x10
    void *m_vtable;                 // +0x14
    int m_unk18;                    // +0x18
    int m_unk1C;                    // +0x1C
    void *m_scene20;                // +0x20
    int m_hide;                     // +0x24
    int m_unk28;                    // +0x28
    int m_unk2C;                    // +0x2C
    void *m_scene;                  // +0x30
    int m_unk34;                    // +0x34
    int m_unk38;                    // +0x38
    int m_unk3C;                    // +0x3C
    int m_chara[4];                 // +0x40
    int m_unk50;                    // +0x50
    int m_unk54[3];                 // +0x54
    int m_unk60[3];                 // +0x60
    int m_unk6C;                    // +0x6C

    void setMode(int mode) { m_unk04 = -1; m_mode = mode; }
};
extern void *_vt$19MagLifeMenuSpecial2[];
struct ALIGNED(8) MagMenuSp1 {
    int m_mode;                     // +0x00
    int m_unk04;                    // +0x04
    int m_unk08;                    // +0x08
    int m_unk0C;                    // +0x0C
    int m_unk10;                    // +0x10
    void *m_vtable;                 // +0x14
    int m_unk18;                    // +0x18
    int m_unk1C;                    // +0x1C
    void *m_scene20;                // +0x20
    int m_hide;                     // +0x24
    int m_unk28;                    // +0x28
    int m_unk2C;                    // +0x2C
    void *m_scene;                  // +0x30
    int m_unk34;                    // +0x34
    int m_unk38;                    // +0x38
    int m_unk3C;                    // +0x3C
    int m_chara[5];                 // +0x40
    int m_unk54;                    // +0x54
    int m_unk58[3];                 // +0x58
    int m_unk64[3];                 // +0x64
    int m_unk70;                    // +0x70

    void setMode(int mode) { m_unk04 = -1; m_mode = mode; }
};
extern void *_vt$18MagLifeMenuSpecial[];
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" int Xii_func_0013CA10(int) asm("func_0013CA10");
extern "C" int Xiiii_ror_assert(int, int, int) asm("ror_assert");
extern "C" int Xiiu_func_00139010(int, unsigned int) asm("func_00139010");
#undef ASSERT_FILE
#define ASSERT_FILE D_002ED070
extern const char D_002ED070[];
extern const char D_002ED088[];
extern const char D_002ED0A8[];
struct MagMenuSp {
    int m_unk00[0x30 / 4];
    void *m_scene;                  // +0x30
    int m_unk34[3];
    int m_chara[5];                 // +0x40
};
extern "C" void func_00139010(void *theScene, int theN);
extern "C" void func_0013CA10(void *theScene);

extern "C" void MagLifeMenuSpecial__vfunc_09(MagMenuSp1 *self)
{
    int i;

#line 47
    ASSERT_S(self->m_scene, D_002ED088);
    Tbl5_v09 tbl = D_002ED090;
    for (i = 0; i < 5; i++) {
        int id = func_00138ED0__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, tbl.m_a[i], 0);
        self->m_chara[i] = id;
        ((MagSceneSp *)self->m_scene)->m_unk29120[id] |= 8;
    }
    func_0013C930(self->m_scene);
    self->m_unk04 = -1;
    self->m_mode = 0;
}

extern "C" void MagLifeMenuSpecial__vfunc_10(MagMenuSp *self)
{
    if (self->m_chara[0] >= 0) {
#line 76
        ASSERT_S(self->m_scene, D_002ED088);
        int *p = self->m_chara;
        for (int i = 0; i < 5; i++) {
            func_00139010(self->m_scene, *p);
            *p = -1;
            p++;
        }
        func_0013CA10(self->m_scene);
    }
}


extern "C" int MagLifeMenuSpecial__vfunc_11(MagMenuSp *self)
{
    return self->m_chara[4] >= 0;
}


extern "C" int MagLifeMenuSpecial__vfunc_12(MagMenuSp1 *self, BedPad *pad)
{
    if (self->m_mode == 6) {
        return self->m_unk70;
    }
    if (self->m_mode == 2) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk70 = 1;
            self->setMode(5);
        } else if ((repeat >> BEDPAD_BIT_CROSS) & 1) {
            if (self->m_unk58[0] == -0x4000 && self->m_unk58[1] == -0x4000 && self->m_unk58[2] == -0x4000) {
                self->setMode(4);
            }
        }

        int dpad = pad->m_dpadRepeat;
        if (dpad & BEDPAD_LEFT) {
            self->m_unk54--;
            if (self->m_unk54 < 0) {
                self->m_unk54 = 2;
            }
        } else if (dpad & BEDPAD_RIGHT) {
            self->m_unk54++;
            if (self->m_unk54 >= 3) {
                self->m_unk54 = 0;
            }
        } else if (dpad & BEDPAD_UP) {
            self->m_unk64[self->m_unk54] += 0x1000;
            if (self->m_unk64[self->m_unk54] < -0x4000) {
                self->m_unk64[self->m_unk54] += 0x8000;
            }
            if (self->m_unk64[self->m_unk54] >= 0x4000) {
                self->m_unk64[self->m_unk54] -= 0x8000;
            }
            self->setMode(3);
        } else if (dpad & BEDPAD_DOWN) {
            self->m_unk64[self->m_unk54] -= 0x1000;
            if (self->m_unk64[self->m_unk54] < -0x4000) {
                self->m_unk64[self->m_unk54] += 0x8000;
            }
            if (self->m_unk64[self->m_unk54] >= 0x4000) {
                self->m_unk64[self->m_unk54] -= 0x8000;
            }
            self->setMode(3);
        }

        for (int i = 0; i < 3; i++) {
            DogActor *actor = ((MagSceneSp *)self->m_scene)->getActor(self->m_chara[i + 1]);
#line 171
            ASSERT_S(actor, D_002ED0A8);
            if (i == self->m_unk54) {
                actor->m_attention = 0;
            } else {
                actor->m_attention = -1;
            }
        }
    }
    return 0;
}

// D_002ECEF8: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF08: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF20: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF38: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF50: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF68: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF80: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECF98: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECFB0: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECFC8: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECFE0: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ECFF8: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ED010: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ED028: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

// D_002ED040: the end of mag/maglifemenu's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED070);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED088);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED090);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0A8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0C0);

INCLUDE_ASM("asm/nonmatchings/mag/maglifemenusp", MagLifeMenuSpecial__vfunc_06);

extern "C" void func_0012E23C(MagMenuSp1 *self)
{
    int i;

#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_unk10 = 1;
    self->m_unk04 = -1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene20 = 0;
    self->m_vtable = _vt$18MagLifeMenuSpecial;
    self->m_scene = 0;
    self->m_unk54 = 0;
    self->m_unk70 = 0;
    for (i = 0; i < 5; i++) {
        self->m_chara[i] = -1;
    }
    self->m_unk34 = -1;
    self->m_scene = 0;
    for (i = 0; i < 3; i++) {
        self->m_unk58[i] = 0;
        self->m_unk64[i] = 0;
    }
    self->m_unk04 = -1;
    self->m_mode = 0;
}

extern "C" void MagLifeMenuSpecial__vfunc_01(MagMenuSp1 *self, int arg1)
{
    self->m_vtable = _vt$18MagLifeMenuSpecial;
    MagLifeMenuSpecial__vfunc_10((MagMenuSp *)self);
    self->m_vtable = _vt$8MagLife0;
    if (arg1 & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void MagLifeMenuSpecial2__vfunc_09(MagMenuSp2 *self)
{
    int i;

#line 392
    ASSERT_S(self->m_scene, D_002ED088);
    Tbl4s_v09 tbl0 = D_002ED0F0;
    Tbl3s_v09 tbl1 = D_002ED0F8;
    {
        int id = func_00138ED0__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, tbl0.m_a[self->m_unk34], 0);
        self->m_chara[0] = id;
        ((MagSceneSp *)self->m_scene)->m_unk29120[id] |= 8;
    }
    short *q = tbl1.m_a;
    int *p = &self->m_chara[1];
    for (i = 0; i < 3; i++) {
        int id = func_00138ED0__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, *q++, 0);
        *p++ = id;
        ((MagSceneSp *)self->m_scene)->m_unk29120[id] |= 8;
    }
    func_0013C930(self->m_scene);
    self->m_unk04 = -1;
    self->m_mode = 0;
}

extern "C" void MagLifeMenuSpecial2__vfunc_10(MagMenuSp *self)
{
    if (self->m_chara[0] >= 0) {
#line 430
        ASSERT_S(self->m_scene, D_002ED088);
        int *p;
        int i;
        for (i = 3, p = &self->m_chara[3]; i >= 0; i--) {
            func_00139010(self->m_scene, *p);
            *p = -1;
            p--;
        }
        func_0013CA10(self->m_scene);
    }
}


extern "C" int MagLifeMenuSpecial2__vfunc_11(MagMenuSp *self)
{
    return self->m_chara[3] >= 0;
}


// NON_MATCHING: 2/199 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int MagLifeMenuSpecial2__vfunc_12(MagMenuSp2 *self, BedPad *pad)
{
    if (self->m_mode == 8) {
        return self->m_unk6C;
    }
    if (self->m_mode == 3) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_unk6C = 1;
            self->setMode(7);
        } else if ((repeat >> BEDPAD_BIT_CROSS) & 1) {
            int n = self->m_unk38;
            int d0 = -((n / 100) % 10) * 0x1000;
            if (d0 < -0x5000) {
                d0 += 0xA000;
            }
            register int d1 PS2_REG("$7") = -((n / 10) % 10) * 0x1000;
            if (d1 < -0x5000) {
                d1 += 0xA000;
            }
            register int d2 PS2_REG("$8") = -(n % 10) * 0x1000;
            if (d2 < -0x5000) {
                d2 += 0xA000;
            }
            register int m0 PS2_REG("$6") = self->m_unk54[0];
            if (m0 == d0 && self->m_unk54[1] == d1 && self->m_unk54[2] == d2) {
                self->m_unk6C = 2;
                self->setMode(5);
            } else {
                self->setMode(5);
                self->m_unk6C = 0;
            }
            func_001026B0(0xC2, 0, 0);
        }

        int dpad = pad->m_dpadRepeat;
        int changed = 0;
        if (dpad & BEDPAD_LEFT) {
            self->m_unk50--;
            if (self->m_unk50 < 0) {
                self->m_unk50 = 2;
            }
        } else if (dpad & BEDPAD_RIGHT) {
            self->m_unk50++;
            if (self->m_unk50 >= 3) {
                self->m_unk50 = 0;
            }
        } else if (dpad & BEDPAD_UP) {
            self->m_unk60[self->m_unk50] += 0x1000;
            if (self->m_unk60[self->m_unk50] < -0x5000) {
                self->m_unk60[self->m_unk50] += 0xA000;
            }
            if (self->m_unk60[self->m_unk50] >= 0x5000) {
                self->m_unk60[self->m_unk50] -= 0xA000;
            }
            self->setMode(4);
            changed = 1;
        } else if (dpad & BEDPAD_DOWN) {
            self->m_unk60[self->m_unk50] -= 0x1000;
            if (self->m_unk60[self->m_unk50] < -0x5000) {
                self->m_unk60[self->m_unk50] += 0xA000;
            }
            if (self->m_unk60[self->m_unk50] >= 0x5000) {
                self->m_unk60[self->m_unk50] -= 0xA000;
            }
            self->setMode(4);
            changed = 1;
        }

        for (int i = 0; i < 3; i++) {
            DogActor *actor = ((MagSceneSp *)self->m_scene)->getActor(self->m_chara[i + 1]);
#line 543
            ASSERT_S(actor, D_002ED0A8);
            if (i == self->m_unk50) {
                actor->m_attention = 1;
            } else {
                actor->m_attention = -1;
            }
        }
        if (changed) {
            func_001026B0(0xC1, 0, 0);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifemenusp", MagLifeMenuSpecial2__vfunc_12);
#endif

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0F8);

INCLUDE_ASM("asm/nonmatchings/mag/maglifemenusp", MagLifeMenuSpecial2__vfunc_06);

extern "C" void func_0012EEF0(MagMenuSp2 *self)
{
    int i;

#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_unk10 = 1;
    self->m_unk04 = -1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene20 = 0;
    self->m_vtable = _vt$19MagLifeMenuSpecial2;
    self->m_scene = 0;
    self->m_unk50 = 0;
    self->m_unk6C = 0;
    for (i = 0; i < 4; i++) {
        self->m_chara[i] = -1;
    }
    self->m_unk34 = -1;
    self->m_scene = 0;
    for (i = 0; i < 3; i++) {
        self->m_unk54[i] = 0;
        self->m_unk60[i] = 0;
    }
    self->m_unk04 = -1;
    self->m_mode = 0;
}

extern "C" void MagLifeMenuSpecial2__vfunc_01(MagMenuSp2 *self, int arg1)
{
    self->m_vtable = _vt$19MagLifeMenuSpecial2;
    MagLifeMenuSpecial2__vfunc_10((MagMenuSp *)self);
    self->m_vtable = _vt$8MagLife0;
    if (arg1 & 1) {
        return __builtin_delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED148);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED158);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED170);
