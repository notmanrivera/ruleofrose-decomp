#ifndef UNK_001A6830_H
#define UNK_001A6830_H

// Menu classes implemented in unk/001A6830.cpp (embedded at +0x40 in MagLifeMenu*):
//   MnuTitle (0x1A90EC..0x1AB473) — MagLifeMenuTitle
//   MnuOpt   (0x1AB474..0x1AD6B3) — MagLifeMenuOpt
//   MnuBoard (0x1AD6B4..0x1ADF03) — board viewer
//   MnuMovie (0x1ADF04..0x1AE473) — MagLifeMenuMovie
//   MnuNow   (0x1AE474..0x1AE867) — MagLifeMenuNow
//   MnuItem  (0x1AE868..0x1B64C3) — MagLifeMenuItem

#include "mnu/mnusvld.h"

struct GamItem;

struct MnuBoardTblEnt {
    int m_key;
    const char *m_val;
}; // size 0x08

// Option menu (MagLifeMenuOpt + 0x40, size 0x10E8)
struct MnuOpt {
    int m_open;                         // +0x0000
    int m_cursor[8];                    // +0x0004..0x0023
    int m_max[7];                       // +0x0024..0x003F
    int m_unk40;                        // +0x0040
    int m_step0;                        // +0x0044
    int m_mode;                         // +0x0048
    int m_subStep;                      // +0x004C
    int m_unk50;                        // +0x0050
    int m_unk54;                        // +0x0054
    MnuMsgWin m_msgWin[2];              // +0x0058..0x07CF
    MnuRpk m_rpk;                       // +0x07D0..0x10BB
    int m_sys;                          // +0x10BC
    int m_renderCtx;                    // +0x10C0
    int m_exitDone;                      // +0x10C4
    int m_scene;                        // +0x10C8
    int m_active;                       // +0x10CC
    int m_unk10D0;                      // +0x10D0: 15 when the vibration is switched on
    int m_unk10D4;                      // +0x10D4
    int m_frames;                       // +0x10D8
    int *m_config;                      // +0x10DC: the options' values in GamMan
    int m_winId;                        // +0x10E0
    int m_vibPrimed;                      // +0x10E4
}; // size 0x10E8

// Title menu (MagLifeMenuTitle + 0x40, size 0x56F8)
struct MnuTitle {
    MnuMcd m_mcd;                       // +0x0000..0x13FF
    MnuSvld m_svld;                     // +0x1400..0x3B7F
    MnuOpt m_opt;                       // +0x3B80..0x4C67
    MnuSelect m_sub4C68;                // +0x4C68..0x4D6B
    int m_open;                         // +0x4D6C
    int m_cursor[9];                    // +0x4D70..0x4D93
    int m_max[9];                       // +0x4D94..0x4DB7
    int m_timer;                      // +0x4DB8
    int m_logoIdx;                      // +0x4DBC
    int m_idleFrames;                   // +0x4DC0
    int m_step0;                        // +0x4DC4
    int m_mode;                         // +0x4DC8
    int m_subStep;                      // +0x4DCC
    unsigned char m_pad4DD0[0x1C];      // +0x4DD0
    int m_unk4DEC;                      // +0x4DEC
    MnuRpk m_rpk;                       // +0x4DF0..0x56DB
    int m_sys;                          // +0x56DC
    int m_renderCtx;                    // +0x56E0
    int m_param;                        // +0x56E4
    int m_streamId;                     // +0x56E8
    int m_nextMode;                      // +0x56EC
    int m_scene;                        // +0x56F0
    int m_active;                       // +0x56F4
}; // size 0x56F8

// Board viewer menu (0x1AD6B4..0x1ADF03)
struct MnuBoard {
    MnuMsgWin m_msgWin[2];              // +0x0000..0x0777
    int m_open;                         // +0x0778
    int m_cursor[2];                    // +0x077C..0x0783
    int m_max0;                         // +0x0784
    int m_unk788;                       // +0x0788
    int m_step0;                        // +0x078C
    int m_mode;                         // +0x0790
    int m_subStep;                      // +0x0794
    unsigned char m_pad798[0x08];       // +0x0798
    int m_unk7A0;                       // +0x07A0
    MnuRpk m_rpk;                       // +0x07A4..0x108F
    int m_sys;                          // +0x1090
    int m_renderCtx;                    // +0x1094
    int m_waitDone;                      // +0x1098
    int m_skipClose;                    // +0x109C
    unsigned char m_pad10A0[0x14];      // +0x10A0
    int m_active;                       // +0x10B4
    int m_boardId;                      // +0x10B8
}; // size 0x10BC

// Movie menu (MagLifeMenuMovie + 0x40)
struct MnuMovie {
    int m_open;                         // +0x0000
    int m_cursor[7];                    // +0x0004..0x001F
    int m_max[3];                       // +0x0020..0x002B
    unsigned char m_pad2C[0x10];        // +0x002C
    int m_step0;                        // +0x003C
    int m_mode;                         // +0x0040
    int m_subStep;                      // +0x0044
    unsigned char m_pad48[0x08];        // +0x0048
    int m_unk50;                        // +0x0050
    MnuRpk m_rpk;                       // +0x0054..0x093F
    int m_sys;                          // +0x0940
    int m_renderCtx;                    // +0x0944
    unsigned char m_pad948[0x20];       // +0x0948
    int m_scene;                        // +0x0968
    int m_done;                       // +0x096C
    int m_active;                       // +0x0970
}; // size 0x0974

// Now Loading menu (MagLifeMenuNow + 0x40)
struct MnuNow {
    int m_open;                         // +0x0000
    int m_step0;                        // +0x0004
    int m_mode;                         // +0x0008
    int m_subStep;                      // +0x000C
    int m_unk10;                        // +0x0010
    MnuRpk m_rpk;                       // +0x0014..0x08FF
    int m_sys;                          // +0x0900
    int m_renderCtx;                    // +0x0904
    int m_padDone;                       // +0x0908
    int m_scene;                        // +0x090C
    int m_active;                       // +0x0910
}; // size 0x0914

// Item menu (MagLifeMenuItem + 0x40)
struct MnuItem {
    int m_open;                         // +0x0000
    int m_cursor[10];                   // +0x0004..0x002B
    int m_max[3];                       // +0x002C..0x0037
    unsigned char m_pad38[0x1C];        // +0x0038
    int m_phase;                        // +0x0054
    int m_state;                        // +0x0058
    int m_subState;                        // +0x005C
    int m_prevState[14];                // +0x0060..+0x0097
    MnuRpk m_rpk[3];                    // +0x0098..0x1B5B (0x98, 0x984, 0x1270)
    int m_sys;                      // +0x1B5C
    int m_scene;                        // +0x1B60
    MnuSelect m_sub1B64;                // +0x1B64..0x1C67
    MnuMsgWin m_msgWin[2];              // +0x1C68..0x23DF
    int m_param;                        // +0x23E0
    int m_shown[2];                     // +0x23E4: the two gauges, in %: what is drawn,
    int m_value[2];                     // +0x23EC: where it goes (mnuItemReadLife),
    int m_level1[2];                    // +0x23F4: and the limits of the face shown
    int m_level2[2];                    // +0x23FC
    int m_level3[2];                    // +0x2404
    int m_canMap;                       // +0x240C
    int m_canOpt;                       // +0x2410
    int m_canDog;                       // +0x2414
    int m_canOpt2;                      // +0x2418
    int m_canDog2;                      // +0x241C
    int m_scentShown;                      // +0x2420
    int m_equipIdx;                     // +0x2424
    int m_weaponIdx;                    // +0x2428
    int m_weaponId;                     // +0x242C
    int m_subItemId;                    // +0x2430
    GamItem *m_slots[12];       // +0x2434..0x2463
    int m_idleFrames;                      // +0x2464: frames without a button
    int m_reloadTimer;                      // +0x2468: frames until the next round is loaded
    int m_dropShown;                      // +0x246C
    int m_dropMode;                      // +0x2470
    int m_offerMode;                      // +0x2474
    unsigned char m_pad2478[0x08];      // +0x2478
    int m_active;                       // +0x2480
    int m_ammoLeft;                      // +0x2484: rounds left in the slot while reloading
    int m_roundsToLoad;                      // +0x2488: rounds still to load
    int m_didDrop;                      // +0x248C
    int m_tutorialMode;                      // +0x2490
    int m_tutorialOpen;                      // +0x2494
    int m_helpReady;                      // +0x2498
    int m_tutorialDone;                      // +0x249C
    int m_inputLock;                      // +0x24A0
    unsigned char m_pad24A4[0x240];     // +0x24A4
    int m_optSpr[6];                    // +0x26E4: sprites of the options shown, -1 after the last
    int m_subWinId;                      // +0x26FC
    int m_winId;                        // +0x2700
    int m_unk2704;                      // +0x2704
    int m_gunIdx;                      // +0x2708: slot of the gun being loaded ("m_gun_idx")
    int m_gunBullets;                      // +0x270C: rounds in the gun while reloading
}; // size 0x2710

#endif
