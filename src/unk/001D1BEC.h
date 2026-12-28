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
void detachActor__6GamManUiUi(GamMan *arg0, unsigned int arg1, unsigned int arg2);
int gamGetValue(GamMan *arg0, unsigned int arg1, int arg2, void *arg3);
int gamSetValue(GamMan *arg0, unsigned int arg1, int arg2, void *arg3);
void gamSetScale(GamMan *arg0, unsigned int arg1, float fparg0);
float gamGetGroundHeight(GamMan *arg0, unsigned int arg1);
void gamAddValue(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
void gamSetUidFlag(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
int gamGetWork(GamMan *arg0, unsigned int arg1, int arg2);
int gamSetWork(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
int gamAddWork(GamMan *arg0, unsigned int arg1, int arg2, int arg3);
void gamSetHidden(GamMan *arg0, unsigned int arg1, int arg2);
void gamSetActorBits(GamMan *arg0, unsigned int arg1, int arg2);
void gamKeepLights(GamMan *arg0, int arg1);
void gamRestoreLights(GamMan *arg0, int arg1);
void gamCopyLights(GamMan *arg0, unsigned int arg1, int arg2);
void gamAddRot(GamMan *arg0, unsigned int arg1, GamVec3 *arg2);
void gamAddPos(GamMan *arg0, unsigned int arg1, GamVec3 *arg2);
int gamHasVFchr(GamMan *arg0, int arg1);
FCHRstat *gamFindDoor(GamMan *arg0, int arg1);
ObjStat *gamGetVFchr(GamMan *arg0, unsigned int arg1);
int gamHasVFchrValue(GamMan *arg0, int arg1, int arg2);
int gamListAchr(GamMan *arg0, GamList<ACHRstat *> *arg1, int arg2, unsigned int arg3, unsigned int arg4);
void gamListAchrNear(GamMan *arg0, GamVec3 *arg1, GamList<ACHRstat *> *arg2, int arg3, unsigned int arg4, unsigned int arg5, float arg6);
int gamListFchr(GamMan *arg0, GamList<ObjStat *> *arg1, int arg2, unsigned int arg3, unsigned int arg4);
void gamSetSysFlg40000(GamMan *arg0);
void gamListFchrNear(GamMan *arg0, GamVec3 *arg1, GamList<ObjStat *> *arg2, int arg3, unsigned int arg4, unsigned int arg5, float arg6);
void func_001D3A14(GamMan *arg0, unsigned int arg1);
void gamSetNoise(GamMan *arg0, int arg1);
void gamHoldNoise(GamMan *arg0, int arg1);
}

#endif // UNK_001D1BEC_H
