#include "ror.h"
#include "mag/maglifehead.h"
#include "include_asm.h"
#include "bed/bedpad.h"
#include "dog/dogactor.h"
#include "mag/magscenewin.h"
#include "utl/utlgame.h"
#define MAGLIFE_EXTERNAL_RTTI
#include "mag/magscene.h"
#line 8
extern const char D_002ED0B0[];
extern const char D_002ED0C0[];
#ifdef TARGET_PC
extern int _vt$8MagLife0;
#endif
#line 11
struct Tbl4s_v09 {
    short m_a[4];
};
struct Tbl3s_v09 {
    short m_a[3];
};
extern const Tbl4s_v09 s_menuSpecialKindCharaIds;
extern const Tbl3s_v09 s_menuSpecialSubCharaIds;










struct Tbl5_v09 {
    int m_a[5];
};
extern const Tbl5_v09 s_menuSpecialCharaIds;
extern "C" int addCharaByID__8MagSceneP7I3dDrawiPCc(void *, void *, int, const char *);
extern "C" int utlRandRange(int, int);
extern "C" void sceneSaveCamera(MagScene *);   // mag/magscenecamera.h
struct MagMenuSp2 : public MagLifeHead {
    void *m_scene;                  // +0x30
    int m_menuKind;                    // +0x34
    int m_param;                    // +0x38
    int m_unk3C;                    // +0x3C
    int m_chara[4];                 // +0x40
    int m_cursor;                    // +0x50
    int m_curAngle[3];                 // +0x54
    int m_targetAngle[3];                 // +0x60
    int m_result;                    // +0x6C

    void setMode(int mode) { m_frame = -1; m_mode = mode; }
};
extern void *_vt$19MagLifeMenuSpecial2[];
struct MagMenuSp1 : public MagLifeHead {
    void *m_scene;                  // +0x30
    int m_unk34;                    // +0x34
    int m_param;                    // +0x38
    int m_unk3C;                    // +0x3C
    int m_chara[5];                 // +0x40
    int m_cursor;                    // +0x54
    int m_curAngle[3];                 // +0x58
    int m_targetAngle[3];                 // +0x64
    int m_result;                    // +0x70

    void setMode(int mode) { m_frame = -1; m_mode = mode; }
} ALIGNED(8);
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
extern "C" void sceneRemoveActor(MagScene *theScene, int theN);   // mag/magscene2.cpp
extern "C" void sceneRestoreCamera(MagScene *theScene);   // mag/magscenecamera.h

extern "C" void init__18MagLifeMenuSpecialP10DogTexInfo(MagMenuSp1 *self)
{
    int i;

#line 47
    ASSERT_S(self->m_scene, D_002ED088);
    Tbl5_v09 tbl = s_menuSpecialCharaIds;
    for (i = 0; i < 5; i++) {
        int id = addCharaByID__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, tbl.m_a[i], 0);
        self->m_chara[i] = id;
        ((MagScene *)self->m_scene)->m_actorFlags[id] |= 8;
    }
    sceneSaveCamera((MagScene *)self->m_scene);
    self->m_frame = -1;
    self->m_mode = 0;
}

extern "C" void term__18MagLifeMenuSpecial(MagMenuSp *self)
{
    if (self->m_chara[0] >= 0) {
#line 76
        ASSERT_S(self->m_scene, D_002ED088);
        int *charaPtr = self->m_chara;
        for (int i = 0; i < 5; i++) {
            sceneRemoveActor((MagScene *)self->m_scene, *charaPtr);
            *charaPtr = -1;
            charaPtr++;
        }
        sceneRestoreCamera((MagScene *)self->m_scene);
    }
}


extern "C" int isInit__18MagLifeMenuSpecial(MagMenuSp *self)
{
    return self->m_chara[4] >= 0;
}


extern "C" int processPad__18MagLifeMenuSpecialRC6BedPad(MagMenuSp1 *self, BedPad *pad)
{
    if (self->m_mode == 6) {
        return self->m_result;
    }
    if (self->m_mode == 2) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_result = 1;
            self->setMode(5);
        } else if ((repeat >> BEDPAD_BIT_CROSS) & 1) {
            if (self->m_curAngle[0] == -0x4000 && self->m_curAngle[1] == -0x4000 && self->m_curAngle[2] == -0x4000) {
                self->setMode(4);
            }
        }

        int dpad = pad->m_dpadRepeat;
        if (dpad & BEDPAD_LEFT) {
            self->m_cursor--;
            if (self->m_cursor < 0) {
                self->m_cursor = 2;
            }
        } else if (dpad & BEDPAD_RIGHT) {
            self->m_cursor++;
            if (self->m_cursor >= 3) {
                self->m_cursor = 0;
            }
        } else if (dpad & BEDPAD_UP) {
            self->m_targetAngle[self->m_cursor] += 0x1000;
            if (self->m_targetAngle[self->m_cursor] < -0x4000) {
                self->m_targetAngle[self->m_cursor] += 0x8000;
            }
            if (self->m_targetAngle[self->m_cursor] >= 0x4000) {
                self->m_targetAngle[self->m_cursor] -= 0x8000;
            }
            self->setMode(3);
        } else if (dpad & BEDPAD_DOWN) {
            self->m_targetAngle[self->m_cursor] -= 0x1000;
            if (self->m_targetAngle[self->m_cursor] < -0x4000) {
                self->m_targetAngle[self->m_cursor] += 0x8000;
            }
            if (self->m_targetAngle[self->m_cursor] >= 0x4000) {
                self->m_targetAngle[self->m_cursor] -= 0x8000;
            }
            self->setMode(3);
        }

        for (int i = 0; i < 3; i++) {
            DogActor *actor = ((MagScene *)self->m_scene)->getActor(self->m_chara[i + 1]);
#line 171
            ASSERT_S(actor, D_002ED0A8);
            if (i == self->m_cursor) {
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

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", s_menuSpecialCharaIds);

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
            actor[i] = ((MagScene *)self->m_scene)->getActor(self->m_chara[i]);
#line 202
            ASSERT_S(actor[i], D_002ED0C0);
        }

        switch (self->m_mode) {
        case 0: {
            float zero = 0.0f;
            DogEntityEx *cam = &((MagScene *)self->m_scene)->m_camera;
            cam->m_pos.m_y = -60.0f;
            cam->m_pos.m_z = 200.0f;
            cam->m_dirty = 1;
            cam->m_pos.m_x = zero;
            cam->setRot(-0.099999996f, DOG_PI, zero);
            for (i = 0; i < 5; i++) {
                float zeroVal = 0.0f;
                DogActor *curActor = actor[i];
                curActor->m_dirty = 1;
                curActor->m_pos.m_y = zeroVal;
                curActor->m_pos.m_z = zeroVal;
                curActor->m_pos.m_x = zeroVal;
                actor[i]->setRot(zeroVal, zeroVal, zeroVal);
                actor[i]->transform();
            }
            actor[0]->setHide(true);
            self->setMode(1);
            requestFadeIn((MagScene *)self->m_scene, 0x1E, 7, 0);
            break;
        }
        case 1:
            if (getFadeState((MagScene *)self->m_scene) >= 5) {
                self->setMode(2);
            }
            break;
        case 3: {
            int moved = 0;
            for (i = 0; i < 3; i++) {
                int diff = self->m_targetAngle[i] - self->m_curAngle[i];
                if (diff < -0x4000) {
                    diff += 0x8000;
                }
                if (diff >= 0x4000) {
                    diff -= 0x8000;
                }
                if (diff != 0) {
                    moved++;
                    if (diff > 0) {
                        self->m_curAngle[i] += 0x100;
                    }
                    if (diff < 0) {
                        self->m_curAngle[i] -= 0x100;
                    }
                } else {
                    if (self->m_curAngle[i] < -0x4000) {
                        self->m_curAngle[i] += 0x8000;
                    }
                    if (self->m_curAngle[i] >= 0x4000) {
                        self->m_curAngle[i] -= 0x8000;
                    }
                }
                actor[i + 1]->setRot((float)self->m_curAngle[i] * DOG_PI2 / 32768.0f, 0.0f, 0.0f);
            }
            if (moved == 0) {
                self->setMode(2);
            }
            break;
        }
        case 4:
            if (self->m_frame <= 0) {
                self->m_result = 2;
                for (i = 0; i < 4; i++) {
                    actor[i]->setHide(true);
                }
                ((MagScene *)self->m_scene)->m_actorFlags[self->m_chara[0]] = 8;
                actor[0]->setHide(false);
                actor[0]->playMotion(0, 0, 0.016666694f, -1, -1);
                self->m_frame = 1;
                return;
            }
            if (actor[0]->isMotionRunning() == 0) {
                self->setMode(6);
            }
            break;
        case 5:
            if (self->m_frame <= 0) {
                DogActor *curActor;
                int *charaPtr = &self->m_chara[4];
                int j;
                for (j = 0; j < 3; j++) {
                    curActor = ((MagScene *)self->m_scene)->getActor(charaPtr[j]);
#line 303
                    ASSERT_S(curActor, D_002ED0A8);
                    curActor->m_attention = -1;
                }
                requestFadeOut((MagScene *)self->m_scene, 0x1E, 7, 0);
                self->m_frame = 1;
            }
            if (getFadeState((MagScene *)self->m_scene) >= 5) {
                self->setMode(6);
                requestFadeIn((MagScene *)self->m_scene, 0x1E, 7, 0);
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
    self->m_mode = self->m_frame = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_mask = 1;
    self->m_frame = -1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene20 = 0;
    self->m_vtable = _vt$18MagLifeMenuSpecial;
    self->m_scene = 0;
    self->m_cursor = 0;
    self->m_result = 0;
    for (i = 0; i < 5; i++) {
        self->m_chara[i] = -1;
    }
    self->m_unk34 = -1;
    self->m_scene = 0;
    for (i = 0; i < 3; i++) {
        self->m_curAngle[i] = 0;
        self->m_targetAngle[i] = 0;
    }
    self->m_frame = -1;
    self->m_mode = 0;
}

extern "C" void dtor_18MagLifeMenuSpecial(MagMenuSp1 *self, int flags)
{
    self->m_vtable = _vt$18MagLifeMenuSpecial;
    term__18MagLifeMenuSpecial((MagMenuSp *)self);
    self->m_vtable = (void *)&_vt$8MagLife0;
    if (flags & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void init__19MagLifeMenuSpecial2P10DogTexInfo(MagMenuSp2 *self)
{
    int i;

#line 392
    ASSERT_S(self->m_scene, D_002ED088);
    Tbl4s_v09 tbl0 = s_menuSpecialKindCharaIds;
    Tbl3s_v09 tbl1 = s_menuSpecialSubCharaIds;
    {
        int id = addCharaByID__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, tbl0.m_a[self->m_menuKind], 0);
        self->m_chara[0] = id;
        ((MagScene *)self->m_scene)->m_actorFlags[id] |= 8;
    }
    short *subIdPtr = tbl1.m_a;
    int *charaPtr = &self->m_chara[1];
    for (i = 0; i < 3; i++) {
        int id = addCharaByID__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, *subIdPtr++, 0);
        *charaPtr++ = id;
        ((MagScene *)self->m_scene)->m_actorFlags[id] |= 8;
    }
    sceneSaveCamera((MagScene *)self->m_scene);
    self->m_frame = -1;
    self->m_mode = 0;
}

extern "C" void term__19MagLifeMenuSpecial2(MagMenuSp *self)
{
    if (self->m_chara[0] >= 0) {
#line 430
        ASSERT_S(self->m_scene, D_002ED088);
        int *charaPtr;
        int i;
        for (i = 3, charaPtr = &self->m_chara[3]; i >= 0; i--) {
            sceneRemoveActor((MagScene *)self->m_scene, *charaPtr);
            *charaPtr = -1;
            charaPtr--;
        }
        sceneRestoreCamera((MagScene *)self->m_scene);
    }
}


extern "C" int isInit__19MagLifeMenuSpecial2(MagMenuSp *self)
{
    return self->m_chara[3] >= 0;
}


extern "C" int processPad__19MagLifeMenuSpecial2RC6BedPad(MagMenuSp2 *self, BedPad *pad)
{
    if (self->m_mode == 8) {
        return self->m_result;
    }
    if (self->m_mode == 3) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_result = 1;
            self->setMode(7);
        } else if ((repeat >> BEDPAD_BIT_CROSS) & 1) {
            int code = self->m_param;
            int digit0 = -((code / 100) % 10);
            int digit1 = -((code / 10) % 10);
            int digit2 = -(code % 10);
            digit0 *= 0x1000;
            digit1 *= 0x1000;
            digit2 *= 0x1000;
            if (digit0 < -0x5000) {
                digit0 += 0xA000;
            }
            if (digit1 < -0x5000) {
                digit1 += 0xA000;
            }
            if (digit2 < -0x5000) {
                digit2 += 0xA000;
            }
            if (self->m_curAngle[0] == digit0 && self->m_curAngle[1] == digit1 && self->m_curAngle[2] == digit2) {
                self->m_result = 2;
                self->setMode(5);
            } else {
                self->setMode(5);
                self->m_result = 0;
            }
            utlPlaySound(0xC2, 0, 0);
        }

        int dpad = pad->m_dpadRepeat;
        int changed = 0;
        if (dpad & BEDPAD_LEFT) {
            self->m_cursor--;
            if (self->m_cursor < 0) {
                self->m_cursor = 2;
            }
        } else if (dpad & BEDPAD_RIGHT) {
            self->m_cursor++;
            if (self->m_cursor >= 3) {
                self->m_cursor = 0;
            }
        } else if (dpad & BEDPAD_UP) {
            self->m_targetAngle[self->m_cursor] += 0x1000;
            if (self->m_targetAngle[self->m_cursor] < -0x5000) {
                self->m_targetAngle[self->m_cursor] += 0xA000;
            }
            if (self->m_targetAngle[self->m_cursor] >= 0x5000) {
                self->m_targetAngle[self->m_cursor] -= 0xA000;
            }
            self->setMode(4);
            changed = 1;
        } else if (dpad & BEDPAD_DOWN) {
            self->m_targetAngle[self->m_cursor] -= 0x1000;
            if (self->m_targetAngle[self->m_cursor] < -0x5000) {
                self->m_targetAngle[self->m_cursor] += 0xA000;
            }
            if (self->m_targetAngle[self->m_cursor] >= 0x5000) {
                self->m_targetAngle[self->m_cursor] -= 0xA000;
            }
            self->setMode(4);
            changed = 1;
        }

        for (int i = 0; i < 3; i++) {
            DogActor *actor = ((MagScene *)self->m_scene)->getActor(self->m_chara[i + 1]);
#line 543
            ASSERT_S(actor, D_002ED0A8);
            if (i == self->m_cursor) {
                actor->m_attention = 1;
            } else {
                actor->m_attention = -1;
            }
        }
        if (changed) {
            utlPlaySound(0xC1, 0, 0);
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", s_menuSpecialKindCharaIds);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", s_menuSpecialSubCharaIds);

extern "C" void render__19MagLifeMenuSpecial2P20tag_I3dRenderStage_s(MagMenuSp2 *self, void *theRenderStage)
{
    DogActor *actor[4];
    int i;

#line 567
    ASSERT_S(theRenderStage, D_002ED0B0);
    if (self->m_scene != 0 && self->m_chara[3] >= 0) {
        for (i = 0; i < 4; i++) {
            actor[i] = ((MagScene *)self->m_scene)->getActor(self->m_chara[i]);
#line 580
            ASSERT_S(actor[i], D_002ED0C0);
        }

        switch (self->m_mode) {
        case 0: {
            float zero = 0.0f;
            DogEntityEx *cam = &((MagScene *)self->m_scene)->m_camera;
            cam->m_pos.m_y = -20.0f;
            cam->m_pos.m_z = 80.0f;
            cam->m_dirty = 1;
            cam->m_pos.m_x = zero;
            cam->setRot(-0.099999996f, DOG_PI, zero);
            for (i = 0; i < 4; i++) {
                float zeroVal = 0.0f;
                DogActor *curActor = actor[i];
                curActor->m_dirty = 1;
                curActor->m_pos.m_y = zeroVal;
                curActor->m_pos.m_z = zeroVal;
                curActor->m_pos.m_x = zeroVal;
                actor[i]->setRot(zeroVal, zeroVal, zeroVal);
                actor[i]->transform();
            }
            self->setMode(1);
            requestFadeIn((MagScene *)self->m_scene, 0x1E, 7, 0);
            break;
        }
        case 1:
            if (getFadeState((MagScene *)self->m_scene) >= 5) {
                self->setMode(2);
            }
            break;
        case 2: {
            float center[4];
            float radius;
            i3rRootGetClipSphere(((MagScene *)self->m_scene)->getActor(self->m_chara[0])->m_i3r_root, center, &radius);
            int frame = self->m_frame;
            if (frame < 0) {
                frame = 0;
            }
            float frameF = frame;
            DogEntityEx *cam = &((MagScene *)self->m_scene)->m_camera;
            float offsetX = 0.0f;
            float offsetY = frameF * (60.0f - radius) * 0.25f / 30.0f + -20.0f;
            float zeroVal = 80.0f - frameF * (70.0f - radius) / 30.0f;
            cam->m_dirty = 1;
            cam->m_pos.m_x = offsetX;
            cam->m_pos.m_y = offsetY;
            cam->m_pos.m_z = zeroVal;
            cam->setRot(-0.099999996f - frameF * (60.0f - radius) / 300.0f / 30.0f, DOG_PI, offsetX);
            if (frame >= 0x1F) {
                self->setMode(3);
            }
            break;
        }
        case 4: {
            int moved = 0;
            for (i = 0; i < 3; i++) {
                int diff = self->m_targetAngle[i] - self->m_curAngle[i];
                if (diff < -0x5000) {
                    diff += 0xA000;
                }
                if (diff >= 0x5000) {
                    diff -= 0xA000;
                }
                if (diff != 0) {
                    moved++;
                    if (diff > 0) {
                        self->m_curAngle[i] += 0x100;
                    }
                    if (diff < 0) {
                        self->m_curAngle[i] -= 0x100;
                    }
                } else {
                    if (self->m_curAngle[i] < -0x5000) {
                        self->m_curAngle[i] += 0xA000;
                    }
                    if (self->m_curAngle[i] >= 0x5000) {
                        self->m_curAngle[i] -= 0xA000;
                    }
                }
                actor[i + 1]->setRot((float)self->m_curAngle[i] * DOG_PI2 / 40960.0f, 0.0f, 0.0f);
            }
            if (moved == 0) {
                self->setMode(3);
            }
            break;
        }
        case 5:
            if (self->m_frame < 0x14) {
                float offsetX = (float)(utlRandRange(0, 10) - 5) * 0.08f;
                float offsetY = (float)(utlRandRange(0, 10) - 5) * 0.08f;
                for (int j = 0; j < 4; j++) {
                    DogActor *curActor = ((MagScene *)self->m_scene)->getActor(self->m_chara[j]);
                    curActor->m_pos.m_x = offsetX;
                    curActor->m_pos.m_y = offsetY;
                    curActor->m_pos.m_z = 0.0f;
                    curActor->m_dirty = 1;
                }
            } else if (self->m_frame < 0x28) {
                for (int j = 0; j < 4; j++) {
                    DogActor *curActor = ((MagScene *)self->m_scene)->getActor(self->m_chara[j]);
                    float zeroVal = 0.0f;
                    curActor->m_pos.m_x = zeroVal;
                    curActor->m_pos.m_y = zeroVal;
                    curActor->m_pos.m_z = zeroVal;
                    curActor->m_dirty = 1;
                }
            } else if (self->m_result != 0) {
                utlPlaySound(0xC3, 0, 0);
                self->setMode(6);
            } else {
                utlPlaySound(0xC4, 0, 0);
                self->setMode(3);
            }
            break;
        case 6:
            if (self->m_frame <= 0) {
                self->m_result = 2;
                actor[0]->setInterpolation(0);
                actor[0]->playMotion(1, 0, 0.016666694f, -1, -1);
                self->m_frame = 1;
            } else if (actor[0]->isMotionRunning() == 0) {
                self->setMode(8);
            }
            break;
        case 7:
            if (self->m_frame <= 0) {
                DogActor *curActor;
                int *charaPtr = &self->m_chara[1];
                int j;
                for (j = 0; j < 3; j++) {
                    curActor = ((MagScene *)self->m_scene)->getActor(charaPtr[j]);
#line 737
                    ASSERT_S(curActor, D_002ED0A8);
                    curActor->m_attention = -1;
                }
                requestFadeOut((MagScene *)self->m_scene, 0x1E, 7, 0);
                self->m_frame = 1;
            }
            if (getFadeState((MagScene *)self->m_scene) >= 5) {
                self->setMode(8);
                requestFadeIn((MagScene *)self->m_scene, 0x1E, 7, 0);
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
    self->m_mode = self->m_frame = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_mask = 1;
    self->m_frame = -1;
    self->m_mode = 0;
    self->m_hide = 0;
    self->m_scene20 = 0;
    self->m_vtable = _vt$19MagLifeMenuSpecial2;
    self->m_scene = 0;
    self->m_cursor = 0;
    self->m_result = 0;
    for (i = 0; i < 4; i++) {
        self->m_chara[i] = -1;
    }
    self->m_menuKind = -1;
    self->m_scene = 0;
    for (i = 0; i < 3; i++) {
        self->m_curAngle[i] = 0;
        self->m_targetAngle[i] = 0;
    }
    self->m_frame = -1;
    self->m_mode = 0;
}

extern "C" void dtor_19MagLifeMenuSpecial2(MagMenuSp2 *self, int flags)
{
    self->m_vtable = _vt$19MagLifeMenuSpecial2;
    term__19MagLifeMenuSpecial2((MagMenuSp *)self);
    self->m_vtable = (void *)&_vt$8MagLife0;
    if (flags & 1) {
        return __builtin_delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED148);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED158);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenusp", D_002ED170);
