#include "include_asm.h"
#include "snd/sndman.h"
#include "unk/MnuDiary.h"
#include "unk/00106658.h"
#include <sdk/string.h>
#include "bed/bedpad.h"
#include "unk/0018BD94.h"
#include "unk/0020ED9C.h"
#include "game/gamflags.h"
#include "mag/magsystem.h"
#include "game/gamtrg.h"
#include "sdk/stdio.h"
#include "sdk/stddef.h"
#include "msg/msgman.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif

struct DiaryRGB { signed char r,g,b; };

static inline GamSysWork *sysWork() { return (GamSysWork *)g_scrMan.m_varBufA; }
static inline MagGameFlags *scriptFlags() { return (MagGameFlags *)g_scrMan.m_varBufB; }
static inline GamUnqMan *gamUnq() { return g_gamMan.getUnqMan(); }

// Unmangled game functions, now declared under their own names.
extern "C" void mnuBaseAllocSlots(MnuBase *, int, int, int, int, int);
extern "C" int gamLookUpItem(GamMan *, int, int, int);
// The real parameter is a GamItemStock (game/gamman.h); a GamItem, which
// has no operator=, keeps mnuStockExchange's copy as the game has it.
extern "C" void mnuStockReadStore(MnuStock *, int);
extern "C" void mnuStockReadBag(MnuStock *, int);
extern "C" void mnuStockRefreshRows(MnuStock *);
extern "C" int mnuRpkInit(MnuRpk *, int);
extern "C" int diaryCanTurn(MnuDiary *, int);
extern "C" int diaryFindFreePaper(MnuDiary *);
extern "C" int diaryFindPaper(MnuDiary *, int);
extern "C" int diaryFindPageTex(MnuDiary *, int);
extern "C" void diaryLoadPages(MnuDiary *, int);
extern "C" void mnuBaseBindAnim(MnuBase *, int, int);
extern "C" void diarySetBaseTex(MnuDiary *, int, int);
extern "C" void diarySetPaperTex(MnuDiary *, int, int, int);
extern "C" void diaryShowText(MnuDiary *, int);
extern "C" void mnuStockTerm(MnuStock *);
extern "C" int mnuStockOpen(MnuStock *);
extern "C" int mnuStockClose(MnuStock *);
extern "C" int mnuStockRun(MnuStock *, BedPad *);
extern "C" int mnuStockResetCursors(MnuStock *);
extern "C" void mnuStockRefresh(MnuStock *, int);
extern "C" void mnuStockShowRowName(MnuStock *, int, int);
extern "C" void diaryTurn(MnuDiary *, int, int);
extern "C" void *i3rItemGetRootMaterialAt(void *, int);
extern "C" void mnuBasePutNoiseBack(MnuBase *);

extern "C" int mnuStockFindSlot(MnuStock *, int);
extern "C" int mnuStockCheckFlag(MnuStock *, int, int);
extern "C" void mnuStockShowItemText(MnuStock *, GamItem *);
extern int g_sprClearWhiteRgba[], g_menuOpaqueWhiteRgba[];
extern "C" char D_002F8228[];
extern int s_stockRowNameColor;
extern char *s_stockHiddenSmellStr;
extern char s_stockDescColor[];
inline void *operator new(unsigned int, void *mem) { return mem; }

struct UnkHdr_9AB4 {
    int unk00;
    int unk04;
    unsigned short unk08;
};
struct UnkItem_9AB4 {
    int pad[7];
    int m_texIdx;
};
#include "mw/i3dbuild.h"
#include "vtable.h"
struct Msg_9A598 {
    unsigned char m_unk[0x3BC];
    ~Msg_9A598() asm("msgWinDtor");
};
struct Spr_9A598 {
    unsigned char m_unk[0xD70];
    ~Spr_9A598() asm("mnuRpkDtor");
};
struct Pad_9A598 {
    unsigned char m_pad[0x58];
};
struct Base_9A598 {
    Msg_9A598 m_msg[2];
    inline ~Base_9A598() {}
};
struct Obj_9A598 : public Pad_9A598, public Base_9A598 {
    Spr_9A598 m_spr;
    int m_1540;
    ~Obj_9A598() asm("mnuStockDtor");
};
extern MnuDiaryInfo s_diaryMetaTable[];
extern MnuFixedVec3 s_stockEquipIconPos[];
extern MnuFixedVec3 s_stockSlotIconPos[];
extern MnuSpriteTrack s_stockCountTracks[];
extern char g_stockGridCountText[][3];
extern int s_stockCountColor;
extern int s_stockEmptyTracks;
extern int D_002A2D80;

namespace MnuDiaryAbi {
extern "C" void *_vt$8MnuDiary[];
}

extern "C" int pbookIsTurning(MnuPBook *, int);
static inline int pbookPaper(MnuPBook *self)
{
    return self->m_curPage >= 0 ? self->m_curPage / 2 : -1;
}

extern "C" int pbookCanTurn(MnuPBook *self, int forward)
{
    int index;
    MnuBookPage *paper;

    if (forward != 0) {
        int page = pbookPaper(self);
        index = page + 1;
        if (index >= self->m_pageNum) {
            return 0;
        }
        if (pbookIsTurning(self, index) != 0) {
            return 0;
        }
        index = page + 2;
        if (index < self->m_pageNum) {
            paper = &self->m_pages[index];
            if ((paper->m_flags & 5) == 1) {
                return 0;
            }
            if ((paper->m_flags & 0xA) == 2) {
                return 0;
            }
        }
        return 1;
    } else {
        index = pbookPaper(self);
        if (index < 0) {
            return 0;
        }
        if (pbookIsTurning(self, index) != 0) {
            return 0;
        }
        index--;
        if (index >= 0) {
            paper = &self->m_pages[index];
            if ((paper->m_flags & 5) == 1) {
                return 0;
            }
            if ((paper->m_flags & 0xA) == 2) {
                return 0;
            }
        }
        return 1;
    }
}

extern "C" int pbookIsTurning(MnuPBook *self, int paperIdx)
{
    MnuBookPage *page = &self->m_pages[paperIdx];
    return page->m_frame < self->m_animSlots[page->m_animIdx].m_len;
}


extern "C" void pbookLoadPaperTex(MnuPBook *self, int paperIdx, int loadLeft, int loadRight)
{
    char buf[32];
    MnuBookPage *pageEntry = &self->m_pages[paperIdx];
    int page = (paperIdx >= 0) ? (paperIdx * 2) : -1;
    int texStart = 2;
    if (loadLeft != 0 && pageEntry->m_leftTex == -1 && !(pageEntry->m_flags & 4)) {
        pageEntry->m_leftTex = mnuBaseFindFreeTexture(self, 2, 0x21);
        if (pageEntry->m_flags & 0x10) {
            sprintf(buf, "pb_pagebrk%02d_tcc", page);
        } else {
            sprintf(buf, "pb_page%02d_tcc", page);
        }
        mnuBaseRequestFile(self, buf, 4, pageEntry->m_leftTex);
        texStart = pageEntry->m_leftTex + 1;
    }
    if (loadRight != 0 && pageEntry->m_rightTex == -1 && !(pageEntry->m_flags & 8)) {
        pageEntry->m_rightTex = mnuBaseFindFreeTexture(self, texStart, 0x21);
        if (pageEntry->m_flags & 0x20) {
            sprintf(buf, "pb_pagebrk%02d_tcc", page + 1);
        } else {
            sprintf(buf, "pb_page%02d_tcc", page + 1);
        }
        mnuBaseRequestFile(self, buf, 4, pageEntry->m_rightTex);
    }
}

extern "C" void pbookShowText(MnuPBook *self, int pageNo) {
    int idx = (pageNo >= 0) ? (pageNo / 2) : -1;
    MnuBookPage *pageEntry = &self->m_pages[idx];
    memset(self->m_textBuf, 0, 0x200);
    __builtin_memcpy(self->m_textBuf, "#r#L#T#f00#w001#F20", 20);
    if (pageNo >= 0 && !(pageEntry->m_flags & 0x28)) {
        char *leftStr = (char *)msgGetText(self->m_info->m_msgBase + pageNo);
        char *dst = self->m_textBuf + strlen(self->m_textBuf);
        memcpy(dst, leftStr, strlen(leftStr));
    }
    pageNo++;
    pageEntry++;
    if (pageNo >= 0 && !(pageEntry->m_flags & 0x14)) {
        char *rightStr = (char *)msgGetText(self->m_info->m_msgBase + pageNo);
        char *dst = self->m_textBuf + strlen(self->m_textBuf);
        memcpy(dst, rightStr, strlen(rightStr));
    }
    msgWinShowText((MsgWin *)self->m_msgWin, self->m_msgId, self->m_textBuf, 0);
}

MnuDiary::MnuDiary()
{
    int i = 1;
    MnuMsgWin *msgWin = (MnuMsgWin *)m_msgs;
    do { new (msgWin) MnuMsgWin; msgWin++; } while (--i != -1);
    m_promptWin = -1;
    m_msgId = -1;
    m_diaryId = -1;
    m_itemUid = -1;
    m_pageLimit = -1;
    m_type = 7;
    m_slots = 0;
    m_textBuf = 0;
    m_info = 0;
    m_texPageMap = 0;
}

extern "C" void dtor_8MnuDiary(MnuDiary *self, int flags)
{
    MnuMsgWin *start = (MnuMsgWin *)self->m_msgs;
    SET_VTABLE(self, 0x10C, MnuDiaryAbi::_vt$8MnuDiary);
    self->term();
    if (start != 0) {
        MnuMsgWin *msgWin = start + 2;
        if (start != msgWin) {
            do {
                --msgWin;
                msgWinDtor(msgWin, 2);
            } while (start != msgWin);
        }
    }
    dtor_7mnuBase(self, 0);
    if (flags & 1) {
        return operator delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8190);

void MnuDiary::init(int allocArg)
{
    MnuDiary *self = this;
    mnuBaseAllocSlots(self, allocArg, 0x10, 6, 2, 0x13);
    self->m_itemUid = gamLookUpItem(&g_gamMan, 1, self->m_diaryId, 0);
    int pageLimit = *(sysWork()->m_var + gamLookUpItem(&g_gamMan, 1, self->m_diaryId, 4));
    self->m_flags |= 0x40000;
    self->m_pageLimit = pageLimit;
    self->m_curPage = *(sysWork()->m_var + gamLookUpItem(&g_gamMan, 1, self->m_diaryId, 7)) & ~1;
    self->m_texPageMap = (int *)mnuHeapAlloc(0x4C);
    memset(self->m_texPageMap, -1, 0x4C);
    int pages = (self->m_info->m_pageCount / 2) + 1;
    self->m_blinkCnt = 0;
    self->m_flags |= 2;
    self->m_turnTimer = 0;
    self->m_state = 0;
    self->m_paperNum = pages;
    self->m_textBuf = (char *)mnuHeapAlloc(0x4C8);
    __builtin_memcpy(self->m_rpkPath, "data/mnurpk/mnupbook/mnupbook.rpk", 34);
    self->vfunc10();
    mnuBaseRequestFile(self, "ehonbg", 4, 1);
    mnuBaseRequestFile(self, "ehontex01_tcc", 4, 0);
}

void MnuDiary::term()
{
    MnuDiary *self = this;
    if (self->m_textBuf != 0) {
        mnuHeapFree(self->m_textBuf);
        self->m_textBuf = 0;
    }
    if (self->m_slots != 0) {
        mnuHeapFree((char *)self->m_slots);
        self->m_slots = 0;
    }
    self->m_paperNum = 0;
    if (self->m_texPageMap != 0) {
        mnuHeapFree((char *)self->m_texPageMap);
        self->m_texPageMap = 0;
    }
    mnuBasePutNoiseBack(self);
    if (self->m_promptWin != -1) {
        sceneCloseWindow((MagScene *)self->m_scene, self->m_promptWin);
        self->m_promptWin = -1;
    }
    if (self->m_msgId != -1) {
        sceneCloseWindow((MagScene *)self->m_scene, self->m_msgId);
        self->m_msgId = -1;
    }
    msgWinCloseAll((MsgWin *)self->m_msgs);
    self->m_info = 0;
    self->m_diaryId = -1;
    self->m_itemUid = -1;
    self->m_pageLimit = -1;
    term__7mnuBase(self);
}

extern "C" int diaryFind(MnuDiary *self, int diaryId)
{
    for (self->m_info = s_diaryMetaTable; self->m_info->m_id != -1; self->m_info++) {
        if (self->m_info->m_id == diaryId) {
            break;
        }
    }
    if (self->m_info->m_id == -1) {
        return 0;
    }
    self->m_diaryId = diaryId;
    return 1;
}

extern "C" void diaryRequestFiles(MnuDiary *self)
{
    char buf[32];
    self->m_slots = (MnuBookPage *)mnuHeapAlloc(0xA0);
    MnuBookPage *slot = self->m_slots;
    int i = 4;
    do {
        i -= 1;
        slot->m_flags = 0;
        slot->m_rightTex = -1;
        slot->m_leftTex = -1;
        slot->m_animIdx = -1;
        slot->m_frame = 0;
        slot++;
    } while (i >= 0);
    mnuBaseRequestFile(self, "a_diary", 4, 2);
    sprintf(buf, "%s_base.i3s", self->m_info->m_prefix);
    mnuBaseRequestFile(self, buf, 1, 5);
    int paper = (self->m_curPage + 1) / 2;
    diaryLoadPages(self, paper - 1);
    diaryLoadPages(self, paper);
    sprintf(buf, "%s01_base.i3s", self->m_info->m_prefix);
    mnuBaseRequestFile(self, buf, 1, 0);
    sprintf(buf, "%s01_turn_r.i3s", self->m_info->m_prefix);
    mnuBaseRequestFile(self, buf, 2, 0);
    sprintf(buf, "%s01_turn_l.i3s", self->m_info->m_prefix);
    mnuBaseRequestFile(self, buf, 2, 1);
}

extern "C" void mnuBaseSetCamera(MnuBase *, float, float);
extern "C" void mnuBaseHoldNoise(MnuBase *);
extern "C" void diaryStart(MnuDiary *self)
{
    int curPageSum;
    int curPaper;
    int centerPaper;
    int prevPaper;
    int curPageBase;
    int doubled;
    int slotIdx;
    unsigned int curPagePlus;
    MnuAnimSlot *temp_v1_2;
    MnuBookPage *prevSlot;
    MnuBookPage *curSlot;
    int var_a1;

    slotIdx = 1;
    mnuBaseSetCamera(self, 512.0f, 0.785398080945015f);
    mnuBaseHoldNoise(self);
    do {
        mnuBaseCopyModel(self, slotIdx, 0);
    } while (++slotIdx < 5);
    slotIdx = 0;
    if (self->m_animSlotNum >= 1) {
        do {
            self->m_animSlots[slotIdx].m_len *= 2;
            slotIdx += 1;
        } while (slotIdx < self->m_animSlotNum);
    }
    curPagePlus = self->m_curPage + 1;
    curPageSum = curPagePlus + (curPagePlus >> 0x1F);
    curPaper = curPageSum >> 1;
    slotIdx = diaryFindFreePaper(self);
    prevSlot = &self->m_slots[slotIdx];
    prevPaper = curPaper - 1;
    prevSlot->m_animIdx = 1;
    prevSlot->m_page = prevPaper;
    prevSlot->m_flags |= 3;
    prevSlot->m_frame = self->m_animSlots[1].m_len;
    mnuBaseBindAnim(self, slotIdx, 1);
    doubled = prevPaper * 2;
    diarySetPaperTex(self, prevPaper, doubled + 1, 0);
    diarySetPaperTex(self, prevPaper, doubled + 2, 1);
    slotIdx = diaryFindFreePaper(self);
    curSlot = &self->m_slots[slotIdx];
    curSlot->m_page = curPaper;
    curSlot->m_animIdx = 0;
    curSlot->m_flags |= 3;
    curSlot->m_frame = self->m_animSlots[0].m_len;
    mnuBaseBindAnim(self, slotIdx, 0);
    curPageBase = curPaper * 2;
    diarySetPaperTex(self, curPaper, curPageBase + 1, 0);
    diarySetPaperTex(self, curPaper, curPageBase + 2, 1);
    diarySetBaseTex(self, self->m_curPage, 0);
    diarySetBaseTex(self, self->m_curPage + 1, 1);
    centerPaper = (self->m_curPage + 1) / 2;
    diaryLoadPages(self, centerPaper + 1);
    diaryLoadPages(self, centerPaper - 2);
}

extern "C" void diaryOpenWindow(MnuDiary *self)
{
    int msgId;
    int promptWin;
    int msgs;
    int textBuf;

    msgs = (int)self->m_msgs;
    textBuf = (int)self->m_textBuf;
    *(DiaryRGB *)textBuf = *(DiaryRGB *)&D_002F8228;
    msgWinOpenAll((MsgWin *)msgs);
    msgId = sceneOpenWindow((MagScene *)self->m_scene, 0x200, 0x100, 0, -1);
    self->m_msgId = msgId;
    sceneSetWindowPos((MagScene *)self->m_scene, (unsigned int) msgId, 0, 0x20, 0x7FFF);
    sceneSetWindowTexRect((MagScene *)self->m_scene, (unsigned int) self->m_msgId, 0, 0, 0x200, 0x100);
    sceneSetWindowSize((MagScene *)self->m_scene, (unsigned int) self->m_msgId, 0x200, 0x100);
    sceneSetPageAlpha((MagScene *)self->m_scene, (unsigned int) self->m_msgId, 1);
    sceneSetPageBgColor((MagScene *)self->m_scene, (unsigned int) self->m_msgId, 0);
    sceneHideWindow((MagScene *)self->m_scene, (unsigned int) self->m_msgId, 0);
    sceneClearPage((MagScene *)self->m_scene, (unsigned int) self->m_msgId);
    diaryShowText(self, self->m_curPage);
    gamSetIconPos(&g_gamMan, (int) 4, 0xDC, 0x198);
    gamFadeInIcon(&g_gamMan, (int) 4, 0);
    gamShowIcon(&g_gamMan, (int) 4, 0, 0);
    msgWinOpenAll((MsgWin *)msgs);
    promptWin = sceneOpenWindow((MagScene *)self->m_scene, 0x40, 0x20, 0, -1);
    self->m_promptWin = promptWin;
    sceneSetWindowPos((MagScene *)self->m_scene, (unsigned int) promptWin, 0xF6, 0x19A, 0x7FFF);
    sceneSetWindowTexRect((MagScene *)self->m_scene, (unsigned int) self->m_promptWin, 0, 0, 0x40, 0x20);
    sceneSetPageAlpha((MagScene *)self->m_scene, (unsigned int) self->m_promptWin, 1);
    sceneSetPageBgColor((MagScene *)self->m_scene, (unsigned int) self->m_promptWin, 0);
    sceneHideWindow((MagScene *)self->m_scene, (unsigned int) self->m_promptWin, 1);
    sceneClearPage((MagScene *)self->m_scene, (unsigned int) self->m_promptWin);
    int texture = (int)msgGetText(0x1AU);
    msgWinShowText((MsgWin *)msgs, self->m_promptWin, (const char *)texture, 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8228);

extern "C" void mnuBaseStepLoading(MnuBase *);
extern "C" void diaryStepPages(MnuDiary *self);
extern "C" int diaryRun(MnuDiary *self, BedPad *pad);
static inline MagScene *diaryScene(MnuDiary *self) { return (MagScene *)self->m_scene; }
static inline bool diarySceneReady(MnuDiary *self) { return getFadeState(diaryScene(self)) >= 5; }
static inline void clearBits(int *flags, int bits) { *flags &= ~bits; }
static inline void setBits(int *flags, int bits) { *flags |= bits; }
extern "C" int MnuDiary__vfunc_05(MnuDiary *self, BedPad *pad)
{
    int done = 0;

    mnuBaseStepLoading(self);
    diaryStepPages(self);
    self->m_drawState = self->m_state;
    switch (self->m_drawState) {
    case 0:
        if (!(self->m_flags & 0x20000) && diarySceneReady(self)) {
            self->m_flags |= 0x20000;
        }
        if (!(self->m_flags & 0x10000) && self->m_resUsed == 0) {
            self->m_flags |= 0x10000;
            self->vfunc11();
            sprintf(self->m_rpkPath, "data/mnurpk/mnupbook/%s.rpk", self->m_info->m_prefix);
            self->vfunc10();
            diaryRequestFiles(self);
            self->m_flags |= 0x20000;
        }
        if ((self->m_flags & 0x30000) == 0x30000) {
            self->m_state = 1;
        }
        break;
    case 1:
        if (self->m_resUsed == 0) {
            diaryStart(self);
            self->m_flags &= ~0x30000;
            requestFadeIn(diaryScene(self), 0xF, 7, 0);
            self->m_state = 2;
        }
        break;
    case 2:
        if (!(self->m_flags & 0x20000) && diarySceneReady(self)) {
            self->m_flags |= 0x20000;
        }
        if (!(self->m_flags & 0x10000) && self->m_resUsed == 0) {
            self->m_flags |= 0x10000;
            diaryOpenWindow(self);
        }
        if ((self->m_flags & 0x30000) == 0x30000) {
            self->m_state = 3;
            self->m_flags &= ~2;
        }
        break;
    case 3:
        if (diaryRun(self, pad) == 0) {
            requestFadeOut(diaryScene(self), 0xF, 7, 0);
            sndPlaySe(&g_sndMan, 2);
            gamShowIcon(&g_gamMan, 4, 0, 0);
            sceneHideWindow(diaryScene(self), self->m_promptWin, 1);
            self->m_state = 4;
        }
        break;
    case 4:
        if (diarySceneReady(self)) {
            self->m_state = 5;
        }
        break;
    case 5:
        sysWork()->m_useItemUid = gamLookUpItem(&g_gamMan, 1, self->m_diaryId, 2);
        int item = self->m_itemUid;
        sysWork()->m_ehonPage = item;
        clearBits(&scriptFlags()->m_flags, 0x04000000);
        if (gamHasEhonCallback(&g_gamMan) != 0) {
            setBits(&scriptFlags()->m_flags, 0x02000000);
        }
        unsigned int flagBit = gamLookUpItem(&g_gamMan, 1, self->m_diaryId, 6);
        unsigned int *words = scriptFlags()->m_words;
        words[flagBit >> 5] &= ~(1 << (flagBit & 0x1F));
        self->restoreCamera();
        self->vfunc03();
        done = 1;
        break;
    }
    return done;
}

inline int diaryPressed(unsigned int bits) { return (bits >> 13) & 1; }
inline void diaryTick(unsigned int *counter) { *counter = (*counter + 1) % 300U; }
extern "C" int diaryRun(MnuDiary *self, BedPad *pad)
{
    int timer;
    int curPage;
    int flags;
    unsigned int pageSum;

    if (self->m_flags & 0x40000) {
        gamShowIcon(&g_gamMan, (int) 4, 1, 0);
        sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_promptWin, 0);
    }
    timer = self->m_turnTimer;

    if (timer > 0) {
        timer -= 1;
        self->m_turnTimer = timer;
        if (timer == 0) {
            self->m_flags = (int) (self->m_flags & 0xFFE7FFFD);
            diaryShowText(self, self->m_curPage);
            if ((self->m_curPage + 1) >= self->m_pageLimit) {
                self->m_flags = (int) (self->m_flags | 0x40000);
            }
        }
    }
    msgWinStepAll((MsgWin *)self->m_msgs);
    flags = self->m_flags;
    if (flags & 2) goto tick;
    {
        if (diaryPressed(pad->m_trigger) && (flags & 0x40000)) {
            sceneHideWindow((MagScene *)self->m_scene, (unsigned int)self->m_msgId, 1);
            self->m_flags = (int) (self->m_flags | 2);
            return 0;
        }
        if (self->m_turnTimer == 0) {
            if ((((pad->m_press >> 5) & 1 & 0xFFFF) || (pad->getLeftX() >= 0.75f)) && (diaryCanTurn(self, 1) != 0)) {
                curPage = self->m_curPage;
                pageSum = curPage + 3;
                self->m_curPage = (int) (curPage + 2);
                diaryTurn(self, ((int) (pageSum + (pageSum >> 0x1F)) >> 1) - 1, 1);
                self->m_flags = (int) (self->m_flags | 0x100002);
                sndPlaySe(&g_sndMan, 8);
                diaryShowText(self, -1);
            } else if ((((pad->m_press >> 7) & 1 & 0xFFFF) || (pad->getLeftX() <= -0.75f)) && (diaryCanTurn(self, 0) != 0)) {
                diaryTurn(self, ((int) (self->m_curPage + 1) / 2) - 1, 0);
                self->m_curPage = (int) (self->m_curPage - 2);
                self->m_flags = (int) (self->m_flags | 0x80002);
                sndPlaySe(&g_sndMan, 8);
                diaryShowText(self, -1);
            }
        }

    }
    if (self->m_flags & 2) {
tick:
        self->m_blinkCnt = (self->m_blinkCnt + 1) % 300U;
    }
    return 1;
}

extern "C" void mnuBaseFreeTexture(MnuBase *, int);
extern "C" void diaryStepPages(MnuDiary *self)
{
    int paperIdx, rem;
    if (self->m_slots != 0) {
        MnuBookPage *slot = self->m_slots;
        for (paperIdx = 4; paperIdx >= 0; paperIdx--, slot++) {
            bool disabled = !(slot->m_flags & 1);
            if (!disabled) {
                int anim = slot->m_animIdx;
                int frame = slot->m_frame;
                MnuAnimSlot *animSlot = &self->m_animSlots[anim];
                if (frame < animSlot->m_len) {
                    slot->m_frame = ++frame;
                    rem = animSlot->m_len - frame;
                    if (rem == 0) {
                        if ((anim & 1) == 0) {
                            diarySetBaseTex(self, slot->m_page * 2 + 1, 1);
                        } else {
                            diarySetBaseTex(self, slot->m_page * 2 + 2, 0);
                        }
                    } else if (rem == 4) {
                        rem = diaryFindPaper(self, ((anim & 1) ^ 0) == 0 ? slot->m_page + 1 : slot->m_page - 1);
                        if (rem != -1) {
                            self->m_slots[rem].m_flags &= ~3;
                        }
                    } else if (frame == 4) {
                        rem = diaryFindPaper(self, ((anim & 1) ^ 0) == 0 ? slot->m_page - 1 : slot->m_page + 1);
                        if (rem != -1) {
                            self->m_slots[rem].m_flags |= 2;
                        }
                    }
                }
            }
        }
    paperIdx = (self->m_curPage + 1) / 2 - 2;
    while (paperIdx >= -1) {
        int prev = paperIdx - 1;
        if (diaryFindPaper(self, paperIdx) == -1) {
            for (paperIdx = prev * 2 + 2; paperIdx >= 0; paperIdx--) {
            rem = diaryFindPageTex(self, paperIdx);
            if (rem != -1) {
                mnuBaseFreeTexture(self, rem);
                self->m_texPageMap[rem] = -1;
            }
            }
            break;
        }
        paperIdx = prev;
    }
    paperIdx = (self->m_curPage + 1) / 2 + 1;
    while (paperIdx < self->m_paperNum) {
        int next = paperIdx + 1;
        if (diaryFindPaper(self, paperIdx) == -1) {
            for (paperIdx = next * 2 + 1; paperIdx < self->m_info->m_pageCount; paperIdx++) {
            rem = diaryFindPageTex(self, paperIdx);
            if (rem != -1) {
                mnuBaseFreeTexture(self, rem);
                self->m_texPageMap[rem] = -1;
            }
            }
            break;
        }
        paperIdx = next;
    }
    }
}

extern "C" void diarySetPaperTex(MnuDiary *self, int paperIdx, int pageNo, int isRight)
{
    int idx1 = diaryFindPaper(self, paperIdx);
    int idx2 = diaryFindPageTex(self, pageNo);
    UnkHdr_9AB4 **hdrPtr = (UnkHdr_9AB4 **)i3rItemGetRootMaterialAt(self->m_models[idx1].m_data + 0x10, isRight != 0);
    (*(UnkItem_9AB4 **)i3rItemGetMaterialTexEntry(hdrPtr, 0))->m_texIdx = self->m_texSlots[idx2].m_texId;
    (*hdrPtr)->unk08++;
}

extern "C" void diarySetBaseTex(MnuDiary *self, int pageNo, int isRight)
{
    int idx = diaryFindPageTex(self, pageNo);
    UnkHdr_9AB4 **hdrPtr = (UnkHdr_9AB4 **)i3rItemGetRootMaterialAt(self->m_models[5].m_data + 0x10, isRight != 0);
    (*(UnkItem_9AB4 **)i3rItemGetMaterialTexEntry(hdrPtr, 0))->m_texIdx = self->m_texSlots[idx].m_texId;
    (*hdrPtr)->unk08++;
}


static inline void diaryLoadPaper(MnuDiary *self, int paper, int page2)
{
    diarySetPaperTex(self, paper, page2 + 1, 0);
    diarySetPaperTex(self, paper, page2 + 2, 1);
}

extern "C" void diaryTurn(MnuDiary *self, int paper, int forward)
{
    int idx = diaryFindPaper(self, paper);
    MnuBookPage *slot = &self->m_slots[idx];
    slot->m_animIdx = (forward != 0);
    slot->m_frame = 0;
    mnuBaseBindAnim(self, idx, (forward != 0));
    int cur2 = paper * 2;
    diaryLoadPaper(self, paper, cur2);
    self->m_turnTimer = 0xA;
    diarySetBaseTex(self, (forward != 0) ? (cur2 + 3) : cur2, forward);
    diaryLoadPages(self, (forward != 0) ? (paper + 2) : (paper - 2));

    idx = diaryFindFreePaper(self);
    slot = &self->m_slots[idx];
    int anim = forward == 0;
    int next = (forward != 0) ? (paper + 1) : (paper - 1);
    slot->m_page = next;
    slot->m_animIdx = anim;
    slot->m_flags |= 1;
    slot->m_frame = self->m_animSlots[anim].m_len;
    mnuBaseBindAnim(self, idx, anim);
    diaryLoadPaper(self, next, next * 2);
}

extern "C" void i3dVuIdentityMatrix(float (*)[4]);
extern "C" void i3dVuRotateZxy(float (*)[4], float (*)[4], const float *);
extern "C" void mnuBaseBeginDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseEndDraw(MnuBase *, I3dRenderStage *);
extern "C" void mnuBaseSetTexture(MnuBase *, int);
extern "C" void mnuBaseDrawQuad(MnuBase *, float, float, const MnuQuad *);
extern "C" void mnuBaseDrawModelMatrix(MnuBase *, int, float (*)[4], int, int, int);
extern "C" void MnuDiary__vfunc_06(MnuDiary *self, int stage)
{
    if ((unsigned int)(self->m_drawState - 2) < 3U) {
        MnuQuad quad;
        int i;

        mnuBaseBeginDraw(self, (I3dRenderStage *)stage);
        mnuBaseSetTexture(self, 1);
        quad.m_x = 0.0f;
        quad.m_y = 0.0f;
        quad.m_rot = 0.0f;
        quad.m_uv[0] = 0.0f;
        quad.m_uv[1] = 0.0f;
        quad.m_w = 512.0f;
        quad.m_h = 448.0f;
        quad.m_uv[3] = 0.875f;
        quad.m_color[0] = quad.m_color[1] = quad.m_color[2] = quad.m_color[3] = quad.m_uv[2] = 1.0f;
        mnuBaseDrawQuad(self, 0.0f, 0.0f, &quad);
        mnuBaseSetTexture(self, 0);
        if (self->m_curPage - 1 >= 0) {
            if (self->m_flags & 0x80000) {
                i = ((unsigned int)self->m_blinkCnt >> 1) % 3U;
            } else {
                i = 0;
            }
            float texY = i * 16.0f + 48.0f;
            quad.m_w = 28.0f;
            quad.m_h = 16.0f;
            quad.m_uv[0] = 0.0f;
            quad.m_uv[1] = texY / 128.0f;
            quad.m_uv[2] = 0.21875f;
            quad.m_uv[3] = (texY + 16.0f) / 128.0f;
            mnuBaseDrawQuad(self, 100.0f, 412.0f, &quad);
        }
        if (self->m_curPage + 2 < self->m_info->m_pageCount) {
            if (self->m_flags & 0x100000) {
                i = ((unsigned int)self->m_blinkCnt >> 1) % 3U;
            } else {
                i = 0;
            }
            quad.m_uv[0] = 0.0f;
            float texY = i * 16.0f + 0.0f;
            quad.m_w = 28.0f;
            quad.m_h = 16.0f;
            quad.m_uv[1] = texY / 128.0f;
            quad.m_uv[2] = 0.21875f;
            quad.m_uv[3] = (texY + 16.0f) / 128.0f;
            mnuBaseDrawQuad(self, 384.0f, 412.0f, &quad);
        }
        self->m_pkt = i3dPackGsRegWrite(self->m_pkt, 0x47, 0x503FDULL);
        mnuBaseEndDraw(self, (I3dRenderStage *)stage);
        UtlVector rot = { -1.0471975f, 3.1415925f, 0.0f, 0.0f };
        float mat[4][4];
        i3dVuIdentityMatrix(mat);
        i3dVuRotateZxy(mat, mat, &rot.x);
        mat[3][0] = 21.0f;
        mat[3][1] = 8.0f;
        mat[3][2] = 220.0f;
        mnuBaseDrawModelMatrix(self, stage, mat, 5, -1, 0);
        MnuBookPage *slot = self->m_slots;
        for (i = 0; i < 5; i++, slot++) {
            if (slot->m_flags & 2) {
                mnuBaseDrawModelMatrix(self, stage, mat, i, slot->m_animIdx, slot->m_frame);
            }
        }
    }
}

extern "C" void MnuDiary__vfunc_07(MnuDiary *self, I3dRenderStage *stage)
{
    int arr[16];
    Arg223558 drawArg;
    MnuTexSlot *slots0;
    MnuTexSlot *slots1;
    I3dRenderNode *renderNode;

    slots0 = self->m_texSlots;
    arr[0] = slots0[0].m_texId;
    slots0[0].m_texSlot = 0;
    slots1 = self->m_texSlots;
    arr[1] = slots1[1].m_texId;
    {
        register int one PS2_REG("$6") = 1;
        slots1[1].m_texSlot = one;
    }
    {
        register int two PS2_REG("$6") = 2;
        drawArg.unk08 = two;
    }
    drawArg.unk00 = 0;
    drawArg.unk04 = arr;
    drawArg.unk0C = 0;
    drawArg.unk10 = 0;
    drawArg.unk14 = 0;
    renderNode = i3dRenderStageReserveRenderNode(stage, &drawArg);
    self->m_renderNode = renderNode;
    i3dRenderStageSetRenderNode(stage, renderNode);
}

extern "C" int diaryIsTurning(MnuDiary *, int);
extern "C" int mnuBaseHasTexture(MnuBase *, int);
extern "C" int diaryCanTurn(MnuDiary *self, int forward)
{
    int idx;
    int page;

    if (diaryFindFreePaper(self) == -1) {
        return 0;
    }
    if (forward != 0) {
        idx = (self->m_curPage + 1) / 2;
        if (idx >= self->m_paperNum) {
            return 0;
        }
        if (diaryIsTurning(self, idx) != 0) {
            return 0;
        }
        idx++;
        if (idx < self->m_paperNum) {
            int i = diaryFindPageTex(self, idx * 2 + 1);
            if (i == -1) {
                return 0;
            }
            if (mnuBaseHasTexture(self, i) == 0) {
                return 0;
            }
        }
        return 1;
    } else {
        page = (self->m_curPage + 1) / 2;
        idx = page - 1;
        if (idx < 0) {
            return 0;
        }
        if (diaryIsTurning(self, idx) != 0) {
            return 0;
        }
        idx = page - 2;
        if (idx >= -1) {
            int i = diaryFindPageTex(self, idx * 2 + 2);
            if (i == -1) {
                return 0;
            }
            if (mnuBaseHasTexture(self, i) == 0) {
                return 0;
            }
        }
        return 1;
    }
}

extern "C" int diaryIsTurning(MnuDiary *self, int paper)
{
    int idx = diaryFindPaper(self, paper);
    if (idx != -1) {
        MnuBookPage *slot = &self->m_slots[idx];
        return slot->m_frame < self->m_animSlots[slot->m_animIdx].m_len;
    }
    return 0;
}

extern "C" int diaryFindFreePaper(MnuDiary *self)
{
    MnuBookPage *slot = self->m_slots;
    int i;

    for (i = 0; i < 5; i++) {
        if ((slot->m_flags ^ 1) & 1) {
            return i;
        }
        slot++;
    }
    return -1;
}

extern "C" int diaryFindPaper(MnuDiary *self, int paper)
{
    MnuBookPage *slot = self->m_slots;
    int i = 0;

    for (;;) {
        if (slot->m_flags & 1) {
            if (slot->m_page == paper) {
                return i;
            }
        }
        i += 1;
        if (i < 5) {
            slot++;
            continue;
        }
        return -1;
    }
}

// The diary has no broken pages, but the game keeps their name's string (at
// 0x2F8280): a constant condition, as in the picture book's loader.
enum { DIARY_PAGE_BROKEN = 0 };

extern "C" int diaryFindPageTex(MnuDiary *self, int page)
{
    for (int i = 0; i < self->m_texSlotNum; i++) {
        if (self->m_texPageMap[i] == page) {
            return i;
        }
    }
    return -1;
}


extern "C" void diaryLoadPages(MnuDiary *self, int paper)
{
    char buf[32];
    int page;
    int idx;

    page = self->getPageByPaper(paper);
    if (page >= 0 && page < self->m_info->m_pageCount && diaryFindPageTex(self, page) == -1) {
        idx = mnuBaseFindFreeTexture(self, 3, 0x12);
        self->m_texPageMap[idx] = page;
        if (DIARY_PAGE_BROKEN) {
            sprintf(buf, "dy_pagebrk%02d_tcc", page);
        } else {
            sprintf(buf, "dy_page%02d_tcc", page);
        }
        mnuBaseRequestFile(self, buf, 4, idx);
    }
    page++;
    if (page >= 0 && page < self->m_info->m_pageCount && diaryFindPageTex(self, page) == -1) {
        idx = mnuBaseFindFreeTexture(self, 3, 0x12);
        self->m_texPageMap[idx] = page;
        if (DIARY_PAGE_BROKEN) {
            sprintf(buf, "dy_pagebrk%02d_tcc", page);
        } else {
            sprintf(buf, "dy_page%02d_tcc", page);
        }
        mnuBaseRequestFile(self, buf, 4, idx);
    }
}

extern "C" void diaryShowText(MnuDiary *self, int pageNo)
{
    memset(self->m_textBuf, 0, 0x4C8);
    __builtin_memcpy(self->m_textBuf, "#r#L#T#[50#]50#f00#w001#F20", 28);
    if (pageNo >= -1) {
        char *leftStr = (char *)msgGetText(self->m_info->m_msgBase + pageNo - 1);
        if (leftStr != 0 && strcmp(leftStr, D_002F8228) != 0) {
            strlen(leftStr);
            char *dst = self->m_textBuf + strlen(self->m_textBuf);
            memcpy(dst, leftStr, strlen(leftStr));
        }
        char *rightStr = (char *)msgGetText(self->m_info->m_msgBase + pageNo);
        if (rightStr != 0) {
            strlen(rightStr);
            char *dst = self->m_textBuf + strlen(self->m_textBuf);
            memcpy(dst, rightStr, strlen(rightStr));
        }
    }
    msgWinShowText((MsgWin *)self->m_msgs, self->m_msgId, self->m_textBuf, 0);
}

extern "C" void mnuStockCtor(MnuStock *self)
{
    MnuMsgWin *curMsg;
    MnuMsgWin *msgPtr;
    int rem;

    msgPtr = (MnuMsgWin *)self->m_msgs;
    rem = 1;
    do {
        curMsg = msgPtr;
        ++msgPtr;
        new (curMsg) MnuMsgWin;
        rem -= 1;
    } while (rem != -1);
    new (&self->m_rpk) MnuRpk;
    self->m_open = 0;
    mnuStockResetCursors(self);
    self->m_active = 0;
}


Obj_9A598::~Obj_9A598() {
    mnuStockClose((MnuStock *)this);
    if (m_1540 == 1) {
        mnuStockTerm((MnuStock *)this);
    }
}

extern "C" void mnuStockInit(MnuStock *self, int texInfo)
{
    int activeVal = 1;

    if (self->m_active == 0) {
        self->m_cursor[1] = 0;
        self->m_cursor[3] = 0;
        mnuRpkInit(&self->m_rpk, 0x8A);
        self->m_rpk.m_loader.m_texInfo = (DogTexInfo *)texInfo;
        mnuStockOpen(self);
        self->m_active = activeVal;
        self->m_flg2B = activeVal;
    }
}

extern "C" void mnuStockTerm(MnuStock *self)
{
    if (self->m_active != 0) {
        mnuRpkTerm(&self->m_rpk);
        MagSystem *sys = &g_magSystem;
        MagScene *scene = &sys->m_scene;
        sceneClearPage(scene, (unsigned int)self->m_winId);
        sceneCloseWindow(scene, (unsigned int)self->m_winId);
        msgWinCloseAll((MsgWin *)self->m_msgs);
        mnuStockClose(self);
        self->m_active = 0;
    }
}

extern "C" int mnuStockIsActive(MnuStock *self)
{
    return self->m_active;
}


extern "C" void func_0019A738(void) {
}

extern "C" int mnuStockStep(MnuStock *self, BedPad *pad)
{
    return mnuStockRun(self, pad);
}


extern "C" void mnuStockDraw(MnuStock *self, int stage)
{
    MnuRpk *rpk = &self->m_rpk;
    self->m_renderCtx = stage;
    if (stage != 0) {
        rpk->setRenderCtx((I3dRenderStage *)stage);
        mnuRpkDraw(rpk);
    }
}


extern "C" int mnuStockOpen(MnuStock *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_open = 1;
    self->m_state = 0;
    self->m_swapDir = 3;
    self->m_panel = 0;
    self->m_subState = 0;
    self->m_equipIdx = -1;
    self->m_findIdx = -1;
    msgWinOpenAll((MsgWin *)self->m_msgs);
    return 0;
}

extern "C" int mnuStockClose(MnuStock *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    mnuStockRefresh(self, 1);
    self->m_open = 0;
    return 0;
}

extern "C" int func_0019A814()
{
    return 0;
}


extern "C" int func_0019A81C()
{
    return 0;
}


INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F82C8);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F82E0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F82F0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8300);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8310);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8320);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8330);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8340);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8350);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8360);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8370);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8380);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8390);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83A0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83B0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83C0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83D0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F83E0);

extern int g_sprClearWhiteRgba[], g_menuOpaqueWhiteRgba[];
extern MnuRpkEntry s_stockRpkEntries[];
extern "C" void sprTexStartLoad(SprTexture *, MnuRpkEntry *, const char *);
extern "C" int sprTexStep(SprTexture *);
extern "C" void mnuStockInitSprites(MnuStock *);
extern "C" void mnuStockReadAllowed(MnuStock *);
extern "C" void mnuStockShowRowCount(MnuStock *self, int spr, int buf, int idx);
extern "C" int mnuStockCanScroll(MnuStock *, int);
extern "C" void gamFadeOutIcon(GamMan *, int, int);
extern "C" int mnuStockRunKinds(MnuStock *, BedPad *);
extern "C" int mnuStockRunList(MnuStock *, BedPad *);
extern "C" int mnuStockRunBag(MnuStock *, BedPad *);
extern "C" int mnuStockStepSprites(MnuStock *, BedPad *);
static inline MagScene *stockScene(MagSystem *sys) { return &sys->m_scene; }
static inline bool stockSceneReady(MagSystem *sys) { return getFadeState(&sys->m_scene) >= 5; }
static inline void stockLoad(MnuStock *self, int frames)
{
    self->m_state = 1;
    self->m_fadeFrames = frames;
    self->m_timer = 0;
}

extern "C" int mnuStockRun(MnuStock *self, BedPad *pad)
{
    int done = 0;
    if (self->m_open == 0) {
        return -1;
    }
    switch (self->m_state) {
    case 0: {
        MagSystem *sys = &g_magSystem;
        MagScene *scene = stockScene(sys);
        int win = sceneOpenWindow(scene, 0x200, 0xE0, 0, -1);
        self->m_winId = win;
        sceneClearPage(scene, win);
        sys->setWindowRect(self->m_winId, 0x90, 0x1A0, 0x8001, 0x200, 0xE0);
        sceneHideWindow(scene, self->m_winId, 0);
        msgWinShowText((MsgWin *)self->m_msgs, self->m_winId, msgGetText(0x1B), 0);
        if (g_gamMan.m_cursolInitFlgStock != 0) {
            for (int i = 0; i < 7; i++) {
                self->m_cursor[i] = 0;
            }
            g_gamMan.m_cursolInitFlgStock = 0;
        }
        stockLoad(self, 0x1E);
        break;
    }
    case 1:
        sprTexStartLoad(&self->m_rpk.m_loader, s_stockRpkEntries, "data/mnurpk/mnustock.rpk");
        self->m_state = 2;
        break;
    case 2: {
        MnuRpk *rpk = &self->m_rpk;
        if (sprTexStep(&self->m_rpk.m_loader) != 0) {
            self->m_state = 3;
            rpk->m_useOwnFont = 1;
            mnuRpkOpenFont(rpk, "fnt16US.bin", 0);
            mnuRpkOpenFont(rpk, "fnt16US.bin", 1);
            mnuStockRefresh(self, 0);
            mnuStockReadAllowed(self);
            mnuStockInitSprites(self);
        }
        break;
    }
    case 3: {
        self->m_state = 4;
        for (int i = 0; i < 9; i++) {
            mnuStockShowRowName(self, self->m_nameSprs[i], i);
            mnuStockShowRowCount(self, self->m_nameSprs[i] + 9, i, i);
        }
        sprFadeInWithTrack(&self->m_rpk, 0x37, self->m_fadeFrames, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        if (mnuStockCanScroll(self, 0) == 0) {
            sprHide(&self->m_rpk, 0x35);
        } else {
            sprFadeInWithTrack(&self->m_rpk, 0x35, self->m_fadeFrames, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        }
        if (mnuStockCanScroll(self, 1) == 0) {
            sprHide(&self->m_rpk, 0x36);
        } else {
            sprFadeInWithTrack(&self->m_rpk, 0x36, self->m_fadeFrames, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        }
        self->m_magSys = MagSystem::m_current_system;
        requestFadeIn(stockScene(self->m_magSys), 0xF, 7, 0);
        sceneFadeInWindow(stockScene(&g_magSystem), self->m_winId, 0xF, 0, 0x80);
        gamShowIcon(&g_gamMan, 5, 1, 0);
        gamShowIcon(&g_gamMan, 4, 1, 0);
        gamSetIconPos(&g_gamMan, 5, 0x11C, 0x19A);
        gamSetIconPos(&g_gamMan, 4, 0x194, 0x19A);
        gamFadeInIcon(&g_gamMan, 5, 0xF);
        gamFadeInIcon(&g_gamMan, 4, 0xF);
        mnuKeepNoiseState(&self->m_rpk);
        mnuSaveNoise(&self->m_rpk);
        sndPlaySe(&g_sndMan, 5);
        break;
    }
    case 4: {
        switch (self->m_panel) {
        case 0:
            switch (mnuStockRunKinds(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_state = 6;
                break;
            }
            break;
        case 1:
            switch (mnuStockRunList(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_state = 6;
                break;
            }
            break;
        case 2:
            switch (mnuStockRunBag(self, pad)) {
            case 0:
                break;
            case 1:
                self->m_state = 6;
                break;
            }
            break;
        }
        mnuStockStepSprites(self, pad);
        break;
    }
    case 6: {
        int next = 7;
        requestFadeOut(stockScene(self->m_magSys), 0xF, 7, 0);
        sceneFadeOutWindow(stockScene(&g_magSystem), self->m_winId, 0xF, 0, 0x80);
        gamFadeOutIcon(&g_gamMan, 5, 0xF);
        gamFadeOutIcon(&g_gamMan, 4, 0xF);
        self->m_state = next;
        break;
    }
    case 7: {
        if (stockSceneReady(self->m_magSys) != 1) {
            break;
        } else {
            g_gamSysWork->m_menuEvt = 6;
            MagScene *scene = stockScene(&g_magSystem);
            self->m_rpk.m_active = 0;
            sceneClearPage(scene, self->m_winId);
            sceneCloseWindow(scene, self->m_winId);
            gamShowIcon(&g_gamMan, 5, 0, 0);
            gamShowIcon(&g_gamMan, 4, 0, 0);
            self->m_state = 8;
            break;
        }
        break;
    }
    case 8:
    default:
        done = 1;
        clearBits(&g_magGameBits->m_flags, 0x40000000);
        mnuPutNoiseStateBack(&self->m_rpk);
        self->m_state = 0;
        self->m_subState = 0;
        break;
    }
    return done;
}

extern "C" int mnuStockResetCursors(MnuStock *self)
{
    int i;
    for (i = 0; i < 7; i++) {
        self->m_cursor[i] = 0;
    }
    self->m_max[0] = 7;
    self->m_max[1] = 8;
    self->m_max[2] = 2;
    self->m_flg1B = 1;
    self->m_flg1A = 1;
    self->m_flg2B = 1;
    self->m_flg2A = 1;
    return 0;
}

static inline bool hasFlag_AE78(int mask) {
    return scriptFlags()->m_flags & mask;
}
extern "C" void mnuStockReadAllowed(MnuStock *self)
{
    bool hasOpt1 = hasFlag_AE78(1);
    if (hasOpt1 == 1) {
        self->m_flg1B = hasOpt1;
        self->m_flg1A = hasOpt1;
    } else {
        self->m_flg1B = 0;
        self->m_flg1A = 0;
    }
    int flag2 = scriptFlags()->m_flags & 2;
    if (flag2) {
        bool hasOpt2 = flag2;
        self->m_flg2B = hasOpt2;
        self->m_flg2A = hasOpt2;
    } else {
        self->m_flg2B = 0;
        self->m_flg2A = 0;
    }
    self->m_flg4 = hasFlag_AE78(4);
}

extern "C" int mnuStockGetTracks(int arg0, int uid)
{
    switch (uid) {                                 
    case 0xB3B:
        
    case 0xA00:
        return (int)&s_stockEmptyTracks;
    default:
        return (int)&D_002A2D80;
    }
}


extern "C" int mnuStockGetIcon(MnuStock *arg0, int uid)
{
    struct { unsigned short sp0; } stack;
    int iconIdx;

    (void)arg0;
    if ((uid == 0xA00) || (uid == 0xB3B)) {
        return 0;
    }
    unqGetValue((GamUnqMan *)(gamUnq()), uid & 0xFFFF, 0xD, &stack);
    if (stack.sp0 != 0) {
        stack.sp0 += 0xFFFF;
    }
    iconIdx = (stack.sp0 * 4) + 0x6D;
    return (iconIdx >= 0x24F) ? 0x6D : iconIdx;
}

// Whether the list can scroll up (dir 0) or down (dir 1); 8 rows are shown
extern "C" int mnuStockCanScroll(MnuStock *self, int dir)
{
    int menu = 1;
    int scroll = 3;
    if (self->m_max[scroll] < 8) {
        return 0;
    }
    switch (dir) {
    case 0:
        if (self->m_cursor[menu] != self->m_cursor[scroll]) {
            return 1;
        }
        break;
    case 1: {
        int visibleRows = 7;
        if (self->m_cursor[scroll] + (visibleRows - self->m_cursor[menu]) < self->m_max[scroll] - 1) {
            return 1;
        }
        break;
    }
    }
    return 0;
}

extern GamUnqItem s_stockItemChangeUnq __attribute__((aligned(8)));
extern GamItem s_stockItemChangeSlot;
extern char D_002F8470[];
extern int g_sprClearWhiteRgba[], g_menuOpaqueWhiteRgba[];
extern "C" int mnuStockGetScrollBarY(int, int, int);
extern "C" int mnuStockCanScroll(MnuStock *, int) ASM_NOTHROW;

static inline int stockSprVis(MnuRpk *rpk, int sprNo) { return rpk->m_sprTbl[sprNo].m_vis10; }
static inline int stockIsNZ(int cond) { return cond != 0; }
static inline int diaryIsNZ(int cond)
{
    return (cond != 0) ? 1 : 0;
}

extern "C" void mnuStockReadStore(MnuStock *self, int category)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator end;
    it = g_gamMan.getItemStockPtr()->begin();
    end = g_gamMan.getItemStockPtr()->end();
    int uid = 0xA00;
    int count = 1;
    int menu = 1;
    int scroll = 3;

    GamItem *item = &s_stockItemChangeSlot;
    typedef GamUnqItem GamUnq200A8 __attribute__((aligned(8)));
    GamUnq200A8 *unq = (GamUnq200A8 *)&s_stockItemChangeUnq;
    strcpy(unq->m_common.m_nameEng, "Item Change");
    strcpy(unq->m_common.m_nameJpn, "----------------");
    strcpy(unq->m_text, "\x83\x41\x83\x43\x83\x65\x83\x80\x97\x93\x82\xA9\x82\xE7\xBD\xC4\xAF\xB8\x82\xD6\x88\xDA\x93\xAE\x82\xB7\x82\xE9");
    item->m_uid = uid;
    item->m_unq = (int)unq;
    item->m_oid = 0;
    self->m_stockItems[0] = item;

    if (it != end) {
        GamItem **out = &self->m_stockItems[1];
        while (it != end) {
            *out = 0;
            if (category != 0) {
                if (category >= 0) {
                    if (category < 7 && category == ((GamUnqItem *)(*it).m_item.m_unq)->m_itemAttrs[2]) {
                        *out = &(*it).m_item;
                        out++;
                        count++;
                    }
                }
            } else {
                count++;
                *out = &(*it).m_item;
                out++;
            }
            it++;
        }
    }

    self->m_listCount = count;
    self->m_max[scroll] = count;

    if (self->m_max[menu] <= self->m_cursor[menu]) {
        self->m_cursor[menu] = 0;
    }
    if (self->m_cursor[scroll] - self->m_cursor[menu] < 0) {
        self->m_cursor[scroll] = self->m_cursor[menu];
    }
    int endIdx = self->m_cursor[scroll] - self->m_cursor[menu] + self->m_max[menu] - 1;
    if (self->m_max[menu] >= self->m_max[scroll]) {
        self->m_cursor[scroll] = self->m_cursor[menu];
        if (self->m_max[scroll] <= self->m_cursor[menu]) {
            self->m_cursor[menu] = self->m_max[scroll] - 1;
            self->m_cursor[scroll] = self->m_max[scroll] - 1;
        }
    } else if (endIdx >= self->m_max[scroll]) {
        self->m_cursor[scroll] = self->m_max[scroll] + (self->m_cursor[menu] - self->m_max[menu]);
    }

    MnuRpk *rpk = &self->m_rpk;
    rpk->m_sprTbl[0x37].m_basePos[1] = mnuStockGetScrollBarY((int)self, self->m_cursor[scroll], self->m_max[scroll]) * 0x10;

    if (mnuStockCanScroll(self, 0) == 0) {
        if (diaryIsNZ(rpk->m_sprTbl[0x35].m_vis10)) {
            sprFadeOut(rpk, 0x35, 0xA);
        }
    } else if (diaryIsNZ(rpk->m_sprTbl[0x35].m_vis10 ^ 1)) {
        sprFadeInWithTrack(rpk, 0x35, self->m_fadeFrames, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    }

    if (mnuStockCanScroll(self, 1) == 0) {
        if (diaryIsNZ(stockSprVis(&self->m_rpk, 0x36))) {
            sprFadeOut(rpk, 0x36, 0xA);
        }
    } else if (diaryIsNZ(stockSprVis(&self->m_rpk, 0x36) ^ 1)) {
        sprFadeInWithTrack(rpk, 0x36, self->m_fadeFrames, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F8490);


static inline void stockSprFrame(MnuRpk *rpk, int sprNo, int frame)
{
    sprSetTrackNo(rpk, sprNo, frame);
    rpk->setSprVis0C(sprNo, 1);
}
static inline void stockSprXyz(MnuRpk *rpk, int sprNo, int x, int y, int z)
{
    rpk->m_sprTbl[sprNo].m_basePos[0] = x;
    rpk->m_sprTbl[sprNo].m_basePos[1] = y;
    rpk->m_sprTbl[sprNo].m_basePos[2] = z;
}
static inline void stockSprIcon(MnuRpk *rpk, int sprNo, int icon) { rpk->m_sprTbl[sprNo].m_iconId = icon; }
static inline void stockSprText(MnuRpk *rpk, int sprNo, char *text)
{
    rpk->m_sprTbl[sprNo].m_textX = 0;
    rpk->m_sprTbl[sprNo].m_textY = 0;
    rpk->m_sprTbl[sprNo].m_text = text;
}
static inline void stockSprRgba(MnuRpk *rpk, int sprNo, int r, int g, int b, int a)
{
    rpk->m_sprTbl[sprNo].m_rgba[0] = r;
    rpk->m_sprTbl[sprNo].m_rgba[1] = g;
    rpk->m_sprTbl[sprNo].m_rgba[2] = b;
    rpk->m_sprTbl[sprNo].m_rgba[3] = a;
}


extern "C" void mnuStockReadBag(MnuStock *self, int idx)
{
    GamItemHave *have = g_gamMan.getItemHavePtr();
    GamItem *end = have->m_end;
    GamItem *it;
    int i;
    if (idx >= 0) {
        for (it = have->m_begin, i = 0; it != end; i++, it++) {
            if (i == idx) {
                self->m_haveItems[i] = it;
                break;
            }
        }
    } else if (idx == -1) {
        for (it = have->m_begin, i = 0; it != end; i++, it++) {
            self->m_haveItems[i] = it;
        }
    }
    for (it = have->m_begin, i = 0; it != end; i++, it++) {
        GamItem *item = self->m_haveItems[i];
        MnuRpk *rpk = &self->m_rpk;
        if (item->m_uid != 0xA00) {
            int icon = i + 0x4D;
            int num = i + 0x59;
            sprSetTracks(rpk, icon, (MnuSpriteTrack *)mnuStockGetTracks((int)self, item->m_uid));
            stockSprIcon(rpk, icon, mnuStockGetIcon(self, item->m_uid));
            stockSprFrame(rpk, icon, 0);
            rpk->setSprVis10(icon, 1);
            sprSetTracks(rpk, num, s_stockCountTracks);
            stockSprIcon(rpk, num, i + 0x61);
            stockSprFrame(rpk, num, 0);
            rpk->setSprVis10(num, 1);
            rpk->m_sprTbl[num].m_color = &s_stockCountColor;
            stockSprRgba(rpk, num, 0x80, 0x80, 0x80, 0x80);
            if (unqCheckFlag(gamUnq(), item->m_uid, 0x20000) != 0) {
                char *text = g_stockGridCountText[i];
                sprintf(text, "%2d", item->m_num);
                stockSprText(rpk, i + 0x59, text);
            } else if (item->m_uid != 0xA3E && item->m_uid != 0xA43) {
                rpk->setSprVis0C(i + 0x59, 0);
                rpk->setSprVis10(i + 0x59, 0);
                char *text = g_stockGridCountText[i];
                sprintf(text, "  ");
                stockSprText(rpk, i + 0x59, text);
            } else {
                char *text = g_stockGridCountText[i];
                sprintf(text, "%2d", item->m_num);
                stockSprText(rpk, i + 0x59, text);
            }
        } else {
            int icon = i + 0x4D;
            int num = i + 0x59;
            sprSetTracks(rpk, icon, (MnuSpriteTrack *)mnuStockGetTracks((int)self, 0xB3B));
            sprSetTrackNo(rpk, icon, 0);
            rpk->setSprVis0C(icon, 0);
            rpk->setSprVis10(icon, 0);
            rpk->setSprVis0C(num, 0);
            rpk->setSprVis10(num, 0);
            char *text = g_stockGridCountText[i];
            sprintf(text, "  ");
            stockSprText(rpk, num, text);
        }
    }
}


static inline void setStockSprite(MnuRpkInitEnt *entry, MnuSpriteTrack *tracks)
{
    entry->m_layer = 1;
    entry->m_unk0C = 0;
    entry->m_unk10 = 0;
    entry->m_frame = 0;
    entry->m_unk20 = 0;
    if (tracks == (MnuSpriteTrack *)&s_stockEmptyTracks) {
        entry->m_tracks = tracks;
        entry->m_vis0C = 0;
        entry->m_vis10 = 0;
    } else {
        entry->m_vis0C = 1;
        entry->m_vis10 = 1;
        entry->m_tracks = tracks;
    }
}

static inline void stockSprColor(MnuRpk *rpk, int sprNo, int *color) { rpk->m_sprTbl[sprNo].m_color = color; }
static inline void stockSprNum(MnuStock *self, MnuRpk *rpk, int i, int sprNo)
{
    char *text = g_stockGridCountText[i];
    sprintf(text, "%2d", self->m_haveItems[i]->m_num);
    stockSprText(rpk, sprNo, text);
}
static inline void stockEntPos(MnuRpkInitEnt *entry, int x, int y, int z)
{
    entry->m_position.x = x;
    entry->m_position.y = y;
    entry->m_position.z = z;
}

extern "C" void mnuStockInitIcons(MnuStock *self)
{
    MnuRpkInitEnt entries[2];
    MnuSpriteTrack *tracks;

    for (int i = 0; i < 12; i++) {
        if (self->m_haveItems[i]->m_uid == 0xA00) {
            tracks = (MnuSpriteTrack *)mnuStockGetTracks((int)self, 0xB3B);
        } else {
            tracks = (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_haveItems[i]->m_uid);
        }
        entries[1].m_id = -1;
        entries[0].m_id = i + 0x4D;
        if (self->m_haveItems[i]->m_uid == 0xA00) {
            entries[0].m_iconId = mnuStockGetIcon(self, 0xB3B);
        } else {
            entries[0].m_iconId = mnuStockGetIcon(self, self->m_haveItems[i]->m_uid);
        }
        stockEntPos(&entries[0], s_stockSlotIconPos[i].x, s_stockSlotIconPos[i].y, s_stockSlotIconPos[i].z);
        setStockSprite(&entries[0], tracks);
        mnuRpkInitSprites(&self->m_rpk, entries);
        if (mnuStockCheckFlag(self, self->m_haveItems[i]->m_uid, 0x1000000) == 1) {
            stockSprRgba(&self->m_rpk, i + 0x4D, 0x80, 0x80, 0x80, 0x28);
        } else {
            stockSprRgba(&self->m_rpk, i + 0x4D, 0x80, 0x80, 0x80, 0x80);
        }

        MnuRpk *rpk = &self->m_rpk;
        if (self->m_haveItems[i]->m_uid == 0xA00) {
            tracks = (MnuSpriteTrack *)mnuStockGetTracks((int)self, 0xB3B);
        } else {
            tracks = s_stockCountTracks;
        }
        entries[1].m_id = -1;
        entries[0].m_id = i + 0x59;
        entries[0].m_iconId = i + 0x61;
        stockEntPos(&entries[0], s_stockSlotIconPos[i].x + 0xA0, s_stockSlotIconPos[i].y + 0xF0, s_stockSlotIconPos[i].z);
        setStockSprite(&entries[0], tracks);
        mnuRpkInitSprites(rpk, entries);
        if (mnuStockCheckFlag(self, self->m_haveItems[i]->m_uid, 0x1000000) == 1) {
            stockSprRgba(rpk, i + 0x59, 0x80, 0x80, 0x80, 0x28);
        } else {
            stockSprRgba(rpk, i + 0x59, 0x80, 0x80, 0x80, 0x80);
        }

        stockSprColor(rpk, i + 0x59, &s_stockCountColor);
        if (unqCheckFlag(gamUnq(), self->m_haveItems[i]->m_uid, 0x20000) != 0) {
            stockSprNum(self, rpk, i, i + 0x59);
        } else if (self->m_haveItems[i]->m_uid == 0xA3E || self->m_haveItems[i]->m_uid == 0xA43) {
            stockSprNum(self, rpk, i, i + 0x59);
        }
    }

    if (self->m_stockItems[0]->m_uid == 0xA00) {
        tracks = (MnuSpriteTrack *)mnuStockGetTracks((int)self, 0xB3B);
    } else {
        tracks = (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[0]->m_uid);
    }
    entries[1].m_id = -1;
    entries[0].m_id = 0x22;
    if (self->m_haveItems[0]->m_uid == 0xA00) {
        entries[0].m_iconId = mnuStockGetIcon(self, 0xB3B);
    } else {
        entries[0].m_iconId = mnuStockGetIcon(self, self->m_stockItems[0]->m_uid);
    }
    stockEntPos(&entries[0], s_stockEquipIconPos[0].x, s_stockEquipIconPos[0].y, s_stockEquipIconPos[0].z);
    setStockSprite(&entries[0], tracks);
    MnuRpk *rpk = &self->m_rpk;
    mnuRpkInitSprites(rpk, entries);
    rpk->m_sprTbl[0x22].m_rgba[0] = 0x80;
    rpk->m_sprTbl[0x22].m_rgba[1] = 0x80;
    rpk->m_sprTbl[0x22].m_rgba[2] = 0x80;
    rpk->m_sprTbl[0x22].m_rgba[3] = 0x80;
}

extern "C" void mnuStockShowRowCount(MnuStock *, int, int, int);
extern "C" void mnuStockRefreshRows(MnuStock *self)
{
    int page = 1;
    int cursor = self->m_cursor[page];
    int index = 0;
    if (cursor == 0) {
        index = self->m_cursor[3];
    } else if (self->m_max[3] >= self->m_max[page]) {
        int *first = &self->m_cursor[3];
        index = *first - cursor;
        if (index < 0) {
            *first = cursor;
            index = 0;
        }
    }

    for (int i = 0; i < self->m_max[page]; i++) {
        if (i == 0) {
            mnuStockShowRowName(self, self->m_nameSprs[i], 0);
            mnuStockShowRowCount(self, self->m_nameSprs[i] + 9, 0, 0);
            index++;
        } else {
            mnuStockShowRowName(self, self->m_nameSprs[i], index);
            mnuStockShowRowCount(self, self->m_nameSprs[i] + 9, i, index);
            index++;
        }
    }

    mnuStockReadBag(self, -2);
}

extern "C" int mnuStockExchange(MnuStock *self, int bagIdx, int storeIdx) {
    int swapped = 0;
    GamItem *storeItem = self->m_stockItems[storeIdx];
    if (storeItem->m_uid == 0xA00) {
        GamItem *bagItem = self->m_haveItems[bagIdx];
        if (bagItem->m_uid != 0xA00) {
            GamItemStock old;
            old.m_item = *bagItem;
            gamStoreEntry(&g_gamMan, old);
            swapped = 1;
            gamClearItemAt(&g_gamMan, bagIdx);
        }
    } else {
        GamItemStock item;
        item.m_item = *storeItem;
        GamItem *bagItem = self->m_haveItems[bagIdx];
        if (bagItem->m_uid != 0xA00) {
            if (storeItem->m_uid != bagItem->m_uid) {
                GamItemStock old;
                old.m_item = *bagItem;
                gamStoreEntry(&g_gamMan, old);
                gamClearItemAt(&g_gamMan, bagIdx);
            }
        }
        swapped = 1;
        gamTakeFromStore(&g_gamMan, self->m_stockItems[storeIdx]->m_uid, 0);
        gamSetItemAt(&g_gamMan, bagIdx, item);
    }
    mnuStockReadStore(self, self->m_cursor[0]);
    mnuStockReadBag(self, self->m_cursor[2]);
    mnuStockRefreshRows(self);
    return swapped;
}

extern "C" int mnuStockFindSlot(MnuStock *self, int uid)
{
    if (uid == 0xA00) {
        return -1;
    }
    for (int i = 0; i < 12; i++) {
        if (uid == self->m_haveItems[i]->m_uid) {
            return i;
        }
    }
    return -1;
}

extern "C" int mnuStockCountItems()
{
    int offset = offsetof(GamMan, m_itemHave);
    int address = reinterpret_cast<int>(&g_gamMan) + offset;
    register GamItemHave *have PS2_REG("$2") = reinterpret_cast<GamItemHave *>(address);
    register int count PS2_REG("$6") = 0;
    GamItem *end = have->m_end;
    GamItem *it = have->m_begin;
    if (it != end) {
        do {
            if (it->m_uid != 0xA00) {
                count++;
            }
            it++;
        } while (it != end);
    }
    return count;
}

extern "C" void mnuStockRefresh(MnuStock *self, int skipRefresh)
{
    if (skipRefresh != 0) {
        return;
    }
    mnuStockReadBag(self, -1);
    self->m_equipIdx = mnuStockFindSlot(self, g_gamMan.m_pcEquipItem);
    self->m_findIdx = mnuStockFindSlot(self, g_gamMan.m_findTargetItem);
    return mnuStockReadStore(self, 0);
}

extern char s_stockCells[];
extern MnuRpkInitEnt s_stockInitEnts[];
extern MnuMotionTrack s_stockRowMotionTracks[];
extern "C" void mnuStockInitIcons(MnuStock *);
extern "C" void mnuStockInitSprites(MnuStock *self)
{
    MnuRpk *rpk = &self->m_rpk;
    rpk->m_tbl = s_stockCells;
    mnuRpkInitSprites(rpk, s_stockInitEnts);
    rpk->m_spareMin = 0x69;
    rpk->m_spareMax = 0x89;
    rpk->m_spareCur = 0x69;
    mnuStockInitIcons(self);
    stockSprIcon(rpk, 7, 0x12);
    stockSprIcon(rpk, 8, 0x13);
    stockSprIcon(rpk, 9, 0x14);
    stockSprIcon(rpk, 10, 0x15);
    stockSprIcon(rpk, 11, 0x16);
    stockSprIcon(rpk, 12, 0x17);
    stockSprIcon(rpk, 13, 0x18);
    stockSprIcon(rpk, 14, 0x19);
    stockSprIcon(rpk, 15, 0x1A);
    stockSprIcon(rpk, 16, 0x1B);
    stockSprIcon(rpk, 17, 0x1C);
    stockSprIcon(rpk, 18, 0x1D);
    stockSprIcon(rpk, 19, 0x1E);
    stockSprIcon(rpk, 20, 0x1F);
    stockSprIcon(rpk, 21, 0x20);
    stockSprIcon(rpk, 22, 0x21);
    stockSprIcon(rpk, 23, 0x22);
    stockSprIcon(rpk, 24, 0x23);
    stockSprIcon(rpk, 46, 0x2D);
    stockSprIcon(rpk, 47, 0x31);
    stockSprIcon(rpk, 48, 0x35);
    stockSprIcon(rpk, 49, 0x39);
    stockSprIcon(rpk, 50, 0x3D);
    stockSprIcon(rpk, 51, 0x41);
    stockSprIcon(rpk, 52, 0x45);
    self->m_nameSprs[0] = 0x7;
    self->m_nameSprs[1] = 0x8;
    self->m_nameSprs[2] = 0x9;
    self->m_nameSprs[3] = 0xA;
    self->m_nameSprs[4] = 0xB;
    self->m_nameSprs[5] = 0xC;
    self->m_nameSprs[6] = 0xD;
    self->m_nameSprs[7] = 0xE;
    self->m_nameSprs[8] = 0xF;
    self->m_countSprs[0] = 0x19;
    self->m_countSprs[1] = 0x1A;
    self->m_countSprs[2] = 0x1B;
    self->m_countSprs[3] = 0x1C;
    self->m_countSprs[4] = 0x1D;
    self->m_countSprs[5] = 0x1E;
    self->m_countSprs[6] = 0x1F;
    self->m_countSprs[7] = 0x20;
    self->m_countSprs[8] = 0x21;
    sprSetMotionTracks(rpk, 7, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 8, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 9, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0xA, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0xB, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0xC, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0xD, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0xE, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0xF, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x19, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x1A, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x1B, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x1C, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x1D, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x1E, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x1F, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x20, s_stockRowMotionTracks);
    sprSetMotionTracks(rpk, 0x21, s_stockRowMotionTracks);
    if (self->m_equipIdx != -1) {
        rpk->m_sprTbl[101].m_vis10 = 0;
        stockSprFrame(rpk, 0x65, 0);
        stockSprXyz(rpk, 0x65, s_stockSlotIconPos[self->m_equipIdx].x, s_stockSlotIconPos[self->m_equipIdx].y, s_stockSlotIconPos[self->m_equipIdx].z);
    }
    if (self->m_findIdx != -1) {
        rpk->m_sprTbl[102].m_vis10 = 0;
        stockSprFrame(rpk, 0x66, 0);
        stockSprXyz(rpk, 0x66, s_stockSlotIconPos[self->m_findIdx].x, s_stockSlotIconPos[self->m_findIdx].y, s_stockSlotIconPos[self->m_findIdx].z);
    }
    rpk->m_active = 1;
}

extern "C" void mnuStockScrollRows(MnuStock *self, int direction)
{
    int nameSpr7;
    int nameSpr2R;
    int nameSpr8;
    int nameSpr1R;
    register int nameSpr2 PS2_REG("$8");
    register int nameSpr7R PS2_REG("$8");
    register int nameSpr1 PS2_REG("$9");
    register int countSpr1 PS2_REG("$9");
    register int nameSpr8R PS2_REG("$9");
    register int countSpr8R PS2_REG("$9");
    MnuRpk *rpk;
    MnuRpk *shiftRpk;

    switch (direction) {
    case 0:
        rpk = &self->m_rpk;
        rpk->m_sprTbl[self->m_nameSprs[8]].m_basePos[1] = 0x1110;
        sprSetMotionNo(rpk, self->m_nameSprs[1], 9);
        sprSetMotionNo(rpk, self->m_nameSprs[2], 1);
        sprSetMotionNo(rpk, self->m_nameSprs[3], 2);
        sprSetMotionNo(rpk, self->m_nameSprs[4], 3);
        sprSetMotionNo(rpk, self->m_nameSprs[5], 4);
        sprSetMotionNo(rpk, self->m_nameSprs[6], 5);
        sprSetMotionNo(rpk, self->m_nameSprs[7], 6);
        sprSetMotionNo(rpk, self->m_nameSprs[8], 7);
        rpk->m_sprTbl[self->m_nameSprs[1]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[2]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[3]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[4]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[5]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[6]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[7]].m_mode = 5;
        rpk->m_sprTbl[self->m_nameSprs[8]].m_mode = 5;
        nameSpr2 = self->m_nameSprs[2];
        nameSpr1 = self->m_nameSprs[1];
        self->m_nameSprs[2] = self->m_nameSprs[3];
        self->m_nameSprs[3] = self->m_nameSprs[4];
        self->m_nameSprs[4] = self->m_nameSprs[5];
        self->m_nameSprs[1] = nameSpr2;
        nameSpr7 = self->m_nameSprs[7];
        self->m_nameSprs[5] = self->m_nameSprs[6];
        nameSpr8 = self->m_nameSprs[8];
        self->m_nameSprs[8] = nameSpr1;
        self->m_nameSprs[7] = nameSpr8;
        self->m_nameSprs[6] = nameSpr7;
        rpk->m_sprTbl[self->m_countSprs[8]].m_basePos[1] = 0x1110;
        sprSetMotionNo(rpk, self->m_countSprs[1], 9);
        sprSetMotionNo(rpk, self->m_countSprs[2], 1);
        sprSetMotionNo(rpk, self->m_countSprs[3], 2);
        sprSetMotionNo(rpk, self->m_countSprs[4], 3);
        sprSetMotionNo(rpk, self->m_countSprs[5], 4);
        sprSetMotionNo(rpk, self->m_countSprs[6], 5);
        sprSetMotionNo(rpk, self->m_countSprs[7], 6);
        sprSetMotionNo(rpk, self->m_countSprs[8], 7);
        rpk->m_sprTbl[self->m_countSprs[1]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[2]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[3]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[4]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[5]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[6]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[7]].m_mode = 5;
        rpk->m_sprTbl[self->m_countSprs[8]].m_mode = 5;
        countSpr1 = self->m_countSprs[1];
        self->m_countSprs[1] = self->m_countSprs[2];
        self->m_countSprs[2] = self->m_countSprs[3];
        self->m_countSprs[3] = self->m_countSprs[4];
        self->m_countSprs[4] = self->m_countSprs[5];
        self->m_countSprs[5] = self->m_countSprs[6];
        self->m_countSprs[6] = self->m_countSprs[7];
        self->m_countSprs[7] = self->m_countSprs[8];
        self->m_countSprs[8] = countSpr1;
        return;
    case 1:
        shiftRpk = &self->m_rpk;
        shiftRpk->m_sprTbl[self->m_nameSprs[8]].m_basePos[1] = 0x610;
        sprSetMotionNo(shiftRpk, self->m_nameSprs[1], 2);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[2], 3);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[3], 4);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[4], 5);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[5], 6);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[6], 7);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[7], 8);
        sprSetMotionNo(shiftRpk, self->m_nameSprs[8], 1);
        shiftRpk->m_sprTbl[self->m_nameSprs[1]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[2]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[3]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[4]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[5]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[6]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[7]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_nameSprs[8]].m_mode = 5;
        nameSpr7R = self->m_nameSprs[7];
        nameSpr8R = self->m_nameSprs[8];
        self->m_nameSprs[7] = self->m_nameSprs[6];
        self->m_nameSprs[6] = self->m_nameSprs[5];
        self->m_nameSprs[5] = self->m_nameSprs[4];
        self->m_nameSprs[8] = nameSpr7R;
        nameSpr2R = self->m_nameSprs[2];
        self->m_nameSprs[4] = self->m_nameSprs[3];
        nameSpr1R = self->m_nameSprs[1];
        self->m_nameSprs[1] = nameSpr8R;
        self->m_nameSprs[2] = nameSpr1R;
        self->m_nameSprs[3] = nameSpr2R;
        shiftRpk->m_sprTbl[self->m_countSprs[8]].m_basePos[1] = 0x610;
        sprSetMotionNo(shiftRpk, self->m_countSprs[1], 2);
        sprSetMotionNo(shiftRpk, self->m_countSprs[2], 3);
        sprSetMotionNo(shiftRpk, self->m_countSprs[3], 4);
        sprSetMotionNo(shiftRpk, self->m_countSprs[4], 5);
        sprSetMotionNo(shiftRpk, self->m_countSprs[5], 6);
        sprSetMotionNo(shiftRpk, self->m_countSprs[6], 7);
        sprSetMotionNo(shiftRpk, self->m_countSprs[7], 8);
        sprSetMotionNo(shiftRpk, self->m_countSprs[8], 1);
        shiftRpk->m_sprTbl[self->m_countSprs[1]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[2]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[3]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[4]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[5]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[6]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[7]].m_mode = 5;
        shiftRpk->m_sprTbl[self->m_countSprs[8]].m_mode = 5;
        countSpr8R = self->m_countSprs[8];
        self->m_countSprs[8] = self->m_countSprs[7];
        self->m_countSprs[7] = self->m_countSprs[6];
        self->m_countSprs[6] = self->m_countSprs[5];
        self->m_countSprs[5] = self->m_countSprs[4];
        self->m_countSprs[4] = self->m_countSprs[3];
        self->m_countSprs[3] = self->m_countSprs[2];
        self->m_countSprs[2] = self->m_countSprs[1];
        self->m_countSprs[1] = countSpr8R;
        break;
    }
}

extern "C" int mnuStockStepSprites(MnuStock *self, BedPad *pad)
{
    (void)pad;
    mnuRpkStep(&self->m_rpk);
    msgWinStepAll((MsgWin *)self->m_msgs);
    bool fadeReady = getFadeState(&self->m_magSys->m_scene) >= 5;
    if (fadeReady == 1) {
        int *flagsPtr = &g_magGameBits->m_flags;
        *flagsPtr |= 0x40000000;
    }
    if (self->m_timer < 0x7FFF) {
        self->m_timer++;
        if (self->m_timer == 0xA) {
            self->m_fadeFrames = 5;
        }
    }
    return 0;
}

// The stock menu's cursors and list sizes by index (row, have, list), its pad
// tests and its sprites by number.
static inline int &stockCursor(MnuStock *self, int slot) { return self->m_cursor[slot]; }
static inline int &stockAt(int *cursor, int slot) { return cursor[slot]; }
static inline int &stockMax(MnuStock *self, int slot) { return self->m_max[slot]; }
static inline unsigned int stockPadRepeat(const BedPad *pad) { return pad->m_repeat; }
static inline int stockPadOn(const BedPad *pad, int mask) { return pad->m_dpadRepeat & mask; }
static inline unsigned int stockPadHit(const BedPad *pad) { return pad->m_trigger; }

static inline void stockSprType(MnuRpk *rpk, int sprNo, int type) { rpk->m_sprTbl[sprNo].m_type = type; }
// Starts state 4 of a sprite's m_vis10, over some frames.
static inline void stockSprFadeOut(MnuRpk *rpk, int sprNo, int frames)
{
    rpk->m_sprTbl[sprNo].m_vis10 = 4;
    rpk->m_sprTbl[sprNo].m_time = frames;
}
static inline void stockSprPos(MnuRpk *rpk, int sprNo, const MnuFixedVec3 *pos)
{
    rpk->m_sprTbl[sprNo].m_basePos[0] = pos->x;
    rpk->m_sprTbl[sprNo].m_basePos[1] = pos->y;
    rpk->m_sprTbl[sprNo].m_basePos[2] = pos->z;
}
extern int g_sprDimWhiteRgba[];
extern int s_stockFadeClearWhiteRgba[], s_stockDimWhiteRgba[], s_stockOpaqueWhiteRgba[];
extern float s_stockSwapOutVel[], s_stockSwapOutAccel[], D_002A31E8[], D_002A31F8[];
extern char D_002F84C0[];               // "spr/sprman.h"
extern char D_002F84D0[];               // "m_objWorkIndexNo"
extern "C" void assertFailed(const char *, int, const char *);

// Keeps a sprite's colour in m_savedRgba, the start of its flashing.
static inline void stockSprSave(MnuRpk *rpk, int sprNo)
{
    *(MnuColor *)rpk->m_sprTbl[sprNo].m_savedRgba = *(MnuColor *)rpk->m_sprTbl[sprNo].m_rgba;
}

static inline int stockSpr(MnuStock *self, int sprNo) { return self->m_nameSprs[sprNo]; }
static inline void stockSprCopy(MnuRpk *rpk, int dst, int src)
{
    MnuSprElem *objSrc = &rpk->m_sprTbl[src];
    MnuSprElem *objDst = &rpk->m_sprTbl[dst];
    *objDst = *objSrc;
}

// The next of the spare sprites (m_spareMin..m_spareMax), round and round.
static inline int stockSpareSprite(MnuRpk *rpk)
{
    int sprNo = rpk->m_spareCur;
    if (rpk->m_spareMin < 0 && sprNo == 0) {
        assertFailed(D_002F84C0, 0x3DA, D_002F84D0);
    }
    if (rpk->m_spareMax <= rpk->m_spareCur) {
        rpk->m_spareCur = rpk->m_spareMin;
    } else {
        rpk->m_spareCur++;
    }
    return sprNo;
}

extern "C" int mnuStockRunKinds(MnuStock *self, BedPad *pad)
{
    int done = 0;
    int changed = 0;
#ifdef ROR_ENHANCE
    ror_keys_screen(ROR_SCREEN_LIST, 0);
#endif
    switch (self->m_subState) {
    case 3:
        break;
    case 0:
        stockCursor(self, 1) = 0;
        stockCursor(self, 3) = 0;
        for (int i = 0; i < 12; i++) {
            if (mnuStockCheckFlag(self, self->m_haveItems[i]->m_uid, 0x1000000) == 1) {
                sprFadeInWithTrack(&self->m_rpk, i + 0x4D, 0xA, 0x1E, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
                sprFadeInWithTrack(&self->m_rpk, i + 0x59, 0xA, 0x1E, 0, -1, g_sprClearWhiteRgba, g_sprDimWhiteRgba);
            } else {
                sprFadeInWithTrack(&self->m_rpk, i + 0x4D, 0xA, 0x1E, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
                sprFadeInWithTrack(&self->m_rpk, i + 0x59, 0xA, 0x1E, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
            }
        }
        if (self->m_equipIdx != -1) {
            sprFadeInWithTrack(&self->m_rpk, 0x65, 0xA, 0x1E, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        }
        if (self->m_findIdx != -1) {
            sprFadeInWithTrack(&self->m_rpk, 0x66, 0xA, 0x1E, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);
        }
        changed = 1;
        self->m_subState = 1;
        // fall through
    case 1: {
        MnuRpk *rpk = &self->m_rpk;
        stockSprRgba(rpk, 0x2E, 0x80, 0x80, 0x80, 0x28);
        stockSprRgba(rpk, 0x2F, 0x80, 0x80, 0x80, 0x28);
        stockSprRgba(rpk, 0x30, 0x80, 0x80, 0x80, 0x28);
        stockSprRgba(rpk, 0x31, 0x80, 0x80, 0x80, 0x28);
        stockSprRgba(rpk, 0x32, 0x80, 0x80, 0x80, 0x28);
        stockSprRgba(rpk, 0x33, 0x80, 0x80, 0x80, 0x28);
        stockSprRgba(rpk, 0x34, 0x80, 0x80, 0x80, 0x28);
        changed |= 2;
        mnuStockShowItemText(self, 0);
        self->m_subState = 3;
        break;
    }
    }

    int *cursor = self->m_cursor;
    int old = stockCursor(self, 0);
    if (stockPadOn(pad, 0x10)) {
        changed |= 3;
        if (old > 0) {
            sndPlaySe(&g_sndMan, 1);
            stockCursor(self, 0)--;
        } else {
            sndPlaySe(&g_sndMan, 3);
        }
    } else if (stockPadOn(pad, 0x40)) {
        changed |= 3;
        if (old < self->m_max[0] - 1) {
            sndPlaySe(&g_sndMan, 1);
            stockCursor(self, 0)++;
        } else {
            sndPlaySe(&g_sndMan, 3);
        }
    } else if ((stockPadOn(pad, 0x80)) || (stockPadOn(pad, 0x20))) {
        sndPlaySe(&g_sndMan, 3);
    } else if ((stockPadHit(pad) >> BEDPAD_BIT_CROSS) & 1) {
        self->m_subState = 0;
        self->m_panel = 1;
        changed |= 4;
        sndPlaySe(&g_sndMan, 4);
    } else if ((stockPadHit(pad) >> BEDPAD_BIT_CIRCLE) & 1) {
        done = 1;
        sndPlaySe(&g_sndMan, 2);
    }

    if (changed != 0 && (changed & 7) != 0) {
        if (changed & 1) {
            MnuRpk *rpk = &self->m_rpk;
            cursor[1] = 0;
            stockAt(cursor, 3) = 0;
            mnuStockReadStore(self, stockCursor(self, 0));
            mnuStockShowRowName(self, self->m_nameSprs[0], 0);
            mnuStockShowRowName(self, self->m_nameSprs[1], 1);
            mnuStockShowRowName(self, self->m_nameSprs[2], 2);
            mnuStockShowRowName(self, self->m_nameSprs[3], 3);
            mnuStockShowRowName(self, self->m_nameSprs[4], 4);
            mnuStockShowRowName(self, self->m_nameSprs[5], 5);
            mnuStockShowRowName(self, self->m_nameSprs[6], 6);
            mnuStockShowRowName(self, self->m_nameSprs[7], 7);
            mnuStockShowRowName(self, self->m_nameSprs[8], 8);
            mnuStockShowRowCount(self, self->m_nameSprs[0] + 9, 0, 0);
            mnuStockShowRowCount(self, self->m_nameSprs[1] + 9, 1, 1);
            mnuStockShowRowCount(self, self->m_nameSprs[2] + 9, 2, 2);
            mnuStockShowRowCount(self, self->m_nameSprs[3] + 9, 3, 3);
            mnuStockShowRowCount(self, self->m_nameSprs[4] + 9, 4, 4);
            mnuStockShowRowCount(self, self->m_nameSprs[5] + 9, 5, 5);
            mnuStockShowRowCount(self, self->m_nameSprs[6] + 9, 6, 6);
            mnuStockShowRowCount(self, self->m_nameSprs[7] + 9, 7, 7);
            mnuStockShowRowCount(self, self->m_nameSprs[8] + 9, 8, 8);
            stockSprRgba(rpk, self->m_nameSprs[0], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[1], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[2], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[3], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[4], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[5], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[6], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[7], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_nameSprs[8], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[0], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[1], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[2], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[3], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[4], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[5], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[6], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[7], 0x80, 0x80, 0x80, 0x28);
            stockSprRgba(rpk, self->m_countSprs[8], 0x80, 0x80, 0x80, 0x28);
            sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[stockAt(cursor, 3)]->m_uid));
            rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[stockAt(cursor, 3)]->m_uid);
            stockSprFrame(rpk, 0x22, 0);
        }
        if (changed & 2) {
            MnuRpk *rpk = &self->m_rpk;
            stockSprFrame(rpk, old + 0x2E, 0);
            stockSprRgba(rpk, old + 0x2E, 0x80, 0x80, 0x80, 0x28);
            sprSetTrackNo(rpk, stockCursor(self, 0) + 0x2E, 1);
            rpk->setSprVis0C(stockCursor(self, 0) + 0x2E, 1);
            stockSprRgba(rpk, stockCursor(self, 0) + 0x2E, 0x80, 0x80, 0x80, 0x80);
        }
        if (changed & 4) {
            MnuRpk *rpk = &self->m_rpk;
            sprSetTrackNo(rpk, stockCursor(self, 0) + 0x2E, 0);
            rpk->setSprVis0C(stockCursor(self, 0) + 0x2E, 1);
        }
    }
    return done;
}

extern "C" void mnuStockShowRowName(MnuStock *self, int sprNo, int rowIdx)
{
    char *str = 0;
    MnuRpk *rpk = &self->m_rpk;
    rpk->m_sprTbl[sprNo].m_color = &s_stockRowNameColor;
    if (rowIdx < self->m_listCount) {
        if (rowIdx == 0) {
            str = (char *)self->m_stockItems[0]->m_unq;
        } else {
            unqGetValue((GamUnqMan *)(gamUnq()), self->m_stockItems[rowIdx]->m_uid, 0xC, &str);
        }
        rpk->setText(sprNo, str);
    }
}

struct MnuNumText {
    char m_text[4];
};
extern MnuNumText g_stockRowCountText[];

extern "C" void mnuStockShowRowCount(MnuStock *self, int spr, int buf, int idx)
{
    if (idx >= self->m_listCount) {
        g_stockRowCountText[buf].m_text[0] = g_stockRowCountText[buf].m_text[1] = g_stockRowCountText[buf].m_text[2] = ' ';
        g_stockRowCountText[buf].m_text[3] = 0;
        stockSprText(&self->m_rpk, spr, g_stockRowCountText[buf].m_text);
        return;
    }
    if (idx != 0) {
        GamItem *item = self->m_stockItems[idx];
        int num = item->m_num;
        if (unqCheckFlag(gamUnq(), item->m_uid, 0x20000) == 0) {
            num = 0;
        }
        if (num >= 100) {
            num = 99;
        }
        int high = num / 100;
        int rem = num % 100;
        int tens = rem / 10;
        int ones = num % 10;
        g_stockRowCountText[buf].m_text[0] = 0;
        g_stockRowCountText[buf].m_text[1] = 0;
        g_stockRowCountText[buf].m_text[2] = 0;
        g_stockRowCountText[buf].m_text[3] = 0;
        if (high == 0) { // both arms alike, as in the original
            g_stockRowCountText[buf].m_text[0] = ' ';
        } else {
            g_stockRowCountText[buf].m_text[0] = ' ';
        }
        if (tens == 0) {
            if (high == 0) {
                g_stockRowCountText[buf].m_text[0] = ' ';
                if (ones == 0) {
                    g_stockRowCountText[buf].m_text[1] = ' ';
                } else {
                    g_stockRowCountText[buf].m_text[1] = ones + '0';
                }
            } else {
                g_stockRowCountText[buf].m_text[0] = '0';
            }
        } else {
            g_stockRowCountText[buf].m_text[0] = tens + '0';
            g_stockRowCountText[buf].m_text[1] = ones + '0';
        }
        stockSprText(&self->m_rpk, spr, g_stockRowCountText[buf].m_text);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84A8);

extern "C" char *mnuStockGetSmellName(MnuStock *arg0, int uid)
{
    unsigned short smellUid = uid;
    char *name = 0;
    GamUnqMan *base = gamUnq();
    (void)arg0;
    if (unqCheckFlag(base, smellUid, 4) != 0) {
        unqGetValue(base, smellUid, 0xC, &name);
    } else {
        name = s_stockHiddenSmellStr;
    }
    if (name == 0) {
        name = " ";
    }
    return name;
}

extern "C" void mnuStockCopyText(char *dst, char *src)
{
    char *start = dst;
    while (*src != 0 && (unsigned int)(dst - start) < 0x100) {
        char ch = *src;
        if (ch == '#') {
            *dst++ = *src;
            src++;
            if (*src++ == 'n') {
                *dst++ = '0';
            } else {
                *dst++ = *src;
            }
        } else {
            *dst++ = *src;
            src++;
        }
    }
}


static inline void stockItemText(int uid, int kind, void *text) { unqGetValue(gamUnq(), uid, kind, text); }
extern "C" void mnuStockShowItemText(MnuStock *self, GamItem *item)
{
    short smellId;
    char *text;
    char buf[256];
    MnuRpk *rpk = &self->m_rpk;

    rpk->m_sprTbl[0x3E].m_color = s_stockDescColor;
    rpk->m_sprTbl[0x3F].m_color = s_stockDescColor;
    rpk->m_sprTbl[0x40].m_color = s_stockDescColor;
    rpk->m_sprTbl[0x42].m_color = s_stockDescColor;
    if (item != 0) {
        if (item->m_uid != 0xA00) {
            unqGetValue(gamUnq(), item->m_uid, 0x25, &text);
            memset(buf, 0, 0x100);
            mnuStockCopyText(buf, text);
            textGetLine(rpk, (unsigned char *)buf, (unsigned char *)self->m_rpk.m_textBuf[0], 0);
            int one = 1;
            textGetLine(rpk, (unsigned char *)buf, (unsigned char *)self->m_rpk.m_textBuf[1], 1);
            textGetLine(rpk, (unsigned char *)buf, (unsigned char *)self->m_rpk.m_textBuf[2], 2);
            unqGetValue(gamUnq(), item->m_uid, 0x10, &smellId);
            if (self->m_flg2B == one) {
                if (smellId != 0xA00) {
                    text = mnuStockGetSmellName(self, smellId);
                    textGetLine(&self->m_rpk, (unsigned char *)text, (unsigned char *)self->m_rpk.m_textBuf[3], 0);
                } else {
                    textGetLine(&self->m_rpk, (unsigned char *)" ", (unsigned char *)self->m_rpk.m_textBuf[3], 0);
                }
                unqGetValue(gamUnq(), item->m_uid, 17, &smellId);
                if (smellId != 0xA00) {
                    text = mnuStockGetSmellName(self, smellId);
                    textGetLine(&self->m_rpk, (unsigned char *)text, (unsigned char *)self->m_rpk.m_textBuf[4], 0);
                } else {
                    textGetLine(&self->m_rpk, (unsigned char *)" ", (unsigned char *)self->m_rpk.m_textBuf[4], 0);
                }
                unqGetValue(gamUnq(), item->m_uid, 18, &smellId);
                if (smellId != 0xA00) {
                    text = mnuStockGetSmellName(self, smellId);
                    textGetLine(&self->m_rpk, (unsigned char *)text, (unsigned char *)self->m_rpk.m_textBuf[5], 0);
                } else {
                    textGetLine(&self->m_rpk, (unsigned char *)" ", (unsigned char *)self->m_rpk.m_textBuf[5], 0);
                }
            } else {
                textGetLine(rpk, (unsigned char *)" ", (unsigned char *)self->m_rpk.m_textBuf[3], 0);
                textGetLine(rpk, (unsigned char *)" ", (unsigned char *)self->m_rpk.m_textBuf[4], 0);
                textGetLine(rpk, (unsigned char *)" ", (unsigned char *)self->m_rpk.m_textBuf[5], 0);
            }
            stockSprText(&self->m_rpk, 0x3E, self->m_rpk.m_textBuf[3]);
            stockSprText(&self->m_rpk, 0x3F, self->m_rpk.m_textBuf[4]);
            stockSprText(&self->m_rpk, 0x40, self->m_rpk.m_textBuf[5]);
            unqGetValue(gamUnq(), item->m_uid, 0xC, &text);
            mnuRpkGetTextWidth(&self->m_rpk, text);
            stockSprText(&self->m_rpk, 0x42, text);
            stockSprFrame(&self->m_rpk, 0x43, 0);
            stockSprFrame(&self->m_rpk, 0x44, 0);
            stockSprFrame(&self->m_rpk, 0x45, 0);
            stockSprFrame(&self->m_rpk, 0x3E, 0);
            stockSprFrame(&self->m_rpk, 0x3F, 0);
            stockSprFrame(&self->m_rpk, 0x40, 0);
            stockSprFrame(&self->m_rpk, 0x42, 0);
        }
    }
}

extern "C" int mnuStockGetScrollBarY(int arg0, int curIdx, int maxIdx)
{
    int span;
    int posY;

    span = maxIdx - 1;
    posY = 0x69;
    if (span > 0) {
        posY = ((int) (curIdx * 0x89) / span) + 0x69;
    }
    return posY;
}


extern "C" int mnuStockRunList(MnuStock *self, BedPad *pad)
{
    int row = 1;
    int have = 2;
    int list = 3;
    int changed = 0;
    switch (self->m_subState) {
    case 3:
        break;
    case 0: {
        self->m_subState = 3;
        stockMax(self, row) = 8;
        stockMax(self, list) = self->m_listCount;
        for (int i = 0; i < 9; i++) {
            stockSprRgba(&self->m_rpk, self->m_nameSprs[i], 0x80, 0x80, 0x80, 0x28);
            stockSprType(&self->m_rpk, self->m_nameSprs[i], 0);
            stockSprRgba(&self->m_rpk, self->m_countSprs[i], 0x80, 0x80, 0x80, 0x28);
            stockSprType(&self->m_rpk, self->m_countSprs[i], 0);
        }
        stockSprSave(&self->m_rpk, self->m_nameSprs[stockCursor(self, row)]);
        sprSetColorFade(&self->m_rpk, self->m_nameSprs[stockCursor(self, row)], 0x100, 0xA, s_stockDimWhiteRgba, s_stockOpaqueWhiteRgba);
        stockSprSave(&self->m_rpk, self->m_countSprs[stockCursor(self, row)]);
        sprSetColorFade(&self->m_rpk, self->m_countSprs[stockCursor(self, row)], 0x100, 0xA, s_stockDimWhiteRgba, s_stockOpaqueWhiteRgba);
        changed = 1;
        stockSprFrame(&self->m_rpk, 0x22, 1);
        break;
    }
    case 4:
        stockSprFrame(&self->m_rpk, 0x22, 0);
        break;
    }

    int old = stockCursor(self, row);
    int *cursor = self->m_cursor;
    if (self->m_subState == 3) {
        if (stockPadOn(pad, 0x10)) {
            if (stockMax(self, row) < stockMax(self, list)) {
                if (stockCursor(self, list) > 0) {
                    sndPlaySe(&g_sndMan, 1);
                    changed |= 1;
                    if (stockCursor(self, row) == 0) {
                        mnuStockScrollRows(self, 1);
                        old = 1;
                        if (stockCursor(self, row) == 0) {
                            mnuStockShowRowName(self, self->m_nameSprs[0], 0);
                            mnuStockShowRowCount(self, self->m_nameSprs[stockCursor(self, row)] + 9, stockCursor(self, row), stockCursor(self, row));
                            mnuStockShowRowName(self, self->m_nameSprs[1], stockCursor(self, list));
                            mnuStockShowRowCount(self, self->m_nameSprs[1] + 9, 1, stockCursor(self, list));
                            stockCursor(self, list)--;
                        } else {
                            stockCursor(self, list)--;
                            mnuStockShowRowName(self, self->m_nameSprs[stockCursor(self, row)], stockCursor(self, list));
                            mnuStockShowRowCount(self, self->m_nameSprs[stockCursor(self, row)] + 9, stockCursor(self, row), stockCursor(self, list));
                        }
                    } else {
                        stockCursor(self, list)--;
                        stockCursor(self, row)--;
                    }
                    sprSetTrackNo(&self->m_rpk, 0x35, 1);
                } else {
                    sndPlaySe(&g_sndMan, 3);
                }
            } else if (stockCursor(self, list) > 0) {
                sndPlaySe(&g_sndMan, 1);
                changed |= 1;
                stockCursor(self, list)--;
                stockCursor(self, row)--;
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else if (stockPadOn(pad, 0x40)) {
            if (stockMax(self, row) < stockMax(self, list)) {
                if (stockCursor(self, list) < stockMax(self, list) - 1) {
                    sndPlaySe(&g_sndMan, 1);
                    changed |= 1;
                    stockCursor(self, list)++;
                    if (stockCursor(self, row) < stockMax(self, row) - 1) {
                        stockCursor(self, row)++;
                    } else {
                        mnuStockScrollRows(self, 0);
                        old = 6;
                        mnuStockShowRowName(self, self->m_nameSprs[stockCursor(self, row)], stockCursor(self, list));
                        mnuStockShowRowCount(self, self->m_nameSprs[stockCursor(self, row)] + 9, stockCursor(self, row), stockCursor(self, list));
                    }
                    sprSetTrackNo(&self->m_rpk, 0x36, 1);
                } else {
                    sndPlaySe(&g_sndMan, 3);
                }
            } else if (stockCursor(self, list) < stockMax(self, list) - 1) {
                sndPlaySe(&g_sndMan, 1);
                changed |= 1;
                stockCursor(self, list)++;
                stockCursor(self, row)++;
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else if (stockPadOn(pad, 0x80)) {
            sndPlaySe(&g_sndMan, 3);
        } else if (stockPadOn(pad, 0x20)) {
            sndPlaySe(&g_sndMan, 3);
        } else if ((stockPadRepeat(pad) >> BEDPAD_BIT_L1) & 1) {
            if (stockMax(self, row) < stockMax(self, list)) {
                sndPlaySe(&g_sndMan, 1);
                int top;
                if (stockCursor(self, list) < stockMax(self, row)) {
                    top = stockCursor(self, list) - stockCursor(self, row);
                } else if (stockCursor(self, row) == 0) {
                    top = stockCursor(self, list);
                } else {
                    top = stockCursor(self, list) - stockCursor(self, row) + 1;
                }
                if (top != 0) {
                    MnuRpk *rpk = &self->m_rpk;
                    sprSetTrackNo(rpk, 0x35, 1);
                    changed |= 1;
                    int next = top - stockMax(self, row) + 2;
                    if (next < 2) {
                        next = 0;
                    }
                    stockAt(cursor, list) = next;
                    old = stockAt(cursor, row);
                    stockAt(cursor, row) = 0;
                    for (int i = 0; i < stockMax(self, row); i++) {
                        stockSprRgba(rpk, self->m_nameSprs[i], 0x80, 0x80, 0x80, 0x28);
                        stockSprSave(rpk, self->m_nameSprs[i]);
                        stockSprRgba(rpk, self->m_countSprs[i], 0x80, 0x80, 0x80, 0x28);
                        stockSprSave(rpk, self->m_countSprs[i]);
                        if (i == 0) {
                            mnuStockShowRowName(self, stockSpr(self, i), stockAt(cursor, row));
                            mnuStockShowRowCount(self, stockSpr(self, i) + 9, i, stockAt(cursor, row));
                        } else {
                            mnuStockShowRowName(self, stockSpr(self, i), stockAt(cursor, list) + i);
                            mnuStockShowRowCount(self, stockSpr(self, i) + 9, i, stockAt(cursor, list) + i);
                        }
                    }
                }
            }
        } else if ((stockPadRepeat(pad) >> BEDPAD_BIT_R1) & 1) {
            if (stockMax(self, row) < stockMax(self, list)) {
                if (stockAt(cursor, list) + (stockMax(self, row) - stockAt(cursor, row)) < stockMax(self, list)) {
                    sndPlaySe(&g_sndMan, 1);
                    int top;
                    if (stockAt(cursor, list) < stockMax(self, row)) {
                        top = stockAt(cursor, list) + (stockMax(self, row) - stockAt(cursor, row));
                    } else {
                        top = stockAt(cursor, list) + (stockMax(self, row) - stockAt(cursor, row)) - 1;
                    }
                    if (top < stockMax(self, list)) {
                        MnuRpk *rpk = &self->m_rpk;
                        sprSetTrackNo(rpk, 0x36, 1);
                        changed |= 1;
                        int last = top + stockMax(self, row) - 2;
                        if (last >= stockMax(self, list)) {
                            top = stockMax(self, list) - stockMax(self, row) + 1;
                            last = stockMax(self, list) - 1;
                        }
                        stockAt(cursor, list) = top;
                        old = stockAt(cursor, row);
                        stockAt(cursor, row) = 0;
                        for (int i = 0; i < stockMax(self, row); i++) {
                            stockSprRgba(rpk, self->m_nameSprs[i], 0x80, 0x80, 0x80, 0x28);
                            stockSprSave(rpk, self->m_nameSprs[i]);
                            stockSprRgba(rpk, self->m_countSprs[i], 0x80, 0x80, 0x80, 0x28);
                            stockSprSave(rpk, self->m_countSprs[i]);
                            if (i == 0) {
                                mnuStockShowRowName(self, stockSpr(self, i), stockAt(cursor, row));
                                mnuStockShowRowCount(self, stockSpr(self, i) + 9, i, stockAt(cursor, row));
                            } else {
                                mnuStockShowRowName(self, stockSpr(self, i), stockAt(cursor, list) + i - 1);
                                mnuStockShowRowCount(self, stockSpr(self, i) + 9, i, stockAt(cursor, list) + i - 1);
                            }
                        }
                        stockCursor(self, list) = last;
                        stockCursor(self, row) = stockMax(self, row) - 1;
                    }
                }
            }
        } else if ((stockPadHit(pad) >> BEDPAD_BIT_TRIANGLE) & 1) {
            // nothing
        } else if ((stockPadHit(pad) >> BEDPAD_BIT_CROSS) & 1) {
            MnuRpk *rpk = &self->m_rpk;
            if (self->m_swapDir == 3) {
                self->m_panel = 2;
                self->m_swapDir = 1;
                self->m_subState = 0;
                stockSprType(rpk, self->m_nameSprs[stockAt(cursor, row)], 0);
                stockSprRgba(rpk, self->m_nameSprs[stockAt(cursor, row)], 0x80, 0x80, 0x80, 0x80);
                stockSprType(rpk, self->m_countSprs[stockAt(cursor, row)], 0);
                stockSprRgba(rpk, self->m_countSprs[stockAt(cursor, row)], 0x80, 0x80, 0x80, 0x80);
                stockSprFrame(rpk, 0x22, 0);
                sndPlaySe(&g_sndMan, 4);
            } else {
                changed |= 2;
                self->m_swapSpr = stockSpareSprite(rpk);
                stockSprCopy(rpk, self->m_swapSpr, 0x22);
                sprSetAccelMove(rpk, self->m_swapSpr, 5, s_stockSwapOutVel, s_stockSwapOutAccel);
                stockSprFadeOut(rpk, self->m_swapSpr, 5);
                sprSetColorFade(rpk, self->m_swapSpr, 2, 5, s_stockOpaqueWhiteRgba, s_stockFadeClearWhiteRgba);
                stockSprType(rpk, self->m_nameSprs[stockAt(cursor, row)], 0);
                stockSprRgba(rpk, self->m_nameSprs[stockAt(cursor, row)], 0x80, 0x80, 0x80, 0x28);
                stockSprType(rpk, self->m_countSprs[stockAt(cursor, row)], 0);
                stockSprRgba(rpk, self->m_countSprs[stockAt(cursor, row)], 0x80, 0x80, 0x80, 0x28);
                if (stockAt(cursor, row) == 0) {
                    mnuStockExchange(self, stockAt(cursor, have), 0);
                    sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[0]->m_uid));
                    rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[0]->m_uid);
                } else {
                    mnuStockExchange(self, stockAt(cursor, have), stockAt(cursor, list));
                    sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[stockAt(cursor, list)]->m_uid));
                    rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[stockAt(cursor, list)]->m_uid);
                }
                self->m_swapDir = 3;
                self->m_panel = 2;
                self->m_subState = 0;
                stockSprFrame(rpk, 0x22, 0);
                sndPlaySe(&g_sndMan, 4);
            }
        } else if ((stockPadHit(pad) >> BEDPAD_BIT_CIRCLE) & 1) {
            MnuRpk *rpk = &self->m_rpk;
            sndPlaySe(&g_sndMan, 2);
            self->m_panel = 0;
            self->m_subState = 1;
            stockSprType(rpk, self->m_nameSprs[stockAt(cursor, row)], 0);
            stockSprRgba(rpk, self->m_nameSprs[stockAt(cursor, row)], 0x80, 0x80, 0x80, 0x28);
            stockSprType(rpk, self->m_countSprs[stockAt(cursor, row)], 0);
            stockSprRgba(rpk, self->m_countSprs[stockAt(cursor, row)], 0x80, 0x80, 0x80, 0x28);
            stockSprFrame(rpk, 0x22, 0);
        }
    }

    if (changed != 0 && (changed & 3) != 0 && (changed & 1) != 0) {
        for (int i = 0; i < self->m_max[row]; i++) {
            stockSprRgba(&self->m_rpk, self->m_nameSprs[i], 0x80, 0x80, 0x80, 0x28);
            stockSprType(&self->m_rpk, self->m_nameSprs[old], 0);
            stockSprRgba(&self->m_rpk, self->m_countSprs[i], 0x80, 0x80, 0x80, 0x28);
            stockSprType(&self->m_rpk, self->m_countSprs[old], 0);
        }
        MnuRpk *rpk = &self->m_rpk;
        stockSprSave(rpk, self->m_nameSprs[stockCursor(self, row)]);
        sprSetColorFade(rpk, self->m_nameSprs[stockCursor(self, row)], 0x100, 0xA, s_stockOpaqueWhiteRgba, s_stockDimWhiteRgba);
        stockSprSave(rpk, self->m_countSprs[stockCursor(self, row)]);
        sprSetColorFade(rpk, self->m_countSprs[stockCursor(self, row)], 0x100, 0xA, s_stockOpaqueWhiteRgba, s_stockDimWhiteRgba);
        if (stockCursor(self, row) == 0) {
            mnuStockShowItemText(self, self->m_stockItems[0]);
            sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[stockCursor(self, row)]->m_uid));
            rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[stockCursor(self, row)]->m_uid);
        } else {
            mnuStockShowItemText(self, self->m_stockItems[stockCursor(self, list)]);
            sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[stockCursor(self, list)]->m_uid));
            rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[stockCursor(self, list)]->m_uid);
        }
        sprSetTrackNo(rpk, 0x22, 1);
        rpk->setSprVis0C(0x22, 1);
        rpk->setSprVis10(0x22, 1);
        int *cursor = self->m_cursor;
        stockSprXyz(rpk, 0x22, s_stockEquipIconPos[stockAt(cursor, row)].x, s_stockEquipIconPos[stockAt(cursor, row)].y, s_stockEquipIconPos[stockAt(cursor, row)].z);
        rpk->m_sprTbl[0x37].m_basePos[1] = mnuStockGetScrollBarY((int)self, stockAt(cursor, list), stockMax(self, list)) * 0x10;
        if (mnuStockCanScroll(self, 0) == 0) {
 if (stockIsNZ(rpk->m_sprTbl[0x35].m_vis10)) {sprFadeOut(rpk, 0x35, 0xA);}
 } else if (!stockIsNZ(rpk->m_sprTbl[0x35].m_vis10)) {sprFadeInWithTrack(rpk, 0x35, 0xA, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);}
        if (mnuStockCanScroll(self, 1) == 0) {
 if (stockIsNZ(stockSprVis(&self->m_rpk, 0x36))) {sprFadeOut(rpk, 0x36, 0xA);}
 } else if (!stockIsNZ(stockSprVis(&self->m_rpk, 0x36))) {sprFadeInWithTrack(rpk, 0x36, 0xA, 0xA, 0, -1, g_sprClearWhiteRgba, g_menuOpaqueWhiteRgba);}
    }
    return 0;
}

extern "C" void mnuStockSnapRow(MnuStock *self, int step)
{
    switch (step) {
    case 0:
        ((MnuStockCursor *)&self->m_cursor[2])->snapRowStart();
        break;
    case 1:
        ((MnuStockCursor *)&self->m_cursor[2])->snapRowEnd();
        break;
    }
}

extern "C" int mnuStockCheckFlag(MnuStock *self, int uid, int flagMask)
{
    register int active PS2_REG("$2") = 0;
    (void)self;
    if (uid != 0xA00) {
        active = unqCheckFlag(gamUnq(), (unsigned short)uid, flagMask);
    }
    return active;
}

extern "C" int mnuStockRunBag(MnuStock *self, BedPad *pad)
{
    int done = 0;
    int changed = 0;
    int row = 1;
    int have = 2;
    int list = 3;
    switch (self->m_subState) {
    case 3:
        break;
    case 0:
        self->m_subState = 3;
        self->m_max[2] = 0xC;
        sprSetColorFade(&self->m_rpk, 0x67, 0x100, 0xA, s_stockDimWhiteRgba, s_stockOpaqueWhiteRgba);
        changed = 1;
        break;
    case 4:
        if (self->m_swapTimer <= 0) {
            self->m_subState = 5;
        } else {
            self->m_swapTimer--;
        }
        break;
    case 5: {
        MnuRpk *rpk = &self->m_rpk;
        rpk->setSprVis10(self->m_nameSprs[stockCursor(self, row)], 1);
        sprSetColorFade(rpk, self->m_nameSprs[stockCursor(self, row)], 0x100, 0xA, s_stockDimWhiteRgba, s_stockOpaqueWhiteRgba);
        if (stockCursor(self, row) == 0) {
            mnuStockExchange(self, stockCursor(self, have), 0);
            sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[0]->m_uid));
            rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[0]->m_uid);
            sprFadeInWithTrack(rpk, 0x22, 1, 0xA, -1, -1, s_stockDimWhiteRgba, s_stockOpaqueWhiteRgba);
        } else {
            mnuStockExchange(self, stockCursor(self, have), stockCursor(self, list));
            sprSetTracks(rpk, 0x22, (MnuSpriteTrack *)mnuStockGetTracks((int)self, self->m_stockItems[stockCursor(self, list)]->m_uid));
            rpk->m_sprTbl[0x22].m_iconId = mnuStockGetIcon(self, self->m_stockItems[stockCursor(self, list)]->m_uid);
            sprFadeInWithTrack(rpk, 0x22, 1, 0xA, -1, -1, s_stockDimWhiteRgba, s_stockOpaqueWhiteRgba);
        }
        self->m_swapDir = 3;
        self->m_panel = 1;
        self->m_subState = 0;
        break;
    }
    }

    int *cursor = self->m_cursor;
    int old = stockCursor(self, have);
    if (self->m_subState == 3) {
        if (stockPadOn(pad, 0x10)) {
            sndPlaySe(&g_sndMan, 1);
            changed |= 1;
            if (stockCursor(self, have) >= 4) {
                stockCursor(self, have) -= 4;
            } else {
                stockCursor(self, have) = self->m_max[2] + stockCursor(self, have) - 4;
            }
        } else if (stockPadOn(pad, 0x40)) {
            sndPlaySe(&g_sndMan, 1);
            changed |= 1;
            if (stockCursor(self, have) < self->m_max[2] - 4) {
                stockCursor(self, have) += 4;
            } else {
                stockCursor(self, have) -= 8;
            }
        } else if (stockPadOn(pad, 0x80)) {
            sndPlaySe(&g_sndMan, 1);
            if ((stockCursor(self, have) & 3) == 0) {
                if (self->m_swapDir == 3) {
                    MnuRpk *rpk = &self->m_rpk;
                    self->m_subState = 0;
                    self->m_panel = 1;
                    changed |= 2;
                    sprSetTrackNo(rpk, stockCursor(self, have) + 0x4D, 0);
                    rpk->setSprVis10(0x67, 0);
                } else {
                    stockCursor(self, have) += 3;
                    changed |= 1;
                }
            } else {
                stockCursor(self, have)--;
                changed |= 1;
            }
        } else if (stockPadOn(pad, 0x20)) {
            sndPlaySe(&g_sndMan, 1);
            if (stockCursor(self, have) % 4 == 3) {
                if (self->m_swapDir == 3) {
                    MnuRpk *rpk = &self->m_rpk;
                    self->m_panel = 0;
                    self->m_subState = 1;
                    changed |= 2;
                    sprSetTrackNo(rpk, stockCursor(self, have) + 0x4D, 0);
                    rpk->setSprVis10(0x67, 0);
                } else {
                    stockCursor(self, have) -= 3;
                    changed |= 1;
                }
            } else {
                stockCursor(self, have)++;
                changed |= 1;
            }
        } else if ((stockPadHit(pad) >> BEDPAD_BIT_CROSS) & 1) {
            if (old == self->m_equipIdx || old == self->m_findIdx) {
                sndPlaySe(&g_sndMan, 3);
            } else if (self->m_stockItems[stockCursor(self, list)]->m_uid == 0xA00 && self->m_haveItems[old]->m_uid == 0xA00) {
                sndPlaySe(&g_sndMan, 3);
            } else if (mnuStockCheckFlag(self, self->m_haveItems[stockAt(cursor, 2)]->m_uid, 0x1000000) != 1) {
                if (self->m_swapDir == 3) {
                    self->m_panel = 1;
                    self->m_swapDir = 2;
                    self->m_subState = 0;
                } else {
                    MnuRpk *rpk = &self->m_rpk;
                    self->m_subState = 4;
                    self->m_swapTimer = 0xA;
                    self->m_swapSpr = stockSpareSprite(rpk);
                    stockSprCopy(rpk, self->m_swapSpr, 0x22);
                    rpk->setSprVis10(0x22, 0);
                    sprSetAccelMove(rpk, self->m_swapSpr, 5, s_stockSwapOutVel, s_stockSwapOutAccel);
                    sprFadeOut(rpk, self->m_swapSpr, 5);
                    self->m_swapSpr = stockSpareSprite(rpk);
                    stockSprCopy(rpk, self->m_swapSpr, stockAt(cursor, 2) + 0x4D);
                    rpk->setSprVis10(stockAt(cursor, 2) + 0x4D, 0);
                    sprSetAccelMove(rpk, self->m_swapSpr, 5, D_002A31E8, D_002A31F8);
                    sprFadeOut(rpk, self->m_swapSpr, 5);
                    sprFadeOut(rpk, stockAt(cursor, 2) + 0x59, 5);
                    sprFadeOut(rpk, self->m_nameSprs[stockAt(cursor, row)], 2);
                    sprSetColorFade(rpk, self->m_countSprs[stockAt(cursor, row)], 3, 2, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                    sprSetTrackNo(rpk, stockAt(cursor, 2) + 0x4D, 0);
                }
                sprSetColorFade(&self->m_rpk, 0x67, 3, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                sndPlaySe(&g_sndMan, 4);
            } else {
                sndPlaySe(&g_sndMan, 3);
            }
        } else if ((stockPadHit(pad) >> BEDPAD_BIT_CIRCLE) & 1) {
            if (self->m_swapDir == 3) {
                done = 1;
                sndPlaySe(&g_sndMan, 2);
            } else {
                MnuRpk *rpk = &self->m_rpk;
                self->m_swapDir = 3;
                self->m_panel = 1;
                self->m_subState = 0;
                sprSetColorFade(rpk, 0x67, 3, 0xA, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
                changed |= 2;
                sprSetTrackNo(rpk, stockCursor(self, have) + 0x4D, 0);
                sndPlaySe(&g_sndMan, 2);
            }
        }
    }

    if (changed != 0 && (changed & 1) != 0) {
        MnuRpk *rpk = &self->m_rpk;
        stockSprFrame(rpk, old + 0x4D, 0);
        int *cursor = self->m_cursor;
        if (stockCursor(self, have) != self->m_equipIdx && stockCursor(self, have) != self->m_findIdx) {
            sprSetTrackNo(rpk, stockCursor(self, have) + 0x4D, 1);
            rpk->setSprVis0C(stockCursor(self, have) + 0x4D, 1);
        }
        rpk->setSprVis10(0x67, 1);
        stockSprFrame(rpk, 0x67, 1);
        stockSprPos(rpk, 0x67, &s_stockSlotIconPos[stockAt(cursor, have)]);
        mnuStockShowItemText(self, self->m_haveItems[stockAt(cursor, have)]);
    }
    return done;
}

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84C0);

INCLUDE_RODATA("asm/nonmatchings/unk/MnuDiary", D_002F84D0);
