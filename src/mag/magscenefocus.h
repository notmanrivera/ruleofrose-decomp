// mag/magscenefocus.h: MagScene focus / depth-of-field helpers used by
// mag/magscenefocus.cpp.
//
// MagScene::m_focus_state[0x1C] (+0x853BC..+0x8542B) stays an int array in
// mag/magscene.h because adding struct types or extra fields to MagScene trips
// ee-gcc 2.96's GC segfault in task/tsk_scene.cpp.
#ifndef MAG_MAGSCENEFOCUS_H
#define MAG_MAGSCENEFOCUS_H

#include "mag/magscene.h"

struct MagSceneFocusTexName {
    unsigned short m_data[0x0F];
};

struct MagSceneFocusGif {
    unsigned long long m_tag0;
    unsigned long long m_tag1;
    unsigned long long m_prim;
    unsigned long long m_nop;
    unsigned long long m_v0;
    unsigned long long m_v1;
    unsigned long long m_v2;
    unsigned long long m_v3;
};

struct MagSceneFocusObj {
    unsigned char m_pad00[0x504];
    tag_I3rRoot_s *m_unk504;
    float (*m_unk508)[4][4];
    float *m_unk50C;
    int m_unk510;
    unsigned char m_pad514[0xC];
};
STATIC_ASSERT(sizeof(MagSceneFocusObj) == 0x520, MagSceneFocusObj_size);

struct MagSceneFocusAnimInfo {
    tag_I3rRoot_s *m_root;          // +0x00
    float (*m_mat)[4][4];           // +0x04
    float *m_speed;                 // +0x08
    int m_num;                      // +0x0C
};

struct MagSceneFocusView {
    float m_unk00[14];
};

struct MagSceneFocusLerp {
    float m_unk00;                  // +0x00: start value
    float m_unk04;                  // +0x04: end value
    int m_unk08;                    // +0x08: frame counter
    int m_unk0C;                    // +0x0C: duration (0 = inactive)
};

// Word indices into MagScene::m_focus_state[0x1C] (+0x853BC..+0x8542B).
enum MagSceneFocusSlot {
    MAG_FOCUS_MODE          = 0x00 / 4, // +0x853BC: int mode flags
    MAG_FOCUS_TEX           = 0x04 / 4, // +0x853C0: int tex index (-1 unloaded)
    MAG_FOCUS_ZBIAS         = 0x08 / 4, // +0x853C4: float z-bias
    MAG_FOCUS_STRENGTH      = 0x0C / 4, // +0x853C8: float strength
    MAG_FOCUS_FAR1          = 0x10 / 4, // +0x853CC: float far1
    MAG_FOCUS_FAR2          = 0x14 / 4, // +0x853D0: float far2
    MAG_FOCUS_SCRIPT_BUF    = 0x18 / 4, // +0x853D4: int script buffer ptr
    MAG_FOCUS_SCRIPT_SIZE   = 0x1C / 4, // +0x853D8: int script size
    MAG_FOCUS_SCRIPT_POS    = 0x20 / 4, // +0x853DC: int script offset
    MAG_FOCUS_WAIT_COUNT    = 0x24 / 4, // +0x853E0: int script wait counter
    MAG_FOCUS_WAIT_MAX      = 0x28 / 4, // +0x853E4: int script wait target
    MAG_FOCUS_LERP_STRENGTH = 0x40 / 4, // +0x853FC: MagSceneFocusLerp (max at +0x4C)
    MAG_FOCUS_LERP_STR_MAX  = 0x4C / 4, // +0x85408: int lerp strength max
    MAG_FOCUS_LERP_FAR1     = 0x50 / 4, // +0x8540C: MagSceneFocusLerp (max at +0x5C)
    MAG_FOCUS_LERP_FAR1_MAX = 0x5C / 4, // +0x85418: int lerp far1 max
    MAG_FOCUS_LERP_FAR2     = 0x60 / 4, // +0x8541C: MagSceneFocusLerp (max at +0x6C)
    MAG_FOCUS_LERP_FAR2_MAX = 0x6C / 4  // +0x85428: int lerp far2 max
};

#define MAG_FOCUS_I(scene, slot) ((scene)->m_focus_state[(slot)])
#define MAG_FOCUS_F(scene, slot) (*(float *)&(scene)->m_focus_state[(slot)])
#define MAG_FOCUS_LERP(scene, slot) ((MagSceneFocusLerp *)&(scene)->m_focus_state[(slot)])

// Starts the focus script theScript of theSize bytes (mag/magscenefocus.cpp).
extern "C" void func_001417E4(MagScene *self, void *theScript, int theSize);

#endif // MAG_MAGSCENEFOCUS_H
