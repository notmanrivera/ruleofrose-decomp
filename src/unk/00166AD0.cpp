#include "ror.h"
#include "include_asm.h"
#include "unk/00166AD0.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "game/gamtrg.h"
#include "game/gamstat.h"
#include "game/gamsnd.h"
#include "mag/magscene.h"
#include "snd/rxmpeg.h"
// This file's callers read gamGetUid's result as a full int (no
// 0xFFFF mask); game/gamman.h declares it unsigned short as defined.
extern "C" int gamGetUid_int(GamMan *, unsigned int) asm("gamGetUid");
extern "C" float gamGetGroundYAt(GamMan *, float *);
extern "C" int gamIsItemFlag100000(GamMan *, unsigned int);
extern "C" void achrSetValue(ACHRstat *, int, void *);
#include "emy/emy.h"
#include "unk/TskEnemyMoveClass.h"
#include "unk/TskEnemyMoveParam.h"
#include "unk/TskEnemyTurn.h"
#include "snd/sndman.h"
#include "unk/001D1BEC.h"
// The system's scene, through MagSystem (the game adds 0x12540 to the system).
static inline MagScene *sysScene() { MagSystem *sys = &g_magSystem; return &sys->m_scene; }
extern "C" void *objPlayMotionRate(int, int, int, int, float, float, int);   // unk/DisplayMessage.cpp
extern "C" float sinf(float);
extern "C" float cosf(float);
extern char D_002F19E0[],D_002F19F0[],D_002F1A00[],D_002F1A10[];
extern char D_002F1C10[],D_002F1C18[];
extern "C" void objSetRot(ObjStat *, float *);
#include "sdk/libvu0.h"
#include "game/gamoid.h"
extern "C" float atan2f(float,float);
extern "C" float getCurRotY__8DogActor(void *);
inline DogActor *cActor(int actorIdx) { MagScene *scene = &g_magSystem.m_scene; return &scene->m_actor[actorIdx]; }
inline float *cGetBone(const char *name,float *mat,DogActor *actor) {
    if (!actor->m_i3r_root) ror_assert(D_002F19F0,305,D_002F1A00);
    if (!name) ror_assert(D_002F19F0,305,D_002F1A10);
    actor->vfunc17((float (*)[4])mat,i3rRootGetNodeIndexByName(actor->m_i3r_root,name));
    return mat+12;
}
inline void cCopy(float *dst,const float *src) { dst[0]=src[0]; dst[1]=src[1]; dst[2]=src[2]; }
static inline int actorGetNodeIndexByName(DogActor *actor, const char *nodeName)
{
    if (!actor->m_i3r_root) {
        ror_assert(D_002F19F0, 305, D_002F1A00);
    }
    if (!nodeName) {
        ror_assert(D_002F19F0, 305, D_002F1A10);
    }
    return i3rRootGetNodeIndexByName(actor->m_i3r_root, nodeName);
}
static inline float wrap_angle(float angle)
{
    if (angle < -3.14159265358979323846) {
        angle += 2.0 * 3.14159265358979323846;
    }
    if (angle > 3.14159265358979323846) {
        angle -= 2.0 * 3.14159265358979323846;
    }
    return angle;
}
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
extern "C" int bwnIsBiting(int);
// Translated mechanically from m2c drafts: only what matches byte for byte.

extern "C" void emyOutReset(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int sndHandle;

    ((EmyMain *)self->m_owner)->setThinkEnable(1);
    gamClearObjFlag(&g_gamMan, self->m_oid, 0x400);
    ((EmyMain *)self->m_owner)->m_moveTask->stop();
    self->m_owner->m_turnTask[1] = 0;
    achrEndTasks(self->m_achr);
    ((EmyMain *)self->m_owner)->setThinkEnable(1);
    self->m_owner->m_actionDone = 1;
    self->m_owner->m_noBite = 0;
    sndHandle = self->m_sndHandle;
    if (sndHandle >= 0) {
        sndSeStop(&g_sndMan, sndHandle);
        self->m_sndHandle = -1;
    }
}


extern "C" void emyOutGetPos(EmyOut *theOut, float *outPos)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float posBuf[4];
    float mat[16];
    float *achr = (float *)g_gamMan.getACHRstat(self->m_oid);
    cCopy(outPos, cGetBone(D_002F19E0, mat, &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_oid)]));
    objGetPos((ObjStat *)achr, posBuf);
    outPos[1] = posBuf[1];
}

extern "C" void emyOutGetTargetPos(EmyOut *theOut, float *outPos)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float posBuf[4];
    float mat[16];
    float *achr = (float *)g_gamMan.getACHRstat(self->m_targetOid);
    cCopy(outPos, cGetBone(D_002F19E0, mat, &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_targetOid)]));
    objGetPos((ObjStat *)achr, posBuf);
    outPos[1] = posBuf[1];
}

extern "C" int utlRandRange(int, int);
extern "C" void emyPickTarget(EmyOut *theOut, int pcRate)
{
    EmyOutView *view = (EmyOutView *)theOut;
    register EmyOutView *self PS2_REG("$16") = view;
    register GamMan *gam PS2_REG("$3") = &g_gamMan;
    register int one PS2_REG("$20") = 1;
    ACHRstat *achr = self->m_achr;
    register int pcOid PS2_REG("$17") = gam->m_pc->m_oid;
    register int rate PS2_REG("$19") = ((*(int *)achr->m_damageFlg) & 1) ? 0x64 : pcRate;
    register int dog PS2_REG("$18") = gam->m_dog->m_oid;
    if (rate < 0x63) {
        register float maxDist PS2_REG("$f21") = 60.0f;
        register float f2pi PS2_REG("$f20") = 6.283185124397278f;
        if (emyIsNearAhead(maxDist, f2pi, 0, pcOid, achr) == 0) {
            if (emyIsNearAhead(maxDist, f2pi, 0, dog, self->m_achr) != 0 ||
                utlRandRange(0, 0x63) >= rate) {
                self->m_targetKind = one;
                self->m_targetOid = dog;
                return;
            }
        }
    }
    self->m_targetOid = pcOid;
    self->m_targetKind = 0;
}

extern "C" void emyOutPickNearer(EmyOut *theOut, int pcRate)
{
    EmyOutView *view = (EmyOutView *)theOut;
    float pcPos[4];
    float dogPos[4];
    float selfPos[4];
    float pcDistX, pcDistZ, dogDistX, dogDistZ;

    emyOutGetPos(theOut, selfPos);
    gamGetPcBodyPos(pcPos);
    gamGetDogBodyPos(dogPos);
    pcDistX = pcPos[0] - selfPos[0];
    pcDistZ = pcPos[2] - selfPos[2];
    dogDistX = dogPos[0] - selfPos[0];
    dogDistZ = dogPos[2] - selfPos[2];
    if ((pcDistX * pcDistX + pcDistZ * pcDistZ) < (dogDistX * dogDistX + dogDistZ * dogDistZ)) {
        pcRate = 0x64;
    }
    emyPickTarget(theOut, pcRate);
}

struct MvSpeed { float m_walk; float m_nearSpeed; float m_stop; int m_unkC; };
struct MvUnk { float m_unk0; float m_unk4; };
struct MvSnd { int m_a[4]; float m_f; };
extern const int s_emyMoveKinds[];
extern const MvSpeed s_emyMoveSpeeds[];
extern const float s_emySidestepParams[][2];

extern "C" void emyOutMoveTo(EmyOut *theOut, int theTarget, float theMargin)
{
    unsigned int item;
    TskEnemyMoveParam param;
    int kind = ((EmyMainVCall *)theOut->m_owner)->getType();
    param.m_useAltMtn = 0;
    if (kind == 2) {
        achrGetValue((ACHRstat *)theOut->m_objStat, 0x67, &item);
        if (item != 0 && gamGetUid_int(&g_gamMan, item) == 0xA2E) {
            param.m_useAltMtn = 1;
        }
    }
    param.m_oid = theOut->m_id;
    param.m_donePtr = &theOut->m_moveResult;
    param.m_moveKind = s_emyMoveKinds[kind];
    param.m_speedScale = theOut->m_owner->m_motSpeed;
    param.m_walkSpeed = s_emyMoveSpeeds[kind].m_walk;
    param.m_nearSpeed = s_emyMoveSpeeds[kind].m_nearSpeed;
    param.m_sideDist = s_emySidestepParams[kind][0];
    param.m_sideAngle = s_emySidestepParams[kind][1];
    param.m_moveMode = theOut->m_owner->m_variant;
    param.m_targetOid = theTarget;
    param.m_stopAngle = s_emyMoveSpeeds[kind].m_stop;
    param.m_stopMargin = theMargin;
    MvSnd *snd = (MvSnd *)emyGetMoveParam(theOut->m_owner);
    param.m_pausePeriod = snd->m_a[0];
    param.m_repathPeriod = snd->m_a[1];
    param.m_actPeriod = snd->m_a[2];
    param.m_actMtn = snd->m_a[3];
    param.m_nearDist = snd->m_f;
    param.m_sndType = kind;
    achrEndTasks((ACHRstat *)theOut->m_objStat);
    enemyMoveInit(theOut->m_owner->m_moveTask, &param);
}

extern "C" void emyOutMoveToPos(EmyOut *theOut, float *thePos, float theMargin)
{
    TskEnemyMoveParam param;
    int kind = ((EmyMainVCall *)theOut->m_owner)->getType();
    param.m_oid = theOut->m_id;
    param.m_donePtr = &theOut->m_moveResult;
    param.m_moveKind = s_emyMoveKinds[kind];
    param.m_speedScale = theOut->m_owner->m_motSpeed;
    param.m_walkSpeed = s_emyMoveSpeeds[kind].m_walk;
    param.m_nearSpeed = 0.0f;
    param.m_sideDist = s_emySidestepParams[kind][0];
    param.m_sideAngle = s_emySidestepParams[kind][1];
    param.m_moveMode = theOut->m_owner->m_variant;
    param.m_useAltMtn = 0;
    param.m_targetOid = 0;
    param.m_destX = thePos[0];
    param.m_destY = thePos[1];
    param.m_destZ = thePos[2];
    param.m_stopAngle = s_emyMoveSpeeds[kind].m_stop;
    param.m_stopMargin = theMargin;
    MvSnd *snd = (MvSnd *)emyGetMoveParam(theOut->m_owner);
    param.m_pausePeriod = snd->m_a[0];
    param.m_repathPeriod = snd->m_a[1];
    param.m_actPeriod = snd->m_a[2];
    param.m_actMtn = snd->m_a[3];
    param.m_nearDist = snd->m_f;
    param.m_sndType = kind;
    achrEndTasks((ACHRstat *)theOut->m_objStat);
    enemyMoveInit(theOut->m_owner->m_moveTask, &param);
}


// Turns the enemy to the player (theTarget 0) or the dog.
extern "C" void emyOutTurnTo(EmyOut *theOut, int theTarget, float theStopAngle)
{
    TskEnemyTurnParam param;
    param.m_donePtr = &theOut->m_turnResult;
    param.m_oid = theOut->m_id;
    EmyMain *owner = theOut->m_owner;
    param.m_speed = owner->m_motSpeed;
    param.m_targetOid = (theTarget == 0) ? getPCOid(&g_gamMan) : getDogOid(&g_gamMan);
    param.m_stopAngle = theStopAngle;
    param.m_sndType = ((EmyMainVCall *)owner)->getType();
    achrEndTasks((ACHRstat *)theOut->m_objStat);
    enemyTurnInit(theOut->m_owner->m_turnTask, &param);
}

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F19E0);
INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F19F0);
INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1A00);
INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1A10);

extern "C" int emyOutIsFacing(EmyOut *theOut, float fparg0, unsigned int targetOid)
{
    EmyOutView *self = (EmyOutView *)theOut;
    const char *bone = D_002F19E0;
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    int facing = 0;
    int idx = gamGetChrID(&g_gamMan, targetOid);
    DogActor *actor = g_magSystem.m_scene.getActor(idx);
    int node = actorGetNodeIndexByName(actor, bone);
    actor->vfunc17(mat, node);
    register GamMan *game PS2_REG("$4") = &g_gamMan;
    register float component PS2_REG("$f0") = mat[3][0];
    pos1[0] = component;
    register unsigned int oid PS2_REG("$5") = self->m_oid;
    register float posZ PS2_REG("$f1") = mat[3][2];
    component = mat[3][1];
    pos1[2] = posZ;
    pos1[1] = component;
    idx = gamGetChrID(game, oid);
    actor = g_magSystem.m_scene.getActor(idx);
    node = actorGetNodeIndexByName(actor, bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    float yaw = atan2f(pos1[0] - pos2[0], pos1[2] - pos2[2]);
    float rot = getCurRotY__8DogActor(g_magSystem.m_scene.getActor(gamGetChrID(&g_gamMan, self->m_oid)));
    float angle = ABS_F(wrap_angle(yaw - rot));
    if (angle < fparg0) {
        facing = 1;
    }
    return facing;
}

extern "C" int func_0016768C(EmyOut *theOut, unsigned int targetOid)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float pos1[4];
    float pos2[4];
    float mat[16];

    emyOutGetPos(theOut, pos1);
    cCopy(pos2, cGetBone(D_002F19E0, mat, &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, targetOid)]));
    SctCell *cellA = gamFindSectorAt(&g_gamMan, pos1, 0);
    SctCell *cellB = gamFindSectorAt(&g_gamMan, pos2, 0);
    if (cellA != 0) {
        if (cellB != 0) {
            if (cellA->m_id == cellB->m_id) {
                return 0;
            }
        }
    }
    return 0;
}

inline int flag8(ACHRstat *achr) { return (*(int *)achr->m_damageFlg) & 8; }
inline int flag16(ACHRstat *achr) { return (*(int *)achr->m_damageFlg) & 16; }
inline int oneFlag(EmyOutView *view) { return view->m_owner->m_mot[5]; }
inline EmyMainView *objGet(EmyOutView *view) { return view->m_owner; }
extern int s_emyVariantWalkMotions[];
extern "C" int emyOutPickWalk(EmyOut *theOut, int *outTurnLeft, int *outTurnRight)
{
    EmyOutView *self = (EmyOutView *)theOut;
    unsigned int heldItemA, heldItemB;
    int walkMot;
    register int *out1 PS2_REG("$20") = outTurnLeft;
    register int *out2 PS2_REG("$19") = outTurnRight;
    register ACHRstat *flags PS2_REG("$4") = self->m_achr;
    if (flag8(flags) && flag16(flags)) {
        EmyMainView *obj = self->m_owner;
        walkMot = obj->m_mot[4];
        *out1 = obj->m_mot[13];
        *out2 = self->m_owner->m_mot[14];
    } else if (!flag8(flags) && !flag16(flags)) {
        if (self->m_owner->getType() == 0 ||
            self->m_owner->getType() == 2 ||
            self->m_owner->getType() == 1) {
            int variant = self->m_owner->m_variant;
            variant = variant >= 3 ? 0 : variant;
            walkMot = s_emyVariantWalkMotions[variant];
            achrGetValue(self->m_achr,0x67,&heldItemA);
            if ((gamGetUid_int(&g_gamMan,heldItemA) ^ 0xa2e) == 0) {
                achrGetValue(self->m_achr,0x67,&heldItemB);
                int sound = gamGetChrID(&g_gamMan,heldItemB);
                scenePlayMotion(sysScene(),sound,4,0,0x100,heldItemB,0.016666694f);
            }
        } else walkMot = self->m_owner->m_mot[2];
        *out1 = self->m_owner->m_mot[11];
        *out2 = self->m_owner->m_mot[12];
    } else {
        walkMot = oneFlag(self);
    }
    *out1 = -1;
    *out2 = -1;
    return walkMot;
}

extern "C" int emyOutCheckReach(EmyOut *theOut, unsigned int targetOid, int checkMode, float fparg0, float fparg1)
{
    EmyOutView *self = (EmyOutView *)theOut;
    if (!gamExists(&g_gamMan, targetOid) || self->m_moveResult == 2) {
        ((EmyMain *)self->m_owner)->m_moveTask->stop();
        return 2;
    }
    if (emyIsNearAhead(fparg0, fparg1, checkMode, targetOid, self->m_achr) != 0) {
        ((EmyMain *)self->m_owner)->m_moveTask->stop();
        return 1;
    }
    return 0;
}


extern "C" int emyOutGetWay(EmyOut *theOut, float *outDelta, float *outAngle)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float origin[4], pos[4], mat[16];
    if (!taskIsAlive(&g_gamTaskMan,self->m_achr->m_moveTaskID) ||
        !gamExists(&g_gamMan,self->m_targetOid)) {
        achrEndTasks(self->m_achr);
        return 2;
    }
    cCopy(pos,cGetBone(D_002F19E0,mat,cActor(gamGetChrID(&g_gamMan,self->m_targetOid))));
    emyOutGetPos(theOut,origin);
    sceVu0SubVector(outDelta,pos,origin);
    float angle=atan2f(outDelta[0],outDelta[2]);
    float yaw=getCurRotY__8DogActor(cActor(gamGetChrID(&g_gamMan,self->m_oid)));
    angle=angle-yaw;
    mat[1]=yaw;
    if (angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if (angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    *outAngle=angle;
    return 0;
}

static inline bool flag1_7CA0(EmyOutView *view) {
    unsigned int flag = (*(unsigned int *)view->m_achr->m_damageFlg) & 1;
    return (unsigned long long)flag != 0;
}
extern "C" int emyOutIsInReach(EmyOut *theOut, float *delta, int ignoreAngle, float fparg0, float fparg1, float fparg2)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float deltaX = delta[0];
    if (deltaX < 0.0f ? (fparg1 <= -deltaX) : (fparg1 <= deltaX)) {
        return 0;
    }
    float deltaZ = delta[2];
    if (deltaZ < 0.0f) {
        if (fparg1 <= -deltaZ) {
            goto ret0;
        }
    } else {
        if (fparg1 <= deltaZ) {
        ret0:
            return 0;
        }
    }
    if (deltaX * deltaX + deltaZ * deltaZ >= fparg1 * fparg1) {
        return 0;
    }
    if (ignoreAngle == 0) {
        goto ret1;
    }
    if (flag1_7CA0(self)) {
    ret1:
        return 1;
    }
    if (fparg0 < 0.0f ? (-fparg0 < fparg2) : (fparg0 < fparg2)) {
        goto ret1;
    }
    return 0;
}

extern "C" void emyOutGetPosAhead(EmyOut *theOut, float *outPos, float fparg0)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float rot[4];
    rot[1] = getCurRotY__8DogActor(&g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_oid)]);
    emyOutGetPos(theOut, outPos);
    float posX = outPos[0] + sinf(rot[1]) * fparg0;
    outPos[1] += 0.0f;
    outPos[0] = posX;
    outPos[2] += cosf(rot[1]) * fparg0;
}

struct EmyOut;
extern "C" float emyOutGetTargetAngle(EmyOut *rawArg0)
{
    EmyOutView *self = (EmyOutView *)rawArg0;
    float selfPos[4];
    float targetPos[4];
    float rot[4];

    switch (self->m_targetKind) {
    case 0:
        gamGetPcBodyPos(targetPos);
        break;
    case 1:
        gamGetDogBodyPos(targetPos);
        break;
    }
    emyOutGetPos(rawArg0, selfPos);
    float yaw = atan2f(selfPos[0] - targetPos[0], selfPos[2] - targetPos[2]);
    rot[1] = getCurRotY__8DogActor(&g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_targetOid) & 0xFFFF]);
    return ABS_F(wrap_angle(yaw - rot[1]));
}

extern "C" int emyPlayMotion(EmyOut *theOut, int mtnNo, int flags)
{
    EmyOutView *self = (EmyOutView *)theOut;
    if (flags == 0) {
        self->m_owner->m_actionDone = 0;
    }
    float motSpeed = self->m_owner->m_motSpeed;
    float rate;
    if (motSpeed != 0.0f) {
        rate = motSpeed * 0.016666666f;
    } else {
        rate = 0.016666666f;
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_achr->m_mtnTaskID) == 0) {
        float angle = getCurRotY__8DogActor(&g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_oid)]);
        return (int)objPlayMotionRate(self->m_oid, mtnNo, -1, flags, rate, angle, 1);
    }
    register int result PS2_REG("$2") = (int)objPlayMotionRate(self->m_oid, mtnNo, -1, flags, rate, 32769.0f, 1);
    return result;
}

extern "C" void emyOutPlayMotionRate(EmyOut *theOut, int mtnNo, int flags, float fparg0)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float yaw[4];
    if (flags == 0) {
        self->m_owner->m_actionDone = 0;
    }
    if (taskIsAlive(&g_gamTaskMan, self->m_achr->m_mtnTaskID) == 0) {
        float angle = getCurRotY__8DogActor(&g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, self->m_oid)]);
        int handle = self->m_oid;
        yaw[1] = angle;
        objPlayMotionRate(handle, mtnNo, -1, flags, fparg0, angle, 1);
    } else {
        objPlayMotionRate(self->m_oid, mtnNo, -1, flags, fparg0, 32769.0f, 1);
    }
}

extern "C" void emyPlayStandMotion(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int dmgFlags = self->achrFlags3EC();
    int mtnNo;
    if (dmgFlags & 8) {
        if (dmgFlags & 0x10) {
            mtnNo = self->m_owner->m_mot[1];
        } else {
            mtnNo = self->m_owner->m_mot[0];
        }
    } else {
        mtnNo = self->m_owner->m_mot[0];
    }
    float motSpeed = self->m_owner->m_motSpeed;
    float playRate;
    if (motSpeed != 0.0f) {
        playRate = motSpeed * 0.016666666f;
    } else {
        playRate = 0.016666666f;
    }
    objPlayMotionRate(self->m_oid, mtnNo, -1, 0x100, playRate, 32769.0f, 1);
}

extern "C" void emyOutStandByLegs(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int dmgFlags = self->achrFlags3EC();
    int mtnNo;
    if (dmgFlags & 8) {
        if (dmgFlags & 0x10) {
            mtnNo = self->m_owner->m_mot[1];
        } else {
            mtnNo = self->m_owner->m_mot[0];
        }
    } else {
        mtnNo = self->m_owner->m_mot[0];
    }
    float motSpeed = self->m_owner->m_motSpeed;
    float playRate;
    if (motSpeed != 0.0f) {
        playRate = motSpeed * 0.016666666f;
    } else {
        playRate = 0.016666666f;
    }
    objPlayMotionRate(self->m_oid, mtnNo, -1, 0x100, playRate, 32769.0f, 1);
}

extern "C" void emyOutWalkByLegs(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int dmgFlags = self->achrFlags3EC();
    int mtnNo;
    if (dmgFlags & 8) {
        if (dmgFlags & 0x10) {
            mtnNo = 0xA;
            goto call;
        }
    }
    mtnNo = 2;
call:
    float motSpeed = self->m_owner->m_motSpeed;
    float playRate;
    if (motSpeed != 0.0f) {
        playRate = motSpeed * 0.016666666f;
    } else {
        playRate = 0.016666666f;
    }
    objPlayMotionRate(self->m_oid, mtnNo, -1, 0, playRate, 32769.0f, 1);
}

extern "C" void emyOutHoldPose(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int biteType;
    int motIdx;
    ACHRstat *achr;

    if (self->m_poseHeld == 0) {
        if (!(self->m_achr->m_flg & 0x400)) {
            biteType = bwnIsBiting(self->m_oid);
            motIdx = 9;
            if ((biteType != 1) && ((biteType >= 2) || (motIdx = 8, (biteType != 0)))) {
                motIdx = 0xA;
            }
            emyPlayMotion(theOut, self->m_owner->m_mot[motIdx], 0x100);
            achr = self->m_achr;
            achr->m_flg |= 0x400;
        }
        self->m_poseHeld = 1;
        self->m_poseQueued = 1;
    }
}


































extern "C" void emyOutLeavePose(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    unsigned int ownerType;
    EmyMainView *owner;

    if (self->m_poseQueued != 0) {
        self->m_poseQueued = 0;
        owner = self->m_owner;
        ownerType = owner->getType();
        switch (ownerType) {
        case 0:
        case 1:
        case 3:
            emyOutStandByLegs(theOut);
            break;
        case 2:
            emyPlayStandWithItem(theOut);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            emyPlayStandMotion(theOut);
            break;
        }
    }
    self->m_poseHeld = 0;
}

inline void bSetYaw(float *out,float yawVal) { out[1] = yawVal; }
extern "C" void emyPlayMotionWithItem(EmyOut *theOut, int mtnArg, int flagArg)
{
    EmyOutView *view = (EmyOutView *)theOut;
    register EmyOutView *self PS2_REG("$16") = view;
    int motion = mtnArg;
    register int flags PS2_REG("$17") = flagArg;
    float yaw[4];
    unsigned int heldItemA,heldItemB;
    float rate;
    register int mode PS2_REG("$19");
    if (flags == 0) self->m_owner->m_actionDone = 0;
    float motSpeed = self->m_owner->m_motSpeed;
    if (motSpeed != 0.0f) rate=motSpeed*0.016666666f;
    else rate=0.016666666f;
    if (taskIsAlive(&g_gamTaskMan,self->m_achr->m_mtnTaskID) == 0) {
        float angle=getCurRotY__8DogActor(&g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan,self->m_oid)]);
        int handle=self->m_oid;
        bSetYaw(yaw,angle);
        objPlayMotionRate(handle,motion,-1,flags,rate,angle,1);
    } else objPlayMotionRate(self->m_oid,motion,-1,flags,rate,32769.0f,1);
    achrGetValue(self->m_achr,0x67,&heldItemA);
    if ((gamGetUid_int(&g_gamMan,heldItemA)^0xa2e)==0) {
        switch(motion) {
        case 11: mode=4; break;
        case 10: mode=3; break;
        case 80: mode=12; break;
        case 79: mode=8; break;
        case 76: mode=6; break;
        case 77: mode=7; break;
        case 78: break;
        case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
        case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27:
        case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35:
        case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43:
        case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51:
        case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
        case 60: case 61: case 62: case 63: case 64: case 65: case 66: case 67:
        case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 75:
        default:
            mode=2; break;
        }
        achrGetValue(self->m_achr,0x67,&heldItemB);
        int itemChrId=gamGetChrID(&g_gamMan,heldItemB);
        scenePlayMotion(sysScene(),itemChrId,mode,0,0x100,heldItemB,0.016666694f);
    }
}

extern "C" void emyOutPlayByKind(EmyOut *theOut, int mtnNo, int flags)
{
    EmyOutView *self = (EmyOutView *)theOut;
    EmyMainView *owner = self->m_owner;
    if (owner->getType() == 2) {
        emyPlayMotionWithItem(theOut, mtnNo, flags);
        return;
    }
    emyPlayMotion(theOut, mtnNo, flags);
}

extern "C" void emyPlayStandWithItem(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    unsigned int heldItemA, heldItemB;
    ACHRstat *achr = self->m_achr;
    int flags = *(int *)achr->m_damageFlg;
    int mtnNo;
    if (flags & 8) {
        if (flags & 0x10) {
            mtnNo = self->m_owner->m_mot[1];
            goto play;
        }
    }
    achrGetValue(achr, 0x67, &heldItemA);
    if ((gamGetUid_int(&g_gamMan, heldItemA) ^ 0xA2E) == 0) {
        mtnNo = 0xA;
        achrGetValue(self->m_achr, 0x67, &heldItemB);
        int itemChrId = gamGetChrID(&g_gamMan, heldItemB);
        scenePlayMotion(sysScene(), itemChrId, 3, 0, 0x100, heldItemB, 0.016666694f);
    } else {
        mtnNo = self->m_owner->m_mot[0];
    }
play:
    float motSpeed = self->m_owner->m_motSpeed;
    float playRate;
    if (motSpeed != 0.0f) {
        playRate = motSpeed * 0.016666666f;
    } else {
        playRate = 0.016666666f;
    }
    objPlayMotionRate(self->m_oid, mtnNo, -1, 0x100, playRate, 32769.0f, 1);
}

extern "C" void emyOutPlay(EmyOut *theOut, int theMotion, int theFlag)
{
    emyPlayMotion(theOut, theMotion, theFlag);
}


extern "C" int emyOutIsMotionDone(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int done = gamIsMotionDone(&g_gamMan, self->m_oid);
    if (done) {
        self->m_owner->m_actionDone = 1;
    }
    return done;
}

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void emyOutNoteFall(EmyOut *theOut)
{
    EmyOutView *self = (EmyOutView *)theOut;
    int groupNo;
    int *ownerFields;
    EmyMainView *owner;

#ifdef ROR_ENHANCE
    ror_enhance_fell(theOut->m_owner);
#endif
    owner = self->m_owner;
    ownerFields = &owner->m_groupNo;
    groupNo = owner->m_groupNo;
    if (groupNo != 0) {
        ownerFields[1] = 5;
        ownerFields[3] = emyManTakeGroupNo(&g_emyManager, groupNo);
    }
}


INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1C10);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1C18);

extern "C" int emyOutSlideToTarget(EmyOut *theOut, int *outNode, int *sidePtr, int *stepCountPtr, int totalSteps)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float mat[4][4];
    float pos[4];
    float delta[4];
    float targetRot[4];
    float rot[4];
    float rotOffset;
    int done;

    int actorIdx = gamGetChrID(&g_gamMan, self->m_targetOid);
    if (*sidePtr == 0) {
        *outNode = actorGetNodeIndexByName(g_magSystem.m_scene.getActor(actorIdx), D_002F1C10);
        rotOffset = -3.14159255f;
    } else {
        *outNode = actorGetNodeIndexByName(g_magSystem.m_scene.getActor(actorIdx), D_002F1C18);
        rotOffset = 0.0f;
    }
    g_magSystem.m_scene.getActor(actorIdx)->vfunc17(mat, *outNode);
    (*stepCountPtr)++;
    if (*stepCountPtr == totalSteps) {
        float zero = 0.0f;
        done = 1;
        pos[0] = pos[1] = pos[2] = pos[3] = zero;
        rot[0] = rot[1] = rot[2] = rot[3] = zero;
    } else {
        float lerp = 1.0f / (float)(totalSteps - *stepCountPtr);
        done = 0;
        emyOutGetPos(theOut, pos);
        delta[0] = mat[3][0] - pos[0];
        delta[1] = mat[3][1] - pos[1];
        delta[2] = mat[3][2] - pos[2];
        pos[0] += delta[0] * lerp;
        pos[1] += delta[1] * lerp;
        pos[2] += delta[2] * lerp;
        targetRot[1] = getCurRotY__8DogActor(g_magSystem.m_scene.getActor(actorIdx));
        targetRot[1] = wrap_angle(targetRot[1] + rotOffset);
        int myIdx = gamGetChrID(&g_gamMan, self->m_oid);
        float zero = 0.0f;
        rot[2] = zero;
        rot[0] = zero;
        rot[1] = getCurRotY__8DogActor(g_magSystem.m_scene.getActor(myIdx));
        float diff = wrap_angle(targetRot[1] - rot[1]);
        rot[1] = wrap_angle(rot[1] + diff * lerp);
    }
    objSetPos((ObjStat *)self->m_achr, pos);
    objSetRot((ObjStat *)self->m_achr, rot);
    return done;
}

extern "C" void emyOutPutAtTarget(EmyOut *theOut, int *outNode, int *sidePtr)
{
    EmyOutView *self = (EmyOutView *)theOut;
    float mat[16];
    float pos[4];
    float rot[4];
    float rotOffset;

    int actorIdx = gamGetChrID(&g_gamMan, self->m_targetOid);
    if (*sidePtr == 0) {
        DogActor *model = cActor(actorIdx);
        const char *name = D_002F1C10;
        if (!model->m_i3r_root) {
            ror_assert(D_002F19F0, 305, D_002F1A00);
        }
        if (!name) {
            ror_assert(D_002F19F0, 305, D_002F1A10);
        }
        rotOffset = 0.0f;
        *outNode = i3rRootGetNodeIndexByName(model->m_i3r_root, name);
    } else {
        DogActor *model = cActor(actorIdx);
        const char *name = D_002F1C18;
        if (!model->m_i3r_root) {
            ror_assert(D_002F19F0, 305, D_002F1A00);
        }
        if (!name) {
            ror_assert(D_002F19F0, 305, D_002F1A10);
        }
        rotOffset = 3.14159255f;
        *outNode = i3rRootGetNodeIndexByName(model->m_i3r_root, name);
    }
    int node = *outNode;
    DogActor *actor = g_magSystem.m_scene.getActor(actorIdx);
    actor->vfunc17((float (*)[4])mat, node);
    pos[0] = mat[12];
    pos[1] = mat[13];
    pos[2] = mat[14];
    pos[1] = gamGetGroundYAt(&g_gamMan, pos);
    objSetPos((ObjStat *)self->m_achr, pos);
    float zero = 0.0f;
    rot[2] = zero;
    rot[0] = zero;
    float yaw = getCurRotY__8DogActor(actor);
    rot[1] = yaw;
    rot[1] = wrap_angle((float)((double)(yaw + rotOffset) + 3.14159265358979323846));
    objSetRot((ObjStat *)self->m_achr, rot);
}

struct EmyOut;
extern "C" void emyOutDropWeapon(EmyOut *rawArg0)
{
    EmyOutView *self = (EmyOutView *)rawArg0;
    unsigned short heldUid;
    unsigned int heldOid;
    float offset[4];
    float pos[4];
    float mat[16];

    int actorIdx = gamGetChrID(&g_gamMan, self->m_oid);
    achrGetValue(self->m_achr, 0x67, &heldOid);
    if (heldOid != 0) {
        DogActor *model = cActor(actorIdx);
        const char *name = "p_hn_r";
        if (!model->m_i3r_root) {
            ror_assert(D_002F19F0, 305, D_002F1A00);
        }
        if (!name) {
            ror_assert(D_002F19F0, 305, D_002F1A10);
        }
        int node = i3rRootGetNodeIndexByName(model->m_i3r_root, name);
        gamClearObjFlag(&g_gamMan, heldOid, 0x04000000);
        int childIdx = gamGetChrID(&g_gamMan, heldOid) & 0xFFFF;
        g_magSystem.attachActor(childIdx, -1, 0);
        scenePlayMotion(&g_magSystem.m_scene, childIdx, 1, 0, 0x100, heldOid, 0.016666694f);
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        model->vfunc17((float (*)[4])mat, node);
        pos[1] = mat[13];
        pos[0] = mat[12] + offset[0];
        pos[2] = mat[14] + offset[2];
        pos[1] = gamGetGroundYAt(&g_gamMan, pos) + offset[1];
        gamSetPos(&g_gamMan, heldOid, pos);
        int uid = gamGetUid_int(&g_gamMan, heldOid);
        heldUid = uid;
        if (uid == 0xA2E) {
            self->m_owner->m_mot[0] = 1;
            self->m_owner->m_mot[2] = 3;
            self->m_owner->m_mot[11] = 8;
            register int mot12 PS2_REG("$6") = 9;
            self->m_owner->m_mot[12] = mot12;
        }
        if (gamIsItemFlag100000(&g_gamMan, heldOid) != 0) {
            gamSetObjFlag(&g_gamMan, heldOid, 0x10);
        }
        heldUid = 0xA00;
        achrSetValue(self->m_achr, 0x66, &heldUid);
        heldOid = 0;
        achrSetValue(self->m_achr, 0x67, &heldOid);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1C88);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emyMoveSpeeds);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emyMoveKinds);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emySidestepParams);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emyVariantWalkMotions);
