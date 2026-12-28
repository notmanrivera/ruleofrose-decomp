// msg/msgman.h: message windows, their command handlers, and the input queue.
// Member-function pointer tables at +0x12C and +0x274 each contain 41 entries:
// the original rodata stores {delta=0, index=-1, function address} per entry.
#ifndef MSG_MSGMAN_H
#define MSG_MSGMAN_H
#include "ror.h"
class MagSystem;
struct MagMsgReq;
struct MsgWin {
    typedef int (MsgWin::*Command)();
    typedef int (MsgWin::*Parser)(const char *, int *);
    int m_no; // +0x000
    int m_idle; // +0x004
    int m_open; // +0x008
    int m_hasGeom; // +0x00C
    MagSystem * m_system; // +0x010
    int m_active; // +0x014
    char * m_str; // +0x018
    int m_pos; // +0x01C
    int m_held; // +0x020
    int m_unk24; // +0x024
    int m_id; // +0x028: handle of the sound a message command started (gamSndPlayStreamAt), stopped with sndStopStream; -1 = none
    int m_clearOnPage; // +0x02C
    int m_useProp; // +0x030
    int m_alignCenter; // +0x034
    int m_curX; // +0x038: text cursor x, advanced per character
    int m_curY; // +0x03C: text cursor y, += m_pitch on a new line
    int m_step; // +0x040: x advance for a one-byte character; m_w - m_step puts the cursor at the right edge
    int m_pitch; // +0x044: line height (default 0x26), added to the cursor y on a new line
    int m_inlineX; // +0x048
    int m_inlineY; // +0x04C
    int m_baseX; // +0x050: window base x, set with m_x by a command
    int m_top; // +0x054: window base y; m_y is m_top, or m_top plus the text height when m_flg == 1
    int m_baseZ; // +0x058
    int m_x; // +0x05C: window x passed to sceneSetWindowPos
    int m_y; // +0x060: window y passed to sceneSetWindowPos
    int m_z; // +0x064: window z passed to sceneSetWindowPos
    int m_w; // +0x068: text area width (default 0x9C)
    int m_h; // +0x06C
    int m_texLeft; // +0x070
    int m_texTop; // +0x074
    int m_texRight; // +0x078
    int m_texBottom; // +0x07C
    int m_unk80; // +0x080
    int m_flg; // +0x084: 1 = place the window at m_top plus the height of the text (msgGetTopY)
    int m_fixedStep; // +0x088
    int m_propStep; // +0x08C
    int m_colorIdx; // +0x090
    int m_isWaiting; // +0x094
    int m_waitCount; // +0x098
    int m_waitLen; // +0x09C
    int m_isPaced; // +0x0A0
    int m_skipPace; // +0x0A4
    int m_canSkipPace; // +0x0A8
    int m_paceCount; // +0x0AC
    int m_paceLen; // +0x0B0
    int m_fastPace; // +0x0B4
    int m_unkB8; // +0x0B8
    int m_fastPaceLen; // +0x0BC
    int m_waitKey; // +0x0C0
    int m_keyIconMode; // +0x0C4
    int m_showKeyIcon; // +0x0C8
    int m_keyIconTrack; // +0x0CC
    int m_showNextIcon; // +0x0D0
    int m_nextIconTrack; // +0x0D4
    int m_showInlineIcon; // +0x0D8
    int m_inlineIconTrack; // +0x0DC
    int m_isScrolling; // +0x0E0
    int m_scrollFrames; // +0x0E4
    int m_scrollLines; // +0x0E8
    float m_scrollSpeed; // +0x0EC
    int m_scrollPos; // +0x0F0
    int m_scrollDist; // +0x0F4
    int m_scrollCount; // +0x0F8
    int m_subPos; // +0x0FC
    int m_unk100; // +0x100
    char * m_str104; // +0x104
    char * m_str108; // +0x108
    char m_buf10C[0x20];               // +0x10C
    Command m_commands[41];            // +0x12C
    Parser m_parsers[41];              // +0x274
    MsgWin() asm("msgWinCtor");
    ~MsgWin() asm("msgWinDtor");
    int msgExpand(MagMsgReq *) asm("msgExpand");
};
struct MsgQueue {
    int m_wpos;                        // +0x00
    int m_pos;                         // +0x04
    int m_used;                        // +0x08
    int m_hasHeader;                       // +0x0C
    int m_size;                        // +0x10
    char m_unk14[0x2C];                // +0x14
    char m_buf[1];                     // +0x40: variable-sized queue storage
};
// Text substitution request consumed by msgExpand.
struct MagMsgReq {
    int m_param[16];                   // +0x00
    const char *m_source;                     // +0x40
    char *m_buf;                       // +0x44
    int m_size;                     // +0x48
};
STATIC_ASSERT(sizeof(MagMsgReq) == 0x4C, MagMsgReq_size);
typedef MsgWin MagMsgWork;
typedef MsgQueue RingBuf;
struct MsgNameEnt { int id; char *name; };
STATIC_ASSERT(sizeof(MsgWin::Command) == 8, MsgWin_Command_size);
STATIC_ASSERT(sizeof(MsgWin::Parser) == 8, MsgWin_Parser_size);
STATIC_ASSERT(sizeof(MsgWin) == 0x3BC, MsgWin_size);

// The two windows a menu holds (msgWinShowText looks for a free one).
struct MsgWinPair {
    MsgWin m_win[2];
};
STATIC_ASSERT(sizeof(MsgWinPair) == 0x778, MsgWinPair_size);
extern "C" const char *msgGetText(unsigned int);

// Shows theText in the first free window of theWins[2] as window theWinNo,
// unless one already is (msg/msgman.cpp). Every matched caller passes the
// fourth argument.
extern "C" void msgWinShowText(MsgWin *theWins, int theWinNo, const char *theText, int theFlag);

// The two message windows of theWins[2] (msg/msgman.cpp): msgWinOpenAll calls
// msgWinOpen on each, msgWinCloseAll msgWinClose.
extern "C" int msgWinOpenAll(MsgWin *theWins);
extern "C" int msgWinCloseAll(MsgWin *theWins);

// Of the two windows theWins[2], the one numbered theWinNo (mcd/mcdman.cpp):
// bit 0 set when its m_idle is 0, bit 1 when its m_held is 1; 0 when
// neither window has that number or theWinNo < 0.
extern "C" int msgWinGetState(MsgWin *theWins, int theWinNo);

// Calls msgWinStep on both message windows of theWins[2] (msg/msgman.cpp).
extern "C" int msgWinStepAll(MsgWin *theWins);

// MsgWin's destructor (~MsgWin above) by its C name, for the array delete loops.
extern "C" void msgWinDtor(MsgWin *self, int theFlags);

#endif
