#include "ror.h"
#include "include_asm.h"
#include "bed/bedpad.h"
#include "unk/MnuDiary.h"
#include "unk/mnuBase.h"
#include "unk/001A6830.h"
#include "mnu/mnudlg.h"
#include "mnu/mnuSelectLanguage.h"
#define MAGLIFE_EXTERNAL_RTTI
#include "mag/magscene.h"
#ifdef TARGET_PS2
inline void *operator new(unsigned int, void *p) { return p; }
#else
#include <new>
#endif
struct MagPBookMenu {
    int m_unk00;
    int m_unk04;
    void *m_scene;
    unsigned char m_pad0C[0x100];
    virtual void vfunc01();
    virtual void vfunc02(int);
    virtual void vfunc03();
    virtual void vfunc04();
    virtual int vfunc05();
    virtual int vfunc06();
};
struct MagLifeMenuPBook {
    int m_mode;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    int m_unk10;                        // +0x10
    void *m_vtable;                     // +0x14
    int m_unk18;                        // +0x18
    int m_unk1C;                        // +0x1C
    void *m_scene20;                    // +0x20
    int m_hide;                         // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    void *m_unk30;                      // +0x30
    int m_type;                         // +0x34 (an assert names it)
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    MagPBookMenu *m_unk40;              // +0x40
    unsigned char m_unk44[0xC];         // +0x44..+0x4F
    unsigned char m_pbook[0x8C0];       // +0x50..+0x90F
    unsigned char m_diary[0x8BC];       // +0x910..+0x11CB
};
extern "C" int func_00196E54(MnuPBook *, int);
extern "C" int func_00198B04(MnuDiary *, int);
struct MagLifeMenuBoard3D;
// The model id for the menu type m_type (D_00298318, ended by type -1):
// the pbook / diary page test and MagScene::func_00138ED0 take it.
extern "C" int func_0012CF3C(MagLifeMenuBoard3D *) ASM_NOTHROW;
extern "C" int func_00138ED0__8MagSceneP7I3dDrawiPCc(void *, void *, int, const char *);
extern "C" void func_0013C930(MagScene *);
struct MagLifeMenuBoard3D {
    int m_mode;                         // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
    int m_unk10;                        // +0x10
    void *m_vtable;                     // +0x14
    int m_unk18;                        // +0x18
    int m_unk1C;                        // +0x1C
    void *m_scene20;                    // +0x20
    int m_hide;                         // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    void *m_unk30;                      // +0x30
    int m_type;                         // +0x34 (an assert names it)
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
};
extern "C" void term__18MagLifeMenuBoard3D(MagLifeMenuBoard3D *);
extern void *_vt$18MagLifeMenuBoard3D[];
#ifndef TARGET_PS2
extern void *_vt$8MagLife0[];
#endif
extern "C" void func_00139010(MagScene *theScene, int theN);
extern "C" void func_0013CA10(MagScene *theScene);
extern const char D_002ECE90[];
extern const char D_002ECEB8[];
extern "C" void init__6MnuMapi(MnuMap *, int);
extern "C" int exec__6MnuMapP6BedPad(MnuMap *, BedPad *);
extern "C" void MnuMap__vfunc_06(MnuMap *theMenu);
extern "C" void func_0019A650(MnuStock *, int);
extern "C" int func_0019A740(MnuStock *, BedPad *);
extern "C" void func_0019A754(MnuStock *, int);
extern "C" void func_001A134C(MnuMcd *);
extern "C" void func_001A1428(MnuMcd *);
extern "C" void func_001A5AF4(MnuSvld *, int);
extern "C" int func_001A5CC4(MnuSvld *, const BedPad *);
extern "C" void func_001A5CD8(MnuSvld *, int);
extern "C" void func_001A91F4(MnuTitle *, int);
extern "C" int func_001A92A0(MnuTitle *, const BedPad *);
extern "C" void func_001A972C(MnuTitle *, int);
extern "C" void func_001AB598(MnuOpt *, int);
extern "C" int func_001AB66C(MnuOpt *, const BedPad *);
extern "C" void func_001AB680(MnuOpt *, int);
extern "C" void func_001ADFB0(MnuMovie *);
extern "C" int func_001AE02C(MnuMovie *, const BedPad *);
extern "C" void func_001AE040(MnuMovie *, int);
extern "C" void func_001AE520(MnuNow *, int);
extern "C" int func_001AE600(MnuNow *, int);
extern "C" void func_001AE614(MnuNow *, int);
extern "C" void func_001AEACC(MnuItem *, int);
extern "C" void func_001AED08(MnuItem *, int);
extern "C" int func_001B099C(MnuItem *, BedPad *);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECE90);

// NON_MATCHING: 29/42 differ, 2 relocs differ (size 0xA8, game 0xA4), 22 edits
#ifdef NON_MATCHING
struct MagMenuNameEntry {
    int m_type;
    int m_id;
};
extern MagMenuNameEntry D_00298318[];
extern "C" int func_0012CF3C(MagLifeMenuBoard3D *self) ASM_NOTHROW
{
    int i;
    for (i = 0; D_00298318[i].m_type != -1; i++) {
        if (self->m_type == D_00298318[i].m_type) {
            return D_00298318[i].m_id;
        }
    }
    if (self->m_type == 0) {
        ror_assert(D_002ECE90, 0x149, "m_type");
    }
    return D_00298318[i].m_id;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifemenu", func_0012CF3C);
#endif

extern "C" void init__18MagLifeMenuSelLangP10DogTexInfo(MagLifeMenuSelLang *self, DogTexInfo *theTexInfo)
{
    MnuSelectLanguage *menu = self->getMenu();
    menu->m_scene = self->m_menuScene;
    func_001BDC00(menu, theTexInfo);
}


extern "C" int processPad__18MagLifeMenuSelLangRC6BedPad(MagLifeMenuSelLang *self, BedPad *pad)
{
    return func_001BDE58(self->getMenu(), pad);
}


extern "C" void render__18MagLifeMenuSelLangP20tag_I3dRenderStage_s(MagLifeMenuSelLang *self, I3dRenderStage *theRenderCtx)
{
    func_001BDFE0(self->getMenu(), theRenderCtx);
}


extern "C" void init__15MagLifeMenuItemP10DogTexInfo(MagLifeMenuItem *self, int arg1)
{
    MnuItem *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001AEACC(menu, arg1);
}


extern "C" int processPad__15MagLifeMenuItemRC6BedPad(MagLifeMenuItem *self, BedPad *pad)
{
    return func_001B099C(self->getMenu(), pad);
}


extern "C" void render__15MagLifeMenuItemP20tag_I3dRenderStage_s(MagLifeMenuItem *self, int arg1)
{
    func_001AED08(self->getMenu(), arg1);
}


extern "C" void init__14MagLifeMenuMapP10DogTexInfo(MagLifeMenuMap *self, int arg1)
{
    MnuMap *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    init__6MnuMapi(menu, arg1);
}


extern "C" int processPad__14MagLifeMenuMapRC6BedPad(MagLifeMenuMap *self, BedPad *pad)
{
    return exec__6MnuMapP6BedPad(self->getMenu(), pad);
}


extern "C" void render__14MagLifeMenuMapP20tag_I3dRenderStage_s(MagLifeMenuMap *self)
{
    MnuMap__vfunc_06(self->getMenu());
}


extern "C" void init__16MagLifeMenuStockP10DogTexInfo(MagLifeMenuStock *self, int arg1)
{
    MnuStock *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_0019A650(menu, arg1);
}


extern "C" int processPad__16MagLifeMenuStockRC6BedPad(MagLifeMenuStock *self, BedPad *pad)
{
    return func_0019A740(self->getMenu(), pad);
}


extern "C" void render__16MagLifeMenuStockP20tag_I3dRenderStage_s(MagLifeMenuStock *self, int arg1)
{
    func_0019A754(self->getMenu(), arg1);
}


extern "C" void init__15MagLifeMenuSaveP10DogTexInfo(MagLifeMenuSave *self, int arg1)
{
    MnuSvld *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001A5AF4(menu, arg1);
}


extern "C" void processPad__15MagLifeMenuSaveRC6BedPad(MagLifeMenuSave *self, BedPad *pad)
{
    func_001A5CC4(self->getMenu(), pad);
}


extern "C" void render__15MagLifeMenuSaveP20tag_I3dRenderStage_s(MagLifeMenuSave *self, int arg1)
{
    func_001A5CD8(self->getMenu(), arg1);
}


extern "C" void init__15MagLifeMenuLoadP10DogTexInfo(MagLifeMenuLoad *self, int arg1)
{
    MnuSvld *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001A5AF4(menu, arg1);
}


extern "C" void processPad__15MagLifeMenuLoadRC6BedPad(MagLifeMenuLoad *self, BedPad *pad)
{
    func_001A5CC4(self->getMenu(), pad);
}


extern "C" void render__15MagLifeMenuLoadP20tag_I3dRenderStage_s(MagLifeMenuLoad *self, int arg1)
{
    func_001A5CD8(self->getMenu(), arg1);
}


extern "C" void init__14MagLifeMenuOptP10DogTexInfo(MagLifeMenuOpt *self, int arg1)
{
    MnuOpt *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001AB598(menu, arg1);
}


extern "C" int processPad__14MagLifeMenuOptRC6BedPad(MagLifeMenuOpt *self, BedPad *pad)
{
    return func_001AB66C(self->getMenu(), pad);
}


extern "C" void render__14MagLifeMenuOptP20tag_I3dRenderStage_s(MagLifeMenuOpt *self, int arg1)
{
    func_001AB680(self->getMenu(), arg1);
}


extern "C" void init__16MagLifeMenuMovieP10DogTexInfo(MagLifeMenuMovie *self)
{
    MnuMovie *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001ADFB0(menu);
}


extern "C" int processPad__16MagLifeMenuMovieRC6BedPad(MagLifeMenuMovie *self, BedPad *pad)
{
    return func_001AE02C(self->getMenu(), pad);
}


extern "C" void render__16MagLifeMenuMovieP20tag_I3dRenderStage_s(MagLifeMenuMovie *self, int arg1)
{
    func_001AE040(self->getMenu(), arg1);
}


extern "C" void init__16MagLifeMenuTitleP10DogTexInfo(MagLifeMenuTitle *self, int arg1)
{
    MnuTitle *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001A91F4(menu, arg1);
}


extern "C" int processPad__16MagLifeMenuTitleRC6BedPad(MagLifeMenuTitle *self, BedPad *pad)
{
    return func_001A92A0(self->getMenu(), pad);
}


extern "C" void render__16MagLifeMenuTitleP20tag_I3dRenderStage_s(MagLifeMenuTitle *self, int arg1)
{
    func_001A972C(self->getMenu(), arg1);
}


extern "C" void init__14MagLifeMenuMcdP10DogTexInfo(MagLifeMenuMcd *self)
{
    func_001A134C(self->getMenu());
}


extern "C" int processPad__14MagLifeMenuMcdRC6BedPad(MagLifeMenuMcd *self, BedPad *pad)
{
    return func_001A1414(self->getMenu(), pad);
}


extern "C" void render__14MagLifeMenuMcdP20tag_I3dRenderStage_s(MagLifeMenuMcd *self)
{
    func_001A1428(self->getMenu());
}


extern void *_vt$16MagLifeMenuPBook[];
extern "C" void __16MagLifeMenuPBook(MagLifeMenuPBook *self)
{
    self->m_vtable = _vt$16MagLifeMenuPBook;
    self->m_hide = 0;
    self->m_unk10 = 1;
#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_unk04 = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_unk04 = -1;
    self->m_mode = 0;
    self->m_scene20 = 0;
    self->m_unk30 = 0;
    new (self->m_pbook) MnuPBook;
    new (self->m_diary) MnuDiary;
    self->m_unk40 = 0;
}

extern "C" void init__16MagLifeMenuPBookP10DogTexInfo(MagLifeMenuPBook *self, int arg1)
{
    MagPBookMenu *pbook = (MagPBookMenu *)self->m_pbook;
    MagPBookMenu *diary = (MagPBookMenu *)self->m_diary;
    int type = func_0012CF3C((MagLifeMenuBoard3D *)self);
    if (func_00196E54((MnuPBook *)pbook, type) != 0) {
        self->m_unk40 = pbook;
    } else if (func_00198B04((MnuDiary *)diary, type) != 0) {
        self->m_unk40 = diary;
    } else {
        ror_assert(D_002ECE90, 0x298, "0");
    }
    self->m_unk40->m_scene = self->m_unk30;
    self->m_unk40->vfunc02(arg1);
}

extern "C" void processPad__16MagLifeMenuPBookRC6BedPad(MagLifeMenuPBook *self)
{
    self->m_unk40->vfunc05();
}

extern "C" void render__16MagLifeMenuPBookP20tag_I3dRenderStage_s(MagLifeMenuPBook *self)
{
    self->m_unk40->vfunc06();
}

extern "C" void init__14MagLifeMenuNowP10DogTexInfo(MagLifeMenuNow *self, int arg1)
{
    MnuNow *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    func_001AE520(menu, arg1);
}


extern "C" int processPad__14MagLifeMenuNowRC6BedPad(MagLifeMenuNow *self, BedPad *pad)
{
    return func_001AE600(self->getMenu(), (int)pad);
}


extern "C" void render__14MagLifeMenuNowP20tag_I3dRenderStage_s(MagLifeMenuNow *self, int arg1)
{
    func_001AE614(self->getMenu(), arg1);
}


extern "C" void __18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self)
{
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
    self->m_vtable = _vt$18MagLifeMenuBoard3D;
    self->m_unk30 = 0;
    int *p = &self->m_unk40;
#ifdef TARGET_PS2
    *(u_long128 *)p = 0;
#else
    p[0] = p[1] = p[2] = p[3] = 0;
#endif
    self->m_unk50 = -1;
    self->m_unk30 = 0;
    self->m_type = -1;
    p[1] = -1;
    p[0] = 0;
}

extern "C" void MagLifeMenuBoard3D__vfunc_01(MagLifeMenuBoard3D *self, int arg1)
{
    self->m_vtable = _vt$18MagLifeMenuBoard3D;
    term__18MagLifeMenuBoard3D(self);
    self->m_vtable = (void *)_vt$8MagLife0;
    if (arg1 & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void init__18MagLifeMenuBoard3DP10DogTexInfo(MagLifeMenuBoard3D *self)
{
    if (self->m_unk30 == 0) {
        ror_assert(D_002ECE90, 0x2E4, D_002ECEB8);
    }
    self->m_unk50 = func_00138ED0__8MagSceneP7I3dDrawiPCc(self->m_unk30, 0, func_0012CF3C(self), 0);
    func_0013C930((MagScene *)self->m_unk30);
    int *p = &self->m_unk40;
    p[0] = 0;
    p[1] = -1;
}

extern "C" void term__18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self)
{
    if (self->m_unk50 >= 0) {
        if (self->m_unk30 == 0) {
            ror_assert(D_002ECE90, 0x300, D_002ECEB8);
        }
        func_00139010((MagScene *)self->m_unk30, self->m_unk50);
        func_0013CA10((MagScene *)self->m_unk30);
        self->m_unk50 = -1;
    }
}


extern "C" int isInit__18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self)
{
    return (unsigned int) ~self->m_unk50 >> 0x1F;
}


extern "C" int processPad__18MagLifeMenuBoard3DRC6BedPad(MagLifeMenuBoard3D *self, BedPad *pad)
{
    int *p = &self->m_unk40;
    if (p[0] == 4) {
        return 1;
    }
    if (p[0] == 2) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            p[1] = -1;
            p[0] = 3;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECEB8);

extern "C" void render__18MagLifeMenuBoard3DP20tag_I3dRenderStage_s(MagLifeMenuBoard3D *self, void *theRenderStage)
{
    if (theRenderStage == 0) {
        ror_assert(D_002ECE90, 0x32A, "theRenderStage");
    }
    if (self->m_unk30 != 0 && self->m_unk50 >= 0) {
        DogActor *actor = ((MagScene *)self->m_unk30)->getActor(self->m_unk50);
        if (actor == 0) {
            ror_assert(D_002ECE90, 0x334, "actor");
        }
        int *p = &self->m_unk40;
        switch (p[0]) {
        case 2:
        case 4:
            break;
        case 0: {
            float zero = 0.0f;
            DogEntityEx *cam = &((MagScene *)self->m_unk30)->m_soundTransform;
            cam->m_pos.m_y = -200.0f;
            cam->m_pos.m_z = 500.0f;
            cam->m_pos.m_x = zero;
            cam->m_dirty = 1;
            cam->setRot(-0.099999996f, DOG_PI, zero);
            actor->m_pos.m_x = zero;
            actor->m_pos.m_y = zero;
            actor->m_pos.m_z = zero;
            actor->m_dirty = 1;
            actor->setRot(zero, zero, zero);
            actor->transform();
            p[1] = -1;
            p[0] = 1;
            func_00131184((MagScene *)self->m_unk30, 0x1E, 7, 0);
            break;
        }
        case 1:
            if (func_00131550((MagScene *)self->m_unk30) >= 5) {
                register int mode PS2_REG("$2") = 2;
                register int step PS2_REG("$3") = -1;
                p[1] = step;
                p[0] = mode;
            }
            break;
        case 3:
            if (self->m_unk44 <= 0) {
                func_001311BC((MagScene *)self->m_unk30, 0x1E, 7, 0);
                self->m_unk44 = 1;
            }
            if (func_00131550((MagScene *)self->m_unk30) >= 5) {
                register int mode PS2_REG("$2") = 4;
                register int step PS2_REG("$3") = -1;
                p[1] = step;
                p[0] = mode;
                func_00131184((MagScene *)self->m_unk30, 0x1E, 7, 0);
            }
            break;
        }
        actor->vfunc19(theRenderStage, 0, 0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECEF8);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF08);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF20);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF38);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF50);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF68);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF80);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECF98);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFB0);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFC8);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFE0);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECFF8);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ED010);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ED028);
INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ED040);
