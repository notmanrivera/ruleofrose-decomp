// unk/TskMoveTypeGen.cpp: the tasks that move an object: along a path, around a
// point, by its motion's own steps, away from others (TskAvoidMove) and turning
// (TskChrRot). Its .rodata holds "8CmnITask" four times, so it is really four
// files (TskMovePhysic, TskAvoidMove and TskChrRot end three of them).
#include "include_asm.h"
#include "sdk/vu0copy.h"
#include "mag/maghit.h"
#include "utl/gamemath.h"
#include "m2c.h"
#include "utl/utlbtl.h"
#include "unk/0020ED9C.h"
#include "unk/TskMtnMove.h"
#include "game/gamflags.h"
#include "sdk/stddef.h"
#include "mag/magsystem.h"
#include "ror.h"
#include "unk/TskMsgMan.h"
#include "sdk/string.h"
#include "game/gamsnd.h"
#include "sdk/math.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamoid.h"
#include "unk/S2dMan.h"
#include "snd/sndman.h"
#include "snd/rxmpeg.h"
#include "msg/msgman.h"
#include "unk/001D3B44.h"
#include "unk/MagLifeWindowDebug.h"
#include "unk/DisplayMessage.h"
extern "C" int scePrintf(const char *, ...);
extern "C" int moveGenAimAgain(TskMoveTypeGen *);
extern "C" int mtnStepsForWay(unsigned int, unsigned short, float, float, int *, int, float);
extern "C" void objTurnByFrom(unsigned int, float, int, float);
extern "C" void moveGenTurn(TskMoveTypeGen *, float);
extern "C" void objTurnToByMotion(unsigned int, float, int, float, float, int, int);
extern "C" float moveGenAim(TskMoveTypeGen *);
extern "C" void moveSectaAim(TskMoveSectaFindPath *);
extern "C" float moveGenInit(TskMoveTypeGen *);
extern "C" void chrRotCtor(void *, unsigned int, int, int, float, float, float, int, int);
extern "C" void sceVu0AddVector(float *, float *, const float *);
extern "C" int rand();
extern "C" void objTurnFromTo(int, float, float, float);
extern "C" void objTurnTo(unsigned int, float, float);
extern "C" void movePathAim(TskMovePointPath *);
extern "C" float speedForSteps(int, float);
extern "C" int stepsForTurn(float, float);
extern "C" void chrPlayMotion(int, int, int, int, unsigned int, float, const char *);
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
extern "C" float sceneGetMotionLength(MagScene *, int, int);
extern "C" void sceneChangeMotion(MagScene *, int, int, int, int, int, float);
extern "C" int objCanStandAt(ObjStat *, float *);
extern "C" void objPutOnGround(ObjStat *, float *);
extern "C" float vecToYaw(float, float);
extern "C" void objStopMotion(unsigned int);
extern "C" const char D_002FDBF0[];
extern "C" float vecToYawLength(float *outLen, float x, float y);
extern DogActor D_006FE6A0[];
extern int s_movePhysicStepFunc;
static inline DogActor *getDogActor(MagScene *scene, int idx)
{
    return &scene->m_actor[idx];
}
struct GamHitInfo {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    GamHitInfo() { unk10 = 0; }
};
#ifdef TARGET_PC
extern int _vt$9TskRotAdj;
extern int _vt$13TskMovePhysic;
extern int _vt$10TskMoveAdj;
extern int _vt$9TskChrRot;
#endif
// u_long128: include/target.h
struct m2c_block8 { int w[2]; };
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern MagScene D_006FBD80;
extern GamTaskMan g_gamTaskMan;

// declarations from the code that moved to unk/TskMtnMove:

TskMoveTypeGen::TskMoveTypeGen(unsigned int theOid, int theType, int theTarget, int theMtn, float theA, float theB)
{
    m_oid = theOid;
    ObjStat *actor = g_gamMan.getACHRstat(theOid);
    m_obj = actor;
    int no = actor->getChrID();
    m_type = theType;
    m_chrID = no;
    m_targetOid = theTarget;
    m_baseSpeed = theA;
    m_stepCount = theMtn;
    m_mtnTask = 0;
    memset(&m_func, 0, 8);
    m_flg = 0;
    m_fixedCnt = 0;
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1100, &m_mtn);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1103, &m_mtnSpeed);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1101, &m_turnMtnPos);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1102, &m_turnMtnNeg);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1105, &m_turnThreshold);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1104, &m_rotSpeed);
    m_mtnSpeed *= (1.0f / 60.0f);
    int last = 5;
    bool isBad = false;
    if (last < m_type && (!(m_mtnSpeed > 0.0001f) || !(m_mtnSpeed < 1.0f))) isBad = true;
    if (isBad) m_mtnSpeed = (1.0f / 60.0f);
    if (m_obj->checkFlg(0x400000)) m_flg |= 1;
    float *rot = m_rot.f;
    float *pos = m_pos.f;
    { DogActor *d = D_006FBD80.getActor(m_chrID);
    rot[0] = d->m_rot.m_x; rot[1] = d->m_rot.m_y; rot[2] = d->m_rot.m_z; }
    { DogActor *d = D_006FBD80.getActor(m_chrID);
    pos[0] = d->m_pos.m_x; pos[1] = d->m_pos.m_y; pos[2] = d->m_pos.m_z; }
    DogActor *d = D_006FBD80.getActor(m_chrID);
    m_rot.f[0] = 0.0f;
    m_rot.f[1] = d->getCurRotY();
    m_rot.f[2] = 0.0f;
    do { moveGenTurn(this, moveGenInit(this)); } while (0);
}

TskMoveTypeGen::~TskMoveTypeGen()
{
}

void TskMoveTypeGen::term()
{
}

// D_002FDA88: the end of unk/TskMtnMove's .rodata now (config/splits_manual.tsv)

// D_002FDA98: the end of unk/TskMtnMove's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveGenStepByMotionFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveGenStepHitFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveGenStepFunc);

extern int s_moveGenStepByMotionFunc;
extern int s_moveGenStepHitFunc;
extern int s_moveGenStepFunc;

// The steps the types share: 0..7 walk; 8..14 do the same, their motion driven by a TskMtnMove.
static inline bool isRun(const int &type) { return type >= 8; }

// Sets up the steps for the type: m_targetOid is an object's id (types 3, 4),
// or the address of a velocity (0), a distance (1, 2) or a place (5, 6, 7).
extern "C" float moveGenInit(TskMoveTypeGen *arg0)
{
    float dist;
    float angle = 0.0f;
    vu0CopyVector(arg0->m_lastPos.f, arg0->m_pos.f);
    switch (arg0->m_type) {
    case 0:
    case 8: {
        const float *vel = (const float *)arg0->m_targetOid;
        arg0->m_vel.f[0] = vel[0];
        arg0->m_vel.f[1] = vel[1];
        arg0->m_vel.f[2] = vel[2];
        angle = vecToYaw(arg0->m_vel.f[0], arg0->m_vel.f[2]);
        arg0->m_cnt = (unsigned int)arg0->m_baseSpeed;
        if (isRun(arg0->m_type)) {
            arg0->m_mtnTask = (int)objPlayMotionTurned(arg0->m_oid, arg0->m_mtn, -1, 0x100, 0, arg0->m_mtnSpeed, angle);
            arg0->m_halfCnt = 0;
        } else {
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    }
    case 1:
    case 9: {
        angle = arg0->m_rot.f[1];
        arg0->m_cnt = (unsigned int)arg0->m_baseSpeed;
        arg0->m_speed = *(const float *)arg0->m_targetOid;
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        if (isRun(arg0->m_type)) {
            arg0->m_mtnTask = 0;
            arg0->m_mtnTask = (int)objPlayMotionTurned(arg0->m_oid, arg0->m_mtn, -1, 0x100, 0, arg0->m_mtnSpeed, 32769.0f);
            arg0->m_halfCnt = 0;
        } else {
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    }
    case 3:
    case 4:
    case 11:
    case 12:
        arg0->m_curTargetOid = arg0->m_targetOid;
        arg0->m_speed = arg0->m_baseSpeed;
        gamGetPos(&g_gamMan, arg0->m_targetOid, arg0->m_targetPos.f);
        angle = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        angle = arg0->m_speed < 0.0f ? wrapPi(angle + 3.14159265358979323846) : wrapPi(angle);
        arg0->m_mtnTask = 0;
        if (isRun(arg0->m_type)) {
            arg0->m_cnt = mtnStepsForWay(arg0->m_oid, arg0->m_chrID, angle, dist, &arg0->m_mtnTask, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
            arg0->m_cnt = (int)(dist / arg0->m_speed);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        if (arg0->m_type == 4 || arg0->m_type == 12) {
            arg0->m_cnt = arg0->m_fixedCnt = arg0->m_stepCount;
        }
        break;
    case 5:
    case 13:
        arg0->m_speed = arg0->m_baseSpeed;
        { const float *to = (const float *)arg0->m_targetOid;
        arg0->m_targetPos.f[0] = to[0];
        arg0->m_targetPos.f[1] = to[1];
        arg0->m_targetPos.f[2] = to[2];
        arg0->m_targetPos.f[3] = to[3];
        }
        angle = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        if (isRun(arg0->m_type)) {
            arg0->m_mtnTask = 0;
            arg0->m_cnt = mtnStepsForWay(arg0->m_oid, arg0->m_chrID, angle, dist, &arg0->m_mtnTask, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
            arg0->m_cnt = (int)(dist / arg0->m_speed);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    case 7:
        arg0->m_speed = arg0->m_baseSpeed;
        { const float *to = (const float *)arg0->m_targetOid;
        arg0->m_targetPos.f[0] = to[0];
        arg0->m_targetPos.f[1] = to[1];
        arg0->m_targetPos.f[2] = to[2];
        arg0->m_targetPos.f[3] = to[3];
        }
        angle = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
        arg0->m_cnt = (int)(dist / arg0->m_speed);
        angle = wrapPi(angle);
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        break;
    case 2:
    case 10:
        arg0->m_moveDist = *(const float *)arg0->m_targetOid;
        angle = arg0->m_rot.f[1];
        arg0->m_cnt = (unsigned int)arg0->m_baseSpeed;
        arg0->m_speed = arg0->m_moveDist / arg0->m_cnt;
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        if (isRun(arg0->m_type)) {
            arg0->m_mtnTask = (int)objPlayMotionTurned(arg0->m_oid, arg0->m_mtn, -1, 0x100, 0, arg0->m_mtnSpeed, 32769.0f);
            arg0->m_halfCnt = 0;
        } else {
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    case 6:
    case 14:
        { const float *to = (const float *)arg0->m_targetOid;
        arg0->m_targetPos.f[0] = to[0];
        arg0->m_targetPos.f[1] = to[1];
        arg0->m_targetPos.f[2] = to[2];
        arg0->m_targetPos.f[3] = to[3];
        }
        angle = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        if (isRun(arg0->m_type)) {
            arg0->m_cnt = mtnStepsForWay(arg0->m_oid, arg0->m_chrID, angle, dist, &arg0->m_mtnTask, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            arg0->m_cnt = (int)arg0->m_baseSpeed;
            arg0->m_speed = (int)(dist / arg0->m_cnt);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        break;
    }
    if (isRun(arg0->m_type)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_moveGenStepByMotionFunc;
    } else if (arg0->m_obj->checkFlg(0x40) && !arg0->m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_moveGenStepHitFunc;
    } else {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_moveGenStepFunc;
    }
    return angle;
}

extern "C" float moveGenAim(TskMoveTypeGen *arg0)
{
    float dist;
    float angle = 0.0f;
    float *pos = arg0->m_pos.f;
    DogActor *actor = getDogActor(&D_006FBD80, arg0->m_chrID);
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    int task = static_cast<ACHRstat *>(arg0->m_obj)->m_mtnTaskID;
    if (!taskIsAlive(&g_gamTaskMan, task)) {
        actor = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *rot = arg0->m_rot.f;
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
    } else {
        arg0->m_rot.f[1] = static_cast<TskMtnMove *>(taskFind(&g_gamTaskMan, task))->m_yaw;
    }
    vu0CopyVector(arg0->m_lastPos.f, pos);
    switch (arg0->m_type) {
    case 3:
    case 4:
    case 11:
    case 12: {
        arg0->m_curTargetOid = arg0->m_targetOid;
        arg0->m_speed = arg0->m_baseSpeed;
        gamGetPos(&g_gamMan, arg0->m_targetOid, arg0->m_targetPos.f);
        angle = vecToYawLength(&dist, arg0->m_targetPos.f[0] - pos[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        angle = arg0->m_speed < 0.0f ? wrapPi(angle + 3.14159265358979323846) : wrapPi(angle);
        arg0->m_mtnTask = 0;
        if (isRun(arg0->m_type)) {
            arg0->m_cnt = mtnStepsForWay(arg0->m_oid, arg0->m_chrID, 32769.0f, dist, &arg0->m_mtnTask, arg0->m_mtn, arg0->m_mtnSpeed);
            arg0->m_halfCnt = arg0->m_cnt / 2;
        } else {
            if (arg0->m_speed == 0.0f) arg0->m_speed = 1.0f;
            arg0->m_cnt = (int)(dist / arg0->m_speed);
            angle = wrapPi(angle);
            arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
            arg0->m_vel.f[1] = 0.0f;
            arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        }
        if (arg0->m_type == 4 || arg0->m_type == 12) arg0->m_cnt = arg0->m_fixedCnt;
        break;
    }
    }
    if (isRun(arg0->m_type)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_moveGenStepByMotionFunc;
    } else if (arg0->m_obj->checkFlg(0x40) && !arg0->m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_moveGenStepHitFunc;
    } else {
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_moveGenStepFunc;
    }
    return angle;
}

extern "C" int moveGenStart(TskMoveTypeGen *arg0)
{
    if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0 ||
        arg0->m_cnt == 1) {
        objGetRot(arg0->m_obj, arg0->m_rot.f);
        arg0->m_cnt = 2;
        return 0;
    }
    arg0->m_mtnTask = 0;
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p30 = arg0->m_pos.f;
        p30[0] = d->m_pos.m_x;
        p30[1] = d->m_pos.m_y;
        p30[2] = d->m_pos.m_z;
    }
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p40 = arg0->m_rot.f;
        p40[0] = d->m_rot.m_x;
        p40[1] = d->m_rot.m_y;
        p40[2] = d->m_rot.m_z;
    }
    arg0->m_rot.f[1] = (getDogActor(&D_006FBD80, arg0->m_chrID))->getCurRotY();
    float f = moveGenInit((TskMoveTypeGen *)arg0);
    if (arg0->m_type < 8) {
        objTurnTo(arg0->m_oid, f, arg0->m_rotSpeed);
    } else {
        objTurnFromTo(arg0->m_oid, arg0->m_rot.f[1], f, arg0->m_rotSpeed);
    }
    return 0;
}


extern "C" int moveGenStepHit(TskMoveTypeGen *arg0)
{
    GamStatOut out;
    float *temp_s1;

    temp_s1 = arg0->m_pos.f;
    if ((arg0->m_flg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    if (gamCheckHitAt(&g_gamMan, arg0->m_oid, &out, 0) != 0) {
        vu0CopyVector(temp_s1, (const float *)&arg0->m_lastPos);
        scePrintf(D_002FDBF0, out.m_oid);
        return 0;
    }
    sceVu0AddVector((float *)temp_s1, (float *)temp_s1, (const float *)&arg0->m_vel);
    if (objMoveTo(arg0->m_obj, (float *)temp_s1) != 0) {
        arg0->m_cnt--;
        vu0CopyVector((float *)&arg0->m_lastPos, temp_s1);
        return 0;
    }
    return moveGenAimAgain(arg0);
}

extern "C" int moveGenStep(TskMoveTypeGen *arg0)
{
    TskVec4 *pos = &arg0->m_pos;

    if ((arg0->m_flg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&arg0->m_vel);
    objPutOnGround(arg0->m_obj, pos->f);
    arg0->m_cnt = arg0->m_cnt - 1;
    return 0;
}

extern "C" int moveGenStepByMotion(TskMoveTypeGen *arg0)
{
    float dist;
    float ang;
    int cnt;

    if (arg0->m_flg & 1) {
        if (arg0->m_flg & 2) {
            if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) == 0) {
                int a = arg0->m_mtnTask;
                arg0->m_flg &= ~2;
                ((TskMtnMove *)a)->m_flags &= ~1;
            }
        } else if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            int b = arg0->m_mtnTask;
            arg0->m_flg |= 2;
            ((TskMtnMove *)b)->m_flags |= 1;
        }
    }
    if (arg0->m_cnt < arg0->m_halfCnt) {
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p30 = arg0->m_pos.f;
            p30[0] = d->m_pos.m_x;
            p30[1] = d->m_pos.m_y;
            p30[2] = d->m_pos.m_z;
        }
        ang = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        arg0->m_cnt = mtnStepsForWay(
            arg0->m_oid,
            (unsigned short)arg0->m_chrID,
            ang,
            dist,
            &arg0->m_mtnTask,
            arg0->m_mtn,
            arg0->m_mtnSpeed);
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p40 = arg0->m_rot.f;
            p40[0] = d->m_rot.m_x;
            p40[1] = d->m_rot.m_y;
            p40[2] = d->m_rot.m_z;
        }
        objTurnFromTo(arg0->m_oid, arg0->m_rot.f[1], ang, 1.0f);
        cnt = arg0->m_cnt;
        if (cnt >= 6) {
            arg0->m_halfCnt = cnt / 2;
        } else {
            arg0->m_halfCnt = 0;
        }
    }
    arg0->m_cnt--;
    return 0;
}

int TskMoveTypeGen::exec(int, int, void *)
{
    TskMoveTypeGen *arg0 = this;
    if (arg0->m_cnt > 0) {
        return (arg0->*(arg0->m_func))();
    } else {
        return moveGenAimAgain((TskMoveTypeGen *)arg0);
    }
}

extern "C" int moveGenAimAgain(TskMoveTypeGen *arg0)
{
    int temp_v0;
    int temp_v1;

    temp_v1 = arg0->m_type;
    if (temp_v1 < 3) {
        goto fail;
    }
    if (temp_v1 >= 5) {
        if (temp_v1 >= 0xD) {
            goto fail;
        }
        if (temp_v1 < 0xB) {
            goto fail;
        }
    }
    if ((unsigned int)arg0->m_chrID >= 0x201U) {
        arg0->m_chrID = arg0->m_obj->getChrID();
    }
    moveGenTurn(arg0, moveGenAim(arg0));
    temp_v0 = arg0->m_fixedCnt;
    if (temp_v0 > 0) {
        arg0->m_cnt = temp_v0;
    }
    if (arg0->m_cnt == 0) {
        arg0->m_vel.f[0] = 0.0f;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = 0.0f;
    }
    return 0;

fail:
    objStopMotion(arg0->m_oid);
    return 1;
}

// Angle kept in -pi..pi.
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

// The actor theNo's position or rotation, copied through pointers.
#define GET_ACTOR_VEC(theVec, theNo, theField) \
    { \
        DogActor *a = D_006FBD80.getActor(theNo); \
        float *d = (theVec).f; \
        d[0] = a->theField.m_x; \
        d[1] = a->theField.m_y; \
        d[2] = a->theField.m_z; \
    }


// Turns the object to theAngle. When it has turn motions and theAngle is less
// than theRange away from straight behind it, it plays one of them (then
// theFunc runs once the turn ends); otherwise it turns while it walks.
#define TURN_TO(theSelf, theWalk, theAngle, theRange, theFunc) \
    if (theWalk) { \
        TURN_BY_MOTION(theSelf, theAngle, theRange, theFunc, 32769.0f, 1, 0) \
        objTurnTo(theSelf->m_oid, theAngle, theSelf->m_rotSpeed); \
    } else { \
        TURN_BY_MOTION(theSelf, theAngle, theRange, theFunc, yaw, 0, 1) \
        objTurnFromTo(theSelf->m_oid, yaw, theAngle, theSelf->m_rotSpeed); \
    }
#define TURN_BY_MOTION(theSelf, theAngle, theRange, theFunc, theFrom, theArg4, theArg5) \
        if (theSelf->m_turnMtnNeg != -1 || theSelf->m_turnMtnPos != -1) { \
            float back = wrapPi(yaw + 3.14159265358979323846); \
            if (ABS_F(wrapPi(theAngle - back)) < theRange) { \
                if (theAngle - yaw < 0.0f) objTurnToByMotion(theSelf->m_oid, theAngle, theSelf->m_turnMtnNeg, theSelf->m_rotSpeed, theFrom, theArg4, theArg5); \
                else objTurnToByMotion(theSelf->m_oid, theAngle, theSelf->m_turnMtnPos, theSelf->m_rotSpeed, theFrom, theArg4, theArg5); \
                theSelf->m_cnt = 1; \
                *(m2c_block8 *)&theSelf->m_func = *(m2c_block8 *)&theFunc; \
                return; \
            } \
        }

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDBF0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveGenStartFunc);
extern const int s_moveGenStartFunc[2];

extern "C" void moveGenTurn(TskMoveTypeGen *arg0, float angle)
{
    float yaw = arg0->m_rot.f[1];
    TURN_TO(arg0, arg0->m_type < 8, angle, arg0->m_turnThreshold, s_moveGenStartFunc)
}

extern const int s_moveRoundStepActorFunc[2];
extern const int s_moveRoundStepFunc[2];
extern const int s_moveRoundAimFunc[2];
// moveRoundCtor: theTarget is an object id (modes 0, 2) or a point (1, 3)
TskMoveTypeRound::TskMoveTypeRound(int theOid, int theMode, int theTarget, int theMtn, float theRadius, float theSpeed, float theMtnSpeed)
{
    m_oid = theOid;
    m_obj = g_gamMan.getACHRstat(theOid);
    m_chrID = m_obj->m_chrID;
    m_radius = theRadius;
    m_speed = theSpeed;
    m_dir = 1.0f;
    m_mode = theMode;
    GET_ACTOR_VEC(m_pos, m_chrID, m_pos);
    GET_ACTOR_VEC(m_rot, m_chrID, m_rot);
    switch (theMode) {
    case 0:
        m_targetOid = theTarget;
        m_targetChrID = gamGetChrID(&g_gamMan, theTarget);
        GET_ACTOR_VEC(m_targetPos, m_targetChrID, m_pos);
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveRoundStepActorFunc;
        chrPlayMotion(m_chrID, theMtn, 0, 0x100, theOid, theMtnSpeed, 0);
        break;
    case 1:
        m_targetPos.f[0] = ((TskVec4 *)theTarget)->f[0];
        m_targetPos.f[1] = ((TskVec4 *)theTarget)->f[1];
        m_targetPos.f[2] = ((TskVec4 *)theTarget)->f[2];
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveRoundStepFunc;
        chrPlayMotion(m_chrID, theMtn, 0, 0x100, theOid, theMtnSpeed, 0);
        break;
    case 2:
        m_targetOid = theTarget;
        m_targetChrID = gamGetChrID(&g_gamMan, theTarget);
        GET_ACTOR_VEC(m_targetPos, m_targetChrID, m_pos);
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveRoundAimFunc;
        m_mtnTask = (TskMtnMove *)objPlayMotionTurned(theOid, theMtn, -1, 0x100, 0, theMtnSpeed, 32769.0f);
        break;
    case 3:
        m_targetPos.f[0] = ((TskVec4 *)theTarget)->f[0];
        m_targetPos.f[1] = ((TskVec4 *)theTarget)->f[1];
        m_targetPos.f[2] = ((TskVec4 *)theTarget)->f[2];
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveRoundStepFunc;
        m_mtnTask = (TskMtnMove *)objPlayMotionTurned(theOid, theMtn, -1, 0x100, 0, theMtnSpeed, 32769.0f);
        break;
    }
}

TskMoveTypeRound::~TskMoveTypeRound()
{
}

void TskMoveTypeRound::term()
{
}

extern "C" void objSetRot(ObjStat *, float *);
extern "C" int TskMoveTypeRound__vfunc_04(TskMoveTypeRound *arg0)
{
    GamStatOut out;

    (arg0->*(arg0->m_func))();
    if ((gamCheckHitAt(&g_gamMan, arg0->m_oid, &out, 0) != 0 && arg0->m_obj->checkFlg(0x40)) ||
        objMoveTo(arg0->m_obj, arg0->m_pos.f) == 0) {
        scePrintf(D_002FDBF0, out.m_oid);
        if (!(arg0->m_flg & 1)) {
            arg0->m_obj->setFlg(0x1000);
        }
        arg0->m_flg |= 1;
        vu0CopyVector(arg0->m_pos.f, arg0->m_prevPos.f);
        if (!(arg0->m_flg & 2)) {
            arg0->m_flg |= 2;
            arg0->m_dir = -arg0->m_dir;
            arg0->m_obj->unsetFlg(0x1000);
        } else if (g_gamMan.getVCount() % 60 == 0) {
            arg0->m_flg &= ~2;
        }
    } else {
        vu0CopyVector(arg0->m_prevPos.f, arg0->m_pos.f);
        arg0->m_obj->unsetFlg(0x1000);
        if (arg0->m_flg & 1) {
            arg0->m_obj->unsetFlg(0x1000);
        }
        arg0->m_flg &= ~1;
    }
    objSetRot(arg0->m_obj, arg0->m_rot.f);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveRoundStepActorFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveRoundStepFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveRoundAimFunc);

extern "C" void moveRoundStep(TskMoveTypeRound *arg0) {
    float dist;
    float angle = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
    float x, z;
    if (dist < arg0->m_radius - 10.0f) {
        x = sinf(angle) * arg0->m_speed;
        z = cosf(angle) * arg0->m_speed;
    } else if (arg0->m_radius + 10.0f < dist) {
        x = -sinf(angle) * arg0->m_speed;
        z = -cosf(angle) * arg0->m_speed;
    } else {
        x = z = 0.0f;
    }
    angle = arg0->m_dir < 0.0f ? angle + 1.57079632679489661923 : angle - 1.57079632679489661923;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    arg0->m_rot.f[1] = angle;
    if (arg0->m_mode == 3) {
        float *pos = arg0->m_pos.f;
        arg0->m_mtnTask->m_yaw = angle;
        DogActor *actor = &D_006FE6A0[arg0->m_chrID];
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
        arg0->m_pos.f[0] -= x;
        arg0->m_pos.f[2] -= z;
        return;
    }
    arg0->m_pos.f[0] += sinf(angle) * arg0->m_speed;
    arg0->m_pos.f[2] += cosf(angle) * arg0->m_speed;
    arg0->m_pos.f[0] += x;
    arg0->m_pos.f[2] += z;
}

extern unsigned int D_007A3220;
extern "C" void moveRoundAim(TskMoveTypeRound *arg0) {
    volatile float predicted[4];
    float dist;
    float *pos = &arg0->m_targetPos.f[0];
    DogActor *target = getDogActor(&D_006FBD80, arg0->m_targetChrID);
    pos[0] = target->m_pos.m_x;
    pos[1] = target->m_pos.m_y;
    pos[2] = target->m_pos.m_z;
    float angle = vecToYawLength(&dist, pos[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
    float x, z;
    float c;
    if (dist < arg0->m_radius - 10.0f) {
        x = -sinf(angle) * arg0->m_speed;
        z = -cosf(angle) * arg0->m_speed;
    } else if (arg0->m_radius + 10.0f < dist) {
        x = sinf(angle) * arg0->m_speed;
        z = cosf(angle) * arg0->m_speed;
    } else {
        x = z = 0.0f;
    }
    if (arg0->m_dir < 0.0f) {
        angle += 1.57079632679489661923;
    } else {
        angle -= 1.57079632679489661923;
    }
    DogActor *other = getDogActor(&D_006FBD80, arg0->m_chrID);
    float pz = other->m_pos.m_z + z;
    float px = other->m_pos.m_x + x;
    predicted[1] = other->m_pos.m_y;
    predicted[2] = pz;
    predicted[0] = px;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    if((x != 0.0f || z != 0.0f) && !(arg0->m_flg & 4)) {
        angle = vecToYaw(arg0->m_targetPos.f[0] - px, arg0->m_targetPos.f[2] - pz);
        arg0->m_flg |= 4;
    } else {
        if ((D_007A3220 % 180) == 0) arg0->m_flg &= ~4;
    }
    arg0->m_rot.f[1] = angle;
    arg0->m_mtnTask->m_yaw = angle;
    float *out = &arg0->m_pos.f[0];
    other = getDogActor(&D_006FBD80, arg0->m_chrID);
    out[0] = other->m_pos.m_x;
    out[1] = other->m_pos.m_y;
    out[2] = other->m_pos.m_z;
}

extern "C" void moveRoundStepActor(TskMoveTypeRound *arg0) {
    float dist;
    float *pos = arg0->m_targetPos.f;
    DogActor *actor = &D_006FE6A0[arg0->m_targetChrID];
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    float angle = vecToYawLength(&dist, pos[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
    float x, z;
    if (dist < arg0->m_radius - 10.0f) {
        x = -sinf(angle) * arg0->m_speed;
        z = -cosf(angle) * arg0->m_speed;
    } else if (arg0->m_radius + 10.0f < dist) {
        x = sinf(angle) * arg0->m_speed;
        z = cosf(angle) * arg0->m_speed;
    } else {
        x = z = 0.0f;
    }
    angle = arg0->m_dir < 0.0f ? angle + 1.57079632679489661923 : angle - 1.57079632679489661923;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    arg0->m_rot.f[1] = angle;
    arg0->m_pos.f[0] += sinf(angle) * arg0->m_speed + x;
    arg0->m_pos.f[2] += cosf(angle) * arg0->m_speed + z;
    if(x != 0.0f && z != 0.0f) arg0->m_rot.f[1] = vecToYaw(arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_pathNextPointOnceFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_pathNextPointLoopFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_pathNextPointRandomNFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_pathNextPointRandomFunc);

// NON_MATCHING: 3/150 differ, 2 edits
struct PathFnCopy { int w[2]; };
extern const PathFnCopy s_pathNextPointOnceFunc, s_pathNextPointLoopFunc, s_pathNextPointRandomNFunc, s_pathNextPointRandomFunc;
// movePathCtor
TskMovePointPath::TskMovePointPath(int theOid, unsigned int theType, int theNum, int thePath, float theSpeed, int theMtn, float theMtnSpeed)
{
    m_oid = theOid;
    m_obj = g_gamMan.getACHRstat(theOid);
    float *pos = m_pos.f;
    float *rot = m_rot.f;
    m_chrID = m_obj->getChrID();
    m_type = theType;
    m_pathTop = thePath;
    m_pointNum = theNum;
    m_speed = theSpeed;
    m_mtn = theMtn;
    m_mtnSpeed = theMtnSpeed;
    m_pointIdx = 0;
    m_mtnTask = 0;
    DogActor *actor = D_006FBD80.getActor(m_chrID);
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    actor = D_006FBD80.getActor(m_chrID);
    rot[0] = actor->m_rot.m_x;
    rot[1] = actor->m_rot.m_y;
    rot[2] = actor->m_rot.m_z;
    switch (m_type) {
    case 0:
    case 4:
        m_points = (float *)m_pathTop;
        *(PathFnCopy *)&m_func = s_pathNextPointOnceFunc;
        break;
    case 1:
    case 5:
        m_points = (float *)m_pathTop;
        *(PathFnCopy *)&m_func = s_pathNextPointLoopFunc;
        break;
    case 2:
    case 6:
        m_points = (float *)(m_pathTop + (rand() % m_pointNum) * 8);
        *(PathFnCopy *)&m_func = s_pathNextPointRandomNFunc;
        break;
    case 3:
    case 7:
        m_points = (float *)(m_pathTop + (rand() % m_pointNum) * 8);
        *(PathFnCopy *)&m_func = s_pathNextPointRandomFunc;
        break;
    }
    if (m_type < 4) {
        chrPlayMotion(m_chrID, m_mtn, 0, 0x100, theOid, m_mtnSpeed, 0);
    }
    movePathAim(this);
}

TskMovePointPath::~TskMovePointPath()
{
}

void TskMovePointPath::term()
{
}

int TskMovePointPath::exec(int, int, void *)
{
    TskMovePointPath *arg0 = this;
    if (arg0->m_cnt > 0) {
        if (arg0->m_type < 4) {
            sceVu0AddVector((float *)arg0->m_pos.f, (float *)arg0->m_pos.f, (const float *)arg0->m_vel.f);
        } else {
            objGetPos((ObjStat *)arg0->m_obj, (float *)arg0->m_pos.f);
        }
        if (objMoveTo((ObjStat *)arg0->m_obj, (float *)arg0->m_pos.f) != 0) {
            arg0->m_cnt--;
        }
        return 0;
    }
    if ((arg0->*(arg0->m_func))() != 0) {
        objPlayMotionTurned(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_mtnSpeed, 32769.0f);
        return 1;
    }
    movePathAim((TskMovePointPath *)arg0);
    return 0;
}

int TskMovePointPath::nextPointOnce()
{
    int limit = m_pointNum - 1;
    if (m_pointIdx++ < limit) {
        m_points += 2;
        return 0;
    }
    return 1;
}

int TskMovePointPath::nextPointLoop()
{
    int limit = m_pointNum - 1;
    if (m_pointIdx++ < limit) {
        m_points += 2;
    } else {
        m_pointIdx = 0;
        m_points = (float *)m_pathTop;
    }
    return 0;
}

int TskMovePointPath::nextPointRandomN()
{
    int old = m_pointIdx++;

    if (old < m_pointNum) {
        m_points = (float *)(m_pathTop + ((rand() % m_pointNum) * 8));
        return 0;
    }
    return 1;
}

int TskMovePointPath::nextPointRandom()
{
    m_points = (float *)(m_pathTop + ((rand() % m_pointNum) * 8));
    return 0;
}


extern "C" void movePathAim(TskMovePointPath *arg0)
{
    float dist;
    float angle;
    float *p;
    TskVec4 *pos = &arg0->m_pos;

    gamGetPos(&g_gamMan, arg0->m_oid, (float *)pos);
    p = arg0->m_points;
    angle = vecToYawLength(&dist, p[0] - pos->f[0], p[1] - arg0->m_pos.f[2]);
    if (arg0->m_type < 4) {
        float s = sinf(angle);
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[0] = s * arg0->m_speed;
        float c = cosf(angle) * arg0->m_speed;
        int steps = (int)(dist / arg0->m_speed);
        arg0->m_rot.f[1] = angle;
        arg0->m_vel.f[2] = c;
        arg0->m_cnt = steps;
        gamSetRot(&g_gamMan, arg0->m_oid, arg0->m_rot.f);
    } else {
        arg0->m_cnt = mtnStepsForWay(
            arg0->m_oid,
            (unsigned short)arg0->m_chrID,
            angle,
            dist,
            &arg0->m_mtnTask,
            arg0->m_mtn,
            arg0->m_mtnSpeed);
    }
}

extern "C" int oidIsCharacter(unsigned int);
extern "C" int gamGetSectorIdIn(GamMan *, unsigned int, int);
extern "C" int gamFindPath(GamMan *, int, int, int, SctCellPath *);
extern int s_moveSectaStepMotionFunc;
extern int s_moveSectaStepHitFunc;
extern int s_moveSectaStepFunc;
TskMoveSectaFindPath::TskMoveSectaFindPath(unsigned int theOid, int theSecta, int *theFlg, int theMtn, int theTurn, int theE, float theSpeed, float theMtnSpeed)
{
    float temp_f1;
    int temp_a0;
    int temp_v0_2;
    ACHRstat *obj;

    m_oid = theOid;
    obj = g_gamMan.getACHRstat(theOid);
    m_obj = obj;
    m_chrID = obj->m_chrID;
    achrGetValue(obj, 0x1100, (void *)&m_mtn);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1103, (void *)&m_mtnSpeed);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1101, (void *)&m_turnMtnPos);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1102, (void *)&m_turnMtnNeg);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1105, (void *)&m_turnThreshold);
    achrGetValue(static_cast<ACHRstat *>(m_obj), 0x1104, (void *)&m_rotSpeed);
    temp_v0_2 = oidIsCharacter(m_oid);
    if (temp_v0_2 != 0) {
        m_startSecta = gamGetSectorIdIn(&g_gamMan, m_oid, temp_v0_2);
    } else {
        m_startSecta = m_obj->getSectaID();
    }
    m_endSecta = theSecta;
    temp_f1 = m_mtnSpeed * (1.0f / 60.0f);
    m_speedVec.f[0] = theSpeed;
    m_parentState = theFlg;
    m_waypointIdx = 0;
    m_cnt = 0;
    m_turnMode = theTurn;
    m_mtnTask = 0;
    m_mtnSpeed = temp_f1;
    if ((theTurn > 0) && (!(temp_f1 > 0.0001f) || !(temp_f1 < 1.0f))) {
        m_mtnSpeed = (1.0f / 60.0f);
    }
    gamFindPath(&g_gamMan, oidIsCharacter(theOid), m_startSecta, m_endSecta, (SctCellPath *)m_waypoints);
    if (m_waypointNum > 0) {
        moveSectaAim(this);
    } else {
        if (m_parentState != 0) *m_parentState = 4;
    }
    if (m_turnMode > 0) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveSectaStepMotionFunc;
        return;
    }
    if (m_obj->checkFlg(0x40) && !m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveSectaStepHitFunc;
    } else {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_moveSectaStepFunc;
    }
}

TskMoveSectaFindPath::~TskMoveSectaFindPath()
{
}

void TskMoveSectaFindPath::term()
{
}

extern "C" int moveSectaStart(TskMoveSectaFindPath *arg0)
{
    float dist, angle;
    if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0 || (unsigned int)arg0->m_cnt == 1) {
        objGetRot(arg0->m_obj, arg0->m_rot.f);
        arg0->m_cnt = 2;
    } else {
        arg0->m_mtnTask = 0;
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *pos = arg0->m_pos.f;
        pos[0] = d->m_pos.m_x; pos[1] = d->m_pos.m_y; pos[2] = d->m_pos.m_z;
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[1] = (getDogActor(&D_006FBD80, arg0->m_chrID))->getCurRotY();
        arg0->m_rot.f[2] = 0.0f;
        TskPathWaypoint **list = arg0->m_waypoints;
        TskPathWaypoint *target = list[arg0->m_waypointIdx];
        angle = vecToYawLength(&dist, target->m_x - pos[0], target->m_z - arg0->m_pos.f[2]);
        if (arg0->m_turnMode <= 0) {
            float speed0 = arg0->m_speedVec.f[0];
            float zero = 0.0f;
            if (speed0 == zero) arg0->m_speedVec.f[0] = 1.0f;
            float sn = sinf(angle) * arg0->m_speedVec.f[0];
            arg0->m_vel.f[1] = zero;
            arg0->m_vel.f[0] = sn;
            float cs = cosf(angle) * arg0->m_speedVec.f[0];
            float frames = dist / arg0->m_speedVec.f[0];
            arg0->m_vel.f[2] = cs;
            arg0->m_cnt = (int)frames;
            chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
        } else {
            arg0->m_cnt = mtnStepsForWay(arg0->m_oid, (unsigned short)arg0->m_chrID, angle, dist, &arg0->m_mtnTask, arg0->m_mtn, arg0->m_mtnSpeed);
        }
        int actor = arg0->m_oid;
        float speed = arg0->m_rotSpeed;
        if (arg0->m_turnMode <= 0) { objTurnTo(actor, angle, speed); return 0; }
        else objTurnFromTo(actor, arg0->m_rot.f[1], angle, speed);
    }
    return 0;
}

extern "C" int moveSectaStepHit(TskMoveSectaFindPath *arg0)
{

    GamStatOut out;
    TskVec4 *pos = &arg0->m_pos;

    if ((arg0->m_rotFlg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    if (gamCheckHitAt(&g_gamMan, arg0->m_oid, &out, 0) != 0) {
        vu0CopyVector(pos->f, (const float *)&arg0->m_prevPos);
        scePrintf(D_002FDBF0, out.m_oid);
        return 0;
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&arg0->m_vel);
    if (objMoveTo((ObjStat *)arg0->m_obj, (float *)pos) != 0) {
        arg0->m_cnt--;
        vu0CopyVector((float *)&arg0->m_prevPos, pos->f);
        return 0;
    }
    moveSectaAim((TskMoveSectaFindPath *)arg0);
    return 0;
}

extern "C" int moveSectaStep(TskMoveSectaFindPath *arg0)
{
    TskVec4 *pos = &arg0->m_pos;

    if ((arg0->m_rotFlg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&arg0->m_vel);
    objPutOnGround(arg0->m_obj, pos->f);
    arg0->m_cnt = arg0->m_cnt - 1;
    return 0;
}

extern "C" int moveSectaStepByMotion(TskMoveSectaFindPath *arg0)
{
    float dist;
    float ang;
    int cnt;

    if (arg0->m_rotFlg & 1) {
        if (arg0->m_rotFlg & 2) {
            if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) == 0) {
                int a = arg0->m_mtnTask;
                arg0->m_rotFlg &= ~2;
                ((TskMtnMove *)a)->m_flags &= ~1;
            }
        } else if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(arg0->m_obj)->m_rotTaskID) != 0) {
            int b = arg0->m_mtnTask;
            arg0->m_rotFlg |= 2;
            ((TskMtnMove *)b)->m_flags |= 1;
        }
    }
    if (arg0->m_cnt < arg0->m_halfCnt) {
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p = arg0->m_pos.f;
            p[0] = d->m_pos.m_x;
            p[1] = d->m_pos.m_y;
            p[2] = d->m_pos.m_z;
        }
        ang = vecToYawLength(&dist, arg0->m_targetPos.f[0] - arg0->m_pos.f[0], arg0->m_targetPos.f[2] - arg0->m_pos.f[2]);
        arg0->m_cnt = mtnStepsForWay(
            arg0->m_oid,
            (unsigned short)arg0->m_chrID,
            ang,
            dist,
            &arg0->m_mtnTask,
            arg0->m_mtn,
            arg0->m_mtnSpeed);
        {
            DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
            float *p = arg0->m_rot.f;
            p[0] = d->m_rot.m_x;
            p[1] = d->m_rot.m_y;
            p[2] = d->m_rot.m_z;
        }
        objTurnFromTo(arg0->m_oid, arg0->m_rot.f[1], ang, 1.0f);
        cnt = arg0->m_cnt;
        if (cnt >= 6) {
            arg0->m_halfCnt = cnt / 2;
        } else {
            arg0->m_halfCnt = 0;
        }
    }
    arg0->m_cnt--;
    return 0;
}

int TskMoveSectaFindPath::exec(int, int, void *)
{
    TskMoveSectaFindPath *arg0 = this;
    if (arg0->m_cnt > 0) {
        return (arg0->*(arg0->m_func))();
    }
    if (arg0->m_waypointIdx++ >= arg0->m_waypointNum - 1) {
        if (arg0->m_parentState != 0) {
            *arg0->m_parentState |= 2;
        }
        return 1;
    }
    moveSectaAim((TskMoveSectaFindPath *)arg0);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStepMotionFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStepHitFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStepFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStartFunc);

extern const int s_moveSectaStartFunc[2];

extern "C" void moveSectaAim(TskMoveSectaFindPath *arg0)
{
    float dist, angle;
    GET_ACTOR_VEC(arg0->m_pos, arg0->m_chrID, m_pos);
    arg0->m_rot.f[0] = 0.0f;
    arg0->m_rot.f[1] = D_006FBD80.getActor(arg0->m_chrID)->getCurRotY();
    arg0->m_rot.f[2] = 0.0f;
    TskPathWaypoint **list = arg0->m_waypoints;
    TskPathWaypoint *target = list[arg0->m_waypointIdx];
    angle = vecToYawLength(&dist, target->m_x - arg0->m_pos.f[0], target->m_z - arg0->m_pos.f[2]);
    if (arg0->m_turnMode <= 0) {
        if (arg0->m_speedVec.f[0] == 0.0f) arg0->m_speedVec.f[0] = 1.0f;
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speedVec.f[0];
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speedVec.f[0];
        arg0->m_cnt = (int)(dist / arg0->m_speedVec.f[0]);
        chrPlayMotion(arg0->m_chrID, arg0->m_mtn, 0, 0x100, arg0->m_oid, arg0->m_mtnSpeed, 0);
    } else {
        arg0->m_cnt = mtnStepsForWay(arg0->m_oid, (unsigned short)arg0->m_chrID, angle, dist, &arg0->m_mtnTask, arg0->m_mtn, arg0->m_mtnSpeed);
    }
    float yaw = arg0->m_rot.f[1];
    TURN_TO(arg0, arg0->m_turnMode <= 0, angle, arg0->m_turnThreshold, s_moveSectaStartFunc)
}

TskMoveSecta::TskMoveSecta(int theOid, int theType, int theNum, int theTarget, float theSpeed, int theMtn, float theMtnSpeed)
{
    int isMove = theType < 6;
    int isTurn = !isMove;
    m_oid = theOid;
    ACHRstat *obj = g_gamMan.getACHRstat(theOid);
    m_obj = obj;
    m_chrID = obj->getChrID();
    m_type = theType;
    m_count = theNum;
    m_remain = theNum;
    m_state = 0;
    m_speed = theSpeed;
    m_target = theTarget;
    m_mtn = theMtn;
    m_mtnSpeed = theMtnSpeed;
    m_taskSlot = &obj->m_actionTaskID;
    switch (theType) {
    case 0:
    case 1:
    case 6:
    case 7: {
        m_sectaPtr = m_target;
        TskMoveSectaFindPath *task = new TskMoveSectaFindPath(m_oid, *(int *)m_target, &m_state, m_mtn, isTurn, 0x20, m_speed, m_mtnSpeed);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
        break;
    }
    case 2:
    case 3:
    case 8:
    case 9: {
        m_sectaPtr = m_target;
        TskMoveSectaFindPath *task = new TskMoveSectaFindPath(m_oid, ((int *)m_target)[rand() % m_count], &m_state, m_mtn, isTurn, 0x20, m_speed, m_mtnSpeed);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
        break;
    }
    case 4:
    case 5:
    case 10:
    case 11: {
        int secta = gamGetSectorIdIn(&g_gamMan, m_target, oidIsCharacter(m_oid));
        if (secta == -1) {
            m_state |= 4;
        } else if (gamGetSectorIdIn(&g_gamMan, m_oid, oidIsCharacter(m_oid)) == secta) {
            if (isMove) {
                TskMoveTypeGen *task = new TskMoveTypeGen(m_oid, 3, m_target, 0, 1.0f, 1.0f / 60.0f);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
            } else {
                TskMoveTypeGen *task = new TskMoveTypeGen(m_oid, 11, m_target, 0, 1.0f, 1.0f / 60.0f);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
            }
        } else {
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(m_oid, secta, &m_state, m_mtn, isTurn, 0x20, m_speed, m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, m_taskSlot, 0x11);
        }
        if (theType == 5 || theType == 11) {
            if (m_count < 10) {
                m_count = 10;
            }
            m_state |= 8;
        }
        break;
    }
    }
}

TskMoveSecta::~TskMoveSecta()
{
}

void TskMoveSecta::term()
{
    TskMoveSecta *arg0 = this;
    if (taskIsAlive(&g_gamTaskMan, *arg0->m_taskSlot) != 0) {
        taskKill(&g_gamTaskMan, *arg0->m_taskSlot);
    }
}


extern "C" int TskMoveSecta__vfunc_04(TskMoveSecta *arg0)
{
    int isMove = arg0->m_type < 6;
    int isTurn = !isMove;
    if (arg0->m_state != 0) {
    if (arg0->m_state & 8) {
        if (arg0->m_remain-- <= 0) {
            if (taskIsAlive(&g_gamTaskMan, *arg0->m_taskSlot)) taskKill(&g_gamTaskMan, *arg0->m_taskSlot);
        arg0->m_remain = arg0->m_count;
        arg0->m_state = (arg0->m_state & ~8) | 2;
        }
    } else if (arg0->m_state & 2) {
        arg0->m_state = (arg0->m_state & ~2) | 1;
        return 0;
    } else switch (arg0->m_type) {
    case 0:
    case 6:
        if (--arg0->m_remain > 0) {
            arg0->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, *(int *)(arg0->m_sectaPtr += 4), &arg0->m_state, arg0->m_mtn, isTurn, 0x20, arg0->m_speed, arg0->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        } else {
            objPlayMotionTurned(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            return 1;
        }
        break;
    case 1:
    case 7: {
        if (--arg0->m_remain > 0) {
            arg0->m_sectaPtr += 4;
        } else {
            arg0->m_remain = arg0->m_count;
            arg0->m_sectaPtr = arg0->m_target;
        }
        arg0->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, *(int *)arg0->m_sectaPtr, &arg0->m_state, arg0->m_mtn, isTurn, 0x20, arg0->m_speed, arg0->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        break;
    }
    case 2:
    case 8:
        if (--arg0->m_remain > 0) {
            arg0->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, ((int *)arg0->m_target)[rand() % arg0->m_count], &arg0->m_state, arg0->m_mtn, isTurn, 0x20, arg0->m_speed, arg0->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        } else {
            objPlayMotionTurned(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            return 1;
        }
        break;
    case 3:
    case 9: {
        if (--arg0->m_remain <= 0) arg0->m_remain = arg0->m_count;
        arg0->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, ((int *)arg0->m_target)[rand() % arg0->m_count], &arg0->m_state, arg0->m_mtn, isTurn, 0x20, arg0->m_speed, arg0->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
        break;
    }
    case 4:
    case 5:
    case 10:
    case 11:
        if (arg0->m_state & 4) {
            objPlayMotionTurned(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            arg0->m_state = (arg0->m_state & ~4) | 8;
            arg0->m_remain = arg0->m_count = 60;
        } else {
            int isMove = arg0->m_type < 6;
            int isTurn = !isMove;
            int secta = gamGetSectorIdIn(&g_gamMan, arg0->m_target, oidIsCharacter(arg0->m_oid));
            if (secta == -1) {
            objPlayMotionTurned(arg0->m_oid, 1, -1, 0x100, 0, arg0->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            arg0->m_state = (arg0->m_state & ~4) | 8;
            arg0->m_remain = arg0->m_count = 60;
            } else {
            GamTaskMan *man = &g_gamTaskMan;
            if (taskIsAlive(man, *arg0->m_taskSlot)) taskKill(man, *arg0->m_taskSlot);
            if (gamGetSectorIdIn(&g_gamMan, arg0->m_oid, oidIsCharacter(arg0->m_oid)) == secta) {
                if (gamGetSectorIdIn(&g_gamMan, arg0->m_oid, oidIsCharacter(arg0->m_oid)) == secta) {
                    if (arg0->m_type < 6) {
                    TskMoveTypeGen *task = new TskMoveTypeGen(arg0->m_oid, 3, arg0->m_target, arg0->m_mtn, 1.0f, arg0->m_mtnSpeed);
                    taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
                    } else {
                    TskMoveTypeGen *task = new TskMoveTypeGen(arg0->m_oid, 11, arg0->m_target, arg0->m_mtn, 1.0f, arg0->m_mtnSpeed);
                    taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
                    }
                } else {
                    TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, secta, &arg0->m_state, arg0->m_mtn, isTurn, 0x20, arg0->m_speed, arg0->m_mtnSpeed);
                    taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
                }
            } else {
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(arg0->m_oid, secta, &arg0->m_state, arg0->m_mtn, isTurn, 0x20, arg0->m_speed, arg0->m_mtnSpeed);
            taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, arg0->m_taskSlot, 0x11);
            }
            arg0->m_state = 0;
            }
        }
        if (arg0->m_type == 5 || arg0->m_type == 11) arg0->m_state |= 8;
        break;
    }
    }
    return 0;
}

extern "C" u_long128 *moveAdjCtor(TskMoveAdj *arg0, int arg1, int arg2, int arg3, u_long128 *arg4, int arg5, float fparg0)
{
    register u_long128 *p PS2_REG("$2");
    register void *vt PS2_REG("$2") = (void *)&_vt$10TskMoveAdj;

    arg0->m_chrID = arg1;
    *(void **)arg0 = vt;
    arg0->m_cnt = arg3;
    arg0->m_offsetVec = (float *)(arg2 + 0x10);
    arg0->m_unk24 = fparg0;
    arg0->m_unk34 = arg5;
    p = (u_long128 *)&arg0->m_pos;
    register u_long128 tmp PS2_REG("$6") = *arg4;
    *p = tmp;
    return p;
}

TskMoveAdj::~TskMoveAdj()
{
}

void TskMoveAdj::term()
{
}


int TskMoveAdj::exec(int, int, void *)
{
    TskMoveAdj *arg0 = this;
    float sp[4];
    float *p10 = arg0->m_pos.f;
    int steps = arg0->m_cnt;
    if (steps >= 0) {
        sp[0] = 0.0f;
        int val = getDogActor(&D_006FBD80, arg0->m_chrID)->m_interpolation;
        arg0->m_interpolation = val;
        float h = arg0->m_offsetVec[2];
        sp[2] = 0.0f;
        sp[1] = h * ((float)steps / (float)val) - 7.5f;
        sceVu0AddVector((float *)sp, (float *)sp, (const float *)p10);
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        d->m_pos.m_x = sp[0];
        d->m_pos.m_y = sp[1];
        d->m_pos.m_z = sp[2];
        d->m_dirty = 1;
        arg0->m_cnt--;
        return 0;
    }
    sceVu0AddVector((float *)sp, (float *)sp, (const float *)p10);
    int idx = arg0->m_chrID;
    DogActor *d = getDogActor(&D_006FBD80, idx);
    d->m_pos.m_x = p10[0];
    d->m_pos.m_y = p10[1];
    d->m_pos.m_z = p10[2];
    d->m_dirty = 1;
    return 1;
}

extern "C" void rotAdjCtor(TskRotAdj *arg0, int arg1, int arg2, float fparg0)
{
    float var_f20;
    float var_f20_2;
    double temp_v0;
    double temp_v0_3;
    double temp_v0_4;
    double temp_s4;
    double temp_s5;
    float *rot;
    int temp_v0_2;

    var_f20 = fparg0;
    *(void **)arg0 = (void *)&_vt$9TskRotAdj;
    temp_s5 = -3.14159265358979323846;
    arg0->m_chrID = arg1;
    if ((double)fparg0 < temp_s5) {
        var_f20 = (float)((double)fparg0 + 6.28318530717958647692);
    }
    temp_s4 = 3.14159265358979323846;
    temp_v0 = (double)var_f20;
    if (temp_v0 > temp_s4) {
        var_f20 = (float)(temp_v0 - 6.28318530717958647692);
    }
    arg0->m_turn = var_f20;
    rot = arg0->m_rot.f;
    DogActor *actor = &D_006FE6A0[arg1];
    rot[0] = actor->m_rot.m_x;
    rot[1] = actor->m_rot.m_y;
    rot[2] = actor->m_rot.m_z;
    if (arg2 <= 0) {
        arg0->m_rot.f[1] += fparg0;
        var_f20_2 = arg0->m_rot.f[1];
        temp_v0_3 = (double)var_f20_2;
        if (temp_v0_3 < temp_s5) {
            var_f20_2 = (float)(temp_v0_3 + 6.28318530717958647692);
        }
        temp_v0_4 = (double)var_f20_2;
        if (temp_v0_4 > temp_s4) {
            var_f20_2 = (float)(temp_v0_4 - 6.28318530717958647692);
        }
        arg0->m_rot.f[1] = var_f20_2;
        g_magSystem.setActorRot(arg0->m_chrID, rot);
        arg0->m_turnStep = 0.0f;
        arg0->m_frameLeft = 0;
        arg0->m_frameNum = 0;
        return;
    }
    arg0->m_frameNum = arg2;
    arg0->m_frameLeft = arg2;
    arg0->m_turnStep = (float)(fparg0 / (float)arg2);
}

TskRotAdj::~TskRotAdj()
{
}

void TskRotAdj::term()
{
}

int TskRotAdj::exec(int, int, void *)
{
    TskRotAdj *arg0 = this;
    float var_f20;

    if (arg0->m_frameLeft-- >= 0) {
        arg0->m_rot.f[1] += arg0->m_turnStep;
        var_f20 = arg0->m_rot.f[1];
        if (var_f20 < -3.14159265358979323846) {
            var_f20 += 2.0 * 3.14159265358979323846;
        }
        if (var_f20 > 3.14159265358979323846) {
            var_f20 -= 2.0 * 3.14159265358979323846;
        }
        arg0->m_rot.f[1] = var_f20;
        g_magSystem.setActorRot(arg0->m_chrID, arg0->m_rot.f);
        return 0;
    }
    return 1;
}

extern "C" int mtnStepsForWay(unsigned int arg0, unsigned short arg1, float f0, float f1, int *arg2, int arg3, float f2)
{
    TskVec4 vec;
    float time;
    float dist;
    float speed;
    float ratio;
    MagSystem *sys;

    if (*arg2 == 0) {
        *arg2 = (int)objPlayMotionTurned(arg0, arg3, -1, 0x100, 0, f2, f0);
    }
    sys = &g_magSystem;
    time = sceneGetMotionLength(&sys->m_scene, arg1, arg3);
    sys->getActorAuxMove(arg1, 0.0f, time * 50.0f, *(DogVector *)&vec, &f0, 0);
    dist = sqrtf(vec.f[0] * vec.f[0] + vec.f[2] * vec.f[2]);
    speed = dist * (f2 / 0.016666666f);
    if (speed <= 0.0f) {
        ratio = 0.0f;
    } else {
        ratio = f1 / speed;
    }
    return (int)(ratio * time * 25.0f);
}

extern "C" void mtnPlayForSteps(unsigned int arg0, unsigned short arg1, int *arg2, int arg3, int arg4, float f0, float f1)
{
    float vec[4];
    MagSystem *sys = &g_magSystem;
    MagScene *scene = &sys->m_scene;
    float time;
    float dist;
    float ratio;

    time = sceneGetMotionLength(scene, arg1, arg3);
    sceneChangeMotion(scene, arg1, arg3, 0, 0x100, 0, 0.016666694f);
    sys->getActorAuxMove(arg1, 0.0f, time * 50.0f, *(DogVector *)vec, &f0, 0);
    dist = sqrtf(vec[0] * vec[0] + vec[2] * vec[2]);
    if (dist <= 0.0f || arg4 == 0) {
        dist = 0.0f;
    } else {
        dist = speedForSteps(arg4, f1 / dist);
    }
    if (*arg2 == 0) {
        *arg2 = (int)objPlayMotionTurned(arg0, arg3, -1, 0x100, 0, dist, 32769.0f);
    }
}

extern "C" void movePhysicCtor(TskMovePhysic *arg0, unsigned int arg1)
{
    int kind = (arg1 >> 28) & 3;
    *(void **)arg0 = (void *)&_vt$13TskMovePhysic;
    arg0->m_oid = arg1;
    arg0->m_unk58 = 0;
    switch (kind) {
    case 1:
        break;
    case 2:
        arg0->m_obj = (ObjStat *)g_gamMan.getObjStat(arg1);
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_movePhysicStepFunc;
        arg0->m_chrID = arg0->m_obj->getChrID();
        break;
    }
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p20 = arg0->m_pos.f;
        p20[0] = d->m_pos.m_x;
        p20[1] = d->m_pos.m_y;
        p20[2] = d->m_pos.m_z;
    }
    {
        DogActor *d = getDogActor(&D_006FBD80, arg0->m_chrID);
        float *p30 = arg0->m_vel.f;
        p30[0] = d->m_rot.m_x;
        p30[1] = d->m_rot.m_y;
        p30[2] = d->m_rot.m_z;
    }
    float s = sinf(arg0->m_vel.f[1]);
    arg0->m_acc.f[1] = 1.0f;
    arg0->m_acc.f[0] = s;
    arg0->m_acc.f[2] = cosf(arg0->m_vel.f[1]);
    arg0->m_flg |= 1;
}

TskMovePhysic::~TskMovePhysic()
{
}

void TskMovePhysic::term()
{
}

extern "C" int func_001EEC44()
{
    return 0;
}



extern "C" int objIsNear(unsigned int, unsigned int, float);
extern "C" void damageHit(unsigned int, unsigned int, int, void *, int, unsigned int, int);
extern "C" SctCell *gamFindSectorAt(GamMan *, float *, int);
extern "C" float movePhysicHeightAt(TskMovePhysic *, float);
extern "C" float movePhysicSpeedAt(TskMovePhysic *, float);
extern "C" void fchrSetPos(ObjStat *, float *);
extern "C" int movePhysicStep(TskMovePhysic *arg0)
{
    TskVec4 step;
    TskVec4 next;
    DogModelHit hit;
    arg0->m_frame++;
    gamGetPos(&g_gamMan, arg0->m_oid, arg0->m_pos.f);
    float time = (float)arg0->m_frame / 30.0f;
    float up, len;
    if (time > 0.5f) up = movePhysicHeightAt(arg0, time) - movePhysicHeightAt(arg0, time - 0.5f);
    else up = movePhysicHeightAt(arg0, time);
    if (time > 0.5f) len = movePhysicSpeedAt(arg0, time) - movePhysicSpeedAt(arg0, time - 0.5f);
    else len = movePhysicSpeedAt(arg0, time);
    if (len < 16.0f) len = arg0->m_lastStep;
    arg0->m_lastStep = len;
    step.f[0] = arg0->m_acc.f[0] * len;
    step.f[1] = arg0->m_acc.f[1] * -up;
    step.f[2] = arg0->m_acc.f[2] * len;
    sceVu0AddVector(next.f, arg0->m_pos.f, step.f);
    float r = hitMap(&hit, next.f, step.f);
    if (!(r >= 0.0f && r <= 1.0f)) {
        vu0CopyVector(arg0->m_pos.f, next.f);
    } else {
        step.f[0] *= r;
        step.f[2] *= r;
        sceVu0AddVector(next.f, arg0->m_pos.f, step.f);
        vu0CopyVector(arg0->m_pos.f, next.f);
        arg0->m_acc.f[0] = -(arg0->m_acc.f[0] * 0.25f);
        arg0->m_acc.f[2] = -(arg0->m_acc.f[2] * 0.25f);
        step.f[0] = arg0->m_acc.f[0] * len;
        step.f[1] = arg0->m_acc.f[1] * -up;
        step.f[2] = arg0->m_acc.f[2] * len;
        sceVu0AddVector(next.f, next.f, step.f);
        r = hitMap(&hit, next.f, step.f);
        if (r >= 0.0f && r <= 1.0f) {
            arg0->m_acc.f[2] = arg0->m_acc.f[0] = 0.0f;
        }
    }
    fchrSetPos(arg0->m_obj, arg0->m_pos.f);
    if (arg0->m_flg & 1) {
        if (objIsNear(arg0->m_oid, getPCOid(&g_gamMan), 100.0f)) {
            damageHit(4, arg0->m_oid, 0, 0, 0x15, 0, 0);
            arg0->m_flg &= ~1;
        } else if (objIsNear(arg0->m_oid, getDogOid(&g_gamMan), 100.0f)) {
            damageHit(3, arg0->m_oid, 0, 0, 0x15, 0, 0);
            arg0->m_flg &= ~1;
        }
    }
    SctCell *cell = gamFindSectorAt(&g_gamMan, arg0->m_pos.f, 0);
    if (cell && arg0->m_pos.f[1] > cell->m_center[1]) return 1;
    return 0;
}

extern "C" float movePhysicHeightAt(TskMovePhysic *, float fparg0)
{
    return (fparg0 * 16.0f) - (fparg0 * 29.3999981880188f * fparg0);
}

extern "C" float movePhysicSpeedAt(TskMovePhysic *, float fparg0)
{
    return 24.0f - (fparg0 * 16.0f);
}

int TskMovePhysic::exec(int, int, void *)
{
    TskMovePhysic *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

static inline int oidKind(const unsigned int *o) { return (*o >> 23) & 0x1F; }
extern "C" void avoidAimFar(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3);
extern "C" void avoidAimNear(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3);
extern "C" void avoidAimToward(TskAvoidMove *arg0, int arg1, float *arg2, float *arg3, int arg4);
extern const char D_002FDFE0[];           // "Spine"
// The states m_func points to (pointers to members).
extern const int s_avoidMoveIdleFunc[2];
extern const int s_avoidStepPastFunc[2];
extern const int s_avoidStepProbeFunc[2];
extern const int s_avoidStepAwayFunc[2];


// avoidMoveCtor
TskAvoidMove::TskAvoidMove(unsigned int theOid, GamStatOut *theHit, int theSteps, int theTime, float *theDir, int theAvoid)
{
    m_setupSteps = theSteps;
    m_timeLimit = theTime;
    m_oid = theOid;
    m_unk58 = 0;
    m_time = 0;
    if (theOid == getPCOid(&g_gamMan)) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidMoveIdleFunc;
        return;
    }
    if (((theOid >> 28) & 3) == 1) {
        m_obj = g_gamMan.getACHRstat(theOid);
        m_chrID = m_obj->m_chrID;
    }
    float *pos = m_pos.f;
    if (g_gamMan.m_sysFlg2 & 0x3000) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidMoveIdleFunc;
        return;
    }
    if (!objGetNodePos(m_oid, pos, D_002FDFE0)) objGetPos(m_obj, pos);
    if (theHit) {
        int kind = oidKind(&theHit->m_oid);
        if (theAvoid && (kind == 1 || kind == 2)) {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidMoveIdleFunc;
            return;
        }
        if (((theHit->m_oid >> 28) & 3) == 1 && gamCheckObjFlag(&g_gamMan, theHit->m_oid, 0x4000)) {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidMoveIdleFunc;
            return;
        }
        if (theAvoid) {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidStepPastFunc;
            avoidAimNear(this, theHit->m_oid, pos, m_setupSteps);
        } else {
            *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidStepProbeFunc;
            avoidAimFar(this, theHit->m_oid, pos, m_setupSteps);
        }
    } else if (theDir) {
        *(m2c_block8 *)&m_func = *(m2c_block8 *)&s_avoidStepAwayFunc;
        avoidAimToward(this, m_oid, pos, theDir, m_setupSteps);
    }
    m_obj->setFlg(0x4000);
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF10);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF28);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF40);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF58);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF70);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF80);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDF90);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_movePhysicStepFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDFB8);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_avoidMoveIdleFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FDFE0);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_avoidStepPastFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_avoidStepProbeFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_avoidStepAwayFunc);

TskAvoidMove::~TskAvoidMove()
{
}

void TskAvoidMove::term()
{
    TskAvoidMove *arg0 = this;
    ObjStat *obj;

    if (gamExists(&g_gamMan, arg0->m_oid) != 0) {
        obj = arg0->m_obj;
        if (obj != 0) {
            obj->unsetFlg(0x4000);
        }
    }
}

extern "C" int avoidStepProbe(TskAvoidMove *arg0) {
    float next[4] ALIGNED(16);
    float probe[4] ALIGNED(16);
    GamStatOut hit;
    hit.m_oid = 0;
    objGetPos(arg0->m_obj, arg0->m_pos.f);
    sceVu0AddVector(next, arg0->m_pos.f, arg0->m_vel.f);
    sceVu0AddVector(probe, arg0->m_pos.f, arg0->m_probe.f);
    if (!objCanStandAt(arg0->m_obj, probe)) {
        int i = 0;
        float angle = arg0->m_yaw + 3.14159265358979323846 / 4;
        for (;;) {
            if (i < 16) {
                if (objCanStandAt(arg0->m_obj, probe)) goto done;
            } else break;
            i++;
            arg0->m_probe.f[0] = sinf(angle) * arg0->m_speed * 1.25f;
            arg0->m_probe.f[1] = 0.0f;
            arg0->m_probe.f[2] = cosf(angle) * arg0->m_speed * 1.25f;
            sceVu0AddVector(probe, arg0->m_pos.f, arg0->m_probe.f);
            angle = wrapPi(angle + 3.14159265358979323846 / 4);
        }
        arg0->m_speed = gamGetRadius(&g_gamMan, arg0->m_oid, 0);
        i = 0;
        while (i < 16) {
            if (objCanStandAt(arg0->m_obj, probe)) break;
            i++;
            arg0->m_probe.f[0] = sinf(angle) * arg0->m_speed * 1.25f;
            arg0->m_probe.f[1] = 0.0f;
            arg0->m_probe.f[2] = cosf(angle) * arg0->m_speed * 1.25f;
            sceVu0AddVector(probe, arg0->m_pos.f, arg0->m_probe.f);
            angle = wrapPi(angle + 3.14159265358979323846 / 4);
        }
        arg0->m_step = arg0->m_stepNum + 1;
done:
        arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
        arg0->m_vel.f[1] = 0.0f;
        arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
        if (i >= 16) return 1;
        arg0->m_yaw = angle;
    } else {
        objSetPos(arg0->m_obj, next);
        if (arg0->m_step++ > arg0->m_stepNum) {
            if (!gamFindHit(&g_gamMan, next, arg0->m_oid, 0, 0, &hit)) return 1;
        }
    }
    return arg0->m_time++ > arg0->m_timeLimit;
}

extern "C" int avoidStepPast(TskAvoidMove *arg0)
{
    TskVec4 pos;
    TskVec4 node;
    GamStatOut info;
    info.m_oid = 0;
    objGetPos(arg0->m_obj, arg0->m_pos.f);
    if (objGetNodePos(arg0->m_oid, node.f, D_002FDFE0) == 0) {
        vu0CopyVector(node.f, arg0->m_pos.f);
    }
    sceVu0AddVector(pos.f, node.f, arg0->m_vel.f);
    for (int i = 0; i < 1; i++) {
        if (gamFindHit(&g_gamMan, pos.f, arg0->m_oid, 0, 0, &info) == 0) {
            return 1;
        }
    }
    sceVu0AddVector(pos.f, arg0->m_pos.f, arg0->m_vel.f);
    objSetPos(arg0->m_obj, pos.f);
    GamMan *man;
    int *step;
    register GamStatOut *out PS2_REG("$9");
    register float *next PS2_REG("$5");
    int check;
    man = &g_gamMan;
    do {
        step = &arg0->m_step;
        out = &info;
    } while (0);
    next = pos.f;
    check = 0;
    arg0->m_moveCnt = 0;
    if ((*step)++ > arg0->m_stepNum && gamFindHit(man, next, arg0->m_oid, check, 0, out) == 0) {
        return 1;
    }
    return arg0->m_time++ > arg0->m_timeLimit;
}

extern "C" int avoidStepAway(TskAvoidMove *arg0)
{
    TskVec4 pos;
    GamHitInfo info;
    TskVec4 *p20;

    p20 = &arg0->m_pos;
    objGetPos(arg0->m_obj, (float *)p20);
    sceVu0AddVector((float *)&pos, (float *)p20, (const float *)&arg0->m_vel);
    if (objCanStandAt(arg0->m_obj, (float *)&pos) != 0) {
        objSetPos(arg0->m_obj, (float *)&pos);
        if (arg0->m_moveCnt++ >= 9) {
            return 1;
        }
    } else {
        arg0->m_moveCnt = 0;
    }
    if (arg0->m_time++ > arg0->m_timeLimit) {
        arg0->m_vel.f[0] *= 1.25f;
        arg0->m_vel.f[2] *= 1.25f;
        arg0->m_time = 0;
    }
    return 0;
}

extern "C" int func_001EFAA8()
{
    return 1;
}


extern "C" int func_001EFAB0()
{
    return 1;
}


extern "C" void avoidAimFar(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3) {
    float dist;
    float point[4] ALIGNED(16);
    int i;
    arg0->m_avoidOid = arg1;
    gamGetRadius(&g_gamMan, arg1, 0);
    gamGetRadius(&g_gamMan, arg0->m_oid, 0);
    if (!objGetNodePos(arg1, point, D_002FDFE0)) gamGetPos(&g_gamMan, arg1, point);
    float angle = vecToYawLength(&dist, arg2[0] - point[0], arg2[2] - point[2]);
    float length = dist;
    arg0->m_yaw = angle;
    arg0->m_speed = length / (float)arg3 * 0.5f;
    point[0] = arg2[0] + sinf(angle) * length;
    point[1] = arg2[1];
    point[2] = arg2[2] + cosf(angle) * length;
    if (!objCanStandAt(arg0->m_obj, point)) {
        i = 0;
        angle += 3.14159265358979323846 / 4;
        for (;;) {
            bool more = i < 16;
            i++;
            if (more) {
                if (objCanStandAt(arg0->m_obj, point)) goto done;
            } else break;
            point[0] = arg2[0] + sinf(angle) * length;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * length;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
        arg0->m_speed = gamGetRadius(&g_gamMan, arg0->m_oid, 0);
        i = 0;
        while (i < 16) {
            i++;
            if (objCanStandAt(arg0->m_obj, point)) break;
            point[0] = arg2[0] + sinf(angle) * arg0->m_speed;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * arg0->m_speed;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
    }
done:
    arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
    arg0->m_stepNum = arg3;
    arg0->m_probe.f[0] = arg0->m_vel.f[0] * 1.25f;
    arg0->m_probe.f[1] = 0.0f;
    arg0->m_step = 0;
    arg0->m_probe.f[2] = arg0->m_vel.f[2] * 1.25f;
}

extern "C" void avoidAimNear(TskAvoidMove *arg0, unsigned int arg1, float *arg2, int arg3) {
    float dist;
    float point[4] ALIGNED(16);
    int i;
    arg0->m_avoidOid = arg1;
    gamGetRadius(&g_gamMan, arg1, 0);
    gamGetRadius(&g_gamMan, arg0->m_oid, 0);
    if (!objGetNodePos(arg1, point, D_002FDFE0)) gamGetPos(&g_gamMan, arg1, point);
    float angle = vecToYawLength(&dist, arg2[0] - point[0], arg2[2] - point[2]);
    float len = dist;
    float r = gamGetRadius(&g_gamMan, arg1, 0);
    point[0] = arg2[0] + sinf(angle) * r;
    point[1] = arg2[1];
    point[2] = arg2[2] + cosf(angle) * r;
    if (!objCanStandAt(arg0->m_obj, point)) {
        i = 0;
        angle += 3.14159265358979323846 / 4;
        for (;;) {
            bool more = i < 16;
            i++;
            if (more) {
                if (objCanStandAt(arg0->m_obj, point)) goto done;
            } else break;
            len = dist;
            point[0] = arg2[0] + sinf(angle) * len;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * len;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
        len = r;
        i = 0;
        for (;;) {
            bool more = i < 16;
            i++;
            if (!more || objCanStandAt(arg0->m_obj, point)) break;
            point[0] = arg2[0] + sinf(angle) * r;
            point[1] = arg2[1];
            point[2] = arg2[2] + cosf(angle) * r;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
    }
done:
    arg0->m_yaw = angle;
    arg0->m_speed = len / (float)arg3;
    arg0->m_vel.f[0] = sinf(angle) * arg0->m_speed;
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[2] = cosf(angle) * arg0->m_speed;
    arg0->m_stepNum = arg3;
    arg0->m_step = 0;
}

extern "C" void avoidAimToward(TskAvoidMove *arg0, int arg1, float *arg2, float *arg3, int arg4)
{
    float dist;
    float ang;
    float spd;

    arg0->m_moveCnt = 0;
    ang = vecToYawLength(&dist, arg3[0] - arg2[0], arg3[2] - arg2[2]);
    spd = (dist * 1.5f) / (float) arg4;
    if (spd > (1.0f / 30.0f)) {
        spd = 1.0f / 30.0f;
    }
    float s = sinf(ang);
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[0] = s * spd;
    float c = cosf(ang);
    arg0->m_step = 0;
    arg0->m_stepNum = arg4;
    arg0->m_vel.f[2] = c * spd;
}

extern "C" void avoidAimBack(TskAvoidMove *arg0, int arg1, float *arg2, int arg3)
{
    float temp_f1;

    temp_f1 = (float) arg3;
    arg0->m_vel.f[0] = -arg2[0] / temp_f1;
    arg0->m_vel.f[1] = 0.0f;
    arg0->m_vel.f[2] = -arg2[2] / temp_f1;
}

int TskAvoidMove::exec(int, int, void *)
{
    TskAvoidMove *arg0 = this;
    if (gamExists(&g_gamMan, arg0->m_oid) == 0) {
        return 1;
    }
    return (arg0->*(arg0->m_func))();
}

extern const int s_chrRotCheckDoneFunc[2];
extern const int s_chrRotStepFunc[2];
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FE110);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_chrRotCheckDoneFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_chrRotStepFunc);

extern "C" void chrRotCtor(void *theTask, unsigned int arg1, int arg2, int arg3, float f0, float f1, float f2, int arg4, int unused) {
    TskChrRot *arg0 = (TskChrRot *)theTask;
    *(void **)arg0 = (void *)&_vt$9TskChrRot;
    arg0->m_oid = arg1;
    arg0->m_chrID = gamGetChrID(&g_gamMan, arg1);
    arg0->m_targetYaw = wrapPi(f0);
    arg0->m_stopIdle = arg4;
    ACHRstat *obj = g_gamMan.getACHRstat(arg0->m_oid);
    arg0->m_achr = obj;
    arg0->m_actor = D_006FBD80.getActor(arg0->m_chrID);
    arg0->m_mtn = arg3;
    arg0->m_mtnTask = 0;
    bool special = obj->checkFlg(0x80000);
    if (arg0->m_targetYaw < -3.14159265358979323846 || arg0->m_targetYaw > 3.14159265358979323846) {
        arg0->m_targetYaw = 0.0f;
        arg2 = 0;
    }
    if (f1 >= 32769.0f) {
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[1] = arg0->m_actor->getCurRotY();
        arg0->m_rot.f[2] = 0.0f;
        arg0->m_rot.f[3] = 0.0f;
    } else {
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[1] = f1;
        arg0->m_rot.f[2] = 0.0f;
        arg0->m_rot.f[3] = 0.0f;
    }
    if (special) {
        if (f0 < 0.0f) achrGetValue(arg0->m_achr, 0x1102, (void *)&arg0->m_mtn);
        else achrGetValue(arg0->m_achr, 0x1101, (void *)&arg0->m_mtn);
    }
    if (arg0->m_mtn != -1) {
        arg0->m_mtnSpeed = f2 * (1.0f / 60.0f);
        float angle = wrapPi(arg0->m_rot.f[1] + arg0->m_targetYaw);
        register int mtn PS2_REG("$5");
        register int flag PS2_REG("$6");
        register float speed PS2_REG("$f12");
        register float rot PS2_REG("$f13");
        arg0->m_yawStep = 0.0f;
        do {
            mtn = arg0->m_mtn;
            arg0->m_targetYaw = angle;
        } while (0);
        flag = 0;
        speed = arg0->m_mtnSpeed;
        do {
            rot = arg0->m_rot.f[1];
        } while (0);
        arg0->m_mtnTask = (TskMtnMove *)objPlayMotion(arg1, mtn, flag, 0x100, 0, speed, rot);
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_chrRotCheckDoneFunc;
    } else {
        if (arg2 <= 0) {
            arg0->m_rot.f[1] = wrapPi(arg0->m_rot.f[1] + arg0->m_targetYaw);
            g_magSystem.setActorRot(arg0->m_chrID, &arg0->m_rot.f[0]);
            arg0->m_yawStep = 0.0f;
            arg0->m_unk3C = arg0->m_step = 0;
        } else {
            arg0->m_unk3C = arg0->m_step = arg2 - 1;
            arg0->m_yawStep = arg0->m_targetYaw / (float)arg2;
        }
        *(m2c_block8 *)&arg0->m_func = *(m2c_block8 *)&s_chrRotStepFunc;
    }
}

TskChrRot::~TskChrRot()
{
}

void TskChrRot::term()
{
}

int TskChrRot::exec(int, int, void *)
{
    TskChrRot *arg0 = this;
    return (arg0->*(arg0->m_func))();
}

extern "C" int chrRotStep(TskChrRot *arg0) {
    if (arg0->m_step-- >= 0) {
        float angle = arg0->m_rot.f[1] + arg0->m_yawStep;
        if (angle < -3.14159265358979323846) angle += 6.28318530717958647692;
        if (angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
        arg0->m_rot.f[1] = angle;
        gamSetRot(&g_gamMan, arg0->m_oid, arg0->m_rot.f);
        int *id = &arg0->m_achr->m_mtnTaskID;
        if (taskIsAlive(&g_gamTaskMan, *id)) {
        arg0->m_mtnTask = (TskMtnMove *)taskFind(&g_gamTaskMan, *id);
        if (arg0->m_rot.f[1] < -3.14159265358979323846 || arg0->m_rot.f[1] > 3.14159265358979323846) {
            float a = arg0->m_rot.f[1];
            if (a < -3.14159265358979323846) a += 6.28318530717958647692;
            if (a > 3.14159265358979323846) a -= 6.28318530717958647692;
            arg0->m_rot.f[1] = a;
            if (a < -3.14159265358979323846 || a > 3.14159265358979323846) arg0->m_rot.f[1] = 0.0f;
        }
        arg0->m_mtnTask->m_yaw = arg0->m_rot.f[1];
        }
        return 0;
    }
    return 1;
}

static inline float wrap0B50(float a) { if(a < -3.14159265358979323846) a += 6.28318530717958647692; if(a > 3.14159265358979323846) a -= 6.28318530717958647692; return a; }
// Ends a turn once the player faces the target angle.
extern "C" int chrRotCheckDone(TskChrRot *arg0) {
    float yaw = arg0->m_actor->getCurRotY();
    if(ABS_F(wrap0B50(yaw - arg0->m_targetYaw)) <= 0.1f) {
        if(arg0->m_stopIdle) objPlayMotion(arg0->m_oid, 1, 0, 0, 0, 1.0f / 60.0f, 32769.0f);
        int *slot = &arg0->m_achr->m_mtnTaskID;
        if(taskIsAlive(&g_gamTaskMan, *slot)) {
            taskKill(&g_gamTaskMan, *slot);
            *slot = -1;
        }
        arg0->m_rot.f[1] = yaw;
        arg0->m_rot.f[3] = 1.0f;
        arg0->m_rot.f[0] = 0.0f;
        arg0->m_rot.f[2] = 0.0f;
        gamSetRot(&g_gamMan, arg0->m_oid, &arg0->m_rot.f[0]);
        return 1;
    }
    return 0;
}

extern "C" int chrRotHasReached(TskChrRot *arg0)
{
    float temp_f1;
    int var_v0;

    temp_f1 = arg0->m_actor->getCurRotY() - arg0->m_targetYaw;
    var_v0 = 0;
    if (temp_f1 < 0.0f) {
        if (!(temp_f1 >= -0.09999999590218067f)) {

        } else {
            goto block_4;
        }
    } else if (temp_f1 <= 0.09999999590218067f) {
block_4:
        var_v0 = 1;
    }
    return var_v0;
}

extern "C" void objTurnBy(unsigned int arg0, float fparg0, int arg1)
{
    int *slot;
    void *task;

    slot = &g_gamMan.getACHRstat(arg0)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, arg0, arg1, -1, fparg0, 32769.0f, 1.0f, 1, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void objTurnTo(unsigned int arg0, float fparg0, float fparg1)
{
    TskVec4 rot;
    float diff;

    gamGetRot(&g_gamMan, arg0, (float *)&rot);
    if (rot.f[1] != fparg0) {
        diff = fparg0 - rot.f[1];
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        objTurnBy(arg0, diff, stepsForTurn(diff, fparg1));
    }
}

extern "C" void objTurnToIn(unsigned int arg0, float fparg0, int arg1)
{
    TskVec4 rot;
    float diff;

    gamGetRot(&g_gamMan, arg0, (float *)&rot);
    if (rot.f[1] != fparg0) {
        diff = fparg0 - rot.f[1];
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        objTurnBy(arg0, diff, arg1);
    }
}

extern "C" void objTurnFromTo(int arg0, float fparg0, float fparg1, float fparg2)
{
    float diff;

    if (fparg0 != fparg1) {
        diff = fparg1 - fparg0;
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        objTurnByFrom(arg0, diff, stepsForTurn(diff, fparg2), fparg0);
    }
}

extern "C" void objTurnByFrom(unsigned int arg0, float fparg0, int arg1, float fparg1)
{
    int *slot;
    void *task;

    slot = &g_gamMan.getACHRstat(arg0)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, arg0, arg1, -1, fparg0, fparg1, 1.0f, 1, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void objTurnByMotion(unsigned int arg0, int arg1, int arg2, int arg3, float fparg0, float fparg1, float fparg2)
{
    int *slot;
    void *task;

    slot = &g_gamMan.getACHRstat(arg0)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, arg0, 0, arg1, fparg0, fparg2, fparg1, arg2, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void objTurnByMotions(unsigned int arg0, int arg1, int arg2, float fparg0, float fparg1, float fparg2, int arg3)
{
    int *slot = &g_gamMan.getACHRstat(arg0)->m_rotTaskID;
    void *task;

    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        if (fparg0 < 0.0f) {
            task = operator new(0x80);
            chrRotCtor(task, arg0, 0, arg1, fparg0, fparg2, fparg1, arg3, 1);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
        } else {
            task = operator new(0x80);
            chrRotCtor(task, arg0, 0, arg2, fparg0, fparg2, fparg1, arg3, 1);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
        }
    }
}

extern "C" void objTurnToByMotion(unsigned int arg0, float fparg0, int arg1, float fparg1, float fparg2, int arg2, int unused)
{
    TskVec4 rot;
    int *slot;
    float diff;
    void *task;

    slot = &g_gamMan.getACHRstat(arg0)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg2 >= 32769.0f) {
        gamGetRot(&g_gamMan, arg0, (float *)&rot);
        fparg2 = rot.f[1];
    }
    diff = fparg0 - fparg2;
    if (diff < -3.14159265358979323846) {
        diff += 2.0 * 3.14159265358979323846;
    }
    if (diff > 3.14159265358979323846) {
        diff -= 2.0 * 3.14159265358979323846;
    }
    if (diff != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, arg0, 0, arg1, diff, fparg2, fparg1, arg2, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FE2A0);
