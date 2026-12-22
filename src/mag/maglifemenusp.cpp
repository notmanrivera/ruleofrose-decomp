#include "ror.h"
#include "include_asm.h"
#include "bed/bedpad.h"
#include "dog/dogactor.h"
#include "mag/magscenewin.h"
#include "utl/utlgame.h"
struct MagScene;
extern const char D_002ED0B0[];
extern const char D_002ED0C0[];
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
    int m_unk29120[0x80];           // +0x29120
    int *m_actor_snd[0x80];         // +0x29320
    unsigned char m_pad29520[0x1650];
    DogEntityEx m_camera;   // +0x2AB70

    DogActor *getActor(int n) { return &m_actor[n]; }
};
struct Tbl5_v09 {
    int m_a[5];
};
extern const Tbl5_v09 D_002ED090;
extern "C" int func_00138ED0__8MagSceneP7I3dDrawiPCc(void *, void *, int, const char *);
extern "C" int func_0010423C(int, int);
extern "C" void func_0013C930(MagScene *);   // mag/magscenecamera.h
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
extern "C" void func_00139010(MagScene *theScene, int theN);   // mag/magscene2.cpp
extern "C" void func_0013CA10(MagScene *theScene);   // mag/magscenecamera.h

extern "C" void init__18MagLifeMenuSpecialP10DogTexInfo(MagMenuSp1 *self)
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
    func_0013C930((MagScene *)self->m_scene);
    self->m_unk04 = -1;
    self->m_mode = 0;
}

extern "C" void term__18MagLifeMenuSpecial(MagMenuSp *self)
{
    if (self->m_chara[0] >= 0) {
#line 76
        ASSERT_S(self->m_scene, D_002ED088);
        int *p = self->m_chara;
        for (int i = 0; i < 5; i++) {
            func_00139010((MagScene *)self->m_scene, *p);
            *p = -1;
            p++;
        }
        func_0013CA10((MagScene *)self->m_scene);
    }
}


extern "C" int isInit__18MagLifeMenuSpecial(MagMenuSp *self)
{
    return self->m_chara[4] >= 0;
}


extern "C" int processPad__18MagLifeMenuSpecialRC6BedPad(MagMenuSp1 *self, BedPad *pad)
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

extern "C" void render__18MagLifeMenuSpecialP20tag_I3dRenderStage_s(MagMenuSp1 *self, void *theRenderStage)
{
    DogActor *actor[5];
    int i;

#line 189
    ASSERT_S(theRenderStage, D_002ED0B0);
    if (self->m_scene != 0 && self->m_chara[4] >= 0) {
        for (i = 0; i < 5; i++) {
            actor[i] = ((MagSceneSp *)self->m_scene)->getActor(self->m_chara[i]);
#line 202
            ASSERT_S(actor[i], D_002ED0C0);
        }

        switch (self->m_mode) {
        case 0: {
            float zero = 0.0f;
            DogEntityEx *cam = &((MagSceneSp *)self->m_scene)->m_camera;
            cam->m_pos.m_y = -60.0f;
            cam->m_pos.m_z = 200.0f;
            cam->m_dirty = 1;
            cam->m_pos.m_x = zero;
            cam->setRot(-0.099999996f, DOG_PI, zero);
            for (i = 0; i < 5; i++) {
                float z = 0.0f;
                DogActor *a = actor[i];
                a->m_dirty = 1;
                a->m_pos.m_y = z;
                a->m_pos.m_z = z;
                a->m_pos.m_x = z;
                actor[i]->setRot(z, z, z);
                actor[i]->transform();
            }
            actor[0]->setHide(true);
            self->setMode(1);
            func_00131184((MagScene *)self->m_scene, 0x1E, 7, 0);
            break;
        }
        case 1:
            if (func_00131550((MagScene *)self->m_scene) >= 5) {
                self->setMode(2);
            }
            break;
        case 3: {
            int moved = 0;
            for (i = 0; i < 3; i++) {
                int diff = self->m_unk64[i] - self->m_unk58[i];
                if (diff < -0x4000) {
                    diff += 0x8000;
                }
                if (diff >= 0x4000) {
                    diff -= 0x8000;
                }
                if (diff != 0) {
                    moved++;
                    if (diff > 0) {
                        self->m_unk58[i] += 0x100;
                    }
                    if (diff < 0) {
                        self->m_unk58[i] -= 0x100;
                    }
                } else {
                    if (self->m_unk58[i] < -0x4000) {
                        self->m_unk58[i] += 0x8000;
                    }
                    if (self->m_unk58[i] >= 0x4000) {
                        self->m_unk58[i] -= 0x8000;
                    }
                }
                actor[i + 1]->setRot((float)self->m_unk58[i] * DOG_PI2 / 32768.0f, 0.0f, 0.0f);
            }
            if (moved == 0) {
                self->setMode(2);
            }
            break;
        }
        case 4:
            if (self->m_unk04 <= 0) {
                self->m_unk70 = 2;
                for (i = 0; i < 4; i++) {
                    actor[i]->setHide(true);
                }
                ((MagSceneSp *)self->m_scene)->m_unk29120[self->m_chara[0]] = 8;
                actor[0]->setHide(false);
                actor[0]->func_0010AF18(0, 0, 0.016666694f, -1, -1);
                self->m_unk04 = 1;
                return;
            }
            if (actor[0]->func_0010A834() == 0) {
                self->setMode(6);
            }
            break;
        case 5:
            if (self->m_unk04 <= 0) {
                DogActor *a;
                int *p = &self->m_chara[4];
                int j;
                for (j = 0; j < 3; j++) {
                    a = ((MagSceneSp *)self->m_scene)->getActor(p[j]);
#line 303
                    ASSERT_S(a, D_002ED0A8);
                    a->m_attention = -1;
                }
                func_001311BC((MagScene *)self->m_scene, 0x1E, 7, 0);
                self->m_unk04 = 1;
            }
            if (func_00131550((MagScene *)self->m_scene) >= 5) {
                self->setMode(6);
                func_00131184((MagScene *)self->m_scene, 0x1E, 7, 0);
            }
            break;
        case 6:
            break;
        }
    }
}

extern "C" void __18MagLifeMenuSpecial(MagMenuSp1 *self)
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
    term__18MagLifeMenuSpecial((MagMenuSp *)self);
    self->m_vtable = _vt$8MagLife0;
    if (arg1 & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void init__19MagLifeMenuSpecial2P10DogTexInfo(MagMenuSp2 *self)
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
    func_0013C930((MagScene *)self->m_scene);
    self->m_unk04 = -1;
    self->m_mode = 0;
}

extern "C" void term__19MagLifeMenuSpecial2(MagMenuSp *self)
{
    if (self->m_chara[0] >= 0) {
#line 430
        ASSERT_S(self->m_scene, D_002ED088);
        int *p;
        int i;
        for (i = 3, p = &self->m_chara[3]; i >= 0; i--) {
            func_00139010((MagScene *)self->m_scene, *p);
            *p = -1;
            p--;
        }
        func_0013CA10((MagScene *)self->m_scene);
    }
}


extern "C" int isInit__19MagLifeMenuSpecial2(MagMenuSp *self)
{
    return self->m_chara[3] >= 0;
}


// NON_MATCHING: 2/199 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int processPad__19MagLifeMenuSpecial2RC6BedPad(MagMenuSp2 *self, BedPad *pad)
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
INCLUDE_ASM("asm/nonmatchings/mag/maglifemenusp", processPad__19MagLifeMenuSpecial2RC6BedPad);
#endif

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED0F8);

extern "C" void render__19MagLifeMenuSpecial2P20tag_I3dRenderStage_s(MagMenuSp2 *self, void *theRenderStage)
{
    DogActor *actor[4];
    int i;

#line 567
    ASSERT_S(theRenderStage, D_002ED0B0);
    if (self->m_scene != 0 && self->m_chara[3] >= 0) {
        for (i = 0; i < 4; i++) {
            actor[i] = ((MagSceneSp *)self->m_scene)->getActor(self->m_chara[i]);
#line 580
            ASSERT_S(actor[i], D_002ED0C0);
        }

        switch (self->m_mode) {
        case 0: {
            float zero = 0.0f;
            DogEntityEx *cam = &((MagSceneSp *)self->m_scene)->m_camera;
            cam->m_pos.m_y = -20.0f;
            cam->m_pos.m_z = 80.0f;
            cam->m_dirty = 1;
            cam->m_pos.m_x = zero;
            cam->setRot(-0.099999996f, DOG_PI, zero);
            for (i = 0; i < 4; i++) {
                float z = 0.0f;
                DogActor *a = actor[i];
                a->m_dirty = 1;
                a->m_pos.m_y = z;
                a->m_pos.m_z = z;
                a->m_pos.m_x = z;
                actor[i]->setRot(z, z, z);
                actor[i]->transform();
            }
            self->setMode(1);
            func_00131184((MagScene *)self->m_scene, 0x1E, 7, 0);
            break;
        }
        case 1:
            if (func_00131550((MagScene *)self->m_scene) >= 5) {
                self->setMode(2);
            }
            break;
        case 2: {
            float center[4];
            float radius;
            func_0021A828(((MagSceneSp *)self->m_scene)->getActor(self->m_chara[0])->m_i3r_root, center, &radius);
            int t = self->m_unk04;
            if (t < 0) {
                t = 0;
            }
            float f = t;
            DogEntityEx *cam = &((MagSceneSp *)self->m_scene)->m_camera;
            float x = 0.0f;
            float y = f * (60.0f - radius) * 0.25f / 30.0f + -20.0f;
            float z = 80.0f - f * (70.0f - radius) / 30.0f;
            cam->m_dirty = 1;
            cam->m_pos.m_x = x;
            cam->m_pos.m_y = y;
            cam->m_pos.m_z = z;
            cam->setRot(-0.099999996f - f * (60.0f - radius) / 300.0f / 30.0f, DOG_PI, x);
            if (t >= 0x1F) {
                self->setMode(3);
            }
            break;
        }
        case 4: {
            int moved = 0;
            for (i = 0; i < 3; i++) {
                int diff = self->m_unk60[i] - self->m_unk54[i];
                if (diff < -0x5000) {
                    diff += 0xA000;
                }
                if (diff >= 0x5000) {
                    diff -= 0xA000;
                }
                if (diff != 0) {
                    moved++;
                    if (diff > 0) {
                        self->m_unk54[i] += 0x100;
                    }
                    if (diff < 0) {
                        self->m_unk54[i] -= 0x100;
                    }
                } else {
                    if (self->m_unk54[i] < -0x5000) {
                        self->m_unk54[i] += 0xA000;
                    }
                    if (self->m_unk54[i] >= 0x5000) {
                        self->m_unk54[i] -= 0xA000;
                    }
                }
                actor[i + 1]->setRot((float)self->m_unk54[i] * DOG_PI2 / 40960.0f, 0.0f, 0.0f);
            }
            if (moved == 0) {
                self->setMode(3);
            }
            break;
        }
        case 5:
            if (self->m_unk04 < 0x14) {
                float x = (float)(func_0010423C(0, 10) - 5) * 0.08f;
                float y = (float)(func_0010423C(0, 10) - 5) * 0.08f;
                for (int j = 0; j < 4; j++) {
                    DogActor *a = ((MagSceneSp *)self->m_scene)->getActor(self->m_chara[j]);
                    a->m_pos.m_x = x;
                    a->m_pos.m_y = y;
                    a->m_pos.m_z = 0.0f;
                    a->m_dirty = 1;
                }
            } else if (self->m_unk04 < 0x28) {
                for (int j = 0; j < 4; j++) {
                    DogActor *a = ((MagSceneSp *)self->m_scene)->getActor(self->m_chara[j]);
                    float z = 0.0f;
                    a->m_pos.m_x = z;
                    a->m_pos.m_y = z;
                    a->m_pos.m_z = z;
                    a->m_dirty = 1;
                }
            } else if (self->m_unk6C != 0) {
                func_001026B0(0xC3, 0, 0);
                self->setMode(6);
            } else {
                func_001026B0(0xC4, 0, 0);
                self->setMode(3);
            }
            break;
        case 6:
            if (self->m_unk04 <= 0) {
                self->m_unk6C = 2;
                actor[0]->func_0010BF00(0);
                actor[0]->func_0010AF18(1, 0, 0.016666694f, -1, -1);
                self->m_unk04 = 1;
            } else if (actor[0]->func_0010A834() == 0) {
                self->setMode(8);
            }
            break;
        case 7:
            if (self->m_unk04 <= 0) {
                DogActor *a;
                int *p = &self->m_chara[1];
                int j;
                for (j = 0; j < 3; j++) {
                    a = ((MagSceneSp *)self->m_scene)->getActor(p[j]);
#line 737
                    ASSERT_S(a, D_002ED0A8);
                    a->m_attention = -1;
                }
                func_001311BC((MagScene *)self->m_scene, 0x1E, 7, 0);
                self->m_unk04 = 1;
            }
            if (func_00131550((MagScene *)self->m_scene) >= 5) {
                self->setMode(8);
                func_00131184((MagScene *)self->m_scene, 0x1E, 7, 0);
            }
            break;
        case 8:
            break;
        }
    }
}

extern "C" void __19MagLifeMenuSpecial2(MagMenuSp2 *self)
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
    term__19MagLifeMenuSpecial2((MagMenuSp *)self);
    self->m_vtable = _vt$8MagLife0;
    if (arg1 & 1) {
        return __builtin_delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED148);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED158);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED170);
