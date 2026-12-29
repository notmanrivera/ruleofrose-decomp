#include "include_asm.h"
#include "mnu/mnusvld.h"
#include <sdk/string.h>
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "game/gamflags.h"
#include "snd/sndman.h"
#include "unk/0020ED9C.h"
#include "msg/msgman.h"
extern unsigned int s_svldSlotTextColor[];
extern char g_svldSlotDateText[0x80] __attribute__((aligned(8)));
extern char g_svldSlotChapterText[0x80] __attribute__((aligned(8)));
extern char g_svldCorruptMsgBuf[0xA0] __attribute__((aligned(8)));
struct SndMan;
struct MnuDlgObj;
extern "C" int sprSetTrackNo(MnuRpk *, int, int);
extern "C" void mnuMcdSetLoadArgs(MnuMcd *, const char *, int, void *, int, void *);
extern "C" void mnuSvldSetRowLook(MnuSvld *, int, unsigned int) ASM_NOTHROW;
extern "C" void mnuSvldMakeFileName(MnuSvld *, int, char *);
extern "C" void mnuSvldFindSlotFile(MnuSvld *, int, char *);
extern "C" int mnuMcdRequestCommand(MnuMcd *, int);
extern "C" int sprSetMotionNo(MnuRpk *, int, int);
extern "C" void mnuSvldTerm(MnuSvld *);
extern "C" void mnuSvldLoadPack(MnuSvld *);
extern "C" int mnuSvldOpen(MnuSvld *);
extern "C" int mnuSvldClose(MnuSvld *);
extern "C" int mnuSvldResetCursors(MnuSvld *);
extern "C" void mnuSvldClearSlots(MnuSvld *);
extern "C" void mnuSvldShowRow(MnuSvld *, int, int);
extern "C" void mnuSvldShowRows(MnuSvld *);
extern "C" void mnuSvldReadSlots(MnuSvld *) ASM_NOTHROW;
extern "C" void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
extern "C" void mnuDlgFreeLines(MnuDlgObj *, char **, int);
extern "C" void mnuDlgAllocLines(MnuDlgObj *, char **, int, int);
extern "C" int mnuDlgRunChoice(void *, int);
extern "C" int func_001A557C(void *, int);
extern "C" int mnuRpkInit(MnuRpk *, int);
extern "C" int mnuRpkDraw(MnuRpk *);
extern "C" int mnuRpkStep(MnuRpk *);
extern "C" int mnuRpkTerm(MnuRpk *);
extern "C" int mnuRpkOpenFont(MnuRpk *, const char *, int);
extern "C" void mnuMcdMakeSums(MnuMcd *, unsigned char *);
extern "C" int mnuSvldRun(MnuSvld *self, const BedPad *pad);
extern "C" void gamFadeOutIcon(GamMan *, int, int);
extern "C" int gamMakeSave(GamMan *, void *);
extern "C" int gamReadSave(GamMan *, void *);
extern "C" void assertFailed(const char *, int, const char *);
extern "C" int mnuMcdGetFileNum(MnuMcd *);
extern int s_svldRpkEntries;
extern int s_svldCells;
extern MnuRpkInitEnt s_svldInitEnts[];
extern int _9MagSystem$m_current_system;
extern const char D_002F9118[];
extern const char D_002F9120[];
extern const char D_002F91E8[];
extern const char D_002F91F8[];
extern const char D_002F9248[];
extern const char D_002F9268[];
extern const char D_002F9278[];
extern int D_002F9428;
extern int D_002F9430;
extern BedMemory g_bedMemory;

static inline unsigned int padTrigU_F40(int pad) { return ((const BedPad *)pad)->m_trigger; }

// mnuDlgRun .. mnuDlgAllocText were game/mnudlg's: config/splits_manual.tsv
extern "C" int mnuDlgRun(MnuDlg *self, int pad)
{
    int done = 0;

    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step) {
    case 0:
        self->m_step = 1;
        break;
    case 1:
        self->m_step = 2;
        break;
    case 2:
        if (self->m_mode == 0) {
            int choiceDone = mnuDlgRunChoice(self, pad);
            if (choiceDone == 0) {
            } else if (choiceDone == 1) {
                self->m_step = 4;
            }
        }
        func_001A557C(self, pad);
        break;
    case 4:
        self->m_step = 5;
    case 3:
    case 5:
    default:
        done = 1;
        break;
    }
    return done;
}

extern "C" int mnuDlgClear(MnuDlg *self)
{
    int i;

    self->m_winId = -1;
    for (i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_active = 0;
    self->m_max[1] = 2;
    self->m_max[2] = 2;
    self->m_max[0] = 1;
    for (i = 0; i < 16; i++) {
        self->m_titleLines[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        self->m_bodyLines[i] = 0;
    }
    return 0;
}

extern "C" void mnuDlgAllocText(MnuDlg *self)
{
    mnuDlgAllocLines((MnuDlgObj *)self, self->m_titleLines, 0x10, 0x100);
    mnuDlgAllocLines((MnuDlgObj *)self, self->m_bodyLines, 0x10, 0x100);
}

extern "C" void mnuDlgFreeText(MnuDlg *self)
{
    mnuDlgFreeLines((MnuDlgObj *)self, self->m_titleLines, 0x10);
    mnuDlgFreeLines((MnuDlgObj *)self, self->m_bodyLines, 0x10);
}

extern "C" char *strncpy(char *, const char *, unsigned int);
// Splits a text at "#0" into slots, one string each; "##" ends it.
static inline void splitLines(char *cursor, int *count, char **slots)
{
    int lineCount = 0;
    while (*cursor != 0) {
        char *next = strstr(cursor, D_002F9118);
        char *end = strstr(cursor, D_002F9120);
        if (next == 0) {
            if (end == 0) {
                if (strlen(cursor) != 0) {
                    strcpy(slots[lineCount++], cursor);
                }
            } else {
                int len = end - cursor;
                strncpy(slots[lineCount], cursor, len);
                slots[lineCount++][len] = 0;
            }
            break;
        } else {
            int len;
            if (end == 0) {
                len = next - cursor;
                strncpy(slots[lineCount], cursor, len);
                slots[lineCount++][len] = 0;
                cursor = next + 2;
            } else if ((len = next - cursor) < end - cursor) {
                strncpy(slots[lineCount], cursor, len);
                slots[lineCount++][len] = 0;
                cursor = next + 2;
            } else {
                len = end - cursor;
                strncpy(slots[lineCount], cursor, len);
                slots[lineCount++][len] = 0;
                break;
            }
        }
    }
    *count = lineCount;
}

extern "C" void mnuDlgSetTexts(MnuDlg *self, char *titleText, char *bodyText, int winX, int winY, int optX, int optY)
{
    int one = 1;
    if (self->m_open != 0 && self->m_active != one) {
        self->m_active = 1;
        self->m_result = -1;
        self->m_arg3 = winX;
        self->m_arg4 = winY;
        self->m_arg5 = optX;
        self->m_arg6 = optY;
        splitLines(titleText, &self->m_max[0], self->m_titleLines);
        splitLines(bodyText, &self->m_max[1], self->m_bodyLines);
    }
}

static inline void putLine(char **lines, int lineIdx, const char *str, int len)
{
    strncpy(lines[lineIdx], str, len);
    lines[lineIdx][len] = 0;
}
extern "C" void mnuDlgSetMessage(MnuDlg *self, MagMsgReq *msgReq, char *bodyText, int winX, int winY, int optX, int optY)
{
    int one = 1;
    if (self->m_open != 0 && self->m_active != one) {
        self->m_arg3 = winX;
        self->m_arg4 = winY;
        self->m_arg5 = optX;
        self->m_arg6 = optY;
        self->m_result = -1;
        self->m_active = 1;
        ((MsgWin *)self->m_msgWin)->msgExpand(msgReq);
        self->m_max[0] = 1;
        strcpy(self->m_titleLines[0], msgReq->m_buf);
        splitLines(bodyText, &self->m_max[1], self->m_bodyLines);
    }
}

extern "C" int mnuDlgGetResult(MnuDlg *self)
{
    if (self->m_open == 0) {
        return -2;
    }
    return self->m_result;
}

extern "C" void mnuDlgEnd(MnuDlg *self)
{
    if (self->m_open != 0 && self->m_active == 1) {
        self->m_subStep = 4;
    }
}

extern "C" int func_001A557C(void *, int)
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9118);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9120);

static inline unsigned int padTriggerU(const BedPad *pad) { return pad->m_trigger; }
static inline unsigned int padRepeatU(const BedPad *pad) { return pad->m_repeat; }
extern "C" int mnuDlgRunChoice(void *rawArg0, int rawArg1)
{
    MnuDlg *dlg = (MnuDlg *)rawArg0;
    const BedPad *pad = (const BedPad *)rawArg1;
    int menu = 1;
    int dirty = 0;

    switch (dlg->m_subStep) {
    case 0:
        dlg->m_subStep = 1;
        break;
    case 1:
        if (dlg->m_active == 1) {
            dlg->m_subStep = 3;
            dlg->m_winId = sceneOpenWindow(&((MagSystem *)dlg->m_sys)->m_scene, 0x100, 0x100, 0, -1);
            ((MagSystem *)dlg->m_sys)->setWindowRect(dlg->m_winId, dlg->m_arg3, dlg->m_arg4, 0x7FFF, 0x100, 0x100);
            sceneSetWindowTexRect(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId, 0, 0, 0x100, 0x100);
            sceneSetPageAlpha(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId, 1);
            sceneSetPageBgColor(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId, 0);
            sceneClearPage(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId);
            for (int i = 0; i < dlg->m_max[0]; i++) {
                msgWinShowText((MnuMsgWin *)dlg->m_msgWin, dlg->m_winId, dlg->m_titleLines[i], 0);
                msgWinStepAll((MsgWin *)dlg->m_msgWin);
            }
            dlg->m_cursor[0] = 0;
            dirty = 1;
            sceneHideWindow(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId, 0);
        }
        break;
    case 3:
        break;
    case 4:
        sceneHideWindow(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId, 1);
        sceneCloseWindow(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId);
        dlg->m_winId = -1;
        dlg->m_subStep = 1;
        dlg->m_active = 0;
        break;
    }

    if (dlg->m_active == 0) {
        return 0;
    }
    dirty |= (padRepeatU(pad) >> BEDPAD_BIT_UP) & 1;
    dirty |= (padRepeatU(pad) >> BEDPAD_BIT_DOWN) & 1;
    if ((padRepeatU(pad) >> BEDPAD_BIT_LEFT) & 1) {
        int *cur = &dlg->m_cursor[menu];
        dirty |= 1;
        if (*cur > 0) {
            (*cur)--;
        } else {
            *cur = dlg->m_max[menu] - 1;
        }
    }
    if ((padRepeatU(pad) >> BEDPAD_BIT_RIGHT) & 1) {
        int *cur = &dlg->m_cursor[menu];
        dirty |= 1;
        if (*cur < dlg->m_max[menu] - 1) {
            (*cur)++;
        } else {
            *cur = 0;
        }
    }
    if ((dlg->m_pad7EC[0] & 7) == 4) {
        dirty |= 1;
        dlg->m_pad7EC[1] = (dlg->m_pad7EC[1] == 0);
    }
    if ((padTriggerU(pad) >> BEDPAD_BIT_CROSS) & 1) {
        dlg->m_result = dlg->m_cursor[menu];
    }
    if (dirty != 0 && (dirty & 7)) {
        if (dirty & 1) {
            dlg->m_pad7EC[0] = 0;
            sceneClearPage(&((MagSystem *)dlg->m_sys)->m_scene, dlg->m_winId);
            for (int i = 0; i < dlg->m_max[0]; i++) {
                msgWinShowText((MnuMsgWin *)dlg->m_msgWin, dlg->m_winId, dlg->m_titleLines[i], 0);
                msgWinStepAll((MsgWin *)dlg->m_msgWin);
            }
            int drawX = 0;
            for (int i = 0; i < dlg->m_max[menu]; i++) {
                int nextX = drawX + strlen(dlg->m_bodyLines[i]);
                if (i == dlg->m_cursor[menu]) {
                    if (dlg->m_pad7EC[1] != 0) {
                        ((MagSystem *)dlg->m_sys)->drawWindowText(dlg->m_winId, dlg->m_arg5 + drawX * 8, dlg->m_arg6, (int)dlg->m_bodyLines[i], 0xF);
                    }
                } else {
                    ((MagSystem *)dlg->m_sys)->drawWindowText(dlg->m_winId, dlg->m_arg5 + drawX * 8, dlg->m_arg6, (int)dlg->m_bodyLines[i], 0xF);
                }
                drawX = nextX + 1;
                if (i != dlg->m_max[menu] - 1) {
                    ((MagSystem *)dlg->m_sys)->drawWindowText(dlg->m_winId, dlg->m_arg5 + drawX * 8, dlg->m_arg6, (int)" / ", 0xF);
                    drawX += 4;
                }
            }
        }
    }
    dlg->m_pad7EC[0]++;
    return 0;
}

MnuSvld::MnuSvld()
{
    m_open = 0;
    m_isLoad = 1;
    mnuSvldResetCursors(this);
    m_active = 0;
    m_saveBuf = 0;
}

MnuSvld::~MnuSvld()
{
    if (m_active == 1) {
        mnuSvldTerm(this);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9130);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9140);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9150);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9160);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9170);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9180);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9190);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91D0);

extern "C" void mnuSvldInit(MnuSvld *self, int texInfo)
{
    MnuRpk *rpk = &self->m_rpk;
    mnuRpkInit(rpk, 0x49);
    rpk->setUnk8E8(1);
    self->m_rpk.m_loader.m_texInfo = (DogTexInfo *)texInfo;
    mnuSvldOpen(self);
    mnuSvldLoadPack(self);
    rpk->setUnk8E8(1);
    mnuRpkOpenFont(rpk, "fnt16US.bin", 0);
    mnuRpkOpenFont(rpk, "fnt16US.bin", 1);
    self->m_active = 1;
    self->m_result = 0;
    if (self->m_saveBuf == 0) {
        self->m_saveBuf = g_bedMemory.alloc(0x3000, D_002F91E8, 0x86, 0, 2);
        if (self->m_saveBuf == 0) {
            assertFailed(D_002F91E8, 0x87, D_002F91F8);
        }
        memset(self->m_saveBuf, 0, 0x3000);
    }
}

extern "C" void mnuSvldTerm(MnuSvld *self)
{
    if (self->m_active != 0) {
        mnuRpkTerm(&self->m_rpk);
        register MagSystem *sys PS2_REG("$16") = &g_magSystem;
        mnuSvldClose(self);
        MagScene *scene = sys->getScene();
        sceneClearPage(scene, self->m_winId);
        sceneCloseWindow(scene, self->m_winId);
        msgWinCloseAll(self->m_msgWin);
        heapFree(self->m_saveBuf);
        self->m_saveBuf = 0;
        self->m_active = 0;
    }
}

extern "C" int mnuSvldIsActive(MnuSvld *self)
{
    return self->m_active;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91E8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91F8);

extern "C" void mnuSvldLoadPack(MnuSvld *self)
{
    sprTexStartLoad(&self->m_rpk.m_loader, (MnuRpkEntry *)&s_svldRpkEntries, "data/mnurpk/mnusvld.rpk");
    do {
    } while (sprTexStep(&self->m_rpk.m_loader) == 0);
}

extern "C" int mnuSvldStep(MnuSvld *self, const BedPad *pad)
{
    return mnuSvldRun(self, pad);
}

extern "C" void mnuSvldDraw(MnuSvld *self, int renderStage)
{
    MnuRpk *rpk = &self->m_rpk;
    self->m_renderCtx = renderStage;
    if (renderStage != 0) {
        rpk->setRenderCtx((I3dRenderStage *)renderStage);
        mnuRpkDraw(rpk);
    }
}

extern "C" int mnuSvldOpen(MnuSvld *self)
{
  if (self->m_open == 1)
  {
    return -1;
  }
  self->m_open = 1;
  self->m_mode = 1;
  self->m_step = 0;
  self->m_subStep = 0;
  self->m_confirmState = 0;
  self->m_cardState = 0;
  self->m_unk24FC = 0;
  self->m_unk2500 = 0;
  self->m_unk2504 = 0;
  self->m_cursor[1] = 0;
  self->m_cursor[2] = 0;
  self->m_unk1470 = 6;
  self->m_unk24E4 = 3;
  msgWinOpenAll(self->m_msgWin);
  return 0;
}

extern "C" int mnuSvldClose(MnuSvld *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    self->m_open = 0;
    return 0;
}

extern "C" int func_001A5D90()
{
    return 0;
}

extern "C" int func_001A5D98()
{
    return 0;
}

extern "C" void mnuSvldShowHelp(MnuSvld *self, int show)
{
    if (show != 0) {
        if (self->m_winShown == 0) {
            register MagSystem *sys PS2_REG("$16") = &g_magSystem;
            MagScene *scene = sys->getScene();
            sceneHideWindow(scene, self->m_winId, 0);
            gamShowIcon(&g_gamMan, 5, 1, 0);
            gamShowIcon(&g_gamMan, 4, 1, 0);
            sceneFadeInWindow(scene, self->m_winId, 0xF, 0, 0x80);
            gamFadeInIcon(&g_gamMan, 5, 0xF);
            gamFadeInIcon(&g_gamMan, 4, 0xF);
            self->m_winShown = 1;
        }
    } else {
        if (self->m_winShown != 0) {
            register MagSystem *sys PS2_REG("$4") = &g_magSystem;
            MagScene *scene = sys->getScene();
            sceneFadeOutWindow(scene, self->m_winId, 0xF, 0, 0x80);
            gamFadeOutIcon(&g_gamMan, 5, 0xF);
            gamFadeOutIcon(&g_gamMan, 4, 0xF);
            self->m_winShown = 0;
        }
    }
}

extern "C" int sceneOpenWindow(MagScene *, int, int, int, int);
extern "C" int s2dMesClearFlag2(S2dMes *, int);
extern "C" int s2dMesSaveIcon(S2dMes *, int);
extern "C" int s2dMesRestoreIcon(S2dMes *, int);
extern "C" void mnuSaveNoise(MnuRpk *);
extern "C" void mnuKeepNoiseState(MnuRpk *);
extern "C" void mnuPutNoiseStateBack(MnuRpk *);
extern "C" void mnuMcdInit(MnuMcd *, int);
extern "C" void mnuMcdTerm(MnuMcd *);
extern "C" void mnuMcdSetTextKind(MnuMcd *, int);
extern "C" void mnuSvldInitSprites(MnuSvld *);
extern "C" int mnuSvldStepSprites(MnuSvld *, const BedPad *);
extern "C" int mnuSvldRunList(MnuSvld *, const BedPad *);
extern "C" int mnuSvldRunCheck(MnuSvld *, const BedPad *);
extern "C" int mnuSvldRunSave(MnuSvld *, const BedPad *);
extern "C" int mnuSvldRunLoad(MnuSvld *, const BedPad *);
extern "C" int mnuSvldRun(MnuSvld *self, const BedPad *pad)
{
    int done = 0;

    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_step) {
    case 0: {
        MagSystem *sys = &g_magSystem;
        self->m_winShown = 0;
        self->m_doneFlag = 0;
        MagScene *scene = sys->getScene();
        self->m_winId = sceneOpenWindow(scene, 0x200, 0xE0, 0, -1);
        S2dMes *mes = scene->getS2dMes();
        sceneClearPage(scene, self->m_winId);
        sys->setWindowRect(self->m_winId, 0x88, 0x1A0, 0x8001, 0x200, 0xE0);
        sceneHideWindow(scene, self->m_winId, 1);
        msgWinShowText(self->m_msgWin, self->m_winId, msgGetText(0x19), 0);
        mnuSvldClearSlots(self);
        s2dMesSaveIcon(mes, 0);
        s2dMesSaveIcon(mes, 2);
        s2dMesSaveIcon(mes, 1);
        s2dMesSaveIcon(mes, 3);
        s2dMesSaveIcon(mes, 5);
        s2dMesSaveIcon(mes, 4);
        s2dMesSaveIcon(mes, 6);
        s2dMesSaveIcon(mes, 7);
        s2dMesSaveIcon(mes, 8);
        s2dMesSaveIcon(mes, 9);
        s2dMesSaveIcon(mes, 10);
        s2dMesSaveIcon(mes, 11);
        s2dMesSaveIcon(mes, 12);
        s2dMesSaveIcon(mes, 13);
        s2dMesClearFlag2(mes, 0);
        s2dMesClearFlag2(mes, 2);
        s2dMesClearFlag2(mes, 1);
        s2dMesClearFlag2(mes, 3);
        s2dMesClearFlag2(mes, 5);
        s2dMesClearFlag2(mes, 4);
        s2dMesClearFlag2(mes, 6);
        s2dMesClearFlag2(mes, 7);
        s2dMesClearFlag2(mes, 8);
        s2dMesClearFlag2(mes, 9);
        s2dMesClearFlag2(mes, 10);
        s2dMesClearFlag2(mes, 11);
        s2dMesClearFlag2(mes, 12);
        s2dMesClearFlag2(mes, 13);
        self->m_step = 1;
        mnuSvldShowRows(self);
        /* fallthrough */
    }
    case 1:
        self->m_step = 2;
        mnuMcdInit(&self->m_mcd, 0);
        switch (self->m_isLoad) {
        case 1:
            mnuMcdSetTextKind(&self->m_mcd, 1);
            break;
        case 0:
            mnuMcdSetTextKind(&self->m_mcd, 2);
            break;
        }
        /* fallthrough */
    case 2:
        self->m_step = 3;
        mnuSvldInitSprites(self);
        gamShowIcon(&g_gamMan, 5, 0, 0);
        gamShowIcon(&g_gamMan, 4, 0, 0);
        gamSetIconPos(&g_gamMan, 5, 0x11C, 0x19A);
        gamSetIconPos(&g_gamMan, 4, 0x194, 0x19A);
        /* fallthrough */
    case 3: {
        mnuSvldShowRows(self);
        self->m_step = 4;
        self->m_cardState = 1;
        self->m_sys = (int)MagSystem::m_current_system;
        requestFadeIn(((MagSystem *)self->m_sys)->getScene(), 0xF, 7, 0);
        MnuRpk *rpk = &self->m_rpk;
        mnuKeepNoiseState(rpk);
        mnuSaveNoise(rpk);
        sndPlaySe(&g_sndMan, 5);
        break;
    }
    case 4:
        switch (self->m_mode) {
        case 0: {
            int stepResult = mnuSvldRunList(self, pad);
            switch (stepResult) {
            case 0:
                break;
            case 1:
                self->m_mode = 1;
                break;
            case 2:
                self->m_mode = 2;
                break;
            case 3:
                self->m_mode = 3;
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        case 1: {
            int stepResult = mnuSvldRunCheck(self, pad);
            switch (stepResult) {
            case 0:
            case 1:
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        case 2: {
            int stepResult = mnuSvldRunSave(self, pad);
            switch (stepResult) {
            case 0:
                break;
            case 1:
                self->m_mode = 1;
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        case 3: {
            int stepResult = mnuSvldRunLoad(self, pad);
            switch (stepResult) {
            case 0:
                break;
            case 1:
                self->m_mode = stepResult;
                break;
            case 0x3E7:
                self->m_step = 6;
                break;
            }
            break;
        }
        default:
            self->m_step = 6;
            break;
        }
        mnuMcdStep(&self->m_mcd, pad);
        mnuSvldStepSprites(self, pad);
        break;
    case 6:
        requestFadeOut(((MagSystem *)self->m_sys)->getScene(), 0xF, 7, 0);
        if (self->m_winShown != 0) {
            sceneFadeOutWindow(g_magSystem.getScene(), self->m_winId, 0xF, 0, 0x80);
            gamFadeOutIcon(&g_gamMan, 5, 0xF);
            gamFadeOutIcon(&g_gamMan, 4, 0xF);
        }
        self->m_step = 7;
        break;
    case 7: {
        bool fadeDone = getFadeState(((MagSystem *)self->m_sys)->getScene()) >= 5;
        if (fadeDone == 1) {
            self->m_rpk.setUnk04(0);
            mnuMcdTerm(&self->m_mcd);
            self->m_step = 8;
        }
        break;
    }
    case 5:
    case 8:
    default: {
        MnuRpk *rpk = &self->m_rpk;
        if (self->m_isLoad == 1) {
            reinterpret_cast<GamSysWork *>(g_scrMan.m_varBufA)->m_menuEvt = 7;
        } else {
            reinterpret_cast<GamSysWork *>(g_scrMan.m_varBufA)->m_menuEvt = 8;
        }
        register int *flagsPtr PS2_REG("$3") = &g_magGameBits->m_flags;
        *flagsPtr &= ~0x40000000;
        MagSystem *sys = &g_magSystem;
        MagScene *scene = sys->getScene();
        done = 1;
        mnuPutNoiseStateBack(rpk);
        self->m_step = 0;
        self->m_subStep = 0;
        sceneClearPage(scene, self->m_winId);
        sceneCloseWindow(scene, self->m_winId);
        gamShowIcon(&g_gamMan, 5, 0, 0);
        gamShowIcon(&g_gamMan, 4, 0, 0);
        S2dMes *mes = scene->getS2dMes();
        s2dMesRestoreIcon(mes, 0);
        s2dMesRestoreIcon(mes, 2);
        s2dMesRestoreIcon(mes, 1);
        s2dMesRestoreIcon(mes, 3);
        s2dMesRestoreIcon(mes, 5);
        s2dMesRestoreIcon(mes, 4);
        s2dMesRestoreIcon(mes, 6);
        s2dMesRestoreIcon(mes, 7);
        s2dMesRestoreIcon(mes, 8);
        s2dMesRestoreIcon(mes, 9);
        s2dMesRestoreIcon(mes, 10);
        s2dMesRestoreIcon(mes, 11);
        s2dMesRestoreIcon(mes, 12);
        s2dMesRestoreIcon(mes, 13);
        break;
    }
    }
    return done;
}

extern "C" int mnuSvldResetCursors(MnuSvld *self)
{
    int i;

    for (i = 0; i < 9; i++) {
        self->m_cursor[i] = 0;
    }
    mnuSvldClearSlots(self);
    self->m_max[1] = 0xC;
    self->m_max[2] = 5;
    self->m_max[8] = 0x24;
    self->m_unk24F0 = 0;
    return 0;
}

extern "C" void mnuSvldInitSprites(MnuSvld *self)
{
    MnuRpk *rpk = &self->m_rpk;
    self->m_sys = _9MagSystem$m_current_system;
    rpk->setTbl(&s_svldCells);
    mnuRpkInitSprites(rpk, s_svldInitEnts);
    int isLoad = self->m_isLoad;
    if (isLoad != 0) {
        if (isLoad == 1) {
            sprSetTrackNo(rpk, 0x3E, 1);
        }
    } else {
        sprSetTrackNo(rpk, 0x3E, 3);
    }
    rpk->setUnk04(1);
}

extern "C" int mnuSvldStepSprites(MnuSvld *self, const BedPad *)
{
    msgWinStepAll(self->m_msgWin);
    mnuRpkStep(&self->m_rpk);
    bool fadeDone = getFadeState(((MagSystem *)self->m_sys)->getScene()) >= 5;
    if (fadeDone == 1) {
        int *flagsPtr = &g_magGameBits->m_flags;
        *flagsPtr |= 0x40000000;
    }
    return 0;
}

extern "C" void *mnuSvldMakeData(MnuSvld *self)
{
    if (self->m_saveBuf == 0) {
        assertFailed(D_002F91E8, 0x2C4, D_002F91F8);
    }
    memset(self->m_saveBuf, 0, 0x3000);
    gamMakeSave(&g_gamMan, self->m_saveBuf);
    mnuMcdMakeSums(&self->m_mcd, (unsigned char *)self->m_saveBuf);
    return self->m_saveBuf;
}

extern "C" int mnuSvldReadData(MnuSvld *self)
{
    if (self->m_saveBuf == 0) {
        assertFailed(D_002F91E8, 0x2D7, D_002F91F8);
    }
    gamReadSave(&g_gamMan, self->m_saveBuf);
    return 1;
}

extern "C" int mnuSvldHasData(MnuSvld *self, int slotIdx)
{
    return (unsigned int)(~self->m_slots[slotIdx].m_status) >> 31;
}

extern "C" void mnuSvldGetSlotPath(MnuSvld *self, int slotIdx, char *outPath)
{
    sprintf(
        outPath, D_002F9248, D_002F9268, D_002F9278,
        slotIdx,
        self->m_slots[slotIdx].m_status,
        self->m_slots[slotIdx].m_clearFlg,
        self->m_slots[slotIdx].m_chapter,
        self->m_slots[slotIdx].m_hours,
        self->m_slots[slotIdx].m_minutes
    );
}

extern "C" void mnuSvldGetSlotPath2(MnuSvld *self, int slotIdx, char *outPath)
{
    sprintf(
        outPath, D_002F9248, D_002F9268, D_002F9278,
        slotIdx,
        self->m_slots[slotIdx].m_status,
        self->m_slots[slotIdx].m_clearFlg,
        self->m_slots[slotIdx].m_chapter,
        self->m_slots[slotIdx].m_hours,
        self->m_slots[slotIdx].m_minutes
    );
}

extern "C" void mnuSvldMakeFileName(MnuSvld *self, int slotIdx, char *outName)
{
    int secs = 0;
    int chapter = 0;
    gamQuery(&g_gamMan, 4, &chapter);
    int clearFlg = 1;
    gamQuery(&g_gamMan, 3, &secs);
    int hrs = secs / 60;
    int mins = secs % 60;
    int inRange = (secs < 5999);
    chapter = (chapter - 1 < 0) ? 0 : chapter - 1;
    mins = (mins < 0) ? 0 : mins;
    hrs = (hrs >= 100) ? 99 : hrs;
    register int small PS2_REG("$12") = chapter < 13;
    if (!small) {
        chapter = 12;
    }
    if (!inRange) {
        hrs = 99;
        mins = 59;
    } else {
        hrs = (hrs < 0) ? 0 : hrs;
        mins = (mins >= 60) ? 59 : mins;
    }
    if (g_magGameBits->m_words[8] & 0x1000) {
        chapter = 0;
        hrs = 0;
        mins = 0;
    } else {
        if (g_magGameBits->m_sysBits < 0) {
            clearFlg = 1;
        } else {
            clearFlg = 0;
        }
    }
    sprintf(outName, D_002F9248, D_002F9268, D_002F9278, slotIdx, 0, clearFlg, chapter, hrs, mins);
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9248);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9268);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9278);

extern "C" void mnuSvldFindSlotFile(MnuSvld *self, int slotIdx, char *outPath)
{
    int tensDigit = slotIdx / 10;
    int onesDigit = slotIdx % 10;
    char tensChar = '0';
    char onesChar = '0';
    tensChar += tensDigit;
    onesChar += onesDigit;
    *outPath = 0;
    sprintf(outPath, "%s/%s%d%d________", D_002F9268, D_002F9278, tensDigit, onesDigit);
    if (mnuMcdGetFileNum(&self->m_mcd) > 0) {
        for (int i = 0; i < mnuMcdGetFileNum(&self->m_mcd); i++) {
            char *name = self->m_mcd.m_card.getName(i);
            if (name[0] == 'd' && name[1] == 't' && name[2] == tensChar && name[3] == onesChar) {
                *outPath = 0;
                sprintf(outPath, "%s/%s", D_002F9268, name);
                return;
            }
        }
    }
}

extern "C" void mnuSvldClearSlots(MnuSvld *self)
{
    for (int i = 0; i < 12; i++) {
        self->m_slots[i].m_status = -1;
        self->m_slots[i].m_clearFlg = -1;
        self->m_slots[i].m_chapter = -1;
        self->m_slots[i].m_hours = -1;
        self->m_slots[i].m_minutes = -1;
        self->m_slots[i].m_year = -1;
        self->m_slots[i].m_month = -1;
        self->m_slots[i].m_day = -1;
        self->m_slots[i].m_hour = -1;
        self->m_slots[i].m_min = -1;
        self->m_slots[i].m_sec = -1;
    }
}


INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92A8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92B8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92C8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92D0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92D8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92E0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92E8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92F0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F92F8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9300);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9318);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9330);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9340);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9350);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9360);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9370);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9380);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9390);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93A0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93B0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93C0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93D0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93E0);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F93F0);

extern int s_svldSlotPalRect;
struct SvldTimeText {
    char m_text[6];
};
extern SvldTimeText g_svldSlotTimeText[];
static inline void svldSprPalette(MnuRpk *rpk, int sprIdx, unsigned int *colors) { rpk->m_sprTbl[sprIdx].m_color = colors; }
static inline void svldSprIcon(MnuRpk *rpk, int sprIdx, int icon) { rpk->m_sprTbl[sprIdx].m_iconId = icon; }
static inline void svldSprText(MnuRpk *rpk, int sprIdx, char *text)
{
    rpk->m_sprTbl[sprIdx].m_textX = 0;
    rpk->m_sprTbl[sprIdx].m_textY = 0;
    rpk->m_sprTbl[sprIdx].m_text = text;
}

extern "C" void mnuSvldShowRow(MnuSvld *self, int row, int slot)
{
    MnuRpk *rpk = &self->m_rpk;
    svldSprPalette(rpk, row + 0x29, (unsigned int *)&s_svldSlotPalRect);
    if (slot < 0xC) {
        unsigned int chapter = self->m_slots[slot].m_chapter;
        if (chapter >= 0xD) {
            svldSprIcon(rpk, row + 0x1D, 0xA);
            sprSetTrackNo(rpk, row + 0x1D, 0);
            rpk->setSprVis0C(row + 0x1D, 0);
            rpk->setSprVis10(row + 0x1D, 0);
            rpk->setSprVis10(0x42, 0);
            rpk->setSprVis10(0x40, 0);
            rpk->setSprVis10(0x41, 0);
            rpk->setSprVis10(0x43, 0);
        } else {
            svldSprIcon(rpk, row + 0x1D, chapter + 0xA);
            rpk->setSprVis10(row + 0x1D, 1);
            sprSetTrackNo(rpk, row + 0x1D, 0);
            rpk->setSprVis0C(row + 0x1D, 1);
        }
        if (self->m_slots[slot].m_hours < 0) {
            strcpy(g_svldSlotTimeText[row].m_text, "--:--");
            svldSprText(rpk, row + 0x29, g_svldSlotTimeText[row].m_text);
        } else {
            if (self->m_slots[slot].m_hours >= 100) {
                g_svldSlotTimeText[row].m_text[0] = '9';
                g_svldSlotTimeText[row].m_text[1] = '9';
            } else {
                g_svldSlotTimeText[row].m_text[0] = self->m_slots[slot].m_hours / 10 + '0';
                g_svldSlotTimeText[row].m_text[1] = self->m_slots[slot].m_hours % 10 + '0';
            }
            g_svldSlotTimeText[row].m_text[2] = ':';
            if (self->m_slots[slot].m_minutes >= 60) {
                g_svldSlotTimeText[row].m_text[3] = '5';
                g_svldSlotTimeText[row].m_text[4] = '9';
            } else {
                g_svldSlotTimeText[row].m_text[3] = self->m_slots[slot].m_minutes / 10 + '0';
                g_svldSlotTimeText[row].m_text[4] = self->m_slots[slot].m_minutes % 10 + '0';
            }
            g_svldSlotTimeText[row].m_text[5] = 0;
            svldSprText(rpk, row + 0x29, g_svldSlotTimeText[row].m_text);
        }
    }
}

extern "C" void mnuSvldShowRows(MnuSvld *self)
{
    int i;

    for (i = 0; i < self->m_max[1]; i++) {
        mnuSvldShowRow(self, i, i);
    }
}

extern "C" int mnuSvldFromBcd(unsigned char bcdVal)
{
    unsigned int rawByte;

    rawByte = bcdVal & 0xFF;
    return ((rawByte >> 4) * 0xA) + (rawByte & 0xF);
}

extern "C" int mnuSvldToBcd(int decVal)
{
    return ((decVal / 10) * 0x10) + (decVal % 10);
}


static inline int svldYear(const McdMan *card, int idx) { unsigned short year = 0; if (idx < card->m_dirCount) { year = card->m_dir[idx]._Modify.Year; } return year; }
static inline unsigned char svldMonth(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Month; }
static inline unsigned char svldDay(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Day; }
static inline unsigned char svldHour(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Hour; }
static inline unsigned char svldMin(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Min; }
static inline unsigned char svldSec(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Sec; }
struct SvldClock { unsigned char stat, second, minute, hour, pad, day, month, year; };
extern "C" int atoi(const char *);
extern "C" void sceScfGetLocalTimefromRTC(SvldClock *);
extern "C" void mnuSvldReadSlots(MnuSvld *self)
{
    int menu = 1;
    int fields[5];
    char digits[3];
    SvldClock rtc;
    mnuSvldClearSlots(self);
    if (mnuMcdGetFileNum(&self->m_mcd) > 0) {
        for (int i = 0; i < mnuMcdGetFileNum(&self->m_mcd); i++) {
            const char *name = ((const MnuMcd &)self->m_mcd).m_card.getName(i);
            if (name[0] == 'd' && name[1] == 't') {
                int error = 0;
                int fieldIdx = 0;
                for (; fieldIdx < 5; fieldIdx++) {
                    digits[0] = name[fieldIdx * 2 + 2];
                    digits[1] = name[fieldIdx * 2 + 3];
                    digits[2] = 0;
                    if (digits[0] == '_' || digits[1] == '_') {
                        error = 1;
                    } else {
                        int parsedVal = atoi(digits);
                        if (parsedVal < 0) {
                            error = 1;
                            break;
                        }
                        fields[fieldIdx] = parsedVal;
                    }
                }
                if (error != 1 && fields[0] >= 0) {
                    if (fields[0] < self->m_max[menu]) {
                        self->m_slots[fields[0]].m_status = fields[1] / 10;
                        self->m_slots[fields[0]].m_clearFlg = fields[1] % 10;
                        self->m_slots[fields[0]].m_chapter = fields[2];
                        self->m_slots[fields[0]].m_hours = fields[3];
                        self->m_slots[fields[0]].m_minutes = fields[4];
                        int rawYear = svldYear(&self->m_mcd.m_card, i);
                        rtc.year = mnuSvldToBcd(rawYear < 2000 ? rawYear : rawYear - 2000);
                        rtc.month = mnuSvldToBcd(svldMonth(&self->m_mcd.m_card, i));
                        rtc.day = mnuSvldToBcd(svldDay(&self->m_mcd.m_card, i));
                        rtc.hour = mnuSvldToBcd(svldHour(&self->m_mcd.m_card, i));
                        rtc.minute = mnuSvldToBcd(svldMin(&self->m_mcd.m_card, i));
                        rtc.second = mnuSvldToBcd(svldSec(&self->m_mcd.m_card, i));
                        sceScfGetLocalTimefromRTC(&rtc);
                        int year = mnuSvldFromBcd(rtc.year);
                        int month = mnuSvldFromBcd(rtc.month);
                        int day = mnuSvldFromBcd(rtc.day);
                        int hour = mnuSvldFromBcd(rtc.hour);
                        int min = mnuSvldFromBcd(rtc.minute);
                        int sec = mnuSvldFromBcd(rtc.second);
                        self->m_slots[fields[0]].m_year = year;
                        self->m_slots[fields[0]].m_month = month;
                        self->m_slots[fields[0]].m_day = day;
                        self->m_slots[fields[0]].m_hour = hour;
                        self->m_slots[fields[0]].m_min = min;
                        self->m_slots[fields[0]].m_sec = sec;
                    }
                }
            }
        }
    }
}

extern "C" void mnuSvldScroll(MnuSvld *self, int type)
{
  MnuRpk *rpk0;
  int one;
  int row = self->m_cursor[1] - self->m_cursor[2];
  one = 1;
  switch (type)
  {
    case 0:
    {
      MnuRpk *rpk = &self->m_rpk;
      sprSetMotionNo(rpk, one, row);
      rpk0 = rpk;
      rpk0->setSpr08(1, 5);
      break;
    }

    case 1:
    {
      MnuRpk *rpk = &self->m_rpk;
      sprSetMotionNo(rpk, type, row);
      rpk->setSpr08(one, 5);
      break;
    }

  }

}

extern "C" void sprSetColorFade(MnuRpk *, int, int, int, int *, int *);
extern int s_svldRowBrightWhiteRgba[];
extern int s_svldRowDimWhiteRgba[];
// Colours of one sprite.
static inline void svldSprColor(MnuRpk *rpk, int sprIdx, int red, int green, int blue, int alpha)
{
    rpk->m_sprTbl[sprIdx].m_rgba[0] = red;
    rpk->m_sprTbl[sprIdx].m_rgba[1] = green;
    rpk->m_sprTbl[sprIdx].m_rgba[2] = blue;
    rpk->m_sprTbl[sprIdx].m_rgba[3] = alpha;
}

// Colour fade of one sprite; 0 stops it.
static inline void svldSprType(MnuRpk *rpk, int sprIdx, int type)
{
    rpk->m_sprTbl[sprIdx].m_type = type;
}

extern "C" void mnuSvldSetRowLook(MnuSvld *self, int slot, unsigned int mode)
{
    int i = 0;
    int end;
    if (slot == 0xC) {
        end = 0xC;
    } else {
        i = slot;
        end = i + 1;
    }
    switch (mode) {
    case 0:
        for (; i < end; i++) {
            MnuRpk *rpk = &self->m_rpk;
            svldSprColor(rpk, i + 0x11, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 0x11, 0);
            svldSprColor(rpk, i + 0x1D, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 0x1D, 0);
            svldSprColor(rpk, i + 0x29, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 0x29, 0);
            svldSprColor(rpk, i + 5, 0x80, 0x80, 0x80, 0x28);
            svldSprType(rpk, i + 5, 0);
            sprSetTrackNo(rpk, i + 0x11, 0);
            rpk->setSprVis0C(i + 0x11, 1);
        }
        break;
    case 1:
        for (; i < end; i++) {
            MnuRpk *rpk = &self->m_rpk;
            sprSetColorFade(rpk, i + 0x11, 0x100, 0x1E, s_svldRowBrightWhiteRgba, s_svldRowDimWhiteRgba);
            sprSetColorFade(rpk, i + 0x1D, 0x100, 0x1E, s_svldRowBrightWhiteRgba, s_svldRowDimWhiteRgba);
            sprSetColorFade(rpk, i + 0x29, 0x100, 0x1E, s_svldRowBrightWhiteRgba, s_svldRowDimWhiteRgba);
            sprSetColorFade(rpk, i + 5, 0x100, 0x1E, s_svldRowBrightWhiteRgba, s_svldRowDimWhiteRgba);
            sprSetTrackNo(rpk, i + 0x11, 1);
            rpk->setSprVis0C(i + 0x11, 1);
        }
        break;
    case 2:
        for (; i < end; i++) {
            MnuRpk *rpk = &self->m_rpk;
            svldSprColor(rpk, i + 0x11, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 0x11, 0);
            svldSprColor(rpk, i + 0x1D, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 0x1D, 0);
            svldSprColor(rpk, i + 0x29, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 0x29, 0);
            svldSprColor(rpk, i + 5, 0x80, 0x80, 0x80, 0);
            svldSprType(rpk, i + 5, 0);
            sprSetTrackNo(rpk, i + 0x11, 0);
            rpk->setSprVis0C(i + 0x11, 1);
        }
        break;
    case 3: {
        mnuSvldSetRowLook(self, 0xC, 0U);
        MnuRpk *rpk = &self->m_rpk;
        svldSprColor(rpk, 0x3A, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x3B, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x35, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x46, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x47, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x48, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x40, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x41, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x42, 0x10, 0x10, 0x10, 0x80);
        svldSprColor(rpk, 0x43, 0x10, 0x10, 0x10, 0x80);
        break;
    }
    case 4: {
        MnuRpk *rpk = &self->m_rpk;
        svldSprColor(rpk, 0x3A, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x3B, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x35, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x46, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x47, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x48, 0x80, 0x80, 0x80, 0x80);
        svldSprColor(rpk, 0x40, 0x60, 0x60, 0x60, 0x60);
        svldSprColor(rpk, 0x41, 0x60, 0x60, 0x60, 0x60);
        svldSprColor(rpk, 0x42, 0x60, 0x60, 0x60, 0x60);
        svldSprColor(rpk, 0x43, 0x60, 0x60, 0x60, 0x60);
        break;
    }
    }
}

extern "C" void *mnuSvldPadClearTitle(void *dst, const unsigned char *src)
{
    char buf[64];
    int count = 0;

    while (src[0] == 0x81 && src[1] == 0x40) {
        src += 2;
        count++;
    }
    buf[0] = '\0';
    for (int i = 0; i < count; i++) {
        const char *padStr = (const char *)&D_002F9428;
        strcpy(buf + strlen(buf), padStr);
    }
    snprintf((char *)dst, 0x40, (const char *)&D_002F9430, buf, src, 0);
    return dst;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9428);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9430);

extern "C" void mnuSvldShowSlot(MnuSvld *self, int index)
{
    MnuRpk *rpk = &self->m_rpk;

    rpk->setSprVis10(0x42, 1);
    rpk->setSprVis10(0x40, 1);
    rpk->setSprVis10(0x41, 1);
    rpk->setSprVis10(0x43, 1);
    strcpy(g_svldSlotDateText, " ");
    strcpy(g_svldSlotChapterText, " ");
    strcpy(g_svldCorruptMsgBuf, " ");

    if (self->m_slots[index].m_year > 0) {
        int shortYear;
        g_svldSlotDateText[0] = (self->m_slots[index].m_month / 10) + '0';
        g_svldSlotDateText[1] = (self->m_slots[index].m_month % 10) + '0';
        g_svldSlotDateText[2] = '/';
        g_svldSlotDateText[3] = (self->m_slots[index].m_day / 10) + '0';
        g_svldSlotDateText[4] = (self->m_slots[index].m_day % 10) + '0';
        g_svldSlotDateText[5] = '/';
        shortYear = self->m_slots[index].m_year % 1000;
        g_svldSlotDateText[6] = (shortYear / 10) + '0';
        g_svldSlotDateText[7] = ((shortYear % 10) % 10) + '0';
        g_svldSlotDateText[8] = '\0';
    }

    if (self->m_slots[index].m_chapter >= 0) {
        const char *str = 0;
        if ((unsigned int)self->m_slots[index].m_chapter < 0xD) {
            str = msgGetText(self->m_slots[index].m_chapter + 0x1C6);
        }
        if (self->m_slots[index].m_clearFlg != 0) {
            mnuSvldPadClearTitle(g_svldSlotChapterText, (const unsigned char *)str);
        } else if (str != 0) {
            strcpy(g_svldSlotChapterText, str);
        } else {
            strcpy(g_svldSlotChapterText, " ");
        }
    }

    if (self->m_slots[index].m_status == 1) {
        strcpy(g_svldCorruptMsgBuf, "Save data is corrupted.    ");
    }

    rpk->m_sprTbl[0x40].m_color = s_svldSlotTextColor;
    rpk->m_sprTbl[0x41].m_color = s_svldSlotTextColor;
    rpk->m_sprTbl[0x42].m_color = s_svldSlotTextColor;
    rpk->m_sprTbl[0x43].m_color = s_svldSlotTextColor;

    if (self->m_slots[index].m_status == 1) {
        rpk->m_sprTbl[0x42].m_textX = 0;
        rpk->m_sprTbl[0x42].m_textY = 0;
        rpk->m_sprTbl[0x42].m_text = g_svldCorruptMsgBuf;
    } else {
        rpk->m_sprTbl[0x40].m_textX = 0;
        rpk->m_sprTbl[0x40].m_textY = 0;
        rpk->m_sprTbl[0x40].m_text = g_svldSlotDateText;
        rpk->m_sprTbl[0x41].m_textX = 0;
        rpk->m_sprTbl[0x41].m_textY = 0;
        rpk->m_sprTbl[0x41].m_text = g_svldSlotChapterText;
    }
}

extern "C" int func_001A7F40(MnuSvld *self, int pad)
{
    int nextMode = 0;

    switch (self->m_subStep) {
    case 13:
        break;
    case 0:
        self->m_cursor[0] = 0;
        self->m_subStep = 0xD;
        mnuSvldClearSlots(self);
        mnuSvldShowRows(self);
        break;
    case 17:
        self->m_subStep = 0;
        break;
    case 1:
        self->m_subStep = 0xD;
        break;
    }
    if ((padTrigU_F40(pad) >> 0xD) & 1) {
        nextMode = 2;
        sndPlaySe(&g_sndMan, 2);
    }
    return nextMode;
}

extern "C" int mnuMcdGetPortState(MnuMcd *, int);
extern "C" int sprSetMotionTracks(MnuRpk *, int, MnuMotionTrack *);
extern "C" void mnuSvldShowSlot(MnuSvld *, int);
extern MnuMotionTrack s_svldRowMotionTracks[];
extern "C" int mnuSvldRunList(MnuSvld *self, const BedPad *pad)
{
    int menu = 1;                       // the slot list's cursor; menu + 1 is its row on screen
    unsigned int dirty = 0;
    int nextMode = 0;

    switch (self->m_subStep) {
    case 0: {
        self->m_unk2738 = 0;
        self->m_slotChoice = 0;
        MnuRpk *rpk = &self->m_rpk;
        sprSetMotionTracks(rpk, 1, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 2, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 3, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 4, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 5, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 6, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 7, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 8, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 9, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 10, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 11, s_svldRowMotionTracks);
        sprSetMotionTracks(rpk, 12, s_svldRowMotionTracks);
        mnuSvldSetRowLook(self, 0xC, 0U);
        dirty = 1;
        mnuSvldSetRowLook(self, self->m_cursor[menu], 1U);
        self->m_subStep = 0xD;
        break;
    }
    case 12:
        self->m_slotChoice = 0;
        self->m_subStep = 0xD;
        mnuSvldShowRows(self);
        mnuSvldSetRowLook(self, 0xC, 3U);
        mnuSvldSetRowLook(self, self->m_cursor[menu], 0U);
        /* fallthrough */
    case 13:
        switch (self->m_slotChoice) {
        case 0:
            if (mnuMcdRequestCommand(&self->m_mcd, 4) == 1) {
                mnuSvldSetRowLook(self, 0xC, 4U);
                self->m_unk2738 = 0;
                self->m_subStep = 0xE;
            }
            break;
        case 1:
        case 2:
            self->m_subStep = 0x11;
            break;
        }
        break;
    case 14: {
        int mcdResult = 0;
        if (self->m_mcd.m_step == 4) {
            mcdResult = self->m_mcd.m_result;
        }
        self->m_mcdRes = mcdResult;
        switch (mcdResult) {
        case 0:
            break;
        case 1:
            switch (self->m_isLoad) {
            case 1:
                switch (mnuMcdGetPortState(&self->m_mcd, 0)) {
                case 5:
                case 6:
                case 7:
                    nextMode = 1;
                    self->m_subStep = 0;
                    self->m_unk2738 = 1;
                    self->m_rpk.setSprVis10(0x3C, 0);
                    self->m_rpk.setSprVis10(0x3D, 0);
                    break;
                case 0:
                    self->m_unk2738 = 0;
                    break;
                case 1:
                case 3:
                case 4:
                    self->m_unk2738 = 1;
                    self->m_subStep = 0xD;
                    break;
                case 2:
                case 8:
                default:
                    self->m_unk2738 = 0;
                    self->m_subStep = 0;
                    nextMode = 1;
                    self->m_rpk.setSprVis10(0x3C, 0);
                    self->m_rpk.setSprVis10(0x3D, 0);
                    break;
                }
                break;
            case 0:
                switch (mnuMcdGetPortState(&self->m_mcd, 0)) {
                case 0:
                    self->m_unk2738 = 0;
                    break;
                case 1:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    self->m_unk2738 = 1;
                    self->m_subStep = 0xD;
                    break;
                case 2:
                case 8:
                default:
                    self->m_unk2738 = 0;
                    self->m_subStep = 0;
                    nextMode = 1;
                    self->m_rpk.setSprVis10(0x3C, 0);
                    self->m_rpk.setSprVis10(0x3D, 0);
                    break;
                }
                break;
            }
            break;
        case 2:
            self->m_subStep = 0x11;
            break;
        }
        break;
    }
    case 17:
        switch (self->m_slotChoice) {
        case 0:
            break;
        case 1:
            switch (self->m_isLoad) {
            case 0:
                nextMode = 3;
                break;
            case 1:
                nextMode = 2;
                break;
            }
            break;
        case 2:
            nextMode = 0x3E7;
            break;
        }
        self->m_rpk.setSprVis10(0x3C, 0);
        self->m_rpk.setSprVis10(0x3D, 0);
        self->m_subStep = 0;
        break;
    }

    int cursor = self->m_cursor[menu];
    int *row = &self->m_cursor[menu + 1];
    switch (self->m_subStep) {
    case 13:
    case 14:
    case 15:
    case 16: {
        MnuRpk *rpk = &self->m_rpk;
        if ((padTrigU_F40((int)pad) >> 14) & 1) {
            if (self->m_slotChoice == 0) {
                switch (self->m_isLoad) {
                case 0:
                    if (mnuSvldHasData(self, cursor) == 1) {
                        self->m_slotChoice = 1;
                        sndPlaySe(&g_sndMan, 4);
                    } else {
                        sndPlaySe(&g_sndMan, 3);
                    }
                    break;
                case 1:
                    self->m_slotChoice = 1;
                    sndPlaySe(&g_sndMan, 4);
                    break;
                }
            }
        } else {
            int one = 1;
            if (rpk->m_sprTbl[1].m_mode == 0 && self->m_slotChoice == 0) {
                if ((pad->m_dpadRepeat & 0x10) && cursor > 0) {
                    dirty |= 1;
                    sndPlaySe(&g_sndMan, 1);
                    self->m_cursor[menu]--;
                    sprSetTrackNo(rpk, 0x3C, 1);
                    rpk->setSprVis0C(0x3C, one);
                    if (*row > 0) {
                        mnuSvldSetRowLook(self, cursor, 0U);
                        (*row)--;
                        mnuSvldSetRowLook(self, self->m_cursor[menu], 1U);
                        sprSetTrackNo(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, one);
                        MnuSprElem *arrowSpr = &rpk->m_sprTbl[0x35];
                        arrowSpr->m_basePos[1] -= 0x180;
                    } else {
                        mnuSvldSetRowLook(self, cursor, 0U);
                        mnuSvldScroll(self, 1);
                        mnuSvldSetRowLook(self, self->m_cursor[menu], 1U);
                        sprSetTrackNo(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, one);
                    }
                }
                if ((pad->m_dpadRepeat & 0x40) && self->m_max[1] - 1 > self->m_cursor[menu]) {
                    sndPlaySe(&g_sndMan, 1);
                    self->m_cursor[menu]++;
                    int row2 = menu + 1;
                    dirty |= 1;
                    sprSetTrackNo(rpk, 0x3D, 1);
                    rpk->setSprVis0C(0x3D, 1);
                    if (self->m_cursor[row2] < self->m_max[2] - 1) {
                        mnuSvldSetRowLook(self, cursor, 0U);
                        self->m_cursor[row2]++;
                        mnuSvldSetRowLook(self, self->m_cursor[menu], 1U);
                        sprSetTrackNo(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, 1);
                        MnuSprElem *arrowSpr = &rpk->m_sprTbl[0x35];
                        arrowSpr->m_basePos[1] += 0x180;
                    } else {
                        mnuSvldSetRowLook(self, cursor, 0U);
                        mnuSvldScroll(self, 0);
                        mnuSvldSetRowLook(self, self->m_cursor[menu], 1U);
                        sprSetTrackNo(rpk, 0x35, 1);
                        rpk->setSprVis0C(0x35, 1);
                    }
                }
            }
        }
        if (((padTrigU_F40((int)pad) >> 13) & 1) && self->m_slotChoice == 0) {
            self->m_slotChoice = 2;
            sndPlaySe(&g_sndMan, 2);
        }
        break;
    }
    }
    if (dirty != 0 && (dirty & 7) && (dirty & 1)) {
        if (self->m_cursor[menu] == 0) {
            self->m_rpk.setSprVis10(0x3C, 0);
        } else {
            self->m_rpk.setSprVis10(0x3C, 1);
        }
        if (self->m_max[menu] - 1 == self->m_cursor[menu]) {
            self->m_rpk.setSprVis10(0x3D, 0);
        } else {
            self->m_rpk.setSprVis10(0x3D, 1);
        }
        mnuSvldShowSlot(self, self->m_cursor[menu]);
    }
    return nextMode;
}

extern "C" int mnuSvldRunCheck(MnuSvld *self, const BedPad *)
{
    int nextMode = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 1;
        self->m_rpk.setSprVis10(0x3C, 0);
        self->m_rpk.setSprVis10(0x3D, 0);
        mnuSvldSetRowLook(self, 0xC, 3U);
        mnuSvldShowHelp(self, 0);
        /* fallthrough */
    case 1:
        switch (self->m_isLoad) {
        case 1:
            if (mnuMcdRequestCommand(&self->m_mcd, 2) == 1) {
                self->m_subStep = 2;
            }
            break;
        case 0:
            if (mnuMcdRequestCommand(&self->m_mcd, 3) == 1) {
                self->m_subStep = 2;
            }
            break;
        }
        break;
    case 2: {
        int mcdResult = 0;
        if (self->m_mcd.m_step == 4) {
            mcdResult = self->m_mcd.m_result;
        }
        self->m_mcdRes = mcdResult;
        switch (mcdResult) {
        case 0:
            mnuSvldClearSlots(self);
            mnuSvldShowRows(self);
            break;
        case 1:
            if (self->m_result != 1) {
                mnuSvldShowHelp(self, 1);
            }
            self->m_doneFlag = 1;
            mnuSvldReadSlots(self);
            mnuSvldShowRows(self);
            self->m_mode = 0;
            self->m_subStep = 0;
            break;
        case 2:
            self->m_subStep = 0;
            self->m_step = 6;
            break;
        }
        break;
    }
    case 13:
        break;
    case 17:
        nextMode = 1;
        mnuSvldSetRowLook(self, 0xC, 4U);
        self->m_mode = 0;
        self->m_subStep = 0xD;
        break;
    }
    if (self->m_mcd.m_busy == 1) {
        sprSetTrackNo(&self->m_rpk, 0x45, 0);
        self->m_rpk.setSprVis0C(0x45, 1);
        self->m_rpk.setSprVis10(0x45, 1);
    } else {
        self->m_rpk.setSprVis0C(0x45, 0);
        self->m_rpk.setSprVis10(0x45, 0);
    }
    return nextMode;
}

extern "C" int mnuSvldRunSave(MnuSvld *self, const BedPad *)
{
    char buf1[64];
    char buf2[64];
    int mcdResult;
    int nextMode = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_subStep = 1;
        {
            unsigned int *flagsPtr = &g_magGameBits->m_words[2];
            *flagsPtr &= 0xFFFEFFFF;
        }
        mnuSvldShowHelp(self, 0);
        break;
    case 1:
        {
            MnuRpk *rpk = &self->m_rpk;
            sprSetTrackNo(rpk, 0x45, 0);
            rpk->setSprVis0C(0x45, 1);
            rpk->setSprVis10(0x45, 1);
            int *index = &self->m_cursor[1];
            mnuSvldFindSlotFile(self, *index, buf1);
            mnuSvldMakeFileName(self, *index, buf2);
            mnuSvldMakeData(self);
            mnuMcdSetSaveArgs(&self->m_mcd, buf2, buf1, 0x3000, self->m_saveBuf, 0x3000, self->m_saveBuf);
            mnuSvldSetRowLook(self, 0xC, 3U);
            self->m_subStep = 0xD;
        }
        break;
    case 2:
        if (mnuMcdRequestCommand(&self->m_mcd, 4) == 1) {
            mnuSvldSetRowLook(self, 0xC, 4U);
            self->m_subStep = 3;
        }
        break;
    case 3:
        mcdResult = 0;
        if (self->m_mcd.m_step == 4) {
            mcdResult = self->m_mcd.m_result;
        }
        self->m_mcdRes = mcdResult;
        switch (mcdResult) {
        case 0:
            break;
        case 1:
            self->m_doneFlag = 1;
            self->m_subStep = 2;
            break;
        case 2:
            self->m_subStep = 0x11;
            break;
        case 3:
            break;
        }
        break;
    case 13:
        if (mnuMcdRequestCommand(&self->m_mcd, 5) == 1) {
            self->m_subStep = 0xE;
        }
        break;
    case 14:
        mcdResult = 0;
        if (self->m_mcd.m_step == 4) {
            mcdResult = self->m_mcd.m_result;
        }
        self->m_mcdRes = mcdResult;
        switch (mcdResult) {
        case 0:
            break;
        case 1:
            {
                unsigned int *flagsPtr = &g_magGameBits->m_words[2];
                *flagsPtr |= 0x10000;
            }
            self->m_subStep = 0x11;
            break;
        case 2:
            self->m_subStep = 0x11;
            break;
        case 3:
            break;
        }
        break;
    case 17:
        {
            MnuRpk *rpk = &self->m_rpk;
            sprSetTrackNo(rpk, 0x45, 0);
            nextMode = 1;
            rpk->setSprVis0C(0x45, 0);
            rpk->setSprVis10(0x45, 0);
            self->m_mode = 0;
            self->m_subStep = 0;
        }
        break;
    }
    return nextMode;
}

extern "C" int mnuSvldRunLoad(MnuSvld *self, const BedPad *)
{
    int nextMode = 0;
    switch (self->m_subStep) {
    case 0: {
        char buf[64];
        sprSetTrackNo(&self->m_rpk, 0x45, 0);
        self->m_rpk.setSprVis0C(0x45, 1);
        self->m_rpk.setSprVis10(0x45, 1);
        self->m_subStep = 1;
        mnuSvldGetSlotPath2(self, self->m_cursor[1], buf);
        memset(self->m_saveBuf, 0, 0x3000);
        mnuMcdSetLoadArgs(&self->m_mcd, buf, 0x3000, self->m_saveBuf, 0x3000, self->m_saveBuf);
        mnuSvldSetRowLook(self, 0xC, 3U);
        mnuSvldShowHelp(self, 0);
        /* fallthrough */
    }
    case 1:
        if (mnuMcdRequestCommand(&self->m_mcd, 6) == 1) {
            self->m_subStep = 2;
        }
        break;
    case 2: {
        unsigned int mcdResult = 0;
        if (self->m_mcd.m_step == 4) {
            mcdResult = self->m_mcd.m_result;
        }
        self->m_mcdRes = mcdResult;
        switch (mcdResult) {
        case 0:
            break;
        case 1:
            self->m_doneFlag = 1;
            mnuSvldReadData(self);
            self->m_result = 1;
            /* fallthrough */
        case 2:
            self->m_subStep = 0x11;
            break;
        case 3:
        case 4:
            self->m_subStep = 0;
            nextMode = 1;
            break;
        }
        break;
    }
    case 0x11:
        if (self->m_result != 1) {
            mnuSvldShowHelp(self, 1);
        }
        sprSetTrackNo(&self->m_rpk, 0x45, 0);
        nextMode = 0x3E7;
        self->m_rpk.setSprVis0C(0x45, 0);
        self->m_rpk.setSprVis10(0x45, 0);
        self->m_subStep = 0;
        break;
    default:
        break;
    }
    return nextMode;
}

extern "C" int func_001A8D44(MnuSvld *self, BedPad *pad)
{
    int done = 0;
    int dirty = 0;

    switch (self->m_subStep) {
    case 0: {
        self->m_cursor[5] = 0;
        self->m_subStep = 0xD;
        dirty = 1;
        MnuRpk *rpk = &self->m_rpk;
        sprSetTrackNo(rpk, 0x45, 0);
        rpk->setSprVis0C(0x45, 1);
        rpk->setSprVis10(0x45, 1);
        break;
    }
    case 1:
        break;
    case 13:
        break;
    case 17:
        done = 1;
        self->m_rpk.setSprVis10(0x45, 0);
        self->m_mode = 0;
        self->m_subStep = 0;
        self->m_unk24FC = 0;
        break;
    }
    if (done == 0 && self->m_confirmState == 0) {
        if ((padTrigU_F40((int)pad) >> 14) & 1) {
        } else if (pad->m_dpadRepeat & 0x10) {
            dirty |= 1;
        } else if (pad->m_dpadRepeat & 0x40) {
            dirty |= 1;
        } else if (pad->m_dpadRepeat & 0x80) {
            dirty |= 1;
        } else if (pad->m_dpadRepeat & 0x20) {
            dirty |= 1;
        } else if ((padTrigU_F40((int)pad) >> 13) & 1) {
            self->m_subStep = 0x11;
        }
    }
    return done;
}

extern "C" int func_001A90DC(MnuSvld *, int);
extern "C" int func_001A90E4(MnuSvld *, int);
extern "C" int func_001A8E84(MnuSvld *self, const BedPad *pad)
{
    int menu = 8;                       // the 9 x 4 grid's cursor
    int dirty = 0;
    int done = 0;

    switch (self->m_subStep) {
    case 0:
        self->m_cursor[menu] = 0;
        self->m_subStep = 0xD;
        dirty = 1;
        break;
    case 1:
    case 13:
        break;
    }

    int cursor = self->m_cursor[menu];
    if (self->m_confirmState == 0) {
        unsigned int trig = pad->m_trigger;
        if ((trig >> 14) & 1) {
            dirty |= 2;
            self->m_confirmState = 1;
        } else if (pad->m_dpadRepeat & 0x10) {
            dirty |= 1;
            if (cursor > 0) {
                self->m_cursor[menu] = cursor - 1;
            } else {
                self->m_cursor[menu] = self->m_max[menu] - 1;
            }
        } else if (pad->m_dpadRepeat & 0x40) {
            dirty |= 1;
            if (cursor < self->m_max[menu] - 1) {
                self->m_cursor[menu] = cursor + 1;
            } else {
                self->m_cursor[menu] = 0;
            }
        } else if (pad->m_dpadRepeat & 0x80) {
            dirty |= 1;
            if (cursor < 9) {
                self->m_cursor[menu] = self->m_max[menu] + cursor - 9;
            } else {
                self->m_cursor[menu] = cursor - 9;
            }
        } else if (pad->m_dpadRepeat & 0x20) {
            dirty |= 1;
            if (cursor < self->m_max[menu] - 9) {
                self->m_cursor[menu] = cursor + 9;
            } else {
                self->m_cursor[menu] = 9 - (self->m_max[menu] - cursor);
            }
        } else if ((trig >> 13) & 1) {
            done = 1;
        }
    }

    switch (self->m_confirmState) {
    case 0:
        break;
    case 1:
        if (self->m_cardState == 2) {
            if (func_001A90DC(self, self->m_cursor[menu]) == 0) {
                self->m_confirmState = 2;
                self->m_cardState = 0;
            } else {
                self->m_cardState = 1;
                self->m_confirmState = 0;
            }
        }
        break;
    case 2:
        if (func_001A90E4(self, self->m_cursor[menu]) == 1) {
            self->m_cardState = 1;
            self->m_confirmState = 0;
        }
        break;
    }
    if (dirty != 0 && (dirty & 7) && (dirty & 1)) {
        // What the two loops did was compiled out; only the counting is left.
        int posAcc = 0;
        for (int i = 0; i < 2; i++) {
            if (self->m_isLoad == 1) {
                posAcc += 4;
            }
        }
        for (int j = 0; j < 2; j++) {
            if (self->m_isLoad == 1) {
                posAcc += 4;
            }
        }
    }
    return done;
}

extern "C" int func_001A90DC(MnuSvld *, int)
{
    return 0;
}


extern "C" int func_001A90E4(MnuSvld *, int)
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F95D8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F95E8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F95F8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9608);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9618);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9628);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9638);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9648);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9658);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9668);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9678);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9688);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9698);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96A8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96B8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96C8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96D8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96E8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F96F8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9708);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9718);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9728);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9738);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9748);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9758);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9768);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9778);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9788);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9798);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97A8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97B8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97C8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97D8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97E8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F97F8);
INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9808);
