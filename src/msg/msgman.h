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
    int m_unk04; // +0x004
    int m_open; // +0x008
    int m_unk0C; // +0x00C
    MagSystem * m_system; // +0x010
    int m_unk14; // +0x014
    char * m_str; // +0x018
    int m_pos; // +0x01C
    int m_unk20; // +0x020
    int m_unk24; // +0x024
    int m_id; // +0x028: handle of the sound a message command started (gamSndPlayStreamAt), stopped with sndStopStream; -1 = none
    int m_unk2C; // +0x02C
    int m_unk30; // +0x030
    int m_unk34; // +0x034
    int m_unk38; // +0x038: text cursor x, advanced per character
    int m_unk3C; // +0x03C: text cursor y, += m_pitch on a new line
    int m_step; // +0x040: x advance for a one-byte character; m_w - m_step puts the cursor at the right edge
    int m_pitch; // +0x044: line height (default 0x26), added to the cursor y on a new line
    int m_unk48; // +0x048
    int m_unk4C; // +0x04C
    int m_unk50; // +0x050: window base x, set with m_x by a command
    int m_top; // +0x054: window base y; m_y is m_top, or m_top plus the text height when m_flg == 1
    int m_unk58; // +0x058
    int m_x; // +0x05C: window x passed to sceneSetWindowPos
    int m_y; // +0x060: window y passed to sceneSetWindowPos
    int m_z; // +0x064: window z passed to sceneSetWindowPos
    int m_w; // +0x068: text area width (default 0x9C)
    int m_unk6C; // +0x06C
    int m_unk70; // +0x070
    int m_unk74; // +0x074
    int m_unk78; // +0x078
    int m_unk7C; // +0x07C
    int m_unk80; // +0x080
    int m_flg; // +0x084: 1 = place the window at m_top plus the height of the text (func_001857C8)
    int m_unk88; // +0x088
    int m_unk8C; // +0x08C
    int m_unk90; // +0x090
    int m_isWaiting; // +0x094
    int m_waitCount; // +0x098
    int m_waitLen; // +0x09C
    int m_unkA0; // +0x0A0
    int m_unkA4; // +0x0A4
    int m_unkA8; // +0x0A8
    int m_unkAC; // +0x0AC
    int m_unkB0; // +0x0B0
    int m_unkB4; // +0x0B4
    int m_unkB8; // +0x0B8
    int m_unkBC; // +0x0BC
    int m_unkC0; // +0x0C0
    int m_unkC4; // +0x0C4
    int m_unkC8; // +0x0C8
    int m_unkCC; // +0x0CC
    int m_unkD0; // +0x0D0
    int m_unkD4; // +0x0D4
    int m_unkD8; // +0x0D8
    int m_unkDC; // +0x0DC
    int m_isScrolling; // +0x0E0
    int m_scrollFrames; // +0x0E4
    int m_scrollLines; // +0x0E8
    float m_scrollSpeed; // +0x0EC
    int m_scrollPos; // +0x0F0
    int m_scrollDist; // +0x0F4
    int m_scrollCount; // +0x0F8
    int m_unkFC; // +0x0FC
    int m_unk100; // +0x100
    char * m_str104; // +0x104
    char * m_str108; // +0x108
    char m_buf10C[0x20];               // +0x10C
    Command m_commands[41];            // +0x12C
    Parser m_parsers[41];              // +0x274
    MsgWin() asm("func_0018330C");
    ~MsgWin() asm("func_00183B24");
    int func_00184128(MagMsgReq *) asm("func_00184128");
};
struct MsgQueue {
    int m_wpos;                        // +0x00
    int m_pos;                         // +0x04
    int m_used;                        // +0x08
    int m_unk0C;                       // +0x0C
    int m_size;                        // +0x10
    char m_unk14[0x2C];                // +0x14
    char m_buf[1];                     // +0x40: variable-sized queue storage
};
// Text substitution request consumed by func_00184128.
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

// The two windows a menu holds (func_001874F4 looks for a free one).
struct MsgWinPair {
    MsgWin m_win[2];
};
STATIC_ASSERT(sizeof(MsgWinPair) == 0x778, MsgWinPair_size);
extern "C" const char *func_001832E8(unsigned int);

// Shows theText in the first free window of theWins[2] as window theWinNo,
// unless one already is (msg/msgman.cpp). Every matched caller passes the
// fourth argument.
extern "C" void func_001874F4(MsgWin *theWins, int theWinNo, const char *theText, int theFlag);

// The two message windows of theWins[2] (msg/msgman.cpp): func_0018741C calls
// func_00183BB8 on each, func_00187464 func_00183C4C.
extern "C" int func_0018741C(MsgWin *theWins);
extern "C" int func_00187464(MsgWin *theWins);

// Of the two windows theWins[2], the one numbered theWinNo (mcd/mcdman.cpp):
// bit 0 set when its m_unk04 is 0, bit 1 when its m_unk20 is 1; 0 when
// neither window has that number or theWinNo < 0.
extern "C" int msgWinGetState(MsgWin *theWins, int theWinNo);

// Calls func_00184008 on both message windows of theWins[2] (msg/msgman.cpp).
extern "C" int func_001874AC(MsgWin *theWins);

// MsgWin's destructor (~MsgWin above) by its C name, for the array delete loops.
extern "C" void func_00183B24(MsgWin *self, int theFlags);

#endif
