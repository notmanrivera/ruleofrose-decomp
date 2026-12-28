// unk/001B64C4.h: Item menu sub-screen state layout recovered from
// unk/001B64C4.cpp accesses.
#ifndef UNK_001B64C4_H
#define UNK_001B64C4_H

#include "target.h"
#include "mnu/mnucommon.h"
#include "bed/bedpad.h"

struct GamItemStock;

struct MnuItemViewBase1 {
    int m_open;                        // +0x0000
}; // size 0x4

// The view proper, 4 bytes into MnuItemView: mnuItemRunExtra reads m_selItems
// through this base (this + 4). Offsets are from the base: add 4 for the
// offset in MnuItemView.
struct MnuItemViewBase2 {
    union {
        int m_cursor[10];               // +0x0000..+0x0027: the cursor of each list
        struct {
            int m_unk04;                        // +0x0000
            int m_curSlot;                      // +0x0004
            int m_pad0C[2];                     // +0x0008..+0x000F
            int m_choice0;                      // +0x0010
            int m_pad18[2];                     // +0x0014..+0x001B
            int m_selRes;                       // +0x001C
            int m_optCursor;                        // +0x0020
            int m_choice1;                      // +0x0024
        };
    };
    unsigned char m_pad2C[0x2C];        // +0x0028..+0x0053
    int m_state;                        // +0x0054
    unsigned int m_subState;            // +0x0058
    int m_prevState[14];                // +0x005C..+0x0093
    MnuRpk m_rpk0;                      // +0x0094..+0x097F
    MnuRpk m_rpk1;                      // +0x0980..+0x126B
    MnuRpk m_rpk2;                      // +0x126C..+0x1B57
    int m_sys;                      // +0x1B58
    int m_unk1B60;                      // +0x1B5C
    MnuSub104 m_select;                 // +0x1B60..+0x1C63
    unsigned char m_pad1C68[0x778];     // +0x1C64..+0x23DB
    int m_param;                      // +0x23DC
    int m_pad23E4[13];                  // +0x23E0..+0x2413
    int m_smellEnabled;                      // +0x2414
    int m_dogEnabled;                      // +0x2418
    int m_scentShown;                      // +0x241C: 1 while the gun's round counters are lit
    int m_equipIdx;                     // +0x2420
    int m_weaponIdx;                    // +0x2424
    int m_item13;                       // +0x2428
    int m_item12;                       // +0x242C
    GamItemStock *m_slotPtrs[14];            // +0x2430..+0x2467
    int m_dropShown;                      // +0x2468
    int m_dropMode;                      // +0x246C
    int m_pad2474[6];                   // +0x2470..+0x2487
    int m_didDrop;                      // +0x2488
    int m_pad2490[5];                   // +0x248C..+0x249F
    unsigned char m_selLines[0x200];    // +0x24A0..+0x269F
    int m_selItems[16];                 // +0x26A0..+0x26DF
    int m_optSpr[6];                    // +0x26E0..+0x26F7: sprites of the options shown, -1 after the last
    int m_giftWin;                      // +0x26F8: window of the gift question
    unsigned int m_texHandle;           // +0x26FC
    int m_fadeTimer;                    // +0x2700

    inline int optSpr(int idx) { return m_optSpr[idx]; }
    inline int nextOptSpr(int idx) { return m_optSpr[idx + 1]; }
}; // size 0x2704

struct MnuItemView : public MnuItemViewBase1, public MnuItemViewBase2 {
}; // size 0x2708

STATIC_ASSERT(sizeof(MnuItemView) == 0x2708, MnuItemView_size);

#endif // UNK_001B64C4_H
