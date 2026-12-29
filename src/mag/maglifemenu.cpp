#include "ror.h"
#include "mag/maglifehead.h"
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
inline void *operator new(unsigned int, void *place) { return place; }
#else
#include <new>
#endif
#include "mag/maglifemenupbook.h"
extern "C" int pbookFind(MnuPBook *, int);
extern "C" int diaryFind(MnuDiary *, int);
struct MagLifeMenuBoard3D;
// The model id for the menu type m_type (s_menuBoardMotions, ended by type -1):
// the pbook / diary page test and MagScene::addCharaByID take it.
extern "C" int menuBoardGetMotionId(MagLifeMenuBoard3D *) ASM_NOTHROW;
extern "C" int addCharaByID__8MagSceneP7I3dDrawiPCc(void *, void *, int, const char *);
extern "C" void sceneSaveCamera(MagScene *);
struct MagLifeMenuBoard3D : public MagLifeHead {
    void *m_scene;                      // +0x30
    int m_type;                         // +0x34 (an assert names it)
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_boardStep;                        // +0x40
    int m_fadeSent;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_actorId;                        // +0x50
};
extern "C" void term__18MagLifeMenuBoard3D(MagLifeMenuBoard3D *);
extern void *_vt$18MagLifeMenuBoard3D[];
#ifndef TARGET_PS2
extern void *_vt$8MagLife0[];
#endif
extern "C" void sceneRemoveActor(MagScene *theScene, int theN);
extern "C" void sceneRestoreCamera(MagScene *theScene);
extern const char D_002ECE90[];
extern const char D_002ECEB8[];
extern "C" void init__6MnuMapi(MnuMap *, int);
extern "C" int exec__6MnuMapP6BedPad(MnuMap *, BedPad *);
extern "C" void MnuMap__vfunc_06(MnuMap *theMenu, I3dRenderStage *theStage);
extern "C" void mnuStockInit(MnuStock *, int);
extern "C" int mnuStockStep(MnuStock *, BedPad *);
extern "C" void mnuStockDraw(MnuStock *, int);
extern "C" void mnuMcdInit(MnuMcd *, int);
extern "C" void func_001A1428(MnuMcd *);
extern "C" void mnuSvldInit(MnuSvld *, int);
extern "C" int mnuSvldStep(MnuSvld *, const BedPad *);
extern "C" void mnuSvldDraw(MnuSvld *, int);
extern "C" void mnuTitleInit(MnuTitle *, int);
extern "C" int mnuTitleStep(MnuTitle *, const BedPad *);
extern "C" void mnuTitleDraw(MnuTitle *, int);
extern "C" void mnuOptInit(MnuOpt *, int);
extern "C" int mnuOptStep(MnuOpt *, const BedPad *);
extern "C" void mnuOptDraw(MnuOpt *, int);
extern "C" void mnuMovieInit(MnuMovie *);
extern "C" int mnuMovieStep(MnuMovie *, const BedPad *);
extern "C" void mnuMovieDraw(MnuMovie *, int);
extern "C" void mnuNowInit(MnuNow *, int);
extern "C" int mnuNowStep(MnuNow *, int);
extern "C" void mnuNowDraw(MnuNow *, int);
extern "C" void mnuItemInit(MnuItem *, int);
extern "C" void mnuItemDraw(MnuItem *, int);
extern "C" int mnuItemRun(MnuItem *, BedPad *);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifemenu", D_002ECE90);

struct MagMenuNameEntry {
    int m_type;
    int m_id;
};
extern MagMenuNameEntry s_menuBoardMotions[];
extern "C" int menuBoardGetMotionId(MagLifeMenuBoard3D *self) ASM_NOTHROW
{
    int i;
    for (i = 0; s_menuBoardMotions[i].m_type != -1; i++) {
        if (self->m_type == s_menuBoardMotions[i].m_type) {
            return s_menuBoardMotions[i].m_id;
        }
        do {
        } while (0);
    }
    if (self->m_type == 0) {
        ror_assert(D_002ECE90, 0x149, "m_type");
    }
    return *(&s_menuBoardMotions[0].m_id + i * 2);
}

extern "C" void init__18MagLifeMenuSelLangP10DogTexInfo(MagLifeMenuSelLang *self, DogTexInfo *theTexInfo)
{
    MnuSelectLanguage *menu = self->getMenu();
    menu->m_scene = self->m_menuScene;
    selectLanguageInit(menu, theTexInfo);
}


extern "C" int processPad__18MagLifeMenuSelLangRC6BedPad(MagLifeMenuSelLang *self, BedPad *pad)
{
    return selectLanguageStep(self->getMenu(), pad);
}


extern "C" void render__18MagLifeMenuSelLangP20tag_I3dRenderStage_s(MagLifeMenuSelLang *self, I3dRenderStage *theRenderCtx)
{
    selectLanguageDraw(self->getMenu(), theRenderCtx);
}


extern "C" void init__15MagLifeMenuItemP10DogTexInfo(MagLifeMenuItem *self, int texInfo)
{
    MnuItem *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuItemInit(menu, texInfo);
}


extern "C" int processPad__15MagLifeMenuItemRC6BedPad(MagLifeMenuItem *self, BedPad *pad)
{
    return mnuItemRun(self->getMenu(), pad);
}


extern "C" void render__15MagLifeMenuItemP20tag_I3dRenderStage_s(MagLifeMenuItem *self, int stage)
{
    mnuItemDraw(self->getMenu(), stage);
}


extern "C" void init__14MagLifeMenuMapP10DogTexInfo(MagLifeMenuMap *self, int texInfo)
{
    MnuMap *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    init__6MnuMapi(menu, texInfo);
}


extern "C" int processPad__14MagLifeMenuMapRC6BedPad(MagLifeMenuMap *self, BedPad *pad)
{
    return exec__6MnuMapP6BedPad(self->getMenu(), pad);
}


extern "C" void render__14MagLifeMenuMapP20tag_I3dRenderStage_s(MagLifeMenuMap *self, I3dRenderStage *theStage)
{
    MnuMap__vfunc_06(self->getMenu(), theStage);
}


extern "C" void init__16MagLifeMenuStockP10DogTexInfo(MagLifeMenuStock *self, int texInfo)
{
    MnuStock *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuStockInit(menu, texInfo);
}


extern "C" int processPad__16MagLifeMenuStockRC6BedPad(MagLifeMenuStock *self, BedPad *pad)
{
    return mnuStockStep(self->getMenu(), pad);
}


extern "C" void render__16MagLifeMenuStockP20tag_I3dRenderStage_s(MagLifeMenuStock *self, int stage)
{
    mnuStockDraw(self->getMenu(), stage);
}


extern "C" void init__15MagLifeMenuSaveP10DogTexInfo(MagLifeMenuSave *self, int texInfo)
{
    MnuSvld *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuSvldInit(menu, texInfo);
}


extern "C" void processPad__15MagLifeMenuSaveRC6BedPad(MagLifeMenuSave *self, BedPad *pad)
{
    mnuSvldStep(self->getMenu(), pad);
}


extern "C" void render__15MagLifeMenuSaveP20tag_I3dRenderStage_s(MagLifeMenuSave *self, int stage)
{
    mnuSvldDraw(self->getMenu(), stage);
}


extern "C" void init__15MagLifeMenuLoadP10DogTexInfo(MagLifeMenuLoad *self, int texInfo)
{
    MnuSvld *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuSvldInit(menu, texInfo);
}


extern "C" void processPad__15MagLifeMenuLoadRC6BedPad(MagLifeMenuLoad *self, BedPad *pad)
{
    mnuSvldStep(self->getMenu(), pad);
}


extern "C" void render__15MagLifeMenuLoadP20tag_I3dRenderStage_s(MagLifeMenuLoad *self, int stage)
{
    mnuSvldDraw(self->getMenu(), stage);
}


extern "C" void init__14MagLifeMenuOptP10DogTexInfo(MagLifeMenuOpt *self, int texInfo)
{
    MnuOpt *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuOptInit(menu, texInfo);
}


extern "C" int processPad__14MagLifeMenuOptRC6BedPad(MagLifeMenuOpt *self, BedPad *pad)
{
    return mnuOptStep(self->getMenu(), pad);
}


extern "C" void render__14MagLifeMenuOptP20tag_I3dRenderStage_s(MagLifeMenuOpt *self, int stage)
{
    mnuOptDraw(self->getMenu(), stage);
}


extern "C" void init__16MagLifeMenuMovieP10DogTexInfo(MagLifeMenuMovie *self)
{
    MnuMovie *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuMovieInit(menu);
}


extern "C" int processPad__16MagLifeMenuMovieRC6BedPad(MagLifeMenuMovie *self, BedPad *pad)
{
    return mnuMovieStep(self->getMenu(), pad);
}


extern "C" void render__16MagLifeMenuMovieP20tag_I3dRenderStage_s(MagLifeMenuMovie *self, int stage)
{
    mnuMovieDraw(self->getMenu(), stage);
}


extern "C" void init__16MagLifeMenuTitleP10DogTexInfo(MagLifeMenuTitle *self, int texInfo)
{
    MnuTitle *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuTitleInit(menu, texInfo);
}


#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" int processPad__16MagLifeMenuTitleRC6BedPad(MagLifeMenuTitle *self, BedPad *pad)
{
#ifdef ROR_ENHANCE
    if (ror_enhance_title()) return 0;
#endif
    return mnuTitleStep(self->getMenu(), pad);
}


extern "C" void render__16MagLifeMenuTitleP20tag_I3dRenderStage_s(MagLifeMenuTitle *self, int stage)
{
    mnuTitleDraw(self->getMenu(), stage);
}


extern "C" void init__14MagLifeMenuMcdP10DogTexInfo(MagLifeMenuMcd *self, int theTex)
{
    mnuMcdInit(self->getMenu(), theTex);
}


extern "C" int processPad__14MagLifeMenuMcdRC6BedPad(MagLifeMenuMcd *self, BedPad *pad)
{
    return mnuMcdStep(self->getMenu(), pad);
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
    self->m_mask = 1;
#ifdef TARGET_PS2
    *(u_long128 *)&self->m_mode = 0;
#else
    self->m_mode = self->m_frame = self->m_unk08 = self->m_unk0C = 0;
#endif
    self->m_frame = -1;
    self->m_mode = 0;
    self->m_scene20 = 0;
    self->m_scene = 0;
    new (self->m_pbook) MnuPBook;
    new (self->m_diary) MnuDiary;
    self->m_menu = 0;
}

extern "C" void init__16MagLifeMenuPBookP10DogTexInfo(MagLifeMenuPBook *self, int texInfo)
{
    MnuBase *pbook = (MnuBase *)self->m_pbook;
    MnuBase *diary = (MnuBase *)self->m_diary;
    int type = menuBoardGetMotionId((MagLifeMenuBoard3D *)self);
    if (pbookFind((MnuPBook *)pbook, type) != 0) {
        self->m_menu = pbook;
    } else if (diaryFind((MnuDiary *)diary, type) != 0) {
        self->m_menu = diary;
    } else {
        ror_assert(D_002ECE90, 0x298, "0");
    }
    self->m_menu->m_scene = (int)self->m_scene;
    self->m_menu->init((DogTexInfo *)texInfo);
}

extern "C" void processPad__16MagLifeMenuPBookRC6BedPad(MagLifeMenuPBook *self, const BedPad &thePad)
{
    self->m_menu->exec(thePad);
}

extern "C" void render__16MagLifeMenuPBookP20tag_I3dRenderStage_s(MagLifeMenuPBook *self, I3dRenderStage *theStage)
{
    self->m_menu->draw(theStage);
}

extern "C" void init__14MagLifeMenuNowP10DogTexInfo(MagLifeMenuNow *self, int texInfo)
{
    MnuNow *menu = self->getMenu();
    menu->m_scene = (int)self->m_menuScene;
    mnuNowInit(menu, texInfo);
}


extern "C" int processPad__14MagLifeMenuNowRC6BedPad(MagLifeMenuNow *self, BedPad *pad)
{
    return mnuNowStep(self->getMenu(), (int)pad);
}


extern "C" void render__14MagLifeMenuNowP20tag_I3dRenderStage_s(MagLifeMenuNow *self, int stage)
{
    mnuNowDraw(self->getMenu(), stage);
}


extern "C" void __18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self)
{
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
    self->m_vtable = _vt$18MagLifeMenuBoard3D;
    self->m_scene = 0;
    int *boardStep = &self->m_boardStep;
#ifdef TARGET_PS2
    *(u_long128 *)boardStep = 0;
#else
    boardStep[0] = boardStep[1] = boardStep[2] = boardStep[3] = 0;
#endif
    self->m_actorId = -1;
    self->m_scene = 0;
    self->m_type = -1;
    boardStep[1] = -1;
    boardStep[0] = 0;
}

extern "C" void dtor_18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self, int delFlag)
{
    self->m_vtable = _vt$18MagLifeMenuBoard3D;
    term__18MagLifeMenuBoard3D(self);
    self->m_vtable = (void *)_vt$8MagLife0;
    if (delFlag & 1) {
        return __builtin_delete(self);
    }
}

extern "C" void init__18MagLifeMenuBoard3DP10DogTexInfo(MagLifeMenuBoard3D *self)
{
    if (self->m_scene == 0) {
        ror_assert(D_002ECE90, 0x2E4, D_002ECEB8);
    }
    self->m_actorId = addCharaByID__8MagSceneP7I3dDrawiPCc(self->m_scene, 0, menuBoardGetMotionId(self), 0);
    sceneSaveCamera((MagScene *)self->m_scene);
    int *boardStep = &self->m_boardStep;
    boardStep[0] = 0;
    boardStep[1] = -1;
}

extern "C" void term__18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self)
{
    if (self->m_actorId >= 0) {
        if (self->m_scene == 0) {
            ror_assert(D_002ECE90, 0x300, D_002ECEB8);
        }
        sceneRemoveActor((MagScene *)self->m_scene, self->m_actorId);
        sceneRestoreCamera((MagScene *)self->m_scene);
        self->m_actorId = -1;
    }
}


extern "C" int isInit__18MagLifeMenuBoard3D(MagLifeMenuBoard3D *self)
{
    return (unsigned int) ~self->m_actorId >> 0x1F;
}


extern "C" int processPad__18MagLifeMenuBoard3DRC6BedPad(MagLifeMenuBoard3D *self, BedPad *pad)
{
    int *boardStep = &self->m_boardStep;
    if (boardStep[0] == 4) {
        return 1;
    }
    if (boardStep[0] == 2) {
        unsigned int repeat = pad->m_repeat;
        if ((repeat >> BEDPAD_BIT_CIRCLE) & 1) {
            boardStep[1] = -1;
            boardStep[0] = 3;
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
    if (self->m_scene != 0 && self->m_actorId >= 0) {
        DogActor *actor = ((MagScene *)self->m_scene)->getActor(self->m_actorId);
        if (actor == 0) {
            ror_assert(D_002ECE90, 0x334, "actor");
        }
        int *boardStep = &self->m_boardStep;
        switch (boardStep[0]) {
        case 2:
        case 4:
            break;
        case 0: {
            float zero = 0.0f;
            DogEntityEx *cam = &((MagScene *)self->m_scene)->m_camera;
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
            boardStep[1] = -1;
            boardStep[0] = 1;
            requestFadeIn((MagScene *)self->m_scene, 0x1E, 7, 0);
            break;
        }
        case 1:
            if (getFadeState((MagScene *)self->m_scene) >= 5) {
                register int mode PS2_REG("$2") = 2;
                register int step PS2_REG("$3") = -1;
                boardStep[1] = step;
                boardStep[0] = mode;
            }
            break;
        case 3:
            if (self->m_fadeSent <= 0) {
                requestFadeOut((MagScene *)self->m_scene, 0x1E, 7, 0);
                self->m_fadeSent = 1;
            }
            if (getFadeState((MagScene *)self->m_scene) >= 5) {
                register int mode PS2_REG("$2") = 4;
                register int step PS2_REG("$3") = -1;
                boardStep[1] = step;
                boardStep[0] = mode;
                requestFadeIn((MagScene *)self->m_scene, 0x1E, 7, 0);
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
