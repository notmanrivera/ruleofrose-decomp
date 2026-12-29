#include "msg/msgman.h"
#include "mag/magsystem.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamflags.h"
#include "spr/sprtexture.h"
#include "include_asm.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void sceneSetWindowFixedStep(MagScene *, int, int);
extern "C" void sceneSetWindowPropStep(MagScene *, int, int);
extern "C" void sceneSetWindowUseProp(MagScene *, int, int);
extern "C" int s2dMesSetOffset(S2dMes *, int, int, int);
extern "C" int s2dMesSetPos(S2dMes *, int, int, int);
extern "C" int s2dMesSetShown(S2dMes *, int, int);
extern "C" int s2dMesSetAnimated(S2dMes *, int, int);
extern "C" int s2dMesSetTrackNo(S2dMes *, int, int);
extern "C" int s2dMesFadeIn(S2dMes *, int, int);
extern "C" int s2dMesFadeOut(S2dMes *, int, int);
extern "C" int s2dMesResetColor(S2dMes *, int);
extern "C" int s2dMesClearFlag2(S2dMes *, int);
extern "C" long long strtol(const char *, int, int);
extern "C" int msgWinOpen(MsgWin *);
extern "C" int msgWinRun(MsgWin *);
extern "C" int msgGetLineWidth(MsgWin *, const char *);
extern "C" int msgCountLines(MsgWin *, const char *);
extern "C" void msgShowInlineIcon(MsgWin *, int);
extern "C" int atoi(const char *);

extern "C" int msgQueueGetRun(MsgQueue *queue);
extern "C" int msgQueueGetUsed(MsgQueue *self);
extern "C" int msgQueueGetFree(MsgQueue *self);
extern "C" void msgQueuePut(MsgQueue *self, const char *src, int len);
extern "C" char *msgQueueGetTop(MsgQueue *self);
extern "C" void msgQueueSkip(MsgQueue *self, int theN);
extern "C" int msgWinClear(MsgWin *self);
extern "C" int msgWinClose(MsgWin *self);
extern "C" int msgWinStep(MsgWin *self);
extern "C" char *msgGetItemName(MsgWin *self, int itemId);
extern "C" int msgStartsWith(MsgWin *self, const char *prefix, const char *str);
extern "C" int msgCountDigits(MsgWin *self, const char *theStr);
extern "C" int msgReadNumber(MsgWin *self, const char *theStr, int *theOut);
extern "C" int msgReadHex(MsgWin *self, const char *theStr, int *theOut);
extern "C" int msgReadDigits(MsgWin *self, const char *theStr, char *theOut);
extern "C" int msgFindCommand(MsgWin *self, char *str);
extern "C" char *msgGetCommandText(MsgWin *self, int theId) ASM_NOTHROW;
extern "C" int msgShowIconAtLine(MsgWin *self, const char *str, int *outLen, int lineIdx);
extern "C" int msgIsSingleByte(MsgWin *self, signed char ch);
extern "C" int msgIsLeadByte(MsgWin *self, signed char ch);
extern "C" void msgShowKeyIcon(MsgWin *self, int show);
extern "C" void msgPlaceKeyIcon(MsgWin *self);
extern "C" void msgShowNextIcon(MsgWin *win, int show);
extern "C" void msgPlaceNextIcon(MsgWin *self);
extern "C" void msgPlaceInlineIcon(MsgWin *self);
extern "C" void func_001856F4(MsgWin *self, int theA);
extern "C" void msgApplySteps(MsgWin *self);
extern "C" int msgGetLineX(MsgWin *self);
extern "C" int msgGetTopY(MsgWin *self, int lineH, int lineCount, unsigned int winH);
extern "C" int func_001857FC();
extern "C" int func_00185804();
extern "C" int msgCmdNewLine(MsgWin *self);
extern "C" int msgLenNewLine();
extern "C" int msgCmdNewPage(MsgWin *self);
extern "C" int msgLenNewPage();
extern "C" int msgCmdPace(MsgWin *self);
extern "C" int msgLenPace(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdPaceSkip(MsgWin *self);
extern "C" int msgLenPaceSkip(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdColor(MsgWin *self);
extern "C" int msgLenColor(MsgWin *self, unsigned char *str, int *outLen);
extern "C" int msgCmdCenter(MsgWin *self);
extern "C" int msgLenCenter(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdMiddle(MsgWin *self);
extern "C" int msgLenMiddle(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdTop(MsgWin *self);
extern "C" int msgLenTop(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdLeft(MsgWin *self);
extern "C" int msgLenLeft(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdItemName(MsgWin *self);
extern "C" int msgLenItemName(MsgWin *self, const unsigned char *theStr, int *theLen);
extern "C" int msgCmdWideDigits(MsgWin *self);
extern "C" int msgLenWideDigits(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdWait(MsgWin *self);
extern "C" int msgLenWait(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgLenTallLines(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdPenX(MsgWin *self);
extern "C" int msgLenPenX(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdPenY(MsgWin *self);
extern "C" int msgLenPenY(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgLenWindowX(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgLenWindowY(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdFixedStep(MsgWin *self);
extern "C" int msgLenFixedStep(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdPropStep(MsgWin *self);
extern "C" int msgLenPropStep(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdFadeIn(MsgWin *self);
extern "C" int msgLenFadeIn(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdFadeOut(MsgWin *self);
extern "C" int msgLenFadeOut(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdSkipNumber(MsgWin *self);
extern "C" int msgLenSkipNumber(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdFadeBar(MsgWin *self);
extern "C" int msgLenFadeBar(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdVoice(MsgWin *self);
extern "C" int msgLenVoice(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdStopVoice(MsgWin *self);
extern "C" int msgLenStopVoice(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdSpaceWidth(MsgWin *self);
extern "C" int msgLenSpaceWidth(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdLineHeight(MsgWin *self);
extern "C" int msgLenLineHeight(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdHasNumber(MsgWin *self);
extern "C" int msgLenHasNumber(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdHold(MsgWin *self);
extern "C" int msgLenHold();
extern "C" int msgCmdWaitKey(MsgWin *self);
extern "C" int msgLenWaitKey(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdNextIcon(MsgWin *self);
extern "C" int msgLenNextIcon(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdWaitKeyFoot(MsgWin *self);
extern "C" int msgLenWaitKeyFoot(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdInlineIcon(MsgWin *self);
extern "C" int msgLenInlineIcon(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgLenScroll(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdProportional(MsgWin *self);
extern "C" int msgLenProportional();
extern "C" int msgCmdFixed(MsgWin *self);
extern "C" int msgLenFixed();
extern "C" int msgCmdVariable(MsgWin *self);
extern "C" int msgLenVariable(MsgWin *self, const char *theStr, int *theLen);
extern "C" int func_001873FC();
extern "C" int func_00187404();
extern "C" int func_0018740C();
extern "C" int func_00187414();


extern MsgWin::Command s_msgBaseCommand;
extern MsgWin::Parser s_msgBaseParser;
extern MsgWin::Command s_msgCmdNewLine;
extern MsgWin::Parser s_msgLenNewLine;
extern MsgWin::Command s_msgCmdNewPage;
extern MsgWin::Parser s_msgLenNewPage;
extern MsgWin::Command s_msgCmdPace;
extern MsgWin::Parser s_msgLenPace;
extern MsgWin::Command s_msgCmdPaceSkip;
extern MsgWin::Parser s_msgLenPaceSkip;
extern MsgWin::Command s_msgCmdColor;
extern MsgWin::Parser s_msgLenColor;
extern MsgWin::Command s_msgCmdCenter;
extern MsgWin::Parser s_msgLenCenter;
extern MsgWin::Command s_msgCmdMiddle;
extern MsgWin::Parser s_msgLenMiddle;
extern MsgWin::Command s_msgCmdTop;
extern MsgWin::Parser s_msgLenTop;
extern MsgWin::Command s_msgCmdLeft;
extern MsgWin::Parser s_msgLenLeft;
extern MsgWin::Command s_msgCmdTallLines;
extern MsgWin::Parser s_msgLenTallLines;
extern MsgWin::Command s_msgCmdPenX;
extern MsgWin::Parser s_msgLenPenX;
extern MsgWin::Command s_msgCmdPenY;
extern MsgWin::Parser s_msgLenPenY;
extern MsgWin::Command s_msgCmdWindowX;
extern MsgWin::Parser s_msgLenWindowX;
extern MsgWin::Command s_msgCmdWindowY;
extern MsgWin::Parser s_msgLenWindowY;
extern MsgWin::Command s_msgCmdFixedStep;
extern MsgWin::Parser s_msgLenFixedStep;
extern MsgWin::Command s_msgCmdPropStep;
extern MsgWin::Parser s_msgLenPropStep;
extern MsgWin::Command s_msgCmdFadeIn;
extern MsgWin::Parser s_msgLenFadeIn;
extern MsgWin::Command s_msgCmdFadeOut;
extern MsgWin::Parser s_msgLenFadeOut;
extern MsgWin::Command s_msgCmdSkipNumber;
extern MsgWin::Parser s_msgLenSkipNumber;
extern MsgWin::Command s_msgCmdFadeBar;
extern MsgWin::Parser s_msgLenFadeBar;
extern MsgWin::Command s_msgCmdVoice;
extern MsgWin::Parser s_msgLenVoice;
extern MsgWin::Command s_msgCmdStopVoice;
extern MsgWin::Parser s_msgLenStopVoice;
extern MsgWin::Command s_msgCmdSpaceWidth;
extern MsgWin::Parser s_msgLenSpaceWidth;
extern MsgWin::Command s_msgCmdLineHeight;
extern MsgWin::Parser s_msgLenLineHeight;
extern MsgWin::Command s_msgCmdItemName;
extern MsgWin::Parser s_msgLenItemName;
extern MsgWin::Command s_msgCmdWideDigits;
extern MsgWin::Parser s_msgLenWideDigits;
extern MsgWin::Command s_msgCmdWait;
extern MsgWin::Parser s_msgLenWait;
extern MsgWin::Command s_msgCmdHasNumber;
extern MsgWin::Parser s_msgLenHasNumber;
extern MsgWin::Command s_msgCmdHold;
extern MsgWin::Parser s_msgLenHold;
extern MsgWin::Command s_msgCmdWaitKey;
extern MsgWin::Parser s_msgLenWaitKey;
extern MsgWin::Command s_msgCmdNextIcon;
extern MsgWin::Parser s_msgLenNextIcon;
extern MsgWin::Command s_msgCmdWaitKeyFoot;
extern MsgWin::Parser s_msgLenWaitKeyFoot;
extern MsgWin::Command s_msgCmdInlineIcon;
extern MsgWin::Parser s_msgLenInlineIcon;
extern MsgWin::Command s_msgCmdScroll;
extern MsgWin::Parser s_msgLenScroll;
extern MsgWin::Command s_msgCmdProportional;
extern MsgWin::Parser s_msgLenProportional;
extern MsgWin::Command s_msgCmdFixed;
extern MsgWin::Parser s_msgLenFixed;
extern MsgWin::Command s_msgCmdVariable;
extern MsgWin::Parser s_msgLenVariable;
extern MsgWin::Command D_002F71A0;
extern MsgWin::Parser D_002F71A8;
extern MsgWin::Command D_002F71B0;
extern MsgWin::Parser D_002F71B8;
#include "sdk/string.h"
#include "sdk/stdio.h"
struct SndMan;
extern "C" int sndGetStreamState(SndMan *, int);
extern "C" void sceneScrollPage(MagScene *, int, int);
extern "C" void msgDrawChar(MsgWin *, const char *, int *);
extern "C" void func_001856FC(MsgWin *);
extern "C" void assertFailed(const char *file, int line, const char *expr);
extern const char D_002F71C0[], D_002F71D0[];
static inline unsigned int padTriggerU(const BedPad *pad) { return pad->m_trigger; }
static inline int padTriggerI(const BedPad *pad) { return pad->m_trigger; }
static inline S2dMes *messageSprites(MagScene *scene) { return &scene->m_s2dMes; }
static inline void *uniqueObjects(GamMan *game) { return game->m_unq; }
static inline void *getGamSnd(GamMan *game) { return game->m_snd; }
static inline void msg6624_set(S2dMes *sub, int chan, int frames)
{
    s2dMesClearFlag2(sub, chan);
    s2dMesFadeIn(sub, chan, frames);
}
extern char *s_msgWideDigitGlyphs[];


extern const char D_002F7200[];
// A message reads script variable v as *(g_gamSysWork->m_var + v).

extern MsgNameEnt s_msgCommandTable[];
extern int g_msgLangMode;
extern char D_002F71F0[];
extern const char *g_msgSystemTextTable[];



extern "C" int msgQueueGetRun(MsgQueue *queue)
{
    int used = queue->m_used;
    int avail = queue->m_size - queue->m_pos;
    return used < avail ? used : avail;
}


extern "C" int msgQueueGetUsed(MsgQueue *self)
{
    return self->m_used;
}


extern "C" int msgQueueGetFree(MsgQueue *self)
{
    return self->m_size - msgQueueGetUsed(self);
}


extern "C" void msgQueuePut(MsgQueue *self, const char *src, int len)
{
    while (len > 0) {
        int chunk = self->m_size - self->m_wpos;
        if (len < chunk) {
            chunk = len;
        }
        if (chunk < 0) {
            chunk = 0;
        }
        len -= chunk;
        memcpy(self->m_buf + self->m_wpos, src, chunk);
        src += chunk;
        self->m_wpos = (self->m_wpos + chunk) % self->m_size;
        self->m_used += chunk;
    }
}

extern "C" char *msgQueueGetTop(MsgQueue *self)
{
    return self->m_buf + self->m_pos;
}


extern "C" void msgQueueSkip(MsgQueue *self, int theN)
{
    self->m_used -= theN;
    self->m_pos = (self->m_pos + theN) % self->m_size;
}


extern "C" const char *msgGetText(unsigned int theN)
{
    const char *text = 0;
    if (theN < 468) {
        text = g_msgSystemTextTable[theN];
    }
#ifdef ROR_ENHANCE
    text = ror_text(text);
#endif
    return text;
}


MsgWin::MsgWin()
{
    this->m_open = 0;
    this->m_str = 0;
    this->m_commands[0] = s_msgBaseCommand;
    this->m_parsers[0] = s_msgBaseParser;
    this->m_commands[1] = s_msgCmdNewLine;
    this->m_parsers[1] = s_msgLenNewLine;
    this->m_commands[2] = s_msgCmdNewPage;
    this->m_parsers[2] = s_msgLenNewPage;
    this->m_commands[3] = s_msgCmdPace;
    this->m_parsers[3] = s_msgLenPace;
    this->m_commands[4] = s_msgCmdPaceSkip;
    this->m_parsers[4] = s_msgLenPaceSkip;
    this->m_commands[5] = s_msgCmdColor;
    this->m_parsers[5] = s_msgLenColor;
    this->m_commands[6] = s_msgCmdCenter;
    this->m_parsers[6] = s_msgLenCenter;
    this->m_commands[7] = s_msgCmdMiddle;
    this->m_parsers[7] = s_msgLenMiddle;
    this->m_commands[8] = s_msgCmdTop;
    this->m_parsers[8] = s_msgLenTop;
    this->m_commands[9] = s_msgCmdLeft;
    this->m_parsers[9] = s_msgLenLeft;
    this->m_commands[10] = s_msgCmdTallLines;
    this->m_parsers[10] = s_msgLenTallLines;
    this->m_commands[11] = s_msgCmdPenX;
    this->m_parsers[11] = s_msgLenPenX;
    this->m_commands[12] = s_msgCmdPenY;
    this->m_parsers[12] = s_msgLenPenY;
    this->m_commands[13] = s_msgCmdWindowX;
    this->m_parsers[13] = s_msgLenWindowX;
    this->m_commands[14] = s_msgCmdWindowY;
    this->m_parsers[14] = s_msgLenWindowY;
    this->m_commands[15] = s_msgCmdFixedStep;
    this->m_parsers[15] = s_msgLenFixedStep;
    this->m_commands[16] = s_msgCmdPropStep;
    this->m_parsers[16] = s_msgLenPropStep;
    this->m_commands[17] = s_msgCmdFadeIn;
    this->m_parsers[17] = s_msgLenFadeIn;
    this->m_commands[18] = s_msgCmdFadeOut;
    this->m_parsers[18] = s_msgLenFadeOut;
    this->m_commands[19] = s_msgCmdSkipNumber;
    this->m_parsers[19] = s_msgLenSkipNumber;
    this->m_commands[20] = s_msgCmdFadeBar;
    this->m_parsers[20] = s_msgLenFadeBar;
    this->m_commands[21] = s_msgCmdVoice;
    this->m_parsers[21] = s_msgLenVoice;
    this->m_commands[22] = s_msgCmdStopVoice;
    this->m_parsers[22] = s_msgLenStopVoice;
    this->m_commands[23] = s_msgCmdSpaceWidth;
    this->m_parsers[23] = s_msgLenSpaceWidth;
    this->m_commands[24] = s_msgCmdLineHeight;
    this->m_parsers[24] = s_msgLenLineHeight;
    this->m_commands[25] = s_msgCmdItemName;
    this->m_parsers[25] = s_msgLenItemName;
    this->m_commands[26] = s_msgCmdWideDigits;
    this->m_parsers[26] = s_msgLenWideDigits;
    this->m_commands[27] = s_msgCmdWait;
    this->m_parsers[27] = s_msgLenWait;
    this->m_commands[28] = s_msgCmdHasNumber;
    this->m_parsers[28] = s_msgLenHasNumber;
    this->m_commands[29] = s_msgCmdHold;
    this->m_parsers[29] = s_msgLenHold;
    this->m_commands[30] = s_msgCmdWaitKey;
    this->m_parsers[30] = s_msgLenWaitKey;
    this->m_commands[31] = s_msgCmdNextIcon;
    this->m_parsers[31] = s_msgLenNextIcon;
    this->m_commands[32] = s_msgCmdWaitKeyFoot;
    this->m_parsers[32] = s_msgLenWaitKeyFoot;
    this->m_commands[33] = s_msgCmdInlineIcon;
    this->m_parsers[33] = s_msgLenInlineIcon;
    this->m_commands[34] = s_msgCmdScroll;
    this->m_parsers[34] = s_msgLenScroll;
    this->m_commands[35] = s_msgCmdProportional;
    this->m_parsers[35] = s_msgLenProportional;
    this->m_commands[36] = s_msgCmdFixed;
    this->m_parsers[36] = s_msgLenFixed;
    this->m_commands[37] = s_msgCmdVariable;
    this->m_parsers[37] = s_msgLenVariable;
    this->m_commands[38] = D_002F71A0;
    this->m_parsers[38] = D_002F71A8;
    this->m_commands[39] = D_002F71B0;
    this->m_parsers[39] = D_002F71B8;
    this->m_commands[40] = s_msgBaseCommand;
    this->m_parsers[40] = s_msgBaseParser;
    msgWinClear(this);
}

MsgWin::~MsgWin()
{
    msgWinClose(this);
}

extern "C" int msgWinClear(MsgWin *self)
{
    self->m_clearOnPage = 1;
    self->m_w = 0x9C;
    self->m_id = self->m_no = -1;
    self->m_held = 0;
    self->m_system = 0;
    self->m_str104 = 0;
    self->m_colorIdx = 0;
    self->m_flg = 0;
    self->m_unk24 = 0;
    self->m_hasGeom = 0;
    self->m_str = 0;
    return 0;
}

extern "C" int msgWinOpen(MsgWin *self)
{
    if (self->m_open == 1) {
        return -1;
    }
    self->m_clearOnPage = 1;
    self->m_open = 1;
    self->m_active = 0;
    self->m_alignCenter = 1;
    self->m_system = MagSystem::m_current_system;
    self->m_curX = 0;
    self->m_curY = 0;
    self->m_step = 0x14;
    self->m_pitch = 0x14;
    self->m_inlineX = 0;
    self->m_inlineY = 0;
    self->m_held = 0;
    self->m_propStep = 2;
    self->m_useProp = 1;
    self->m_str104 = 0;
    self->m_fixedStep = 0;
    self->m_colorIdx = 0;
    self->m_flg = 0;
    self->m_unk24 = 0;
    self->m_hasGeom = 0;
    self->m_w = 0x9C;
    self->m_idle = 1;
    self->m_id = -1;
    return 0;
}

extern "C" int msgWinClose(MsgWin *self)
{
    if (self->m_open == 0) {
        return -1;
    }

    self->m_no = -1;
    msgShowKeyIcon(self, 0);
    msgShowNextIcon(self, 0);
    msgShowInlineIcon(self, 0);
    func_001856F4(self, 0);
    self->m_system = 0;
    self->m_open = 0;
    if (self->m_id != -1) {
        sndStopStream(&g_sndMan, self->m_id);
        self->m_id = -1;
    }
    return 0;
}

extern "C" char *msgUtf8ToLatin1(char *, const char *);
// UTF-8 to Latin-1: two-byte sequences become one byte, anything else is dropped.
extern "C" char *msgUtf8ToLatin1(char *theOut, const char *theText)
{
    char work[16];
    int len = strlen(theText);
    int i = 0;
    int outIdx = 0;
    do {
        const unsigned char *src = (const unsigned char *)theText + i;
        int lead = src[0];
        int trail = src[1];
        int next = i + 1;
        if (lead < 0x80) {
            theOut[outIdx++] = lead;
            i = next;
        } else if (lead >= 0xC2 && lead < 0xE0) {
            if (next <= len) {
                if (trail >= 0x80 && trail < 0xC0) {
                    theOut[outIdx++] = ((lead & 3) << 6) | (trail & 0x3F);
                    i += 2;
                } else {
                    i = next;
                }
            } else {
                i = next;
            }
        } else {
            i = next;
        }
    } while (i < len);
    theOut[len] = 0;
    return theOut;
}

extern "C" void sceneGetWindowPos(MagScene *, int, int *, int *, int *);
extern "C" void sceneGetWindowSize(MagScene *, int, int *, int *);
extern "C" void sceneGetWindowTexRect(MagScene *, int, int *, int *, int *, int *);
extern "C" void sceneGetWindowCharH(MagScene *, int, int *);
extern "C" void assertFailed(const char *, int, const char *);
extern char g_msgLatinConvertBuf[];
extern const char D_002F71C0[];
extern const char D_002F71D0[];
extern "C" void msgWinSetText(MsgWin *self, int winNo, char *text, int arg3)
{
#ifdef ROR_ENHANCE
    text = (char *)ror_text(text);
#endif
    self->m_no = winNo;
    if ((g_msgLangMode ^ 3) != 0) {
        self->m_str = text;
    } else {
        msgUtf8ToLatin1(g_msgLatinConvertBuf, text);
        self->m_str = g_msgLatinConvertBuf;
    }
    if (self->m_str == 0) {
        assertFailed(D_002F71C0, 0x1FD, D_002F71D0);
    }
    self->m_pos = 0;
    self->m_active = 1;
    self->m_useProp = 1;
    sceneSetWindowUseProp(&self->m_system->m_scene, self->m_no, 1);
    self->m_fixedStep = 0;
    self->m_propStep = 2;
    msgApplySteps(self);
    self->m_waitCount = 0;
    self->m_id = -1;
    self->m_waitLen = 0;
    self->m_isWaiting = 0;
    self->m_paceCount = 0;
    self->m_paceLen = 0;
    self->m_isPaced = 0;
    self->m_skipPace = 0;
    self->m_canSkipPace = 0;
    self->m_fastPace = 0;
    self->m_unkB8 = 0;
    self->m_fastPaceLen = 0;
    self->m_held = 0;
    self->m_waitKey = 0;
    self->m_keyIconMode = 0;
    self->m_showKeyIcon = 0;
    self->m_keyIconTrack = 0;
    self->m_showNextIcon = 0;
    self->m_nextIconTrack = 0;
    self->m_showInlineIcon = 0;
    self->m_inlineIconTrack = 0;
    self->m_isScrolling = 0;
    self->m_scrollFrames = 0;
    self->m_scrollLines = 0;
    self->m_scrollSpeed = 0;
    self->m_scrollPos = 0;
    self->m_scrollDist = 0;
    self->m_scrollCount = 0;
    self->m_idle = 0;
    self->m_str104 = 0;
    if (self->m_hasGeom == 0) {
        sceneGetWindowPos(&self->m_system->m_scene, winNo, &self->m_x, &self->m_y, &self->m_z);
        self->m_baseX = self->m_x;
        self->m_top = self->m_y;
        self->m_baseZ = self->m_z;
        sceneGetWindowSize(&self->m_system->m_scene, winNo, &self->m_w, &self->m_h);
        sceneGetWindowTexRect(&self->m_system->m_scene, winNo, &self->m_texLeft, &self->m_texTop, &self->m_texRight, &self->m_texBottom);
        sceneGetWindowCharH(&self->m_system->m_scene, winNo, &self->m_pitch);
        self->m_hasGeom = 1;
    } else {
        self->m_x = self->m_baseX;
        self->m_y = self->m_top;
        self->m_z = self->m_baseZ;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, self->m_y, self->m_z);
    }
    self->m_colorIdx = 0;
}

extern "C" int msgWinStep(MsgWin *self)
{
    if (self->m_open == 0) {
        return -1;
    }
    if (self->m_active == 1) {
        msgWinRun(self);
    }
    return 0;
}

extern "C" char *msgGetItemName(MsgWin *self, int itemId)
{
    void *unq = uniqueObjects(&g_gamMan);
    int itemNamePtr = 0;
    unqGetValue((GamUnqMan *)unq, itemId & 0xFFFF, 0xC, &itemNamePtr);
    if (!itemNamePtr) {
        return D_002F71F0;
    }
    return (char *)itemNamePtr;
}

extern "C" char *msgReadItemName(MsgWin *self, char *text)
{
    int itemId;
    unsigned int cmd = msgFindCommand(self, text);
    if (cmd != 0x29) {
        int len = strlen(msgGetCommandText(self, cmd));
        if (cmd == 0x19) {
            msgReadNumber(self, text + len, &itemId);
            return msgGetItemName(self, itemId);
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3280);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3288);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3290);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F32B0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F32D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3308);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3330);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3348);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3370);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3378);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F33A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F33B8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F33C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F33D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F33E8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3430);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F34C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3528);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3530);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F35C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3630);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F36A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3708);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3730);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F37A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F37C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3830);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3868);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F38D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3930);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3938);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F39A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3A10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3A30);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3A50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3A90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3AD0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3B10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3B50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3B90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3BD0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3C10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3C50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3C98);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3CE0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3CF8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D20);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D38);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D68);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3D90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3DA0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3DB8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3DD0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3DE8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3DF8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3E10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3E18);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3E20);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3F48);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F3FF0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F40F0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4208);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F42D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4350);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F43D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4460);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4508);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F46C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4740);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4788);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4790);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4830);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F48A8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4900);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4990);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F49E0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4A80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4B48);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4B98);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4C20);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4CB0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4D28);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4D78);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4DB8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4E38);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4ED8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4F78);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F4FF0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5098);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F50D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5118);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F51B0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5258);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F52C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5318);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5370);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F53C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F53E0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5420);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5470);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F54C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5508);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5550);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F55C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5630);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F56A8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F56F8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5790);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5820);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5860);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5898);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F58C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5908);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5958);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5970);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5978);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F59C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5A18);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5A70);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5AC8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5B20);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5B80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5B90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5BA8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5BE0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5C30);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5C90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5D10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5D28);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5D98);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5DD8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5E38);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5E70);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5EE8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5F58);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F5FB8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6008);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6048);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6080);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F60D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F60E8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6130);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6168);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F61D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F61F0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6230);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6260);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6288);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F62C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6330);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6370);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6388);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F63D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6408);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6468);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6480);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F64A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F64C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F64F0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6558);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6598);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F65C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6610);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6640);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6678);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6710);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6748);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6780);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F67D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F68A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F68C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F68F8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6968);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F69C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F69D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6A08);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6A30);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6A60);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6A90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6AF8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6B60);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6B98);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6BB0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6C08);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6C38);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6C50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6C80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6CB0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6CE0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D18);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D40);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D60);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D70);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6D90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6DA0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6DB0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6DC0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6DD8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6DE8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E00);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E08);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E28);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E30);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E38);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E40);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E48);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E58);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E60);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E68);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E70);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E78);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E88);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6E98);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EA0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EA8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EB0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EB8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EC0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EC8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6ED0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6ED8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EE0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EE8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EF0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6EF8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F00);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F08);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F10);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F18);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F20);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F28);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F30);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F38);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgBaseCommand);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgBaseParser);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdNewLine);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenNewLine);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdNewPage);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenNewPage);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdPace);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenPace);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdPaceSkip);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenPaceSkip);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdColor);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenColor);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdCenter);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenCenter);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdMiddle);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenMiddle);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdTop);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenTop);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdLeft);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenLeft);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdTallLines);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenTallLines);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdPenX);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenPenX);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdPenY);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenPenY);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdWindowX);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenWindowX);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdWindowY);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenWindowY);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdFixedStep);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenFixedStep);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdPropStep);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenPropStep);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdFadeIn);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenFadeIn);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdFadeOut);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenFadeOut);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdSkipNumber);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenSkipNumber);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdFadeBar);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenFadeBar);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdVoice);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenVoice);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdStopVoice);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenStopVoice);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdSpaceWidth);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenSpaceWidth);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdLineHeight);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenLineHeight);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdItemName);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenItemName);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdWideDigits);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenWideDigits);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdWait);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenWait);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdHasNumber);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenHasNumber);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdHold);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenHold);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdWaitKey);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenWaitKey);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdNextIcon);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenNextIcon);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdWaitKeyFoot);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenWaitKeyFoot);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdInlineIcon);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenInlineIcon);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdScroll);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenScroll);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdProportional);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenProportional);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdFixed);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenFixed);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgCmdVariable);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", s_msgLenVariable);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71A8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71B0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71B8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71E0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71F0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7200);

extern "C" int msgExpand(MsgWin *self, MagMsgReq *req)
{
    int i = 0;
    int outPos = 0;
    int cnt = 0;
    int len;
    int varIdx;
    int digitsLen;
    char buf[16];

    memset(req->m_buf, 0, req->m_size);
    for (;;) {
        int cmd = msgFindCommand(self, (char *)req->m_source + i);
        if (cmd != 0x29) {
            len = strlen(msgGetCommandText(self, cmd));
            switch (cmd) {
            case 0x19: {
                char *itemStr;
                int copyLen;
                i += len;
                if (req->m_source[i] == 'g') {
                    i++;
                    digitsLen = msgReadNumber(self, req->m_source + i, &varIdx);
                    if (digitsLen <= 0) {
                        return i + 1;
                    }
                    varIdx = *(g_gamSysWork->m_var + varIdx);
                } else {
                    digitsLen = msgReadNumber(self, req->m_source + i, &varIdx);
                }
                if (digitsLen <= 0) {
                    return i + 1;
                }
                if (varIdx >= 0x10) {
                    return i + 1;
                }
                i += digitsLen;
                itemStr = msgGetItemName(self, req->m_param[varIdx]);
#ifdef ROR_ENHANCE
                itemStr = (char *)ror_text(itemStr);
#endif
                copyLen = strlen(itemStr) + 1;
                if (outPos + copyLen < req->m_size) {
                    strcpy(req->m_buf + outPos, itemStr);
                    outPos += strlen(itemStr);
                } else {
                    strncpy(req->m_buf + outPos, itemStr, req->m_size - outPos);
                    req->m_buf[req->m_size - 1] = 0;
                    outPos = req->m_size;
                }
                break;
            }
            case 0:
            case 0x28:
                req->m_buf[outPos++] = req->m_source[i++];
                if (outPos >= req->m_size) {
                    return 0;
                }
                req->m_buf[outPos] = req->m_source[i];
                return 0;
            case 0x1C: {
                int copyLen;
                i += len;
                if (req->m_source[i] == 'g') {
                    i++;
                    digitsLen = msgReadNumber(self, req->m_source + i, &varIdx);
                    if (digitsLen <= 0) {
                        return i + 1;
                    }
                    varIdx = *(g_gamSysWork->m_var + varIdx);
                } else {
                    digitsLen = msgReadNumber(self, req->m_source + i, &varIdx);
                }
                if (digitsLen <= 0) {
                    return i + 1;
                }
                if (varIdx >= 0x10) {
                    return i + 1;
                }
                i += digitsLen;
                sprintf(buf, D_002F7200, req->m_param[varIdx]);
                copyLen = strlen(buf) + 1;
                if (outPos + copyLen < req->m_size) {
                    strcpy(req->m_buf + outPos, buf);
                    outPos += strlen(buf);
                } else {
                    strncpy(req->m_buf + outPos, buf, req->m_size - outPos);
                    req->m_buf[req->m_size - 1] = 0;
                    outPos = req->m_size;
                }
                continue;
            }
            case 1:
                cnt++;
                i += len;
                req->m_buf[outPos++] = '\n';
                continue;
            case 6:
                i += len;
                req->m_buf[outPos++] = 0x11;
                continue;
            case 0x1E:
                i += 2;
                msgShowIconAtLine(self, req->m_source + i, &len, cnt);
                outPos += len;
                continue;
            default:
                req->m_buf[outPos++] = req->m_source[i++];
            }
        } else {
            req->m_buf[outPos++] = req->m_source[i++];
            if (outPos >= req->m_size) {
                return 0;
            }
            continue;
        }
        if (outPos >= req->m_size) {
            break;
        }
    }
    return 0;
}

extern "C" int msgStartsWith(MsgWin *self, const char *prefix, const char *str)
{
    int len = strlen(prefix);
    if (len == 0) {
        return (*str == 0) ? 0 : -1;
    }
    for (int i = 0; i < len; i++) {
        if (prefix[i] != str[i]) {
            return -1;
        }
    }
    return 0;
}

extern "C" int msgCountDigits(MsgWin *self, const char *theStr)
{
    const unsigned char *cursor = (const unsigned char *)theStr;
    int count = 0;
loop:
    if ((unsigned int)(cursor[count] - 0x30) < 10) {
        count++;
        goto loop;
    }
    return count;
}


extern "C" int msgReadNumber(MsgWin *self, const char *theStr, int *theOut)
{
    char buf[16];
    memset(buf, 0, sizeof(buf));
    int digitsLen = msgCountDigits(self, theStr);
    if (digitsLen == 0) return 0;
    {
        memcpy(buf, theStr, digitsLen < 16 ? digitsLen : 15);
        *theOut = atoi(buf);
    }
    return digitsLen;
}


extern "C" int msgReadHex(MsgWin *self, const char *theStr, int *theOut)
{
    char buf[16];
    memset(buf, 0, sizeof(buf));
    int digitsLen = msgCountDigits(self, theStr);
    if (digitsLen == 0) return 0;
    {
        memcpy(buf, theStr, digitsLen < 16 ? digitsLen : 15);
        *theOut = (int)strtol(buf, 0, 16);
    }
    return digitsLen;
}


extern "C" int msgReadDigits(MsgWin *self, const char *theStr, char *theOut)
{
    int digitsLen;

    memset(theOut, 0, 16);
    digitsLen = msgCountDigits(self, theStr);
    if (!digitsLen) {
        return digitsLen;
    }
    memcpy(theOut, theStr, digitsLen < 16 ? digitsLen : 15);
    return digitsLen;
}


extern "C" int msgFindCommand(MsgWin *self, char *str)
{
    if (*str == 0x1A) {
        *str = 0;
    }
    int i = 0;
    while (s_msgCommandTable[i].id != 0x29) {
        if (msgStartsWith(self, s_msgCommandTable[i].name, str) == 0) {
            return s_msgCommandTable[i].id;
        }
        i++;
    }
    return 0x29;
}

extern "C" char *msgGetCommandText(MsgWin *self, int theId)
{
    int i = 0;

    while (s_msgCommandTable[i].id != 0x29) {
        if (theId == s_msgCommandTable[i].id) {
            return s_msgCommandTable[i].name;
        }
        i++;
    }
    return s_msgCommandTable[i].name;
}

extern "C" int msgIsSingleByte(MsgWin *self, signed char ch)
{
    int byteVal = ch & 0xFF;
    unsigned int shifted = byteVal - 0x20;
    int isSingle;

    if (((*(int *)&g_msgLangMode) ^ 3) != 0) {
        isSingle = 1;
        if (shifted < 0x60U) {
            return 1;
        }
        if ((unsigned int)(byteVal - 0xA0) < 0x40U) {
            return 1;
        }
        goto block_5;
    }
    isSingle = 1;
    if (shifted >= 0xE0U) {
block_5:
        isSingle = 0;
    }
    return isSingle;
}

static inline int isWide(signed char chByte) { unsigned int byteVal = (unsigned char)chByte; if ((g_msgLangMode ^ 3) != 0) { if (byteVal - 0x80 < 0x20U) return 1; if (byteVal - 0xE0 < 0xBU) return 1; } return 0; }
static inline unsigned int uch(signed char chByte) { return (unsigned char)chByte; }
// Is this byte the first of a two-byte (Shift-JIS) character? Not in language 3.
extern "C" int msgIsLeadByte(MsgWin *self, signed char ch)
{
    int chByte = ch;
    int isLead;

    if ((g_msgLangMode ^ 3) != 0) {
        unsigned int byteVal = uch(chByte);
        if (byteVal - 0x80 < 0x20) {
            isLead = 1;
        } else {
            if (!(byteVal - 0xE0 < 0xB)) {
                return 0;
            }
            isLead = 1;
        }
    } else {
        isLead = 0;
    }
    return isLead;
}

// NON_MATCHING: 57/115 differ, 2 relocs differ (size 0x1CC, game 0x1D0), 25 edits

extern const char D_002F72B8[];
extern const char D_002F72C0[];
extern "C" void msgDrawChar(MsgWin *self, const char *str, int *outLen)
{
    char buf[3];
    memset(buf, 0, sizeof(buf));
    if (msgIsSingleByte(self, str[0]) == 1) {
        buf[0] = str[0];
        *outLen += 1;
    } else if (msgIsLeadByte(self, str[0]) == 1) {
        buf[0] = str[0];
        buf[1] = str[1];
        *outLen += 2;
    } else {
        *outLen += 1;
        self->m_curX += self->m_step;
        return;
    }

    const char *wideGlyph0 = D_002F72B8;
    const char *wideGlyph1 = D_002F72C0;
    if (buf[0] == wideGlyph0[0] && buf[1] == wideGlyph0[1]) {
        self->m_curX += 3;
    } else if (buf[0] == wideGlyph1[0] && buf[1] == wideGlyph1[1]) {
        self->m_curX += 4;
    }

    self->m_system->drawWindowText(self->m_no, self->m_curX, self->m_curY, (int)buf, self->m_colorIdx);
    int charWidth = sceneGetTextWidth(&self->m_system->m_scene, self->m_no, buf);
    const char *wideGlyph2 = D_002F72B8;
    const char *wideGlyph3 = D_002F72C0;
    if (buf[0] == wideGlyph2[0] && buf[1] == wideGlyph2[1]) {
        charWidth = 0x11;
    } else if (buf[0] == wideGlyph3[0] && buf[1] == wideGlyph3[1]) {
        charWidth = 8;
    }
    self->m_curX += charWidth;
}

extern "C" int msgWinRun(MsgWin *self)
{
    int cont = 1;
    if (self->m_open == 0) {
        for (;;) {
        }
    }
    if (self->m_id != -1) {
        int streamState = sndGetStreamState(&g_sndMan, self->m_id);
        if (streamState == -1) {
            self->m_id = streamState;
        }
    }
    if (self->m_idle == 1) {
        return 0;
    }
    if (self->m_str == 0) {
        assertFailed(D_002F71C0, 0x4B9, D_002F71D0);
    }
    MagSystemPad *pad = &self->m_system->m_pad_ref[0];
    if (self->m_held == 1) {
        return 0;
    }
    if (self->m_pos == 0) {
        self->m_clearOnPage = 0;
        msgCmdNewPage(self);
        func_001856F4(self, self->m_unk24);
        func_001856FC(self);
        self->m_clearOnPage = 1;
    }
    msgPlaceKeyIcon(self);
    msgPlaceNextIcon(self);
    msgPlaceInlineIcon(self);
    if (self->m_isWaiting == 1) {
        self->m_waitCount--;
        if (self->m_waitCount > 0) {
            return 0;
        }
        self->m_isWaiting = 0;
    }
    if (self->m_waitKey == 1) {
        if ((padTriggerU(pad->m_pad) >> BEDPAD_BIT_CROSS) & 1) {
            self->m_waitKey = 0;
            msgShowKeyIcon(self, 0);
            msgShowNextIcon(self, 0);
        }
        return 0;
    }
    if (self->m_isScrolling == 1) {
        int diff;
        cont = 0;
        if (self->m_scrollCount < self->m_scrollFrames) {
            self->m_scrollCount++;
            diff = (int)(self->m_scrollSpeed * (float)self->m_scrollCount - (float)self->m_scrollPos);
            self->m_scrollPos += diff;
        } else {
            self->m_isScrolling = 0;
            diff = self->m_scrollDist - self->m_scrollPos;
            self->m_scrollPos = self->m_scrollDist;
        }
        sceneScrollPage(&self->m_system->m_scene, self->m_no, -diff);
    }
    while (cont) {
        if (self->m_str104 == 0) {
            int cmd = msgFindCommand(self, self->m_str + self->m_pos);
            if (cmd != 0x29) {
                self->m_pos += strlen(msgGetCommandText(self, cmd));
                switch (cmd) {
                case 0:
                case 38:
                case 40:
                    self->m_no = -1;
                    self->m_idle = 1;
                    return 0;
                case 2:
                default:
                    if ((self->*self->m_commands[cmd])() != 0) {
                        cont = 0;
                    }
                    break;
                }
                msgPlaceKeyIcon(self);
                msgPlaceNextIcon(self);
                msgPlaceInlineIcon(self);
            } else {
                if (self->m_canSkipPace == 1 && ((padTriggerI(pad->m_pad) >> BEDPAD_BIT_CROSS) & 1)) {
                    self->m_skipPace = 1;
                }
                if (self->m_skipPace == 0 && self->m_isPaced == 1) {
                    self->m_paceCount--;
                    if (self->m_paceCount > 0) {
                        return 0;
                    }
                    self->m_paceCount = (self->m_fastPace == 1) ? self->m_fastPaceLen : self->m_paceLen;
                }
                msgDrawChar(self, self->m_str + self->m_pos, &self->m_pos);
                msgPlaceKeyIcon(self);
                msgPlaceNextIcon(self);
                msgPlaceInlineIcon(self);
            }
        } else {
            if (self->m_canSkipPace == 1 && ((padTriggerI(pad->m_pad) >> BEDPAD_BIT_CROSS) & 1)) {
                self->m_skipPace = 1;
            }
            if (self->m_skipPace == 0 && self->m_isPaced == 1) {
                self->m_paceCount--;
                if (self->m_paceCount > 0) {
                    return 0;
                }
                self->m_paceCount = (self->m_fastPace == 1) ? self->m_fastPaceLen : self->m_paceLen;
            }
            msgDrawChar(self, self->m_str104 + self->m_subPos, &self->m_subPos);
            if (self->m_str104[self->m_subPos] == 0) {
                self->m_str104 = 0;
                self->m_subPos = 0;
            }
            msgPlaceKeyIcon(self);
            msgPlaceNextIcon(self);
            msgPlaceInlineIcon(self);
        }
    }
    return 0;
}

extern "C" int msgGetLineWidth(MsgWin *self, const char *theStr)
{
    const char *str = 0;
    int len = 0;
    int width = 0;
    int cont = 1;
    self->m_str108 = 0;

    str = theStr;
    do {
        if (self->m_str108 == 0) {
            int cmd = msgFindCommand(self, (char *)str);
            if (cmd != 0x29) {
                str += strlen(msgGetCommandText(self, cmd));
                switch (cmd) {
                case 0:
                case 1:
                case 2:
                case 38:
                case 40:
                    return width;
                default:
                    len = 0;
                    if ((self->*self->m_parsers[cmd])(str, &len) != 0) {
                        cont = 0;
                    }
                    str += len;
                    break;
                }
            } else {
                char buf[3];
                if (*str < 0) {
                    buf[0] = str[0];
                    buf[1] = str[1];
                    buf[2] = 0;
                    str += 2;
                } else {
                    buf[0] = str[0];
                    buf[1] = 0;
                    str += 1;
                }
                width += sceneGetTextWidth(&self->m_system->m_scene, self->m_no, buf);
            }
        } else {
            width += sceneGetTextWidth(&self->m_system->m_scene, self->m_no, self->m_str108);
            self->m_str108 = 0;
        }
    } while (cont);

    return width;
}

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F72B8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F72C0);

extern "C" int msgCountLines(MsgWin *self, const char *str)
{
    int len = 0;
    int lines = 0;
    int cont = 1;
    self->m_str108 = 0;

    do {
        if (self->m_str108 == 0) {
            unsigned int cmd = msgFindCommand(self, (char *)str);
            if (cmd != 0x29) {
                str += strlen(msgGetCommandText(self, cmd));
                switch (cmd) {
                case 0:
                case 2:
                case 38:
                case 40:
                    return lines + 1;
                case 1:
                    lines++;
                default:
                    len = 0;
                    if ((self->*self->m_parsers[cmd])(str, &len) != 0) {
                        cont = 0;
                    }
                    str += len;
                    break;
                }
            } else {
                str = (*str < 0) ? (str + 2) : (str + 1);
            }
        } else {
            self->m_str108 = 0;
        }
    } while (cont);

    return lines;
}

extern "C" void msgShowKeyIcon(MsgWin *self, int show)
{
    if (show == 1) {
        self->m_showKeyIcon = show;
        S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
        S2dMes *mes = s2d;
        int track = self->m_keyIconTrack;
        s2dMesClearFlag2(mes, 0);
        s2dMesResetColor(mes, 0);
        s2dMesSetShown(mes, 0, 1);
        s2dMesSetAnimated(mes, 0, 1);
        s2dMesSetTrackNo(mes, 0, (track <= 0) ? 0 : (track - 1));
    } else {
        self->m_showKeyIcon = 0;
        S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
        S2dMes *mes = s2d;
        s2dMesSetShown(mes, 0, 0);
        s2dMesSetAnimated(mes, 0, 0);
    }
}

extern "C" void msgPlaceKeyIcon(MsgWin *self)
{
    if (self->m_showKeyIcon == 1) {
        S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
        S2dMes *sub = s2d;
        s2dMesSetOffset(sub, 0, self->m_x * 0x10, self->m_y * 0x10);
        s2dMesSetPos(sub, 0, self->m_curX * 0x10, self->m_curY * 0x10);
    }
}

extern "C" void msgShowNextIcon(MsgWin *win, int show)
{
    MsgWin *self = win;
    if (show == 1) {
        self->m_showNextIcon = show;
        S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
        S2dMes *mes = s2d;
        int track = self->m_nextIconTrack;
        s2dMesClearFlag2(mes, 2);
        s2dMesResetColor(mes, 2);
        s2dMesSetShown(mes, 2, 1);
        s2dMesSetAnimated(mes, 2, 1);
        s2dMesSetTrackNo(mes, 2, (track <= 0) ? 0 : (track - 1));
    } else {
        self->m_showNextIcon = 0;
        S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
        S2dMes *mes = s2d;
        s2dMesSetShown(mes, 2, 0);
        s2dMesSetAnimated(mes, 2, 0);
    }
}

extern "C" void msgPlaceNextIcon(MsgWin *self)
{
    if (self->m_showNextIcon == 1) {
        if (self->m_keyIconMode == 2) {
            S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
            S2dMes *sub = s2d;
            s2dMesSetOffset(sub, 2, self->m_baseX * 0x10, self->m_top * 0x10);
            int iconX = (self->m_w >> 1) - 0xC;
            s2dMesSetPos(sub, 2, iconX * 0x10, 0xBA0);
        } else {
            S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
            S2dMes *sub = s2d;
            s2dMesSetOffset(sub, 2, self->m_x * 0x10, self->m_y * 0x10);
            s2dMesSetPos(sub, 2, self->m_curX * 0x10, self->m_curY * 0x10);
        }
    }
}

extern "C" void msgShowInlineIcon(MsgWin *self, int show)
{
    if (show == 1) {
        // Inferred: an empty statement of this shape (a compiled-out macro). Its loop
        // note keeps the 1 compared above apart from the channel number below.
        do {
        } while (0);
        S2dMes *mes = messageSprites(&g_magSystem.m_scene);
        self->m_showInlineIcon = 1;
        int track = self->m_inlineIconTrack;
        s2dMesClearFlag2(mes, 1);
        s2dMesResetColor(mes, 1);
        s2dMesSetShown(mes, 1, 1);
        s2dMesSetAnimated(mes, 1, 1);
        s2dMesSetTrackNo(mes, 1, (track <= 0) ? 0 : (track - 1));
    } else {
        S2dMes *mes = messageSprites(&g_magSystem.m_scene);
        self->m_showInlineIcon = 0;
        s2dMesSetShown(mes, 1, 0);
        s2dMesSetAnimated(mes, 1, 0);
    }
}

extern "C" void msgPlaceInlineIcon(MsgWin *self)
{
    if (self->m_showInlineIcon == 1) {
        S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
        S2dMes *sub = s2d;
        s2dMesSetOffset(sub, 1, self->m_x * 0x10, self->m_y * 0x10);
        s2dMesSetPos(sub, 1, self->m_inlineX * 0x10, self->m_inlineY * 0x10);
    }
}

extern "C" void func_001856F4(MsgWin *self, int theA)
{
    self->m_unk24 = theA;
}


extern "C" void func_001856FC(MsgWin *self) {
}

extern "C" void msgApplySteps(MsgWin *self)
{
    if (self->m_system) {
        sceneSetWindowFixedStep(&self->m_system->m_scene, self->m_no, self->m_fixedStep);
        sceneSetWindowPropStep(&self->m_system->m_scene, self->m_no, self->m_propStep);
    }
}


extern "C" int msgGetLineX(MsgWin *self)
{
    int alignCenter;
    int lineX = 0;

    msgApplySteps(self);
    alignCenter = self->m_alignCenter;
    if (alignCenter != 0) {
        if (alignCenter == 1) {
            lineX = ((self->m_texRight - self->m_texLeft) >> 1) -
                     (msgGetLineWidth(self, self->m_str + self->m_pos) >> 1);
        }
    }
    return lineX;
}

extern "C" int msgGetTopY(MsgWin *self, int lineH, int lineCount, unsigned int winH)
{
    int topY;

    topY = ((int) ((winH >> 0x1F) + winH) >> 1) - ((int) (lineH * lineCount) / 2);
    return ((self->m_pitch ^ 0x26) != 0) ? topY : (topY + 0xA);
}

extern "C" int func_001857FC()
{
    return 0;
}


extern "C" int func_00185804()
{
    return 0;
}


extern "C" int msgCmdNewLine(MsgWin *self)
{
    self->m_curX = msgGetLineX(self);
    self->m_curY = (int) (self->m_curY + self->m_pitch);
    return 0;
}


extern "C" int msgLenNewLine()
{
    return 0;
}


extern "C" int msgCmdNewPage(MsgWin *self)
{
    int winY;
    int lineCount;
    int baseTop;

    if (self->m_clearOnPage == 1) {
        sceneClearPage(&self->m_system->m_scene, self->m_no);
    }
    self->m_curX = msgGetLineX(self);
    self->m_curY = 0;
    self->m_fastPace = 0;
    self->m_skipPace = 0;
    self->m_canSkipPace = 0;
    if (self->m_flg == 1) {
        lineCount = msgCountLines(self, self->m_str + self->m_pos);
        self->m_unk80 = lineCount;
        winY = self->m_top + msgGetTopY(self, self->m_pitch, lineCount, self->m_h);
        self->m_y = winY;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, winY, self->m_z);
    } else {
        baseTop = self->m_top;
        self->m_y = baseTop;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, baseTop, self->m_z);
    }
    return 1;
}

extern "C" int msgLenNewPage()
{
    return 0;
}


extern "C" int msgCmdPace(MsgWin *self)
{
    int parsedVal;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &parsedVal);
    int paceVal;

    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    paceVal = parsedVal;
    if (paceVal == 0) {
        self->m_isPaced = 0;
    } else {
        self->m_isPaced = 1;
    }
    self->m_paceLen = paceVal;
    self->m_paceCount = paceVal;
    return 0;
}

extern "C" int msgLenPace(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdPaceSkip(MsgWin *self)
{
    int parsedVal;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &parsedVal);
    int paceVal;

    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    paceVal = parsedVal;
    if (paceVal == 0) {
        self->m_isPaced = 0;
        self->m_canSkipPace = 0;
    } else {
        self->m_isPaced = 1;
        self->m_canSkipPace = 1;
    }
    self->m_paceLen = paceVal;
    self->m_paceCount = paceVal;
    return 0;
}

extern "C" int msgLenPaceSkip(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdColor(MsgWin *self)
{
    int colorVal;
    if (self->m_str[self->m_pos] == 'g') {
        self->m_pos++;
        int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &colorVal);
        self->m_pos += digitsLen;
        if (digitsLen <= 0) {
            return 0;
        }
        colorVal = *(g_gamSysWork->m_var + colorVal);
    } else {
        int digitsLen = msgReadHex(self, self->m_str + self->m_pos, &colorVal);
        self->m_pos += digitsLen;
        if (digitsLen <= 0) {
            return 0;
        }
    }
    self->m_colorIdx = colorVal;
    return 0;
}

extern "C" int msgLenColor(MsgWin *self, unsigned char *str, int *outLen)
{
    int colorVal;

    if (*str == 0x67) {
        int prefixLen = 1;
        *outLen = prefixLen;
        *outLen += msgReadNumber(self, (const char *)(str + prefixLen), &colorVal);
    } else {
        *outLen = msgReadHex(self, (const char *)str, &colorVal);
    }
    return 0;
}

extern "C" int msgCmdCenter(MsgWin *self)
{
    self->m_alignCenter = 1;
    self->m_curX = msgGetLineX(self);
    func_001856FC(self);
    return 0;
}


extern "C" int msgLenCenter(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdMiddle(MsgWin *self)
{
    int winY;
    int lineCount;

    self->m_flg = 1;
    lineCount = msgCountLines(self, self->m_str + self->m_pos);
    self->m_unk80 = lineCount;
    winY = self->m_top + msgGetTopY(self, self->m_pitch, lineCount, self->m_h);
    self->m_y = winY;
    sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, winY, self->m_z);
    return 0;
}

extern "C" int msgLenMiddle(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdTop(MsgWin *self)
{
    int baseTop;

    self->m_flg = 0;
    baseTop = self->m_top;
    self->m_y = baseTop;
    sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, baseTop, self->m_z);
    return 0;
}

extern "C" int msgLenTop(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdLeft(MsgWin *self)
{
    self->m_alignCenter = 0;
    self->m_curX = msgGetLineX(self);
    func_001856FC(self);
    return 0;
}


extern "C" int msgLenLeft(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdItemName(MsgWin *self)
{
    int itemIdx;
    if (self->m_str[self->m_pos] == 'g') {
        self->m_pos++;
        int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &itemIdx);
        self->m_pos += digitsLen;
        if (digitsLen <= 0) {
            return 0;
        }
        itemIdx = *(g_gamSysWork->m_var + itemIdx);
    } else {
        int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &itemIdx);
        self->m_pos += digitsLen;
        if (digitsLen <= 0) {
            return 0;
        }
    }
    char *itemStr = msgGetItemName(self, itemIdx);
    self->m_subPos = 0;
    self->m_str104 = itemStr;
    return 0;
}

extern "C" int msgLenItemName(MsgWin *self, const unsigned char *theStr, int *theLen)
{
    int itemIdx;
    int digitsLen;
    if (*theStr == 'g') {
        *theLen = 1;
        digitsLen = msgReadNumber(self, (const char *)(theStr + *theLen), &itemIdx);
        *theLen += digitsLen;
        if (digitsLen <= 0) {
            return 0;
        }
        itemIdx = *(g_gamSysWork->m_var + itemIdx);
    } else {
        digitsLen = msgReadNumber(self, (const char *)theStr, &itemIdx);
        *theLen = digitsLen;
        if (digitsLen <= 0) {
            return 0;
        }
    }
    char *itemStr = msgGetItemName(self, itemIdx);
    self->m_unk100 = 0;
    self->m_str108 = itemStr;
    return 0;
}

extern "C" int msgCmdWideDigits(MsgWin *self)
{
    char buf[32];
    memset(self->m_str104, 0, 0x20);
    int digitsLen = msgReadDigits(self, self->m_str + self->m_pos, buf);
    if (digitsLen < 0) {
        return 0;
    }
    self->m_pos += digitsLen;
    for (int i = 0; i < digitsLen; i++) {
        self->m_buf10C[i * 2] = s_msgWideDigitGlyphs[buf[i]][0];
        self->m_buf10C[i * 2 + 1] = s_msgWideDigitGlyphs[buf[i]][1];
    }
    self->m_subPos = 0;
    self->m_str104 = self->m_buf10C;
    return 0;
}

extern "C" int msgLenWideDigits(MsgWin *self, const char *theStr, int *theLen)
{
    char buf[32];
    int digitsLen = msgReadDigits(self, theStr, buf);
    if (digitsLen < 0) {
        return 0;
    }
    *theLen += digitsLen;
    for (int i = 0; i < digitsLen; i++) {
        self->m_buf10C[i * 2] = s_msgWideDigitGlyphs[buf[i]][0];
        self->m_buf10C[i * 2 + 1] = s_msgWideDigitGlyphs[buf[i]][1];
    }
    self->m_subPos = 0;
    self->m_str104 = self->m_buf10C;
    return 0;
}

extern "C" int msgCmdWait(MsgWin *self)
{
    int parsedVal;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &parsedVal);
    int waitFrames;

    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    waitFrames = parsedVal;
    if (waitFrames == 0) {
        self->m_isWaiting = 0;
    } else {
        self->m_isWaiting = 1;
    }
    self->m_waitLen = waitFrames;
    self->m_waitCount = waitFrames;
    return 1;
}

extern "C" int msgLenWait(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdTallLines(MsgWin *self)
{
    int baseTop;
    int tallFlag;
    int newPos;
    int winY;
    int digitsLen;
    int lineCount;

    digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &tallFlag);
    newPos = self->m_pos + digitsLen;
    self->m_pos = newPos;
    if (digitsLen > 0) {
        self->m_unk24 = tallFlag;
        if (tallFlag == 0) {
            baseTop = self->m_top;
            self->m_flg = 0;
            self->m_y = baseTop;
            sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, baseTop, self->m_z);
        } else {
            self->m_pitch = 0x26;
            self->m_flg = 1;
            lineCount = msgCountLines(self, self->m_str + newPos);
            self->m_unk80 = lineCount;
            winY = self->m_top + msgGetTopY(self, self->m_pitch, lineCount, self->m_h);
            self->m_y = winY;
            sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, winY, self->m_z);
        }
        func_001856F4(self, self->m_unk24);
        func_001856FC(self);
        return 0;
    }
    return 0;
}

extern "C" int msgLenTallLines(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdPenX(MsgWin *self)
{
    int penX;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &penX);
    self->m_pos += digitsLen;
    if (digitsLen > 0) {
        self->m_curX = penX;
    }
    return 0;
}


extern "C" int msgLenPenX(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdPenY(MsgWin *self)
{
    int penY;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &penY);
    self->m_pos += digitsLen;
    if (digitsLen > 0) {
        self->m_curY = penY;
    }
    return 0;
}


extern "C" int msgLenPenY(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdWindowX(MsgWin *self)
{
    int status = 0;
    int winX;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &winX);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return status;
    }
    else
    {
        self->m_baseX = winX;
        self->m_x = winX;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, winX, self->m_y, self->m_z);
        func_001856FC(self);
        msgPlaceNextIcon(self);
        msgPlaceKeyIcon(self);
        msgPlaceInlineIcon(self);
        return status;
    }
}

extern "C" int msgLenWindowX(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdWindowY(MsgWin *self)
{
    int winY;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &winY);
    self->m_pos += digitsLen;
    int status = 0;
    if (digitsLen > 0) {
        self->m_top = winY;
        self->m_y = winY;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, winY, self->m_z);
        func_001856FC(self);
        msgPlaceNextIcon(self);
        msgPlaceKeyIcon(self);
        msgPlaceInlineIcon(self);
        return status;
    }
    return status;
}

extern "C" int msgLenWindowY(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdFixedStep(MsgWin *self)
{
    int fixedStep;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &fixedStep);

    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_fixedStep = fixedStep;
    sceneSetWindowFixedStep(&self->m_system->m_scene, self->m_no, fixedStep);
    return 0;
}


extern "C" int msgLenFixedStep(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdPropStep(MsgWin *self)
{
    int propStep;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &propStep);

    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_propStep = propStep;
    sceneSetWindowPropStep(&self->m_system->m_scene, self->m_no, propStep);
    return 0;
}


extern "C" int msgLenPropStep(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdFadeIn(MsgWin *self)
{
    int fadeFrames;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &fadeFrames);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    sceneFadeInWindow(&self->m_system->m_scene, self->m_no, fadeFrames, 0, 0x80);
    S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
    S2dMes *sub = s2d;
    msg6624_set(sub, 0, fadeFrames);
    msg6624_set(sub, 2, fadeFrames);
    msg6624_set(sub, 1, fadeFrames);
    return 0;
}

extern "C" int msgLenFadeIn(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdFadeOut(MsgWin *self)
{
    int fadeFrames;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &fadeFrames);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    sceneFadeOutWindow(&self->m_system->m_scene, self->m_no, fadeFrames, 0, 0x80);
    S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
    S2dMes *sub = s2d;
    s2dMesFadeOut(sub, 0, fadeFrames);
    s2dMesFadeOut(sub, 2, fadeFrames);
    s2dMesFadeOut(sub, 1, fadeFrames);
    return 0;
}

extern "C" int msgLenFadeOut(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdSkipNumber(MsgWin *self)
{
    int skippedVal;
    self->m_pos += msgReadNumber(self, self->m_str + self->m_pos, &skippedVal);
    return 0;
}


extern "C" int msgLenSkipNumber(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdFadeBar(MsgWin *self)
{
    int fadeFrames;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &fadeFrames);

    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
    s2dMesFadeOut(s2d, 3, fadeFrames);
    return 0;
}

extern "C" int msgLenFadeBar(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdVoice(MsgWin *self)
{
    int voiceId;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &voiceId);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    if (self->m_id != -1) {
        sndStopStream(&g_sndMan, self->m_id);
        self->m_id = -1;
    }
    self->m_id = gamSndPlayStreamAt((GamSndMan *)(getGamSnd(&g_gamMan)), voiceId, -1, 0, 0, 0);
    return 0;
}

extern "C" int msgLenVoice(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdStopVoice(MsgWin *self)
{
    int dummyVal;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &dummyVal);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    if (self->m_id == -1) {
        return 0;
    }
    sndStopStream(&g_sndMan, self->m_id);
    self->m_id = -1;
    return 0;
}

extern "C" int msgLenStopVoice(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdSpaceWidth(MsgWin *self)
{
    int spaceW;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &spaceW);

    self->m_pos += digitsLen;
    if (digitsLen > 0) {
        self->m_step = spaceW;
        return 1;
    }
    return 0;
}

extern "C" int msgLenSpaceWidth(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    int digitsLen = msgReadNumber(self, theStr, &parsedVal);
    *theLen += digitsLen;
    return digitsLen > 0;
}


extern "C" int msgCmdLineHeight(MsgWin *self)
{
    int lineH;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &lineH);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_pitch = lineH;
    if (self->m_flg == 1) {
        int lineCount = msgCountLines(self, self->m_str + self->m_pos);
        self->m_unk80 = lineCount;
        int winY = self->m_top + msgGetTopY(self, self->m_pitch, lineCount, (unsigned int)self->m_h);
        self->m_y = winY;
        sceneSetWindowPos(&self->m_system->m_scene, (unsigned int)self->m_no, self->m_x, winY, self->m_z);
    }
    return 0;
}

extern "C" int msgLenLineHeight(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen += msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdHasNumber(MsgWin *self)
{
    int parsedVal;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &parsedVal);
    self->m_pos += digitsLen;
    return digitsLen > 0;
}


extern "C" int msgLenHasNumber(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    int digitsLen = msgReadNumber(self, theStr, &parsedVal);
    *theLen += digitsLen;
    return digitsLen > 0;
}


extern "C" int msgCmdHold(MsgWin *self)
{
    self->m_held = self->m_held != 1;
    return 1;
}


extern "C" int msgLenHold()
{
    return 1;
}


extern "C" int msgCmdWaitKey(MsgWin *self)
{
    int iconTrack;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &iconTrack);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_waitKey = 1;
    self->m_keyIconTrack = iconTrack;
    if (iconTrack == 0) {
        msgShowKeyIcon(self, 0);
    } else {
        msgShowKeyIcon(self, 1);
    }
    msgShowNextIcon(self, 0);
    if (self->m_keyIconMode == 1) {
        self->m_curX = self->m_w - self->m_step;
    }
    return 1;
}

extern "C" int msgLenWaitKey(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgShowIconAtLine(MsgWin *self, const char *str, int *outLen, int lineIdx)
{
    int iconTrack = 3;
    int posY = lineIdx * 20 + 0x11C;
    *outLen = msgReadNumber(self, str, &iconTrack);
    self->m_keyIconMode = 0;
    msgShowKeyIcon(self, 0);
    self->m_showNextIcon = 0;
    S2dMes *s2d = messageSprites(&g_magSystem.m_scene);
    s2dMesSetOffset(s2d, 2, 0, 0);
    s2dMesSetPos(s2d, 2, 0xEC * 0x10, posY * 0x10);
    int track = iconTrack;
    s2dMesClearFlag2(s2d, 2);
    s2dMesResetColor(s2d, 2);
    s2dMesSetShown(s2d, 2, 1);
    s2dMesSetAnimated(s2d, 2, 1);
    s2dMesSetTrackNo(s2d, 2, (track <= 0) ? 0 : (track - 1));
    return 0;
}

extern "C" int msgCmdNextIcon(MsgWin *self)
{
    int iconTrack;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &iconTrack);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_nextIconTrack = iconTrack;
    if (iconTrack == 0) {
        msgShowNextIcon(self, 0);
    } else {
        msgShowNextIcon(self, 1);
    }
    if (self->m_keyIconMode == 1) {
        self->m_curX = self->m_w - self->m_step;
    }
    return 0;
}

extern "C" int msgLenNextIcon(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdWaitKeyFoot(MsgWin *self)
{
    int iconTrack;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &iconTrack);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_waitKey = 1;
    self->m_nextIconTrack = iconTrack;
    if (iconTrack == 0) {
        msgShowNextIcon(self, 0);
    } else {
        msgShowNextIcon(self, 1);
    }
    self->m_keyIconMode = 2;
    return 1;
}

extern "C" int msgLenWaitKeyFoot(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdInlineIcon(MsgWin *self)
{
    int iconTrack;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &iconTrack);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_inlineIconTrack = iconTrack;
    if (iconTrack == 0) {
        msgShowInlineIcon(self, 0);
    } else {
        msgShowInlineIcon(self, 1);
    }
    self->m_inlineX = self->m_curX;
    self->m_inlineY = self->m_curY;
    self->m_curX += self->m_step;
    return 0;
}

extern "C" int msgLenInlineIcon(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdScroll(MsgWin *self)
{
    int scrollArg;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &scrollArg);
    self->m_pos += digitsLen;
    if (digitsLen <= 0) {
        return 0;
    }
    self->m_isScrolling = 1;
    int lines = scrollArg % 10;
    int frames = scrollArg / 10;
    float step;
    if (frames != 0) {
        self->m_scrollCount = 0;
        self->m_scrollFrames = frames;
        self->m_scrollLines = lines;
        int dist = self->m_pitch * lines;
        step = (float)dist / (float)frames;
        self->m_scrollDist = dist;
        self->m_scrollPos = 0;
    } else {
        self->m_scrollCount = 0;
        self->m_scrollFrames = 0;
        self->m_scrollLines = lines;
        int dist = self->m_pitch * lines;
        step = (float)dist;
        self->m_scrollDist = dist;
        self->m_scrollPos = 0;
    }
    self->m_scrollSpeed = step;
    return 1;
}

extern "C" int msgLenScroll(MsgWin *self, const char *theStr, int *theLen)
{
    int parsedVal;
    *theLen = msgReadNumber(self, theStr, &parsedVal);
    return 0;
}


extern "C" int msgCmdProportional(MsgWin *self)
{
    self->m_useProp = 1;
    sceneSetWindowUseProp(&self->m_system->m_scene, self->m_no, 1);
    return 0;
}


extern "C" int msgLenProportional()
{
    return 0;
}


extern "C" int msgCmdFixed(MsgWin *self)
{
    self->m_useProp = 0;
    sceneSetWindowUseProp(&self->m_system->m_scene, self->m_no, 0);
    return 0;
}


extern "C" int msgLenFixed()
{
    return 0;
}


extern "C" int msgCmdVariable(MsgWin *self)
{
    int varIdx;
    char *buf = self->m_buf10C;
    int digitsLen = msgReadNumber(self, self->m_str + self->m_pos, &varIdx);
    self->m_pos += digitsLen;
    if (digitsLen < 0) {
        return 0;
    }
    varIdx = *(g_gamSysWork->m_var + varIdx);
    sprintf(buf, D_002F7200, varIdx);
    self->m_str104 = buf;
    self->m_subPos = 0;
    return 0;
}

extern "C" int msgLenVariable(MsgWin *self, const char *theStr, int *theLen)
{
    int varIdx;
    int digitsLen = msgReadNumber(self, theStr, &varIdx);
    *theLen += digitsLen;
    if (digitsLen < 0) {
        return 0;
    }
    varIdx = *(g_gamSysWork->m_var + varIdx);
    sprintf(self->m_buf10C, D_002F7200, varIdx);
    self->m_str108 = self->m_buf10C;
    self->m_unk100 = 0;
    return 0;
}

extern "C" int func_001873FC()
{
    return 1;
}


extern "C" int func_00187404()
{
    return 1;
}


extern "C" int func_0018740C()
{
    return 0;
}


extern "C" int func_00187414()
{
    return 0;
}


// Update both message windows.
extern "C" int msgWinOpenAll(MsgWin *windows)
{
    MsgWin *win = windows;
    // The original keeps the two-window loop counter in s1.
    register int i PS2_REG("$17") = 1;
    for (; i >= 0; i--) {
        msgWinOpen(win);
        win++;
    }
    return 0;
}

extern "C" int msgWinCloseAll(MsgWin *windows)
{
    MsgWin *win = windows;
    // The original keeps the two-window loop counter in s1.
    register int i PS2_REG("$17") = 1;
    for (; i >= 0; i--) {
        msgWinClose(win);
        win++;
    }
    return 0;
}

extern "C" int msgWinStepAll(MsgWin *windows)
{
    MsgWin *win = windows;
    // The original keeps the two-window loop counter in s1.
    register int i PS2_REG("$17") = 1;
    for (; i >= 0; i--) {
        msgWinStep(win);
        win++;
    }
    return 0;
}

extern "C" void msgWinShowText(MsgWin *windows, int winNo, const char *text, int theFlag)
{
    if (winNo >= 0) {
        int slot = 0x378;
        for (int i = 0; i < 2; i++) {
            if (winNo == ((MsgWinPair *)windows)->m_win[i].m_no) return;
        }
        for (int i = 0; i < 2; i++) {
            if (((MsgWinPair *)windows)->m_win[i].m_idle == 1) {
                slot = i;
                break;
            }
        }
        if (slot != 0x378) msgWinSetText(&((MsgWinPair *)windows)->m_win[slot], winNo, (char *)text, theFlag);
    }
}


INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7398);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73A8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73B0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73B8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73E0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", g_msgLangMode);
