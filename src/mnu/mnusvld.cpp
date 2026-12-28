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
extern int D_002A4530;
extern int D_002A45C0;
extern MnuRpkInitEnt D_002A64E0[];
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

static inline unsigned int padTrigU_F40(int p) { return ((const BedPad *)p)->m_trigger; }

// mnuDlgRun .. mnuDlgAllocText were game/mnudlg's: config/splits_manual.tsv
extern "C" int mnuDlgRun(MnuDlg *arg0, int arg1)
{
    int ret = 0;

    if (arg0->m_open == 0) {
        return -1;
    }
    switch (arg0->m_step) {
    case 0:
        arg0->m_step = 1;
        break;
    case 1:
        arg0->m_step = 2;
        break;
    case 2:
        if (arg0->m_mode == 0) {
            int r = mnuDlgRunChoice(arg0, arg1);
            if (r == 0) {
            } else if (r == 1) {
                arg0->m_step = 4;
            }
        }
        func_001A557C(arg0, arg1);
        break;
    case 4:
        arg0->m_step = 5;
    case 3:
    case 5:
    default:
        ret = 1;
        break;
    }
    return ret;
}

extern "C" int mnuDlgClear(MnuDlg *arg0)
{
    int i;

    arg0->m_winId = -1;
    for (i = 0; i < 7; i++) {
        arg0->m_cursor[i] = 0;
    }
    arg0->m_active = 0;
    arg0->m_max[1] = 2;
    arg0->m_max[2] = 2;
    arg0->m_max[0] = 1;
    for (i = 0; i < 16; i++) {
        arg0->m_titleLines[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        arg0->m_bodyLines[i] = 0;
    }
    return 0;
}

extern "C" void mnuDlgAllocText(MnuDlg *arg0)
{
    mnuDlgAllocLines((MnuDlgObj *)arg0, arg0->m_titleLines, 0x10, 0x100);
    mnuDlgAllocLines((MnuDlgObj *)arg0, arg0->m_bodyLines, 0x10, 0x100);
}

extern "C" void mnuDlgFreeText(MnuDlg *arg0)
{
    mnuDlgFreeLines((MnuDlgObj *)arg0, arg0->m_titleLines, 0x10);
    mnuDlgFreeLines((MnuDlgObj *)arg0, arg0->m_bodyLines, 0x10);
}

extern "C" char *strncpy(char *, const char *, unsigned int);
// Splits a text at "#0" into slots, one string each; "##" ends it.
static inline void splitLines(char *p, int *count, char **slots)
{
    int n = 0;
    while (*p != 0) {
        char *next = strstr(p, D_002F9118);
        char *end = strstr(p, D_002F9120);
        if (next == 0) {
            if (end == 0) {
                if (strlen(p) != 0) {
                    strcpy(slots[n++], p);
                }
            } else {
                int len = end - p;
                strncpy(slots[n], p, len);
                slots[n++][len] = 0;
            }
            break;
        } else {
            int len;
            if (end == 0) {
                len = next - p;
                strncpy(slots[n], p, len);
                slots[n++][len] = 0;
                p = next + 2;
            } else if ((len = next - p) < end - p) {
                strncpy(slots[n], p, len);
                slots[n++][len] = 0;
                p = next + 2;
            } else {
                len = end - p;
                strncpy(slots[n], p, len);
                slots[n++][len] = 0;
                break;
            }
        }
    }
    *count = n;
}

extern "C" void mnuDlgSetTexts(MnuDlg *arg0, char *arg1, char *arg2, int arg3, int arg4, int arg5, int arg6)
{
    int one = 1;
    if (arg0->m_open != 0 && arg0->m_active != one) {
        arg0->m_active = 1;
        arg0->m_result = -1;
        arg0->m_arg3 = arg3;
        arg0->m_arg4 = arg4;
        arg0->m_arg5 = arg5;
        arg0->m_arg6 = arg6;
        splitLines(arg1, &arg0->m_max[0], arg0->m_titleLines);
        splitLines(arg2, &arg0->m_max[1], arg0->m_bodyLines);
    }
}

static inline void putLine(char **lines, int no, const char *str, int len)
{
    strncpy(lines[no], str, len);
    lines[no][len] = 0;
}
extern "C" void mnuDlgSetMessage(MnuDlg *arg0, MagMsgReq *arg1, char *arg2, int arg3, int arg4, int arg5, int arg6)
{
    int one = 1;
    if (arg0->m_open != 0 && arg0->m_active != one) {
        arg0->m_arg3 = arg3;
        arg0->m_arg4 = arg4;
        arg0->m_arg5 = arg5;
        arg0->m_arg6 = arg6;
        arg0->m_result = -1;
        arg0->m_active = 1;
        ((MsgWin *)arg0->m_msgWin)->msgExpand(arg1);
        arg0->m_max[0] = 1;
        strcpy(arg0->m_titleLines[0], arg1->m_buf);
        splitLines(arg2, &arg0->m_max[1], arg0->m_bodyLines);
    }
}

extern "C" int mnuDlgGetResult(MnuDlg *arg0)
{
    if (arg0->m_open == 0) {
        return -2;
    }
    return arg0->m_result;
}

extern "C" void mnuDlgEnd(MnuDlg *arg0)
{
    if (arg0->m_open != 0 && arg0->m_active == 1) {
        arg0->m_subStep = 4;
    }
}

extern "C" int func_001A557C(void *, int)
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9118);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9120);

static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline unsigned int padRepeatU(const BedPad *p) { return p->m_repeat; }
extern "C" int mnuDlgRunChoice(void *rawArg0, int rawArg1)
{
    MnuDlg *arg0 = (MnuDlg *)rawArg0;
    const BedPad *arg1 = (const BedPad *)rawArg1;
    int menu = 1;
    int dirty = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        break;
    case 1:
        if (arg0->m_active == 1) {
            arg0->m_subStep = 3;
            arg0->m_winId = sceneOpenWindow(&((MagSystem *)arg0->m_sys)->m_scene, 0x100, 0x100, 0, -1);
            ((MagSystem *)arg0->m_sys)->setWindowRect(arg0->m_winId, arg0->m_arg3, arg0->m_arg4, 0x7FFF, 0x100, 0x100);
            sceneSetWindowTexRect(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 0, 0, 0x100, 0x100);
            sceneSetPageAlpha(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 1);
            sceneSetPageBgColor(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 0);
            sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
            for (int i = 0; i < arg0->m_max[0]; i++) {
                msgWinShowText((MnuMsgWin *)arg0->m_msgWin, arg0->m_winId, arg0->m_titleLines[i], 0);
                msgWinStepAll((MsgWin *)arg0->m_msgWin);
            }
            arg0->m_cursor[0] = 0;
            dirty = 1;
            sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 0);
        }
        break;
    case 3:
        break;
    case 4:
        sceneHideWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId, 1);
        sceneCloseWindow(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
        arg0->m_winId = -1;
        arg0->m_subStep = 1;
        arg0->m_active = 0;
        break;
    }

    if (arg0->m_active == 0) {
        return 0;
    }
    dirty |= (padRepeatU(arg1) >> BEDPAD_BIT_UP) & 1;
    dirty |= (padRepeatU(arg1) >> BEDPAD_BIT_DOWN) & 1;
    if ((padRepeatU(arg1) >> BEDPAD_BIT_LEFT) & 1) {
        int *cur = &arg0->m_cursor[menu];
        dirty |= 1;
        if (*cur > 0) {
            (*cur)--;
        } else {
            *cur = arg0->m_max[menu] - 1;
        }
    }
    if ((padRepeatU(arg1) >> BEDPAD_BIT_RIGHT) & 1) {
        int *cur = &arg0->m_cursor[menu];
        dirty |= 1;
        if (*cur < arg0->m_max[menu] - 1) {
            (*cur)++;
        } else {
            *cur = 0;
        }
    }
    if ((arg0->m_pad7EC[0] & 7) == 4) {
        dirty |= 1;
        arg0->m_pad7EC[1] = (arg0->m_pad7EC[1] == 0);
    }
    if ((padTriggerU(arg1) >> BEDPAD_BIT_CROSS) & 1) {
        arg0->m_result = arg0->m_cursor[menu];
    }
    if (dirty != 0 && (dirty & 7)) {
        if (dirty & 1) {
            arg0->m_pad7EC[0] = 0;
            sceneClearPage(&((MagSystem *)arg0->m_sys)->m_scene, arg0->m_winId);
            for (int i = 0; i < arg0->m_max[0]; i++) {
                msgWinShowText((MnuMsgWin *)arg0->m_msgWin, arg0->m_winId, arg0->m_titleLines[i], 0);
                msgWinStepAll((MsgWin *)arg0->m_msgWin);
            }
            int x = 0;
            for (int i = 0; i < arg0->m_max[menu]; i++) {
                int nextX = x + strlen(arg0->m_bodyLines[i]);
                if (i == arg0->m_cursor[menu]) {
                    if (arg0->m_pad7EC[1] != 0) {
                        ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId, arg0->m_arg5 + x * 8, arg0->m_arg6, (int)arg0->m_bodyLines[i], 0xF);
                    }
                } else {
                    ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId, arg0->m_arg5 + x * 8, arg0->m_arg6, (int)arg0->m_bodyLines[i], 0xF);
                }
                x = nextX + 1;
                if (i != arg0->m_max[menu] - 1) {
                    ((MagSystem *)arg0->m_sys)->drawWindowText(arg0->m_winId, arg0->m_arg5 + x * 8, arg0->m_arg6, (int)" / ", 0xF);
                    x += 4;
                }
            }
        }
    }
    arg0->m_pad7EC[0]++;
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

extern "C" void mnuSvldInit(MnuSvld *arg0, int arg1)
{
    MnuRpk *rpk = &arg0->m_rpk;
    mnuRpkInit(rpk, 0x49);
    rpk->setUnk8E8(1);
    arg0->m_rpk.m_loader.m_texInfo = (DogTexInfo *)arg1;
    mnuSvldOpen(arg0);
    mnuSvldLoadPack(arg0);
    rpk->setUnk8E8(1);
    mnuRpkOpenFont(rpk, "fnt16US.bin", 0);
    mnuRpkOpenFont(rpk, "fnt16US.bin", 1);
    arg0->m_active = 1;
    arg0->m_result = 0;
    if (arg0->m_saveBuf == 0) {
        arg0->m_saveBuf = g_bedMemory.alloc(0x3000, D_002F91E8, 0x86, 0, 2);
        if (arg0->m_saveBuf == 0) {
            assertFailed(D_002F91E8, 0x87, D_002F91F8);
        }
        memset(arg0->m_saveBuf, 0, 0x3000);
    }
}

extern "C" void mnuSvldTerm(MnuSvld *arg0)
{
    if (arg0->m_active != 0) {
        mnuRpkTerm(&arg0->m_rpk);
        register MagSystem *sys PS2_REG("$16") = &g_magSystem;
        mnuSvldClose(arg0);
        MagScene *sc = sys->getScene();
        sceneClearPage(sc, arg0->m_winId);
        sceneCloseWindow(sc, arg0->m_winId);
        msgWinCloseAll(arg0->m_msgWin);
        heapFree(arg0->m_saveBuf);
        arg0->m_saveBuf = 0;
        arg0->m_active = 0;
    }
}

extern "C" int mnuSvldIsActive(MnuSvld *arg0)
{
    return arg0->m_active;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91E8);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F91F8);

extern "C" void mnuSvldLoadPack(MnuSvld *arg0)
{
    sprTexStartLoad(&arg0->m_rpk.m_loader, (MnuRpkEntry *)&D_002A4530, "data/mnurpk/mnusvld.rpk");
    do {
    } while (sprTexStep(&arg0->m_rpk.m_loader) == 0);
}

extern "C" int mnuSvldStep(MnuSvld *self, const BedPad *pad)
{
    return mnuSvldRun(self, pad);
}

extern "C" void mnuSvldDraw(MnuSvld *arg0, int arg1)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_renderCtx = arg1;
    if (arg1 != 0) {
        rpk->setRenderCtx((I3dRenderStage *)arg1);
        mnuRpkDraw(rpk);
    }
}

extern "C" int mnuSvldOpen(MnuSvld *arg0)
{
  if (arg0->m_open == 1)
  {
    return -1;
  }
  arg0->m_open = 1;
  arg0->m_mode = 1;
  arg0->m_step = 0;
  arg0->m_subStep = 0;
  arg0->m_confirmState = 0;
  arg0->m_cardState = 0;
  arg0->m_unk24FC = 0;
  arg0->m_unk2500 = 0;
  arg0->m_unk2504 = 0;
  arg0->m_cursor[1] = 0;
  arg0->m_cursor[2] = 0;
  arg0->m_unk1470 = 6;
  arg0->m_unk24E4 = 3;
  msgWinOpenAll(arg0->m_msgWin);
  return 0;
}

extern "C" int mnuSvldClose(MnuSvld *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    arg0->m_open = 0;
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

extern "C" void mnuSvldShowHelp(MnuSvld *arg0, int show)
{
    if (show != 0) {
        if (arg0->m_winShown == 0) {
            register MagSystem *sys PS2_REG("$16") = &g_magSystem;
            MagScene *sc = sys->getScene();
            sceneHideWindow(sc, arg0->m_winId, 0);
            gamShowIcon(&g_gamMan, 5, 1, 0);
            gamShowIcon(&g_gamMan, 4, 1, 0);
            sceneFadeInWindow(sc, arg0->m_winId, 0xF, 0, 0x80);
            gamFadeInIcon(&g_gamMan, 5, 0xF);
            gamFadeInIcon(&g_gamMan, 4, 0xF);
            arg0->m_winShown = 1;
        }
    } else {
        if (arg0->m_winShown != 0) {
            register MagSystem *sys PS2_REG("$4") = &g_magSystem;
            MagScene *sc = sys->getScene();
            sceneFadeOutWindow(sc, arg0->m_winId, 0xF, 0, 0x80);
            gamFadeOutIcon(&g_gamMan, 5, 0xF);
            gamFadeOutIcon(&g_gamMan, 4, 0xF);
            arg0->m_winShown = 0;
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
    int ret = 0;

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
            int res = mnuSvldRunList(self, pad);
            switch (res) {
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
            int res = mnuSvldRunCheck(self, pad);
            switch (res) {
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
            int res = mnuSvldRunSave(self, pad);
            switch (res) {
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
            int res = mnuSvldRunLoad(self, pad);
            switch (res) {
            case 0:
                break;
            case 1:
                self->m_mode = res;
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
        bool ok = getFadeState(((MagSystem *)self->m_sys)->getScene()) >= 5;
        if (ok == 1) {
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
        register int *p PS2_REG("$3") = &g_magGameBits->m_flags;
        *p &= ~0x40000000;
        MagSystem *sys = &g_magSystem;
        MagScene *scene = sys->getScene();
        ret = 1;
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
    return ret;
}

extern "C" int mnuSvldResetCursors(MnuSvld *arg0)
{
    int i;

    for (i = 0; i < 9; i++) {
        arg0->m_cursor[i] = 0;
    }
    mnuSvldClearSlots(arg0);
    arg0->m_max[1] = 0xC;
    arg0->m_max[2] = 5;
    arg0->m_max[8] = 0x24;
    arg0->m_unk24F0 = 0;
    return 0;
}

extern "C" void mnuSvldInitSprites(MnuSvld *arg0)
{
    MnuRpk *rpk = &arg0->m_rpk;
    arg0->m_sys = _9MagSystem$m_current_system;
    rpk->setTbl(&D_002A45C0);
    mnuRpkInitSprites(rpk, D_002A64E0);
    int v = arg0->m_isLoad;
    if (v != 0) {
        if (v == 1) {
            sprSetTrackNo(rpk, 0x3E, 1);
        }
    } else {
        sprSetTrackNo(rpk, 0x3E, 3);
    }
    rpk->setUnk04(1);
}

extern "C" int mnuSvldStepSprites(MnuSvld *arg0, const BedPad *)
{
    msgWinStepAll(arg0->m_msgWin);
    mnuRpkStep(&arg0->m_rpk);
    bool ok = getFadeState(((MagSystem *)arg0->m_sys)->getScene()) >= 5;
    if (ok == 1) {
        int *p = &g_magGameBits->m_flags;
        *p |= 0x40000000;
    }
    return 0;
}

extern "C" void *mnuSvldMakeData(MnuSvld *arg0)
{
    if (arg0->m_saveBuf == 0) {
        assertFailed(D_002F91E8, 0x2C4, D_002F91F8);
    }
    memset(arg0->m_saveBuf, 0, 0x3000);
    gamMakeSave(&g_gamMan, arg0->m_saveBuf);
    mnuMcdMakeSums(&arg0->m_mcd, (unsigned char *)arg0->m_saveBuf);
    return arg0->m_saveBuf;
}

extern "C" int mnuSvldReadData(MnuSvld *arg0)
{
    if (arg0->m_saveBuf == 0) {
        assertFailed(D_002F91E8, 0x2D7, D_002F91F8);
    }
    gamReadSave(&g_gamMan, arg0->m_saveBuf);
    return 1;
}

extern "C" int mnuSvldHasData(MnuSvld *arg0, int arg1)
{
    return (unsigned int)(~arg0->m_slots[arg1].m_status) >> 31;
}

extern "C" void mnuSvldGetSlotPath(MnuSvld *arg0, int arg1, char *arg2)
{
    sprintf(
        arg2, D_002F9248, D_002F9268, D_002F9278,
        arg1,
        arg0->m_slots[arg1].m_status,
        arg0->m_slots[arg1].m_clearFlg,
        arg0->m_slots[arg1].m_chapter,
        arg0->m_slots[arg1].m_hours,
        arg0->m_slots[arg1].m_minutes
    );
}

extern "C" void mnuSvldGetSlotPath2(MnuSvld *arg0, int arg1, char *arg2)
{
    sprintf(
        arg2, D_002F9248, D_002F9268, D_002F9278,
        arg1,
        arg0->m_slots[arg1].m_status,
        arg0->m_slots[arg1].m_clearFlg,
        arg0->m_slots[arg1].m_chapter,
        arg0->m_slots[arg1].m_hours,
        arg0->m_slots[arg1].m_minutes
    );
}

extern "C" void mnuSvldMakeFileName(MnuSvld *arg0, int arg1, char *arg2)
{
    int secs = 0;
    int chapter = 0;
    gamQuery(&g_gamMan, 4, &chapter);
    int clearFlg = 1;
    gamQuery(&g_gamMan, 3, &secs);
    int hrs = secs / 60;
    int mins = secs % 60;
    int ok = (secs < 5999);
    chapter = (chapter - 1 < 0) ? 0 : chapter - 1;
    mins = (mins < 0) ? 0 : mins;
    hrs = (hrs >= 100) ? 99 : hrs;
    register int small PS2_REG("$12") = chapter < 13;
    if (!small) {
        chapter = 12;
    }
    if (!ok) {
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
    sprintf(arg2, D_002F9248, D_002F9268, D_002F9278, arg1, 0, clearFlg, chapter, hrs, mins);
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9248);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9268);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9278);

extern "C" void mnuSvldFindSlotFile(MnuSvld *arg0, int arg1, char *arg2)
{
    int d1 = arg1 / 10;
    int d0 = arg1 % 10;
    char c1 = '0';
    char c0 = '0';
    c1 += d1;
    c0 += d0;
    *arg2 = 0;
    sprintf(arg2, "%s/%s%d%d________", D_002F9268, D_002F9278, d1, d0);
    if (mnuMcdGetFileNum(&arg0->m_mcd) > 0) {
        for (int i = 0; i < mnuMcdGetFileNum(&arg0->m_mcd); i++) {
            char *name = arg0->m_mcd.m_card.getName(i);
            if (name[0] == 'd' && name[1] == 't' && name[2] == c1 && name[3] == c0) {
                *arg2 = 0;
                sprintf(arg2, "%s/%s", D_002F9268, name);
                return;
            }
        }
    }
}

extern "C" void mnuSvldClearSlots(MnuSvld *arg0)
{
    for (int i = 0; i < 12; i++) {
        arg0->m_slots[i].m_status = -1;
        arg0->m_slots[i].m_clearFlg = -1;
        arg0->m_slots[i].m_chapter = -1;
        arg0->m_slots[i].m_hours = -1;
        arg0->m_slots[i].m_minutes = -1;
        arg0->m_slots[i].m_year = -1;
        arg0->m_slots[i].m_month = -1;
        arg0->m_slots[i].m_day = -1;
        arg0->m_slots[i].m_hour = -1;
        arg0->m_slots[i].m_min = -1;
        arg0->m_slots[i].m_sec = -1;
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

extern int D_002A7460;
struct SvldTimeText {
    char m_text[6];
};
extern SvldTimeText g_svldSlotTimeText[];
static inline void svldSprPalette(MnuRpk *rpk, int no, unsigned int *colors) { rpk->m_sprTbl[no].m_color = colors; }
static inline void svldSprIcon(MnuRpk *rpk, int no, int icon) { rpk->m_sprTbl[no].m_iconId = icon; }
static inline void svldSprText(MnuRpk *rpk, int no, char *text)
{
    rpk->m_sprTbl[no].m_textX = 0;
    rpk->m_sprTbl[no].m_textY = 0;
    rpk->m_sprTbl[no].m_text = text;
}

extern "C" void mnuSvldShowRow(MnuSvld *self, int row, int slot)
{
    MnuRpk *rpk = &self->m_rpk;
    svldSprPalette(rpk, row + 0x29, (unsigned int *)&D_002A7460);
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

extern "C" void mnuSvldShowRows(MnuSvld *arg0)
{
    int i;

    for (i = 0; i < arg0->m_max[1]; i++) {
        mnuSvldShowRow(arg0, i, i);
    }
}

extern "C" int mnuSvldFromBcd(unsigned char arg0)
{
    unsigned int temp_v0;

    temp_v0 = arg0 & 0xFF;
    return ((temp_v0 >> 4) * 0xA) + (temp_v0 & 0xF);
}

extern "C" int mnuSvldToBcd(int arg0)
{
    return ((arg0 / 10) * 0x10) + (arg0 % 10);
}


static inline int svldYear(const McdMan *card, int idx) { unsigned short ret = 0; if (idx < card->m_dirCount) { ret = card->m_dir[idx]._Modify.Year; } return ret; }
static inline unsigned char svldMonth(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Month; }
static inline unsigned char svldDay(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Day; }
static inline unsigned char svldHour(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Hour; }
static inline unsigned char svldMin(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Min; }
static inline unsigned char svldSec(const McdMan *card, int idx) { if (idx >= card->m_dirCount) { return 0; } return card->m_dir[idx]._Modify.Sec; }
struct SvldClock { unsigned char stat, second, minute, hour, pad, day, month, year; };
extern "C" int atoi(const char *);
extern "C" void sceScfGetLocalTimefromRTC(SvldClock *);
extern "C" void mnuSvldReadSlots(MnuSvld *arg0)
{
    int menu = 1;
    int values[5];
    char digits[3];
    SvldClock rtc;
    mnuSvldClearSlots(arg0);
    if (mnuMcdGetFileNum(&arg0->m_mcd) > 0) {
        for (int i = 0; i < mnuMcdGetFileNum(&arg0->m_mcd); i++) {
            const char *name = ((const MnuMcd &)arg0->m_mcd).m_card.getName(i);
            if (name[0] == 'd' && name[1] == 't') {
                int error = 0;
                int n = 0;
                for (; n < 5; n++) {
                    digits[0] = name[n * 2 + 2];
                    digits[1] = name[n * 2 + 3];
                    digits[2] = 0;
                    if (digits[0] == '_' || digits[1] == '_') {
                        error = 1;
                    } else {
                        int value = atoi(digits);
                        if (value < 0) {
                            error = 1;
                            break;
                        }
                        values[n] = value;
                    }
                }
                if (error != 1 && values[0] >= 0) {
                    if (values[0] < arg0->m_max[menu]) {
                        arg0->m_slots[values[0]].m_status = values[1] / 10;
                        arg0->m_slots[values[0]].m_clearFlg = values[1] % 10;
                        arg0->m_slots[values[0]].m_chapter = values[2];
                        arg0->m_slots[values[0]].m_hours = values[3];
                        arg0->m_slots[values[0]].m_minutes = values[4];
                        int y = svldYear(&arg0->m_mcd.m_card, i);
                        rtc.year = mnuSvldToBcd(y < 2000 ? y : y - 2000);
                        rtc.month = mnuSvldToBcd(svldMonth(&arg0->m_mcd.m_card, i));
                        rtc.day = mnuSvldToBcd(svldDay(&arg0->m_mcd.m_card, i));
                        rtc.hour = mnuSvldToBcd(svldHour(&arg0->m_mcd.m_card, i));
                        rtc.minute = mnuSvldToBcd(svldMin(&arg0->m_mcd.m_card, i));
                        rtc.second = mnuSvldToBcd(svldSec(&arg0->m_mcd.m_card, i));
                        sceScfGetLocalTimefromRTC(&rtc);
                        int year = mnuSvldFromBcd(rtc.year);
                        int month = mnuSvldFromBcd(rtc.month);
                        int day = mnuSvldFromBcd(rtc.day);
                        int hour = mnuSvldFromBcd(rtc.hour);
                        int min = mnuSvldFromBcd(rtc.minute);
                        int sec = mnuSvldFromBcd(rtc.second);
                        arg0->m_slots[values[0]].m_year = year;
                        arg0->m_slots[values[0]].m_month = month;
                        arg0->m_slots[values[0]].m_day = day;
                        arg0->m_slots[values[0]].m_hour = hour;
                        arg0->m_slots[values[0]].m_min = min;
                        arg0->m_slots[values[0]].m_sec = sec;
                    }
                }
            }
        }
    }
}

extern "C" void mnuSvldScroll(MnuSvld *arg0, int type)
{
  MnuRpk *rpk0;
  int one;
  int row = arg0->m_cursor[1] - arg0->m_cursor[2];
  one = 1;
  switch (type)
  {
    case 0:
    {
      MnuRpk *rpk = &arg0->m_rpk;
      sprSetMotionNo(rpk, one, row);
      rpk0 = rpk;
      rpk0->setSpr08(1, 5);
      break;
    }

    case 1:
    {
      MnuRpk *rpk = &arg0->m_rpk;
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
static inline void svldSprColor(MnuRpk *rpk, int no, int r, int g, int b, int a)
{
    rpk->m_sprTbl[no].m_rgba[0] = r;
    rpk->m_sprTbl[no].m_rgba[1] = g;
    rpk->m_sprTbl[no].m_rgba[2] = b;
    rpk->m_sprTbl[no].m_rgba[3] = a;
}

// Colour fade of one sprite; 0 stops it.
static inline void svldSprType(MnuRpk *rpk, int no, int type)
{
    rpk->m_sprTbl[no].m_type = type;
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

extern "C" void *mnuSvldPadClearTitle(void *arg0, const unsigned char *arg1)
{
    char buf[64];
    int count = 0;

    while (arg1[0] == 0x81 && arg1[1] == 0x40) {
        arg1 += 2;
        count++;
    }
    buf[0] = '\0';
    for (int i = 0; i < count; i++) {
        const char *s = (const char *)&D_002F9428;
        strcpy(buf + strlen(buf), s);
    }
    snprintf((char *)arg0, 0x40, (const char *)&D_002F9430, buf, arg1, 0);
    return arg0;
}

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9428);

INCLUDE_RODATA("asm/nonmatchings/mnu/mnusvld", D_002F9430);

extern "C" void mnuSvldShowSlot(MnuSvld *arg0, int index)
{
    MnuRpk *rpk = &arg0->m_rpk;

    rpk->setSprVis10(0x42, 1);
    rpk->setSprVis10(0x40, 1);
    rpk->setSprVis10(0x41, 1);
    rpk->setSprVis10(0x43, 1);
    strcpy(g_svldSlotDateText, " ");
    strcpy(g_svldSlotChapterText, " ");
    strcpy(g_svldCorruptMsgBuf, " ");

    if (arg0->m_slots[index].m_year > 0) {
        int tmp;
        g_svldSlotDateText[0] = (arg0->m_slots[index].m_month / 10) + '0';
        g_svldSlotDateText[1] = (arg0->m_slots[index].m_month % 10) + '0';
        g_svldSlotDateText[2] = '/';
        g_svldSlotDateText[3] = (arg0->m_slots[index].m_day / 10) + '0';
        g_svldSlotDateText[4] = (arg0->m_slots[index].m_day % 10) + '0';
        g_svldSlotDateText[5] = '/';
        tmp = arg0->m_slots[index].m_year % 1000;
        g_svldSlotDateText[6] = (tmp / 10) + '0';
        g_svldSlotDateText[7] = ((tmp % 10) % 10) + '0';
        g_svldSlotDateText[8] = '\0';
    }

    if (arg0->m_slots[index].m_chapter >= 0) {
        const char *str = 0;
        if ((unsigned int)arg0->m_slots[index].m_chapter < 0xD) {
            str = msgGetText(arg0->m_slots[index].m_chapter + 0x1C6);
        }
        if (arg0->m_slots[index].m_clearFlg != 0) {
            mnuSvldPadClearTitle(g_svldSlotChapterText, (const unsigned char *)str);
        } else if (str != 0) {
            strcpy(g_svldSlotChapterText, str);
        } else {
            strcpy(g_svldSlotChapterText, " ");
        }
    }

    if (arg0->m_slots[index].m_status == 1) {
        strcpy(g_svldCorruptMsgBuf, "Save data is corrupted.    ");
    }

    rpk->m_sprTbl[0x40].m_color = s_svldSlotTextColor;
    rpk->m_sprTbl[0x41].m_color = s_svldSlotTextColor;
    rpk->m_sprTbl[0x42].m_color = s_svldSlotTextColor;
    rpk->m_sprTbl[0x43].m_color = s_svldSlotTextColor;

    if (arg0->m_slots[index].m_status == 1) {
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

extern "C" int func_001A7F40(MnuSvld *arg0, int arg1)
{
    int var_s2 = 0;

    switch (arg0->m_subStep) {
    case 13:
        break;
    case 0:
        arg0->m_cursor[0] = 0;
        arg0->m_subStep = 0xD;
        mnuSvldClearSlots(arg0);
        mnuSvldShowRows(arg0);
        break;
    case 17:
        arg0->m_subStep = 0;
        break;
    case 1:
        arg0->m_subStep = 0xD;
        break;
    }
    if ((padTrigU_F40(arg1) >> 0xD) & 1) {
        var_s2 = 2;
        sndPlaySe(&g_sndMan, 2);
    }
    return var_s2;
}

extern "C" int mnuMcdGetPortState(MnuMcd *, int);
extern "C" int sprSetMotionTracks(MnuRpk *, int, MnuMotionTrack *);
extern "C" void mnuSvldShowSlot(MnuSvld *, int);
extern MnuMotionTrack s_svldRowMotionTracks[];
extern "C" int mnuSvldRunList(MnuSvld *self, const BedPad *pad)
{
    int menu = 1;                       // the slot list's cursor; menu + 1 is its row on screen
    unsigned int dirty = 0;
    int ret = 0;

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
        int res = 0;
        if (self->m_mcd.m_step == 4) {
            res = self->m_mcd.m_result;
        }
        self->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            switch (self->m_isLoad) {
            case 1:
                switch (mnuMcdGetPortState(&self->m_mcd, 0)) {
                case 5:
                case 6:
                case 7:
                    ret = 1;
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
                    ret = 1;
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
                    ret = 1;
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
                ret = 3;
                break;
            case 1:
                ret = 2;
                break;
            }
            break;
        case 2:
            ret = 0x3E7;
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
                        MnuSprElem *spr = &rpk->m_sprTbl[0x35];
                        spr->m_basePos[1] -= 0x180;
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
                        MnuSprElem *spr = &rpk->m_sprTbl[0x35];
                        spr->m_basePos[1] += 0x180;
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
    return ret;
}

extern "C" int mnuSvldRunCheck(MnuSvld *arg0, const BedPad *)
{
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        arg0->m_rpk.setSprVis10(0x3C, 0);
        arg0->m_rpk.setSprVis10(0x3D, 0);
        mnuSvldSetRowLook(arg0, 0xC, 3U);
        mnuSvldShowHelp(arg0, 0);
        /* fallthrough */
    case 1:
        switch (arg0->m_isLoad) {
        case 1:
            if (mnuMcdRequestCommand(&arg0->m_mcd, 2) == 1) {
                arg0->m_subStep = 2;
            }
            break;
        case 0:
            if (mnuMcdRequestCommand(&arg0->m_mcd, 3) == 1) {
                arg0->m_subStep = 2;
            }
            break;
        }
        break;
    case 2: {
        int res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            mnuSvldClearSlots(arg0);
            mnuSvldShowRows(arg0);
            break;
        case 1:
            if (arg0->m_result != 1) {
                mnuSvldShowHelp(arg0, 1);
            }
            arg0->m_doneFlag = 1;
            mnuSvldReadSlots(arg0);
            mnuSvldShowRows(arg0);
            arg0->m_mode = 0;
            arg0->m_subStep = 0;
            break;
        case 2:
            arg0->m_subStep = 0;
            arg0->m_step = 6;
            break;
        }
        break;
    }
    case 13:
        break;
    case 17:
        ret = 1;
        mnuSvldSetRowLook(arg0, 0xC, 4U);
        arg0->m_mode = 0;
        arg0->m_subStep = 0xD;
        break;
    }
    if (arg0->m_mcd.m_busy == 1) {
        sprSetTrackNo(&arg0->m_rpk, 0x45, 0);
        arg0->m_rpk.setSprVis0C(0x45, 1);
        arg0->m_rpk.setSprVis10(0x45, 1);
    } else {
        arg0->m_rpk.setSprVis0C(0x45, 0);
        arg0->m_rpk.setSprVis10(0x45, 0);
    }
    return ret;
}

extern "C" int mnuSvldRunSave(MnuSvld *arg0, const BedPad *)
{
    char buf1[64];
    char buf2[64];
    int res;
    int ret = 0;

    switch (arg0->m_subStep) {
    case 0:
        arg0->m_subStep = 1;
        {
            unsigned int *p = &g_magGameBits->m_words[2];
            *p &= 0xFFFEFFFF;
        }
        mnuSvldShowHelp(arg0, 0);
        break;
    case 1:
        {
            MnuRpk *rpk = &arg0->m_rpk;
            sprSetTrackNo(rpk, 0x45, 0);
            rpk->setSprVis0C(0x45, 1);
            rpk->setSprVis10(0x45, 1);
            int *index = &arg0->m_cursor[1];
            mnuSvldFindSlotFile(arg0, *index, buf1);
            mnuSvldMakeFileName(arg0, *index, buf2);
            mnuSvldMakeData(arg0);
            mnuMcdSetSaveArgs(&arg0->m_mcd, buf2, buf1, 0x3000, arg0->m_saveBuf, 0x3000, arg0->m_saveBuf);
            mnuSvldSetRowLook(arg0, 0xC, 3U);
            arg0->m_subStep = 0xD;
        }
        break;
    case 2:
        if (mnuMcdRequestCommand(&arg0->m_mcd, 4) == 1) {
            mnuSvldSetRowLook(arg0, 0xC, 4U);
            arg0->m_subStep = 3;
        }
        break;
    case 3:
        res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            arg0->m_doneFlag = 1;
            arg0->m_subStep = 2;
            break;
        case 2:
            arg0->m_subStep = 0x11;
            break;
        case 3:
            break;
        }
        break;
    case 13:
        if (mnuMcdRequestCommand(&arg0->m_mcd, 5) == 1) {
            arg0->m_subStep = 0xE;
        }
        break;
    case 14:
        res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            {
                unsigned int *p = &g_magGameBits->m_words[2];
                *p |= 0x10000;
            }
            arg0->m_subStep = 0x11;
            break;
        case 2:
            arg0->m_subStep = 0x11;
            break;
        case 3:
            break;
        }
        break;
    case 17:
        {
            MnuRpk *rpk = &arg0->m_rpk;
            sprSetTrackNo(rpk, 0x45, 0);
            ret = 1;
            rpk->setSprVis0C(0x45, 0);
            rpk->setSprVis10(0x45, 0);
            arg0->m_mode = 0;
            arg0->m_subStep = 0;
        }
        break;
    }
    return ret;
}

extern "C" int mnuSvldRunLoad(MnuSvld *arg0, const BedPad *)
{
    int ret = 0;
    switch (arg0->m_subStep) {
    case 0: {
        char buf[64];
        sprSetTrackNo(&arg0->m_rpk, 0x45, 0);
        arg0->m_rpk.setSprVis0C(0x45, 1);
        arg0->m_rpk.setSprVis10(0x45, 1);
        arg0->m_subStep = 1;
        mnuSvldGetSlotPath2(arg0, arg0->m_cursor[1], buf);
        memset(arg0->m_saveBuf, 0, 0x3000);
        mnuMcdSetLoadArgs(&arg0->m_mcd, buf, 0x3000, arg0->m_saveBuf, 0x3000, arg0->m_saveBuf);
        mnuSvldSetRowLook(arg0, 0xC, 3U);
        mnuSvldShowHelp(arg0, 0);
        /* fallthrough */
    }
    case 1:
        if (mnuMcdRequestCommand(&arg0->m_mcd, 6) == 1) {
            arg0->m_subStep = 2;
        }
        break;
    case 2: {
        unsigned int res = 0;
        if (arg0->m_mcd.m_step == 4) {
            res = arg0->m_mcd.m_result;
        }
        arg0->m_mcdRes = res;
        switch (res) {
        case 0:
            break;
        case 1:
            arg0->m_doneFlag = 1;
            mnuSvldReadData(arg0);
            arg0->m_result = 1;
            /* fallthrough */
        case 2:
            arg0->m_subStep = 0x11;
            break;
        case 3:
        case 4:
            arg0->m_subStep = 0;
            ret = 1;
            break;
        }
        break;
    }
    case 0x11:
        if (arg0->m_result != 1) {
            mnuSvldShowHelp(arg0, 1);
        }
        sprSetTrackNo(&arg0->m_rpk, 0x45, 0);
        ret = 0x3E7;
        arg0->m_rpk.setSprVis0C(0x45, 0);
        arg0->m_rpk.setSprVis10(0x45, 0);
        arg0->m_subStep = 0;
        break;
    default:
        break;
    }
    return ret;
}

extern "C" int func_001A8D44(MnuSvld *self, BedPad *pad)
{
    int ret = 0;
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
        ret = 1;
        self->m_rpk.setSprVis10(0x45, 0);
        self->m_mode = 0;
        self->m_subStep = 0;
        self->m_unk24FC = 0;
        break;
    }
    if (ret == 0 && self->m_confirmState == 0) {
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
    return ret;
}

extern "C" int func_001A90DC(MnuSvld *, int);
extern "C" int func_001A90E4(MnuSvld *, int);
extern "C" int func_001A8E84(MnuSvld *self, const BedPad *pad)
{
    int menu = 8;                       // the 9 x 4 grid's cursor
    int dirty = 0;
    int ret = 0;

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
            ret = 1;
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
        int x = 0;
        for (int i = 0; i < 2; i++) {
            if (self->m_isLoad == 1) {
                x += 4;
            }
        }
        for (int j = 0; j < 2; j++) {
            if (self->m_isLoad == 1) {
                x += 4;
            }
        }
    }
    return ret;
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
