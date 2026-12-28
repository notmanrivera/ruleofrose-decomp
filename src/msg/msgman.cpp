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

extern "C" int msgQueueGetRun(MsgQueue *arg0);
extern "C" int msgQueueGetUsed(MsgQueue *self);
extern "C" int msgQueueGetFree(MsgQueue *self);
extern "C" void msgQueuePut(MsgQueue *self, const char *src, int len);
extern "C" char *msgQueueGetTop(MsgQueue *self);
extern "C" void msgQueueSkip(MsgQueue *self, int theN);
extern "C" int msgWinClear(MsgWin *arg0);
extern "C" int msgWinClose(MsgWin *self);
extern "C" int msgWinStep(MsgWin *arg0);
extern "C" char *msgGetItemName(MsgWin *arg0, int arg1);
extern "C" int msgStartsWith(MsgWin *arg0, const char *arg1, const char *arg2);
extern "C" int msgCountDigits(MsgWin *self, const char *theStr);
extern "C" int msgReadNumber(MsgWin *self, const char *theStr, int *theOut);
extern "C" int msgReadHex(MsgWin *self, const char *theStr, int *theOut);
extern "C" int msgReadDigits(MsgWin *self, const char *theStr, char *theOut);
extern "C" int msgFindCommand(MsgWin *arg0, char *arg1);
extern "C" char *msgGetCommandText(MsgWin *arg0, int theId) ASM_NOTHROW;
extern "C" int msgShowIconAtLine(MsgWin *self, const char *arg1, int *arg2, int arg3);
extern "C" int msgIsSingleByte(MsgWin *arg0, signed char arg1);
extern "C" int msgIsLeadByte(MsgWin *arg0, signed char arg1);
extern "C" void msgShowKeyIcon(MsgWin *self, int arg1);
extern "C" void msgPlaceKeyIcon(MsgWin *self);
extern "C" void msgShowNextIcon(MsgWin *arg0, int arg1);
extern "C" void msgPlaceNextIcon(MsgWin *self);
extern "C" void msgPlaceInlineIcon(MsgWin *self);
extern "C" void func_001856F4(MsgWin *self, int theA);
extern "C" void msgApplySteps(MsgWin *self);
extern "C" int msgGetLineX(MsgWin *arg0);
extern "C" int msgGetTopY(MsgWin *arg0, int arg1, int arg2, unsigned int arg3);
extern "C" int func_001857FC();
extern "C" int func_00185804();
extern "C" int msgCmdNewLine(MsgWin *arg0);
extern "C" int func_00185848();
extern "C" int msgCmdNewPage(MsgWin *arg0);
extern "C" int func_00185954();
extern "C" int msgCmdPace(MsgWin *arg0);
extern "C" int msgLenPace(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdPaceSkip(MsgWin *arg0);
extern "C" int msgLenPaceSkip(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdColor(MsgWin *self);
extern "C" int msgLenColor(MsgWin *arg0, unsigned char *arg1, int *arg2);
extern "C" int msgCmdCenter(MsgWin *arg0);
extern "C" int msgLenCenter(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdMiddle(MsgWin *arg0);
extern "C" int msgLenMiddle(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdTop(MsgWin *arg0);
extern "C" int msgLenTop(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdLeft(MsgWin *arg0);
extern "C" int msgLenLeft(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdItemName(MsgWin *self);
extern "C" int msgLenItemName(MsgWin *self, const unsigned char *theStr, int *theLen);
extern "C" int msgCmdWideDigits(MsgWin *self);
extern "C" int msgLenWideDigits(MsgWin *self, const char *theStr, int *theLen);
extern "C" int msgCmdWait(MsgWin *arg0);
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
extern "C" int msgCmdFadeBar(MsgWin *arg0);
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
extern "C" int func_00186D0C();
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
extern "C" int func_0018728C();
extern "C" int msgCmdFixed(MsgWin *self);
extern "C" int func_001872CC();
extern "C" int msgCmdVariable(MsgWin *self);
extern "C" int msgLenVariable(MsgWin *self, const char *theStr, int *theLen);
extern "C" int func_001873FC();
extern "C" int func_00187404();
extern "C" int func_0018740C();
extern "C" int func_00187414();


extern MsgWin::Command D_002F6F40;
extern MsgWin::Parser D_002F6F48;
extern MsgWin::Command D_002F6F50;
extern MsgWin::Parser D_002F6F58;
extern MsgWin::Command D_002F6F60;
extern MsgWin::Parser D_002F6F68;
extern MsgWin::Command D_002F6F70;
extern MsgWin::Parser D_002F6F78;
extern MsgWin::Command D_002F6F80;
extern MsgWin::Parser D_002F6F88;
extern MsgWin::Command D_002F6F90;
extern MsgWin::Parser D_002F6F98;
extern MsgWin::Command D_002F6FA0;
extern MsgWin::Parser D_002F6FA8;
extern MsgWin::Command D_002F6FB0;
extern MsgWin::Parser D_002F6FB8;
extern MsgWin::Command D_002F6FC0;
extern MsgWin::Parser D_002F6FC8;
extern MsgWin::Command D_002F6FD0;
extern MsgWin::Parser D_002F6FD8;
extern MsgWin::Command D_002F6FE0;
extern MsgWin::Parser D_002F6FE8;
extern MsgWin::Command D_002F6FF0;
extern MsgWin::Parser D_002F6FF8;
extern MsgWin::Command D_002F7000;
extern MsgWin::Parser D_002F7008;
extern MsgWin::Command D_002F7010;
extern MsgWin::Parser D_002F7018;
extern MsgWin::Command D_002F7020;
extern MsgWin::Parser D_002F7028;
extern MsgWin::Command D_002F7030;
extern MsgWin::Parser D_002F7038;
extern MsgWin::Command D_002F7040;
extern MsgWin::Parser D_002F7048;
extern MsgWin::Command D_002F7050;
extern MsgWin::Parser D_002F7058;
extern MsgWin::Command D_002F7060;
extern MsgWin::Parser D_002F7068;
extern MsgWin::Command D_002F7070;
extern MsgWin::Parser D_002F7078;
extern MsgWin::Command D_002F7080;
extern MsgWin::Parser D_002F7088;
extern MsgWin::Command D_002F7090;
extern MsgWin::Parser D_002F7098;
extern MsgWin::Command D_002F70A0;
extern MsgWin::Parser D_002F70A8;
extern MsgWin::Command D_002F70B0;
extern MsgWin::Parser D_002F70B8;
extern MsgWin::Command D_002F70C0;
extern MsgWin::Parser D_002F70C8;
extern MsgWin::Command D_002F70D0;
extern MsgWin::Parser D_002F70D8;
extern MsgWin::Command D_002F70E0;
extern MsgWin::Parser D_002F70E8;
extern MsgWin::Command D_002F70F0;
extern MsgWin::Parser D_002F70F8;
extern MsgWin::Command D_002F7100;
extern MsgWin::Parser D_002F7108;
extern MsgWin::Command D_002F7110;
extern MsgWin::Parser D_002F7118;
extern MsgWin::Command D_002F7120;
extern MsgWin::Parser D_002F7128;
extern MsgWin::Command D_002F7130;
extern MsgWin::Parser D_002F7138;
extern MsgWin::Command D_002F7140;
extern MsgWin::Parser D_002F7148;
extern MsgWin::Command D_002F7150;
extern MsgWin::Parser D_002F7158;
extern MsgWin::Command D_002F7160;
extern MsgWin::Parser D_002F7168;
extern MsgWin::Command D_002F7170;
extern MsgWin::Parser D_002F7178;
extern MsgWin::Command D_002F7180;
extern MsgWin::Parser D_002F7188;
extern MsgWin::Command D_002F7190;
extern MsgWin::Parser D_002F7198;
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
static inline unsigned int padTriggerU(const BedPad *p) { return p->m_trigger; }
static inline int padTriggerI(const BedPad *p) { return p->m_trigger; }
static inline S2dMes *messageSprites(MagScene *scene) { return &scene->m_s2dMes; }
static inline void *uniqueObjects(GamMan *game) { return game->m_unq; }
static inline void *getGamSnd(GamMan *game) { return game->m_snd; }
static inline void msg6624_set(S2dMes *sub, int ch, int val)
{
    s2dMesClearFlag2(sub, ch);
    s2dMesFadeIn(sub, ch, val);
}
extern char *D_002997D0[];


extern const char D_002F7200[];
extern MagScene D_006FBD80;
// A message reads script variable v as *(D_007B205C->m_var + v).

extern MsgNameEnt D_00299738[];
extern int D_002F73E4;
extern char D_002F71F0[];
extern const char *D_00298FE8[];



extern "C" int msgQueueGetRun(MsgQueue *arg0)
{
    int used = arg0->m_used;
    int space = arg0->m_size - arg0->m_pos;
    return used < space ? used : space;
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
    const char *p = 0;
    if (theN < 468) {
        p = D_00298FE8[theN];
    }
#ifdef ROR_ENHANCE
    p = ror_text(p);
#endif
    return p;
}


MsgWin::MsgWin()
{
    this->m_open = 0;
    this->m_str = 0;
    this->m_commands[0] = D_002F6F40;
    this->m_parsers[0] = D_002F6F48;
    this->m_commands[1] = D_002F6F50;
    this->m_parsers[1] = D_002F6F58;
    this->m_commands[2] = D_002F6F60;
    this->m_parsers[2] = D_002F6F68;
    this->m_commands[3] = D_002F6F70;
    this->m_parsers[3] = D_002F6F78;
    this->m_commands[4] = D_002F6F80;
    this->m_parsers[4] = D_002F6F88;
    this->m_commands[5] = D_002F6F90;
    this->m_parsers[5] = D_002F6F98;
    this->m_commands[6] = D_002F6FA0;
    this->m_parsers[6] = D_002F6FA8;
    this->m_commands[7] = D_002F6FB0;
    this->m_parsers[7] = D_002F6FB8;
    this->m_commands[8] = D_002F6FC0;
    this->m_parsers[8] = D_002F6FC8;
    this->m_commands[9] = D_002F6FD0;
    this->m_parsers[9] = D_002F6FD8;
    this->m_commands[10] = D_002F6FE0;
    this->m_parsers[10] = D_002F6FE8;
    this->m_commands[11] = D_002F6FF0;
    this->m_parsers[11] = D_002F6FF8;
    this->m_commands[12] = D_002F7000;
    this->m_parsers[12] = D_002F7008;
    this->m_commands[13] = D_002F7010;
    this->m_parsers[13] = D_002F7018;
    this->m_commands[14] = D_002F7020;
    this->m_parsers[14] = D_002F7028;
    this->m_commands[15] = D_002F7030;
    this->m_parsers[15] = D_002F7038;
    this->m_commands[16] = D_002F7040;
    this->m_parsers[16] = D_002F7048;
    this->m_commands[17] = D_002F7050;
    this->m_parsers[17] = D_002F7058;
    this->m_commands[18] = D_002F7060;
    this->m_parsers[18] = D_002F7068;
    this->m_commands[19] = D_002F7070;
    this->m_parsers[19] = D_002F7078;
    this->m_commands[20] = D_002F7080;
    this->m_parsers[20] = D_002F7088;
    this->m_commands[21] = D_002F7090;
    this->m_parsers[21] = D_002F7098;
    this->m_commands[22] = D_002F70A0;
    this->m_parsers[22] = D_002F70A8;
    this->m_commands[23] = D_002F70B0;
    this->m_parsers[23] = D_002F70B8;
    this->m_commands[24] = D_002F70C0;
    this->m_parsers[24] = D_002F70C8;
    this->m_commands[25] = D_002F70D0;
    this->m_parsers[25] = D_002F70D8;
    this->m_commands[26] = D_002F70E0;
    this->m_parsers[26] = D_002F70E8;
    this->m_commands[27] = D_002F70F0;
    this->m_parsers[27] = D_002F70F8;
    this->m_commands[28] = D_002F7100;
    this->m_parsers[28] = D_002F7108;
    this->m_commands[29] = D_002F7110;
    this->m_parsers[29] = D_002F7118;
    this->m_commands[30] = D_002F7120;
    this->m_parsers[30] = D_002F7128;
    this->m_commands[31] = D_002F7130;
    this->m_parsers[31] = D_002F7138;
    this->m_commands[32] = D_002F7140;
    this->m_parsers[32] = D_002F7148;
    this->m_commands[33] = D_002F7150;
    this->m_parsers[33] = D_002F7158;
    this->m_commands[34] = D_002F7160;
    this->m_parsers[34] = D_002F7168;
    this->m_commands[35] = D_002F7170;
    this->m_parsers[35] = D_002F7178;
    this->m_commands[36] = D_002F7180;
    this->m_parsers[36] = D_002F7188;
    this->m_commands[37] = D_002F7190;
    this->m_parsers[37] = D_002F7198;
    this->m_commands[38] = D_002F71A0;
    this->m_parsers[38] = D_002F71A8;
    this->m_commands[39] = D_002F71B0;
    this->m_parsers[39] = D_002F71B8;
    this->m_commands[40] = D_002F6F40;
    this->m_parsers[40] = D_002F6F48;
    msgWinClear(this);
}

MsgWin::~MsgWin()
{
    msgWinClose(this);
}

extern "C" int msgWinClear(MsgWin *arg0)
{
    arg0->m_clearOnPage = 1;
    arg0->m_w = 0x9C;
    arg0->m_id = arg0->m_no = -1;
    arg0->m_held = 0;
    arg0->m_system = 0;
    arg0->m_str104 = 0;
    arg0->m_colorIdx = 0;
    arg0->m_flg = 0;
    arg0->m_unk24 = 0;
    arg0->m_hasGeom = 0;
    arg0->m_str = 0;
    return 0;
}

extern "C" int msgWinOpen(MsgWin *arg0)
{
    if (arg0->m_open == 1) {
        return -1;
    }
    arg0->m_clearOnPage = 1;
    arg0->m_open = 1;
    arg0->m_active = 0;
    arg0->m_alignCenter = 1;
    arg0->m_system = MagSystem::m_current_system;
    arg0->m_curX = 0;
    arg0->m_curY = 0;
    arg0->m_step = 0x14;
    arg0->m_pitch = 0x14;
    arg0->m_inlineX = 0;
    arg0->m_inlineY = 0;
    arg0->m_held = 0;
    arg0->m_propStep = 2;
    arg0->m_useProp = 1;
    arg0->m_str104 = 0;
    arg0->m_fixedStep = 0;
    arg0->m_colorIdx = 0;
    arg0->m_flg = 0;
    arg0->m_unk24 = 0;
    arg0->m_hasGeom = 0;
    arg0->m_w = 0x9C;
    arg0->m_idle = 1;
    arg0->m_id = -1;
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
        sndStopStream(&D_007B2580, self->m_id);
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
    int n = 0;
    do {
        const unsigned char *p = (const unsigned char *)theText + i;
        int c = p[0];
        int d = p[1];
        int next = i + 1;
        if (c < 0x80) {
            theOut[n++] = c;
            i = next;
        } else if (c >= 0xC2 && c < 0xE0) {
            if (next <= len) {
                if (d >= 0x80 && d < 0xC0) {
                    theOut[n++] = ((c & 3) << 6) | (d & 0x3F);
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
extern char D_006E92D0[];
extern const char D_002F71C0[];
extern const char D_002F71D0[];
extern "C" void msgWinSetText(MsgWin *arg0, int arg1, char *arg2, int arg3)
{
#ifdef ROR_ENHANCE
    arg2 = (char *)ror_text(arg2);
#endif
    arg0->m_no = arg1;
    if ((D_002F73E4 ^ 3) != 0) {
        arg0->m_str = arg2;
    } else {
        msgUtf8ToLatin1(D_006E92D0, arg2);
        arg0->m_str = D_006E92D0;
    }
    if (arg0->m_str == 0) {
        assertFailed(D_002F71C0, 0x1FD, D_002F71D0);
    }
    arg0->m_pos = 0;
    arg0->m_active = 1;
    arg0->m_useProp = 1;
    sceneSetWindowUseProp(&arg0->m_system->m_scene, arg0->m_no, 1);
    arg0->m_fixedStep = 0;
    arg0->m_propStep = 2;
    msgApplySteps(arg0);
    arg0->m_waitCount = 0;
    arg0->m_id = -1;
    arg0->m_waitLen = 0;
    arg0->m_isWaiting = 0;
    arg0->m_paceCount = 0;
    arg0->m_paceLen = 0;
    arg0->m_isPaced = 0;
    arg0->m_skipPace = 0;
    arg0->m_canSkipPace = 0;
    arg0->m_fastPace = 0;
    arg0->m_unkB8 = 0;
    arg0->m_fastPaceLen = 0;
    arg0->m_held = 0;
    arg0->m_waitKey = 0;
    arg0->m_keyIconMode = 0;
    arg0->m_showKeyIcon = 0;
    arg0->m_keyIconTrack = 0;
    arg0->m_showNextIcon = 0;
    arg0->m_nextIconTrack = 0;
    arg0->m_showInlineIcon = 0;
    arg0->m_inlineIconTrack = 0;
    arg0->m_isScrolling = 0;
    arg0->m_scrollFrames = 0;
    arg0->m_scrollLines = 0;
    arg0->m_scrollSpeed = 0;
    arg0->m_scrollPos = 0;
    arg0->m_scrollDist = 0;
    arg0->m_scrollCount = 0;
    arg0->m_idle = 0;
    arg0->m_str104 = 0;
    if (arg0->m_hasGeom == 0) {
        sceneGetWindowPos(&arg0->m_system->m_scene, arg1, &arg0->m_x, &arg0->m_y, &arg0->m_z);
        arg0->m_baseX = arg0->m_x;
        arg0->m_top = arg0->m_y;
        arg0->m_baseZ = arg0->m_z;
        sceneGetWindowSize(&arg0->m_system->m_scene, arg1, &arg0->m_w, &arg0->m_h);
        sceneGetWindowTexRect(&arg0->m_system->m_scene, arg1, &arg0->m_texLeft, &arg0->m_texTop, &arg0->m_texRight, &arg0->m_texBottom);
        sceneGetWindowCharH(&arg0->m_system->m_scene, arg1, &arg0->m_pitch);
        arg0->m_hasGeom = 1;
    } else {
        arg0->m_x = arg0->m_baseX;
        arg0->m_y = arg0->m_top;
        arg0->m_z = arg0->m_baseZ;
        sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, arg0->m_y, arg0->m_z);
    }
    arg0->m_colorIdx = 0;
}

extern "C" int msgWinStep(MsgWin *arg0)
{
    if (arg0->m_open == 0) {
        return -1;
    }
    if (arg0->m_active == 1) {
        msgWinRun(arg0);
    }
    return 0;
}

extern "C" char *msgGetItemName(MsgWin *arg0, int arg1)
{
    void *unq = uniqueObjects(&D_007812C0);
    int v = 0;
    unqGetValue((GamUnqMan *)unq, arg1 & 0xFFFF, 0xC, &v);
    if (!v) {
        return D_002F71F0;
    }
    return (char *)v;
}

extern "C" char *msgReadItemName(MsgWin *self, char *text)
{
    int v;
    unsigned int cmd = msgFindCommand(self, text);
    if (cmd != 0x29) {
        int len = strlen(msgGetCommandText(self, cmd));
        if (cmd == 0x19) {
            msgReadNumber(self, text + len, &v);
            return msgGetItemName(self, v);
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

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F40);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F48);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F50);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F58);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F60);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F68);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F70);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F78);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F80);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F88);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F90);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6F98);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FA0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FA8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FB0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FB8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FC0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FC8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FD0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FD8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FE0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FE8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FF0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F6FF8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7000);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7008);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7010);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7018);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7020);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7028);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7030);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7038);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7040);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7048);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7050);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7058);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7060);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7068);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7070);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7078);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7080);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7088);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7090);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7098);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70A8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70B0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70B8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70C8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70D8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70E0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70E8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70F0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F70F8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7100);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7108);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7110);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7118);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7120);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7128);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7130);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7138);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7140);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7148);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7150);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7158);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7160);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7168);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7170);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7178);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7180);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7188);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7190);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7198);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71A0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71A8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71B0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71B8);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71C0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71D0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71E0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F71F0);

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F7200);

extern "C" int msgExpand(MsgWin *arg0, MagMsgReq *arg1)
{
    int i = 0;
    int o = 0;
    int cnt = 0;
    int len;
    int v;
    int n;
    char buf[16];

    memset(arg1->m_buf, 0, arg1->m_size);
    for (;;) {
        int c = msgFindCommand(arg0, (char *)arg1->m_source + i);
        if (c != 0x29) {
            len = strlen(msgGetCommandText(arg0, c));
            switch (c) {
            case 0x19: {
                char *s;
                int sl;
                i += len;
                if (arg1->m_source[i] == 'g') {
                    i++;
                    n = msgReadNumber(arg0, arg1->m_source + i, &v);
                    if (n <= 0) {
                        return i + 1;
                    }
                    v = *(D_007B205C->m_var + v);
                } else {
                    n = msgReadNumber(arg0, arg1->m_source + i, &v);
                }
                if (n <= 0) {
                    return i + 1;
                }
                if (v >= 0x10) {
                    return i + 1;
                }
                i += n;
                s = msgGetItemName(arg0, arg1->m_param[v]);
#ifdef ROR_ENHANCE
                s = (char *)ror_text(s);
#endif
                sl = strlen(s) + 1;
                if (o + sl < arg1->m_size) {
                    strcpy(arg1->m_buf + o, s);
                    o += strlen(s);
                } else {
                    strncpy(arg1->m_buf + o, s, arg1->m_size - o);
                    arg1->m_buf[arg1->m_size - 1] = 0;
                    o = arg1->m_size;
                }
                break;
            }
            case 0:
            case 0x28:
                arg1->m_buf[o++] = arg1->m_source[i++];
                if (o >= arg1->m_size) {
                    return 0;
                }
                arg1->m_buf[o] = arg1->m_source[i];
                return 0;
            case 0x1C: {
                int sl;
                i += len;
                if (arg1->m_source[i] == 'g') {
                    i++;
                    n = msgReadNumber(arg0, arg1->m_source + i, &v);
                    if (n <= 0) {
                        return i + 1;
                    }
                    v = *(D_007B205C->m_var + v);
                } else {
                    n = msgReadNumber(arg0, arg1->m_source + i, &v);
                }
                if (n <= 0) {
                    return i + 1;
                }
                if (v >= 0x10) {
                    return i + 1;
                }
                i += n;
                sprintf(buf, D_002F7200, arg1->m_param[v]);
                sl = strlen(buf) + 1;
                if (o + sl < arg1->m_size) {
                    strcpy(arg1->m_buf + o, buf);
                    o += strlen(buf);
                } else {
                    strncpy(arg1->m_buf + o, buf, arg1->m_size - o);
                    arg1->m_buf[arg1->m_size - 1] = 0;
                    o = arg1->m_size;
                }
                continue;
            }
            case 1:
                cnt++;
                i += len;
                arg1->m_buf[o++] = '\n';
                continue;
            case 6:
                i += len;
                arg1->m_buf[o++] = 0x11;
                continue;
            case 0x1E:
                i += 2;
                msgShowIconAtLine(arg0, arg1->m_source + i, &len, cnt);
                o += len;
                continue;
            default:
                arg1->m_buf[o++] = arg1->m_source[i++];
            }
        } else {
            arg1->m_buf[o++] = arg1->m_source[i++];
            if (o >= arg1->m_size) {
                return 0;
            }
            continue;
        }
        if (o >= arg1->m_size) {
            break;
        }
    }
    return 0;
}

extern "C" int msgStartsWith(MsgWin *arg0, const char *arg1, const char *arg2)
{
    int len = strlen(arg1);
    if (len == 0) {
        return (*arg2 == 0) ? 0 : -1;
    }
    for (int i = 0; i < len; i++) {
        if (arg1[i] != arg2[i]) {
            return -1;
        }
    }
    return 0;
}

extern "C" int msgCountDigits(MsgWin *self, const char *theStr)
{
    const unsigned char *p = (const unsigned char *)theStr;
    int n = 0;
loop:
    if ((unsigned int)(p[n] - 0x30) < 10) {
        n++;
        goto loop;
    }
    return n;
}


extern "C" int msgReadNumber(MsgWin *self, const char *theStr, int *theOut)
{
    char buf[16];
    memset(buf, 0, sizeof(buf));
    int n = msgCountDigits(self, theStr);
    if (n == 0) return 0;
    {
        memcpy(buf, theStr, n < 16 ? n : 15);
        *theOut = atoi(buf);
    }
    return n;
}


extern "C" int msgReadHex(MsgWin *self, const char *theStr, int *theOut)
{
    char buf[16];
    memset(buf, 0, sizeof(buf));
    int n = msgCountDigits(self, theStr);
    if (n == 0) return 0;
    {
        memcpy(buf, theStr, n < 16 ? n : 15);
        *theOut = (int)strtol(buf, 0, 16);
    }
    return n;
}


extern "C" int msgReadDigits(MsgWin *self, const char *theStr, char *theOut)
{
    int n;

    memset(theOut, 0, 16);
    n = msgCountDigits(self, theStr);
    if (!n) {
        return n;
    }
    memcpy(theOut, theStr, n < 16 ? n : 15);
    return n;
}


extern "C" int msgFindCommand(MsgWin *arg0, char *arg1)
{
    if (*arg1 == 0x1A) {
        *arg1 = 0;
    }
    int i = 0;
    while (D_00299738[i].id != 0x29) {
        if (msgStartsWith(arg0, D_00299738[i].name, arg1) == 0) {
            return D_00299738[i].id;
        }
        i++;
    }
    return 0x29;
}

extern "C" char *msgGetCommandText(MsgWin *arg0, int theId)
{
    int i = 0;

    while (D_00299738[i].id != 0x29) {
        if (theId == D_00299738[i].id) {
            return D_00299738[i].name;
        }
        i++;
    }
    return D_00299738[i].name;
}

extern "C" int msgIsSingleByte(MsgWin *arg0, signed char arg1)
{
    int temp_a1 = arg1 & 0xFF;
    unsigned int temp_v1 = temp_a1 - 0x20;
    int var_v0;

    if (((*(int *)&D_002F73E4) ^ 3) != 0) {
        var_v0 = 1;
        if (temp_v1 < 0x60U) {
            return 1;
        }
        if ((unsigned int)(temp_a1 - 0xA0) < 0x40U) {
            return 1;
        }
        goto block_5;
    }
    var_v0 = 1;
    if (temp_v1 >= 0xE0U) {
block_5:
        var_v0 = 0;
    }
    return var_v0;
}

static inline int isWide(signed char ch) { unsigned int c = (unsigned char)ch; if ((D_002F73E4 ^ 3) != 0) { if (c - 0x80 < 0x20U) return 1; if (c - 0xE0 < 0xBU) return 1; } return 0; }
static inline unsigned int uch(signed char c) { return (unsigned char)c; }
// Is this byte the first of a two-byte (Shift-JIS) character? Not in language 3.
extern "C" int msgIsLeadByte(MsgWin *arg0, signed char arg1)
{
    int ch = arg1;
    int isLead;

    if ((D_002F73E4 ^ 3) != 0) {
        unsigned int c = uch(ch);
        if (c - 0x80 < 0x20) {
            isLead = 1;
        } else {
            if (!(c - 0xE0 < 0xB)) {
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

    const char *k0 = D_002F72B8;
    const char *k1 = D_002F72C0;
    if (buf[0] == k0[0] && buf[1] == k0[1]) {
        self->m_curX += 3;
    } else if (buf[0] == k1[0] && buf[1] == k1[1]) {
        self->m_curX += 4;
    }

    self->m_system->drawWindowText(self->m_no, self->m_curX, self->m_curY, (int)buf, self->m_colorIdx);
    int w = sceneGetTextWidth(&self->m_system->m_scene, self->m_no, buf);
    const char *k2 = D_002F72B8;
    const char *k3 = D_002F72C0;
    if (buf[0] == k2[0] && buf[1] == k2[1]) {
        w = 0x11;
    } else if (buf[0] == k3[0] && buf[1] == k3[1]) {
        w = 8;
    }
    self->m_curX += w;
}

extern "C" int msgWinRun(MsgWin *self)
{
    int cont = 1;
    if (self->m_open == 0) {
        for (;;) {
        }
    }
    if (self->m_id != -1) {
        int id = sndGetStreamState(&D_007B2580, self->m_id);
        if (id == -1) {
            self->m_id = id;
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

extern "C" void msgShowKeyIcon(MsgWin *self, int arg1)
{
    if (arg1 == 1) {
        self->m_showKeyIcon = arg1;
        S2dMes *s2d = messageSprites(&D_006FBD80);
        S2dMes *s = s2d;
        int n = self->m_keyIconTrack;
        s2dMesClearFlag2(s, 0);
        s2dMesResetColor(s, 0);
        s2dMesSetShown(s, 0, 1);
        s2dMesSetAnimated(s, 0, 1);
        s2dMesSetTrackNo(s, 0, (n <= 0) ? 0 : (n - 1));
    } else {
        self->m_showKeyIcon = 0;
        S2dMes *s2d = messageSprites(&D_006FBD80);
        S2dMes *s = s2d;
        s2dMesSetShown(s, 0, 0);
        s2dMesSetAnimated(s, 0, 0);
    }
}

extern "C" void msgPlaceKeyIcon(MsgWin *self)
{
    if (self->m_showKeyIcon == 1) {
        S2dMes *s2d = messageSprites(&D_006FBD80);
        S2dMes *sub = s2d;
        s2dMesSetOffset(sub, 0, self->m_x * 0x10, self->m_y * 0x10);
        s2dMesSetPos(sub, 0, self->m_curX * 0x10, self->m_curY * 0x10);
    }
}

extern "C" void msgShowNextIcon(MsgWin *arg0, int arg1)
{
    MsgWin *self = arg0;
    if (arg1 == 1) {
        self->m_showNextIcon = arg1;
        S2dMes *s2d = messageSprites(&D_006FBD80);
        S2dMes *s = s2d;
        int n = self->m_nextIconTrack;
        s2dMesClearFlag2(s, 2);
        s2dMesResetColor(s, 2);
        s2dMesSetShown(s, 2, 1);
        s2dMesSetAnimated(s, 2, 1);
        s2dMesSetTrackNo(s, 2, (n <= 0) ? 0 : (n - 1));
    } else {
        self->m_showNextIcon = 0;
        S2dMes *s2d = messageSprites(&D_006FBD80);
        S2dMes *s = s2d;
        s2dMesSetShown(s, 2, 0);
        s2dMesSetAnimated(s, 2, 0);
    }
}

extern "C" void msgPlaceNextIcon(MsgWin *self)
{
    if (self->m_showNextIcon == 1) {
        if (self->m_keyIconMode == 2) {
            S2dMes *s2d = messageSprites(&D_006FBD80);
            S2dMes *sub = s2d;
            s2dMesSetOffset(sub, 2, self->m_baseX * 0x10, self->m_top * 0x10);
            int x = (self->m_w >> 1) - 0xC;
            s2dMesSetPos(sub, 2, x * 0x10, 0xBA0);
        } else {
            S2dMes *s2d = messageSprites(&D_006FBD80);
            S2dMes *sub = s2d;
            s2dMesSetOffset(sub, 2, self->m_x * 0x10, self->m_y * 0x10);
            s2dMesSetPos(sub, 2, self->m_curX * 0x10, self->m_curY * 0x10);
        }
    }
}

extern "C" void msgShowInlineIcon(MsgWin *self, int arg1)
{
    if (arg1 == 1) {
        // Inferred: an empty statement of this shape (a compiled-out macro). Its loop
        // note keeps the 1 compared above apart from the channel number below.
        do {
        } while (0);
        S2dMes *s = messageSprites(&D_006FBD80);
        self->m_showInlineIcon = 1;
        int n = self->m_inlineIconTrack;
        s2dMesClearFlag2(s, 1);
        s2dMesResetColor(s, 1);
        s2dMesSetShown(s, 1, 1);
        s2dMesSetAnimated(s, 1, 1);
        s2dMesSetTrackNo(s, 1, (n <= 0) ? 0 : (n - 1));
    } else {
        S2dMes *s = messageSprites(&D_006FBD80);
        self->m_showInlineIcon = 0;
        s2dMesSetShown(s, 1, 0);
        s2dMesSetAnimated(s, 1, 0);
    }
}

extern "C" void msgPlaceInlineIcon(MsgWin *self)
{
    if (self->m_showInlineIcon == 1) {
        S2dMes *s2d = messageSprites(&D_006FBD80);
        S2dMes *sub = s2d;
        s2dMesSetOffset(sub, 1, self->m_x * 0x10, self->m_y * 0x10);
        s2dMesSetPos(sub, 1, self->m_inlineX * 0x10, self->m_inlineY * 0x10);
    }
}

extern "C" void func_001856F4(MsgWin *self, int theA)
{
    self->m_unk24 = theA;
}


extern "C" void func_001856FC(MsgWin *arg0) {
}

extern "C" void msgApplySteps(MsgWin *self)
{
    if (self->m_system) {
        sceneSetWindowFixedStep(&self->m_system->m_scene, self->m_no, self->m_fixedStep);
        sceneSetWindowPropStep(&self->m_system->m_scene, self->m_no, self->m_propStep);
    }
}


extern "C" int msgGetLineX(MsgWin *arg0)
{
    int temp_a1;
    int var_v0 = 0;

    msgApplySteps(arg0);
    temp_a1 = arg0->m_alignCenter;
    if (temp_a1 != 0) {
        if (temp_a1 == 1) {
            var_v0 = ((arg0->m_texRight - arg0->m_texLeft) >> 1) -
                     (msgGetLineWidth(arg0, arg0->m_str + arg0->m_pos) >> 1);
        }
    }
    return var_v0;
}

extern "C" int msgGetTopY(MsgWin *arg0, int arg1, int arg2, unsigned int arg3)
{
    int temp_v1;

    temp_v1 = ((int) ((arg3 >> 0x1F) + arg3) >> 1) - ((int) (arg1 * arg2) / 2);
    return ((arg0->m_pitch ^ 0x26) != 0) ? temp_v1 : (temp_v1 + 0xA);
}

extern "C" int func_001857FC()
{
    return 0;
}


extern "C" int func_00185804()
{
    return 0;
}


extern "C" int msgCmdNewLine(MsgWin *arg0)
{
    arg0->m_curX = msgGetLineX(arg0);
    arg0->m_curY = (int) (arg0->m_curY + arg0->m_pitch);
    return 0;
}


extern "C" int func_00185848()
{
    return 0;
}


extern "C" int msgCmdNewPage(MsgWin *arg0)
{
    int temp_a3;
    int temp_v0;
    int temp_v0_2;

    if (arg0->m_clearOnPage == 1) {
        sceneClearPage(&arg0->m_system->m_scene, arg0->m_no);
    }
    arg0->m_curX = msgGetLineX(arg0);
    arg0->m_curY = 0;
    arg0->m_fastPace = 0;
    arg0->m_skipPace = 0;
    arg0->m_canSkipPace = 0;
    if (arg0->m_flg == 1) {
        temp_v0 = msgCountLines(arg0, arg0->m_str + arg0->m_pos);
        arg0->m_unk80 = temp_v0;
        temp_a3 = arg0->m_top + msgGetTopY(arg0, arg0->m_pitch, temp_v0, arg0->m_h);
        arg0->m_y = temp_a3;
        sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, temp_a3, arg0->m_z);
    } else {
        temp_v0_2 = arg0->m_top;
        arg0->m_y = temp_v0_2;
        sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, temp_v0_2, arg0->m_z);
    }
    return 1;
}

extern "C" int func_00185954()
{
    return 0;
}


extern "C" int msgCmdPace(MsgWin *arg0)
{
    int v;
    int n = msgReadNumber(arg0, arg0->m_str + arg0->m_pos, &v);
    int c;

    arg0->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    c = v;
    if (c == 0) {
        arg0->m_isPaced = 0;
    } else {
        arg0->m_isPaced = 1;
    }
    arg0->m_paceLen = c;
    arg0->m_paceCount = c;
    return 0;
}

extern "C" int msgLenPace(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdPaceSkip(MsgWin *arg0)
{
    int v;
    int n = msgReadNumber(arg0, arg0->m_str + arg0->m_pos, &v);
    int c;

    arg0->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    c = v;
    if (c == 0) {
        arg0->m_isPaced = 0;
        arg0->m_canSkipPace = 0;
    } else {
        arg0->m_isPaced = 1;
        arg0->m_canSkipPace = 1;
    }
    arg0->m_paceLen = c;
    arg0->m_paceCount = c;
    return 0;
}

extern "C" int msgLenPaceSkip(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdColor(MsgWin *self)
{
    int v;
    if (self->m_str[self->m_pos] == 'g') {
        self->m_pos++;
        int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
        self->m_pos += n;
        if (n <= 0) {
            return 0;
        }
        v = *(D_007B205C->m_var + v);
    } else {
        int n = msgReadHex(self, self->m_str + self->m_pos, &v);
        self->m_pos += n;
        if (n <= 0) {
            return 0;
        }
    }
    self->m_colorIdx = v;
    return 0;
}

extern "C" int msgLenColor(MsgWin *arg0, unsigned char *arg1, int *arg2)
{
    int v;

    if (*arg1 == 0x67) {
        int n = 1;
        *arg2 = n;
        *arg2 += msgReadNumber(arg0, (const char *)(arg1 + n), &v);
    } else {
        *arg2 = msgReadHex(arg0, (const char *)arg1, &v);
    }
    return 0;
}

extern "C" int msgCmdCenter(MsgWin *arg0)
{
    arg0->m_alignCenter = 1;
    arg0->m_curX = msgGetLineX(arg0);
    func_001856FC(arg0);
    return 0;
}


extern "C" int msgLenCenter(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdMiddle(MsgWin *arg0)
{
    int temp_a3;
    int temp_v0;

    arg0->m_flg = 1;
    temp_v0 = msgCountLines(arg0, arg0->m_str + arg0->m_pos);
    arg0->m_unk80 = temp_v0;
    temp_a3 = arg0->m_top + msgGetTopY(arg0, arg0->m_pitch, temp_v0, arg0->m_h);
    arg0->m_y = temp_a3;
    sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, temp_a3, arg0->m_z);
    return 0;
}

extern "C" int msgLenMiddle(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdTop(MsgWin *arg0)
{
    int temp_v1;

    arg0->m_flg = 0;
    temp_v1 = arg0->m_top;
    arg0->m_y = temp_v1;
    sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, temp_v1, arg0->m_z);
    return 0;
}

extern "C" int msgLenTop(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdLeft(MsgWin *arg0)
{
    arg0->m_alignCenter = 0;
    arg0->m_curX = msgGetLineX(arg0);
    func_001856FC(arg0);
    return 0;
}


extern "C" int msgLenLeft(MsgWin *self, const char *theStr, int *theLen)
{
    *theLen = 0;
    return 0;
}


extern "C" int msgCmdItemName(MsgWin *self)
{
    int v;
    if (self->m_str[self->m_pos] == 'g') {
        self->m_pos++;
        int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
        self->m_pos += n;
        if (n <= 0) {
            return 0;
        }
        v = *(D_007B205C->m_var + v);
    } else {
        int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
        self->m_pos += n;
        if (n <= 0) {
            return 0;
        }
    }
    char *s = msgGetItemName(self, v);
    self->m_subPos = 0;
    self->m_str104 = s;
    return 0;
}

extern "C" int msgLenItemName(MsgWin *self, const unsigned char *theStr, int *theLen)
{
    int v;
    int n;
    if (*theStr == 'g') {
        *theLen = 1;
        n = msgReadNumber(self, (const char *)(theStr + *theLen), &v);
        *theLen += n;
        if (n <= 0) {
            return 0;
        }
        v = *(D_007B205C->m_var + v);
    } else {
        n = msgReadNumber(self, (const char *)theStr, &v);
        *theLen = n;
        if (n <= 0) {
            return 0;
        }
    }
    char *s = msgGetItemName(self, v);
    self->m_unk100 = 0;
    self->m_str108 = s;
    return 0;
}

extern "C" int msgCmdWideDigits(MsgWin *self)
{
    char buf[32];
    memset(self->m_str104, 0, 0x20);
    int n = msgReadDigits(self, self->m_str + self->m_pos, buf);
    if (n < 0) {
        return 0;
    }
    self->m_pos += n;
    for (int i = 0; i < n; i++) {
        self->m_buf10C[i * 2] = D_002997D0[buf[i]][0];
        self->m_buf10C[i * 2 + 1] = D_002997D0[buf[i]][1];
    }
    self->m_subPos = 0;
    self->m_str104 = self->m_buf10C;
    return 0;
}

extern "C" int msgLenWideDigits(MsgWin *self, const char *theStr, int *theLen)
{
    char buf[32];
    int n = msgReadDigits(self, theStr, buf);
    if (n < 0) {
        return 0;
    }
    *theLen += n;
    for (int i = 0; i < n; i++) {
        self->m_buf10C[i * 2] = D_002997D0[buf[i]][0];
        self->m_buf10C[i * 2 + 1] = D_002997D0[buf[i]][1];
    }
    self->m_subPos = 0;
    self->m_str104 = self->m_buf10C;
    return 0;
}

extern "C" int msgCmdWait(MsgWin *arg0)
{
    int v;
    int n = msgReadNumber(arg0, arg0->m_str + arg0->m_pos, &v);
    int c;

    arg0->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    c = v;
    if (c == 0) {
        arg0->m_isWaiting = 0;
    } else {
        arg0->m_isWaiting = 1;
    }
    arg0->m_waitLen = c;
    arg0->m_waitCount = c;
    return 1;
}

extern "C" int msgLenWait(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdTallLines(MsgWin *arg0)
{
    int temp_v0_2;
    int value;
    int temp_a2;
    int temp_a3;
    int temp_v0;
    int temp_v0_3;

    temp_v0 = msgReadNumber(arg0, arg0->m_str + arg0->m_pos, &value);
    temp_a2 = arg0->m_pos + temp_v0;
    arg0->m_pos = temp_a2;
    if (temp_v0 > 0) {
        arg0->m_unk24 = value;
        if (value == 0) {
            temp_v0_2 = arg0->m_top;
            arg0->m_flg = 0;
            arg0->m_y = temp_v0_2;
            sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, temp_v0_2, arg0->m_z);
        } else {
            arg0->m_pitch = 0x26;
            arg0->m_flg = 1;
            temp_v0_3 = msgCountLines(arg0, arg0->m_str + temp_a2);
            arg0->m_unk80 = temp_v0_3;
            temp_a3 = arg0->m_top + msgGetTopY(arg0, arg0->m_pitch, temp_v0_3, arg0->m_h);
            arg0->m_y = temp_a3;
            sceneSetWindowPos(&arg0->m_system->m_scene, arg0->m_no, arg0->m_x, temp_a3, arg0->m_z);
        }
        func_001856F4(arg0, arg0->m_unk24);
        func_001856FC(arg0);
        return 0;
    }
    return 0;
}

extern "C" int msgLenTallLines(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdPenX(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n > 0) {
        self->m_curX = v;
    }
    return 0;
}


extern "C" int msgLenPenX(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdPenY(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n > 0) {
        self->m_curY = v;
    }
    return 0;
}


extern "C" int msgLenPenY(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdWindowX(MsgWin *self)
{
    int result = 0;
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return result;
    }
    else
    {
        self->m_baseX = v;
        self->m_x = v;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, v, self->m_y, self->m_z);
        func_001856FC(self);
        msgPlaceNextIcon(self);
        msgPlaceKeyIcon(self);
        msgPlaceInlineIcon(self);
        return result;
    }
}

extern "C" int msgLenWindowX(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdWindowY(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    int result = 0;
    if (n > 0) {
        self->m_top = v;
        self->m_y = v;
        sceneSetWindowPos(&self->m_system->m_scene, self->m_no, self->m_x, v, self->m_z);
        func_001856FC(self);
        msgPlaceNextIcon(self);
        msgPlaceKeyIcon(self);
        msgPlaceInlineIcon(self);
        return result;
    }
    return result;
}

extern "C" int msgLenWindowY(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdFixedStep(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);

    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_fixedStep = v;
    sceneSetWindowFixedStep(&self->m_system->m_scene, self->m_no, v);
    return 0;
}


extern "C" int msgLenFixedStep(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdPropStep(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);

    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_propStep = v;
    sceneSetWindowPropStep(&self->m_system->m_scene, self->m_no, v);
    return 0;
}


extern "C" int msgLenPropStep(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdFadeIn(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    sceneFadeInWindow(&self->m_system->m_scene, self->m_no, v, 0, 0x80);
    S2dMes *s2d = messageSprites(&D_006FBD80);
    S2dMes *sub = s2d;
    msg6624_set(sub, 0, v);
    msg6624_set(sub, 2, v);
    msg6624_set(sub, 1, v);
    return 0;
}

extern "C" int msgLenFadeIn(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdFadeOut(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    sceneFadeOutWindow(&self->m_system->m_scene, self->m_no, v, 0, 0x80);
    S2dMes *s2d = messageSprites(&D_006FBD80);
    S2dMes *sub = s2d;
    s2dMesFadeOut(sub, 0, v);
    s2dMesFadeOut(sub, 2, v);
    s2dMesFadeOut(sub, 1, v);
    return 0;
}

extern "C" int msgLenFadeOut(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdSkipNumber(MsgWin *self)
{
    int v;
    self->m_pos += msgReadNumber(self, self->m_str + self->m_pos, &v);
    return 0;
}


extern "C" int msgLenSkipNumber(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdFadeBar(MsgWin *arg0)
{
    int v;
    int n = msgReadNumber(arg0, arg0->m_str + arg0->m_pos, &v);

    arg0->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    S2dMes *s2d = messageSprites(&D_006FBD80);
    s2dMesFadeOut(s2d, 3, v);
    return 0;
}

extern "C" int msgLenFadeBar(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdVoice(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    if (self->m_id != -1) {
        sndStopStream(&D_007B2580, self->m_id);
        self->m_id = -1;
    }
    self->m_id = gamSndPlayStreamAt((GamSndMan *)(getGamSnd(&D_007812C0)), v, -1, 0, 0, 0);
    return 0;
}

extern "C" int msgLenVoice(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdStopVoice(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    if (self->m_id == -1) {
        return 0;
    }
    sndStopStream(&D_007B2580, self->m_id);
    self->m_id = -1;
    return 0;
}

extern "C" int msgLenStopVoice(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdSpaceWidth(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);

    self->m_pos += n;
    if (n > 0) {
        self->m_step = v;
        return 1;
    }
    return 0;
}

extern "C" int msgLenSpaceWidth(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    int n = msgReadNumber(self, theStr, &v);
    *theLen += n;
    return n > 0;
}


extern "C" int msgCmdLineHeight(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_pitch = v;
    if (self->m_flg == 1) {
        int a = msgCountLines(self, self->m_str + self->m_pos);
        self->m_unk80 = a;
        int y = self->m_top + msgGetTopY(self, self->m_pitch, a, (unsigned int)self->m_h);
        self->m_y = y;
        sceneSetWindowPos(&self->m_system->m_scene, (unsigned int)self->m_no, self->m_x, y, self->m_z);
    }
    return 0;
}

extern "C" int msgLenLineHeight(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen += msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdHasNumber(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    return n > 0;
}


extern "C" int msgLenHasNumber(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    int n = msgReadNumber(self, theStr, &v);
    *theLen += n;
    return n > 0;
}


extern "C" int msgCmdHold(MsgWin *self)
{
    self->m_held = self->m_held != 1;
    return 1;
}


extern "C" int func_00186D0C()
{
    return 1;
}


extern "C" int msgCmdWaitKey(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_waitKey = 1;
    self->m_keyIconTrack = v;
    if (v == 0) {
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
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgShowIconAtLine(MsgWin *self, const char *arg1, int *arg2, int arg3)
{
    int v = 3;
    int y = arg3 * 20 + 0x11C;
    *arg2 = msgReadNumber(self, arg1, &v);
    self->m_keyIconMode = 0;
    msgShowKeyIcon(self, 0);
    self->m_showNextIcon = 0;
    S2dMes *s2d = messageSprites(&D_006FBD80);
    s2dMesSetOffset(s2d, 2, 0, 0);
    s2dMesSetPos(s2d, 2, 0xEC * 0x10, y * 0x10);
    int n = v;
    s2dMesClearFlag2(s2d, 2);
    s2dMesResetColor(s2d, 2);
    s2dMesSetShown(s2d, 2, 1);
    s2dMesSetAnimated(s2d, 2, 1);
    s2dMesSetTrackNo(s2d, 2, (n <= 0) ? 0 : (n - 1));
    return 0;
}

extern "C" int msgCmdNextIcon(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_nextIconTrack = v;
    if (v == 0) {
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
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdWaitKeyFoot(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_waitKey = 1;
    self->m_nextIconTrack = v;
    if (v == 0) {
        msgShowNextIcon(self, 0);
    } else {
        msgShowNextIcon(self, 1);
    }
    self->m_keyIconMode = 2;
    return 1;
}

extern "C" int msgLenWaitKeyFoot(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdInlineIcon(MsgWin *self)
{
    int v;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_inlineIconTrack = v;
    if (v == 0) {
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
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdScroll(MsgWin *self)
{
    int value;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &value);
    self->m_pos += n;
    if (n <= 0) {
        return 0;
    }
    self->m_isScrolling = 1;
    int lines = value % 10;
    int frames = value / 10;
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
    int v;
    *theLen = msgReadNumber(self, theStr, &v);
    return 0;
}


extern "C" int msgCmdProportional(MsgWin *self)
{
    self->m_useProp = 1;
    sceneSetWindowUseProp(&self->m_system->m_scene, self->m_no, 1);
    return 0;
}


extern "C" int func_0018728C()
{
    return 0;
}


extern "C" int msgCmdFixed(MsgWin *self)
{
    self->m_useProp = 0;
    sceneSetWindowUseProp(&self->m_system->m_scene, self->m_no, 0);
    return 0;
}


extern "C" int func_001872CC()
{
    return 0;
}


extern "C" int msgCmdVariable(MsgWin *self)
{
    int v;
    char *buf = self->m_buf10C;
    int n = msgReadNumber(self, self->m_str + self->m_pos, &v);
    self->m_pos += n;
    if (n < 0) {
        return 0;
    }
    v = *(D_007B205C->m_var + v);
    sprintf(buf, D_002F7200, v);
    self->m_str104 = buf;
    self->m_subPos = 0;
    return 0;
}

extern "C" int msgLenVariable(MsgWin *self, const char *theStr, int *theLen)
{
    int v;
    int n = msgReadNumber(self, theStr, &v);
    *theLen += n;
    if (n < 0) {
        return 0;
    }
    v = *(D_007B205C->m_var + v);
    sprintf(self->m_buf10C, D_002F7200, v);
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
    MsgWin *p = windows;
    // The original keeps the two-window loop counter in s1.
    register int i PS2_REG("$17") = 1;
    for (; i >= 0; i--) {
        msgWinOpen(p);
        p++;
    }
    return 0;
}

extern "C" int msgWinCloseAll(MsgWin *windows)
{
    MsgWin *p = windows;
    // The original keeps the two-window loop counter in s1.
    register int i PS2_REG("$17") = 1;
    for (; i >= 0; i--) {
        msgWinClose(p);
        p++;
    }
    return 0;
}

extern "C" int msgWinStepAll(MsgWin *windows)
{
    MsgWin *p = windows;
    // The original keeps the two-window loop counter in s1.
    register int i PS2_REG("$17") = 1;
    for (; i >= 0; i--) {
        msgWinStep(p);
        p++;
    }
    return 0;
}

extern "C" void msgWinShowText(MsgWin *windows, int id, const char *text, int theFlag)
{
    if (id >= 0) {
        int slot = 0x378;
        for (int i = 0; i < 2; i++) {
            if (id == ((MsgWinPair *)windows)->m_win[i].m_no) return;
        }
        for (int i = 0; i < 2; i++) {
            if (((MsgWinPair *)windows)->m_win[i].m_idle == 1) {
                slot = i;
                break;
            }
        }
        if (slot != 0x378) msgWinSetText(&((MsgWinPair *)windows)->m_win[slot], id, (char *)text, theFlag);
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

INCLUDE_RODATA("asm/nonmatchings/msg/msgman", D_002F73E4);
