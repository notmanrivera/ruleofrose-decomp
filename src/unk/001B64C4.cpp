#include "ror.h"
#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "unk/001B64C4.h"
#include "unk/0020ED9C.h"
#include "mag/magsystem.h"
#include "snd/sndman.h"
#include "game/gamflags.h"
#include "game/gamstat.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
int cmpU16(unsigned short *, unsigned short *);   // unk/001BE2CC.cpp
extern int g_itemMysteryNamePtr;
// Translated mechanically from m2c drafts: only what matches byte for byte.

extern "C" void sprSetTrackAndMotion(MnuRpk *, int, int, int);
extern "C" int mnuItemCheckFlag(MnuItemView *, int, int);
struct MnuItem;
extern "C" void mnuItemInitSlots(MnuItem *) ASM_NOTHROW;
extern "C" void sprFadeOut(MnuRpk *, int, int);
extern "C" int sprSetTrackNo(MnuRpk *, int, int);
extern "C" int mnuItemRunDrop(MnuItemView *self, const BedPad *pad) {
    int *choice;
    int curSlot;
    int dropMode;
    int cancelled;
    int dirtyFlags;
    unsigned short trig;
    unsigned int subState;
    MnuRpk *initRpk;
    MagScene *scene;
    MagSystem *sys;
    MnuRpk *closeRpk;
    MnuRpk *rpk;
    int *indexPtr;

    subState = self->m_subState;
    dirtyFlags = 0;
    switch (subState) {
    case 0:
        self->m_choice0 = 1;
        /* fallthrough */
    case 1:
        initRpk = &self->m_rpk0;
        self->m_subState = 6U;
        dirtyFlags = 2;
        sprSetTrackAndMotion(initRpk, 0x26, 1, -1);
        sprSetTrackAndMotion(initRpk, 0x27, 1, -1);
        sprSetTrackAndMotion(initRpk, 0x28, 1, -1);
        sprSetTrackAndMotion(initRpk, 0x29, 1, -1);
        self->m_choice0 = 1;
        break;
    case 6:
        if ((pad->m_dpadRepeat & 0x10) && ((choice = &self->m_choice0, *choice) == 1)) {
            dirtyFlags = 1;
            sndPlaySe(&g_sndMan, 1);
            *choice = 0;
        }
        if ((pad->m_dpadRepeat & 0x40) && ((choice = &self->m_choice0, *choice) == 0)) {
            dirtyFlags |= 2;
            sndPlaySe(&g_sndMan, 1);
            *choice = 1;
        }
        trig = pad->m_trigger;
        if ((trig >> 14) & 1) {
            switch (self->m_choice0) {
            case 0: dirtyFlags |= 4; break;
            case 1: dirtyFlags |= 8; break;
            }
        }
        if ((trig >> 13) & 1) {
            dirtyFlags |= 8;
            self->m_choice0 = 1;
        }
        if (dirtyFlags & 4) {
            dropMode = self->m_dropMode;
            self->m_didDrop = 1;
            if (dropMode == 1) {
                if (self->m_dropShown == 0) {
                    sys = &g_magSystem;
                    scene = &sys->m_scene;
                    sceneFadeOutWindow(scene, self->m_texHandle, 0, 0, 0x80);
                    sceneHideWindow(scene, self->m_texHandle, 0);
                    sceneFadeInWindow(scene, self->m_texHandle, 0xF, 0, 0x80);
                    gamShowIcon(&g_gamMan, 8, 1, 0);
                    gamShowIcon(&g_gamMan, 4, 1, 0);
                    gamFadeInIcon(&g_gamMan, 8, 0xF);
                    gamFadeInIcon(&g_gamMan, 4, 0xF);
                    self->m_dropShown = dropMode;
                }
            }
            sndPlaySe(&g_sndMan, 4);
            self->m_subState = 7U;
        }
        if (dirtyFlags & 8) {
            sndPlaySe(&g_sndMan, 3);
            goto block_35;
        }
        break;
    case 7:
        self->m_subState = 8U;
        break;
    case 8:
        self->m_subState = 9U;
        break;
    case 9:
        self->m_subState = 0xAU;
        break;
    case 10:
        indexPtr = &self->m_curSlot;
        curSlot = *indexPtr;
        if (self->m_slotPtrs[curSlot]->m_item.m_uid != 0xA00) {
            if (mnuItemCheckFlag(self, curSlot, 0x01000000) != 1) {
                GamItemStock item;
                item = *self->m_slotPtrs[*indexPtr];
                gamStoreEntry(&g_gamMan, item);
            }
            gamClearItemAt(&g_gamMan, *indexPtr);
        }
        mnuItemInitSlots((MnuItem *)self);
block_35:
        self->m_subState = 0xCU;
        break;
    case 12:
        closeRpk = &self->m_rpk0;
        sprFadeOut(closeRpk, 0x26, 6);
        sprFadeOut(closeRpk, 0x27, 6);
        sprFadeOut(closeRpk, 0x28, 6);
        sprFadeOut(closeRpk, 0x29, 6);
        sprFadeOut(closeRpk, 0x2A, 6);
        sprFadeOut(closeRpk, 0x2B, 6);
        {
            int curState = self->m_state;
            cancelled = self->m_choice0;
            self->m_state = self->m_prevState[curState];
        }
        if (cancelled == 1) {
            self->m_subState = 6U;
            sprSetTrackNo(closeRpk, 0x20, 3);
            closeRpk->m_sprTbl[0x20].m_vis0C = cancelled;
        }
        break;
    }
    if (dirtyFlags != 0) {
        if (dirtyFlags & 1) {
            rpk = &self->m_rpk0;
            sprSetTrackAndMotion(rpk, 0x2A, 1, -1);
            sprSetTrackAndMotion(rpk, 0x2B, 0, -1);
            rpk->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[3] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[3] = 0x28;
        }
        if (dirtyFlags & 2) {
            rpk = &self->m_rpk0;
            sprSetTrackAndMotion(rpk, 0x2A, 0, -1);
            sprSetTrackAndMotion(rpk, 0x2B, 1, -1);
            rpk->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2A].m_rgba[3] = 0x28;
            rpk->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            rpk->m_sprTbl[0x2B].m_rgba[3] = 0x80;
        }
    }
    return 0;
}

extern "C" void mnuItemShowSmellBox(MnuItemView *, int);
extern "C" void sprSetColorFade(MnuRpk *, int, int, int, int *, int *);
extern "C" void sprFadeInWithTrack(MnuRpk *, int, int, int, int, int, int *, int *);
extern int g_itemTargetWhiteRgba[];
extern int g_itemClearWhiteRgba[];
extern int g_itemFadeFullWhiteRgba[];
static inline void sprShow(MnuRpk *rpk, int sprIdx, int frame)
{
    sprSetTrackNo(rpk, sprIdx, frame);
    rpk->setSprVis0C(sprIdx, 1);
}
static inline void sprSaveColor(MnuRpk *rpk, int sprIdx)
{
    *(MnuColor *)rpk->m_sprTbl[sprIdx].m_savedRgba = *(MnuColor *)rpk->m_sprTbl[sprIdx].m_rgba;
}
static inline void sprLoadColor(MnuRpk *rpk, int sprIdx)
{
    *(MnuColor *)rpk->m_sprTbl[sprIdx].m_rgba = *(MnuColor *)rpk->m_sprTbl[sprIdx].m_savedRgba;
}
static inline void sprSetColor(MnuRpk *rpk, int sprIdx, int red, int green, int blue, int alpha)
{
    rpk->m_sprTbl[sprIdx].m_rgba[0] = red;
    rpk->m_sprTbl[sprIdx].m_rgba[1] = green;
    rpk->m_sprTbl[sprIdx].m_rgba[2] = blue;
    rpk->m_sprTbl[sprIdx].m_rgba[3] = alpha;
}
static inline void sprSetY(MnuRpk *rpk, int sprIdx, int posY) { rpk->m_sprTbl[sprIdx].m_basePos[1] = posY; }
static inline bool sprIsOn(MnuRpk *rpk, int sprIdx) { return rpk->m_sprTbl[sprIdx].m_vis10 != 0; }
// The colour is kept in the second set, which is then handed to the fade.
static inline int *sprKeepColor(MnuRpk *rpk, int sprIdx)
{
    *(MnuColor *)rpk->m_sprTbl[sprIdx].m_savedRgba = *(MnuColor *)rpk->m_sprTbl[sprIdx].m_rgba;
    int *kept = rpk->m_sprTbl[sprIdx].m_savedRgba;
    return kept;
}
static inline void sprFade(MnuRpk *rpk, int sprIdx, int mode, int time)
{
    rpk->m_sprTbl[sprIdx].m_vis10 = mode;
    rpk->m_sprTbl[sprIdx].m_time = time;
}
extern "C" int mnuItemSwitchPage(MnuItemView *self, int mode)
{
    switch (mode) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk0;
        sprSetColorFade(rpk, 0xA, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0xA));
        sprSetColorFade(rpk, 0xB, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0xB));
        sprSetColorFade(rpk, 0xC, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0xC));
        sprSetColorFade(rpk, 0xF, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0xF));
        sprSetColorFade(rpk, 0x10, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x10));
        sprSetColorFade(rpk, 0x49, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x49));
        sprSetColorFade(rpk, 0x4A, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4A));
        sprSetColorFade(rpk, 0x4B, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4B));
        sprSetColorFade(rpk, 0x4C, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4C));
        sprSetColorFade(rpk, 0x52, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x52));
        sprSetColorFade(rpk, 0x53, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x53));
        sprSetColorFade(rpk, 0x54, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x54));
        sprSetColorFade(rpk, 0x56, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x56));
        sprSetColorFade(rpk, 0x11, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x11));
        sprSetColorFade(rpk, 0x12, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x12));
        sprSetColorFade(rpk, 0x30, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x30));
        sprSetColorFade(rpk, 0x31, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x31));
        sprSetColorFade(rpk, 0x32, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x32));
        sprSetColorFade(rpk, 0x33, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x33));
        sprSetColorFade(rpk, 0x34, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x34));
        sprSetColorFade(rpk, 0x35, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x35));
        sprSetColorFade(rpk, 0x36, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x36));
        sprSetColorFade(rpk, 0x37, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x37));
        sprSetColorFade(rpk, 0x38, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x38));
        sprSetColorFade(rpk, 0x39, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x39));
        sprSetColorFade(rpk, 0x3A, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3A));
        sprSetColorFade(rpk, 0x3B, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3B));
        sprSetColorFade(rpk, 0x3D, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3D));
        sprSetColorFade(rpk, 0x3E, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3E));
        sprSetColorFade(rpk, 0x3F, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3F));
        sprSetColorFade(rpk, 0x40, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x40));
        sprSetColorFade(rpk, 0x41, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x41));
        sprSetColorFade(rpk, 0x42, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x42));
        sprSetColorFade(rpk, 0x43, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x43));
        sprSetColorFade(rpk, 0x44, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x44));
        sprSetColorFade(rpk, 0x45, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x45));
        sprSetColorFade(rpk, 0x46, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x46));
        sprSetColorFade(rpk, 0x47, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x47));
        sprSetColorFade(rpk, 0x48, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x48));
        sprSetColorFade(rpk, 0x3, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3));
        sprSetColorFade(rpk, 0x4, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4));
        sprSetColorFade(rpk, 0x5, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x5));
        sprSetColorFade(rpk, 0x6, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x6));
        sprSetColorFade(rpk, 0x7, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x7));
        sprSetColorFade(rpk, 0x8, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x8));
        sprSetColorFade(rpk, 0x9, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x9));
        sprSetColorFade(rpk, 0x63, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x63));
        sprSetColorFade(rpk, 0x64, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x64));
        sprSetColorFade(rpk, 0x65, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x65));
        sprSetColorFade(rpk, 0x3C, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3C));
        sprSetColorFade(rpk, 0x4F, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4F));
        sprSetColorFade(rpk, 0x50, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x50));
        sprSetColorFade(rpk, 0x51, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x51));
        sprSetColorFade(rpk, 0x13, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x13));
        sprSetColorFade(rpk, 0x14, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x14));
        sprSetColorFade(rpk, 0x15, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x15));
        sprSetColorFade(rpk, 0x16, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x16));
        sprSetColorFade(rpk, 0x17, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x17));
        sprSetColorFade(rpk, 0x18, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x18));
        sprSetColorFade(rpk, 0x19, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x19));
        sprSetColorFade(rpk, 0x1A, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x1A));
        sprSetColorFade(rpk, 0x1B, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x1B));
        sprSetColorFade(rpk, 0x1C, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x1C));
        sprSetColorFade(rpk, 0x1D, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x1D));
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[0]);
            sprSetColorFade(rpk, self->m_optSpr[0], 2, 0xA, g_itemClearWhiteRgba, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[1]);
            sprSetColorFade(rpk, self->m_optSpr[1], 2, 0xA, g_itemClearWhiteRgba, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[2]);
            sprSetColorFade(rpk, self->m_optSpr[2], 2, 0xA, g_itemClearWhiteRgba, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[3]);
            sprSetColorFade(rpk, self->m_optSpr[3], 2, 0xA, g_itemClearWhiteRgba, kept);
        }
        {
            int *kept = sprKeepColor(rpk, self->m_optSpr[4]);
            sprSetColorFade(rpk, self->m_optSpr[4], 2, 0xA, g_itemClearWhiteRgba, kept);
        }
        if (sprIsOn(rpk, 0x6A)) {
            sprSetColorFade(rpk, 0x6A, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x6A));
            int *kept = sprKeepColor(rpk, 0x6B);
            MnuRpk *view = &self->m_rpk0;
            sprSetColorFade(view, 0x6B, 2, 0xA, g_itemClearWhiteRgba, kept);
            sprSetColorFade(view, 0x6C, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(view, 0x6C));
            sprSetColorFade(view, 0x6D, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(view, 0x6D));
            sprSetColorFade(view, 0x6E, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(view, 0x6E));
            sprSetColorFade(view, 0x6F, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(view, 0x6F));
            sprSetColorFade(view, 0x70, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(view, 0x70));
            sprSetColorFade(view, 0x71, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(view, 0x71));
        }
        self->m_scentShown = 0;
        break;
    }
    case 1: {
        MnuRpk *rpk = &self->m_rpk0;
        rpk->m_sprTbl[2].m_basePos[1] = 0x320;
        rpk->setSprVis10(0x58, 1);
        sprShow(rpk, 0x58, 1);
        sprSetColor(rpk, 0x58, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x59, 1);
        sprShow(rpk, 0x59, 1);
        sprSetColor(rpk, 0x59, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x5A, 1);
        sprShow(rpk, 0x5A, 1);
        sprSetColor(rpk, 0x5A, 0x80, 0x80, 0x80, 0x80);
        rpk->setSprVis10(0x5B, 1);
        sprShow(rpk, 0x5B, 1);
        sprSetColor(rpk, 0x5B, 0x80, 0x80, 0x80, 0x80);
        sprSetTrackAndMotion(rpk, 0x6A, 3, -1);
        sprSetTrackAndMotion(rpk, 0x6C, 1, -1);
        sprSetTrackAndMotion(rpk, 0x6D, 1, -1);
        sprSetTrackAndMotion(rpk, 0x6E, 1, -1);
        rpk->setSprVis10(0x6F, 1);
        rpk->setSprVis10(0x70, 1);
        rpk->setSprVis10(0x71, 1);
        sprSetColorFade(rpk, 0x6F, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x70, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x71, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetTrackNo(rpk, 0x6F, 1);
        sprSetTrackNo(rpk, 0x70, 1);
        sprSetTrackNo(rpk, 0x71, 1);
        rpk->setSprVis0C(0x6F, 1);
        rpk->setSprVis0C(0x70, 1);
        rpk->setSprVis0C(0x71, 1);
        rpk->setSprVis10(0x60, 1);
        sprSetColor(rpk, 0x60, 0x80, 0x80, 0x80, 0x80);
        sprShow(rpk, 0x60, 1);
        rpk->setSprVis10(0x5C, 1);
        rpk->setSprVis10(0x5D, 1);
        rpk->setSprVis10(0x5E, 1);
        rpk->setSprVis10(0x5F, 1);
        sprSetColorFade(rpk, 0x5C, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x5D, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x5E, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x5F, 1, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        for (int i = 0; i < 12; i++) {
            if (self->m_slotPtrs[i]->m_item.m_uid != 0xA00) {
                sprFadeInWithTrack(&self->m_rpk0, i + 0x30, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                sprFadeInWithTrack(&self->m_rpk0, i + 0x3D, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
        }
        {
            MnuRpk *rpk = &self->m_rpk0;
            if (sprIsOn(rpk, 0x4F)) {
                sprFadeInWithTrack(rpk, 0x4F, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
            if (sprIsOn(rpk, 0x50)) {
                sprFadeInWithTrack(rpk, 0x50, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
            sprFadeInWithTrack(rpk, 0x51, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            sprLoadColor(rpk, 3);
            sprLoadColor(rpk, 4);
            sprLoadColor(rpk, 5);
            sprLoadColor(rpk, 6);
            sprLoadColor(rpk, 7);
            sprLoadColor(rpk, 8);
            sprLoadColor(rpk, 9);
            sprSetTrackNo(rpk, 3, 2);
            sprSetTrackNo(rpk, 4, 2);
            sprSetTrackNo(rpk, 5, 2);
            sprSetTrackNo(rpk, 6, 2);
            sprSetTrackNo(rpk, 7, 2);
            sprSetTrackNo(rpk, 8, 2);
            sprSetTrackNo(rpk, 9, 2);
            sprLoadColor(rpk, 0x63);
            sprSetTrackNo(rpk, 0x63, 2);
            sprLoadColor(rpk, 0x64);
            sprSetTrackNo(rpk, 0x64, 2);
            sprLoadColor(rpk, 0x65);
            sprSetTrackNo(rpk, 0x65, 2);
            sprFadeInWithTrack(rpk, 0x3C, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            sprSetTrackAndMotion(rpk, 0x13, 2, -1);
            sprSetTrackAndMotion(rpk, 0x14, 2, -1);
            sprSetTrackAndMotion(rpk, 0x15, 2, -1);
            sprSetTrackAndMotion(rpk, 0x16, 2, -1);
            sprSetTrackAndMotion(rpk, 0x17, 2, -1);
            rpk->setSprVis10(0x1F, 2);
            rpk->m_sprTbl[0x1F].m_time = 0x1E;
            sprSetColorFade(rpk, 0x1F, 1, 0xA, sprKeepColor(rpk, 0x1F), g_itemFadeFullWhiteRgba);
            sprSetY(rpk, 0x1F, 0xF30);
            sprSetY(rpk, 0x13, 0xD40);
            sprSetY(rpk, 0x14, 0xDE0);
            sprSetY(rpk, 0x15, 0xE30);
            sprSetY(rpk, 0x16, 0xEE0);
            sprSetY(rpk, 0x17, 0x1080);
        }
        break;
    }
    case 2: {
        MnuRpk *rpk = &self->m_rpk0;
        sprSetColorFade(rpk, 0x58, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprFade(rpk, 0x58, 4, 0xA);
        sprSetColorFade(rpk, 0x59, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprFade(rpk, 0x59, 4, 0xA);
        sprSetColorFade(rpk, 0x60, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprFade(rpk, 0x60, 4, 0xA);
        sprSetColorFade(rpk, 0x5A, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprFade(rpk, 0x5A, 4, 0xA);
        sprSetColorFade(rpk, 0x5B, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprFade(rpk, 0x5B, 4, 0xA);
        sprSetColorFade(rpk, 0x6A, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x6C, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x6C));
        sprSetColorFade(rpk, 0x6D, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x6D));
        sprSetColorFade(rpk, 0x6E, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x6E));
        sprSetColorFade(rpk, 0x6F, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x70, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x71, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprFade(rpk, 0x5C, 4, 0xA);
        sprFade(rpk, 0x5D, 4, 0xA);
        sprFade(rpk, 0x5E, 4, 0xA);
        sprFade(rpk, 0x5F, 4, 0xA);
        sprSetColorFade(rpk, 0x5C, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x5D, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x5E, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x5F, 2, 0xA, g_itemClearWhiteRgba, g_itemTargetWhiteRgba);
        sprSetColorFade(rpk, 0x30, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x30));
        sprSetColorFade(rpk, 0x31, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x31));
        sprSetColorFade(rpk, 0x32, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x32));
        sprSetColorFade(rpk, 0x33, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x33));
        sprSetColorFade(rpk, 0x34, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x34));
        sprSetColorFade(rpk, 0x35, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x35));
        sprSetColorFade(rpk, 0x36, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x36));
        sprSetColorFade(rpk, 0x37, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x37));
        sprSetColorFade(rpk, 0x38, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x38));
        sprSetColorFade(rpk, 0x39, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x39));
        sprSetColorFade(rpk, 0x3A, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3A));
        sprSetColorFade(rpk, 0x3B, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3B));
        sprSetColorFade(rpk, 0x3D, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3D));
        sprSetColorFade(rpk, 0x3E, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3E));
        sprSetColorFade(rpk, 0x3F, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3F));
        sprSetColorFade(rpk, 0x40, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x40));
        sprSetColorFade(rpk, 0x41, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x41));
        sprSetColorFade(rpk, 0x42, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x42));
        sprSetColorFade(rpk, 0x43, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x43));
        sprSetColorFade(rpk, 0x44, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x44));
        sprSetColorFade(rpk, 0x45, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x45));
        sprSetColorFade(rpk, 0x46, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x46));
        sprSetColorFade(rpk, 0x47, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x47));
        sprSetColorFade(rpk, 0x48, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x48));
        sprSetColorFade(rpk, 0x3, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3));
        sprSetColorFade(rpk, 0x4, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4));
        sprSetColorFade(rpk, 0x5, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x5));
        sprSetColorFade(rpk, 0x6, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x6));
        sprSetColorFade(rpk, 0x7, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x7));
        sprSetColorFade(rpk, 0x8, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x8));
        sprSetColorFade(rpk, 0x9, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x9));
        sprSetColorFade(rpk, 0x63, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x63));
        sprSetColorFade(rpk, 0x64, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x64));
        sprSetColorFade(rpk, 0x65, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x65));
        sprSetColorFade(rpk, 0x3C, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x3C));
        sprSetColorFade(rpk, 0x4F, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x4F));
        sprSetColorFade(rpk, 0x50, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x50));
        sprSetColorFade(rpk, 0x51, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x51));
        sprSetColorFade(rpk, 0x13, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x13));
        sprSetColorFade(rpk, 0x14, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x14));
        sprSetColorFade(rpk, 0x15, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x15));
        sprSetColorFade(rpk, 0x16, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x16));
        sprSetColorFade(rpk, 0x17, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x17));
        sprSetColorFade(rpk, 0x1F, 2, 0xA, g_itemClearWhiteRgba, sprKeepColor(rpk, 0x1F));
        break;
    }
    case 3: {
        MnuRpk *rpk = &self->m_rpk0;
        rpk->m_sprTbl[2].m_basePos[1] = 0;
        sprSetColorFade(rpk, 0xA, 1, 0xA, sprKeepColor(rpk, 0xA), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0xB, 1, 0xA, sprKeepColor(rpk, 0xB), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0xC, 1, 0xA, sprKeepColor(rpk, 0xC), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0xF, 1, 0xA, sprKeepColor(rpk, 0xF), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x10, 1, 0xA, sprKeepColor(rpk, 0x10), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x49, 1, 0xA, sprKeepColor(rpk, 0x49), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x4A, 1, 0xA, sprKeepColor(rpk, 0x4A), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x4B, 1, 0xA, sprKeepColor(rpk, 0x4B), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x4C, 1, 0xA, sprKeepColor(rpk, 0x4C), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x52, 1, 0xA, sprKeepColor(rpk, 0x52), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x53, 1, 0xA, sprKeepColor(rpk, 0x53), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x54, 1, 0xA, sprKeepColor(rpk, 0x54), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x56, 1, 0xA, sprKeepColor(rpk, 0x56), g_itemFadeFullWhiteRgba);
        sprSetColorFade(rpk, 0x12, 1, 0xA, sprKeepColor(rpk, 0x12), g_itemTargetWhiteRgba);
        sprSetTrackNo(rpk, 0x11, 1);
        rpk->m_sprTbl[0x11].m_rgba[0] = 0x80;
        rpk->m_sprTbl[0x11].m_rgba[1] = 0x80;
        rpk->m_sprTbl[0x11].m_rgba[2] = 0x80;
        rpk->m_sprTbl[0x11].m_rgba[3] = 0x80;
        for (int i = 0; i < 12; i++) {
            if (self->m_slotPtrs[i]->m_item.m_uid != 0xA00) {
                sprFadeInWithTrack(&self->m_rpk0, i + 0x30, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
                sprFadeInWithTrack(&self->m_rpk0, i + 0x3D, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
        }
        {
            MnuRpk *rpk = &self->m_rpk0;
            if (sprIsOn(rpk, 0x4F)) {
                sprFadeInWithTrack(rpk, 0x4F, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
            if (sprIsOn(rpk, 0x50)) {
                sprFadeInWithTrack(rpk, 0x50, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            }
            sprFadeInWithTrack(rpk, 0x51, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            sprLoadColor(rpk, 3);
            sprLoadColor(rpk, 4);
            sprLoadColor(rpk, 5);
            sprLoadColor(rpk, 6);
            sprLoadColor(rpk, 7);
            sprLoadColor(rpk, 8);
            sprLoadColor(rpk, 9);
            sprSetTrackNo(rpk, 3, 1);
            sprSetTrackNo(rpk, 4, 1);
            sprSetTrackNo(rpk, 5, 1);
            sprSetTrackNo(rpk, 6, 1);
            sprSetTrackNo(rpk, 7, 1);
            sprSetTrackNo(rpk, 8, 1);
            sprSetTrackNo(rpk, 9, 1);
            mnuItemShowSmellBox(self, self->m_curSlot);
            sprLoadColor(rpk, 0x63);
            sprSetTrackNo(rpk, 0x63, 1);
            sprLoadColor(rpk, 0x64);
            sprSetTrackNo(rpk, 0x64, 1);
            sprLoadColor(rpk, 0x65);
            sprSetTrackNo(rpk, 0x65, 1);
            sprFadeInWithTrack(rpk, 0x3C, 0xA, 0x1E, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
            sprSetY(rpk, 0x1F, 0x1060);
            sprSetY(rpk, 0x13, 0xA00);
            sprSetY(rpk, 0x14, 0xAA0);
            sprSetY(rpk, 0x15, 0xAF0);
            sprSetY(rpk, 0x16, 0xBA0);
            sprSetY(rpk, 0x17, 0xD40);
        }
        break;
    }
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" void mnuItemLoadTextures(MnuItem *);
extern "C" const char *mnuBoardGetFile(int);
extern "C" int mnuItemGetUid(MnuItemView *, int) ASM_NOTHROW;
extern "C" int mnuRpkInit(MnuRpk *, int);
extern "C" int mnuRpkStep(MnuRpk *);
extern "C" int mnuRpkTerm(MnuRpk *);
extern "C" void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
extern "C" void gamFadeOutIcon(GamMan *, int, int);
extern "C" void gamSetMessageRect(GamMan *, const GamMsgRect *);
extern "C" void gamShowMessage(GamMan *, const char *, int, int);
extern "C" void gamCloseMessage(GamMan *);
extern MnuRpkEntry s_itemLookRpkEntries[];
extern MnuRpkInitEnt s_itemLookInitEnts[];
extern int s_itemLookCells[];
extern char s_mnuBoardTexPathBuf[];
static inline MagScene *sysScene(MagSystem *sys) { return &sys->m_scene; }
static inline unsigned short padButton(const BedPad *pad, int bit) { return (pad->m_trigger >> bit) & 1; }
static inline void addText(char *name, const char *ext) { strcpy(strlen(name) + name, ext); }
// The selected item's picture on the board (its texture is the item's own),
// with its description below.
extern "C" int mnuItemRunLook(MnuItemView *self, const BedPad *pad)
{
    int picture = 0;
    const char *text;
    GamMsgRect rect;
    rect.m_x = 0x20;
    rect.m_y = 0x140;
    rect.m_w = 0x8001;
    rect.m_h = 0x1C0;
    rect.m_texH = 0x50;
    rect.m_unk14 = 0;
    rect.m_unk18 = 0;
    rect.m_unk1C = 0;
    gamSetMessageRect(&g_gamMan, &rect);

    switch (self->m_subState) {
    case 0: {
        SprTexture *loader = &self->m_rpk2.m_loader;
        mnuItemLoadTextures((MnuItem *)self);
        mnuRpkInit(&self->m_rpk2, 3);
        loader->m_texInfo = (DogTexInfo *)self->m_param;
        MnuRpk *rpk = &self->m_rpk0;
        rpk->m_sprTbl[0x6F].m_vis10 = 4;
        rpk->m_sprTbl[0x70].m_vis10 = 4;
        rpk->m_sprTbl[0x71].m_vis10 = 4;
        int item = (unsigned short)mnuItemGetUid(self, self->m_curSlot);
        unqGetValue(g_gamMan.getUnqMan(), item, 0x42, &picture);
        if (picture == 0) {
            picture = 0x40000;
        }
        strcpy(s_mnuBoardTexPathBuf, mnuBoardGetFile(picture));
        addText(s_mnuBoardTexPathBuf, ".tm2");
        int next = 1;
        sprTexStartLoadMode(loader, s_itemLookRpkEntries, "data/mnurpk/mnuboard.rpk", next);
        self->m_subState = next;
        gamCloseMessage(&g_gamMan);
        requestFadeOut(sysScene(&g_magSystem), 0xA, 7, 0);
        sceneFadeOutWindow(sysScene(&g_magSystem), self->m_texHandle, 0xA, 0, 0x80);
        gamFadeOutIcon(&g_gamMan, 8, 0xA);
        gamFadeOutIcon(&g_gamMan, 4, 0xA);
        break;
    }
    case 1: {
        MnuRpk *rpk = &self->m_rpk2;
        if (sprTexStep(&self->m_rpk2.m_loader)) {
            requestFadeIn(sysScene(&g_magSystem), 0xA, 7, 0);
            gamShowIcon(&g_gamMan, 2, 1, 3);
            gamSetIconPos(&g_gamMan, 2, 0x100, 0x180);
            gamFadeInIcon(&g_gamMan, 2, 0xA);
            self->m_subState = 2;
            rpk->m_tbl = s_itemLookCells;
            mnuRpkInitSprites(rpk, s_itemLookInitEnts);
            rpk->m_active = 1;
            rpk->m_sprTbl[0].m_vis10 = 2;
        }
        break;
    }
    case 2: {
        self->m_subState = 3;
        GamUnqMan *unq = g_gamMan.getUnqMan();
        requestFadeIn(&((MagSystem *)self->m_sys)->m_scene, g_gamSysWork->m_fadeInOpt, 7, 0);
        int item = (unsigned short)mnuItemGetUid(self, self->m_curSlot);
        unqGetValue(unq, item, 0x42, &picture);
        unqGetValue(unq, item, 0x25, &text);
        gamShowMessage(&g_gamMan, text, 0, 0xB4);
        break;
    }
    case 3:
        if (padButton(pad, 13) || padButton(pad, 14)) {
            self->m_subState = 12;
            self->m_rpk2.m_sprTbl[0].m_vis10 = 4;
            requestFadeOut(sysScene(&g_magSystem), 0xA, 7, 0);
            int time = 0xA;
            gamFadeOutIcon(&g_gamMan, 2, time);
            gamCloseMessage(&g_gamMan);
            self->m_fadeTimer = time;
        }
        mnuRpkStep(&self->m_rpk2);
        break;
    case 12: {
        MnuRpk *rpk = &self->m_rpk2;
        if (self->m_fadeTimer-- <= 0) {
                gamShowIcon(&g_gamMan, 2, 0, 0);
            requestFadeIn(sysScene(&g_magSystem), 0xA, 7, 0);
            sceneFadeInWindow(sysScene(&g_magSystem), self->m_texHandle, 0xA, 0, 0x80);
            if (!g_magGameBits->chkFlag(60) || self->m_dropShown == 1) {
                gamShowIcon(&g_gamMan, 8, 1, 0);
                gamShowIcon(&g_gamMan, 4, 1, 0);
            }
            gamFadeInIcon(&g_gamMan, 8, 0xA);
            gamFadeInIcon(&g_gamMan, 4, 0xA);
            mnuRpkTerm(rpk);
            MnuRpk *list = &self->m_rpk0;
            list->m_sprTbl[0x6F].m_vis10 = 1;
            list->m_sprTbl[0x70].m_vis10 = 1;
            list->m_sprTbl[0x71].m_vis10 = 1;
            self->m_state = self->m_prevState[self->m_state];
            self->m_subState = 1;
        } else {
            mnuRpkStep(rpk);
        }
        break;
    }
    }
    return 0;
}

extern "C" int mnuItemGetUid(MnuItemView *, int) ASM_NOTHROW;
extern "C" void mnuItemShowSmells(MnuItemView *, int, int);
extern "C" void mnuItemShowName(MnuItemView *, int);
extern "C" void gamEquipItem(GamMan *, unsigned short);
extern MnuFixedVec3 g_itemSlotIconPos[];
extern MnuFixedVec3 g_itemCursorPos[];
extern int g_sprClearWhiteRgba[];
extern int g_sprDimWhiteRgba[];
extern int g_sprOpaqueWhiteRgba[];
static inline void sprSetPos(MnuRpk *rpk, int sprIdx, const MnuFixedVec3 &pos)
{
    rpk->m_sprTbl[sprIdx].m_basePos[0] = pos.x;
    rpk->m_sprTbl[sprIdx].m_basePos[1] = pos.y;
    rpk->m_sprTbl[sprIdx].m_basePos[2] = pos.z;
}
static inline void sprSetXy(MnuRpk *rpk, int sprIdx, int posX, int posY)
{
    rpk->m_sprTbl[sprIdx].m_basePos[0] = posX;
    rpk->m_sprTbl[sprIdx].m_basePos[1] = posY;
}
static inline void sprSetLayer(MnuRpk *rpk, int sprIdx, int layer) { rpk->m_sprTbl[sprIdx].m_layer = layer; }
static inline unsigned int padTriggerU(const BedPad *pad) { return pad->m_trigger; }
static inline int padRepeat(const BedPad *pad, int mask) { return pad->m_dpadRepeat & mask; }
static inline void sprSetXyz(MnuRpk *rpk, int sprIdx, int posX, int posY, int posZ)
{
    rpk->m_sprTbl[sprIdx].m_basePos[0] = posX;
    rpk->m_sprTbl[sprIdx].m_basePos[1] = posY;
    rpk->m_sprTbl[sprIdx].m_basePos[2] = posZ;
}
// case 6 sets result again: without a statement there the compiler keeps menu's 1.
extern "C" int mnuItemRunMakeRoom(MnuItemView *self, const BedPad *pad)
{
    int changed = 0;
    int done = 0;
    int list = 0;
    int menu = 1;

    switch ((int)self->m_subState) {
    case 0: {
        MnuRpk *rpk = &self->m_rpk0;
        self->m_cursor[list] = 2;
        sprSetLayer(rpk, 3, 2);
            sprSetTrackNo(rpk, 0x3, 1);
            sprSetTrackNo(rpk, 0x4, 1);
            sprSetTrackNo(rpk, 0x5, 1);
            sprSetTrackNo(rpk, 0x6, 1);
            sprSetTrackNo(rpk, 0x7, 1);
            sprSetTrackNo(rpk, 0x8, 1);
            sprSetTrackNo(rpk, 0x9, 1);
        self->m_subState = 1;
    }
        /* fallthrough */
    case 1: {
        MnuRpk *rpk = &self->m_rpk0;
        sprShow(rpk, 0xA, 0);
        sprShow(rpk, 0xB, 0);
        sprSetLayer(rpk, 0x51, 2);
        if (self->m_equipIdx < 0) {
            rpk->setSprVis10(0x49, 0);
        }
        if (self->m_weaponIdx < 0) {
            rpk->setSprVis10(0x4B, 0);
        }
            sprShow(rpk, 0x51, 0);
            sprSetPos(rpk, 0x51, g_itemCursorPos[self->m_cursor[menu]]);
            sprSetColorFade(rpk, 0x51, 0x100, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            changed |= 1;
        self->m_subState = 6;
        break;
    }
    case 6:
        done = 0;
        break;
    }
    if (padRepeat(pad, 0x10) || padRepeat(pad, 0x40) || padRepeat(pad, 0x80) || padRepeat(pad, 0x20)) {
        sndPlaySe(&g_sndMan, 1);
        if (self->m_cursor[list] == 2) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
    }
    if ((padTriggerU(pad) >> 12) & 1) {
        if (self->m_equipIdx >= 0) {
            gamEquipItem(&g_gamMan, 0xA00);
            sndPlaySe(&g_sndMan, 4);
            if (self->m_weaponIdx != -1 && self->m_equipIdx == self->m_weaponIdx) {
                sprShow(&self->m_rpk0, 0x50, 0);
            }
            MnuRpk *rpk = &self->m_rpk0;
            sprShow(rpk, 0xA, 0);
            sprFadeOut(rpk, 0x49, 6);
            sprSetLayer(rpk, 0x4F, 2);
            rpk->setSprVis10(0x4F, 0);
            sprShow(rpk, 0x4F, 1);
            sprSetXyz(rpk, 0x4F, g_itemSlotIconPos[self->m_equipIdx + 2].x, g_itemSlotIconPos[self->m_equipIdx + 2].y, g_itemSlotIconPos[self->m_equipIdx + 2].z);
            self->m_equipIdx = -1;
        } else if (mnuItemGetUid(self, self->m_cursor[menu]) != 0xA00) {
            sndPlaySe(&g_sndMan, 3);
        }
    }
    if (pad->m_dpadRepeat & 0x10) {
        changed |= 3;
        if (self->m_cursor[menu] >= 4) {
            self->m_cursor[menu] -= 4;
        } else {
            self->m_cursor[menu] += 8;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        changed |= 3;
        if (self->m_cursor[menu] < 8) {
            self->m_cursor[menu] += 4;
        } else {
            self->m_cursor[menu] -= 8;
        }
    }
    if (pad->m_dpadRepeat & 0x80) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 0) {
            self->m_cursor[menu] += 3;
        } else {
            self->m_cursor[menu] -= 1;
        }
    }
    if (pad->m_dpadRepeat & 0x20) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 3) {
            self->m_cursor[menu] -= 3;
        } else {
            self->m_cursor[menu] += 1;
        }
    }
    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        if (mnuItemGetUid(self, self->m_cursor[menu]) != 0xA00) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            self->m_state = 4;
            self->m_prevState[4] = 9;
            self->m_subState = 0;
            sndPlaySe(&g_sndMan, 4);
            sprSetColorFade(rpk, 0x51, 3, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
        }
    }
    if (((padTriggerU(pad) >> 13) & 1) || ((padTriggerU(pad) >> 3) & 1)) {
        if (self->m_didDrop == 1) {
            sndPlaySe(&g_sndMan, 4);
            done = 1;
        } else {
            sndPlaySe(&g_sndMan, 3);
        }
    }
    if (changed != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk0;
            sprShow(rpk, 0xA, 0);
            sprShow(rpk, 0xB, 0);
            mnuItemShowSmells(self, self->m_cursor[menu], 0);
            mnuItemShowSmellBox(self, self->m_cursor[menu]);
            mnuItemShowName(self, self->m_cursor[menu]);
            sprShow(rpk, 0x49, 0);
            sprShow(rpk, 0x4B, 0);
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
        if (changed & 2) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetLayer(rpk, 0x51, 2);
            sprSetTrackNo(rpk, 0x51, 1);
            rpk->setSprVis0C(0x51, 1);
            const MnuFixedVec3 &pos = g_itemSlotIconPos[self->m_cursor[list] + self->m_cursor[menu]];
            sprSetPos(rpk, 0x51, pos);
        }
    }
    return done;
}

#include "sdk/string.h"
#include "msg/msgman.h"
#include "sdk/stdio.h"
extern "C" int gamLookUpItem(GamMan *, int, int, int);
extern "C" void mnuItemReadExtraLines(MnuItemView *self)
{
    int i;
    int lineCount = 0;

    self->m_selItems[0] = -1;
    self->m_selLines[0] = 0;
    for (i = 0; gamLookUpItem(&g_gamMan, 0x63, i, 0) != -1; i++) {
        unsigned int bit = gamLookUpItem(&g_gamMan, 0x63, i, 3);
        if (bit != (unsigned int)-1) {
            // m_words[bit >> 5], written as pointer + index: the indexed form
            // swaps the operands of the add.
            int mask = *(g_magGameBits->m_words + (bit >> 5)) & (1 << (bit & 0x1F));
            int bitSet = mask != 0;
            int cond = (i != 0) ? bitSet : 1;
            if (cond) {
                self->m_selItems[lineCount++] = i;
                self->m_selItems[lineCount] = -1;
                char *lines = (char *)self->m_selLines;
                const char *lineText = msgGetText(gamLookUpItem(&g_gamMan, 0x63, i, 5));
                strcpy(lines + strlen(lines), lineText);
            }
        }
    }
}
#line 427

extern "C" void sprFadeOutColors(MnuRpk *, int, int, int *, int *);
extern "C" int mnuSelectStep(MnuSub104 *, int);
extern "C" int mnuSelectOpen(MnuSub104 *);
extern "C" int mnuSelectClose(MnuSub104 *);
extern "C" int mnuSelectGetResult(MnuSub104 *);
extern "C" void mnuSelectEnd(MnuSub104 *);
extern "C" void mnuItemReadExtraLines(MnuItemView *);
extern int g_sprClearBlackRgba[];
extern int g_sprDimBlackRgba[];
extern ScrMan g_scrMan;
extern "C" int mnuItemRunExtra(MnuItemView *self, int pad)
{
    int done = 0;

    switch ((int)self->m_subState) {
    case 0: {
        self->m_subState = 1;
        self->m_selRes = -1;
        MnuSub104 *sel = &self->m_select;
        mnuSelectOpen(sel);
        mnuItemReadExtraLines(self);
        int buttons = 0;
        for (int i = 0;; i++) {
            const MnuItemViewBase2 &items = *self;
            if (items.m_selItems[i] == -1) {
                break;
            }
            buttons |= 1 << i;
        }
        sel->m_winX = 0x82;
        sel->m_winY = 0x64;
        sel->m_winZ = 0x7FF8;
        MnuRpk *rpk = &self->m_rpk0;
        mnuSelectSetText(sel, (const char *)self->m_selLines, buttons | 0x40000);
        rpk->m_sprTbl[0x73].m_rgba[0] = 0;
        rpk->m_sprTbl[0x73].m_rgba[1] = 0;
        rpk->m_sprTbl[0x73].m_rgba[2] = 0;
        rpk->m_sprTbl[0x73].m_rgba[3] = 0;
        sprFadeInWithTrack(rpk, 0x73, 1, 0xA, 0, -1, g_sprClearBlackRgba, g_sprDimBlackRgba);
        sprFadeInWithTrack(rpk, 0x74, 1, 0xA, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
        sprFadeInWithTrack(rpk, 0x75, 1, 0xA, 1, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
        sprFadeInWithTrack(rpk, 0x76, 1, 0xA, 2, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
        sprFadeInWithTrack(rpk, 0x77, 1, 0xA, 3, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
        rpk->setSprVis0C(0x10, 2);
        rpk->setSprVis0C(0x0F, 2);
        rpk->setSprVis0C(0x52, 2);
        break;
    }
    case 1:
        self->m_subState = 6;
        break;
    case 6: {
        MnuSub104 *sel = &self->m_select;
        mnuSelectStep(sel, pad);
        int selResult = mnuSelectGetResult(sel);
        self->m_selRes = selResult;
        if (selResult >= 0) {
            sndPlaySe(&g_sndMan, 4);
            self->m_subState = 0xC;
        } else if (selResult == -3) {
            sndPlaySe(&g_sndMan, 2);
            self->m_subState = 0xC;
        }
        break;
    }
    case 12: {
        const MnuItemViewBase2 &view = *self;
        int selResult = self->m_selRes;
        if (selResult >= 0) {
            ((GamSysWork *)g_scrMan.m_varBufA)->m_useItemUid = gamLookUpItem(&g_gamMan, 0x63, view.m_selItems[selResult], 2);
            ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 3;
            ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 1;
            done = 1;
        } else {
            int prev = self->m_prevState[self->m_state];
            self->m_subState = 1;
            self->m_state = prev;
        }
        MnuSub104 *sel = &self->m_select;
        MnuRpk *rpk = &self->m_rpk0;
        mnuSelectEnd(sel);
        mnuSelectStep(sel, pad);
        mnuSelectClose(sel);
        sprFadeOutColors(rpk, 0x73, 6, g_sprClearBlackRgba, g_sprDimBlackRgba);
        sprFadeOut(rpk, 0x74, 6);
        sprFadeOut(rpk, 0x75, 6);
        sprFadeOut(rpk, 0x76, 6);
        sprFadeOut(rpk, 0x77, 6);
        rpk->setSprVis0C(0x10, 1);
        rpk->setSprVis0C(0x0F, 1);
        rpk->setSprVis0C(0x52, 1);
        break;
    }
    }
    return done;
}

extern "C" int mnuItemRunGift(MnuItemView *self, const BedPad *pad)
{
    int changed = 0;
    int done = 0;
    int list = 0;
    int menu = 1;

    switch ((int)self->m_subState) {
    case 0: {
        self->m_giftWin = sceneOpenWindow(&((MagSystem *)self->m_sys)->m_scene, 0x200, 0x100, 0, -1);
        sceneClearPage(&((MagSystem *)self->m_sys)->m_scene, self->m_giftWin);
        MnuRpk *rpk = &self->m_rpk0;
        ((MagSystem *)self->m_sys)->setWindowRect(self->m_giftWin, 0xA0, 0x82, 0x32767, 0x200, 0x100);
        sceneHideWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_giftWin, 0);
        ((MagSystem *)self->m_sys)->drawWindowText(self->m_giftWin, 0, 0, (int)"Choose a gift to offer.", 0);
        sceneFadeInWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_giftWin, 0xA, 0, 0x80);
        self->m_cursor[list] = 2;
        self->m_cursor[menu] = 0;
        sprSetLayer(rpk, 3, 2);
            sprSetTrackNo(rpk, 0x3, 1);
            sprSetTrackNo(rpk, 0x4, 1);
            sprSetTrackNo(rpk, 0x5, 1);
            sprSetTrackNo(rpk, 0x6, 1);
            sprSetTrackNo(rpk, 0x7, 1);
            sprSetTrackNo(rpk, 0x8, 1);
            sprSetTrackNo(rpk, 0x9, 1);
        self->m_subState = 1;
        rpk->m_sprTbl[0x4D].m_iconId = 0x5C;
        sprFadeInWithTrack(rpk, 0x74, 1, 0xA, 0, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
        sprFadeInWithTrack(rpk, 0x77, 1, 0xA, 3, -1, g_itemClearWhiteRgba, g_itemFadeFullWhiteRgba);
        sprSetXy(rpk, 0x74, 0x870, 0x640);
        sprSetXy(rpk, 0x77, 0x1690, 0xA40);
    }
        /* fallthrough */
    case 1: {
        MnuRpk *rpk = &self->m_rpk0;
        sprShow(rpk, 0xA, 0);
        sprShow(rpk, 0xB, 0);
        sprSetLayer(rpk, 0x51, 2);
        if (self->m_equipIdx < 0) {
            rpk->setSprVis10(0x49, 0);
        }
        if (self->m_weaponIdx < 0) {
            rpk->setSprVis10(0x4B, 0);
        }
            sprShow(rpk, 0x51, 0);
            sprSetPos(rpk, 0x51, g_itemCursorPos[self->m_cursor[menu]]);
            sprSetColorFade(rpk, 0x51, 0x100, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
            changed |= 1;
        self->m_subState = 6;
        rpk->setSprVis10(0xA, 0);
        rpk->setSprVis10(0xB, 0);
        rpk->setSprVis10(0xC, 0);
        rpk->setSprVis10(0xD, 0);
        rpk->setSprVis10(0xE, 0);
        rpk->setSprVis10(0xF, 0);
        rpk->setSprVis10(0x10, 0);
        rpk->setSprVis10(0x49, 0);
        rpk->setSprVis10(0x4A, 0);
        rpk->setSprVis10(0x4B, 0);
        rpk->setSprVis10(0x4C, 0);
        rpk->setSprVis10(0x52, 0);
        rpk->setSprVis10(0x53, 0);
        rpk->setSprVis10(0x54, 0);
        rpk->setSprVis10(0x55, 0);
        rpk->setSprVis10(0x56, 0);
        rpk->setSprVis10(0x57, 0);
        rpk->setSprVis10(0x4F, 0);
        rpk->setSprVis10(0x50, 0);
        rpk->setSprVis10(0x3C, 0);
        rpk->setSprVis10(0x63, 0);
        break;
    }
    case 6:
        done = 0;
        break;
    }
    if (padRepeat(pad, 0x10) || padRepeat(pad, 0x40) || padRepeat(pad, 0x80) || padRepeat(pad, 0x20)) {
        sndPlaySe(&g_sndMan, 1);
        if (self->m_cursor[list] == 2) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
    }
    if (pad->m_dpadRepeat & 0x10) {
        changed |= 3;
        if (self->m_cursor[menu] >= 4) {
            self->m_cursor[menu] -= 4;
        } else {
            self->m_cursor[menu] += 8;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        changed |= 3;
        if (self->m_cursor[menu] < 8) {
            self->m_cursor[menu] += 4;
        } else {
            self->m_cursor[menu] -= 8;
        }
    }
    if (pad->m_dpadRepeat & 0x80) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 0) {
            self->m_cursor[menu] += 3;
        } else {
            self->m_cursor[menu] -= 1;
        }
    }
    if (pad->m_dpadRepeat & 0x20) {
        changed |= 3;
        if (self->m_cursor[menu] % 4 == 3) {
            self->m_cursor[menu] -= 3;
        } else {
            self->m_cursor[menu] += 1;
        }
    }
    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        if (mnuItemGetUid(self, self->m_cursor[menu]) != 0xA00) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 0);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
            self->m_state = 0xD;
            self->m_prevState[0xD] = 0xB;
            self->m_subState = 0;
            sndPlaySe(&g_sndMan, 4);
            sprSetColorFade(rpk, 0x51, 4, 0xA, g_sprDimWhiteRgba, g_sprOpaqueWhiteRgba);
        }
    }
    if (((padTriggerU(pad) >> 13) & 1) || ((padTriggerU(pad) >> 3) & 1)) {
        sndPlaySe(&g_sndMan, 4);
        done = 1;
        sceneFadeOutWindow(&((MagSystem *)self->m_sys)->m_scene, self->m_giftWin, 0xA, 0, 0x80);
        ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 1;
        ((GamSysWork *)g_scrMan.m_varBufA)->m_useItemUid = 0xA00;
    }
    if (changed != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk0;
            sprShow(rpk, 0xA, 0);
            sprShow(rpk, 0xB, 0);
            mnuItemShowSmells(self, self->m_cursor[menu], 0);
            mnuItemShowSmellBox(self, self->m_cursor[menu]);
            mnuItemShowName(self, self->m_cursor[menu]);
            sprShow(rpk, 0x49, 0);
            sprShow(rpk, 0x4B, 0);
            sprSetTrackNo(rpk, self->m_cursor[menu] + 0x30, 1);
            rpk->setSprVis0C(self->m_cursor[menu] + 0x30, 1);
        }
        if (changed & 2) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSetLayer(rpk, 0x51, 2);
            sprSetTrackNo(rpk, 0x51, 1);
            rpk->setSprVis0C(0x51, 1);
            const MnuFixedVec3 &pos = g_itemSlotIconPos[self->m_cursor[list] + self->m_cursor[menu]];
            sprSetPos(rpk, 0x51, pos);
        }
    }
    return done;
}

extern "C" int mnuItemRunGiftAction(MnuItemView *self, const BedPad *pad)
{
    int changed = 0;

    switch (self->m_subState) {
    case 0:
    case 1: {
        self->m_optCursor = 4;
        self->m_subState = 6;
        if (mnuItemGetUid(self, self->m_curSlot) == 0xA00) {
            self->m_subState = 0xC;
            break;
        }
        self->m_optSpr[0] = 0x21;
        self->m_optSpr[1] = 0x1E;
        self->m_optSpr[2] = 0x22;
        self->m_optSpr[3] = 0x1F;
        self->m_optSpr[4] = 0x25;
        self->m_optSpr[5] = -1;
        MnuRpk *rpk = &self->m_rpk0;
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
        sprFadeInWithTrack(rpk, 0x1E, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
        sprFadeInWithTrack(rpk, 0x22, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
        sprFadeInWithTrack(rpk, 0x21, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
        sprFadeInWithTrack(rpk, 0x1F, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
        sprFadeInWithTrack(rpk, 0x25, 1, 0xA, 0, -1, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
        changed = 1;
        break;
    }
    case 12: {
        MnuRpk *rpk = &self->m_rpk0;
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
        int prev = self->m_prevState[self->m_state];
        self->m_subState = 1;
        self->m_state = prev;
        break;
    }
    case 6:
        break;
    case 16: {
        MnuRpk *rpk = &self->m_rpk0;
        rpk->setSprVis0C(self->m_optSpr[0], 0);
        rpk->setSprVis0C(self->m_optSpr[1], 0);
        rpk->setSprVis0C(self->m_optSpr[2], 0);
        rpk->setSprVis0C(self->m_optSpr[3], 0);
        rpk->setSprVis0C(self->m_optSpr[4], 0);
        self->m_state = 0xD;
        self->m_prevState[0xD] = 0xC;
        self->m_subState = 0;
        break;
    }
    }
    if (pad->m_dpadRepeat & 0x10) {
        const MnuItemViewBase2 &view = *self;
        if (self->m_optCursor > 0) {
            sprSetTrackNo(&self->m_rpk0, view.m_optSpr[self->m_optCursor], 0);
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        const MnuItemViewBase2 &view = *self;
        if (view.m_optSpr[self->m_optCursor + 1] != -1) {
            sprSetTrackNo(&self->m_rpk0, view.m_optSpr[self->m_optCursor], 0);
        }
    }
    if (pad->m_dpadRepeat & 0x10) {
        int *cur = &self->m_optCursor;
        if (*cur > 0) {
            *cur = *cur - 1;
            sndPlaySe(&g_sndMan, 1);
            changed |= 1;
        }
    }
    if (pad->m_dpadRepeat & 0x40) {
        int *cur = &self->m_optCursor;
        if (self->nextOptSpr(*cur) != -1) {
            *cur = *cur + 1;
            sndPlaySe(&g_sndMan, 1);
            changed |= 1;
        }
    }
    if ((unsigned short)((pad->m_trigger >> 14) & 1)) {
        switch (self->optSpr(self->m_optCursor)) {
        case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
            sndPlaySe(&g_sndMan, 3);
            break;
        case 0x25:
            self->m_subState = 0x10;
            sndPlaySe(&g_sndMan, 4);
            break;
        }
    }
    if ((padTriggerU(pad) >> 13) & 1) {
        self->m_subState = 0xC;
        sndPlaySe(&g_sndMan, 2);
        changed |= 2;
    }
    if (changed != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk0;
            const int *cur = &self->m_optCursor;
            const MnuItemViewBase2 &view = *self;
            sprSetTrackNo(rpk, view.m_optSpr[*cur], 3);
            rpk->setSprVis0C(view.m_optSpr[*cur], 1);
#ifdef ROR_ENHANCE
            ror_enhance_choose(&rpk->m_sprTbl[view.m_optSpr[*cur]]);
#endif
        }
    }
    return 0;
}

extern "C" int mnuItemRunGiftConfirm(MnuItemView *self, const BedPad *pad)
{
    int *choice;
    int dirtyFlags;
    int done;
    unsigned short trig;
    unsigned int subState;
    MnuRpk *initRpk;
    MnuRpk *closeRpk;
    MnuRpk *yesRpk;
    MnuRpk *noRpk;

    subState = self->m_subState;
    dirtyFlags = 0;
    done = 0;
    switch (subState) {
    case 0:
        self->m_choice1 = 0;
        /* fallthrough */
    case 1:
        initRpk = &self->m_rpk0;
        self->m_subState = 6U;
        dirtyFlags = 1;
        sprSetTrackAndMotion(initRpk, 0x26, 1, -1);
        sprSetTrackAndMotion(initRpk, 0x27, 1, -1);
        sprSetTrackAndMotion(initRpk, 0x28, 1, -1);
        sprSetTrackAndMotion(initRpk, 0x29, 1, -1);
        self->m_choice1 = 0;
        break;
    case 6:
        if ((pad->m_dpadRepeat & 0x10) && ((choice = &self->m_choice1, *choice) == 1)) {
            dirtyFlags = 1;
            sndPlaySe(&g_sndMan, 1);
            *choice = 0;
        }
        if ((pad->m_dpadRepeat & 0x40) && ((choice = &self->m_choice1, *choice) == 0)) {
            dirtyFlags |= 2;
            sndPlaySe(&g_sndMan, 1);
            *choice = 1;
        }
        trig = pad->m_trigger;
        if ((trig >> 14) & 1) {
            switch (self->m_choice1) {
            case 0:
                dirtyFlags |= 4;
                break;
            case 1:
                dirtyFlags |= 8;
                break;
            }
        }
        if ((trig >> 13) & 1) {
            dirtyFlags |= 8;
            self->m_choice1 = 1;
        }
        if (dirtyFlags & 4) {
            sndPlaySe(&g_sndMan, 4);
            self->m_subState = 7U;
        }
        if (dirtyFlags & 8) {
            sndPlaySe(&g_sndMan, 3);
            goto block_35;
        }
        break;
    case 7:
        self->m_subState = 8U;
        break;
    case 8:
        self->m_subState = 9U;
        break;
    case 9:
        self->m_subState = 0xAU;
        break;
    case 10:
block_35:
        self->m_subState = 0xCU;
        break;
    case 12:
        closeRpk = &self->m_rpk0;
        sprFadeOut(closeRpk, 0x26, 6);
        sprFadeOut(closeRpk, 0x27, 6);
        sprFadeOut(closeRpk, 0x28, 6);
        sprFadeOut(closeRpk, 0x29, 6);
        sprFadeOut(closeRpk, 0x2A, 6);
        sprFadeOut(closeRpk, 0x2B, 6);
        if (self->m_choice1 == 1) {
            int curState = self->m_state;
            int prev = self->m_prevState[curState];
            self->m_subState = 1;
            self->m_state = prev;
        } else {
            ((GamSysWork *)g_scrMan.m_varBufA)->m_useItemUid = mnuItemGetUid(self, self->m_curSlot);
            ((GamSysWork *)g_scrMan.m_varBufA)->m_menuEvt = 3;
            ((GamSysWork *)g_scrMan.m_varBufA)->m_itemTabReq = 1;
            done = 1;
        }
        break;
    }
    if (dirtyFlags != 0) {
        if (dirtyFlags & 1) {
            yesRpk = &self->m_rpk0;
            sprSetTrackAndMotion(yesRpk, 0x2A, 1, -1);
            sprSetTrackAndMotion(yesRpk, 0x2B, 0, -1);
            yesRpk->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            yesRpk->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            yesRpk->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            yesRpk->m_sprTbl[0x2A].m_rgba[3] = 0x80;
            yesRpk->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            yesRpk->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            yesRpk->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            yesRpk->m_sprTbl[0x2B].m_rgba[3] = 0x28;
        }
        if (dirtyFlags & 2) {
            noRpk = &self->m_rpk0;
            sprSetTrackAndMotion(noRpk, 0x2A, 0, -1);
            sprSetTrackAndMotion(noRpk, 0x2B, 1, -1);
            noRpk->m_sprTbl[0x2A].m_rgba[0] = 0x80;
            noRpk->m_sprTbl[0x2A].m_rgba[1] = 0x80;
            noRpk->m_sprTbl[0x2A].m_rgba[2] = 0x80;
            noRpk->m_sprTbl[0x2A].m_rgba[3] = 0x28;
            noRpk->m_sprTbl[0x2B].m_rgba[0] = 0x80;
            noRpk->m_sprTbl[0x2B].m_rgba[1] = 0x80;
            noRpk->m_sprTbl[0x2B].m_rgba[2] = 0x80;
            noRpk->m_sprTbl[0x2B].m_rgba[3] = 0x80;
        }
    }
    return done;
}

extern "C" int mnuGetUsedItemUid()
{
    int useUid = -1;

    if (g_gamSysWork->m_menuEvt == 2) {
        useUid = g_gamSysWork->m_useItemUid;
        if (useUid == 0xA00) {
            useUid = -1;
        }
    }
    return useUid;
}

extern "C" int sprSetTrackNo(MnuRpk *, int, int);
extern "C" int mnuRpkGetTextWidth(MnuRpk *, const char *theText);
extern "C" void textGetLine(MnuRpk *, unsigned char *, unsigned char *, int);
extern int g_itemEmptyNamePtr;
extern int g_itemTextColor;
extern "C" void mnuItemShowName(MnuItemView *self, int slotIdx)
{
    char *str;
    MnuRpk *rpk = &self->m_rpk0;
    int item = 0xA00;
    str = 0;
    rpk->m_sprTbl[0x12].m_color = &g_itemTextColor;
    if (slotIdx >= 0) {
        if (slotIdx < 12) {
            item = mnuItemGetUid(self, slotIdx);
        } else if (slotIdx == 12) {
            item = self->m_item12;
        } else if (slotIdx == 13) {
            item = self->m_item13;
        }
        if (item != 0xA00) {
            int itemId = item & 0xFFFF;
            GamUnqMan *unq = g_gamMan.getUnqMan();
            unqGetValue(unq, itemId, 0xB, (int *)&str);
            if (str == 0) {
                str = *(char **)&g_itemEmptyNamePtr;
            }
            mnuRpkGetTextWidth(rpk, str);
            unqGetValue(unq, itemId, 0xC, (int *)&str);
            if (str == 0) {
                str = *(char **)&g_itemEmptyNamePtr;
            }
            int textWidth = mnuRpkGetTextWidth(rpk, str);
            char *itemName = str;
            rpk->m_sprTbl[0x12].m_textX = 0;
            rpk->m_sprTbl[0x12].m_textY = 0;
            rpk->m_sprTbl[0x12].m_text = itemName;
            rpk->m_sprTbl[0x12].m_basePos[0] = (0x100 - (textWidth >> 1)) * 0x10;
            sprSetTrackNo(rpk, 0x12, 0);
            rpk->setSprVis0C(0x12, 1);
        }
    }
}

static inline int BC8F8_game(GamMan *gam) { return (int)gam->getUnqMan(); }
extern int g_itemEmptyNamePtr;
extern int g_itemTextColor;
extern int g_itemDescLines;
extern "C" void mnuItemShowText(MnuItemView *self, int slotIdx, int pageIdx)
{
    struct { char *sp0; } stack;
    char *line2Buf;
    char *line3Buf;
    int itemId;
    int firstLine;
    int itemUid;
    int unqMan;
    MnuRpk *rpk;

    rpk = &self->m_rpk0;
    itemUid = 0xA00;
    rpk->m_sprTbl[0x5C].m_color = &g_itemTextColor;
    rpk->m_sprTbl[0x5D].m_color = &g_itemTextColor;
    rpk->m_sprTbl[0x5E].m_color = &g_itemTextColor;
    rpk->m_sprTbl[0x5F].m_color = &g_itemTextColor;
    if (slotIdx >= 0) {
        if (slotIdx < 12) itemUid=mnuItemGetUid(self,slotIdx);
        else if (slotIdx==12) itemUid=self->m_item12;
        else if (slotIdx==13) itemUid=self->m_item13;
        if (itemUid != 0xA00) {
            itemId = itemUid & 0xFFFF;
            unqMan = BC8F8_game(&g_gamMan);
            unqGetValue((GamUnqMan *)unqMan, itemId, 0xB, (int *)&stack);
            if (stack.sp0 == 0) {
                stack.sp0 = (*(char **)&g_itemEmptyNamePtr);
            }
            mnuRpkGetTextWidth(rpk, stack.sp0);
            unqGetValue((GamUnqMan *)unqMan, itemId, 0xC, (int *)&stack);
            if (stack.sp0 == 0) {
                stack.sp0 = (*(char **)&g_itemEmptyNamePtr);
            }
            mnuRpkGetTextWidth(rpk, stack.sp0);
            char *itemName = stack.sp0;
            rpk->m_sprTbl[0x5C].m_textX = 0;
            rpk->m_sprTbl[0x5C].m_textY = 0;
            rpk->m_sprTbl[0x5C].m_text = itemName;
            sprSetTrackNo(rpk, 0x5C, 0);
            rpk->m_sprTbl[0x5C].m_vis0C = 1;
            unqGetValue((GamUnqMan *)unqMan, itemId, 0x25, (int *)&stack);
            if (stack.sp0 == 0) {
                stack.sp0 = (*(char **)&g_itemEmptyNamePtr);
            }
            firstLine = pageIdx * 3;
            textGetLine(rpk, (unsigned char *)stack.sp0, (unsigned char *)&g_itemDescLines, firstLine);
            rpk->m_sprTbl[0x5D].m_textX = 0;
            line2Buf = (char *)&g_itemDescLines + 0x40;
            line3Buf = (char *)&g_itemDescLines + 0x80;
            rpk->m_sprTbl[0x5D].m_textY = 0;
            rpk->m_sprTbl[0x5D].m_text = (char *)&g_itemDescLines;
            sprSetTrackNo(rpk, 0x5D, 0);
            rpk->m_sprTbl[0x5D].m_vis0C = 1;
            textGetLine(rpk, (unsigned char *)stack.sp0, (unsigned char *)line2Buf, firstLine + 1);
            rpk->m_sprTbl[0x5E].m_textX = 0;
            rpk->m_sprTbl[0x5E].m_textY = 0;
            rpk->m_sprTbl[0x5E].m_text = line2Buf;
            sprSetTrackNo(rpk, 0x5E, 0);
            rpk->m_sprTbl[0x5E].m_vis0C = 1;
            textGetLine(rpk, (unsigned char *)stack.sp0, (unsigned char *)line3Buf, firstLine + 2);
            rpk->m_sprTbl[0x5F].m_textX = 0;
            rpk->m_sprTbl[0x5F].m_textY = 0;
            rpk->m_sprTbl[0x5F].m_text = line3Buf;
            sprSetTrackNo(rpk, 0x5F, 0);
            rpk->m_sprTbl[0x5F].m_vis0C = 1;
        }
    }
}

static inline GamUnqMan *gamSub22220() {
    return g_gamMan.getUnqMan();
}

extern "C" int mnuItemGetSmellName(int unused, unsigned int itemUid)
{
    int smellName;
    GamUnqMan *unqMan = gamSub22220();
    unsigned short itemId = itemUid & 0xFFFF;
    smellName = 0;
    if (unqCheckFlag(unqMan, itemId, 4) != 0) {
        unqGetValue(unqMan, itemId, 0xC, &smellName);
    } else {
        smellName = g_itemMysteryNamePtr;
    }
    return smellName;
}

extern int g_itemSmellTextColor;
extern "C" int mnuItemGetSmellName(int, unsigned int);
static inline void sprSetWidth(MnuRpk *rpk, int sprIdx, int textWidth)
{
    rpk->m_sprTbl[sprIdx].m_forceW = 0xA00;
    if (textWidth > 120) {
        rpk->m_sprTbl[sprIdx].m_forceW = (int)(120.0f / (float)textWidth * 160.0f) * 16;
    }
}
static inline void sprSetText(MnuRpk *rpk, int sprIdx, char *text)
{
    rpk->m_sprTbl[sprIdx].m_textX = 0;
    rpk->m_sprTbl[sprIdx].m_textY = 0;
    rpk->m_sprTbl[sprIdx].m_text = text;
}
extern "C" void mnuItemShowSmells(MnuItemView *self, int slot, int mode)
{
    int item = 0xA00;
    int track;
    switch (mode) {
    case 0:
    default:
        track = 0;
        break;
    case 1:
        track = 1;
        break;
    }
    MnuRpk *rpk = &self->m_rpk0;
    rpk->m_sprTbl[0x6F].m_color = &g_itemSmellTextColor;
    rpk->m_sprTbl[0x70].m_color = &g_itemSmellTextColor;
    rpk->m_sprTbl[0x71].m_color = &g_itemSmellTextColor;
    if (self->m_smellEnabled != 0 && slot >= 0) {
        if (slot < 12) {
            item = mnuItemGetUid(self, slot);
        } else if (slot == 12) {
            item = self->m_item12;
        } else if (slot == 13) {
            item = self->m_item13;
        }
        if (item != 0xA00) {
            short smellUid;
            int itemId = item & 0xFFFF;
            unqGetValue(g_gamMan.getUnqMan(), itemId, 0x10, &smellUid);
            if (smellUid != 0xA00) {
                char *text = (char *)mnuItemGetSmellName((int)self, smellUid);
                if (text == 0) {
                    text = *(char **)&g_itemEmptyNamePtr;
                }
                MnuRpk *rpk = &self->m_rpk0;
                sprSetWidth(rpk, 0x6F, mnuRpkGetTextWidth(rpk, text));
                sprSetText(rpk, 0x6F, text);
                sprSetTrackNo(rpk, 0x6F, track);
                rpk->setSprVis0C(0x6F, 1);
            }
            unqGetValue(g_gamMan.getUnqMan(), itemId, 0x11, &smellUid);
            if (smellUid != 0xA00) {
                char *text = (char *)mnuItemGetSmellName((int)self, smellUid);
                if (text == 0) {
                    text = *(char **)&g_itemEmptyNamePtr;
                }
                MnuRpk *rpk = &self->m_rpk0;
                sprSetWidth(rpk, 0x70, mnuRpkGetTextWidth(rpk, text));
                sprSetText(rpk, 0x70, text);
                sprSetTrackNo(rpk, 0x70, track);
                rpk->setSprVis0C(0x70, 1);
            }
            unqGetValue(g_gamMan.getUnqMan(), itemId, 0x12, &smellUid);
            if (smellUid != 0xA00) {
                char *text = (char *)mnuItemGetSmellName((int)self, smellUid);
                if (text == 0) {
                    text = *(char **)&g_itemEmptyNamePtr;
                }
                MnuRpk *rpk = &self->m_rpk0;
                sprSetWidth(rpk, 0x71, mnuRpkGetTextWidth(rpk, text));
                sprSetText(rpk, 0x71, text);
                sprSetTrackNo(rpk, 0x71, track);
                rpk->setSprVis0C(0x71, 1);
            }
        }
    }
}

extern int g_itemFadeTargetDimRgba[];
// A sprite's colour kept in its spare one, to fade from or to it.
extern "C" void mnuItemShowSmellBox(MnuItemView *self, int slot)
{
    int found = 0;

    if (self->m_smellEnabled != 0) {
        if ((unsigned int)slot < 12) {
            int uid = mnuItemGetUid(self, slot);
            if (uid != 0xA00) {
                short smellUid;
                GamUnqMan *unq = g_gamMan.getUnqMan();
                int itemId = uid & 0xFFFF;
                unqGetValue(unq, itemId, 0x10, &smellUid);
                found = smellUid != 0xA00;
                unqGetValue(unq, itemId, 0x11, &smellUid);
                if (smellUid != 0xA00) {
                    found = 1;
                }
                unqGetValue(unq, itemId, 0x12, &smellUid);
                if (smellUid != 0xA00) {
                    found = 1;
                }
            }
        }
        if (found == 1) {
            if (self->m_scentShown == 0) {
                MnuRpk *rpk = &self->m_rpk0;
                sprSetTrackAndMotion(rpk, 0x6A, 2, -1);
                sprSaveColor(rpk, 0x6A);
                sprSetColorFade(rpk, 0x6A, 1, 1, rpk->m_sprTbl[0x6A].m_savedRgba, g_itemTargetWhiteRgba);
                sprSetTrackAndMotion(rpk, 0x6B, 1, -1);
                sprSetTrackAndMotion(rpk, 0x6C, 1, -1);
                sprSetTrackAndMotion(rpk, 0x6D, 1, -1);
                sprSetTrackAndMotion(rpk, 0x6E, 1, -1);
                sprSaveColor(rpk, 0x6B);
                sprSetColorFade(rpk, 0x6B, 1, 2, rpk->m_sprTbl[0x6B].m_savedRgba, g_itemFadeTargetDimRgba);
                sprSaveColor(rpk, 0x6C);
                sprSetColorFade(rpk, 0x6C, 1, 2, rpk->m_sprTbl[0x6C].m_savedRgba, g_itemFadeTargetDimRgba);
                sprSaveColor(rpk, 0x6D);
                sprSetColorFade(rpk, 0x6D, 1, 2, rpk->m_sprTbl[0x6D].m_savedRgba, g_itemFadeTargetDimRgba);
                sprSaveColor(rpk, 0x6E);
                sprSetColorFade(rpk, 0x6E, 1, 2, rpk->m_sprTbl[0x6E].m_savedRgba, g_itemFadeTargetDimRgba);
                sprSaveColor(rpk, 0x6F);
                sprSetColorFade(rpk, 0x6F, 1, 0xA, rpk->m_sprTbl[0x6F].m_savedRgba, g_itemTargetWhiteRgba);
                sprSaveColor(rpk, 0x70);
                sprSetColorFade(rpk, 0x70, 1, 0xA, rpk->m_sprTbl[0x70].m_savedRgba, g_itemTargetWhiteRgba);
                sprSaveColor(rpk, 0x71);
                sprSetColorFade(rpk, 0x71, 1, 0xA, rpk->m_sprTbl[0x71].m_savedRgba, g_itemTargetWhiteRgba);
                sprSetTrackAndMotion(rpk, 0x6F, 0, -1);
                sprSetTrackAndMotion(rpk, 0x70, 0, -1);
                sprSetTrackAndMotion(rpk, 0x71, 0, -1);
                sprSetTrackNo(rpk, 0x6F, 0);
                sprSetTrackNo(rpk, 0x70, 0);
                sprSetTrackNo(rpk, 0x71, 0);
                rpk->setSprVis0C(0x6F, 1);
                rpk->setSprVis0C(0x70, 1);
                rpk->setSprVis0C(0x71, 1);
                self->m_scentShown = 1;
            }
        } else if (self->m_scentShown == 1) {
            MnuRpk *rpk = &self->m_rpk0;
            sprSaveColor(rpk, 0x6A);
            sprSetColorFade(rpk, 0x6A, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x6A].m_savedRgba);
            sprSaveColor(rpk, 0x6B);
            sprSetColorFade(rpk, 0x6B, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x6B].m_savedRgba);
            sprSaveColor(rpk, 0x6C);
            sprSetColorFade(rpk, 0x6C, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x6C].m_savedRgba);
            sprSaveColor(rpk, 0x6D);
            sprSetColorFade(rpk, 0x6D, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x6D].m_savedRgba);
            sprSaveColor(rpk, 0x6E);
            sprSetColorFade(rpk, 0x6E, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x6E].m_savedRgba);
            sprSaveColor(rpk, 0x6F);
            sprSetColorFade(rpk, 0x6F, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x6F].m_savedRgba);
            sprSaveColor(rpk, 0x70);
            sprSetColorFade(rpk, 0x70, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x70].m_savedRgba);
            sprSaveColor(rpk, 0x71);
            sprSetColorFade(rpk, 0x71, 2, 0xA, g_itemClearWhiteRgba, rpk->m_sprTbl[0x71].m_savedRgba);
            self->m_scentShown = 0;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/001B64C4", D_002FB188);

INCLUDE_RODATA("asm/nonmatchings/unk/001B64C4", D_002FB190);

