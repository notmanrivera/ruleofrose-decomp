// unk/001D1BEC.h: declarations for GamMan object-access and scene-control
// helpers in unk/001D1BEC.cpp (0x001D1BEC-0x001D3B44).
//
// Reuses the existing class layouts in game/gamman.h, game/gamtrg.h,
// game/gamflags.h, and mag/magsystem.h rather than redeclaring them.
#ifndef UNK_001D1BEC_H
#define UNK_001D1BEC_H

#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamflags.h"
#include "mag/magsystem.h"

struct GamVec3 {
    float x;
    float y;
    float z;
};

extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];
extern int D_00724EA0[];

extern "C" {
void func_001D1BEC(GamMan *arg0, unsigned int arg1, unsigned int arg2);
int func_001D1C80(GamMan *arg0, unsigned int arg1, int arg2, void *arg3);
int func_001D1D5C(GamMan *arg0, unsigned int arg1, int arg2, void *arg3);
void func_001D1E88(GamMan *arg0, unsigned int arg1, float fparg0);
float func_001D1F14(GamMan *arg0, unsigned int arg1);
void func_001D1F74(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
void func_001D1FD8(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
int func_001D217C(GamMan *arg0, unsigned int arg1, int arg2);
int func_001D2270(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
int func_001D2334(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
void func_001D23F8(GamMan *arg0, unsigned int arg1, int arg2);
void func_001D2428(GamMan *arg0, unsigned int arg1, int arg2);
void func_001D2494(GamMan *arg0, int arg1);
void func_001D25E4(GamMan *arg0, int arg1);
void func_001D2724(GamMan *arg0, unsigned int arg1, int arg2);
void func_001D27DC(GamMan *arg0, unsigned int arg1, GamVec3 *arg2);
void func_001D2A14(GamMan *arg0, unsigned int arg1, GamVec3 *arg2);
int func_001D2AAC(GamMan *arg0, unsigned int arg1);
int func_001D2ADC(GamMan *arg0, unsigned int arg1);
int func_001D2B10(GamMan *arg0, int arg1);
ACHRstat *func_001D2B8C(GamMan *arg0, unsigned int arg1);
ObjStat *func_001D2BA8(GamMan *arg0, unsigned int arg1);
FCHRstat *func_001D2C0C(GamMan *arg0, int arg1);
ObjStat *func_001D2D00(GamMan *arg0, unsigned int arg1);
int func_001D2D7C(GamMan *arg0, int arg1, int arg2);
int func_001D2E2C(GamMan *arg0, GamList<ACHRstat *> *arg1, int arg2, unsigned int arg3, unsigned int arg4);
void func_001D2FF0(GamMan *arg0, GamVec3 *arg1, GamList<ACHRstat *> *arg2, int arg3, unsigned int arg4, unsigned int arg5, float arg6);
int func_001D327C(GamMan *arg0, GamList<ObjStat *> *arg1, int arg2, unsigned int arg3, unsigned int arg4);
void func_001D3588(GamMan *arg0);
void func_001D35AC(GamMan *arg0, GamVec3 *arg1, GamList<ObjStat *> *arg2, int arg3, unsigned int arg4, unsigned int arg5, float arg6);
void func_001D3A14(GamMan *arg0, unsigned int arg1);
void func_001D3A38(GamMan *arg0, int arg1);
void func_001D3AC8(GamMan *arg0, int arg1);
}

#endif // UNK_001D1BEC_H
