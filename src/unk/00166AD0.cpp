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
inline DogActor *cActor(int n) { MagScene *s = &D_006FBD80; return &s->m_actor[n]; }
inline float *cGetBone(const char *name,float *mat,DogActor *actor) {
    if (!actor->m_i3r_root) ror_assert(D_002F19F0,305,D_002F1A00);
    if (!name) ror_assert(D_002F19F0,305,D_002F1A10);
    actor->vfunc17((float (*)[4])mat,func_0022B3D8(actor->m_i3r_root,name));
    return mat+12;
}
inline void cCopy(float *d,const float *s) { d[0]=s[0]; d[1]=s[1]; d[2]=s[2]; }
static inline int actorGetNodeIndexByName(DogActor *a, const char *p)
{
    if (!a->m_i3r_root) {
        ror_assert(D_002F19F0, 305, D_002F1A00);
    }
    if (!p) {
        ror_assert(D_002F19F0, 305, D_002F1A10);
    }
    return func_0022B3D8(a->m_i3r_root, p);
}
static inline float wrap_angle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 2.0 * 3.14159265358979323846;
    }
    if (a > 3.14159265358979323846) {
        a -= 2.0 * 3.14159265358979323846;
    }
    return a;
}
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
extern "C" int bwnIsBiting(int);
// Translated mechanically from m2c drafts: only what matches byte for byte.

extern "C" void emyOutReset(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int temp_v0;

    ((EmyMain *)arg0->m_owner)->setThinkEnable(1);
    gamClearObjFlag(&g_gamMan, arg0->m_oid, 0x400);
    ((EmyMain *)arg0->m_owner)->m_moveTask->stop();
    arg0->m_owner->m_turnTask[1] = 0;
    achrEndTasks(arg0->m_achr);
    ((EmyMain *)arg0->m_owner)->setThinkEnable(1);
    arg0->m_owner->m_actionDone = 1;
    arg0->m_owner->m_noBite = 0;
    temp_v0 = arg0->m_sndHandle;
    if (temp_v0 >= 0) {
        sndSeStop(&g_sndMan, temp_v0);
        arg0->m_sndHandle = -1;
    }
}


extern "C" void emyOutGetPos(EmyOut *theOut, float *arg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float sp[4];
    float mat[16];
    float *temp_s3 = (float *)g_gamMan.getACHRstat(arg0->m_oid);
    cCopy(arg1, cGetBone(D_002F19E0, mat, &D_006FE6A0[gamGetChrID(&g_gamMan, arg0->m_oid)]));
    objGetPos((ObjStat *)temp_s3, sp);
    arg1[1] = sp[1];
}

extern "C" void emyOutGetTargetPos(EmyOut *theOut, float *arg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float sp[4];
    float mat[16];
    float *temp_s3 = (float *)g_gamMan.getACHRstat(arg0->m_targetOid);
    cCopy(arg1, cGetBone(D_002F19E0, mat, &D_006FE6A0[gamGetChrID(&g_gamMan, arg0->m_targetOid)]));
    objGetPos((ObjStat *)temp_s3, sp);
    arg1[1] = sp[1];
}

extern "C" int utlRandRange(int, int);
extern "C" void emyPickTarget(EmyOut *theOut, int arg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    register EmyOutView *self PS2_REG("$16") = arg0;
    register GamMan *g PS2_REG("$3") = &g_gamMan;
    register int one PS2_REG("$20") = 1;
    ACHRstat *temp_a2 = self->m_achr;
    register int pc PS2_REG("$17") = g->m_pc->m_oid;
    register int rate PS2_REG("$19") = ((*(int *)temp_a2->m_damageFlg) & 1) ? 0x64 : arg1;
    register int dog PS2_REG("$18") = g->m_dog->m_oid;
    if (rate < 0x63) {
        register float f60 PS2_REG("$f21") = 60.0f;
        register float f2pi PS2_REG("$f20") = 6.283185124397278f;
        if (emyIsNearAhead(f60, f2pi, 0, pc, temp_a2) == 0) {
            if (emyIsNearAhead(f60, f2pi, 0, dog, self->m_achr) != 0 ||
                utlRandRange(0, 0x63) >= rate) {
                self->m_targetKind = one;
                self->m_targetOid = dog;
                return;
            }
        }
    }
    self->m_targetOid = pc;
    self->m_targetKind = 0;
}

extern "C" void emyOutPickNearer(EmyOut *theOut, int arg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float a[4];
    float b[4];
    float c[4];
    float dx1, dz1, dx2, dz2;

    emyOutGetPos(theOut, c);
    gamGetPcBodyPos(a);
    gamGetDogBodyPos(b);
    dx1 = a[0] - c[0];
    dz1 = a[2] - c[2];
    dx2 = b[0] - c[0];
    dz2 = b[2] - c[2];
    if ((dx1 * dx1 + dz1 * dz1) < (dx2 * dx2 + dz2 * dz2)) {
        arg1 = 0x64;
    }
    emyPickTarget(theOut, arg1);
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

extern "C" int emyOutIsFacing(EmyOut *theOut, float fparg0, unsigned int arg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    const char *bone = D_002F19E0;
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    int ret = 0;
    int idx = gamGetChrID(&g_gamMan, arg1);
    DogActor *actor = D_006FBD80.getActor(idx);
    int node = actorGetNodeIndexByName(actor, bone);
    actor->vfunc17(mat, node);
    register GamMan *game PS2_REG("$4") = &g_gamMan;
    register float component PS2_REG("$f0") = mat[3][0];
    pos1[0] = component;
    register unsigned int oid PS2_REG("$5") = arg0->m_oid;
    register float z PS2_REG("$f1") = mat[3][2];
    component = mat[3][1];
    pos1[2] = z;
    pos1[1] = component;
    idx = gamGetChrID(game, oid);
    actor = D_006FBD80.getActor(idx);
    node = actorGetNodeIndexByName(actor, bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    float yaw = atan2f(pos1[0] - pos2[0], pos1[2] - pos2[2]);
    float rot = getCurRotY__8DogActor(D_006FBD80.getActor(gamGetChrID(&g_gamMan, arg0->m_oid)));
    float angle = ABS_F(wrap_angle(yaw - rot));
    if (angle < fparg0) {
        ret = 1;
    }
    return ret;
}

extern "C" int func_0016768C(EmyOut *theOut, unsigned int arg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float pos1[4];
    float pos2[4];
    float mat[16];

    emyOutGetPos(theOut, pos1);
    cCopy(pos2, cGetBone(D_002F19E0, mat, &D_006FE6A0[gamGetChrID(&g_gamMan, arg1)]));
    SctCell *a = gamFindSectorAt(&g_gamMan, pos1, 0);
    SctCell *b = gamFindSectorAt(&g_gamMan, pos2, 0);
    if (a != 0) {
        if (b != 0) {
            if (a->m_id == b->m_id) {
                return 0;
            }
        }
    }
    return 0;
}

inline int flag8(ACHRstat *p) { return (*(int *)p->m_damageFlg) & 8; }
inline int flag16(ACHRstat *p) { return (*(int *)p->m_damageFlg) & 16; }
inline int oneFlag(EmyOutView *a) { return a->m_owner->m_mot[5]; }
inline EmyMainView *objGet(EmyOutView *p) { return p->m_owner; }
extern int s_emyVariantWalkMotions[];
extern "C" int emyOutPickWalk(EmyOut *theOut, int *arg1, int *arg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    unsigned int sp0, sp4;
    int result;
    register int *out1 PS2_REG("$20") = arg1;
    register int *out2 PS2_REG("$19") = arg2;
    register ACHRstat *flags PS2_REG("$4") = arg0->m_achr;
    if (flag8(flags) && flag16(flags)) {
        EmyMainView *obj = arg0->m_owner;
        result = obj->m_mot[4];
        *out1 = obj->m_mot[13];
        *out2 = arg0->m_owner->m_mot[14];
    } else if (!flag8(flags) && !flag16(flags)) {
        if (arg0->m_owner->getType() == 0 ||
            arg0->m_owner->getType() == 2 ||
            arg0->m_owner->getType() == 1) {
            int n = arg0->m_owner->m_variant;
            n = n >= 3 ? 0 : n;
            result = s_emyVariantWalkMotions[n];
            achrGetValue(arg0->m_achr,0x67,&sp0);
            if ((gamGetUid_int(&g_gamMan,sp0) ^ 0xa2e) == 0) {
                achrGetValue(arg0->m_achr,0x67,&sp4);
                int sound = gamGetChrID(&g_gamMan,sp4);
                scenePlayMotion(sysScene(),sound,4,0,0x100,sp4,0.016666694f);
            }
        } else result = arg0->m_owner->m_mot[2];
        *out1 = arg0->m_owner->m_mot[11];
        *out2 = arg0->m_owner->m_mot[12];
    } else {
        result = oneFlag(arg0);
    }
    *out1 = -1;
    *out2 = -1;
    return result;
}

extern "C" int emyOutCheckReach(EmyOut *theOut, unsigned int arg1, int arg2, float fparg0, float fparg1)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    if (!gamExists(&g_gamMan, arg1) || arg0->m_moveResult == 2) {
        ((EmyMain *)arg0->m_owner)->m_moveTask->stop();
        return 2;
    }
    if (emyIsNearAhead(fparg0, fparg1, arg2, arg1, arg0->m_achr) != 0) {
        ((EmyMain *)arg0->m_owner)->m_moveTask->stop();
        return 1;
    }
    return 0;
}


extern "C" int emyOutGetWay(EmyOut *theOut, float *arg1, float *arg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float origin[4], pos[4], mat[16];
    if (!taskIsAlive(&g_gamTaskMan,arg0->m_achr->m_moveTaskID) ||
        !gamExists(&g_gamMan,arg0->m_targetOid)) {
        achrEndTasks(arg0->m_achr);
        return 2;
    }
    cCopy(pos,cGetBone(D_002F19E0,mat,cActor(gamGetChrID(&g_gamMan,arg0->m_targetOid))));
    emyOutGetPos(theOut,origin);
    sceVu0SubVector(arg1,pos,origin);
    float angle=atan2f(arg1[0],arg1[2]);
    float yaw=getCurRotY__8DogActor(cActor(gamGetChrID(&g_gamMan,arg0->m_oid)));
    angle=angle-yaw;
    mat[1]=yaw;
    if (angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if (angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    *arg2=angle;
    return 0;
}

static inline bool flag1_7CA0(EmyOutView *p) {
    unsigned int flag = (*(unsigned int *)p->m_achr->m_damageFlg) & 1;
    return (unsigned long long)flag != 0;
}
extern "C" int emyOutIsInReach(EmyOut *theOut, float *arg1, int arg2, float fparg0, float fparg1, float fparg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float x = arg1[0];
    if (x < 0.0f ? (fparg1 <= -x) : (fparg1 <= x)) {
        return 0;
    }
    float z = arg1[2];
    if (z < 0.0f) {
        if (fparg1 <= -z) {
            goto ret0;
        }
    } else {
        if (fparg1 <= z) {
        ret0:
            return 0;
        }
    }
    if (x * x + z * z >= fparg1 * fparg1) {
        return 0;
    }
    if (arg2 == 0) {
        goto ret1;
    }
    if (flag1_7CA0(arg0)) {
    ret1:
        return 1;
    }
    if (fparg0 < 0.0f ? (-fparg0 < fparg2) : (fparg0 < fparg2)) {
        goto ret1;
    }
    return 0;
}

extern "C" void emyOutGetPosAhead(EmyOut *theOut, float *arg1, float fparg0)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float rot[4];
    rot[1] = getCurRotY__8DogActor(&D_006FE6A0[gamGetChrID(&g_gamMan, arg0->m_oid)]);
    emyOutGetPos(theOut, arg1);
    float x = arg1[0] + sinf(rot[1]) * fparg0;
    arg1[1] += 0.0f;
    arg1[0] = x;
    arg1[2] += cosf(rot[1]) * fparg0;
}

struct EmyOut;
extern "C" float emyOutGetTargetAngle(EmyOut *rawArg0)
{
    EmyOutView *arg0 = (EmyOutView *)rawArg0;
    float selfPos[4];
    float targetPos[4];
    float rot[4];

    switch (arg0->m_targetKind) {
    case 0:
        gamGetPcBodyPos(targetPos);
        break;
    case 1:
        gamGetDogBodyPos(targetPos);
        break;
    }
    emyOutGetPos(rawArg0, selfPos);
    float yaw = atan2f(selfPos[0] - targetPos[0], selfPos[2] - targetPos[2]);
    rot[1] = getCurRotY__8DogActor(&D_006FE6A0[gamGetChrID(&g_gamMan, arg0->m_targetOid) & 0xFFFF]);
    return ABS_F(wrap_angle(yaw - rot[1]));
}

extern "C" void emyPlayMotion(EmyOut *theOut, int arg1, int arg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    if (arg2 == 0) {
        arg0->m_owner->m_actionDone = 0;
    }
    float temp_f12 = arg0->m_owner->m_motSpeed;
    float rate;
    if (temp_f12 != 0.0f) {
        rate = temp_f12 * 0.016666666f;
    } else {
        rate = 0.016666666f;
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_achr->m_mtnTaskID) == 0) {
        float angle = getCurRotY__8DogActor(&D_006FE6A0[gamGetChrID(&g_gamMan, arg0->m_oid)]);
        objPlayMotionRate(arg0->m_oid, arg1, -1, arg2, rate, angle, 1);
        return;
    }
    objPlayMotionRate(arg0->m_oid, arg1, -1, arg2, rate, 32769.0f, 1);
}

extern "C" void emyOutPlayMotionRate(EmyOut *theOut, int arg1, int arg2, float fparg0)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float yaw[4];
    if (arg2 == 0) {
        arg0->m_owner->m_actionDone = 0;
    }
    if (taskIsAlive(&g_gamTaskMan, arg0->m_achr->m_mtnTaskID) == 0) {
        float angle = getCurRotY__8DogActor(&D_006FE6A0[gamGetChrID(&g_gamMan, arg0->m_oid)]);
        int handle = arg0->m_oid;
        yaw[1] = angle;
        objPlayMotionRate(handle, arg1, -1, arg2, fparg0, angle, 1);
    } else {
        objPlayMotionRate(arg0->m_oid, arg1, -1, arg2, fparg0, 32769.0f, 1);
    }
}

extern "C" void emyPlayStandMotion(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int temp_v0 = arg0->achrFlags3EC();
    int var_a1;
    if (temp_v0 & 8) {
        if (temp_v0 & 0x10) {
            var_a1 = arg0->m_owner->m_mot[1];
        } else {
            var_a1 = arg0->m_owner->m_mot[0];
        }
    } else {
        var_a1 = arg0->m_owner->m_mot[0];
    }
    float temp_f12 = arg0->m_owner->m_motSpeed;
    float var_f12;
    if (temp_f12 != 0.0f) {
        var_f12 = temp_f12 * 0.016666666f;
    } else {
        var_f12 = 0.016666666f;
    }
    objPlayMotionRate(arg0->m_oid, var_a1, -1, 0x100, var_f12, 32769.0f, 1);
}

extern "C" void emyOutStandByLegs(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int temp_v0 = arg0->achrFlags3EC();
    int var_a1;
    if (temp_v0 & 8) {
        if (temp_v0 & 0x10) {
            var_a1 = arg0->m_owner->m_mot[1];
        } else {
            var_a1 = arg0->m_owner->m_mot[0];
        }
    } else {
        var_a1 = arg0->m_owner->m_mot[0];
    }
    float temp_f12 = arg0->m_owner->m_motSpeed;
    float var_f12;
    if (temp_f12 != 0.0f) {
        var_f12 = temp_f12 * 0.016666666f;
    } else {
        var_f12 = 0.016666666f;
    }
    objPlayMotionRate(arg0->m_oid, var_a1, -1, 0x100, var_f12, 32769.0f, 1);
}

extern "C" void emyOutWalkByLegs(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int temp_v0 = arg0->achrFlags3EC();
    int var_a1;
    if (temp_v0 & 8) {
        if (temp_v0 & 0x10) {
            var_a1 = 0xA;
            goto call;
        }
    }
    var_a1 = 2;
call:
    float temp_f12 = arg0->m_owner->m_motSpeed;
    float var_f12;
    if (temp_f12 != 0.0f) {
        var_f12 = temp_f12 * 0.016666666f;
    } else {
        var_f12 = 0.016666666f;
    }
    objPlayMotionRate(arg0->m_oid, var_a1, -1, 0, var_f12, 32769.0f, 1);
}

extern "C" void emyOutHoldPose(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int temp_v0;
    int var_a1;
    ACHRstat *temp_v1;

    if (arg0->m_poseHeld == 0) {
        if (!(arg0->m_achr->m_flg & 0x400)) {
            temp_v0 = bwnIsBiting(arg0->m_oid);
            var_a1 = 9;
            if ((temp_v0 != 1) && ((temp_v0 >= 2) || (var_a1 = 8, (temp_v0 != 0)))) {
                var_a1 = 0xA;
            }
            emyPlayMotion(theOut, arg0->m_owner->m_mot[var_a1], 0x100);
            temp_v1 = arg0->m_achr;
            temp_v1->m_flg |= 0x400;
        }
        arg0->m_poseHeld = 1;
        arg0->m_poseQueued = 1;
    }
}


































extern "C" void emyOutLeavePose(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    unsigned int temp_v0_2;
    EmyMainView *temp_v1;

    if (arg0->m_poseQueued != 0) {
        arg0->m_poseQueued = 0;
        temp_v1 = arg0->m_owner;
        temp_v0_2 = temp_v1->getType();
        switch (temp_v0_2) {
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
    arg0->m_poseHeld = 0;
}

inline void bSetYaw(float *out,float v) { out[1] = v; }
extern "C" void emyPlayMotionWithItem(EmyOut *theOut, int arg1, int arg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    register EmyOutView *self PS2_REG("$16") = arg0;
    int motion = arg1;
    register int flags PS2_REG("$17") = arg2;
    float yaw[4];
    unsigned int sp10,sp14;
    float rate;
    register int mode PS2_REG("$19");
    if (flags == 0) self->m_owner->m_actionDone = 0;
    float v = self->m_owner->m_motSpeed;
    if (v != 0.0f) rate=v*0.016666666f;
    else rate=0.016666666f;
    if (taskIsAlive(&g_gamTaskMan,self->m_achr->m_mtnTaskID) == 0) {
        float angle=getCurRotY__8DogActor(&D_006FE6A0[gamGetChrID(&g_gamMan,self->m_oid)]);
        int handle=self->m_oid;
        bSetYaw(yaw,angle);
        objPlayMotionRate(handle,motion,-1,flags,rate,angle,1);
    } else objPlayMotionRate(self->m_oid,motion,-1,flags,rate,32769.0f,1);
    achrGetValue(self->m_achr,0x67,&sp10);
    if ((gamGetUid_int(&g_gamMan,sp10)^0xa2e)==0) {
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
        achrGetValue(self->m_achr,0x67,&sp14);
        int id=gamGetChrID(&g_gamMan,sp14);
        scenePlayMotion(sysScene(),id,mode,0,0x100,sp14,0.016666694f);
    }
}

extern "C" void emyOutPlayByKind(EmyOut *theOut, int arg1, int arg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    EmyMainView *temp_v1 = arg0->m_owner;
    if (temp_v1->getType() == 2) {
        emyPlayMotionWithItem(theOut, arg1, arg2);
        return;
    }
    emyPlayMotion(theOut, arg1, arg2);
}

extern "C" void emyPlayStandWithItem(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    unsigned int sp0, sp4;
    ACHRstat *p8 = arg0->m_achr;
    int flags = *(int *)p8->m_damageFlg;
    int var_s1;
    if (flags & 8) {
        if (flags & 0x10) {
            var_s1 = arg0->m_owner->m_mot[1];
            goto play;
        }
    }
    achrGetValue(p8, 0x67, &sp0);
    if ((gamGetUid_int(&g_gamMan, sp0) ^ 0xA2E) == 0) {
        var_s1 = 0xA;
        achrGetValue(arg0->m_achr, 0x67, &sp4);
        int id = gamGetChrID(&g_gamMan, sp4);
        scenePlayMotion(sysScene(), id, 3, 0, 0x100, sp4, 0.016666694f);
    } else {
        var_s1 = arg0->m_owner->m_mot[0];
    }
play:
    float temp_f12 = arg0->m_owner->m_motSpeed;
    float var_f12;
    if (temp_f12 != 0.0f) {
        var_f12 = temp_f12 * 0.016666666f;
    } else {
        var_f12 = 0.016666666f;
    }
    objPlayMotionRate(arg0->m_oid, var_s1, -1, 0x100, var_f12, 32769.0f, 1);
}

extern "C" void emyOutPlay(EmyOut *theOut, int theMotion, int theFlag)
{
    emyPlayMotion(theOut, theMotion, theFlag);
}


extern "C" int emyOutIsMotionDone(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int r = gamIsMotionDone(&g_gamMan, arg0->m_oid);
    if (r) {
        arg0->m_owner->m_actionDone = 1;
    }
    return r;
}

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void emyOutNoteFall(EmyOut *theOut)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    int temp_v0_2;
    int *temp_s0;
    EmyMainView *temp_v0;

#ifdef ROR_ENHANCE
    ror_enhance_fell(theOut->m_owner);
#endif
    temp_v0 = arg0->m_owner;
    temp_s0 = &temp_v0->m_groupNo;
    temp_v0_2 = temp_v0->m_groupNo;
    if (temp_v0_2 != 0) {
        temp_s0[1] = 5;
        temp_s0[3] = emyManTakeGroupNo(&g_emyManager, temp_v0_2);
    }
}


INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1C10);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1C18);

extern "C" int emyOutSlideToTarget(EmyOut *theOut, int *arg1, int *arg2, int *arg3, int arg4)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float mat[4][4];
    float pos[4];
    float delta[4];
    float targetRot[4];
    float rot[4];
    float rotOffset;
    int ret;

    int actorIdx = gamGetChrID(&g_gamMan, arg0->m_targetOid);
    if (*arg2 == 0) {
        *arg1 = actorGetNodeIndexByName(D_006FBD80.getActor(actorIdx), D_002F1C10);
        rotOffset = -3.14159255f;
    } else {
        *arg1 = actorGetNodeIndexByName(D_006FBD80.getActor(actorIdx), D_002F1C18);
        rotOffset = 0.0f;
    }
    D_006FBD80.getActor(actorIdx)->vfunc17(mat, *arg1);
    (*arg3)++;
    if (*arg3 == arg4) {
        float zero = 0.0f;
        ret = 1;
        pos[0] = pos[1] = pos[2] = pos[3] = zero;
        rot[0] = rot[1] = rot[2] = rot[3] = zero;
    } else {
        float t = 1.0f / (float)(arg4 - *arg3);
        ret = 0;
        emyOutGetPos(theOut, pos);
        delta[0] = mat[3][0] - pos[0];
        delta[1] = mat[3][1] - pos[1];
        delta[2] = mat[3][2] - pos[2];
        pos[0] += delta[0] * t;
        pos[1] += delta[1] * t;
        pos[2] += delta[2] * t;
        targetRot[1] = getCurRotY__8DogActor(D_006FBD80.getActor(actorIdx));
        targetRot[1] = wrap_angle(targetRot[1] + rotOffset);
        int myIdx = gamGetChrID(&g_gamMan, arg0->m_oid);
        float zero = 0.0f;
        rot[2] = zero;
        rot[0] = zero;
        rot[1] = getCurRotY__8DogActor(D_006FBD80.getActor(myIdx));
        float diff = wrap_angle(targetRot[1] - rot[1]);
        rot[1] = wrap_angle(rot[1] + diff * t);
    }
    objSetPos((ObjStat *)arg0->m_achr, pos);
    objSetRot((ObjStat *)arg0->m_achr, rot);
    return ret;
}

extern "C" void emyOutPutAtTarget(EmyOut *theOut, int *arg1, int *arg2)
{
    EmyOutView *arg0 = (EmyOutView *)theOut;
    float mat[16];
    float pos[4];
    float rot[4];
    float rotOffset;

    int actorIdx = gamGetChrID(&g_gamMan, arg0->m_targetOid);
    if (*arg2 == 0) {
        DogActor *model = cActor(actorIdx);
        const char *name = D_002F1C10;
        if (!model->m_i3r_root) {
            ror_assert(D_002F19F0, 305, D_002F1A00);
        }
        if (!name) {
            ror_assert(D_002F19F0, 305, D_002F1A10);
        }
        rotOffset = 0.0f;
        *arg1 = func_0022B3D8(model->m_i3r_root, name);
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
        *arg1 = func_0022B3D8(model->m_i3r_root, name);
    }
    int node = *arg1;
    DogActor *actor = D_006FBD80.getActor(actorIdx);
    actor->vfunc17((float (*)[4])mat, node);
    pos[0] = mat[12];
    pos[1] = mat[13];
    pos[2] = mat[14];
    pos[1] = gamGetGroundYAt(&g_gamMan, pos);
    objSetPos((ObjStat *)arg0->m_achr, pos);
    float zero = 0.0f;
    rot[2] = zero;
    rot[0] = zero;
    float yaw = getCurRotY__8DogActor(actor);
    rot[1] = yaw;
    rot[1] = wrap_angle((float)((double)(yaw + rotOffset) + 3.14159265358979323846));
    objSetRot((ObjStat *)arg0->m_achr, rot);
}

struct EmyOut;
extern "C" void emyOutDropWeapon(EmyOut *rawArg0)
{
    EmyOutView *arg0 = (EmyOutView *)rawArg0;
    unsigned short sp0;
    unsigned int sp4;
    float offset[4];
    float pos[4];
    float mat[16];

    int actorIdx = gamGetChrID(&g_gamMan, arg0->m_oid);
    achrGetValue(arg0->m_achr, 0x67, &sp4);
    if (sp4 != 0) {
        DogActor *model = cActor(actorIdx);
        const char *name = "p_hn_r";
        if (!model->m_i3r_root) {
            ror_assert(D_002F19F0, 305, D_002F1A00);
        }
        if (!name) {
            ror_assert(D_002F19F0, 305, D_002F1A10);
        }
        int node = func_0022B3D8(model->m_i3r_root, name);
        gamClearObjFlag(&g_gamMan, sp4, 0x04000000);
        int childIdx = gamGetChrID(&g_gamMan, sp4) & 0xFFFF;
        g_magSystem.attachActor(childIdx, -1, 0);
        scenePlayMotion(&D_006FBD80, childIdx, 1, 0, 0x100, sp4, 0.016666694f);
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        model->vfunc17((float (*)[4])mat, node);
        pos[1] = mat[13];
        pos[0] = mat[12] + offset[0];
        pos[2] = mat[14] + offset[2];
        pos[1] = gamGetGroundYAt(&g_gamMan, pos) + offset[1];
        gamSetPos(&g_gamMan, sp4, pos);
        int uid = gamGetUid_int(&g_gamMan, sp4);
        sp0 = uid;
        if (uid == 0xA2E) {
            arg0->m_owner->m_mot[0] = 1;
            arg0->m_owner->m_mot[2] = 3;
            arg0->m_owner->m_mot[11] = 8;
            register int mot12 PS2_REG("$6") = 9;
            arg0->m_owner->m_mot[12] = mot12;
        }
        if (gamIsItemFlag100000(&g_gamMan, sp4) != 0) {
            gamSetObjFlag(&g_gamMan, sp4, 0x10);
        }
        sp0 = 0xA00;
        achrSetValue(arg0->m_achr, 0x66, &sp0);
        sp4 = 0;
        achrSetValue(arg0->m_achr, 0x67, &sp4);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", D_002F1C88);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emyMoveSpeeds);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emyMoveKinds);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emySidestepParams);

INCLUDE_RODATA("asm/nonmatchings/unk/00166AD0", s_emyVariantWalkMotions);
