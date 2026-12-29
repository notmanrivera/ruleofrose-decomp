// mnu/mnudlg.h: MnuSelect (0x1A0950..0x1A1243, sizeof 0x104),
// MnuMcd (0x1A1244..0x1A4BD7, memory card manager, sizeof 0x1400),
// and MnuDlgObj (0x1A4BD8..0x1A4E87, continues in mnu/mnusvld.cpp).
//
// Evidence:
// - Source filename literal "mnu/mnudlg.cpp" in mnuDlgAllocLines (BedMemory::alloc).
// - MnuMcd embeds a card sub-object at +0x00C0 (ctor mcdCtor, dtor
//   mcdDtor, size 0xAC0; dir count at +0x90, 0x40-byte entries at +0x1C0)
//   and two MnuMsgWin at +0x0B80..+0x12F7 (ctor msgWinCtor, dtor msgWinDtor).
// - MnuDlgObj embeds two MnuMsgWin at +0x0054..+0x07CB and calls mnuDlgClear
//   / mnuDlgClose from its ctor/dtor (mnuDlgCtor / mnuDlgDtor).
#ifndef MNU_MNUDLG_H
#define MNU_MNUDLG_H

#include "mnu/mnucommon.h"
#include "mcd/mcdman.h"

class BedPad;

typedef sceMcTblGetDir MnuMcdDirEnt;
typedef McdMan MnuMcdCard;

struct MnuMcdBody {
    int m_open;                         // +0x0000
    int m_active;                       // +0x0004
    int m_cursor[7];                    // +0x0008..0x0023
    int m_step;                         // +0x0024
    int m_mode;                         // +0x0028
    int m_curCmd;                        // +0x002C
    int m_reqCmd;                       // +0x0030
    int m_subStep;                      // +0x0034
    int m_pad38[8];                     // +0x0038..0x0057
    int m_sys;                          // +0x0058
    int m_pad5C[2];                     // +0x005C..0x0063
    int m_unk64;                        // +0x0064
    int m_waitTimer;                        // +0x0068
    int m_pollTick;                        // +0x006C
    int m_pollEnable;                        // +0x0070
    int m_port;                         // +0x0074
    int m_portState[2];                 // +0x0078..0x007F
    int m_pad80[2];                     // +0x0080..0x0087
    int m_checkBothPorts;                        // +0x0088
    int m_opState;                        // +0x008C
    int m_reqOp;                        // +0x0090
    unsigned char m_pad94[0x2C];        // +0x0094..0x00BF
    MnuMcdCard m_card;                  // +0x00C0..0x0B7F
    inline ~MnuMcdBody() {}
}; // size 0x0B80

struct MnuMcdMsgWins {
    MnuMsgWin m_msgWin[2];           // +0x0000..0x0777 (at +0x0B80 in MnuMcd)
    inline ~MnuMcdMsgWins() {}
}; // size 0x0778

struct MnuMcd : public MnuMcdBody, public MnuMcdMsgWins {
    int m_cardStatus;                   // +0x12F8: McdMan status last read
    int m_cardStart;                    // +0x12FC: what the last McdMan command returned
    int m_winId0;                       // +0x1300
    int m_winId1;                       // +0x1304
    int m_saveSize;                     // +0x1308
    int m_saveBuf;                      // +0x130C
    char m_dirName[0x40];               // +0x1310..0x134F
    char m_fileName[0x40];              // +0x1350..0x138F
    int m_result;                       // +0x1390
    int m_pad1394[6];                   // +0x1394..0x13AB
    int m_statusFlags;                  // +0x13AC
    int m_slotState;                    // +0x13B0
    int m_subState;                     // +0x13B4
    int m_textKind;                      // +0x13B8
    int m_busy;                         // +0x13BC
    int m_decided;                      // +0x13C0: the button was pressed; wait for the card check to end
    unsigned char m_pad13C4[0x3C];      // +0x13C4..0x13FF

    MnuMcd() asm("mnuMcdCtor");
    ~MnuMcd() asm("mnuMcdDtor");
}; // size 0x1400

// The same constructor and destructor called as plain functions, by code that
// builds or tears down an MnuMcd by hand (theFlags: gcc 2.96's delete flags).
extern "C" void mnuMcdCtor(MnuMcd *self);
extern "C" void mnuMcdDtor(MnuMcd *self, int theFlags);

struct MnuDlgObjBody {
    int m_open;                         // +0x000
    unsigned char m_pad04[0x38];        // +0x004..0x03B
    int m_step;                         // +0x03C
    int m_mode;                         // +0x040
    int m_subStep;                      // +0x044
    int m_pad48[3];                     // +0x048..0x053
    inline ~MnuDlgObjBody() {}
}; // size 0x054

struct MnuDlgObjMsgWins {
    MnuMsgWin m_msgWin[2];           // +0x000..0x777 (at +0x054 in MnuDlgObj)
    inline ~MnuDlgObjMsgWins() {}
}; // size 0x778

struct MnuDlgObj : public MnuDlgObjBody, public MnuDlgObjMsgWins {
    int m_sys;                          // +0x7CC
    int m_winId;                        // +0x7D0
    int m_result;                       // +0x7D4
    int m_active;                       // +0x7D8
    int m_arg3;                         // +0x7DC
    int m_arg4;                         // +0x7E0
    int m_arg5;                         // +0x7E4
    int m_arg6;                         // +0x7E8
    int m_pad7EC[2];                    // +0x7EC..0x7F3
    char *m_titleLines[16];             // +0x7F4..0x833
    char *m_bodyLines[16];              // +0x834..0x873

    MnuDlgObj() asm("mnuDlgCtor");
    ~MnuDlgObj() asm("mnuDlgDtor");
}; // size 0x874

typedef char MnuMcd_size_check[sizeof(MnuMcd) == 0x1400 ? 1 : -1];
typedef char MnuDlgObj_size_check[sizeof(MnuDlgObj) == 0x874 ? 1 : -1];

extern "C" void mnuMcdSetSaveArgs(MnuMcd *arg0, const char *dir, const char *file, int size, void *buf, int, void *);
// The memory-card dialog's per-frame input (mnuMcdRun on a non-const pad).
extern "C" int mnuMcdStep(MnuMcd *self, const BedPad *thePad);

#endif
