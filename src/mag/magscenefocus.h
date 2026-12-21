// mag/magscenefocus.h: MagScene focus / depth-of-field helpers used by
// mag/magscenefocus.cpp.
//
// MagScene::m_focus (MagSceneFocusState, mag/magscene.h) holds the focus
// state these functions work on.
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

// Starts the focus script theScript of theSize bytes (mag/magscenefocus.cpp).
extern "C" void func_001417E4(MagScene *self, void *theScript, int theSize);

#endif // MAG_MAGSCENEFOCUS_H
