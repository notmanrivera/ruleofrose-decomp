#include "001A6830.h"
#include "include_asm.h"
#include "bed/bedpad.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "snd/rxmpeg.h"
#include "spr/sprtexture.h"
#include "unk/0020ED9C.h"
#include "unk/S2dMan.h"
#include "snd/sndman.h"
#include "msg/msgman.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif

extern "C" const char *msgGetText(unsigned int);
extern "C" void mnuOptInitSprites(MnuOpt *);
extern "C" int mnuOptStepSprites(MnuOpt *, const BedPad *);
extern "C" void mnuOptShow(MnuOpt *);
extern "C" int mnuOptRunMain(MnuOpt *, const BedPad *);
extern "C" void gamFadeOutIcon(GamMan *, int, int);
extern "C" void mnuMcdInit(MnuMcd *, int);
extern "C" void mnuMcdTerm(MnuMcd *);
extern "C" int mnuMcdRequestCommand(MnuMcd *, int);

struct SndMan;
extern int g_sprOpaqueWhiteRgba[];
extern int g_sprDimWhiteRgba[];
extern int g_menuOpaqueWhiteRgba[];
extern int g_sprClearWhiteRgba[];
extern "C" int sprSetTrackNo(MnuRpk *, int, int);
extern "C" void sprFadeInWithTrack(MnuRpk *, int, int, int, int, int, int *, int *);
extern "C" void sprFadeIn(MnuRpk *, int, int, int, int *, int *);
extern "C" void sprSetColorFade(MnuRpk *, int, int, int, int *, int *);
extern int g_itemTargetWhiteRgba[];
extern int g_itemClearWhiteRgba[];
extern int g_itemFadeFullWhiteRgba[];
extern "C" void sprFadeOut(MnuRpk *, int, int);
extern "C" void mnuSaveNoise(MnuRpk *);
extern "C" void mnuKeepNoiseState(MnuRpk *);
extern "C" void mnuPutNoiseStateBack(MnuRpk *);
extern "C" void mnuBoardInitSprites(MnuBoard *);
extern "C" int mnuBoardStepSprites(MnuBoard *, const BedPad *);
extern "C" int mnuBoardWaitFlag(MnuBoard *, const BedPad *);
extern "C" int mnuBoardWaitPad(MnuBoard *, const BedPad *);

extern "C" void requestFadeIn(MagScene *, int, int, int);
extern "C" void requestFadeOut(MagScene *, int, int, int);
extern "C" int getFadeState(MagScene *);
extern "C" void msgWinCtor(MnuMsgWin *);
extern "C" void mnuRpkClear(MnuRpk *);
extern "C" void mnuRpkDtor(MnuRpk *, int);
extern "C" int mnuRpkInit(MnuRpk *, int);
extern "C" int mnuRpkDraw(MnuRpk *);
extern "C" int mnuRpkStep(MnuRpk *);
extern "C" int mnuRpkTerm(MnuRpk *);
extern "C" int mnuRpkOpenFont(MnuRpk *, const char *, int);
extern "C" void sprTexStartLoad(SprTexture *, MnuRpkEntry *, const char *);
extern "C" int sprTexFreeEntryData(SprTexture *, int);
extern "C" int sprTexUnloadTexture(SprTexture *, int);
extern "C" int sprTexLoadTexture(SprTexture *, int);
extern "C" int sprTexStep(SprTexture *);
extern "C" int mnuSelectCtor(MnuSub104 *);
extern "C" void mnuSelectDtor(MnuSub104 *, int);
extern "C" void mnuSvldCtor(MnuSvld *);
extern "C" void mnuSvldDtor(MnuSvld *, int);
extern "C" void mnuSvldInit(MnuSvld *, int);
extern "C" void mnuSvldTerm(MnuSvld *);
extern "C" int mnuSvldStep(MnuSvld *, const BedPad *);
extern "C" void mnuTitleTerm(MnuTitle *);
extern "C" int mnuTitleOpen(MnuTitle *);
extern "C" int mnuTitleClose(MnuTitle *);
extern "C" int mnuTitleResetCursors(MnuTitle *);
extern "C" void mnuOptClear(MnuOpt *);
extern "C" void mnuOptDtor(MnuOpt *, int);
extern "C" void mnuOptInit(MnuOpt *, int);
extern "C" void mnuOptTerm(MnuOpt *);
extern "C" int mnuOptStep(MnuOpt *, const BedPad *);
extern "C" int mnuOptOpen(MnuOpt *);
extern "C" int mnuOptClose(MnuOpt *);
extern "C" int mnuOptRun(MnuOpt *, const BedPad *);
extern "C" int mnuOptResetCursors(MnuOpt *);
extern "C" void mnuBoardTerm(MnuBoard *);
extern "C" int mnuBoardOpen(MnuBoard *);
extern "C" int mnuBoardClose(MnuBoard *);
extern "C" int mnuBoardRun(MnuBoard *, const BedPad *);
extern "C" int mnuBoardResetCursors(MnuBoard *);
extern "C" void mnuMovieTerm(MnuMovie *);
extern "C" void func_001AE024(MnuMovie *);
extern "C" int mnuMovieOpen(MnuMovie *);
extern "C" int mnuMovieClose(MnuMovie *);
extern "C" int mnuMovieRun(MnuMovie *, const BedPad *);
extern "C" int mnuMovieResetCursors(MnuMovie *);
extern "C" void mnuNowTerm(MnuNow *);
extern "C" void mnuNowLoad(MnuNow *);
extern "C" int mnuNowOpen(MnuNow *);
extern "C" int mnuNowClose(MnuNow *);
extern "C" int mnuNowRun(MnuNow *, int);
extern "C" int func_001AE7F0(MnuNow *);
extern "C" void mnuItemResetCursors(MnuItem *);
extern "C" void mnuItemTerm(MnuItem *);
extern "C" void mnuItemLoad(MnuItem *);
extern "C" int mnuItemClose(MnuItem *);
extern "C" void mnuItemReadSlots(MnuItem *, int);
extern "C" int mnuItemFindSlot(MnuItem *, int);
extern "C" void mnuItemRefresh(MnuItem *, int);
extern "C" void mnuItemInitSlots(MnuItem *);
extern "C" void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
extern "C" void mnuItemInitIcons(MnuItem *);
extern "C" void mnuItemShow(MnuItem *, int);
struct MnuItemView;
extern MnuFixedVec3 g_itemSlotIconPos[];
extern MnuFixedVec3 g_itemCursorPos[];
extern "C" void mnuItemShowName(MnuItemView *, int);
extern "C" void mnuItemShowSmells(MnuItemView *, int, int);
extern "C" void gamEquipItem(GamMan *, unsigned short);
extern "C" void gamSetFindTarget(GamMan *, unsigned short);
extern "C" int mnuItemCheckFlag(MnuItemView *, int, int);
extern "C" void mnuItemDimOthers(MnuItem *, int);
extern "C" void sprSetTrackAndMotion(MnuRpk *, int, int, int);
extern "C" void sprHide(MnuRpk *, int);
extern int s_mnuItemCells;
extern MnuRpkInitEnt g_itemInitEntries[];
extern "C" void mnuNowInitSprites(MnuNow *);
extern "C" int mnuNowStepSprites(MnuNow *, int);
extern "C" int mnuNowWaitPad(MnuNow *, const BedPad *);
#include "mw/i3dbuild.h"
extern "C" void movieDraw(RxMpegPlayer *, I3dRenderStage *);
extern "C" void movieInit(RxMpegPlayer *);
extern "C" int movieClose(RxMpegPlayer *);
extern "C" int movieIsOver(RxMpegPlayer *);
extern "C" int moviePlay(RxMpegPlayer *, const char *, int, int);
static inline unsigned int padTriggerU(const BedPad *pad) { return pad->m_trigger; }
extern "C" int mnuItemRunList(MnuItem *, const BedPad *);
extern "C" void mnuItemShowSmellBox(MnuItemView *, int);
extern "C" int mnuItemRunEquip(MnuItem *, const BedPad *);
extern "C" int mnuItemRunTarget(MnuItem *, const BedPad *);
extern "C" int func_001B3E20(MnuItem *);
extern "C" int mnuItemRunRemove(MnuItem *, const BedPad *);
extern "C" int mnuItemRunAction(MnuItem *, const BedPad *);
extern "C" int mnuItemReload(MnuItem *);
extern "C" int mnuItemStepSprites(MnuItem *, const BedPad *);
extern "C" int mnuItemStepState(MnuItem *, const BedPad *);
extern "C" int scePrintf(const char *, ...);
extern "C" int gamGetBullets(GamMan *);
extern "C" void gamCloseSystemMessage(GamMan *);
extern "C" int gamFindEquippedSlot(GamMan *, unsigned short);
extern "C" int gamReload(GamMan *, int);
struct MnuItemView;   // unk/001B64C4.h: the same menu, as the item view sees it
extern "C" int mnuItemRunDrop(MnuItemView *, const BedPad *);
extern "C" int mnuItemRunLook(MnuItemView *, const BedPad *);
extern "C" int mnuItemRunMakeRoom(MnuItemView *, const BedPad *);
extern "C" int mnuItemRunExtra(MnuItemView *, int);
extern "C" int mnuItemRunGift(MnuItemView *, const BedPad *);
extern "C" int mnuItemRunGiftAction(MnuItemView *, const BedPad *);
extern "C" int mnuItemRunGiftConfirm(MnuItemView *, const BedPad *);
extern "C" void mnuItemReadLife(MnuItem *);
struct Sub1B64_AE9F4 {
    unsigned char m_unk[0x104];
    ~Sub1B64_AE9F4() asm("mnuSelectDtor");
};
struct Base1_AE9F4 {
    unsigned char m_pad00[0x98];
    MnuRpk m_spr0;
    MnuRpk m_spr1;
    MnuRpk m_spr2;
    unsigned char m_pad1B5C[8];
    Sub1B64_AE9F4 m_1B64;
    inline ~Base1_AE9F4() {}
};
struct Base2_AE9F4 {
    MnuMsgWin m_msg[2];
    inline ~Base2_AE9F4() {}
};
struct ObjAE9F4 : public Base1_AE9F4, public Base2_AE9F4 {
    unsigned char m_pad23E0[0xA0];
    int m_2480;
    ~ObjAE9F4() asm("mnuItemDtor");
};
extern int D_002F9428;
extern int D_002F9430;
extern MnuRpkEntry s_itemRpkEntries[];
extern MnuBoardTblEnt s_boardFileTable[];
struct PadAB4E0 {
    unsigned char m_pad[0x58];
};
struct BaseAB4E0 {
    MnuMsgWin m_msg[2];
    inline ~BaseAB4E0() {}
};
struct ObjAB4E0 : public PadAB4E0, public BaseAB4E0 {
    MnuRpk m_spr;
    unsigned char m_pad10BC[0x10];
    int m_10CC;
    ~ObjAB4E0() asm("mnuOptDtor");
};
struct ObjAD72C {
    MnuMsgWin m_msg[2];
    unsigned char m_pad778[0x93C];
    int m_10B4;
    ~ObjAD72C() asm("mnuBoardDtor");
};
extern int D_007A3210;
extern int D_007A3294;
extern int *g_itemSelColorPtr;
// declarations from the code that moved to mnu/mnusvld (0x1A6830-0x1A90EC):
static inline int *sysFlags_F130()
{
    return (int *)g_scrMan.m_varBufB;
}
extern int s_optMenuCells;
extern int s_optMenuInitEnts;
extern int s_titleCells;
extern int s_titleInitEnts;
extern int s_boardCells;
extern int s_boardInitEnts;
extern int s_mnuNowCells;
extern int s_mnuNowInitEnts;
extern int D_006FE04C;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int mnuItemOpen(MnuItem *);
extern const char D_002F9248[];
extern const char D_002F9268[];
extern const char D_002F9278[];
extern int s_titleRpkEntries;
extern MnuRpkEntry s_optMenuRpkEntries[];
extern MnuRpkEntry s_boardRpkEntries[];
extern char s_boardTexPath[0x80];
extern int s_mnuNowRpkEntries;
extern MnuSpriteTrack s_mnuItemEmptyTracks[];
extern MnuSpriteTrack s_mnuItemDefaultTracks[];
extern int D_007812AC;
extern int D_007A34CC;
extern int D_007A34CE;
extern "C" void mnuTitleClear(MnuTitle *self)
{
    MnuSvld *svld = &self->m_svld;

    mnuMcdCtor(&self->m_mcd);
    mnuSvldCtor((MnuSvld *)svld);
    svld->m_isLoad = 0;
    mnuOptClear((MnuOpt *)&self->m_opt);
    mnuSelectCtor((MnuSub104 *)&self->m_sub4C68);
    mnuRpkClear((MnuRpk *)&self->m_rpk);
    self->m_open = 0;
    mnuTitleResetCursors((MnuTitle *)self);
    self->m_active = 0;
}


extern "C" void mnuTitleDtor(MnuTitle *self, int flags)
{
    mnuTitleClose((MnuTitle *)self);
    if (self->m_active == 1) {
        mnuTitleTerm((MnuTitle *)self);
    }
    mnuRpkDtor((MnuRpk *)&self->m_rpk, 2);
    mnuSelectDtor((MnuSub104 *)&self->m_sub4C68, 2);
    mnuOptDtor((MnuOpt *)&self->m_opt, 2);
    mnuSvldDtor((MnuSvld *)&self->m_svld, 2);
    mnuMcdDtor(&self->m_mcd, 2);
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void mnuTitleInit(MnuTitle *self, int texInfo)
{
    (*(int *)&D_006FE04C) = 0;
    mnuRpkInit((MnuRpk *)&self->m_rpk, 0xF);
    self->m_rpk.m_loader.m_texInfo = (DogTexInfo *)texInfo;
    self->m_param = texInfo;
    self->m_sys = (int)MagSystem::m_current_system;
    mnuTitleOpen((MnuTitle *)self);
    self->m_active = 1;
}

extern "C" void mnuTitleTerm(MnuTitle *self)
{
    if (self->m_active != 0) {
        mnuRpkTerm((MnuRpk *)&self->m_rpk);
        mnuTitleClose((MnuTitle *)self);
        self->m_active = 0;
    }
}


extern "C" int mnuTitleIsActive(MnuTitle *self)
{
    return self->m_active;
}






































INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9820);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9830);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9840);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9850);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9860);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9870);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9880);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9888);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9898);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F98A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F98B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F98C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F98D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F98E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F98F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9900);

extern int g_titleSkipLogosMode;
extern const char D_002F9900[];
extern "C" int sndOpenStream(SndMan *, const char *);
extern "C" void mnuTitleLoad(MnuTitle *);
extern "C" void mnuTitleInitSprites(MnuTitle *);
extern "C" int mnuTitleStepSprites(MnuTitle *, const BedPad *);
extern "C" int titleRunLogos(MnuTitle *, const BedPad *);
extern "C" int mnuTitleRunMain(MnuTitle *, const BedPad *);
extern "C" int mnuTitleRunLevel(MnuTitle *, const BedPad *);
extern "C" int mnuTitleRunCard(MnuTitle *, const BedPad *);
extern "C" int mnuTitleRunLoad(MnuTitle *, const BedPad *);
extern "C" int mnuTitleRunOpt(MnuTitle *, const BedPad *);
extern "C" int mnuTitleRunMovies(MnuTitle *, const BedPad *);
extern "C" void gamResetForContinue(GamMan *);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" void gamSndResetVolumes(GamSndMan *);
extern "C" int mnuTitleStep(MnuTitle *self, const BedPad *pad)
{
    int result = 0;
    int volume;
    if (!self->m_open) {
        return -1;
    }

    switch (self->m_step0) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk;
        mnuKeepNoiseState(rpk);
        mnuSaveNoise(rpk);
        gamApplySetting(&g_gamMan, 0, 4);
        gamSndResetVolumes(g_gamMan.getGamSnd());
        self->m_cursor[0] = 0;
        self->m_cursor[2] = 0;
        self->m_step0 = 1;
        self->m_cursor[1] = 0;
        break;
    }
    case 1:
        self->m_step0 = 2;
        mnuTitleLoad(self);
        break;
    case 2:
        self->m_step0 = 3;
        mnuTitleInitSprites(self);
        self->m_streamId = -1;
        // fall through
    case 3: {
        self->m_step0 = 4;
        int mode = g_titleSkipLogosMode;
        if (mode == 1) {
            self->m_mode = mode;
            if (self->m_streamId < 0) {
                SndMan *sound = &g_sndMan;
                int stream = sndOpenStream(sound, D_002F9900);
                self->m_streamId = stream;
                if (stream >= 0) {
                    sndSetStreamLoop(sound, stream, 1);
                }
            }
        }
        gamApplySetting(&g_gamMan, 0, 4);
        // fall through
    }
    case 4: {
        int handled;
        int loaded;
        switch (self->m_mode) {
        case 0:
            handled = titleRunLogos(self, pad);
            if (handled) {
                if (handled == 1) {
changeMode:
                    self->m_mode = handled;
                }
            }
            break;
        case 1: {
            int selected = mnuTitleRunMain(self, pad);
            if (selected) {
                if (selected == 1) {
                    switch (self->m_nextMode) {
                    case 3:
                        g_gamSysWork->m_bootMode = 0x10004;
                        self->m_mode = 3;
                        gamQuery(&g_gamMan, 0x10, &volume);
                        gamApplySetting(&g_gamMan, 0, volume);
                        break;
                    case 4:
                        g_gamSysWork->m_bootMode = 0x10006;
                        self->m_mode = 4;
                        gamQuery(&g_gamMan, 0x10, &volume);
                        gamApplySetting(&g_gamMan, 0, volume);
                        break;
                    case 1:
                    case 2:
                        goto close;
                    case 5:
                        break;
                    }
                }
            }
            break;
        }
        case 6:
            switch (mnuTitleRunLevel(self, pad)) {
            case 0:
                break;
            case 1:
                goto close;
            case 2:
                self->m_mode = 1;
                gamApplySetting(&g_gamMan, 0, 4);
                break;
            }
            break;
        case 2:
            handled = mnuTitleRunCard(self, pad);
            goto returnFromMenu;
        case 3: {
            loaded = mnuTitleRunLoad(self, pad);
            switch (loaded) {
            case 0:
                break;
            case 1:
                self->m_mode = loaded;
                if (self->m_streamId < 0) {
                    SndMan *sound = &g_sndMan;
                    int stream = sndOpenStream(sound, D_002F9900);
                    self->m_streamId = stream;
                    if (stream >= 0) {
                        sndSetStreamLoop(sound, stream, 1);
                    }
                }
                gamApplySetting(&g_gamMan, 0, 4);
                break;
            case 2:
                g_gamSysWork->m_bootMode = 0;
                self->m_step0 = 6;
                break;
            }
            break;
        }
        case 4:
            handled = mnuTitleRunOpt(self, pad);
returnFromMenu:
            if (handled) {
                if (handled == 1) {
                    g_gamSysWork->m_bootMode = 0;
                    self->m_mode = handled;
                    gamApplySetting(&g_gamMan, 0, 4);
                }
            }
            break;
        case 5:
            handled = mnuTitleRunMovies(self, pad);
            switch (handled) {
            case 0:
                break;
            case 1:
                goto changeMode;
            case 2:
close:
                self->m_step0 = 6;
                break;
            }
            break;
        }
        mnuTitleStepSprites(self, pad);
        break;
    }
    case 7:
        break;
    case 6:
        self->m_step0 = 8;
        gamResetForContinue(&g_gamMan);
        // fall through
    case 5:
    case 8:
    default: {
        MnuRpk *rpk = &self->m_rpk;
        result = self->m_nextMode;
        rpk->m_active = 0;
        self->m_step0 = 0;
        self->m_subStep = 0;
        if (self->m_streamId >= 0) {
            sndStopKinds(&g_sndMan, 1);
            self->m_streamId = -1;
        }
        mnuPutNoiseStateBack(rpk);
        g_gamMan.m_cursolInitFlgItem = 1;
        g_gamMan.m_cursolInitFlgStock = 1;
        gamQuery(&g_gamMan, 0x10, &volume);
        gamApplySetting(&g_gamMan, 0, volume);
        break;
    }
    }
    return result;
}

extern "C" void mnuSvldDraw(MnuSvld *, int);
extern "C" void mnuOptDraw(MnuOpt *, int);
// Hands the render context to the screen that is open.
static inline void setModeContext(MnuTitle *theTitle, int theCtx)
{
    switch (theTitle->m_mode) {
    case 3:
        mnuSvldDraw(&theTitle->m_svld, theCtx);
        break;
    case 4:
        mnuOptDraw(&theTitle->m_opt, theCtx);
        break;
    }
}

extern "C" void mnuTitleDraw(MnuTitle *self, int renderStage)
{
    MnuRpk *rpk = &self->m_rpk;
    self->m_renderCtx = renderStage;
    if (renderStage == 0) {
        return;
    }
    rpk->m_renderCtx[0] = (I3dRenderStage *)renderStage;
    mnuRpkDraw(rpk);
    setModeContext(self, renderStage);
}

extern "C" void mnuTitleLoad(MnuTitle *self)
{
    unsigned char *loader = (unsigned char *)&self->m_rpk.m_loader;

    sprTexStartLoad((SprTexture *)loader, (MnuRpkEntry *)&s_titleRpkEntries, (const char *)((int) "data/mnurpk/mnutitle.rpk"));
    do {

    } while (sprTexStep((SprTexture *)loader) == 0);
}

extern "C" int mnuTitleOpen(MnuTitle *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step0 = 0;
    self->m_mode = 0;
    self->m_subStep = 0;
    self->m_unk4DEC = 7;
    return 0;
}

extern "C" int mnuTitleClose(MnuTitle *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    self->m_open = 0;
    return 0;
}

extern "C" int mnuTitleResetCursors(MnuTitle *self)
{
    int i = 8;
    int *maxPtr = &self->m_cursor[8];

    do {
        i -= 1;
        *maxPtr = 0;
        maxPtr -= 1;
    } while (i >= 0);
    self->m_max[1] = 5;
    self->m_max[0] = 3;
    self->m_max[2] = 2;
    return 0;
}

extern "C" void mnuTitleInitSprites(MnuTitle *self)
{
    MnuRpk *rpk = &self->m_rpk;

    self->m_sys = (int)MagSystem::m_current_system;
    rpk->m_tbl = &s_titleCells;
    mnuRpkInitSprites((MnuRpk *)rpk, (MnuRpkInitEnt *)&s_titleInitEnts);
    rpk->m_active = 1;
}

extern "C" int mnuTitleStepSprites(MnuTitle *self, const BedPad *)
{
    mnuRpkStep((MnuRpk *)&self->m_rpk);
    return 0;
}


static inline void itemSprRgba(MnuRpk *rpk, int no, int red, int green, int blue, int alpha)
{
    rpk->m_sprTbl[no].m_rgba[0] = red;
    rpk->m_sprTbl[no].m_rgba[1] = green;
    rpk->m_sprTbl[no].m_rgba[2] = blue;
    rpk->m_sprTbl[no].m_rgba[3] = alpha;
}

static inline void itemSprFrame(MnuRpk *rpk, int no, int frame)
{
    sprSetTrackNo(rpk, no, frame);
    rpk->setSprVis0C(no, 1);
}

static inline void itemSprXyz(MnuRpk *rpk, int no, int x, int y, int z)
{
    rpk->m_sprTbl[no].m_basePos[0] = x;
    rpk->m_sprTbl[no].m_basePos[1] = y;
    rpk->m_sprTbl[no].m_basePos[2] = z;
}

static inline int itemPadOn(const BedPad *pad, int mask)
{
    return pad->m_dpadRepeat & mask;
}

static inline void itemSprPos(MnuRpk *rpk, int no, const MnuFixedVec3 *pos)
{
    rpk->m_sprTbl[no].m_basePos[0] = pos->x;
    rpk->m_sprTbl[no].m_basePos[1] = pos->y;
    rpk->m_sprTbl[no].m_basePos[2] = pos->z;
}

static inline void itemSprColor(MnuRpk *rpk, int no, MnuColor *color) { rpk->m_sprTbl[no].m_color = color; }

static inline void itemSprText(MnuRpk *rpk, int no, char *text)
{
    rpk->m_sprTbl[no].m_textX = 0;
    rpk->m_sprTbl[no].m_textY = 0;
    rpk->m_sprTbl[no].m_text = text;
}

static inline void itemSprLayer(MnuRpk *rpk, int no, int layer) { rpk->m_sprTbl[no].m_layer = layer; }

// The movies' status flag, bit 27 of the game's second flag word.
static inline void titleMovieFlag(int on)
{
    int *flags = &g_magGameBits->m_flags;
    if (on) {
        *flags |= 0x8000000;
    } else {
        *flags &= ~0x8000000;
    }
}

extern "C" void sndStartFadeIn(SndMan *, int);
extern "C" void sndStartFadeOut(SndMan *, int);
extern int s_titleLogoSprIds[];
extern int s_titleLogoDurations[];
extern "C" int movieStart(RxMpegPlayer *);
static inline void titleRate(int rate) { MagSystem::m_v_rate = rate; }

static inline void titlePlayMovie(const char *name)
{
    RxMpegPlayer *player = &g_rxMpegPlayer;
    char *movie = (char *)player->m_movieName;
    strcpy(movie, name);
    movieInit(player);
    movieOpen(player, movie, 0x200, 0x150);
    titleRate(1);
}

extern "C" int titleRunLogos(MnuTitle *self, const BedPad *pad)
{
    int result = 0;
    switch (self->m_subStep) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk;
        self->m_cursor[1] = 0;
        self->m_timer = 0;
        rpk->setSprVis10(6, 0);
        rpk->setSprVis10(7, 0);
        rpk->setSprVis10(8, 0);
        rpk->setSprVis10(9, 0);
        rpk->setSprVis10(10, 0);
        rpk->setSprVis10(11, 0);
        self->m_subStep = 1;
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        if (g_titleSkipLogosMode == 1) {
            self->m_subStep = 22;
            rpk->setSprVis10(6, 1);
            rpk->setSprVis10(8, 1);
            sprSetColorFade(rpk, 8, 5, 10, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            break;
        }
        mnuMcdInit(&self->m_mcd, 0);
    }
        // fall through
    case 1:
        g_titleSkipLogosMode = 1;
        mnuMcdStep(&self->m_mcd, pad);
        if (mnuMcdRequestCommand(&self->m_mcd, 0) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2:
        if (mnuMcdStep(&self->m_mcd, pad) == 1) {
            self->m_subStep = 3;
        }
        break;
    case 3:
        mnuMcdTerm(&self->m_mcd);
        self->m_logoIdx = 0;
        self->m_timer = 0;
        self->m_subStep = 4;
        break;
    case 4:
        if (++self->m_timer > 60) {
            requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
            self->m_rpk.setSprVis10(s_titleLogoSprIds[self->m_logoIdx], 1);
            self->m_subStep = 5;
            self->m_timer = 0;
        }
        break;
    case 5:
        self->m_timer++;
        if (self->m_timer >= s_titleLogoDurations[self->m_logoIdx]) {
            requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
            self->m_timer = 0;
            self->m_subStep = 6;
        }
        break;
    case 6: {
        int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
        if (ready == 1) {
            self->m_rpk.setSprVis10(s_titleLogoSprIds[self->m_logoIdx], 0);
            self->m_timer = 0;
            self->m_logoIdx++;
            if (s_titleLogoSprIds[self->m_logoIdx] == -1) {
                self->m_logoIdx = 0;
                self->m_subStep = 7;
            } else {
                self->m_subStep = 4;
            }
        }
        break;
    }
    case 7: {
        int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
        if (ready == 1) {
            MnuRpk *rpk = &self->m_rpk;
            rpk->setSprVis10(6, 0);
            rpk->setSprVis10(8, 0);
            self->m_subStep = 8;
            self->m_timer = 0;
        }
        break;
    }
    case 8: {
        self->m_timer = 0;
        titleMovieFlag(1);
        const char *name = "CP_LOGO.PSS";
        RxMpegPlayer *player = &g_rxMpegPlayer;
        char *movie = (char *)player->m_movieName;
        int rate = 1;
        strcpy(movie, name);
        movieInit(player);
        movieOpen(player, movie, 0x200, 0x150);
        titleRate(rate);
        self->m_subStep = 9;
    }
        // fall through
    case 9: {
        RxMpegPlayer *player = &g_rxMpegPlayer;
        if (movieIsReady(player) == 1) {
            movieStart(player);
            self->m_timer = 0;
            self->m_subStep = 10;
        }
        break;
    }
    case 10: {
        RxMpegPlayer *player = &g_rxMpegPlayer;
        movieIsEnding(player);
        if (movieIsOver(player) == 1) {
            movieClose(player);
            titleRate(2);
            self->m_subStep = 15;
            self->m_timer = 0;
            titleMovieFlag(0);
        }
        break;
    }
    case 15:
        self->m_subStep = 16;
        titleMovieFlag(1);
        break;
    case 16:
        self->m_subStep = 17;
        break;
    case 17: {
        titlePlayMovie("MV00_AD.PSS");
        self->m_timer = 0;
        MnuRpk *rpk = &self->m_rpk;
        rpk->setSprVis10(6, 0);
        rpk->setSprVis10(8, 0);
        self->m_subStep = 18;
    }
        // fall through
    case 18: {
        RxMpegPlayer *player = &g_rxMpegPlayer;
        if (movieIsReady(player) == 1) {
            self->m_timer = 0;
            movieStart(player);
            titleMovieFlag(0);
            self->m_subStep = 19;
        }
        break;
    }
    case 19: {
        RxMpegPlayer *player = &g_rxMpegPlayer;
        self->m_timer++;
        if (movieIsOver(player) == 1) {
            MnuRpk *rpk = &self->m_rpk;
            rpk->setSprVis10(6, 1);
            sprSetColorFade(rpk, 6, 1, 10, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
            rpk->setSprVis10(8, 1);
            sprSetColorFade(rpk, 8, 5, 10, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            movieClose(player);
            titleRate(2);
            self->m_subStep = 22;
            self->m_timer = 0;
        } else if (movieIsEnding(player) == 1) {
            sndStartFadeOut(&g_sndMan, 60);
            self->m_subStep = 20;
            MnuRpk *rpk = &self->m_rpk;
            rpk->setSprVis10(6, 1);
            sprSetColorFade(rpk, 6, 1, 40, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
            rpk->setSprVis10(8, 1);
            sprSetColorFade(rpk, 8, 5, 40, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            self->m_timer = 0;
        } else if ((padTriggerU(pad) >> 3) & 1) {
            sndStartFadeOut(&g_sndMan, 20);
            self->m_subStep = 21;
            MnuRpk *rpk = &self->m_rpk;
            rpk->setSprVis10(6, 1);
            sprSetColorFade(rpk, 6, 1, 20, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
            rpk->setSprVis10(8, 1);
            sprSetColorFade(rpk, 8, 5, 20, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            self->m_timer = 0;
        }
        break;
    }
    case 20:
        if (++self->m_timer > 60 || movieIsOver(&g_rxMpegPlayer) == 1) {
            movieClose(&g_rxMpegPlayer);
            titleRate(2);
            sndStartFadeIn(&g_sndMan, 7);
            self->m_timer = 0;
            self->m_subStep = 22;
        }
        break;
    case 21:
        if (++self->m_timer > 20 || movieIsOver(&g_rxMpegPlayer) == 1) {
            movieClose(&g_rxMpegPlayer);
            titleRate(2);
            sndStartFadeIn(&g_sndMan, 7);
            self->m_timer = 0;
            self->m_subStep = 22;
        }
        break;
    case 22:
        self->m_subStep = 23;
        if (self->m_streamId < 0) {
            SndMan *sound = &g_sndMan;
            int stream = sndOpenStream(sound, D_002F9900);
            self->m_streamId = stream;
            if (stream >= 0) {
                sndSetStreamLoop(sound, stream, 1);
            }
        }
        // fall through
    case 23:
        if (++self->m_timer > 1800) {
            self->m_timer = 0;
            self->m_subStep = 24;
            sndStartFadeOut(&g_sndMan, 7);
            requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        } else if ((padTriggerU(pad) >> 3) & 1) {
            MnuRpk *rpk = &self->m_rpk;
            self->m_subStep = 28;
            itemSprRgba(rpk, 8, 0x80, 0x80, 0x80, 0x80);
            sprSetColorFade(rpk, 8, 0x100, 1, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            sndPlaySe(&g_sndMan, 4);
            self->m_timer = 0;
        }
        break;
    case 24:
        if (++self->m_timer > 7) {
            self->m_subStep = 15;
            if (self->m_streamId >= 0) {
                SndMan *sound = &g_sndMan;
                sndStopKinds(sound, 1);
                self->m_streamId = -1;
                sndStartFadeIn(sound, 2);
            }
        }
        break;
    case 28: {
        int &frames = self->m_timer;
        if (frames++ > 20) {
            MnuRpk *rpk = &self->m_rpk;
            sprFadeOut(rpk, 8, 6);
            sprFadeOut(rpk, 6, 0xF);
            sprFadeOut(rpk, 8, 6);
            frames = 0;
            result = 1;
            self->m_subStep = result;
        }
        return result;
    }
    }
    return 0;
}

extern "C" int mnuTitleRunMain(MnuTitle *self, const BedPad *pad)
{
    int changed = 0;
    int previous = 0;
    int menu = 0;
    int result = 0;

    switch (self->m_subStep) {
    case 0:
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        self->m_subStep = 1;
        // fall through
    case 1:
        sprFadeInWithTrack(&self->m_rpk, 7, 1, 0xF, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
        self->m_subStep = 2;
        // fall through
    case 2: {
        int *from = g_sprClearWhiteRgba;
        int *to = g_sprOpaqueWhiteRgba;
        MnuRpk *rpk = &self->m_rpk;
        changed = 1;
        sprFadeInWithTrack(rpk, 9, 1, 0xF, 0, -1, from, to);
        sprFadeInWithTrack(rpk, 0xA, 1, 0xF, 0, -1, from, to);
        sprFadeInWithTrack(rpk, 0xB, 1, 0xF, 0, -1, from, to);
        self->m_idleFrames = 0;
        self->m_subStep = 15;
        break;
    }
    case 15: {
        int *idleFrames = &self->m_idleFrames;
        if ((*idleFrames)++ >= 0x708) {
            self->m_timer = 0;
            sndStartFadeOut(&g_sndMan, 7);
            requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
            self->m_subStep = 18;
            break;
        }
        previous = self->m_cursor[menu];
        if ((pad->m_dpadRepeat & 0x10) && previous > 0) {
            self->m_cursor[menu] = previous - 1;
            changed = 1;
            sndPlaySe(&g_sndMan, 1);
        }
        if ((pad->m_dpadRepeat & 0x40) && self->m_cursor[menu] < self->m_max[menu] - 1) {
            self->m_cursor[menu]++;
            changed |= 1;
            sndPlaySe(&g_sndMan, 1);
        }
        int close = 1;
        if (!(g_magGameBits->m_flags & 0x80)) {
            self->m_nextMode = close;
            self->m_subStep = 28;
        }
        unsigned int buttons = pad->m_trigger;
        if ((buttons >> 14) & 1) {
            changed |= 2;
            switch (self->m_cursor[menu]) {
            case 0:
                self->m_nextMode = 2;
                break;
            case 1:
                self->m_nextMode = 3;
                break;
            case 2:
                self->m_nextMode = 4;
                break;
            default:
                self->m_nextMode = 1;
                break;
            }
            switch (self->m_cursor[menu]) {
            case 0:
                self->m_subStep = 31;
                break;
            case 1:
                sndStartFadeOut(&g_sndMan, 7);
                self->m_subStep = 28;
                break;
            default:
                self->m_subStep = 28;
                break;
            }
            sndPlaySe(&g_sndMan, 4);
        }
        break;
    }
    case 18: {
        if (++self->m_timer < 8) {
            break;
        }
        self->m_subStep = 15;
        self->m_mode = 0;
        if (self->m_streamId >= 0) {
            SndMan *sound = &g_sndMan;
            sndStopKinds(sound, 1);
            self->m_streamId = -1;
            sndStartFadeIn(sound, 2);
        }
        self->m_cursor[menu] = 0;
        MnuRpk *rpk = &self->m_rpk;
        self->m_timer = 0;
        rpk->m_sprTbl[6].m_vis10 = 0;
        rpk->m_sprTbl[7].m_vis10 = 0;
        rpk->m_sprTbl[8].m_vis10 = 0;
        rpk->m_sprTbl[9].m_vis10 = 0;
        rpk->m_sprTbl[10].m_vis10 = 0;
        rpk->m_sprTbl[11].m_vis10 = 0;
        changed = 1;
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        break;
    }
    case 28:
        self->m_subStep = 29;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        break;
    case 29: {
        int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
        if (ready == 1) {
            if (self->m_cursor[menu] == ready) {
                if (self->m_streamId >= 0) {
                    sndStopKinds(&g_sndMan, 1);
                    self->m_streamId = -1;
                }
                sndStartFadeIn(&g_sndMan, 2);
            }
            MnuRpk *rpk = &self->m_rpk;
            result = 1;
            rpk->m_sprTbl[7].m_vis10 = 0;
            rpk->m_sprTbl[9].m_vis10 = 0;
            rpk->m_sprTbl[10].m_vis10 = 0;
            rpk->m_sprTbl[11].m_vis10 = 0;
            self->m_subStep = 0;
        }
        break;
    }
    case 31: {
        MnuRpk *rpk = &self->m_rpk;
        sprFadeOut(rpk, 9, 0x1E);
        sprFadeOut(rpk, 0xA, 5);
        sprFadeOut(rpk, 0xB, 5);
        self->m_timer = 0;
        self->m_subStep = 32;
        break;
    }
    case 32:
        if (++self->m_timer >= 31) {
            self->m_subStep = 33;
        }
        break;
    case 33:
        self->m_subStep = 0;
        result = 1;
        break;
    default:
        break;
    }

    if (changed && (changed & 7)) {
        bool update = (changed & 1) != 0;
        if (update) {
            MnuRpk *rpk = &self->m_rpk;
            int sprite = previous + 9;
            sprSetTrackNo(rpk, sprite, 0);
            rpk->setSprVis0C(sprite, 1);
            sprSetTrackNo(rpk, self->m_cursor[menu] + 9, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 9, 1);
        }
    }
    return result;
}

extern "C" void gamSet(GamMan *, int, void *);
extern "C" int mnuTitleRunLevel(MnuTitle *self, const BedPad *pad)
{
    int changed = 0;
    int previous = 0;
    int menu = 8;
    int result = 0;
    switch (self->m_subStep) {
    case 0: {
        int count = 3;
        int step = 15;
        changed = 1;
        int *from = g_sprClearWhiteRgba;
        int *to = g_sprOpaqueWhiteRgba;
        MnuRpk *rpk = &self->m_rpk;
        self->m_max[menu] = count;
        self->m_subStep = step;
        self->m_cursor[menu] = 0;
        sprFadeInWithTrack(rpk, 0xC, 1, 0xF, 0, -1, from, to);
        sprFadeInWithTrack(rpk, 0xD, 1, 0xF, 0, -1, from, to);
        sprFadeInWithTrack(rpk, 0xE, 1, 0xF, 0, -1, from, to);
        break;
    }
    case 15: {
        previous = self->m_cursor[menu];
        if ((pad->m_dpadRepeat & 0x10) && previous > 0) {
            self->m_cursor[menu] = previous - 1;
            changed = 1;
            sndPlaySe(&g_sndMan, 1);
        }
        if ((pad->m_dpadRepeat & 0x40) && self->m_cursor[menu] < self->m_max[menu] - 1) {
            self->m_cursor[menu]++;
            changed |= 1;
            sndPlaySe(&g_sndMan, 1);
        }
        int close = 1;
        if (!(g_magGameBits->m_flags & 0x80)) {
            self->m_nextMode = close;
            self->m_subStep = 28;
        }
        unsigned int buttons = pad->m_trigger;
        if ((buttons >> 14) & 1) {
            int index = self->m_cursor[menu];
            int selection = close;
            changed |= 2;
            switch (index) {
            case 0:
                selection = 0;
                break;
            case 1:
                selection = index;
                break;
            case 2:
                selection = index;
                break;
            }
            gamSet(&g_gamMan, 28, &selection);
            self->m_subStep = 28;
            sndPlaySe(&g_sndMan, 4);
        }
        buttons = pad->m_trigger;
        if ((buttons >> 13) & 1) {
            self->m_subStep = 30;
            changed |= 2;
            sndPlaySe(&g_sndMan, 2);
        }
        break;
    }
    case 28:
        self->m_subStep = 29;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        break;
    case 29: {
        int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
        if (ready == 1) {
            result = 1;
            self->m_rpk.m_sprTbl[7].m_vis10 = 0;
            self->m_subStep = 0;
        }
        break;
    }
    case 30: {
        MnuRpk *rpk = &self->m_rpk;
        self->m_subStep = 31;
        sprFadeOut(rpk, 0xC, 0xF);
        sprFadeOut(rpk, 0xD, 0xF);
        sprFadeOut(rpk, 0xE, 0xF);
        self->m_timer = 0;
        break;
    }
    case 31:
        if (++self->m_timer >= 16) {
            self->m_subStep = 32;
        }
        break;
    case 32:
        result = 2;
        self->m_subStep = result;
        break;
    default:
        break;
    }

    if (changed && (changed & 7)) {
        int dirty1 = changed & 1;
        if (dirty1) {
            int sprite = previous + 0xC;
            MnuRpk *rpk = &self->m_rpk;
            sprSetTrackNo(rpk, sprite, 0);
            rpk->setSprVis0C(sprite, 1);
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0xC, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0xC, 1);
        }
    }
    return result;
}

extern "C" int mnuTitleRunCard(MnuTitle *self, const BedPad *pad)
{
    int result = 0;
    switch (self->m_subStep) {
    case 0: {
        self->m_cursor[2] = 0;
        MnuRpk *rpk = &self->m_rpk;
        rpk->m_sprTbl[6].m_vis10 = 0;
        rpk->m_sprTbl[8].m_vis10 = 0;
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        mnuMcdInit(&self->m_mcd, 0);
        self->m_timer = 0;
        self->m_subStep = 1;
        // fall through
    }
    case 1:
        mnuMcdStep(&self->m_mcd, pad);
        if (mnuMcdRequestCommand(&self->m_mcd, 0) != 1) {
            return 0;
        }
        self->m_subStep = 2;
        break;
    case 2:
        if (mnuMcdStep(&self->m_mcd, pad) != 1) {
            return 0;
        }
        self->m_subStep = 3;
        break;
    case 3:
        mnuMcdTerm(&self->m_mcd);
        self->m_subStep = 4;
        self->m_logoIdx = 0;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        return 0;
    case 4: {
        int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
        if (ready == 1) {
            MnuRpk *rpk = &self->m_rpk;
            rpk->m_sprTbl[6].m_vis10 = ready;
            rpk->m_sprTbl[8].m_vis10 = ready;
            requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
            self->m_subStep = 15;
            break;
        }
        return 0;
    }
    case 15: {
        unsigned int buttons = pad->m_repeat;
        if (((buttons >> 11) & 1) &&
            s2dIsMovieOver((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man) == -1) {
            ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->playMovie("test000.pss");
            int rate = 1;
            int *vsyncRate = &MagSystem::m_v_rate;
            *vsyncRate = rate;
        }
        buttons = pad->m_repeat;
        if (((buttons >> 9) & 1) &&
            s2dIsMovieOver((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man) == 0) {
            ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->startMovie();
        }
        if (s2dIsMovieOver((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man) == 1) {
            ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->closeMovie();
            int rate = 2;
            int *vsyncRate = &MagSystem::m_v_rate;
            *vsyncRate = rate;
        }
        buttons = pad->m_trigger;
        if ((buttons >> 3) & 1) {
            self->m_subStep = 28;
            sprSetTrackNo(&self->m_rpk, 8, 2);
            sndPlaySe(&g_sndMan, 4);
            requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
            self->m_timer = 0;
        }
        break;
    }
    case 28: {
        bool ready = !(getFadeState(&((MagSystem *)self->m_sys)->m_scene) < 5);
        if (ready == true) {
            self->m_nextMode = ready;
            result = 1;
            self->m_subStep = 0;
        }
        return result;
    }
    default:
        break;
    }
    return 0;
}

extern "C" int mnuTitleRunLoad(MnuTitle *title, const BedPad *pad)
{
    register MnuTitle *self PS2_REG("$16") = title;
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_cursor[3] = 0;
        self->m_timer = 0;
        mnuSvldInit((MnuSvld *)&self->m_svld, self->m_param);
        self->m_subStep = 1;
    case 1:
        self->m_subStep = 0xF;
        break;
    case 0xF: {
        MnuSvld *svld = &self->m_svld;
        if (mnuSvldStep((MnuSvld *)svld, (const BedPad *)pad) != 0) {
            ret = (svld->m_result == 0) ? 1 : 2;
            mnuSvldTerm((MnuSvld *)svld);
            self->m_subStep = 0;
        }
        break;
    }
    }
    return ret;
}

extern "C" int mnuTitleRunOpt(MnuTitle *self, const BedPad *pad)
{
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_cursor[4] = 0;
        self->m_timer = 0;
        mnuOptInit((MnuOpt *)&self->m_opt, self->m_param);
        self->m_subStep = 1;
    case 1:
        self->m_subStep = 0xF;
        break;
    case 0xF: {
        MnuOpt *opt = &self->m_opt;
        if (mnuOptStep((MnuOpt *)opt, (const BedPad *)pad) != 0) {
            ret = 1;
            mnuOptTerm((MnuOpt *)opt);
            self->m_subStep = 0;
        }
        break;
    }
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9BE8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9C40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9C58);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9C70);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9C88);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9CA0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9CB8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9CD0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9D28);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9D40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9D58);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9D70);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9D88);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9DA0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9DF8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9E10);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9E28);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9E40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9E58);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9E70);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9EC8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9EE0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9EF8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9F10);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9F28);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9F40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9F98);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9FB0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9FC8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9FE0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002F9FF8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA010);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA068);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA080);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA098);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA0B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA0C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA0E0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA138);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA150);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA168);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA180);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA198);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA1B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA1D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA1F0);

// Where the marker goes for each option and value.
extern int s_optMarkerPos[][2];

// One flag of the game's bitmap, by its number.
static inline int gameFlagOn(unsigned int no)
{
    int bit = *(g_magGameBits->m_words + (no >> 5)) & (1 << (no & 0x1F));
    return bit != 0;
}

// The movie pages of the title menu: up to seven entries each, which play a
// movie (action 0) or go to the previous (1) or next page (2).
struct MnuMovieSize {
    int m_width;
    int m_height;
};

struct MnuMoviePage {
    int m_count;
    const char *m_menuText;
    const char *m_files[7];
    int m_actions[7];
    MnuMovieSize m_sizes[7];
};

extern MnuMoviePage s_titleMoviePages[];
extern "C" int mnuSelectStep(MnuSub104 *, int);
extern "C" int mnuSelectOpen(MnuSub104 *);
extern "C" int mnuSelectClose(MnuSub104 *);
extern "C" int mnuSelectGetResult(MnuSub104 *);
extern "C" void mnuSelectEnd(MnuSub104 *);

extern "C" int mnuTitleRunMovies(MnuTitle *self, const BedPad *pad)
{
    int result = 0;
    int page = 5;
    switch (self->m_subStep) {
    case 0:
        self->m_cursor[5] = 0;
        self->m_cursor[6] = 0;
        self->m_timer = 0;
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 7, 7, 0);
        self->m_subStep = 1;
        // fall through
    case 1: {
        MnuSub104 *list = &self->m_sub4C68;
        mnuSelectOpen(list);
        int mask = 0;
        for (int i = 0; i < s_titleMoviePages[self->m_cursor[page]].m_count; i++) {
            mask |= 1 << i;
        }
        const char *text = s_titleMoviePages[self->m_cursor[5]].m_menuText;
        list->m_winX = 0x40;
        list->m_winY = 0x40;
        list->m_winZ = 0x7D0;
        mnuSelectSetText(list, text, mask);
        list->m_cursor[0] = self->m_cursor[6];
        self->m_subStep = 15;
        break;
    }
    case 15: {
        MnuSub104 *list = &self->m_sub4C68;
        int &sel = self->m_cursor[6];
        mnuSelectStep(list, (int)pad);
        sel = mnuSelectGetResult(list);
        if (sel >= 0) {
            mnuSelectEnd(list);
            mnuSelectStep(list, (int)pad);
            mnuSelectClose(list);
            switch (s_titleMoviePages[self->m_cursor[page]].m_actions[sel]) {
            case 0: {
                RxMpegPlayer *player = &g_rxMpegPlayer;
                strcpy((char *)player->m_movieName, s_titleMoviePages[self->m_cursor[page]].m_files[sel]);
                self->m_subStep = 18;
                break;
            }
            case 1:
                if (self->m_cursor[page] >= 0) {
                    self->m_cursor[page]--;
                    sel = 0;
                    self->m_subStep = 1;
                }
                break;
            case 2:
                self->m_cursor[page]++;
                sel = 0;
                self->m_subStep = 1;
                break;
            }
        }
        if ((padTriggerU(pad) >> 13) & 1) {
            mnuSelectEnd(list);
            mnuSelectStep(list, (int)pad);
            mnuSelectClose(list);
            self->m_subStep = 28;
        }
        break;
    }
    case 18: {
        int &page = self->m_cursor[5];
        int &sel = self->m_cursor[6];
        movieInit(&g_rxMpegPlayer);
        ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->playMovie(s_titleMoviePages[page].m_files[sel]);
        if (s_titleMoviePages[page].m_sizes[sel].m_width >= 0x280) {
            ((MagSystem *)self->m_sys)->setDisplay384();
        }
        titleRate(1);
        ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->startMovie();
        self->m_subStep = 22;
        break;
    }
    case 22:
        if (s2dIsMovieOver((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man) == 1) {
            ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->closeMovie();
            if (s_titleMoviePages[self->m_cursor[5]].m_sizes[self->m_cursor[6]].m_width >= 0x280) {
                ((MagSystem *)self->m_sys)->setDisplay448();
            }
            titleRate(2);
            self->m_subStep = 1;
        }
        if ((padTriggerU(pad) >> 13) & 1) {
            ((S2dMan *)((MagSystem *)self->m_sys)->m_scene.m_s2d_man)->closeMovie();
            if (s_titleMoviePages[self->m_cursor[5]].m_sizes[self->m_cursor[6]].m_width >= 0x280) {
                ((MagSystem *)self->m_sys)->setDisplay448();
            }
            titleRate(2);
            self->m_subStep = 1;
        }
        break;
    case 28:
        result = 1;
        break;
    }
    return result;
}

extern "C" void mnuOptClear(MnuOpt *self)
{
    int i = 1;
    MnuMsgWin *win = self->m_msgWin;

    do {
        MnuMsgWin *cur = win;
        win += 1;
        msgWinCtor((MnuMsgWin *)cur);
        i -= 1;
    } while (i != -1);
    mnuRpkClear((MnuRpk *)&self->m_rpk);
    self->m_open = 0;
    mnuOptResetCursors((MnuOpt *)self);
    self->m_active = 0;
}


ObjAB4E0::~ObjAB4E0()
{
    mnuOptClose((MnuOpt *)this);
    if (m_10CC == 1) {
        mnuOptTerm((MnuOpt *)this);
    }
}

extern "C" void mnuOptInit(MnuOpt *self, int texInfo)
{
    mnuRpkInit((MnuRpk *)&self->m_rpk, 0x41);
    self->m_rpk.m_loader.m_texInfo = (DogTexInfo *)texInfo;
    mnuOptOpen((MnuOpt *)self);
    self->m_active = 1;
}


extern "C" void mnuOptTerm(MnuOpt *self)
{
    if (self->m_active != 0) {
        mnuRpkTerm((MnuRpk *)&self->m_rpk);
        MagSystem *sys = &g_magSystem;
        MagScene *scene = &sys->m_scene;
        sceneClearPage(scene, self->m_winId);
        sceneCloseWindow(scene, self->m_winId);
        msgWinCloseAll((MsgWin *)&self->m_msgWin[0]);
        mnuOptClose((MnuOpt *)self);
        self->m_active = 0;
    }
}

extern "C" int mnuOptIsActive(MnuOpt *self)
{
    return self->m_active;
}


extern "C" void func_001AB664(void) {
}

extern "C" int mnuOptStep(MnuOpt * self, const BedPad * pad)
{
    return mnuOptRun((MnuOpt *)self, (const BedPad *)pad);
}


extern "C" void mnuOptDraw(MnuOpt *self, int renderStage)
{
    MnuRpk *rpk = &self->m_rpk;

    self->m_renderCtx = renderStage;
    if (renderStage != 0) {
        rpk->m_renderCtx[0] = (I3dRenderStage *)renderStage;
        mnuRpkDraw((MnuRpk *)rpk);
    }
}


extern "C" int mnuOptOpen(MnuOpt *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_unk54 = 1;
    self->m_step0 = 0;
    self->m_mode = 0;
    self->m_subStep = 0;
    msgWinOpenAll((MsgWin *)&self->m_msgWin[0]);
    return 0;
}

extern "C" int mnuOptClose(MnuOpt *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    self->m_open = 0;
    return 0;
}

extern "C" int func_001AB710()
{
    return 0;
}


extern "C" int func_001AB718()
{
    return 0;
}


INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA280);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA290);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA2A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA2B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA2C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA2D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA2E8);

extern "C" int mnuOptRun(MnuOpt *self, const BedPad *pad)
{
    int result = 0;
    if (!self->m_open) {
        return -1;
    }

    switch (self->m_step0) {
    case 0: {
        register MagSystem *system PS2_REG("$16") = &g_magSystem;
        MagScene *scene = &system->m_scene;
        int window = sceneOpenWindow(scene, 0x200, 0xE0, 0, -1);
        self->m_winId = window;
        sceneClearPage(scene, window);
        system->setWindowRect(self->m_winId, 0xC0, 0x1A0, 0x8001, 0x200, 0xE0);
        sceneHideWindow(scene, self->m_winId, 0);
        const char *text = msgGetText(0x1C);
        msgWinShowText(&self->m_msgWin[0], self->m_winId, text, 0);
        self->m_step0 = 1;
        // fall through
    }
    case 1:
        sprTexStartLoad(&self->m_rpk.m_loader, s_optMenuRpkEntries, "data/mnurpk/mnuopt.rpk");
        self->m_step0 = 2;
        break;
    case 2:
        if (sprTexStep(&self->m_rpk.m_loader)) {
            self->m_step0 = 3;
        }
        break;
    case 3: {
        MnuRpk *rpk = &self->m_rpk;
        self->m_step0 = 4;
        mnuOptInitSprites(self);
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
        register MagSystem *system PS2_REG("$4") = &g_magSystem;
        register MagScene *scene PS2_REG("$4") = &system->m_scene;
        sceneFadeInWindow(scene, self->m_winId, 0xF, 0, 0x80);
        gamShowIcon(&g_gamMan, 4, 1, 0);
        gamSetIconPos(&g_gamMan, 4, 0x1A8, 0x19A);
        gamFadeInIcon(&g_gamMan, 4, 0xF);
        mnuKeepNoiseState(rpk);
        mnuSaveNoise(rpk);
        // fall through
    }
    case 4:
        if (self->m_mode == 0 && mnuOptRunMain(self, pad) == 1) {
            self->m_step0 = 6;
        }
        mnuOptStepSprites(self, pad);
        break;
    case 6: {
        register int next PS2_REG("$16") = 7;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
        register MagSystem *system PS2_REG("$4") = &g_magSystem;
        sceneFadeOutWindow(&system->m_scene, self->m_winId, 0xF, 0, 0x80);
        gamFadeOutIcon(&g_gamMan, 4, 0xF);
        self->m_step0 = next;
        // fall through
    }
    case 7: {
        int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
        if (ready == 1) {
            register MagSystem *system PS2_REG("$16") = &g_magSystem;
            MagScene *scene = &system->m_scene;
            self->m_rpk.m_active = 0;
            sceneClearPage(scene, self->m_winId);
            sceneCloseWindow(scene, self->m_winId);
            gamShowIcon(&g_gamMan, 4, 0, 0);
            self->m_step0 = 8;
        }
        break;
    }
    case 5:
    case 8:
    default:
        self->m_step0 = 0;
        self->m_subStep = 0;
        result = 1;
        mnuPutNoiseStateBack(&self->m_rpk);
        break;
    }
    return result;
}

extern "C" int mnuOptResetCursors(MnuOpt *self)
{
    for (int i = 0; i < 8; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 6;
    self->m_max[1] = 2;
    self->m_max[2] = 9;
    self->m_max[3] = 9;
    self->m_max[4] = 9;
    self->m_max[6] = 2;
    self->m_max[5] = 9;
    return 0;
}

extern "C" void mnuOptInitSprites(MnuOpt *self)
{
    int one = 1;
    int five = 5;
    MnuRpk *rpk = &self->m_rpk;
    self->m_sys = (int)MagSystem::m_current_system;
    rpk->m_tbl = &s_optMenuCells;
    mnuRpkInitSprites((MnuRpk *)rpk, (MnuRpkInitEnt *)&s_optMenuInitEnts);
    self->m_cursor[0] = 0;
    self->m_cursor[2] = five;
    self->m_cursor[3] = five;
    self->m_cursor[4] = five;
    self->m_cursor[5] = five;
    self->m_cursor[6] = 0;
    self->m_cursor[1] = 0;
    rpk->m_active = one;
}

extern "C" int mnuOptStepSprites(MnuOpt *self, const BedPad *)
{
    mnuRpkStep((MnuRpk *)&self->m_rpk);
    msgWinStepAll((MsgWin *)&self->m_msgWin[0]);
    return 0;
}


extern "C" void mnuOptShow(MnuOpt *self)
{
    int on[8];
    for (int i = 0; i < 8; i++) {
        on[i] = 0;
    }

    MnuRpk *rpk = &self->m_rpk;
    sprFadeInWithTrack(rpk, 0xe, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x13, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0xf, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x10, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x11, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x12, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x14, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x3d, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x3e, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(rpk, 0x3f, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);

    int *cursor = self->m_cursor;
    switch (cursor[0]) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[1];
        rpk->m_sprTbl[0x40].m_basePos[0] = s_optMarkerPos[cursor[0] * 2 + value][0];
        rpk->m_sprTbl[0x40].m_basePos[1] = s_optMarkerPos[cursor[0] * 2 + value][1];
        break;
    }
    case 5: {
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[6];
        rpk->m_sprTbl[0x40].m_basePos[0] = s_optMarkerPos[cursor[0] * 2 + value][0];
        rpk->m_sprTbl[0x40].m_basePos[1] = s_optMarkerPos[cursor[0] * 2 + value][1];
        break;
    }
    }
    switch (cursor[0]) {
    case 0:
    case 5:
        sprFadeInWithTrack(&self->m_rpk, 0x40, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        rpk->setSprVis10(0x40, 0);
        break;
    }

    MnuRpk *page = &self->m_rpk;
    sprFadeIn(page, 4, 0x32, 0x14, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x15, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x16, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x17, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x18, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x22, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x23, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x24, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x25, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x26, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x27, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x28, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x29, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x2a, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x19, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x1a, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x1b, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x1c, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x1d, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x1e, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x1f, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x20, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x21, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x2b, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x2c, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x2d, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x2e, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x2f, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x30, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x31, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x32, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x33, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x34, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x35, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x36, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x37, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x38, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x39, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x3a, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x3b, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
    sprFadeInWithTrack(page, 0x3c, 0x32, 0x14, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);

    on[cursor[0]] = 1;
    switch (cursor[1]) {
    case 0:
        sprFadeInWithTrack(page, 0x15, 0x32, 0x14, on[0], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        break;
    case 1:
        sprFadeInWithTrack(page, 0x16, 0x32, 0x14, on[0], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        break;
    }
    switch (cursor[6]) {
    case 0:
        sprFadeInWithTrack(&self->m_rpk, 0x17, 0x32, 0x14, on[5], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        break;
    case 1:
        sprFadeInWithTrack(&self->m_rpk, 0x18, 0x32, 0x14, on[5], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        break;
    }
    sprFadeInWithTrack(&self->m_rpk, cursor[2] + 0x22, 0x32, 0x14, on[1], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(&self->m_rpk, cursor[3] + 0x19, 0x32, 0x14, on[2], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(&self->m_rpk, cursor[4] + 0x2B, 0x32, 0x14, on[3], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    sprFadeInWithTrack(&self->m_rpk, cursor[5] + 0x34, 0x32, 0x14, on[4], -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
}

extern "C" void mnuRestoreNoise(MnuRpk *);

extern "C" int mnuOptRunMain(MnuOpt *self, const BedPad *pad)
{
    int result = 0;
    int changed = 0;
    int three = 3;
    int four = 4;
    int *cursor;
    int old;
    // A dead test: it only leaves its two constants in registers.
    if (self->m_subStep == three || self->m_subStep == four) {
    }
    switch (self->m_subStep) {
    case 0:
        gamQuery(&g_gamMan, 0x15, (int *)&self->m_config);
        self->m_unk10D4 = -1;
        self->m_subStep = 1;
        self->m_unk10D0 = 0;
        self->m_vibPrimed = 0;
        self->m_exitDone = 0;
        self->m_cursor[1] = self->m_config[0];
        self->m_cursor[2] = self->m_config[7];
        self->m_cursor[3] = self->m_config[6];
        self->m_cursor[4] = self->m_config[4];
        self->m_cursor[5] = self->m_config[3];
        self->m_cursor[6] = self->m_config[1] == 0;
        mnuOptShow(self);
        self->m_frames = 0;
        // fall through
    case 1: {
        int &frames = self->m_frames;
        if (frames++ <= 70) {
            goto done;
        }
        self->m_subStep = 3;
        break;
    }
    case 3:
        break;
    case 4:
        if (self->m_exitDone == 1) {
            result = 1;
        } else {
            int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
            if (ready == 1) {
                result = self->m_exitDone;
            }
        }
        return result;
    }

    cursor = self->m_cursor;
    old = cursor[0];
    if (pad->m_dpadRepeat & 0x10) {
        g_gamMan.setSysFlg2(0x400);
        if (cursor[0] > 0) {
            sndPlaySe(&g_sndMan, 1);
            changed |= 1;
            cursor[0]--;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        g_gamMan.setSysFlg2(0x400);
        int *cursor = self->m_cursor;
        if (cursor[0] < cursor[8] - 1) {
            sndPlaySe(&g_sndMan, 1);
            changed |= 1;
            cursor[0]++;
        }
    }
    if (pad->m_dpadRepeat & 0x80) {
        g_gamMan.setSysFlg2(0x400);
        int *cursor = self->m_cursor;
        switch (cursor[0]) {
        case 0: {
            int &value = cursor[1];
            if (value == 1) {
                value = 0;
                changed |= 2;
                self->m_config[0] = 0;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 1: {
            int &value = cursor[2];
            if (value > 0) {
                value--;
                changed |= 2;
                self->m_config[7]--;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 2: {
            int &value = cursor[3];
            if (value > 0) {
                value--;
                changed |= 2;
                self->m_config[6]--;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 3: {
            int &value = cursor[4];
            if (value > 0) {
                value--;
                changed |= 2;
                self->m_config[4]--;
                gamApplySetting(&g_gamMan, 0, self->m_config[4]);
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 4: {
            int &value = cursor[5];
            if (value > 0) {
                value--;
                changed |= 2;
                self->m_config[3]--;
                gamApplySetting(&g_gamMan, 1, self->m_config[3]);
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 5: {
            int &value = cursor[6];
            if (value == 1) {
                value = 0;
                changed |= 2;
                self->m_config[1] = 0;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        }
    }
    if (pad->m_dpadRepeat & 0x20) {
        g_gamMan.setSysFlg2(0x400);
        int *cursor = self->m_cursor;
        switch (cursor[0]) {
        case 0: {
            int &value = cursor[1];
            if (value == 0) {
                value = 1;
                changed |= 2;
                self->m_config[0] = 1;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 5: {
            int &value = cursor[6];
            if (value == 0) {
                value = 1;
                changed |= 2;
                self->m_config[1] = 1;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 1: {
            int &value = cursor[2];
            if (value < 8) {
                value++;
                changed |= 2;
                self->m_config[7]++;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 2: {
            int &value = cursor[3];
            if (value < 8) {
                value++;
                changed |= 2;
                self->m_config[6]++;
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 3: {
            int &value = cursor[4];
            if (value < 8) {
                value++;
                changed |= 2;
                self->m_config[4]++;
                gamApplySetting(&g_gamMan, 0, self->m_config[4]);
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        case 4: {
            int &value = cursor[5];
            if (value < 8) {
                value++;
                changed |= 2;
                self->m_config[3]++;
                gamApplySetting(&g_gamMan, 1, self->m_config[3]);
                sndPlaySe(&g_sndMan, 1);
            }
            break;
        }
        }
    }
    if ((padTriggerU(pad) >> 13) & 1) {
        if (g_gamMan.chkSysFlg2(0x400)) {
            gamApplySetting(&g_gamMan, 2, self->m_config[7]);
            gamApplySetting(&g_gamMan, 3, self->m_config[6]);
            gamApplySetting(&g_gamMan, 0, self->m_config[4]);
            gamApplySetting(&g_gamMan, 1, self->m_config[3]);
            gamApplySetting(&g_gamMan, 7, self->m_config[1]);
        }
        sndPlaySe(&g_sndMan, 2);
        self->m_exitDone = 1;
        self->m_subStep = 4;
        mnuSaveNoise(&self->m_rpk);
    }

    if (changed == 0 || (changed & 7) == 0) {
        goto done;
    }
    if (changed & 1) {
        switch (old) {
        case 0:
            itemSprFrame(&self->m_rpk, 0x15, 0);
            itemSprFrame(&self->m_rpk, 0x16, 0);
            break;
        case 5:
            itemSprFrame(&self->m_rpk, 0x17, 0);
            itemSprFrame(&self->m_rpk, 0x18, 0);
            break;
        case 1:
            for (int i = 0; i < 9; i++) {
                itemSprFrame(&self->m_rpk, i + 0x22, 0);
            }
            break;
        case 2:
            for (int i = 0; i < 9; i++) {
                itemSprFrame(&self->m_rpk, i + 0x19, 0);
            }
            break;
        case 3:
            for (int i = 0; i < 9; i++) {
                itemSprFrame(&self->m_rpk, i + 0x2B, 0);
            }
            break;
        case 4:
            for (int i = 0; i < 9; i++) {
                itemSprFrame(&self->m_rpk, i + 0x34, 0);
            }
            break;
        }
        int next = changed | 2;
        if (self->m_cursor[0] == 4) {
            mnuRestoreNoise(&self->m_rpk);
        } else {
            mnuSaveNoise(&self->m_rpk);
        }
        changed = next;
    }
    if (!(changed & 2)) {
        goto done;
    }

    {
    int *cursor = self->m_cursor;
    switch (cursor[0]) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[1];
        rpk->m_sprTbl[0x40].m_basePos[0] = s_optMarkerPos[cursor[0] * 2 + value][0];
        rpk->m_sprTbl[0x40].m_basePos[1] = s_optMarkerPos[cursor[0] * 2 + value][1];
        break;
    }
    case 5: {
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[6];
        rpk->m_sprTbl[0x40].m_basePos[0] = s_optMarkerPos[cursor[0] * 2 + value][0];
        rpk->m_sprTbl[0x40].m_basePos[1] = s_optMarkerPos[cursor[0] * 2 + value][1];
        break;
    }
    }
    switch (cursor[0]) {
    case 0:
    case 5: {
        MnuRpk *rpk = &self->m_rpk;
        rpk->setSprVis10(0x40, 1);
        itemSprFrame(rpk, 0x40, 1);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
        self->m_rpk.setSprVis10(0x40, 0);
        break;
    }

    switch (cursor[0]) {
    case 0:
        switch (cursor[1]) {
        case 0: {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, 0x15, 1);
            itemSprFrame(rpk, 0x16, 0);
            itemSprRgba(rpk, 0x15, 0x80, 0x80, 0x80, 0x80);
            itemSprRgba(rpk, 0x16, 0x80, 0x80, 0x80, 0x28);
            break;
        }
        case 1: {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, 0x15, 0);
            itemSprFrame(rpk, 0x16, 1);
            itemSprRgba(rpk, 0x15, 0x80, 0x80, 0x80, 0x28);
            itemSprRgba(rpk, 0x16, 0x80, 0x80, 0x80, 0x80);
            break;
        }
        }
        gamApplySetting(&g_gamMan, 6, self->m_config[0]);
        break;
    case 5:
        switch (cursor[6]) {
        case 0: {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, 0x17, 1);
            itemSprFrame(rpk, 0x18, 0);
            itemSprRgba(rpk, 0x17, 0x80, 0x80, 0x80, 0x80);
            itemSprRgba(rpk, 0x18, 0x80, 0x80, 0x80, 0x28);
            self->m_unk10D0 = 15;
            gamApplySetting(&g_gamMan, 7, 1);
            if (self->m_vibPrimed == 0) {
                self->m_vibPrimed = 0;
            } else {
                ((MagSystem *)self->m_sys)->m_vibrate = 1;
                ((MagSystem *)self->m_sys)->vibrate(15);
            }
            break;
        }
        case 1: {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, 0x17, 0);
            itemSprFrame(rpk, 0x18, 1);
            itemSprRgba(rpk, 0x17, 0x80, 0x80, 0x80, 0x28);
            itemSprRgba(rpk, 0x18, 0x80, 0x80, 0x80, 0x80);
            self->m_unk10D0 = 0;
            gamApplySetting(&g_gamMan, 7, 0);
            ((MagSystem *)self->m_sys)->m_vibrate = 0;
            self->m_vibPrimed = 1;
            break;
        }
        }
        break;
    case 1: {
        for (int i = 0; i < 9; i++) {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, i + 0x22, 0);
            itemSprRgba(rpk, i + 0x22, 0x80, 0x80, 0x80, 0x28);
        }
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[2];
        sprSetTrackNo(rpk, value + 0x22, 1);
        rpk->setSprVis0C(value + 0x22, 1);
        itemSprRgba(rpk, value + 0x22, 0x80, 0x80, 0x80, 0x80);
        gamApplySetting(&g_gamMan, 2, self->m_config[7]);
        break;
    }
    case 2: {
        for (int i = 0; i < 9; i++) {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, i + 0x19, 0);
            itemSprRgba(rpk, i + 0x19, 0x80, 0x80, 0x80, 0x28);
        }
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[3];
        sprSetTrackNo(rpk, value + 0x19, 1);
        rpk->setSprVis0C(value + 0x19, 1);
        itemSprRgba(rpk, value + 0x19, 0x80, 0x80, 0x80, 0x80);
        gamApplySetting(&g_gamMan, 3, self->m_config[6]);
        break;
    }
    case 3: {
        for (int i = 0; i < 9; i++) {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, i + 0x2B, 0);
            itemSprRgba(rpk, i + 0x2B, 0x80, 0x80, 0x80, 0x28);
        }
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[4];
        sprSetTrackNo(rpk, value + 0x2B, 1);
        rpk->setSprVis0C(value + 0x2B, 1);
        itemSprRgba(rpk, value + 0x2B, 0x80, 0x80, 0x80, 0x80);
        break;
    }
    case 4: {
        for (int i = 0; i < 9; i++) {
            MnuRpk *rpk = &self->m_rpk;
            itemSprFrame(rpk, i + 0x34, 0);
            itemSprRgba(rpk, i + 0x34, 0x80, 0x80, 0x80, 0x28);
        }
        MnuRpk *rpk = &self->m_rpk;
        int &value = cursor[5];
        sprSetTrackNo(rpk, value + 0x34, 1);
        rpk->setSprVis0C(value + 0x34, 1);
        itemSprRgba(rpk, value + 0x34, 0x80, 0x80, 0x80, 0x80);
        break;
    }
    }
    }
done:
    return 0;
}

extern "C" void mnuBoardClear(MnuBoard *self)
{
    int i = 1;
    MnuMsgWin *win = self->m_msgWin;

    do {
        MnuMsgWin *cur = win;
        win += 1;
        msgWinCtor((MnuMsgWin *)cur);
        i -= 1;
    } while (i != -1);
    mnuRpkClear((MnuRpk *)&self->m_rpk);
    self->m_open = 0;
    self->m_boardId = 0x40001;
    mnuBoardResetCursors((MnuBoard *)self);
    self->m_active = 0;
}


ObjAD72C::~ObjAD72C()
{
    mnuBoardClose((MnuBoard *)this);
    if (m_10B4 == 1) {
        mnuBoardTerm((MnuBoard *)this);
    }
    mnuRpkDtor((MnuRpk *)(&((MnuBoard *)this)->m_rpk), 2);
}

extern "C" const char *mnuBoardGetFile(int boardId)
{
    for (int i = 0; s_boardFileTable[i].m_key != -1; i++) {
        if (boardId == s_boardFileTable[i].m_key) {
            return s_boardFileTable[i].m_val;
        }
    }
    return 0;
}

extern "C" void mnuBoardInit(MnuBoard *self, int texInfo)
{
    mnuRpkInit((MnuRpk *)&self->m_rpk, 3);
    self->m_rpk.m_loader.m_texInfo = (DogTexInfo *)texInfo;
    mnuBoardOpen((MnuBoard *)self);
    self->m_active = 1;
}


extern "C" void mnuBoardTerm(MnuBoard *self)
{
    if (self->m_active != 0) {
        if (self->m_skipClose == 0) {
            mnuRpkTerm((MnuRpk *)&self->m_rpk);
        }
        mnuBoardClose((MnuBoard *)self);
        self->m_active = 0;
    }
}


extern "C" int mnuBoardIsActive(MnuBoard *self)
{
    return self->m_active;
}


extern "C" void func_001AD8C4(void) {
}

extern "C" int mnuBoardStep(MnuBoard * self, const BedPad * pad)
{
    return mnuBoardRun((MnuBoard *)self, (const BedPad *)pad);
}


extern "C" void mnuBoardDraw(MnuBoard *self, int renderStage)
{
    MnuRpk *rpk = &self->m_rpk;

    self->m_renderCtx = renderStage;
    if (renderStage != 0) {
        rpk->m_renderCtx[0] = (I3dRenderStage *)renderStage;
        mnuRpkDraw((MnuRpk *)rpk);
    }
}


extern "C" int mnuBoardOpen(MnuBoard *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step0 = 0;
    self->m_mode = 0;
    self->m_subStep = 0;
    self->m_unk7A0 = 2;
    return 0;
}

extern "C" int mnuBoardClose(MnuBoard *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    self->m_open = 0;
    return 0;
}

extern "C" int func_001AD95C()
{
    return 0;
}


extern "C" int func_001AD964()
{
    return 0;
}


INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA3C0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA3D0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA3D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA3E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA3F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA3F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA408);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA410);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA418);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA420);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA428);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA438);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA448);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA458);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA460);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA470);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA478);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA480);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA488);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA490);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA498);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA4F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA500);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA510);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA520);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA530);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA540);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA548);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA550);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA558);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA560);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA568);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA570);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA580);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA590);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5C0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5D0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5E0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA5F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA608);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA618);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA628);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA638);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA648);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA658);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA668);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA678);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA688);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA690);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6C0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6D0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6E0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA6F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA700);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA708);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA710);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA718);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA720);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA728);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA730);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA738);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA740);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA748);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA750);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA758);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA760);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA768);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA770);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA778);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA780);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA788);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA790);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA798);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7C0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7D0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7E0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA7F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA800);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA808);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA810);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA818);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA820);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA828);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA830);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA838);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA840);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA848);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA850);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA858);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA860);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA868);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA870);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA878);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA880);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA888);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA890);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA898);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8C0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8D0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8E0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA8F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA900);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA908);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA910);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA918);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA920);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA928);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA930);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA938);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA940);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA948);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA950);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA958);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA960);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA968);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA970);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA978);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA980);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA988);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA990);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA998);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9B0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9B8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9C0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9C8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9D0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9D8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9E0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9E8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9F0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FA9F8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA00);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA08);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA10);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA18);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA20);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA28);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA30);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA38);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA48);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA50);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA58);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA60);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA68);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA70);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA78);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA80);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA88);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA90);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAA98);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAA0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAA8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAB0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAB8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAC0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAC8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAD0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAD8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAE0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAE8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAF0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAAF8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB00);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB08);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB10);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB18);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB20);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB28);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB30);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB38);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB48);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB50);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB58);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB60);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB68);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB70);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB78);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB80);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB88);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB90);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAB98);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABA0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABA8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABB0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABB8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABC0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABC8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABD0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABD8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABE0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABE8);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FABF0);

extern "C" int mnuBoardRun(MnuBoard *board, const BedPad *input)
{
    register MnuBoard *self PS2_REG("$18") = board;
    register const BedPad *pad PS2_REG("$17") = input;
    int result = 0;
    if (!self->m_open) {
        return -1;
    }

    switch (self->m_step0) {
    case 0:
        self->m_skipClose = 0;
        self->m_step0 = 1;
        // fall through
    case 1: {
        register const char *suffix PS2_REG("$16") = ".tm2";
        register char *filename PS2_REG("$17") = s_boardTexPath;
        self->m_skipClose = 0;
        self->m_step0 = 2;
        strcpy(filename, mnuBoardGetFile(self->m_boardId));
        strcpy(strlen(filename) + filename, suffix);
        sprTexStartLoadMode(&self->m_rpk.m_loader, s_boardRpkEntries, "data/mnurpk/mnuboard.rpk", 1);
        break;
    }
    case 2:
        if (sprTexStep(&self->m_rpk.m_loader)) {
            self->m_step0 = 3;
        }
        break;
    case 3: {
        MnuRpk *rpk = &self->m_rpk;
        mnuBoardInitSprites(self);
        self->m_step0 = 4;
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, g_gamSysWork->m_fadeInOpt, 7, 0);
        mnuKeepNoiseState(rpk);
        mnuSaveNoise(rpk);
        break;
    }
    case 4: {
        int mode = self->m_mode;
        int advance;
        int second;
        switch (mode) {
        case 0: {
            int step = mnuBoardWaitFlag(self, pad);
            if (step) {
                if (step == 1) {
                    advance = 6;
                    goto close;
                }
                goto update;
            }
            break;
        }
        case 1:
            second = mnuBoardWaitPad(self, pad);
            if (second) {
                if (second == mode) {
                    advance = 6;
close:
                    self->m_step0 = advance;
                }
            }
            break;
        }
update:
        mnuBoardStepSprites(self, pad);
        break;
    }
    case 6: {
        register int next PS2_REG("$16") = 7;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, g_gamSysWork->m_fadeOutOpt, next, 0);
        self->m_step0 = next;
        break;
    }
    case 7: {
        bool ready = !(getFadeState(&((MagSystem *)self->m_sys)->m_scene) < 5);
        if (ready == true) {
            self->m_rpk.m_active = 0;
            self->m_step0 = 8;
        }
        break;
    }
    case 5:
    case 8:
    default:
        int *flags = &g_magGameBits->m_flags;
        result = 1;
        *flags &= ~0x40000000;
        mnuPutNoiseStateBack(&self->m_rpk);
        self->m_step0 = 0;
        self->m_subStep = 0;
        break;
    }
    return result;
}

extern "C" int mnuBoardResetCursors(MnuBoard *self)
{
    for (int i = 0; i < 2; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max0 = 1;
    return 0;
}

extern "C" void mnuBoardInitSprites(MnuBoard *self)
{
    MnuRpk *rpk = &self->m_rpk;

    self->m_sys = (int)MagSystem::m_current_system;
    rpk->m_tbl = &s_boardCells;
    mnuRpkInitSprites((MnuRpk *)rpk, (MnuRpkInitEnt *)&s_boardInitEnts);
    self->m_cursor[0] = 0;
    rpk->m_active = 1;
}

extern "C" int mnuBoardStepSprites(MnuBoard *self, const BedPad *)
{
    int *flags;
    bool ok;

    mnuRpkStep((MnuRpk *)&self->m_rpk);
    ok = !(getFadeState(&((MagSystem *)self->m_sys)->m_scene) < 5);
    if (ok == 1) {
        flags = &g_magGameBits->m_flags;
        *flags = *flags | 0x40000000;
    }
    return 0;
}

extern "C" int mnuBoardWaitFlag(MnuBoard *self, const BedPad *)
{
    int ret = 0;
    const char *words;
    MagGameFlags **flags;
    register int offset PS2_REG("$3");
    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 1;
        self->m_waitDone = 0;
        // fall through
    case 1:
        self->m_subStep = 3;
        do {
            flags = &g_magGameBits;
        } while (0);
        offset = 4;
        words = (const char *)(*flags)->m_words;
        break;
    case 4: {
        if (self->m_waitDone) {
            int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
            if (ready == 1) {
                self->m_subStep = 0;
                ret = self->m_waitDone;
            }
        } else {
            int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
            if (ready == 1) {
                self->m_subStep = 0;
                ret = self->m_waitDone;
            }
        }
        return ret;
    }
    case 3:
    default:
        do {
            flags = &g_magGameBits;
        } while (0);
        offset = 4;
        words = (const char *)(*flags)->m_words;
        break;
    }
    int word = *(const int *)(words + offset);
    int bit = word & 0x80;
    int on = bit != 0;
    if (on != 1) {
        self->m_waitDone = 1;
        self->m_subStep = offset;
        sndPlaySe(&g_sndMan, 4);
    }
    return 0;
}

extern "C" int mnuBoardWaitPad(MnuBoard *self, const BedPad *pad)
{
    int ret = 0;
    int step = 1;
    switch (self->m_subStep) {
    case 0:
        self->m_subStep = step;
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
    case 1:
        self->m_subStep = 3;
        break;
    case 4: {
        bool ok = !(getFadeState(&((MagSystem *)self->m_sys)->m_scene) < 5);
        if (ok == 1) {
            ret = 1;
            requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
        }
        return ret;
    }
    case 3:
    default:
        break;
    }
    if ((padTriggerU(pad) >> BEDPAD_BIT_CIRCLE) & 1) {
        step = 4;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
        self->m_subStep = step;
    }
    return 0;
}






extern "C" void mnuMovieClear(MnuMovie *self)
{
    mnuRpkClear((MnuRpk *)&self->m_rpk);
    self->m_open = 0;
    mnuMovieResetCursors((MnuMovie *)self);
    self->m_active = 0;
}


extern "C" void mnuMovieDtor(MnuMovie *self, int flags)
{
    mnuMovieClose((MnuMovie *)self);
    if (self->m_active == 1) {
        mnuMovieTerm((MnuMovie *)self);
    }
    mnuRpkDtor((MnuRpk *)&self->m_rpk, 2);
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void mnuMovieInit(MnuMovie *self)
{
    mnuMovieOpen((MnuMovie *)self);
    func_001AE024((MnuMovie *)self);
    self->m_active = 1;
}


extern "C" void mnuMovieTerm(MnuMovie *self)
{
    if (self->m_active != 0) {
        mnuMovieClose((MnuMovie *)self);
        self->m_active = 0;
    }
}


extern "C" int mnuMovieIsActive(MnuMovie *self)
{
    return self->m_active;
}


extern "C" void func_001AE024(MnuMovie *) {
}

extern "C" int mnuMovieStep(MnuMovie * self, const BedPad * pad)
{
    return mnuMovieRun((MnuMovie *)self, (const BedPad *)pad);
}


extern "C" void mnuMovieDraw(MnuMovie *self, int renderStage)
{
    unsigned long long *pkt;
    unsigned long long pos0;
    unsigned long long pos1;
    unsigned long long rgba;

    self->m_renderCtx = renderStage;
    if (renderStage != 0) {
        RxMpegPlayer *player = &g_rxMpegPlayer;
        if (player->m_playing == 1) {
            movieDraw(player, (I3dRenderStage *)renderStage);
        }
        pkt = i3dPackGsRegWrite(i3dRenderStageOpenFrontPacket((I3dRenderStage *)renderStage), 0x42, 0x44);
        pos0 = i3dPackXyzWord(0x7000, 0x7200, 0x80000);
        pos1 = i3dPackXyzWord(0x9000, 0x7600, 0x80000);
        rgba = i3dPackRgbaqWord(0, 0, 0, 0x80, 1.0f);
        pkt = i3dPackSpriteFlatRaw(pkt, pos0, pos1, rgba);
        pos0 = i3dPackXyzWord(0x7000, 0x8A00, 0x80000);
        pos1 = i3dPackXyzWord(0x9000, 0x8E00, 0x80000);
        rgba = i3dPackRgbaqWord(0, 0, 0, 0x80, 1.0f);
        i3dRenderStageCloseFrontPacket((I3dRenderStage *)renderStage, i3dPackSpriteFlatRaw(pkt, pos0, pos1, rgba));
    }
}

extern "C" int mnuMovieOpen(MnuMovie *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step0 = 0;
    self->m_mode = 0;
    self->m_subStep = 0;
    self->m_unk50 = 2;
    return 0;
}

extern "C" int mnuMovieClose(MnuMovie *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    self->m_open = 0;
    return 0;
}

extern "C" int func_001AE1D8()
{
    return 0;
}


extern "C" int func_001AE1E0()
{
    return 0;
}


// The empty name starts on a 16-byte boundary after the board's jump table.
extern const char D_002FAC50[8] ALIGNED(16) = "";

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAC58);

extern "C" void mnuMovieInitSys(MnuMovie *);
extern "C" int func_001AE328(MnuMovie *, const BedPad *);
extern "C" int mnuMoviePlay(MnuMovie *, const BedPad *);
extern "C" int mnuMovieRun(MnuMovie *self, const BedPad *pad)
{
    int ret = 0;

    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step0) {
    case 0:
        self->m_step0 = 1;
    case 1:
        self->m_step0 = 2;
    case 2:
        self->m_step0 = 3;
        mnuMovieInitSys(self);
    case 3:
        self->m_step0 = 4;
    case 4:
        if (self->m_mode == 0) {
            int done = mnuMoviePlay(self, pad);
            if (done != 0) {
                if (done == 1) {
                    self->m_step0 = 6;
                }
            }
        }
        func_001AE328(self, pad);
        break;
    case 6:
        self->m_step0 = 7;
    case 5:
    case 7:
    default:
        self->m_step0 = 0;
        ret = 1;
        self->m_subStep = 0;
        break;
    }
    return ret;
}

extern "C" int mnuMovieResetCursors(MnuMovie *self)
{
    for (int i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 5;
    self->m_max[1] = 2;
    self->m_max[2] = 2;
    return 0;
}

extern "C" void mnuMovieInitSys(MnuMovie *self)
{
    self->m_sys = (int)MagSystem::m_current_system;
}

extern "C" int func_001AE328(MnuMovie *, const BedPad *)
{
    return 0;
}


extern "C" int mnuMoviePlay(MnuMovie *self, const BedPad *pad)
{
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_done = 0;
        self->m_subStep = 3;
        movieInit(&g_rxMpegPlayer);
        moviePlay(&g_rxMpegPlayer, (const char *)g_rxMpegPlayer.m_movieName, 0x200, 0x180);
        self->m_subStep = 3;
        {
            int vRate = 1;
            MagSystem::m_v_rate = vRate;
        }
        break;
    case 3:
        if (movieIsOver(&g_rxMpegPlayer) == 1) {
            self->m_done = 1;
            self->m_subStep = 9;
        }
        if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
            self->m_done = 1;
            self->m_subStep = 9;
        }
        if ((padTriggerU(pad) >> BEDPAD_BIT_CIRCLE) & 1) {
            self->m_done = 1;
            self->m_subStep = 9;
        }
        break;
    case 9:
        self->m_subStep = 10;
    case 10:
        movieClose(&g_rxMpegPlayer);
        {
            int vRate = 2;
            MagSystem::m_v_rate = vRate;
        }
        ret = self->m_done;
        break;
    }
    return ret;
}

extern "C" void mnuNowClear(MnuNow *self)
{
    mnuRpkClear((MnuRpk *)&self->m_rpk);
    self->m_open = 0;
    func_001AE7F0((MnuNow *)self);
    self->m_active = 0;
}


extern "C" void mnuNowDtor(MnuNow *self, int flags)
{
    mnuNowClose((MnuNow *)self);
    if (self->m_active == 1) {
        mnuNowTerm((MnuNow *)self);
    }
    mnuRpkDtor((MnuRpk *)&self->m_rpk, 2);
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void mnuNowInit(MnuNow *self, int texInfo)
{
    mnuRpkInit((MnuRpk *)&self->m_rpk, 2);
    self->m_rpk.m_loader.m_texInfo = (DogTexInfo *)texInfo;
    mnuNowOpen((MnuNow *)self);
    mnuNowLoad((MnuNow *)self);
    self->m_active = 1;
}


extern "C" void mnuNowTerm(MnuNow *self)
{
    if (self->m_active != 0) {
        mnuRpkTerm((MnuRpk *)&self->m_rpk);
        mnuNowClose((MnuNow *)self);
        self->m_active = 0;
    }
}


extern "C" int mnuNowIsActive(MnuNow *self)
{
    return self->m_active;
}


INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAC90);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FACA0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FACB0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FACB8);

extern "C" void mnuNowLoad(MnuNow *self)
{
    unsigned char *loader = (unsigned char *)&self->m_rpk.m_loader;

    sprTexStartLoad((SprTexture *)loader, (MnuRpkEntry *)&s_mnuNowRpkEntries, (const char *)((int) "data/mnurpk/mnunow.rpk"));
    do {

    } while (sprTexStep((SprTexture *)loader) == 0);
}

extern "C" int mnuNowStep(MnuNow * self, int pad)
{
    return mnuNowRun((MnuNow *)self, pad);
}


extern "C" void mnuNowDraw(MnuNow *self, int renderStage)
{
    MnuRpk *rpk = &self->m_rpk;

    self->m_renderCtx = renderStage;
    if (renderStage != 0) {
        rpk->m_renderCtx[0] = (I3dRenderStage *)renderStage;
        mnuRpkDraw((MnuRpk *)rpk);
    }
}


extern "C" int mnuNowOpen(MnuNow *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_step0 = 0;
    self->m_mode = 0;
    self->m_subStep = 0;
    self->m_unk10 = 2;
    return 0;
}

extern "C" int mnuNowClose(MnuNow *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    self->m_open = 0;
    return 0;
}

extern "C" int func_001AE690()
{
    return 0;
}


extern "C" int func_001AE698()
{
    return 0;
}


extern "C" int mnuNowRun(MnuNow *self, int pad)
{
    int ret = 0;

    if (self->m_open == 0) {
        return -1;
    }

    switch (self->m_step0) {
    case 0:
        self->m_step0 = 3;
    case 3:
        self->m_step0 = 4;
        mnuNowInitSprites(self);
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 4, 7, 0);
        break;
    case 4:
        if (self->m_mode == 0) {
            int done = mnuNowWaitPad(self, (const BedPad *)pad);
            if (done != 0) {
                if (done == 1) {
                    self->m_step0 = 6;
                }
            }
        }
        mnuNowStepSprites(self, pad);
        break;
    case 6: {
        int step = 7;
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 4, 7, 0);
        self->m_step0 = step;
    }
    case 7:
    default: {
        bool ok = !(getFadeState(&((MagSystem *)self->m_sys)->m_scene) < 5);
        if (ok == 1) {
            self->m_step0 = 0;
            ret = 1;
            self->m_subStep = 0;
        }
        break;
    }
    }
    return ret;
}

extern "C" int func_001AE7F0(MnuNow *)
{
    return 0;
}


extern "C" void mnuNowInitSprites(MnuNow *self)
{
    MnuRpk *rpk = &self->m_rpk;

    self->m_sys = (int)MagSystem::m_current_system;
    rpk->m_tbl = &s_mnuNowCells;
    mnuRpkInitSprites((MnuRpk *)rpk, (MnuRpkInitEnt *)&s_mnuNowInitEnts);
    rpk->m_active = 1;
}

extern "C" int mnuNowStepSprites(MnuNow *self, int)
{
    mnuRpkStep((MnuRpk *)&self->m_rpk);
    return 0;
}


extern "C" int mnuNowWaitPad(MnuNow *self, const BedPad *pad)
{
    int ret = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_padDone = 0;
        self->m_subStep = 1;
        break;
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 3, 7, 0);
        self->m_subStep = 5;
    case 5: {
        bool ready = !(getFadeState(&((MagSystem *)self->m_sys)->m_scene) < 5);
        if (ready == 1) {
            ((MagSystem *)self->m_sys)->setDisplay448();
            ret = self->m_padDone;
        }
        break;
    }
    }
    if (padTriggerU(pad) >> 13 & 1) {
        self->m_padDone = 1;
        self->m_subStep = 4;
    }
    return ret;
}

extern "C" void mnuItemClear(MnuItem *self)
{
    int i = 1;
    MnuMsgWin *win;

    mnuRpkClear((MnuRpk *)&self->m_rpk[0]);
    win = self->m_msgWin;
    mnuRpkClear((MnuRpk *)&self->m_rpk[1]);
    mnuRpkClear((MnuRpk *)&self->m_rpk[2]);
    mnuSelectCtor((MnuSub104 *)&self->m_sub1B64);
    do {
        MnuMsgWin *cur = win;
        win += 1;
        msgWinCtor((MnuMsgWin *)cur);
        i -= 1;
    } while (i != -1);
    self->m_open = 0;
    mnuItemResetCursors((MnuItem *)self);
    self->m_active = 0;
    self->m_weaponId = 0xA00;
    self->m_subItemId = 0xA23;
    self->m_tutorialMode = 0;
    self->m_tutorialDone = 0;
    self->m_inputLock = 0;
}

ObjAE9F4::~ObjAE9F4()
{
    if (m_2480 == 1) {
        mnuItemTerm((MnuItem *)this);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD20);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD30);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD50);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD60);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD70);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD80);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAD90);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FADA0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FADB0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FADC0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FADD0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FADE0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FADF0);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE00);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE10);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE20);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE30);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE40);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE48);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE58);

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAE68);

extern "C" void mnuItemInit(MnuItem *self, int texInfo)
{
    const char *font;
    MnuRpk *rpk = &self->m_rpk[0];

    if (self->m_active == 0) {
        self->m_param = texInfo;
        self->m_inputLock = 0;
        self->m_tutorialMode = 0;
        self->m_tutorialDone = 0;
        mnuRpkInit((MnuRpk *)rpk, 0x78);
        rpk->m_useOwnFont = 1;
        self->m_rpk[0].m_loader.m_texInfo = (DogTexInfo *)texInfo;
        font = "fnt16US.bin";
        mnuItemOpen(self);
        mnuItemLoad((MnuItem *)self);
        rpk->m_useOwnFont = 1;
        mnuRpkOpenFont((MnuRpk *)rpk, (const char *)font, 0);
        mnuRpkOpenFont((MnuRpk *)rpk, (const char *)font, 1);
        self->m_active = 1;
    }
}

extern "C" void mnuItemResetCursors(MnuItem *self)
{
    self->m_canDog2 = 1;
    self->m_canDog = 1;
    self->m_canOpt2 = 1;
    self->m_canOpt = 1;
    for (int i = 0; i < 10; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 4;
    self->m_max[1] = 2;
    self->m_max[2] = 2;
}

extern "C" void mnuItemTerm(MnuItem *self)
{
    if (self->m_active != 0) {
        self->m_tutorialMode = 0;
        self->m_tutorialDone = 0;
        mnuRpkTerm((MnuRpk *)&self->m_rpk[0]);
        MagSystem *sys = &g_magSystem;
        MagScene *scene = &sys->m_scene;
        sceneClearPage(scene, self->m_winId);
        sceneCloseWindow(scene, self->m_winId);
        msgWinCloseAll((MsgWin *)&self->m_msgWin[0]);
        mnuItemClose((MnuItem *)self);
        self->m_active = 0;
    }
}

extern "C" int mnuItemIsActive(MnuItem *self)
{
    return self->m_active;
}


extern "C" void mnuItemLoad(MnuItem *self)
{
    int lang = D_007812AC;
    int i;
    void *loader;

    for (i = 0; s_itemRpkEntries[i].m_id != -1; i++) {
        if (s_itemRpkEntries[i].m_id == 1) {
            if (lang != 0) {
                if (lang >= 0) {
                    if (lang < 5) {
                        s_itemRpkEntries[i].m_name = "tex01_eu.tm2";
                    }
                }
            }
            break;
        }
    }
    loader = &self->m_rpk[0].m_loader;
    sprTexStartLoad((SprTexture *)loader, (MnuRpkEntry *)s_itemRpkEntries, (const char *)("data/mnurpk/mnuitem.rpk"));
    while (sprTexStep((SprTexture *)loader) == 0) {
    }
}

extern "C" void mnuItemDraw(MnuItem *self, int renderStage)
{
    MnuRpk *rpk2 = &self->m_rpk[2];

    if (renderStage != 0) {
        rpk2->m_renderCtx[0] = (I3dRenderStage *)renderStage;
        mnuRpkDraw((MnuRpk *)rpk2);
        MnuRpk *rpk1 = &self->m_rpk[1];
        rpk1->m_renderCtx[0] = (I3dRenderStage *)renderStage;
        mnuRpkDraw((MnuRpk *)rpk1);
        MnuRpk *rpk0 = &self->m_rpk[0];
        rpk0->m_renderCtx[0] = (I3dRenderStage *)renderStage;
        mnuRpkDraw((MnuRpk *)rpk0);
    }
}


extern "C" int mnuItemOpen(MnuItem *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_equipIdx = -1;
    self->m_weaponIdx = -1;
    self->m_phase = 0;
    self->m_state = 0;
    self->m_subState = 0;
    self->m_inputLock = 0;
    mnuItemReadLife(self);
    self->m_level1[0] = 100;
    self->m_level2[0] = 70;
    self->m_level3[0] = 30;
    self->m_level1[1] = 100;
    self->m_level2[1] = 70;
    self->m_level3[1] = 30;
    if (g_gamMan.m_cursolInitFlgItem != 0) {
        for (int i = 0; i < 10; i++) {
            self->m_cursor[i] = 0;
        }
        g_gamMan.m_cursolInitFlgItem = 0;
    }
    self->m_cursor[0] = 2;
    self->m_subItemId = 0xA23;
    self->m_weaponId = 0xA00;
    self->m_cursor[3] = 0;
    self->m_dropShown = 0;
    self->m_dropMode = 0;
    self->m_offerMode = 0;
    self->m_scentShown = 0;
    msgWinOpenAll((MsgWin *)&self->m_msgWin[0]);
    return 0;
}

extern "C" int mnuItemClose(MnuItem *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    mnuItemRefresh((MnuItem *)self, 1);
    self->m_open = 0;
    return 0;
}

extern "C" void mnuItemLoadTextures(MnuItem *self)
{
    for (int i = 0; s_itemRpkEntries[i].m_id != -1; i++) {
        sprTexLoadTexture((SprTexture *)(&self->m_rpk[0].m_loader), s_itemRpkEntries[i].m_id);
    }
}

extern "C" void mnuItemFreeTexData(MnuItem *self)
{
    for (int i = 0; s_itemRpkEntries[i].m_id != -1; i++) {
        sprTexFreeEntryData((SprTexture *)(&self->m_rpk[0].m_loader), s_itemRpkEntries[i].m_id);
    }
}

extern "C" void mnuItemUnloadTextures(MnuItem *self)
{
    for (int i = 0; s_itemRpkEntries[i].m_id != -1; i++) {
        sprTexUnloadTexture((SprTexture *)(&self->m_rpk[0].m_loader), s_itemRpkEntries[i].m_id);
    }
}

extern "C" void mnuItemReadLife(MnuItem *self)
{
    unsigned short max;
    unsigned short cur;
    gamGetPcStat(&g_gamMan, 0x1B, &cur);
    gamGetPcStat(&g_gamMan, 0x1C, &max);
    int pcPct = (int)(100.0f / ((float)max / (float)cur));
    self->m_value[0] = pcPct;
    self->m_shown[0] = pcPct;
    gamGetDogStat(&g_gamMan, 0x1B, &cur);
    gamGetDogStat(&g_gamMan, 0x1C, &max);
    int dogPct = (int)(100.0f / ((float)max / (float)cur));
    self->m_value[1] = dogPct;
    self->m_shown[1] = dogPct;
}

extern "C" void mnuItemReadAllowed(MnuItem *self)
{
    int dogBits;
    int optBits;
    int mapBits;

    int one = 1;

    dogBits = sysFlags_F130()[1] & one;
    if (dogBits == one) {
        self->m_canDog2 = one;
        self->m_canDog = one;
    } else {
        self->m_canDog2 = 0;
        self->m_canDog = 0;
    }
    if (D_007A3210 == 7) {
        self->m_canDog = 0;
    }
    optBits = sysFlags_F130()[1] & 2;
    if (optBits != 0) {
        int canOpt = optBits != 0;
        self->m_canOpt2 = canOpt;
        self->m_canOpt = canOpt;
    } else {
        self->m_canOpt2 = 0;
        self->m_canOpt = 0;
    }
    mapBits = sysFlags_F130()[1] & 4;
    self->m_canMap = (mapBits != 0);
}

extern "C" int mnuItemCountItems()
{
    GamMan *base = &g_gamMan;
    GamItem *end;
    int count;
    unsigned short uid;
    GamItem *it;

    GamItemHave *have = &base->m_itemHave;
    it = have->m_begin;
    end = have->m_end;
    count = 0;
    if (it != end) {
        do {
            uid = it->m_uid;
            ++it;
            if ((uid ^ 0xA00) != 0) {
                count += 1;
            }
        } while (it != end);
    }
    return count;
}

extern "C" int mnuItemGetUid(MnuItem *, int);
extern "C" MnuSpriteTrack *mnuItemGetTracks(MnuItem *, int);
extern "C" int mnuItemGetIcon(MnuItem *, int);
extern "C" int sprSetTracks(MnuRpk *, int, MnuSpriteTrack *);
extern "C" void mnuItemReadSlots(MnuItem *self, int slot)
{
  GamItemHave *have = (&g_gamMan)->getItemHavePtr();
  GamItem *it = have->m_begin;
  GamItem *end = have->m_end;
  if (slot < 0)
  {
    int i = 0;
    while (it != end)
    {
      self->m_slots[i] = it;
      it++;
      i++;
    }

    return;
  }
  for (int i = 0; it != end; it++, i++)
  {
    if (i == slot)
    {
      self->m_slots[slot] = it;
      break;
    }
  }

  MnuRpk *rpk = &self->m_rpk[0];
  if (mnuItemGetUid(self, slot) != 0xA00)
  {
    int idx = slot + 0x30;
    sprSetTracks(rpk, idx, mnuItemGetTracks(self, mnuItemGetUid(self, slot)));
    rpk->m_sprTbl[idx].m_iconId = mnuItemGetIcon(self, mnuItemGetUid(self, slot));
    sprSetTrackNo(rpk, idx, 0);
    int visible = 1;
    rpk->m_sprTbl[idx].m_vis0C = visible;
    rpk->m_sprTbl[idx].m_vis10 = 1;
  }
  else
  {
    MnuSpriteTrack *icon = mnuItemGetTracks(self, 0xB3B);
    int idx = slot + 0x30;
    sprSetTracks(rpk, idx, icon);
    sprSetTrackNo(rpk, idx, 0);
    rpk->m_sprTbl[idx].m_vis0C = 0;
    rpk->m_sprTbl[idx].m_vis10 = 0;
  }
}

extern "C" int mnuItemFindSlot(MnuItem *self, int uid)
{
    register int ret PS2_REG("$2");
    if (uid == 0xA00) {
        ret = -1;
    } else {
        for (int i = 0; i < 0xC; i++) {
            if (uid == self->m_slots[i]->m_uid) {
                return i;
            }
        }
        if (self->m_weaponId == uid) {
            return 0xD;
        }
        ret = 0xC;
    }
    return ret;
}

extern "C" void mnuItemRefresh(MnuItem *self, int mode)
{
    if (mode == 0) {
#ifdef ROR_ENHANCE
        ror_enhance_sort();
#endif
        mnuItemReadLife(self);
        mnuItemReadSlots((MnuItem *)self, -1);
        GamMan *base = &g_gamMan;
        self->m_equipIdx = mnuItemFindSlot((MnuItem *)self, base->m_pcEquipItem);
        self->m_weaponId = (int) base->m_findTargetItem;
        self->m_weaponIdx = mnuItemFindSlot((MnuItem *)self, base->m_findTargetItem);
    }
}

extern "C" MnuSpriteTrack *mnuItemGetTracks(MnuItem *, int uid)
{
    switch (uid) {                                 
    case 0xB3B:
        
    case 0xA00:
        return s_mnuItemEmptyTracks;
    default:
        return s_mnuItemDefaultTracks;
    }
}


extern "C" int mnuItemGetIcon(MnuItem *, int uid)
{
    struct { unsigned short sp0; } stack;
    int iconId;

    if ((uid == 0xA00) || (uid == 0xB3B)) {
        return 0;
    }
    char *base = (char *)&g_gamMan;
    unqGetValue(((GamMan *)base)->getUnqMan(), uid & 0xFFFF, 0xD, (void *)&stack);
    if (stack.sp0 != 0) {
        stack.sp0 += 0xFFFF;
    }
    iconId = (stack.sp0 * 4) + 0xD0;
    return (iconId >= 0x2B2) ? 0xD0 : iconId;
}

extern "C" void mnuItemUseUp(MnuItem *self, int slot)
{
    GamItem *ent = self->m_slots[slot];
    if (ent->m_num > 1) {
        ent->m_num--;
    } else {
        gamClearItemAt((GamMan *)&g_gamMan, slot);
    }
    mnuItemReadSlots((MnuItem *)self, -1);
    mnuItemInitSlots((MnuItem *)self);
}

extern MnuColor g_itemCountTextColor;
extern char g_itemSlotCountBuf[12][3];
extern const char D_002FAEB0[];
extern "C" void mnuItemInitSlots(MnuItem *menu)
{
    MnuItem *self = menu;
    MnuRpkInitEnt init[2];
    int slot = 0;
    int frame = 0x3D;
    do {
        GamItem *item = self->m_slots[slot];
        MnuSpriteTrack *tracks;
        if (item->m_uid == 0xA00) {
            tracks = mnuItemGetTracks(self, 0xB3B);
        } else {
            tracks = mnuItemGetTracks(self, item->m_uid);
        }
        init[1].m_id = -1;
        int sprite = slot + 0x30;
        init[0].m_id = sprite;
        GamItem *item2 = self->m_slots[slot];
        if (item2->m_uid == 0xA00) {
            init[0].m_iconId = mnuItemGetIcon(self, 0xB3B);
        } else {
            init[0].m_iconId = mnuItemGetIcon(self, item2->m_uid);
        }
        init[0].m_layer = 2;
        init[0].m_position.x = g_itemSlotIconPos[slot + 2].x;
        init[0].m_position.y = g_itemSlotIconPos[slot + 2].y;
        init[0].m_position.z = g_itemSlotIconPos[slot + 2].z;
        init[0].m_unk0C = 0;
        init[0].m_unk10 = 0;
        init[0].m_frame = 0;
        init[0].m_unk20 = 0;
        if (tracks == s_mnuItemEmptyTracks) {
            MnuRpk *rpk = &self->m_rpk[0];
            init[0].m_tracks = tracks;
            init[0].m_vis0C = 0;
            init[0].m_vis10 = 0;
            sprSetTrackNo(rpk, frame, 0);
            rpk->m_sprTbl[frame].m_vis0C = 0;
            rpk->m_sprTbl[frame].m_vis10 = 0;
        } else {
            init[0].m_tracks = tracks;
            init[0].m_vis0C = 1;
            init[0].m_vis10 = 1;
        }
        MnuRpk *rpk = &self->m_rpk[0];
        mnuRpkInitSprites(rpk, init);
        rpk->m_sprTbl[sprite].m_rgba[0] = 0x80;
        rpk->m_sprTbl[sprite].m_rgba[1] = 0x80;
        rpk->m_sprTbl[sprite].m_rgba[2] = 0x80;
        rpk->m_sprTbl[sprite].m_rgba[3] = 0x80;
        int x = g_itemSlotIconPos[slot + 2].x;
        int y = g_itemSlotIconPos[slot + 2].y;
        int z = g_itemSlotIconPos[slot + 2].z;
        rpk->m_sprTbl[frame].m_basePos[0] = x;
        rpk->m_sprTbl[frame].m_basePos[1] = y;
        rpk->m_sprTbl[frame].m_basePos[2] = z;
        rpk->m_sprTbl[frame].m_color = &g_itemCountTextColor;
        if (mnuItemCheckFlag((MnuItemView *)self, slot, 0x20000) == 1) {
            g_itemSlotCountBuf[slot][0] = 0;
            g_itemSlotCountBuf[slot][1] = 0;
            g_itemSlotCountBuf[slot][2] = 0;
            sprintf(g_itemSlotCountBuf[slot], D_002FAEB0, self->m_slots[slot]->m_num);
            rpk->m_sprTbl[frame].m_textX = 0;
            rpk->m_sprTbl[frame].m_textY = 0;
            rpk->m_sprTbl[frame].m_text = g_itemSlotCountBuf[slot];
        } else {
            unsigned short uid = self->m_slots[slot]->m_uid;
            if (uid == 0xA3E || uid == 0xA43) {
                g_itemSlotCountBuf[slot][0] = 0;
                g_itemSlotCountBuf[slot][1] = 0;
                g_itemSlotCountBuf[slot][2] = 0;
                sprintf(g_itemSlotCountBuf[slot], D_002FAEB0, self->m_slots[slot]->m_num);
                rpk->m_sprTbl[frame].m_textX = 0;
                rpk->m_sprTbl[frame].m_textY = 0;
                rpk->m_sprTbl[frame].m_text = g_itemSlotCountBuf[slot];
            }
        }
        frame++;
        slot++;
    } while (slot < 12);
}

static inline void itemSprFlash(MnuRpk *rpk, int no)
{
    *(MnuColor *)rpk->m_sprTbl[no].m_savedRgba = *(MnuColor *)rpk->m_sprTbl[no].m_rgba;
    sprSetColorFade(rpk, no, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[no].m_savedRgba);
}

extern "C" void mnuItemInitIcons(MnuItem *self)
{
    MnuRpkInitEnt ent[2];
    MnuSpriteTrack *tracks;

    mnuItemInitSlots(self);

    if (self->m_equipIdx != -1) {
        tracks = mnuItemGetTracks(self, self->m_slots[self->m_equipIdx]->m_uid);
        ent[0].m_id = 0x49;
        ent[1].m_id = -1;
        ent[0].m_iconId = mnuItemGetIcon(self, self->m_slots[self->m_equipIdx]->m_uid);
        ent[0].m_position.x = g_itemSlotIconPos[0].x;
        ent[0].m_position.y = g_itemSlotIconPos[0].y;
        ent[0].m_position.z = g_itemSlotIconPos[0].z;
        ent[0].m_tracks = tracks;
        ent[0].m_layer = 1;
        ent[0].m_unk0C = 0;
        ent[0].m_unk10 = 0;
        ent[0].m_frame = 0;
        ent[0].m_unk20 = 0;
        ent[0].m_vis0C = 1;
        ent[0].m_vis10 = 1;
        MnuRpk *rpk = &self->m_rpk[0];
        mnuRpkInitSprites(rpk, ent);
        sprFadeInWithTrack(rpk, 0x49, 0x1E, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);

        itemSprLayer(rpk, 0x4F, 2);
        rpk->setSprVis10(0x4F, 1);
        sprSetTrackNo(rpk, 0x4F, 0);
        rpk->m_sprTbl[0x4F].m_vis0C = 1;
        itemSprXyz(rpk, 0x4F, g_itemSlotIconPos[self->m_equipIdx + 2].x, g_itemSlotIconPos[self->m_equipIdx + 2].y, g_itemSlotIconPos[self->m_equipIdx + 2].z);
        sprFadeInWithTrack(rpk, 0x4F, 0x1E, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
    } else {
        tracks = mnuItemGetTracks(self, self->m_slots[0]->m_uid);
        ent[1].m_id = -1;
        ent[0].m_id = 0x49;
        ent[0].m_iconId = mnuItemGetIcon(self, self->m_slots[0]->m_uid);
        ent[0].m_position.x = g_itemSlotIconPos[0].x;
        ent[0].m_position.y = g_itemSlotIconPos[0].y;
        ent[0].m_position.z = g_itemSlotIconPos[0].z;
        ent[0].m_tracks = tracks;
        ent[0].m_layer = 1;
        ent[0].m_unk0C = 0;
        ent[0].m_unk10 = 0;
        ent[0].m_frame = 0;
        ent[0].m_unk20 = 0;
        ent[0].m_vis0C = 1;
        ent[0].m_vis10 = 0;
        MnuRpk *rpk = &self->m_rpk[0];
        mnuRpkInitSprites(rpk, ent);
        rpk->m_sprTbl[0x49].m_rgba[0] = 0x80;
        rpk->m_sprTbl[0x49].m_rgba[1] = 0x80;
        rpk->m_sprTbl[0x49].m_rgba[2] = 0x80;
        rpk->m_sprTbl[0x49].m_rgba[3] = 0x80;
        rpk->m_sprTbl[0x4F].m_layer = 2;
        rpk->m_sprTbl[0x4F].m_vis10 = 0;
        sprSetTrackNo(rpk, 0x4F, 0);
        rpk->m_sprTbl[0x4F].m_vis0C = 1;
    }

    if (self->m_weaponIdx != -1) {
        tracks = mnuItemGetTracks(self, mnuItemGetUid(self, self->m_weaponIdx));
        int iconId = mnuItemGetIcon(self, mnuItemGetUid(self, self->m_weaponIdx));
        ent[1].m_id = -1;
        ent[0].m_id = 0x4B;
        ent[0].m_position.x = g_itemSlotIconPos[1].x;
        ent[0].m_position.y = g_itemSlotIconPos[1].y;
        ent[0].m_position.z = g_itemSlotIconPos[1].z;
        ent[0].m_iconId = iconId;
        ent[0].m_layer = 1;
        ent[0].m_unk0C = 0;
        ent[0].m_unk10 = 0;
        ent[0].m_frame = 0;
        ent[0].m_unk20 = 0;
        ent[0].m_vis0C = 1;
        ent[0].m_vis10 = 1;
        ent[0].m_tracks = tracks;
        MnuRpk *rpk = &self->m_rpk[0];
        mnuRpkInitSprites(rpk, ent);
        sprSetTracks(rpk, 0x4B, tracks);
        rpk->m_sprTbl[0x4B].m_iconId = mnuItemGetIcon(self, mnuItemGetUid(self, self->m_weaponIdx));
        rpk->m_sprTbl[0x4B].m_vis0C = 1;
        rpk->m_sprTbl[0x4B].m_vis10 = 1;
        sprFadeInWithTrack(rpk, 0x4B, 0x1E, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);

        if (self->m_weaponIdx < 0xC) {
            rpk->m_sprTbl[0x50].m_vis10 = 1;
            rpk->m_sprTbl[0x50].m_layer = 2;
        itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_weaponIdx + 2].x, g_itemSlotIconPos[self->m_weaponIdx + 2].y, g_itemSlotIconPos[self->m_weaponIdx + 2].z);
            sprFadeInWithTrack(rpk, 0x50, 0x1E, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
        } else {
            rpk->m_sprTbl[0x50].m_vis10 = 0;
        }
    } else {
        tracks = mnuItemGetTracks(self, self->m_slots[0]->m_uid);
        int iconId = mnuItemGetIcon(self, self->m_slots[0]->m_uid);
        ent[1].m_id = -1;
        ent[0].m_iconId = iconId;
        ent[0].m_id = 0x4B;
        ent[0].m_position.x = g_itemSlotIconPos[1].x;
        ent[0].m_position.y = g_itemSlotIconPos[1].y;
        ent[0].m_position.z = g_itemSlotIconPos[1].z;
        ent[0].m_layer = 1;
        ent[0].m_vis0C = 1;
        ent[0].m_tracks = tracks;
        ent[0].m_unk0C = 0;
        ent[0].m_unk10 = 0;
        ent[0].m_frame = 0;
        ent[0].m_unk20 = 0;
        ent[0].m_vis10 = 0;
        MnuRpk *rpk = &self->m_rpk[0];
        mnuRpkInitSprites(rpk, ent);
        rpk->m_sprTbl[0x4B].m_rgba[0] = 0x80;
        rpk->m_sprTbl[0x4B].m_rgba[1] = 0x80;
        rpk->m_sprTbl[0x4B].m_rgba[2] = 0x80;
        rpk->m_sprTbl[0x4B].m_rgba[3] = 0x80;
        rpk->m_sprTbl[0x50].m_layer = 2;
        rpk->m_sprTbl[0x50].m_vis10 = 0;
    }

    MnuRpk *rpk = &self->m_rpk[0];
    ent[0].m_vis0C = 1;
    ent[0].m_vis10 = 1;
    ent[0].m_iconId = 0xD0;
    ent[0].m_id = 0x3C;
    ent[0].m_layer = 2;
    ent[0].m_position.x = g_itemSlotIconPos[14].x;
    ent[0].m_position.y = g_itemSlotIconPos[14].y;
    ent[0].m_position.z = g_itemSlotIconPos[14].z;
    tracks = s_mnuItemDefaultTracks;
    ent[0].m_tracks = tracks;
    ent[1].m_id = -1;
    ent[0].m_unk0C = 0;
    ent[0].m_unk10 = 0;
    ent[0].m_frame = 0;
    ent[0].m_unk20 = 0;
    mnuRpkInitSprites(rpk, ent);

    rpk->m_sprTbl[0x3C].m_vis0C = 1;
    rpk->m_sprTbl[0x3C].m_vis10 = 1;
    sprSetTrackNo(rpk, 0x63, 1);
    rpk->m_sprTbl[0x63].m_vis0C = 1;
    rpk->m_sprTbl[0x63].m_vis10 = 1;
    sprSetTrackNo(rpk, 0x64, 1);
    rpk->m_sprTbl[0x64].m_vis0C = 1;
    rpk->m_sprTbl[0x64].m_vis10 = 1;
    sprSetTrackNo(rpk, 0x65, 1);
    rpk->m_sprTbl[0x65].m_vis0C = 1;
    rpk->m_sprTbl[0x65].m_vis10 = 1;
    mnuItemShow(self, 0);
}

extern "C" void mnuItemShow(MnuItem *self, int mode)
{
    int frames = 10;
    int i;

    self->m_inputLock = mode;
    switch (mode) {
    case 0:
        break;
    case 1:
        frames = 10;
        break;
    case 2:
        frames = 1;
        break;
    }

    switch (mode) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk[0];
        rpk->setSprVis10(0x10, 0);
        rpk->setSprVis10(0xC, 0);
        rpk->setSprVis10(0x52, 0);
        rpk->setSprVis10(0x54, 0);
        rpk->setSprVis10(0x55, 0);
        rpk->setSprVis10(0x11, 0);
        rpk->setSprVis10(0x12, 0);
        rpk->setSprVis10(0x3, 0);
        rpk->setSprVis10(0x4, 0);
        rpk->setSprVis10(0x5, 0);
        rpk->setSprVis10(0x6, 0);
        rpk->setSprVis10(0x7, 0);
        rpk->setSprVis10(0x8, 0);
        rpk->setSprVis10(0x9, 0);
        for (i = 0; i < 12; i++) {
            rpk->setSprVis10(i + 0x30, 0);
            rpk->setSprVis10(i + 0x3D, 0);
        }
        rpk->setSprVis10(0xA, 0);
        rpk->setSprVis10(0x49, 0);
        rpk->setSprVis10(0x4F, 0);
        rpk->setSprVis10(0xB, 0);
        rpk->setSprVis10(0x4B, 0);
        rpk->setSprVis10(0x50, 0);
        rpk->setSprVis10(0xF, 0);
        rpk->setSprVis10(0xB, 0);
        rpk->setSprVis10(0x4B, 0);
        rpk->setSprVis10(0x50, 0);
        rpk->setSprVis10(0x51, 0);
        rpk->setSprVis10(0x3C, 0);
        rpk->setSprVis10(0x63, 0);
        rpk->setSprVis10(0x64, 0);
        rpk->setSprVis10(0x65, 0);
        break;
    }
    case 1:
    case 2:
        if (self->m_offerMode != 1) {
            MnuRpk *rpk = &self->m_rpk[0];
            rpk->setSprVis10(0x10, 1);
            sprSetColorFade(rpk, 0x10, 1, frames, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            rpk->setSprVis10(0xC, 1);
            sprSetColorFade(rpk, 0xC, 1, frames, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            rpk->setSprVis10(0x52, 1);
            sprSetColorFade(rpk, 0x52, 1, frames, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            rpk->setSprVis10(0x54, 1);
            sprSetColorFade(rpk, 0x54, 1, frames, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            rpk->setSprVis10(0x55, 1);
        }
        if (self->m_canDog2 == 1) {
            MnuRpk *rpk = &self->m_rpk[0];
            rpk->setSprVis10(0x11, 1);
            rpk->setSprVis10(0x12, 1);
            sprSetColorFade(rpk, 0x12, 1, frames, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
            rpk->setSprVis10(0x3, 1);
            rpk->setSprVis10(0x4, 1);
            rpk->setSprVis10(0x5, 1);
            rpk->setSprVis10(0x6, 1);
            rpk->setSprVis10(0x7, 1);
            rpk->setSprVis10(0x8, 1);
            rpk->setSprVis10(0x9, 1);
            sprSetTrackNo(rpk, 0x11, 1);
            sprSetTrackNo(rpk, 0x3, 1);
            sprSetTrackNo(rpk, 0x4, 1);
            sprSetTrackNo(rpk, 0x5, 1);
            sprSetTrackNo(rpk, 0x6, 1);
            sprSetTrackNo(rpk, 0x7, 1);
            sprSetTrackNo(rpk, 0x8, 1);
            sprSetTrackNo(rpk, 0x9, 1);
            for (i = 0; i < 12; i++) {
                if (self->m_slots[i]->m_uid != 0xA00) {
                    sprFadeInWithTrack(&self->m_rpk[0], i + 0x30, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                    sprFadeInWithTrack(&self->m_rpk[0], i + 0x3D, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                }
            }
            {
            MnuRpk *rpk = &self->m_rpk[0];
            rpk->setSprVis10(0x51, 1);
            sprSetColorFade(rpk, 0x51, 5, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            if (self->m_offerMode != 1) {
                sprFadeInWithTrack(rpk, 0x3C, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                rpk->setSprVis10(0x63, 1);
            }
            rpk->setSprVis10(0x64, 1);
            rpk->setSprVis10(0x65, 1);
            sprSetTrackNo(rpk, 0x63, 1);
            sprSetTrackNo(rpk, 0x64, 1);
            sprSetTrackNo(rpk, 0x65, 1);
            }
        }
        if (self->m_canDog == 1) {
            if (self->m_offerMode != 1) {
                MnuRpk *rpk = &self->m_rpk[0];
                sprFadeInWithTrack(rpk, 0xA, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                if (self->m_equipIdx != -1) {
                    sprFadeInWithTrack(rpk, 0x49, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                    sprFadeInWithTrack(rpk, 0x4F, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                }
                if (self->m_weaponIdx != -1 && self->m_weaponIdx != 12) {
                    sprFadeInWithTrack(rpk, 0x50, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                }
            }
        }
        if (self->m_canOpt2 == 1) {
            if (self->m_offerMode != 1) {
                MnuRpk *rpk = &self->m_rpk[0];
                sprFadeInWithTrack(rpk, 0xB, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                if (self->m_weaponIdx != -1) {
                    sprFadeInWithTrack(rpk, 0x4B, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                    sprFadeInWithTrack(rpk, 0x50, 0xA, 0x1E, -1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                }
            }
        }
        if (self->m_canOpt == 1) {
            if (self->m_offerMode != 1) {
                MnuRpk *rpk = &self->m_rpk[0];
                rpk->setSprVis10(0xF, 1);
                sprSetColorFade(rpk, 0xF, 1, frames, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
        }
        break;
    }
}

extern "C" void mnuItemDimOthers(MnuItem *self, int mask)
{
    for (int i = 0; i < 12; i++) {
        GamItem *ent = self->m_slots[i];
        if (ent->m_uid != 0xA00) {
            if (mask == 0x10008) {
                itemSprRgba(&self->m_rpk[0], i + 0x30, 0x80, 0x80, 0x80, 0x80);
            } else if (mask & ((GamUnqC0_B0 *)ent->m_unq)->m_flg) {
                itemSprRgba(&self->m_rpk[0], i + 0x30, 0x80, 0x80, 0x80, 0x80);
            } else {
                itemSprRgba(&self->m_rpk[0], i + 0x30, 0x80, 0x80, 0x80, 0x28);
            }
        }
    }
}

extern "C" int mnuItemCheckFlag(MnuItemView *view, int slot, int flag)
{
    MnuItem *self = (MnuItem *)view;
    int uid = 0xA00;
    if (slot < 12) {
        uid = self->m_slots[slot]->m_uid;
    } else if (slot == 12) {
        uid = self->m_subItemId;
    } else if (slot == 13) {
        uid = self->m_weaponId;
    }
    register int ret PS2_REG("$2");
    if (uid == 0xA00) {
        ret = 0;
    } else {
        ret = unqCheckFlag(g_gamMan.getUnqMan(), uid, flag);
    }
    return ret;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001A6830", D_002FAEB0);

extern "C" void mnuItemInitSprites(MnuItem *self)
{
    MnuRpk *rpk = &self->m_rpk[0];
    rpk->m_tbl = &s_mnuItemCells;
    int chapter = 1;
    gamQuery(&g_gamMan, 4, &chapter);
    for (int i = 0; g_itemInitEntries[i].m_id >= 0; i++) {
        if (g_itemInitEntries[i].m_id == 0x4D) {
            int icon;
            switch (chapter) {
            case 1:  icon = 0x51; break;
            case 2:  icon = 0x52; break;
            case 3:  icon = 0x53; break;
            case 4:  icon = 0x54; break;
            case 7:  icon = 0x57; break;
            case 8:  icon = 0x58; break;
            case 10: icon = 0x59; break;
            case 11: icon = 0x5A; break;
            case 12: icon = 0x5B; break;
            case 5:
            case 13: icon = 0x55; break;
            default: icon = 0x56; break;
            }
            g_itemInitEntries[i].m_iconId = icon;
            break;
        }
    }
    mnuRpkInitSprites((MnuRpk *)rpk, (MnuRpkInitEnt *)g_itemInitEntries);
    mnuItemInitIcons(self);
    self->m_sys = (int)MagSystem::m_current_system;
    rpk->m_active = 1;
}

extern "C" int mnuItemIsEquipped(MnuItem *self, int slot)
{
    if (slot >= 12) {
        return 0;
    }
    unsigned short id = self->m_slots[slot]->m_uid;
    if (id == 0xA00) {
        return 0;
    }
    return id == *(unsigned short *)&D_007A34CC;
}

extern "C" int mnuItemIsTarget(MnuItem *self, int slot)
{
    unsigned short uid;

    if (slot == 0xD) {
        return self->m_weaponId == (*(unsigned short *)&D_007A34CE);
    }
    uid = self->m_slots[slot]->m_uid;
    if (uid == 0xA00) {
        return 0;
    }
    return uid == (*(unsigned short *)&D_007A34CE);
}

extern int s_findPtCells[];
extern MnuRpkInitEnt s_findPtInitEnts[];
extern MnuRpkEntry s_findPtRpkEntries[];

static inline unsigned int *itemFlagWords() { return ((MagGameFlags *)g_scrMan.m_varBufB)->m_words; }
static inline int itemFlagOn(unsigned int no)
{
    int bit = *(itemFlagWords() + (no >> 5)) & (1 << (no & 0x1F));
    return bit != 0;
}
static inline void itemFlagSet(unsigned int no)
{
    itemFlagWords()[no >> 5] |= 1 << (no & 0x1F);
}
static inline void itemFlagClear(unsigned int no)
{
    unsigned int *word = itemFlagWords() + (no >> 5);
    *word &= ~(1 << (no & 0x1F));
}

extern "C" int mnuItemRun(MnuItem *self, BedPad *pad)
{
    if (self->m_open == 0) {
        return -1;
    }

    int ret = 0;
    switch (self->m_phase) {
    case 0:
        {
            MagScene *scene = g_magSystem.getScene();
            self->m_winId = sceneOpenWindow(scene, 0x200, 0xE0, 0, -1);
            sceneClearPage(scene, self->m_winId);
            g_magSystem.setWindowRect(self->m_winId, 0xC0, 0x1A0, 0x8001, 0x200, 0xE0);
            if (g_magGameBits->m_flags & 0x10000000) {
                sceneHideWindow(scene, self->m_winId, 1);
            } else {
                sceneHideWindow(scene, self->m_winId, 0);
            }
            msgWinShowText(self->m_msgWin, self->m_winId, msgGetText(0x17), 0);
            self->m_subWinId = -1;
            if (g_gamMan.m_cursolInitFlgItem != 0) {
                for (int i = 0; i < 10; i++) {
                    self->m_cursor[i] = 0;
                }
                g_gamMan.m_cursolInitFlgItem = 0;
                self->m_cursor[3] = 0;
                self->m_cursor[0] = 2;
            }
            self->m_didDrop = 0;
            self->m_phase = 1;
        }
        break;
    case 1:
    {
        SprTexture *loader = &self->m_rpk[1].m_loader;
        self->m_scentShown = 0;
        mnuItemLoadTextures(self);
        mnuRpkInit(&self->m_rpk[1], 1);
        loader->m_texInfo = (DogTexInfo *)self->m_param;
        mnuItemRefresh(self, 0);
        if (gameFlagOn(40)) {
            sprTexStartLoadMode(loader, s_findPtRpkEntries, "data/mnurpk/findpt.rpk", 1);
            self->m_phase = 2;
        } else {
            self->m_phase = 3;
        }
        break;
    }
    case 2:
    {
        MnuRpk *rpk = &self->m_rpk[1];
        if (sprTexStep(&self->m_rpk[1].m_loader) != 0) {
            self->m_phase = 4;
            rpk->m_tbl = s_findPtCells;
            mnuRpkInitSprites(rpk, s_findPtInitEnts);
            rpk->m_active = 1;
            self->m_phase = 3;
        }
        break;
    }
    case 3:
        {
            self->m_idleFrames = 0;
            self->m_phase = 4;
            mnuItemReadAllowed(self);
            mnuItemInitSprites(self);
            if (itemFlagOn(60) == 0) {
                gamShowIcon(&g_gamMan, 8, 1, 0);
                gamShowIcon(&g_gamMan, 4, 1, 0);
            }
            gamSetIconPos(&g_gamMan, 8, 0x16A, 0x19A);
            gamSetIconPos(&g_gamMan, 4, 0x18E, 0x19A);
            if (itemFlagOn(40)) {
                self->m_rpk[0].setSprVis10(1, 0);
                self->m_rpk[1].setSprVis10(0, 1);
            }
            MnuRpk *rpk = &self->m_rpk[0];
            mnuKeepNoiseState(rpk);
            mnuSaveNoise(rpk);
            self->m_tutorialOpen = 0;
            self->m_tutorialMode = 0;
            if (itemFlagOn(35) == 1) {
                self->m_tutorialMode = 1;
            }
            if (itemFlagOn(36) == 1) {
                self->m_tutorialMode = 2;
            }
            self->m_tutorialDone = 0;
            switch (self->m_tutorialMode) {
            case 0:
                self->m_helpReady = 0;
                break;
            case 1:
                self->m_helpReady = 0;
                break;
            case 2:
                self->m_helpReady = 0;
                break;
            }
            requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
            sceneFadeInWindow(g_magSystem.getScene(), self->m_winId, 0xF, 0, 0x80);
            gamFadeInIcon(&g_gamMan, 8, 0xF);
            gamFadeInIcon(&g_gamMan, 4, 0xF);
            self->m_dropMode = itemFlagOn(60);
            self->m_offerMode = itemFlagOn(61);
            if (self->m_dropMode == 0) {
                if (self->m_offerMode == 0) {
                    int from = ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq;
                    if (from != 1) {
                        if (from == 0) {
                            self->m_state = 0;
                            self->m_subState = 0;
                        }
                    } else {
                        self->m_state = 0;
                        self->m_subState = 0;
                        ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 0;
                    }
                } else {
                    self->m_state = 11;
                    self->m_subState = 0;
                }
            } else {
                self->m_state = 9;
                self->m_subState = 0;
            }
            sndPlaySe(&g_sndMan, 5);
            ((MagSystem *)self->m_sys)->m_scene.m_fogOn = 0;
        }
        break;
    case 4:
        mnuItemStepState(self, pad);
        mnuItemStepSprites(self, pad);
        break;
    case 6:
        requestFadeOut(&((MagSystem *)self->m_sys)->m_scene, 0xF, 7, 0);
        sceneFadeOutWindow(g_magSystem.getScene(), self->m_winId, 0xF, 0, 0x80);
        {
        int next = 7;
        gamFadeOutIcon(&g_gamMan, 8, 0xF);
        gamFadeOutIcon(&g_gamMan, 4, 0xF);
        self->m_phase = next;
        }
        break;
    case 5:
    case 7:
    default:
        {
            int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
            if (ready == 1) {
                sceneClearPage(g_magSystem.getScene(), self->m_winId);
                sceneCloseWindow(g_magSystem.getScene(), self->m_winId);
                gamShowIcon(&g_gamMan, 8, 0, 0);
                gamShowIcon(&g_gamMan, 4, 0, 0);
                ((MagSystem *)self->m_sys)->m_scene.m_fogOn = ready;
                if (self->m_subWinId >= 0) {
                    sceneCloseWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_subWinId);
                }
                ret = 1;
                itemFlagClear(62);
                MnuRpk *rpk = &self->m_rpk[0];
                rpk->m_active = 0;
                mnuPutNoiseStateBack(rpk);
                mnuRpkTerm(&self->m_rpk[1]);
                self->m_phase = 0;
                mnuItemUnloadTextures(self);
                mnuItemFreeTexData(self);
                GamSysWork *work = (GamSysWork *)g_scrMan.m_varBufA;
                int mode = work->m_menuEvt;
                if (self->m_offerMode == 0 && mode == 3) {
                    int id = work->m_useItemUid;
                    switch (id) {
                    case 0xA17:
                    case 0xA18:
                    case 0xA19:
                    case 0xA1B:
                    case 0xA1C:
                    case 0xA1D:
                    case 0xA1E:
                    case 0xA1F:
                    case 0xA20:
                    case 0xA21:
                    case 0xAB6:
                    case 0xACC:
                    case 0xACD:
                    case 0xACE:
                        {
                            itemFlagSet(58);
                            itemFlagSet(gamLookUpItem(&g_gamMan, 2, id, 6));
                        }
                        break;
                    }
                }
            }
        }
        break;
    }
    return ret;
}


static inline void itemSprX(MnuRpk *rpk, int no, int x) { rpk->m_sprTbl[no].m_basePos[0] = x * 16; }

// The face beside a gauge (sprites 0x10 and 0xF): change it only for another one.
static inline void itemFaceSet(MnuRpk *rpk, int no, int face, int frame)
{
    if (rpk->m_sprTbl[no].m_no != face) {
        itemSprFrame(rpk, no, frame);
    }
}

extern int s_itemGaugeBounds[2][4];

// One button, by its bit: held down, or pressed now.
#define ITEM_PAD_DOWN(pad, bit) ((unsigned short)(((pad)->m_press >> (bit)) & 1))
#define ITEM_PAD_HIT(pad, bit) ((unsigned short)(((pad)->m_trigger >> (bit)) & 1))

extern "C" int mnuItemStepSprites(MnuItem *self, const BedPad *bedPad)
{
    int ready = getFadeState(&((MagSystem *)self->m_sys)->m_scene) >= 5;
    if (ready == 1) {
        int *flags = &g_magGameBits->m_flags;
        *flags |= 0x40000000;
    }

    int idle = self->m_idleFrames;
    if (idle < 0x3C) {
        if (self->m_inputLock != 0 || ITEM_PAD_DOWN(bedPad, 0) || ITEM_PAD_DOWN(bedPad, 3) || ITEM_PAD_DOWN(bedPad, 10) || ITEM_PAD_DOWN(bedPad, 8)
            || ITEM_PAD_DOWN(bedPad, 1) || ITEM_PAD_DOWN(bedPad, 11) || ITEM_PAD_DOWN(bedPad, 9) || ITEM_PAD_DOWN(bedPad, 2) || ITEM_PAD_DOWN(bedPad, 4)
            || bedPad->getRightX() != 0.0f || bedPad->getRightY() != 0.0f
            || bedPad->getLeftX() != 0.0f || bedPad->getLeftY() != 0.0f
            || ITEM_PAD_DOWN(bedPad, 5) || ITEM_PAD_DOWN(bedPad, 6) || ITEM_PAD_DOWN(bedPad, 7)
            || ITEM_PAD_DOWN(bedPad, 12) || ITEM_PAD_DOWN(bedPad, 14) || ITEM_PAD_DOWN(bedPad, 13)) {
            idle = 0x3C;
        }
        self->m_idleFrames = 0x3C;
        mnuItemShow(self, 2);
    }
    if (self->m_idleFrames == 0x3B && self->m_inputLock == 0) {
        mnuItemShow(self, 1);
    }
    if (self->m_idleFrames == 0x3C && self->m_tutorialMode == 0) {
        self->m_helpReady = 1;
    }

    switch (self->m_tutorialMode) {
    case 0:
        break;
    case 1:
        if (self->m_idleFrames == 0x96 && self->m_tutorialOpen == 0) {
            self->m_tutorialOpen = 1;
            gamOpenSystemMessage(&g_gamMan, 6, -1, -1, -1, -1);
        }
        if (self->m_tutorialOpen == 1) {
            if (ITEM_PAD_HIT(bedPad, 14)) {
                self->m_tutorialOpen = 0;
            }
            if (ITEM_PAD_HIT(bedPad, 13)) {
                self->m_tutorialOpen = 0;
            }
            if (self->m_tutorialOpen == 0) {
                self->m_helpReady = 1;
                gamCloseSystemMessage(&g_gamMan);
            }
        }
        break;
    case 2:
        if (self->m_idleFrames == 0x96 && self->m_tutorialOpen == 0) {
            self->m_tutorialOpen = 1;
            gamOpenSystemMessage(&g_gamMan, 7, -1, -1, -1, -1);
        }
        if (self->m_tutorialOpen == 1) {
            if (ITEM_PAD_HIT(bedPad, 14)) {
                self->m_tutorialOpen = 0;
            }
            if (ITEM_PAD_HIT(bedPad, 13)) {
                self->m_tutorialOpen = 0;
            }
            if (self->m_tutorialOpen == 0) {
                self->m_helpReady = 1;
                gamCloseSystemMessage(&g_gamMan);
            }
        }
        break;
    }

    if (self->m_idleFrames < 0x4650) {
        self->m_idleFrames++;
    }

    int spr[2][2] = {{0x55, 0x54}, {0x57, 0x56}};
    for (int i = 0; i < 2; i++) {
        if (self->m_shown[i] < self->m_value[i]) {
            self->m_shown[i]++;
        }
        if (self->m_shown[i] > self->m_value[i]) {
            self->m_shown[i]--;
        }

        int gone = s_itemGaugeBounds[i][2] - s_itemGaugeBounds[i][0];
        int rest = 100 - self->m_shown[i];
        if (rest != 0) {
            gone = (int)((float)gone / 100.0 * (float)rest);
        } else {
            gone = 0;
        }

        MnuRpk *rpk = &self->m_rpk[0];
        itemSprX(rpk, spr[i][0], s_itemGaugeBounds[i][2] - gone - 2);
        itemSprX(rpk, spr[i][1], s_itemGaugeBounds[i][2] - gone);
        rpk->m_sprTbl[spr[i][1]].m_forceW = gone * 16;

        MnuRpk *rpk2 = rpk;
        switch (i) {
        case 0: {
            int *shown = &self->m_shown[0];
            if (*shown < self->m_value[0]) {
                itemFaceSet(rpk2, 0x10, 4, 4);
                if ((*shown & 7) == 0) {
                    sndPlaySe(&g_sndMan, 0xC);
                }
            } else {
                if (self->m_level1[0] == *shown && rpk2->m_sprTbl[0x10].m_no != 1) {
                    itemSprFrame(rpk2, 0x10, 1);
                    sndPlaySe(&g_sndMan, 0xD);
                }
                if (self->m_shown[i] < self->m_level1[i] && self->m_level2[i] <= self->m_shown[i]) {
                    itemFaceSet(&self->m_rpk[0], 0x10, 1, 1);
                }
                if (self->m_level2[i] > self->m_shown[i] && self->m_level3[i] <= self->m_shown[i]) {
                    itemFaceSet(&self->m_rpk[0], 0x10, 2, 2);
                }
                if (self->m_level3[i] > self->m_shown[i] && self->m_shown[i] > 0) {
                    MnuRpk *rpk3 = &self->m_rpk[0];
                    if (rpk3->m_sprTbl[0x10].m_no != 3) {
                        itemSprFrame(rpk3, 0x10, 3);
                    }
                }
                if (self->m_shown[i] == 0) {
                    MnuRpk *rpk3 = &self->m_rpk[0];
                    if (rpk3->m_sprTbl[0x10].m_no != 3) {
                        itemSprFrame(rpk3, 0x10, 3);
                    }
                }
            }
            break;
        }
        case 1: {
            int *shown = &self->m_shown[1];
            if (*shown < self->m_value[1]) {
                itemFaceSet(rpk2, 0x10, 5, 5);
                if ((*shown & 7) == 0) {
                    sndPlaySe(&g_sndMan, 0xC);
                }
            } else {
                if (self->m_level1[1] == *shown && rpk2->m_sprTbl[0xF].m_no != 1) {
                    itemSprFrame(rpk2, 0xF, 1);
                    sndPlaySe(&g_sndMan, 0xD);
                }
                if (self->m_shown[i] < self->m_level1[i] && self->m_level2[i] <= self->m_shown[i]) {
                    itemFaceSet(&self->m_rpk[0], 0xF, 1, 1);
                }
                if (self->m_level2[i] > self->m_shown[i] && self->m_level3[i] <= self->m_shown[i]) {
                    itemFaceSet(&self->m_rpk[0], 0xF, 2, 2);
                }
                if (self->m_level3[i] > self->m_shown[i] && self->m_shown[i] > 0) {
                    MnuRpk *rpk3 = &self->m_rpk[0];
                    if (rpk3->m_sprTbl[0xF].m_no != 3) {
                        itemSprFrame(rpk3, 0xF, 3);
                    }
                }
                if (self->m_shown[i] == 0) {
                    MnuRpk *rpk3 = &self->m_rpk[0];
                    if (rpk3->m_sprTbl[0xF].m_no != 5) {
                        itemSprFrame(rpk3, 0xF, 3);
                    }
                }
            }
            break;
        }
        }
    }

    mnuRpkStep(&self->m_rpk[0]);
    msgWinStepAll(self->m_msgWin);
    return 0;
}

extern "C" int mnuItemGetUid(MnuItem *self, int slot)
{
    if (slot < 0) {
        return 0xA00;
    }
    if (slot < 0xC) {
        return self->m_slots[slot]->m_uid;
    }
    if (slot == 0xC) {
        return self->m_subItemId;
    }
    if (slot == 0xD) {
        return self->m_weaponId;
    }
    return 0xA00;
}

extern "C" int func_001B1B80()
{
    int bit = g_magGameBits->m_flags & 0x20;

    return bit != 0;
}

extern "C" int func_001B1B98()
{
    return 0;
}


extern "C" int mnuItemStepState(MnuItem *self, const BedPad *pad)
{
    int ret;

    switch (self->m_state) {
    case 0:
        ret = mnuItemRunList(self, pad);
        if (ret == 1) {
            self->m_phase = 6;
        }
        break;
    case 1:
        mnuItemRunEquip(self, pad);
        break;
    case 2:
        mnuItemRunTarget(self, pad);
        break;
    case 8:
        func_001B3E20(self);
        break;
    case 3:
        mnuItemRunRemove(self, pad);
        break;
    case 4:
        mnuItemRunAction(self, pad);
        break;
    case 5:
        if (mnuItemReload(self) == 1) {
            self->m_phase = 6;
        }
        break;
    case 7:
        if (mnuItemRunDrop((MnuItemView *)self, pad) == 1) {
            self->m_phase = 6;
        }
        break;
    case 6:
        mnuItemRunLook((MnuItemView *)self, pad);
        break;
    case 9:
        if (mnuItemRunMakeRoom((MnuItemView *)self, pad) == 1) {
            self->m_phase = 6;
        }
        break;
    case 10:
        if (mnuItemRunExtra((MnuItemView *)self, (int)pad) == 1) {
            self->m_phase = 6;
        }
        break;
    case 11:
        if (mnuItemRunGift((MnuItemView *)self, pad) == 1) {
            self->m_phase = 6;
        }
        break;
    case 12:
        mnuItemRunGiftAction((MnuItemView *)self, pad);
        break;
    case 13:
        if (mnuItemRunGiftConfirm((MnuItemView *)self, pad) == 1) {
            self->m_phase = 6;
        }
        break;
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" int mnuItemRunList(MnuItem *self, const BedPad *pad)
{
    int dirty = 0;
    int ret = 0;
    int list = 0;
    int menu = 1;

    switch (self->m_subState) {
    case 0:
        {
            MnuRpk *rpk = &self->m_rpk[0];
            rpk->m_sprTbl[3].m_layer = 2;
            sprSetTrackNo(rpk, 3, 1);
            sprSetTrackNo(rpk, 4, 1);
            sprSetTrackNo(rpk, 5, 1);
            sprSetTrackNo(rpk, 6, 1);
            sprSetTrackNo(rpk, 7, 1);
            sprSetTrackNo(rpk, 8, 1);
            sprSetTrackNo(rpk, 9, 1);
            self->m_subState = 1;
            if (self->m_equipIdx == self->m_weaponIdx) {
                itemSprFrame(rpk, 0x50, 1);
            }
        }
        /* fallthrough */
    case 1:
        {
            MnuRpk *rpk = &self->m_rpk[0];
            itemSprFrame(rpk, 0xA, 0);
            itemSprFrame(rpk, 0xB, 0);
            rpk->m_sprTbl[0x51].m_layer = 2;
            if (self->m_equipIdx < 0) {
                self->m_rpk[0].setSprVis10(0x49, 0);
            }
            if (self->m_weaponIdx < 0) {
                self->m_rpk[0].setSprVis10(0x4B, 0);
            }
            if (self->m_cursor[list] == 3) {
                self->m_cursor[menu] = 0xC;
                if (self->m_subItemId == 0xA00) {
                    self->m_cursor[list] = 2;
                    self->m_cursor[menu] = 0;
                }
            }
            if (self->m_helpReady == 0) {
                self->m_rpk[0].setSprVis10(0x49, 0);
                self->m_rpk[0].setSprVis10(0x4B, 0);
            }
            // one pass: the loop's constants are set up before the test above
            do {
                switch (self->m_cursor[list]) {
                case 2:
                    itemSprFrame(&self->m_rpk[0], 0x51, 0);
                    itemSprPos(&self->m_rpk[0], 0x51, &g_itemCursorPos[self->m_cursor[menu]]);
                    break;
                case 3:
                    if (self->m_subItemId != 0xA00) {
                        itemSprFrame(&self->m_rpk[0], 0x51, 0);
                        itemSprPos(&self->m_rpk[0], 0x51, &g_itemCursorPos[12]);
                    }
                    break;
                }
                sprSetColorFade(&self->m_rpk[0], 0x51, 0x100, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
                dirty |= 1;
            } while (0);
            self->m_subState = 6;
        }
        break;
    case 6:
        if (self->m_helpReady == 1) {
            if (self->m_canDog2 == 1) {
                if (itemPadOn(pad, 0x10) || itemPadOn(pad, 0x40) || itemPadOn(pad, 0x80) || itemPadOn(pad, 0x20)) {
                    sndPlaySe(&g_sndMan, 1);
                    switch (self->m_cursor[list]) {
                    case 2:
                        {
                            MnuRpk *rpk = &self->m_rpk[0];
                            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
                            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
                        }
                        break;
                    case 3:
                        if (self->m_subItemId != 0xA00) {
                            itemSprFrame(&self->m_rpk[0], 0x3C, 0);
                        }
                        break;
                    }
                }
                if ((pad->m_dpadRepeat & 0x10) && self->m_cursor[list] == 2) {
                    dirty |= 3;
                    if (self->m_cursor[menu] >= 4) {
                        self->m_cursor[menu] -= 4;
                    } else {
                        self->m_cursor[menu] += 8;
                    }
                }
                if (pad->m_dpadRepeat & 0x40) {
                    switch (self->m_cursor[list]) {
                    case 0:
                        dirty |= 3;
                        if (self->m_canOpt == 1) {
                            self->m_cursor[list] = 1;
                            sprSetTrackNo(&self->m_rpk[0], 0x4B, 0);
                            break;
                        }
                        /* fallthrough */
                    case 1:
                        self->m_cursor[list] = 2;
                        self->m_cursor[menu] = 3;
                        dirty |= 3;
                        if (self->m_weaponId != 0xA00) {
                            switch (self->m_weaponId >> 9) {
                            case 5:
                                break;
                            case 6:
                                {
                                    MnuRpk *rpk = &self->m_rpk[0];
                                    itemSprFlash(rpk, 0x66);
                                    itemSprFlash(rpk, 0x67);
                                    itemSprFlash(rpk, 0x68);
                                    itemSprFlash(rpk, 0x69);
                                }
                                break;
                            }
                        }
                        break;
                    case 2:
                        dirty |= 3;
                        if (self->m_cursor[menu] < 8) {
                            self->m_cursor[menu] += 4;
                        } else {
                            self->m_cursor[menu] -= 8;
                        }
                        break;
                    }
                }
                if (pad->m_dpadRepeat & 0x80) {
                    switch (self->m_cursor[list]) {
                    case 0:
                    case 1:
                        break;
                    case 2:
                        dirty |= 3;
                        if (self->m_cursor[menu] % 4 == 0) {
                            if (self->m_cursor[menu] == 8) {
                                if (self->m_subItemId != 0xA00) {
                                    self->m_cursor[list] = 3;
                                    self->m_cursor[menu] = 0xC;
                                } else {
                                    self->m_cursor[menu] = 0xB;
                                }
                            } else {
                                self->m_cursor[menu] += 3;
                            }
                        } else {
                            self->m_cursor[menu]--;
                        }
                        break;
                    case 3:
                        {
                            self->m_cursor[list] = 2;
                            self->m_cursor[menu] = 0xB;
                            dirty |= 3;
                            MnuRpk *rpk = &self->m_rpk[0];
                            itemSprFlash(rpk, 0x66);
                            itemSprFlash(rpk, 0x67);
                            itemSprFlash(rpk, 0x68);
                            itemSprFlash(rpk, 0x69);
                        }
                        break;
                    }
                }
                if (pad->m_dpadRepeat & 0x20) {
                    switch (self->m_cursor[list]) {
                    case 0:
                    case 1:
                        break;
                    case 2:
                        dirty |= 3;
                        if (self->m_cursor[menu] % 4 == 3) {
                            if (self->m_cursor[menu] == 0xB) {
                                if (self->m_subItemId != 0xA00) {
                                    self->m_cursor[list] = 3;
                                    self->m_cursor[menu] = 0xC;
                                } else {
                                    self->m_cursor[menu] = 8;
                                }
                            } else {
                                self->m_cursor[menu] -= 3;
                            }
                        } else {
                            self->m_cursor[menu]++;
                        }
                        break;
                    case 3:
                        {
                            self->m_cursor[list] = 2;
                            self->m_cursor[menu] = 8;
                            dirty |= 3;
                            MnuRpk *rpk = &self->m_rpk[0];
                            itemSprFlash(rpk, 0x66);
                            itemSprFlash(rpk, 0x67);
                            itemSprFlash(rpk, 0x68);
                            itemSprFlash(rpk, 0x69);
                        }
                        break;
                    }
                }
                if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
                    switch (self->m_cursor[list]) {
                    case 0:
                        if (self->m_equipIdx != -1) {
                            self->m_prevState[3] = 0;
                            self->m_state = 3;
                            self->m_subState = 0;
                            sndPlaySe(&g_sndMan, 4);
                            sprSetColorFade(&self->m_rpk[0], 0x51, 3, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
                        } else {
                            sndPlaySe(&g_sndMan, 3);
                        }
                        break;
                    case 1:
                        if (self->m_weaponIdx != -1) {
                            self->m_prevState[3] = 0;
                            self->m_state = 3;
                            self->m_subState = 0;
                            sndPlaySe(&g_sndMan, 4);
                            sprSetColorFade(&self->m_rpk[0], 0x51, 3, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
                        } else {
                            sndPlaySe(&g_sndMan, 3);
                        }
                        break;
                    case 2:
                        if (mnuItemGetUid(self, self->m_cursor[menu]) != 0xA00) {
                            MnuRpk *rpk = &self->m_rpk[0];
                            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
                            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
                            self->m_state = 4;
                            self->m_prevState[4] = 0;
                            self->m_subState = 0;
                            sndPlaySe(&g_sndMan, 4);
                            sprSetColorFade(rpk, 0x51, 4, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
                        }
                        break;
                    case 3:
                        if (self->m_subItemId != 0xA00) {
                            MnuRpk *rpk = &self->m_rpk[0];
                            itemSprFrame(rpk, 0x3C, 0);
                            self->m_state = 10;
                            self->m_prevState[10] = 0;
                            self->m_subState = 0;
                            sndPlaySe(&g_sndMan, 5);
                            sprSetColorFade(rpk, 0x51, 4, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
                        }
                        break;
                    }
                }
                if ((unsigned short)((pad->m_trigger >> 13) & 1) || ((padTriggerU(pad) >> 3) & 1)) {
                    if (self->m_tutorialMode == 0) {
                        ret = 1;
                        sndPlaySe(&g_sndMan, 2);
                        ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 1;
                        ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 0;
                    }
                }
            } else {
                if ((unsigned short)((pad->m_trigger >> 13) & 1) || ((padTriggerU(pad) >> 3) & 1)) {
                    ret = 1;
                    sndPlaySe(&g_sndMan, 2);
                    ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 1;
                    ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 0;
                }
            }
        } else {
            if (self->m_tutorialDone == 1) {
                ret = 1;
                ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 1;
                ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 0;
            }
        }
        break;
    }

    if (dirty != 0) {
        if (dirty & 1) {
            switch (self->m_cursor[list]) {
            case 2:
                {
                    MnuRpk *rpk = &self->m_rpk[0];
                    itemSprFrame(rpk, 0xA, 0);
                    itemSprFrame(rpk, 0xB, 0);
                    mnuItemShowSmells((MnuItemView *)self, self->m_cursor[menu], 0);
                    mnuItemShowSmellBox((MnuItemView *)self, self->m_cursor[menu]);
                }
                break;
            case 3:
                {
                    MnuRpk *rpk = &self->m_rpk[0];
                    itemSprFrame(rpk, 0xA, 0);
                    itemSprFrame(rpk, 0xB, 0);
                    mnuItemShowSmells((MnuItemView *)self, 0xC, 0);
                    mnuItemShowSmellBox((MnuItemView *)self, self->m_cursor[menu]);
                }
                break;
            }
            switch (self->m_cursor[list]) {
            case 2:
                {
                    MnuRpk *rpk = &self->m_rpk[0];
                    mnuItemShowName((MnuItemView *)self, self->m_cursor[menu]);
                    itemSprFrame(rpk, 0x49, 0);
                    itemSprFrame(rpk, 0x4B, 0);
                    sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 1);
                    rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
                }
                break;
            case 3:
                {
                    mnuItemShowName((MnuItemView *)self, 0xC);
                    MnuRpk *rpk = &self->m_rpk[0];
                    itemSprFrame(rpk, 0x49, 0);
                    itemSprFrame(rpk, 0x4B, 0);
                    itemSprFrame(rpk, 0x3C, 1);
                }
                break;
            }
        }
        if (dirty & 2) {
            switch (self->m_cursor[list]) {
            case 2:
                {
                    MnuRpk *rpk = &self->m_rpk[0];
                    rpk->m_sprTbl[0x51].m_layer = 2;
                    sprSetTrackNo(rpk, 0x51, 1);
                    rpk->setSprVis0C(0x51, 1);
                    itemSprPos(rpk, 0x51, &g_itemSlotIconPos[self->m_cursor[list] + self->m_cursor[menu]]);
                }
                break;
            case 3:
                {
                    MnuRpk *rpk = &self->m_rpk[0];
                    rpk->m_sprTbl[0x51].m_layer = 2;
                    sprSetTrackNo(rpk, 0x51, 1);
                    rpk->setSprVis0C(0x51, 1);
                    itemSprPos(rpk, 0x51, &g_itemCursorPos[12]);
                }
                break;
            }
        }
    }
    return ret;
}

extern "C" int mnuItemRunEquip(MnuItem *self, const BedPad *pad)
{
    int dirty = 0;
    int menu = 2;

    switch (self->m_subState) {
    case 0:
    case 1:
        {
            MnuRpk *rpk = &self->m_rpk[0];
            self->m_subState = 6;
            rpk->setSprVis10(0x51, 1);
            itemSprFrame(rpk, 0x51, 1);
            dirty |= 1;
            itemSprPos(rpk, 0x51, &g_itemCursorPos[self->m_cursor[menu]]);
            sprSetTrackAndMotion(rpk, 0x2C, 0, -1);
            mnuItemDimOthers(self, 0x10000);
        }
        break;
    case 6:
        break;
    case 12:
        {
            MnuRpk *rpk = &self->m_rpk[0];
            self->m_state = self->m_prevState[self->m_state];
            self->m_subState = 0;
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            sprHide(rpk, 0x2C);
            mnuItemDimOthers(self, 0x10008);
        }
        break;
    }

    if ((itemPadOn(pad, 0x10)) || (itemPadOn(pad, 0x40)) || (itemPadOn(pad, 0x80)) || (itemPadOn(pad, 0x20))) {
        sndPlaySe(&g_sndMan, 1);
        MnuRpk *rpk = &self->m_rpk[0];
        sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
        rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
    }

    if (pad->m_dpadRepeat & 0x10) {
        dirty |= 1;
        if (self->m_cursor[menu] >= 4) {
            self->m_cursor[menu] -= 4;
        }
    }

    if (pad->m_dpadRepeat & 0x40) {
        dirty |= 1;
        if (self->m_cursor[menu] < 8) {
            self->m_cursor[menu] += 4;
        } else {
            self->m_state = 3;
            self->m_prevState[3] = 1;
            self->m_subState = 0;
            self->m_rpk[0].m_sprTbl[0x51].m_vis10 = 0;
        }
    }

    if (pad->m_dpadRepeat & 0x80) {
        if ((self->m_cursor[menu] & 3) == 0) {
            self->m_state = 3;
            self->m_prevState[3] = 1;
            self->m_subState = 0;
            self->m_rpk[0].m_sprTbl[0x51].m_vis10 = 0;
        } else {
            dirty |= 1;
            self->m_cursor[menu] -= 1;
        }
    }

    if (pad->m_dpadRepeat & 0x20) {
        if ((self->m_cursor[menu] % 4) == 3) {
            self->m_state = 3;
            self->m_prevState[3] = 1;
            self->m_subState = 0;
            self->m_rpk[0].m_sprTbl[0x51].m_vis10 = 0;
        } else {
            dirty |= 1;
            self->m_cursor[menu] += 1;
        }
    }

    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        if (self->m_equipIdx != self->m_cursor[menu]) {
            if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[menu], 0x10000) == 1) {
                sndPlaySe(&g_sndMan, 4);
                dirty |= 2;
                self->m_equipIdx = self->m_cursor[menu];
                gamEquipItem(&g_gamMan, self->m_slots[self->m_equipIdx]->m_uid);
                self->m_subState = 12;
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        }
    }

    if ((unsigned short)((pad->m_trigger >> 13) & 1)) {
        self->m_subState = 12;
        sndPlaySe(&g_sndMan, 2);
    }

    if (dirty != 0) {
        if (dirty & 1) {
            MnuRpk *rpk = &self->m_rpk[0];
            mnuItemShowName((MnuItemView *)self, self->m_cursor[menu]);
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            rpk->m_sprTbl[0x51].m_layer = 2;
            sprSetTrackNo(rpk, 0x51, 1);
            rpk->setSprVis0C(0x51, 1);
            itemSprPos(rpk, 0x51, &g_itemCursorPos[self->m_cursor[menu]]);
        }
        if (dirty & 2) {
            MnuRpk *rpk = &self->m_rpk[0];
            int on = 1;
            register MnuSpriteTrack *icon PS2_REG("$6") = mnuItemGetTracks(self, self->m_slots[self->m_equipIdx]->m_uid);
            sprSetTracks(rpk, 0x49, icon);
            rpk->m_sprTbl[0x49].m_iconId = mnuItemGetIcon(self, self->m_slots[self->m_equipIdx]->m_uid);
            rpk->setSprVis0C(0x49, on);
            rpk->setSprVis10(0x49, on);
            if (self->m_equipIdx == self->m_weaponIdx) {
                itemSprFrame(rpk, 0x50, 1);
            } else {
                itemSprFrame(rpk, 0x50, 0);
            }
            rpk->m_sprTbl[0x4F].m_layer = 2;
            rpk->setSprVis10(0x4F, 1);
            sprSetTrackNo(rpk, 0x4F, 1);
            rpk->setSprVis0C(0x4F, 1);
            itemSprXyz(rpk, 0x4F, g_itemSlotIconPos[self->m_cursor[menu] + 2].x, g_itemSlotIconPos[self->m_cursor[menu] + 2].y,
                       g_itemSlotIconPos[self->m_cursor[menu] + 2].z);
        }
    }

    return 0;
}

extern "C" int mnuItemRunTarget(MnuItem *self, const BedPad *pad)
{
    int dirty = 0;
    int menu = 5;

    switch (self->m_subState) {
    case 0:
        func_001B1B98();
        /* fallthrough */
    case 1: {
        MnuRpk *rpk = &self->m_rpk[0];
        self->m_subState = 6;
        sprSetTrackAndMotion(rpk, 0x51, 1, -1);
        itemSprPos(rpk, 0x51, &g_itemCursorPos[self->m_cursor[menu]]);
        sprSetTrackAndMotion(rpk, 0x2C, 0, -1);
        itemSprRgba(rpk, 0x6A, 0x80, 0x80, 0x80, 0x80);
        itemSprXyz(rpk, 0x6A, 0x1560, 0xE60, 0x10);
        register int no PS2_REG("$5") = 0x6A;
        register int key PS2_REG("$6") = 0;
        sprSetTrackAndMotion(rpk, no, key, -1);
        itemSprFrame(rpk, 0x63, 1);
        rpk->setSprVis10(0x63, 1);
        itemSprFrame(rpk, 0x64, 1);
        rpk->setSprVis10(0x64, 1);
        itemSprFrame(rpk, 0x65, 1);
        rpk->setSprVis10(0x65, 1);
        itemSprRgba(rpk, 0x6F, 0x80, 0x80, 0x80, 0x80);
        itemSprRgba(rpk, 0x70, 0x80, 0x80, 0x80, 0x80);
        itemSprRgba(rpk, 0x71, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x6F, 1);
        rpk->setSprVis10(0x70, 1);
        rpk->setSprVis10(0x71, 1);
        dirty |= 1;
        mnuItemDimOthers(self, 8);
        break;
    }
    case 6:
        if (itemPadOn(pad, 0x10) || itemPadOn(pad, 0x40) || itemPadOn(pad, 0x80) || itemPadOn(pad, 0x20)) {
            MnuRpk *rpk = &self->m_rpk[0];
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            sndPlaySe(&g_sndMan, 1);
        }
        if (pad->m_dpadRepeat & 0x10) {
            dirty |= 1;
            if (self->m_cursor[menu] >= 4) {
                self->m_cursor[menu] -= 4;
            }
        }
        if (pad->m_dpadRepeat & 0x40) {
            if (self->m_cursor[menu] < 8) {
                dirty |= 1;
                self->m_cursor[menu] += 4;
            } else if (self->m_tutorialMode == 0) {
                dirty |= 1;
                self->m_state = 3;
                self->m_prevState[3] = 2;
                self->m_subState = 0;
                self->m_rpk[0].setSprVis10(0x51, 0);
            }
        }
        if (pad->m_dpadRepeat & 0x80) {
            if ((self->m_cursor[menu] & 3) == 0) {
                switch (self->m_tutorialMode) {
                case 1:
                    break;
                case 0:
                case 2:
                    self->m_state = 8;
                    self->m_prevState[8] = 2;
                    self->m_subState = 0;
                    self->m_rpk[0].setSprVis10(0x51, 0);
                    break;
                }
            } else {
                dirty |= 1;
                self->m_cursor[menu]--;
            }
        }
        if (pad->m_dpadRepeat & 0x20) {
            if (self->m_cursor[menu] % 4 == 3) {
                if (self->m_tutorialMode == 0) {
                    self->m_state = 3;
                    self->m_prevState[3] = 2;
                    self->m_subState = 0;
                    self->m_rpk[0].setSprVis10(0x51, 0);
                }
            } else {
                dirty |= 1;
                self->m_cursor[menu]++;
            }
        }
        if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
            if (self->m_weaponIdx != self->m_cursor[menu]) {
                if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[menu], 8) == 1) {
                    switch (self->m_tutorialMode) {
                    case 0:
                        dirty |= 2;
                        self->m_weaponIdx = self->m_cursor[menu];
                        gamSetFindTarget(&g_gamMan, mnuItemGetUid(self, self->m_weaponIdx));
                        self->m_subState = 12;
                        sndPlaySe(&g_sndMan, 4);
                        break;
                    case 1:
                        if (mnuItemGetUid(self, self->m_cursor[menu]) == 0xB93) {
                            self->m_tutorialDone = 1;
                            dirty |= 2;
                            self->m_weaponIdx = self->m_cursor[menu];
                            gamSetFindTarget(&g_gamMan, mnuItemGetUid(self, self->m_weaponIdx));
                            self->m_subState = 12;
                            sndPlaySe(&g_sndMan, 4);
                        }
                        break;
                    case 2:
                        break;
                    }
                } else {
                    sndPlaySe(&g_sndMan, 3);
                }
            }
        }
        if ((padTriggerU(pad) >> 13) & 1) {
            self->m_subState = 12;
            sndPlaySe(&g_sndMan, 2);
        }
        break;
    case 12: {
        MnuRpk *rpk = &self->m_rpk[0];
        self->m_state = self->m_prevState[self->m_state];
        self->m_subState = 0;
        sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
        rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        sprHide(rpk, 0x2C);
        sprHide(rpk, 0x6A);
        rpk->setSprVis10(0x63, 0);
        rpk->setSprVis10(0x64, 0);
        rpk->setSprVis10(0x65, 0);
        rpk->setSprVis10(0x6F, 0);
        rpk->setSprVis10(0x70, 0);
        rpk->setSprVis10(0x71, 0);
        mnuItemDimOthers(self, 0x10008);
        break;
    }
    }

    if (dirty != 0) {
        if (dirty & 1) {
            MnuRpk *rpk = &self->m_rpk[0];
            mnuItemShowName((MnuItemView *)self, self->m_cursor[menu]);
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            rpk->m_sprTbl[0x51].m_layer = 2;
            itemSprFrame(rpk, 0x51, 1);
            itemSprPos(rpk, 0x51, &g_itemCursorPos[self->m_cursor[menu]]);
            mnuItemShowSmells((MnuItemView *)self, self->m_cursor[menu], 0);
        }
        if (dirty & 2) {
            MnuRpk *rpk = &self->m_rpk[0];
            int on = 1;
            sprSetTracks(rpk, 0x4B, mnuItemGetTracks(self, mnuItemGetUid(self, self->m_weaponIdx)));
            rpk->m_sprTbl[0x4B].m_iconId = mnuItemGetIcon(self, mnuItemGetUid(self, self->m_weaponIdx));
            rpk->setSprVis0C(0x4B, on);
            rpk->setSprVis10(0x4B, on);
            if (self->m_equipIdx == self->m_weaponIdx) {
                itemSprFrame(rpk, 0x50, 3);
            } else {
                itemSprFrame(rpk, 0x50, 2);
            }
            rpk->m_sprTbl[0x50].m_layer = 2;
            rpk->setSprVis10(0x50, 1);
            itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_cursor[menu] + 2].x, g_itemSlotIconPos[self->m_cursor[menu] + 2].y,
                       g_itemSlotIconPos[self->m_cursor[menu] + 2].z);
        }
    }

    return 0;
}

extern "C" int func_001B3E20(MnuItem *)
{
    return 0;
}


// Flashes a sprite from g_itemClearWhiteRgba to the colour it has now.
extern "C" int mnuItemRunRemove(MnuItem *self, const BedPad *pad)
{
    int dirty = 0;
    int menu = 2;

    switch (self->m_prevState[3]) {
    case 1:
        menu = 2;
        break;
    case 2:
        menu = 5;
        break;
    }

    switch (self->m_subState) {
    case 0:
        self->m_subState = 6;
        switch (self->m_cursor[0]) {
        case 0: {
            MnuRpk *rpk = &self->m_rpk[0];
            sprSetTrackAndMotion(rpk, 0x2C, 1, -1);
            sprSetTrackAndMotion(rpk, 0x2D, 2, -1);
            break;
        }
        case 1: {
            MnuRpk *rpk = &self->m_rpk[0];
            sprSetTrackAndMotion(rpk, 0x2E, 1, -1);
            sprSetTrackAndMotion(rpk, 0x2F, 2, -1);
            break;
        }
        }
        dirty |= 1;
        break;
    case 6:
        break;
    case 12: {
        MnuRpk *rpk = &self->m_rpk[0];
        switch (self->m_cursor[0]) {
        case 0:
            sprFadeOut(rpk, 0x2C, 6);
            sprFadeOut(rpk, 0x2D, 6);
            break;
        case 1:
            sprFadeOut(rpk, 0x2E, 6);
            sprFadeOut(rpk, 0x2F, 6);
            break;
        }
        self->m_state = self->m_prevState[3];
        self->m_subState = 6;
        break;
    }
    }

    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        switch (self->m_cursor[0]) {
        case 0:
            sndPlaySe(&g_sndMan, 4);
            dirty |= 2;
            self->m_subState = 12;
            gamEquipItem(&g_gamMan, 0xA00);
            if (self->m_weaponIdx != -1) {
                if (self->m_equipIdx == self->m_weaponIdx) {
                    itemSprFrame(&self->m_rpk[0], 0x50, 0);
                }
            }
            self->m_equipIdx = -1;
            break;
        case 1:
            sndPlaySe(&g_sndMan, 4);
            dirty |= 2;
            self->m_subState = 12;
            gamSetFindTarget(&g_gamMan, 0xA00);
            self->m_weaponIdx = -1;
            if (self->m_weaponId != 0xA00) {
                switch (self->m_weaponId >> 9) {
                case 5:
                    break;
                case 6: {
                    MnuRpk *rpk = &self->m_rpk[0];
                    itemSprFlash(rpk, 0x66);
                    itemSprFlash(rpk, 0x67);
                    itemSprFlash(rpk, 0x68);
                    itemSprFlash(rpk, 0x69);
                    break;
                }
                }
                self->m_weaponId = 0xA00;
            }
            break;
        }
    }

    if ((padTriggerU(pad) >> 13) & 1) {
        self->m_subState = 12;
        sndPlaySe(&g_sndMan, 2);
    }

    if (dirty != 0) {
        if (dirty & 2) {
            int list = 0;
            switch (self->m_cursor[list]) {
            case 0: {
                MnuRpk *rpk = &self->m_rpk[0];
                itemSprFrame(rpk, 0xA, 0);
                sprFadeOut(rpk, 0x49, 6);
                itemSprLayer(rpk, 0x4F, 2);
                rpk->setSprVis10(0x4F, 0);
                itemSprFrame(rpk, 0x4F, 1);
                itemSprXyz(rpk, 0x4F, g_itemSlotIconPos[self->m_cursor[menu] + 2].x, g_itemSlotIconPos[self->m_cursor[menu] + 2].y,
                           g_itemSlotIconPos[self->m_cursor[menu] + 2].z);
                break;
            }
            case 1: {
                MnuRpk *rpk = &self->m_rpk[0];
                itemSprFrame(rpk, 0xB, 0);
                sprFadeOut(rpk, 0x4B, 6);
                itemSprLayer(rpk, 0x50, 2);
                rpk->setSprVis10(0x50, 0);
                itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_cursor[menu] + 2].x, g_itemSlotIconPos[self->m_cursor[menu] + 2].y,
                           g_itemSlotIconPos[self->m_cursor[menu] + 2].z);
                break;
            }
            }
        }
    }

    return 0;
}

// Can the item in this slot be given to the dog now?
static inline int itemDogReady(const MnuItem *it, int slot)
{
    int ok = 1;
    if (((GamUnqC0_B0 *)it->m_slots[slot]->m_unq)->m_itemAttrs[2] == 3) {
        ok = D_007A3294 == 1;
    }
    return ok;
}

extern "C" int mnuItemRunAction(MnuItem *self, const BedPad *pad)
{
    int dirty = 0;
    int list = 0;
    int item = 1;
    int menu = 3;

    switch (self->m_subState) {
    case 0:
        self->m_cursor[3] = 0;
        /* fallthrough */
    case 1:
        self->m_subState = 6;
        if (mnuItemGetUid(self, self->m_cursor[item]) == 0xA00) {
            self->m_subState = 12;
        } else {
            MnuRpk *rpk = &self->m_rpk[0];
            self->m_optSpr[0] = 0x21;
            self->m_optSpr[1] = 0x1E;
            self->m_optSpr[2] = 0x22;
            self->m_optSpr[3] = 0x1F;
            self->m_optSpr[4] = 0x20;
            self->m_optSpr[5] = -1;
            sprSetTrackAndMotion(rpk, 0x13, 1, -1);
            sprSetTrackAndMotion(rpk, 0x14, 1, -1);
            sprSetTrackAndMotion(rpk, 0x15, 1, -1);
            sprSetTrackAndMotion(rpk, 0x16, 1, -1);
            sprSetTrackAndMotion(rpk, 0x17, 1, -1);
            sprSetTrackAndMotion(rpk, 0x18, 1, -1);
            sprSetTrackAndMotion(rpk, 0x19, 1, -1);
            sprSetTrackAndMotion(rpk, 0x1A, 1, -1);
            sprSetTrackAndMotion(rpk, 0x1B, 1, -1);
            sprSetTrackAndMotion(rpk, 0x1C, 1, -1);
            sprSetTrackAndMotion(rpk, 0x1D, 1, -1);
            if (self->m_cursor[list] == 3) {
                sprFadeInWithTrack(rpk, 0x1E, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                sprFadeInWithTrack(rpk, 0x22, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                if (self->m_weaponIdx != self->m_cursor[item]) {
                    sprFadeInWithTrack(rpk, 0x21, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                } else {
                    sprFadeInWithTrack(rpk, 0x21, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                }
                sprFadeInWithTrack(rpk, 0x20, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                sprFadeInWithTrack(rpk, 0x1F, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
            } else {
                g_itemSelColorPtr = g_sprDimWhiteRgba;
                if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x4000) == 1 && self->m_dropMode == 0) {
                    if (self->m_equipIdx != self->m_cursor[item]) {
                        g_itemSelColorPtr = g_sprOpaqueWhiteRgba;
                    }
                    if (((GamUnqC0_B0 *)self->m_slots[self->m_cursor[item]]->m_unq)->m_itemAttrs[2] == 3) {
                        if (D_007A3294 != 1) {
                            g_itemSelColorPtr = g_sprDimWhiteRgba;
                        }
                    }
                }
                sprFadeInWithTrack(&self->m_rpk[0], 0x1E, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_itemSelColorPtr);
                if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x10000) == 1 && D_007A3210 != 7) {
                    g_itemSelColorPtr = g_sprDimWhiteRgba;
                    if (self->m_equipIdx != self->m_cursor[item]) {
                        if (self->m_dropMode == 0 && self->m_canDog == 1) {
                            g_itemSelColorPtr = g_sprOpaqueWhiteRgba;
                        }
                        sprFadeInWithTrack(&self->m_rpk[0], 0x22, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_itemSelColorPtr);
                    } else {
                        if (self->m_dropMode == 0 && self->m_canDog == 1) {
                            g_itemSelColorPtr = g_sprOpaqueWhiteRgba;
                        }
                        self->m_optSpr[2] = 0x23;
                        sprFadeInWithTrack(&self->m_rpk[0], 0x23, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_itemSelColorPtr);
                    }
                } else {
                    sprFadeInWithTrack(&self->m_rpk[0], 0x22, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                }
                if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 8) == 1) {
                    g_itemSelColorPtr = g_sprDimWhiteRgba;
                    if (self->m_weaponIdx != self->m_cursor[item]) {
                        if (self->m_dropMode == 0 && self->m_canOpt2 == 1) {
                            g_itemSelColorPtr = g_sprOpaqueWhiteRgba;
                        }
                        sprFadeInWithTrack(&self->m_rpk[0], 0x21, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_itemSelColorPtr);
                    } else {
                        if (self->m_dropMode == 0 && self->m_canOpt2 == 1) {
                            g_itemSelColorPtr = g_sprOpaqueWhiteRgba;
                        }
                        self->m_optSpr[0] = 0x24;
                        sprFadeInWithTrack(&self->m_rpk[0], 0x24, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_itemSelColorPtr);
                    }
                } else {
                    sprFadeInWithTrack(&self->m_rpk[0], 0x21, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                }
                if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x3000000) == 1 || mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x1000000) == 1) {
                    sprFadeInWithTrack(&self->m_rpk[0], 0x20, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                } else if (self->m_equipIdx != self->m_cursor[item] && self->m_weaponIdx != self->m_cursor[item]) {
                    g_itemSelColorPtr = g_sprDimWhiteRgba;
                    if (self->m_equipIdx != self->m_cursor[item] && self->m_weaponIdx != self->m_cursor[item]) {
                        g_itemSelColorPtr = g_sprOpaqueWhiteRgba;
                    }
                    sprFadeInWithTrack(&self->m_rpk[0], 0x20, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_itemSelColorPtr);
                } else {
                    sprFadeInWithTrack(&self->m_rpk[0], 0x20, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                }
                sprFadeInWithTrack(&self->m_rpk[0], 0x1F, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
#ifdef ROR_ENHANCE
                if (g_enhance.menu != 0.0f) {
                    // the first action that can be chosen, by the tests above
                    int slot = self->m_cursor[item];
                    int idle = self->m_dropMode == 0;
                    if (idle && self->m_canDog == 1 && D_007A3210 != 7 && self->m_equipIdx != slot
                        && mnuItemCheckFlag((MnuItemView *)self, slot, 0x10000) == 1) {
                        self->m_cursor[menu] = 2;
                    } else if (idle && self->m_equipIdx != slot && mnuItemCheckFlag((MnuItemView *)self, slot, 0x4000) == 1
                               && itemDogReady(self, slot) == 1) {
                        self->m_cursor[menu] = 1;
                    } else if (idle && self->m_canOpt2 == 1 && mnuItemCheckFlag((MnuItemView *)self, slot, 8) == 1) {
                        self->m_cursor[menu] = 0;
                    } else {
                        self->m_cursor[menu] = 3;
                    }
                }
#endif
            }
            dirty |= 1;
        }
        break;
    case 6:
#ifdef ROR_ENHANCE
        if (g_enhance.menu != 0.0f) {
            // up from the first goes to the last, down from the last to the first
            int to = -1;
            if ((pad->m_dpadRepeat & 0x10) && self->m_cursor[menu] == 0) to = 4;
            if ((pad->m_dpadRepeat & 0x40) && self->m_cursor[menu] == 4) to = 0;
            if (to >= 0) {
                sprSetTrackNo(&self->m_rpk[0], self->m_optSpr[self->m_cursor[menu]], 0);
                self->m_cursor[menu] = to;
                dirty |= 1;
                sndPlaySe(&g_sndMan, 1);
                break;
            }
        }
#endif
        if (pad->m_dpadRepeat & 0x10) {
            if (self->m_cursor[menu] > 0) {
                sprSetTrackNo(&self->m_rpk[0], self->m_optSpr[self->m_cursor[menu]], 0);
            }
        }
        if (pad->m_dpadRepeat & 0x40) {
            if (self->m_optSpr[self->m_cursor[menu] + 1] != -1) {
                sprSetTrackNo(&self->m_rpk[0], self->m_optSpr[self->m_cursor[menu]], 0);
            }
        }
        if (pad->m_dpadRepeat & 0x10) {
            if (self->m_cursor[menu] > 0) {
                self->m_cursor[menu]--;
                dirty |= 1;
                sndPlaySe(&g_sndMan, 1);
            }
        }
        if (pad->m_dpadRepeat & 0x40) {
            if (self->m_optSpr[self->m_cursor[menu] + 1] != -1) {
                self->m_cursor[menu]++;
                dirty |= 1;
                sndPlaySe(&g_sndMan, 1);
            }
        }
        if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
            switch (self->m_optSpr[self->m_cursor[3]]) {
            case 0x21:
            case 0x24:
                if (self->m_dropMode == 1 || self->m_canOpt2 != 1) {
                    sndPlaySe(&g_sndMan, 3);
                } else if (self->m_cursor[list] == 2) {
                    if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 8) == 1) {
                        MnuRpk *rpk = &self->m_rpk[0];
                        if (self->m_weaponIdx != self->m_cursor[item]) {
                            sndPlaySe(&g_sndMan, 4);
                            dirty |= 0x20;
                            self->m_weaponIdx = self->m_cursor[item];
                            self->m_weaponId = mnuItemGetUid(self, self->m_weaponIdx);
                            gamSetFindTarget(&g_gamMan, mnuItemGetUid(self, self->m_weaponIdx));
                            sprFadeOut(rpk, self->m_optSpr[0], 6);
                            self->m_optSpr[0] = 0x24;
                            sprFadeInWithTrack(rpk, 0x24, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x3000000) != 1 && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x1000000) != 1 && self->m_equipIdx != self->m_cursor[item]) {
                                sprSetColorFade(rpk, 0x20, 4, 0xA, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                            }
                        } else {
                            sndPlaySe(&g_sndMan, 0xF);
                            gamSetFindTarget(&g_gamMan, 0xA00);
                            self->m_weaponIdx = -1;
                            sprFadeOut(rpk, self->m_optSpr[0], 6);
                            self->m_optSpr[0] = 0x21;
                            sprFadeInWithTrack(rpk, 0x21, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            self->m_weaponId = 0xA00;
                            dirty |= 0x80;
                            if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x3000000) != 1 && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x1000000) != 1 && self->m_equipIdx != self->m_cursor[item]) {
                                sprSetColorFade(rpk, 0x20, 4, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            }
                        }
                    } else {
                        sndPlaySe(&g_sndMan, 3);
                    }
                }
                break;
            case 0x1E:
                if (self->m_dropMode != 1 && self->m_cursor[list] != 3 && self->m_equipIdx != self->m_cursor[item]
                    && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x4000) == 1) {
                    if (itemDogReady(self, self->m_cursor[item]) == 1) {
                        int ok = 0;
                        if ((mnuItemGetUid(self, self->m_cursor[item]) != 0xA3F && mnuItemGetUid(self, self->m_cursor[item]) != 0xA42) || gamFindBullets(&g_gamMan, 0) != 0) {
                            ok = 1;
                        }
                        if (ok == 1) {
                            self->m_subState = 13;
                            dirty |= 2;
                            sndPlaySe(&g_sndMan, 4);
                            sprFadeInWithTrack(&self->m_rpk[0], 0x1E, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                        } else {
                            sndPlaySe(&g_sndMan, 3);
                        }
                    } else {
                        sndPlaySe(&g_sndMan, 3);
                    }
                } else {
                    sndPlaySe(&g_sndMan, 3);
                }
                break;
            case 0x22:
            case 0x23:
                if (self->m_dropMode != 1 && self->m_canDog == 1 && self->m_cursor[list] != 3
                    && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x10000) == 1 && g_gamMan.m_chapter != 7) {
                    if (self->m_equipIdx != self->m_cursor[item]) {
                        MnuRpk *rpk = &self->m_rpk[0];
                        dirty |= 0x10;
                        self->m_equipIdx = self->m_cursor[item];
                        gamEquipItem(&g_gamMan, self->m_slots[self->m_equipIdx]->m_uid);
                        sndPlaySe(&g_sndMan, 4);
                        sprFadeOut(rpk, self->m_optSpr[2], 6);
                        self->m_optSpr[2] = 0x23;
                        sprFadeInWithTrack(rpk, 0x23, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                        if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x3000000) != 1 && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x1000000) != 1 && self->m_weaponIdx != self->m_cursor[item]) {
                            sprSetColorFade(rpk, 0x20, 4, 0xA, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                        }
                        if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x4000) == 1 && self->m_dropMode == 0) {
                            sprSetColorFade(rpk, 0x1E, 4, 0xA, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                        }
                    } else {
                        gamEquipItem(&g_gamMan, 0xA00);
                        dirty |= 0x40;
                        sndPlaySe(&g_sndMan, 0xF);
                        if (self->m_equipIdx == self->m_weaponIdx) {
                            itemSprFrame(&self->m_rpk[0], 0x50, 1);
                        } else {
                            itemSprFrame(&self->m_rpk[0], 0x50, 0);
                        }
                        MnuRpk *rpk = &self->m_rpk[0];
                        self->m_equipIdx = -1;
                        sprFadeOut(rpk, self->m_optSpr[2], 6);
                        self->m_optSpr[2] = 0x22;
                        sprFadeInWithTrack(rpk, 0x22, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                        if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x3000000) != 1 && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x1000000) != 1 && self->m_weaponIdx != self->m_cursor[item]) {
                            sprSetColorFade(rpk, 0x20, 4, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                        }
                        if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x4000) == 1 && self->m_dropMode == 0) {
                            sprSetColorFade(rpk, 0x1E, 4, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                        }
                    }
                } else {
                    sndPlaySe(&g_sndMan, 3);
                }
                break;
            case 0x1F:
                if (self->m_cursor[list] != 3) {
                    self->m_subState = 15;
                    dirty |= 2;
                    sndPlaySe(&g_sndMan, 4);
                } else {
                    sndPlaySe(&g_sndMan, 3);
                }
                break;
            case 0x20:
                if (self->m_cursor[list] == 3 || mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x3000000) == 1 || mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[item], 0x1000000) == 1) {
                    sndPlaySe(&g_sndMan, 3);
                } else if (self->m_equipIdx != self->m_cursor[item] && self->m_weaponIdx != self->m_cursor[item]) {
                    self->m_subState = 16;
                    sndPlaySe(&g_sndMan, 4);
                } else if (self->m_cursor[item] != -1) {
                    sndPlaySe(&g_sndMan, 3);
                }
                break;
            }
        }
        if ((padTriggerU(pad) >> 13) & 1) {
            self->m_subState = 12;
            dirty |= 2;
            sndPlaySe(&g_sndMan, 2);
        }
        break;
    case 12: {
        MnuRpk *rpk = &self->m_rpk[0];
        sprFadeOut(rpk, 0x13, 6);
        sprFadeOut(rpk, 0x14, 6);
        sprFadeOut(rpk, 0x15, 6);
        sprFadeOut(rpk, 0x16, 6);
        sprFadeOut(rpk, 0x17, 6);
        sprFadeOut(rpk, 0x18, 6);
        sprFadeOut(rpk, 0x19, 6);
        sprFadeOut(rpk, 0x1A, 6);
        sprFadeOut(rpk, 0x1B, 6);
        sprFadeOut(rpk, 0x1C, 6);
        sprFadeOut(rpk, 0x1D, 6);
        sprFadeOut(rpk, self->m_optSpr[0], 6);
        sprFadeOut(rpk, self->m_optSpr[1], 6);
        sprFadeOut(rpk, self->m_optSpr[2], 6);
        sprFadeOut(rpk, self->m_optSpr[3], 6);
        sprFadeOut(rpk, self->m_optSpr[4], 6);
        self->m_state = self->m_prevState[self->m_state];
        self->m_subState = 1;
        break;
    }
    case 13: {
        MnuRpk *rpk = &self->m_rpk[0];
        sprFadeOut(rpk, 0x13, 6);
        sprFadeOut(rpk, 0x14, 6);
        sprFadeOut(rpk, 0x15, 6);
        sprFadeOut(rpk, 0x16, 6);
        sprFadeOut(rpk, 0x17, 6);
        sprFadeOut(rpk, 0x18, 6);
        sprFadeOut(rpk, 0x19, 6);
        sprFadeOut(rpk, 0x1A, 6);
        sprFadeOut(rpk, 0x1B, 6);
        sprFadeOut(rpk, 0x1C, 6);
        sprFadeOut(rpk, 0x1D, 6);
        sprFadeOut(rpk, self->m_optSpr[0], 6);
        sprFadeOut(rpk, self->m_optSpr[1], 6);
        sprFadeOut(rpk, self->m_optSpr[2], 6);
        sprFadeOut(rpk, self->m_optSpr[3], 6);
        sprFadeOut(rpk, self->m_optSpr[4], 6);
        self->m_subState = 14;
    }
        /* fallthrough */
    case 14:
        self->m_prevState[5] = 4;
        self->m_state = 5;
        self->m_subState = 0;
        break;
    case 15:
        self->m_rpk[0].setSprVis0C(self->m_optSpr[0], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[1], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[2], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[3], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[4], 0);
        self->m_state = 6;
        self->m_prevState[6] = 4;
        self->m_subState = 0;
        break;
    case 16:
        self->m_rpk[0].setSprVis0C(self->m_optSpr[0], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[1], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[2], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[3], 0);
        self->m_rpk[0].setSprVis0C(self->m_optSpr[4], 0);
        self->m_state = 7;
        self->m_prevState[7] = 4;
        self->m_subState = 0;
        break;
    }

    if (dirty != 0) {
        if (dirty & 1) {
            sprSetTrackNo(&self->m_rpk[0], self->m_optSpr[self->m_cursor[menu]], 3);
            self->m_rpk[0].setSprVis0C(self->m_optSpr[self->m_cursor[menu]], 1);
#ifdef ROR_ENHANCE
            ror_enhance_choose(&self->m_rpk[0].m_sprTbl[self->m_optSpr[self->m_cursor[menu]]]);
#endif
        }
        if (dirty & 0x10) {
            MnuRpk *rpk = &self->m_rpk[0];
            sprSetTracks(rpk, 0x49, mnuItemGetTracks(self, self->m_slots[self->m_equipIdx]->m_uid));
            rpk->m_sprTbl[0x49].m_iconId = mnuItemGetIcon(self, self->m_slots[self->m_equipIdx]->m_uid);
            rpk->setSprVis0C(0x49, 1);
            rpk->setSprVis10(0x49, 1);
            sprFadeInWithTrack(rpk, 0x49, 1, 6, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
            if (self->m_equipIdx == self->m_weaponIdx) {
                itemSprFrame(rpk, 0x50, 1);
            } else {
                itemSprFrame(rpk, 0x50, 0);
            }
            itemSprLayer(rpk, 0x4F, 2);
            rpk->setSprVis10(0x4F, 1);
            itemSprFrame(rpk, 0x4F, 1);
            itemSprXyz(rpk, 0x4F, g_itemSlotIconPos[self->m_cursor[item] + 2].x, g_itemSlotIconPos[self->m_cursor[item] + 2].y,
                       g_itemSlotIconPos[self->m_cursor[item] + 2].z);
            itemSprRgba(rpk, 0x4F, 0x80, 0x80, 0x80, 0x80);
        }
        if (dirty & 0x40) {
            MnuRpk *rpk = &self->m_rpk[0];
            itemSprFrame(rpk, 0xA, 0);
            sprFadeOut(rpk, 0x49, 6);
            itemSprLayer(rpk, 0x4F, 2);
            rpk->setSprVis10(0x4F, 0);
            itemSprFrame(rpk, 0x4F, 1);
            itemSprXyz(rpk, 0x4F, g_itemSlotIconPos[self->m_cursor[item] + 2].x, g_itemSlotIconPos[self->m_cursor[item] + 2].y,
                       g_itemSlotIconPos[self->m_cursor[item] + 2].z);
        }
        if (dirty & 0x20) {
            MnuRpk *rpk = &self->m_rpk[0];
            sprSetTracks(rpk, 0x4B, mnuItemGetTracks(self, mnuItemGetUid(self, self->m_weaponIdx)));
            rpk->m_sprTbl[0x4B].m_iconId = mnuItemGetIcon(self, mnuItemGetUid(self, self->m_weaponIdx));
            rpk->setSprVis0C(0x4B, 1);
            rpk->setSprVis10(0x4B, 1);
            sprFadeInWithTrack(rpk, 0x4B, 1, 6, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
            if (self->m_equipIdx == self->m_weaponIdx) {
                itemSprFrame(rpk, 0x50, 3);
            } else {
                itemSprFrame(rpk, 0x50, 2);
            }
            itemSprLayer(rpk, 0x50, 2);
            rpk->setSprVis10(0x50, 1);
            itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_cursor[item] + 2].x, g_itemSlotIconPos[self->m_cursor[item] + 2].y,
                       g_itemSlotIconPos[self->m_cursor[item] + 2].z);
            itemSprRgba(rpk, 0x50, 0x80, 0x80, 0x80, 0x80);
        }
        if (dirty & 0x80) {
            MnuRpk *rpk = &self->m_rpk[0];
            itemSprFrame(rpk, 0xB, 0);
            sprFadeOut(rpk, 0x4B, 6);
            itemSprLayer(rpk, 0x50, 2);
            rpk->setSprVis10(0x50, 0);
            itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_cursor[item] + 2].x, g_itemSlotIconPos[self->m_cursor[item] + 2].y,
                       g_itemSlotIconPos[self->m_cursor[item] + 2].z);
        }
    }

    return 0;
}

extern "C" int mnuItemReload(MnuItem *self)
{
    int run = 0;
    int ret = 0;
    int menu = 1;

    switch (self->m_subState) {
    case 0:
    case 1:
        self->m_gunBullets = gamGetBullets(&g_gamMan);
        self->m_gunIdx = gamFindEquippedSlot(&g_gamMan, self->m_slots[self->m_cursor[menu]]->m_uid);
        {
            register int gun PS2_REG("$5") = self->m_gunIdx;
            scePrintf("m_gun_idx : %d \n", gun);
        }
        self->m_subState = 6;
        /* fallthrough */
    case 6:
        run = 1;
        break;
    case 7:
        self->m_subState = 8;
        if (self->m_slots[self->m_cursor[menu]]->m_num >= 6 - self->m_gunBullets) {
            self->m_roundsToLoad = 6 - self->m_gunBullets;
            self->m_ammoLeft = self->m_slots[self->m_cursor[menu]]->m_num;
        } else {
            self->m_roundsToLoad = self->m_slots[self->m_cursor[menu]]->m_num;
            self->m_ammoLeft = self->m_slots[self->m_cursor[menu]]->m_num;
        }
        self->m_reloadTimer = 3;
        break;
    case 8:
        if (--self->m_reloadTimer <= 0) {
            self->m_reloadTimer = 3;
            if (self->m_roundsToLoad > 0) {
                sndPlaySe(&g_sndMan, 0x40070998);
                self->m_roundsToLoad--;
                self->m_ammoLeft--;
                MnuRpk *rpk = &self->m_rpk[0];
                itemSprColor(rpk, self->m_cursor[menu] + 0x3D, &g_itemCountTextColor);
                sprintf(g_itemSlotCountBuf[self->m_cursor[menu]], D_002FAEB0, self->m_ammoLeft);
                itemSprText(rpk, self->m_cursor[menu] + 0x3D, g_itemSlotCountBuf[self->m_cursor[menu]]);
                self->m_gunBullets++;
                itemSprColor(rpk, self->m_gunIdx + 0x3D, &g_itemCountTextColor);
                sprintf(g_itemSlotCountBuf[self->m_gunIdx], D_002FAEB0, self->m_gunBullets);
                itemSprText(rpk, self->m_gunIdx + 0x3D, g_itemSlotCountBuf[self->m_gunIdx]);
            } else {
                self->m_subState = 9;
            }
        }
        break;
    case 9:
        gamReload(&g_gamMan, -1);
        if (self->m_ammoLeft <= 0) {
            MnuRpk *rpk = &self->m_rpk[0];
            sprSetColorFade(rpk, self->m_cursor[menu] + 0x30, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
            sprSetColorFade(rpk, self->m_cursor[menu] + 0x3D, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        }
        self->m_subState = 12;
        break;
    case 12:
        self->m_state = self->m_prevState[self->m_state];
        self->m_subState = 12;
        break;
    }

    if (run == 1) {
        if (mnuItemGetUid(self, self->m_cursor[menu]) == 0xA3F || mnuItemGetUid(self, self->m_cursor[menu]) == 0xA42) {
            if (gamFindBullets(&g_gamMan, 0) != 0) {
                self->m_subState = 7;
            }
        } else {
            if (((GamUnqC0_B0 *)self->m_slots[self->m_cursor[menu]]->m_unq)->m_itemAttrs[2] == 1) {
                {
                    unsigned short max;
                    unsigned short cur;
                    unsigned short pct;
                    gamGetPcStat(&g_gamMan, 0x1B, &cur);
                    gamGetPcStat(&g_gamMan, 0x1C, &max);
                    if (cur == max) {
                        sndPlaySe(&g_sndMan, 3);
                    } else {
                        int uid = mnuItemGetUid(self, self->m_cursor[menu]);
                        unqGetValue(g_gamMan.getUnqMan(), uid & 0xFFFF, 0x2D, &pct);
                        if (pct > 100) {
                            pct = 100;
                        }
                        cur += (unsigned int)((float)max / 100.0f * (float)pct);
                        if (cur > max) {
                            cur = max;
                        }
                        gamSetPcStat(&g_gamMan, 0x1B, &cur);
                        self->m_value[0] = (int)(100.0f / ((float)max / (float)cur));
                        MnuRpk *rpk = &self->m_rpk[0];
                        sprSetTrackNo(rpk, 0x10, 4);
                        mnuItemUseUp(self, self->m_cursor[menu]);
                        if (self->m_weaponIdx == self->m_cursor[menu]) {
                            itemSprFrame(rpk, 0xB, 0);
                            sprFadeOut(rpk, 0x4B, 6);
                            itemSprLayer(rpk, 0x50, 2);
                            rpk->setSprVis10(0x50, 0);
                            itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_cursor[menu] + 2].x, g_itemSlotIconPos[self->m_cursor[menu] + 2].y,
                                       g_itemSlotIconPos[self->m_cursor[menu] + 2].z);
                            gamSetFindTarget(&g_gamMan, 0xA00);
                            self->m_weaponIdx = -1;
                            sprFadeOut(rpk, self->m_optSpr[0], 6);
                            self->m_optSpr[0] = 0x21;
                            sprFadeInWithTrack(rpk, 0x21, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            self->m_weaponId = 0xA00;
                            if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[menu], 0x3000000) != 1 && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[menu], 0x1000000) != 1 && self->m_equipIdx != self->m_cursor[menu]) {
                                sprSetColorFade(rpk, 0x20, 4, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            }
                        }
                    }
                    self->m_subState = 12;
                }
            } else if (((GamUnqC0_B0 *)self->m_slots[self->m_cursor[menu]]->m_unq)->m_itemAttrs[2] == 3) {
                {
                    unsigned short max;
                    unsigned short cur;
                    unsigned short pct;
                    gamGetDogStat(&g_gamMan, 0x1B, &cur);
                    gamGetDogStat(&g_gamMan, 0x1C, &max);
                    if (cur == max) {
                        sndPlaySe(&g_sndMan, 3);
                    } else {
                        int uid = mnuItemGetUid(self, self->m_cursor[menu]);
                        unqGetValue(g_gamMan.getUnqMan(), uid & 0xFFFF, 0x2D, &pct);
                        if (pct > 100) {
                            pct = 100;
                        }
                        cur += (unsigned int)((float)max / 100.0f * (float)pct);
                        if (cur > max) {
                            cur = max;
                        }
                        gamSetDogStat(&g_gamMan, 0x1B, &cur);
                        self->m_value[1] = (int)(100.0f / ((float)max / (float)cur));
                        MnuRpk *rpk = &self->m_rpk[0];
                        sprSetTrackNo(rpk, 0xF, 5);
                        mnuItemUseUp(self, self->m_cursor[menu]);
                        if (self->m_weaponIdx == self->m_cursor[menu]) {
                            itemSprFrame(rpk, 0xB, 0);
                            sprFadeOut(rpk, 0x4B, 6);
                            itemSprLayer(rpk, 0x50, 2);
                            rpk->setSprVis10(0x50, 0);
                            itemSprXyz(rpk, 0x50, g_itemSlotIconPos[self->m_cursor[menu] + 2].x, g_itemSlotIconPos[self->m_cursor[menu] + 2].y,
                                       g_itemSlotIconPos[self->m_cursor[menu] + 2].z);
                            gamSetFindTarget(&g_gamMan, 0xA00);
                            self->m_weaponIdx = -1;
                            sprFadeOut(rpk, self->m_optSpr[0], 6);
                            self->m_optSpr[0] = 0x21;
                            sprFadeInWithTrack(rpk, 0x21, 1, 0xA, 3, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            self->m_weaponId = 0xA00;
                            if (mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[menu], 0x3000000) != 1 && mnuItemCheckFlag((MnuItemView *)self, self->m_cursor[menu], 0x1000000) != 1 && self->m_equipIdx != self->m_cursor[menu]) {
                                sprSetColorFade(rpk, 0x20, 4, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                            }
                        }
                    }
                    self->m_subState = 12;
                }
            } else {
                ((GamSysWork *)g_scrMan.m_varBufA)->m_useItemUid = mnuItemGetUid(self, self->m_cursor[menu]);
                ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 3;
                ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 1;
                ret = 1;
            }
        }
    }
    return ret;
}
