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
extern GamTaskMan g_gamTaskMan;

// declarations from the code that moved to unk/TskMtnMove:

TskMoveTypeGen::TskMoveTypeGen(unsigned int theOid, int theType, int theTarget, int theMtn, float theA, float theB)
{
    m_oid = theOid;
    ObjStat *actor = g_gamMan.getACHRstat(theOid);
    m_obj = actor;
    int chrNo = actor->getChrID();
    m_type = theType;
    m_chrID = chrNo;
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
    { DogActor *dogActor = g_magSystem.m_scene.getActor(m_chrID);
    rot[0] = dogActor->m_rot.m_x; rot[1] = dogActor->m_rot.m_y; rot[2] = dogActor->m_rot.m_z; }
    { DogActor *dogActor = g_magSystem.m_scene.getActor(m_chrID);
    pos[0] = dogActor->m_pos.m_x; pos[1] = dogActor->m_pos.m_y; pos[2] = dogActor->m_pos.m_z; }
    DogActor *dogActor = g_magSystem.m_scene.getActor(m_chrID);
    m_rot.f[0] = 0.0f;
    m_rot.f[1] = dogActor->getCurRotY();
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
extern "C" float moveGenInit(TskMoveTypeGen *self)
{
    float dist;
    float angle = 0.0f;
    vu0CopyVector(self->m_lastPos.f, self->m_pos.f);
    switch (self->m_type) {
    case 0:
    case 8: {
        const float *vel = (const float *)self->m_targetOid;
        self->m_vel.f[0] = vel[0];
        self->m_vel.f[1] = vel[1];
        self->m_vel.f[2] = vel[2];
        angle = vecToYaw(self->m_vel.f[0], self->m_vel.f[2]);
        self->m_cnt = (unsigned int)self->m_baseSpeed;
        if (isRun(self->m_type)) {
            self->m_mtnTask = (int)objPlayMotionTurned(self->m_oid, self->m_mtn, -1, 0x100, 0, self->m_mtnSpeed, angle);
            self->m_halfCnt = 0;
        } else {
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        break;
    }
    case 1:
    case 9: {
        angle = self->m_rot.f[1];
        self->m_cnt = (unsigned int)self->m_baseSpeed;
        self->m_speed = *(const float *)self->m_targetOid;
        self->m_vel.f[0] = sinf(angle) * self->m_speed;
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[2] = cosf(angle) * self->m_speed;
        if (isRun(self->m_type)) {
            self->m_mtnTask = 0;
            self->m_mtnTask = (int)objPlayMotionTurned(self->m_oid, self->m_mtn, -1, 0x100, 0, self->m_mtnSpeed, 32769.0f);
            self->m_halfCnt = 0;
        } else {
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        break;
    }
    case 3:
    case 4:
    case 11:
    case 12:
        self->m_curTargetOid = self->m_targetOid;
        self->m_speed = self->m_baseSpeed;
        gamGetPos(&g_gamMan, self->m_targetOid, self->m_targetPos.f);
        angle = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        angle = self->m_speed < 0.0f ? wrapPi(angle + 3.14159265358979323846) : wrapPi(angle);
        self->m_mtnTask = 0;
        if (isRun(self->m_type)) {
            self->m_cnt = mtnStepsForWay(self->m_oid, self->m_chrID, angle, dist, &self->m_mtnTask, self->m_mtn, self->m_mtnSpeed);
            self->m_halfCnt = self->m_cnt / 2;
        } else {
            if (self->m_speed == 0.0f) self->m_speed = 1.0f;
            self->m_cnt = (int)(dist / self->m_speed);
            angle = wrapPi(angle);
            self->m_vel.f[0] = sinf(angle) * self->m_speed;
            self->m_vel.f[1] = 0.0f;
            self->m_vel.f[2] = cosf(angle) * self->m_speed;
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        if (self->m_type == 4 || self->m_type == 12) {
            self->m_cnt = self->m_fixedCnt = self->m_stepCount;
        }
        break;
    case 5:
    case 13:
        self->m_speed = self->m_baseSpeed;
        { const float *to = (const float *)self->m_targetOid;
        self->m_targetPos.f[0] = to[0];
        self->m_targetPos.f[1] = to[1];
        self->m_targetPos.f[2] = to[2];
        self->m_targetPos.f[3] = to[3];
        }
        angle = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        if (isRun(self->m_type)) {
            self->m_mtnTask = 0;
            self->m_cnt = mtnStepsForWay(self->m_oid, self->m_chrID, angle, dist, &self->m_mtnTask, self->m_mtn, self->m_mtnSpeed);
            self->m_halfCnt = self->m_cnt / 2;
        } else {
            if (self->m_speed == 0.0f) self->m_speed = 1.0f;
            self->m_cnt = (int)(dist / self->m_speed);
            angle = wrapPi(angle);
            self->m_vel.f[0] = sinf(angle) * self->m_speed;
            self->m_vel.f[1] = 0.0f;
            self->m_vel.f[2] = cosf(angle) * self->m_speed;
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        break;
    case 7:
        self->m_speed = self->m_baseSpeed;
        { const float *to = (const float *)self->m_targetOid;
        self->m_targetPos.f[0] = to[0];
        self->m_targetPos.f[1] = to[1];
        self->m_targetPos.f[2] = to[2];
        self->m_targetPos.f[3] = to[3];
        }
        angle = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        if (self->m_speed == 0.0f) self->m_speed = 1.0f;
        self->m_cnt = (int)(dist / self->m_speed);
        angle = wrapPi(angle);
        self->m_vel.f[0] = sinf(angle) * self->m_speed;
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[2] = cosf(angle) * self->m_speed;
        chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        break;
    case 2:
    case 10:
        self->m_moveDist = *(const float *)self->m_targetOid;
        angle = self->m_rot.f[1];
        self->m_cnt = (unsigned int)self->m_baseSpeed;
        self->m_speed = self->m_moveDist / self->m_cnt;
        self->m_vel.f[0] = sinf(angle) * self->m_speed;
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[2] = cosf(angle) * self->m_speed;
        if (isRun(self->m_type)) {
            self->m_mtnTask = (int)objPlayMotionTurned(self->m_oid, self->m_mtn, -1, 0x100, 0, self->m_mtnSpeed, 32769.0f);
            self->m_halfCnt = 0;
        } else {
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        break;
    case 6:
    case 14:
        { const float *to = (const float *)self->m_targetOid;
        self->m_targetPos.f[0] = to[0];
        self->m_targetPos.f[1] = to[1];
        self->m_targetPos.f[2] = to[2];
        self->m_targetPos.f[3] = to[3];
        }
        angle = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        if (isRun(self->m_type)) {
            self->m_cnt = mtnStepsForWay(self->m_oid, self->m_chrID, angle, dist, &self->m_mtnTask, self->m_mtn, self->m_mtnSpeed);
            self->m_halfCnt = self->m_cnt / 2;
        } else {
            self->m_cnt = (int)self->m_baseSpeed;
            self->m_speed = (int)(dist / self->m_cnt);
            angle = wrapPi(angle);
            self->m_vel.f[0] = sinf(angle) * self->m_speed;
            self->m_vel.f[1] = 0.0f;
            self->m_vel.f[2] = cosf(angle) * self->m_speed;
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        break;
    }
    if (isRun(self->m_type)) {
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_moveGenStepByMotionFunc;
    } else if (self->m_obj->checkFlg(0x40) && !self->m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_moveGenStepHitFunc;
    } else {
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_moveGenStepFunc;
    }
    return angle;
}

extern "C" float moveGenAim(TskMoveTypeGen *self)
{
    float dist;
    float angle = 0.0f;
    float *pos = self->m_pos.f;
    DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    int task = static_cast<ACHRstat *>(self->m_obj)->m_mtnTaskID;
    if (!taskIsAlive(&g_gamTaskMan, task)) {
        actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        float *rot = self->m_rot.f;
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
    } else {
        self->m_rot.f[1] = static_cast<TskMtnMove *>(taskFind(&g_gamTaskMan, task))->m_yaw;
    }
    vu0CopyVector(self->m_lastPos.f, pos);
    switch (self->m_type) {
    case 3:
    case 4:
    case 11:
    case 12: {
        self->m_curTargetOid = self->m_targetOid;
        self->m_speed = self->m_baseSpeed;
        gamGetPos(&g_gamMan, self->m_targetOid, self->m_targetPos.f);
        angle = vecToYawLength(&dist, self->m_targetPos.f[0] - pos[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        angle = self->m_speed < 0.0f ? wrapPi(angle + 3.14159265358979323846) : wrapPi(angle);
        self->m_mtnTask = 0;
        if (isRun(self->m_type)) {
            self->m_cnt = mtnStepsForWay(self->m_oid, self->m_chrID, 32769.0f, dist, &self->m_mtnTask, self->m_mtn, self->m_mtnSpeed);
            self->m_halfCnt = self->m_cnt / 2;
        } else {
            if (self->m_speed == 0.0f) self->m_speed = 1.0f;
            self->m_cnt = (int)(dist / self->m_speed);
            angle = wrapPi(angle);
            self->m_vel.f[0] = sinf(angle) * self->m_speed;
            self->m_vel.f[1] = 0.0f;
            self->m_vel.f[2] = cosf(angle) * self->m_speed;
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        }
        if (self->m_type == 4 || self->m_type == 12) self->m_cnt = self->m_fixedCnt;
        break;
    }
    }
    if (isRun(self->m_type)) {
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_moveGenStepByMotionFunc;
    } else if (self->m_obj->checkFlg(0x40) && !self->m_obj->checkFlg(0x80)) {
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_moveGenStepHitFunc;
    } else {
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_moveGenStepFunc;
    }
    return angle;
}

extern "C" int moveGenStart(TskMoveTypeGen *self)
{
    if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0 ||
        self->m_cnt == 1) {
        objGetRot(self->m_obj, self->m_rot.f);
        self->m_cnt = 2;
        return 0;
    }
    self->m_mtnTask = 0;
    {
        DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        float *pos = self->m_pos.f;
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
    }
    {
        DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        float *rot = self->m_rot.f;
        rot[0] = actor->m_rot.m_x;
        rot[1] = actor->m_rot.m_y;
        rot[2] = actor->m_rot.m_z;
    }
    self->m_rot.f[1] = (getDogActor(&g_magSystem.m_scene, self->m_chrID))->getCurRotY();
    float angle = moveGenInit((TskMoveTypeGen *)self);
    if (self->m_type < 8) {
        objTurnTo(self->m_oid, angle, self->m_rotSpeed);
    } else {
        objTurnFromTo(self->m_oid, self->m_rot.f[1], angle, self->m_rotSpeed);
    }
    return 0;
}


extern "C" int moveGenStepHit(TskMoveTypeGen *self)
{
    GamStatOut out;
    float *pos;

    pos = self->m_pos.f;
    if ((self->m_flg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    if (gamCheckHitAt(&g_gamMan, self->m_oid, &out, 0) != 0) {
        vu0CopyVector(pos, (const float *)&self->m_lastPos);
        scePrintf(D_002FDBF0, out.m_oid);
        return 0;
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&self->m_vel);
    if (objMoveTo(self->m_obj, (float *)pos) != 0) {
        self->m_cnt--;
        vu0CopyVector((float *)&self->m_lastPos, pos);
        return 0;
    }
    return moveGenAimAgain(self);
}

extern "C" int moveGenStep(TskMoveTypeGen *self)
{
    TskVec4 *pos = &self->m_pos;

    if ((self->m_flg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&self->m_vel);
    objPutOnGround(self->m_obj, pos->f);
    self->m_cnt = self->m_cnt - 1;
    return 0;
}

extern "C" int moveGenStepByMotion(TskMoveTypeGen *self)
{
    float dist;
    float ang;
    int cnt;

    if (self->m_flg & 1) {
        if (self->m_flg & 2) {
            if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) == 0) {
                int clearMtnTask = self->m_mtnTask;
                self->m_flg &= ~2;
                ((TskMtnMove *)clearMtnTask)->m_flags &= ~1;
            }
        } else if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0) {
            int setMtnTask = self->m_mtnTask;
            self->m_flg |= 2;
            ((TskMtnMove *)setMtnTask)->m_flags |= 1;
        }
    }
    if (self->m_cnt < self->m_halfCnt) {
        {
            DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
            float *pos = self->m_pos.f;
            pos[0] = actor->m_pos.m_x;
            pos[1] = actor->m_pos.m_y;
            pos[2] = actor->m_pos.m_z;
        }
        ang = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        self->m_cnt = mtnStepsForWay(
            self->m_oid,
            (unsigned short)self->m_chrID,
            ang,
            dist,
            &self->m_mtnTask,
            self->m_mtn,
            self->m_mtnSpeed);
        {
            DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
            float *rot = self->m_rot.f;
            rot[0] = actor->m_rot.m_x;
            rot[1] = actor->m_rot.m_y;
            rot[2] = actor->m_rot.m_z;
        }
        objTurnFromTo(self->m_oid, self->m_rot.f[1], ang, 1.0f);
        cnt = self->m_cnt;
        if (cnt >= 6) {
            self->m_halfCnt = cnt / 2;
        } else {
            self->m_halfCnt = 0;
        }
    }
    self->m_cnt--;
    return 0;
}

int TskMoveTypeGen::exec(int, int, void *)
{
    TskMoveTypeGen *self = this;
    if (self->m_cnt > 0) {
        return (self->*(self->m_func))();
    } else {
        return moveGenAimAgain((TskMoveTypeGen *)self);
    }
}

extern "C" int moveGenAimAgain(TskMoveTypeGen *self)
{
    int fixedCnt;
    int type;

    type = self->m_type;
    if (type < 3) {
        goto fail;
    }
    if (type >= 5) {
        if (type >= 0xD) {
            goto fail;
        }
        if (type < 0xB) {
            goto fail;
        }
    }
    if ((unsigned int)self->m_chrID >= 0x201U) {
        self->m_chrID = self->m_obj->getChrID();
    }
    moveGenTurn(self, moveGenAim(self));
    fixedCnt = self->m_fixedCnt;
    if (fixedCnt > 0) {
        self->m_cnt = fixedCnt;
    }
    if (self->m_cnt == 0) {
        self->m_vel.f[0] = 0.0f;
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[2] = 0.0f;
    }
    return 0;

fail:
    objStopMotion(self->m_oid);
    return 1;
}

// Angle kept in -pi..pi.
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))

// The actor theNo's position or rotation, copied through pointers.
#define GET_ACTOR_VEC(theVec, theNo, theField) \
    { \
        DogActor *vecActor = g_magSystem.m_scene.getActor(theNo); \
        float *vecDst = (theVec).f; \
        vecDst[0] = vecActor->theField.m_x; \
        vecDst[1] = vecActor->theField.m_y; \
        vecDst[2] = vecActor->theField.m_z; \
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

extern "C" void moveGenTurn(TskMoveTypeGen *self, float angle)
{
    float yaw = self->m_rot.f[1];
    TURN_TO(self, self->m_type < 8, angle, self->m_turnThreshold, s_moveGenStartFunc)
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
extern "C" int TskMoveTypeRound__vfunc_04(TskMoveTypeRound *self)
{
    GamStatOut out;

    (self->*(self->m_func))();
    if ((gamCheckHitAt(&g_gamMan, self->m_oid, &out, 0) != 0 && self->m_obj->checkFlg(0x40)) ||
        objMoveTo(self->m_obj, self->m_pos.f) == 0) {
        scePrintf(D_002FDBF0, out.m_oid);
        if (!(self->m_flg & 1)) {
            self->m_obj->setFlg(0x1000);
        }
        self->m_flg |= 1;
        vu0CopyVector(self->m_pos.f, self->m_prevPos.f);
        if (!(self->m_flg & 2)) {
            self->m_flg |= 2;
            self->m_dir = -self->m_dir;
            self->m_obj->unsetFlg(0x1000);
        } else if (g_gamMan.getVCount() % 60 == 0) {
            self->m_flg &= ~2;
        }
    } else {
        vu0CopyVector(self->m_prevPos.f, self->m_pos.f);
        self->m_obj->unsetFlg(0x1000);
        if (self->m_flg & 1) {
            self->m_obj->unsetFlg(0x1000);
        }
        self->m_flg &= ~1;
    }
    objSetRot(self->m_obj, self->m_rot.f);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveRoundStepActorFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveRoundStepFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveRoundAimFunc);

extern "C" void moveRoundStep(TskMoveTypeRound *self) {
    float dist;
    float angle = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
    float x, z;
    if (dist < self->m_radius - 10.0f) {
        x = sinf(angle) * self->m_speed;
        z = cosf(angle) * self->m_speed;
    } else if (self->m_radius + 10.0f < dist) {
        x = -sinf(angle) * self->m_speed;
        z = -cosf(angle) * self->m_speed;
    } else {
        x = z = 0.0f;
    }
    angle = self->m_dir < 0.0f ? angle + 1.57079632679489661923 : angle - 1.57079632679489661923;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    self->m_rot.f[1] = angle;
    if (self->m_mode == 3) {
        float *pos = self->m_pos.f;
        self->m_mtnTask->m_yaw = angle;
        DogActor *actor = &g_magSystem.m_scene.m_actor[self->m_chrID];
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
        self->m_pos.f[0] -= x;
        self->m_pos.f[2] -= z;
        return;
    }
    self->m_pos.f[0] += sinf(angle) * self->m_speed;
    self->m_pos.f[2] += cosf(angle) * self->m_speed;
    self->m_pos.f[0] += x;
    self->m_pos.f[2] += z;
}

extern "C" void moveRoundAim(TskMoveTypeRound *self) {
    volatile float predicted[4];
    float dist;
    float *pos = &self->m_targetPos.f[0];
    DogActor *target = getDogActor(&g_magSystem.m_scene, self->m_targetChrID);
    pos[0] = target->m_pos.m_x;
    pos[1] = target->m_pos.m_y;
    pos[2] = target->m_pos.m_z;
    float angle = vecToYawLength(&dist, pos[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
    float x, z;
    float c;
    if (dist < self->m_radius - 10.0f) {
        x = -sinf(angle) * self->m_speed;
        z = -cosf(angle) * self->m_speed;
    } else if (self->m_radius + 10.0f < dist) {
        x = sinf(angle) * self->m_speed;
        z = cosf(angle) * self->m_speed;
    } else {
        x = z = 0.0f;
    }
    if (self->m_dir < 0.0f) {
        angle += 1.57079632679489661923;
    } else {
        angle -= 1.57079632679489661923;
    }
    DogActor *other = getDogActor(&g_magSystem.m_scene, self->m_chrID);
    float nextZ = other->m_pos.m_z + z;
    float nextX = other->m_pos.m_x + x;
    predicted[1] = other->m_pos.m_y;
    predicted[2] = nextZ;
    predicted[0] = nextX;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    if((x != 0.0f || z != 0.0f) && !(self->m_flg & 4)) {
        angle = vecToYaw(self->m_targetPos.f[0] - nextX, self->m_targetPos.f[2] - nextZ);
        self->m_flg |= 4;
    } else {
        if ((g_gamMan.m_vcount % 180) == 0) self->m_flg &= ~4;
    }
    self->m_rot.f[1] = angle;
    self->m_mtnTask->m_yaw = angle;
    float *out = &self->m_pos.f[0];
    other = getDogActor(&g_magSystem.m_scene, self->m_chrID);
    out[0] = other->m_pos.m_x;
    out[1] = other->m_pos.m_y;
    out[2] = other->m_pos.m_z;
}

extern "C" void moveRoundStepActor(TskMoveTypeRound *self) {
    float dist;
    float *pos = self->m_targetPos.f;
    DogActor *actor = &g_magSystem.m_scene.m_actor[self->m_targetChrID];
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    float angle = vecToYawLength(&dist, pos[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
    float x, z;
    if (dist < self->m_radius - 10.0f) {
        x = -sinf(angle) * self->m_speed;
        z = -cosf(angle) * self->m_speed;
    } else if (self->m_radius + 10.0f < dist) {
        x = sinf(angle) * self->m_speed;
        z = cosf(angle) * self->m_speed;
    } else {
        x = z = 0.0f;
    }
    angle = self->m_dir < 0.0f ? angle + 1.57079632679489661923 : angle - 1.57079632679489661923;
    if(angle < -3.14159265358979323846) angle += 6.28318530717958647692;
    if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
    self->m_rot.f[1] = angle;
    self->m_pos.f[0] += sinf(angle) * self->m_speed + x;
    self->m_pos.f[2] += cosf(angle) * self->m_speed + z;
    if(x != 0.0f && z != 0.0f) self->m_rot.f[1] = vecToYaw(self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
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
    DogActor *actor = g_magSystem.m_scene.getActor(m_chrID);
    pos[0] = actor->m_pos.m_x;
    pos[1] = actor->m_pos.m_y;
    pos[2] = actor->m_pos.m_z;
    actor = g_magSystem.m_scene.getActor(m_chrID);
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
    TskMovePointPath *self = this;
    if (self->m_cnt > 0) {
        if (self->m_type < 4) {
            sceVu0AddVector((float *)self->m_pos.f, (float *)self->m_pos.f, (const float *)self->m_vel.f);
        } else {
            objGetPos((ObjStat *)self->m_obj, (float *)self->m_pos.f);
        }
        if (objMoveTo((ObjStat *)self->m_obj, (float *)self->m_pos.f) != 0) {
            self->m_cnt--;
        }
        return 0;
    }
    if ((self->*(self->m_func))() != 0) {
        objPlayMotionTurned(self->m_oid, 1, -1, 0x100, 0, self->m_mtnSpeed, 32769.0f);
        return 1;
    }
    movePathAim((TskMovePointPath *)self);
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


extern "C" void movePathAim(TskMovePointPath *self)
{
    float dist;
    float angle;
    float *pts;
    TskVec4 *pos = &self->m_pos;

    gamGetPos(&g_gamMan, self->m_oid, (float *)pos);
    pts = self->m_points;
    angle = vecToYawLength(&dist, pts[0] - pos->f[0], pts[1] - self->m_pos.f[2]);
    if (self->m_type < 4) {
        float sinYaw = sinf(angle);
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[0] = sinYaw * self->m_speed;
        float cosSpeed = cosf(angle) * self->m_speed;
        int steps = (int)(dist / self->m_speed);
        self->m_rot.f[1] = angle;
        self->m_vel.f[2] = cosSpeed;
        self->m_cnt = steps;
        gamSetRot(&g_gamMan, self->m_oid, self->m_rot.f);
    } else {
        self->m_cnt = mtnStepsForWay(
            self->m_oid,
            (unsigned short)self->m_chrID,
            angle,
            dist,
            &self->m_mtnTask,
            self->m_mtn,
            self->m_mtnSpeed);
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
    float speedScale;
    int temp_a0;
    int isChar;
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
    isChar = oidIsCharacter(m_oid);
    if (isChar != 0) {
        m_startSecta = gamGetSectorIdIn(&g_gamMan, m_oid, isChar);
    } else {
        m_startSecta = m_obj->getSectaID();
    }
    m_endSecta = theSecta;
    speedScale = m_mtnSpeed * (1.0f / 60.0f);
    m_speedVec.f[0] = theSpeed;
    m_parentState = theFlg;
    m_waypointIdx = 0;
    m_cnt = 0;
    m_turnMode = theTurn;
    m_mtnTask = 0;
    m_mtnSpeed = speedScale;
    if ((theTurn > 0) && (!(speedScale > 0.0001f) || !(speedScale < 1.0f))) {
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

extern "C" int moveSectaStart(TskMoveSectaFindPath *self)
{
    float dist, angle;
    if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0 || (unsigned int)self->m_cnt == 1) {
        objGetRot(self->m_obj, self->m_rot.f);
        self->m_cnt = 2;
    } else {
        self->m_mtnTask = 0;
        DogActor *dogActor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        float *pos = self->m_pos.f;
        pos[0] = dogActor->m_pos.m_x; pos[1] = dogActor->m_pos.m_y; pos[2] = dogActor->m_pos.m_z;
        self->m_rot.f[0] = 0.0f;
        self->m_rot.f[1] = (getDogActor(&g_magSystem.m_scene, self->m_chrID))->getCurRotY();
        self->m_rot.f[2] = 0.0f;
        TskPathWaypoint **list = self->m_waypoints;
        TskPathWaypoint *target = list[self->m_waypointIdx];
        angle = vecToYawLength(&dist, target->m_x - pos[0], target->m_z - self->m_pos.f[2]);
        if (self->m_turnMode <= 0) {
            float speed0 = self->m_speedVec.f[0];
            float zero = 0.0f;
            if (speed0 == zero) self->m_speedVec.f[0] = 1.0f;
            float velX = sinf(angle) * self->m_speedVec.f[0];
            self->m_vel.f[1] = zero;
            self->m_vel.f[0] = velX;
            float velZ = cosf(angle) * self->m_speedVec.f[0];
            float frames = dist / self->m_speedVec.f[0];
            self->m_vel.f[2] = velZ;
            self->m_cnt = (int)frames;
            chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
        } else {
            self->m_cnt = mtnStepsForWay(self->m_oid, (unsigned short)self->m_chrID, angle, dist, &self->m_mtnTask, self->m_mtn, self->m_mtnSpeed);
        }
        int actor = self->m_oid;
        float rotSpeed = self->m_rotSpeed;
        if (self->m_turnMode <= 0) { objTurnTo(actor, angle, rotSpeed); return 0; }
        else objTurnFromTo(actor, self->m_rot.f[1], angle, rotSpeed);
    }
    return 0;
}

extern "C" int moveSectaStepHit(TskMoveSectaFindPath *self)
{

    GamStatOut out;
    TskVec4 *pos = &self->m_pos;

    if ((self->m_rotFlg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    if (gamCheckHitAt(&g_gamMan, self->m_oid, &out, 0) != 0) {
        vu0CopyVector(pos->f, (const float *)&self->m_prevPos);
        scePrintf(D_002FDBF0, out.m_oid);
        return 0;
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&self->m_vel);
    if (objMoveTo((ObjStat *)self->m_obj, (float *)pos) != 0) {
        self->m_cnt--;
        vu0CopyVector((float *)&self->m_prevPos, pos->f);
        return 0;
    }
    moveSectaAim((TskMoveSectaFindPath *)self);
    return 0;
}

extern "C" int moveSectaStep(TskMoveSectaFindPath *self)
{
    TskVec4 *pos = &self->m_pos;

    if ((self->m_rotFlg & 1) != 0) {
        if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0) {
            return 0;
        }
    }
    sceVu0AddVector((float *)pos, (float *)pos, (const float *)&self->m_vel);
    objPutOnGround(self->m_obj, pos->f);
    self->m_cnt = self->m_cnt - 1;
    return 0;
}

extern "C" int moveSectaStepByMotion(TskMoveSectaFindPath *self)
{
    float dist;
    float ang;
    int cnt;

    if (self->m_rotFlg & 1) {
        if (self->m_rotFlg & 2) {
            if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) == 0) {
                int clearMtnTask = self->m_mtnTask;
                self->m_rotFlg &= ~2;
                ((TskMtnMove *)clearMtnTask)->m_flags &= ~1;
            }
        } else if (taskIsAlive(&g_gamTaskMan, static_cast<ACHRstat *>(self->m_obj)->m_rotTaskID) != 0) {
            int setMtnTask = self->m_mtnTask;
            self->m_rotFlg |= 2;
            ((TskMtnMove *)setMtnTask)->m_flags |= 1;
        }
    }
    if (self->m_cnt < self->m_halfCnt) {
        {
            DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
            float *vec = self->m_pos.f;
            vec[0] = actor->m_pos.m_x;
            vec[1] = actor->m_pos.m_y;
            vec[2] = actor->m_pos.m_z;
        }
        ang = vecToYawLength(&dist, self->m_targetPos.f[0] - self->m_pos.f[0], self->m_targetPos.f[2] - self->m_pos.f[2]);
        self->m_cnt = mtnStepsForWay(
            self->m_oid,
            (unsigned short)self->m_chrID,
            ang,
            dist,
            &self->m_mtnTask,
            self->m_mtn,
            self->m_mtnSpeed);
        {
            DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
            float *vec = self->m_rot.f;
            vec[0] = actor->m_rot.m_x;
            vec[1] = actor->m_rot.m_y;
            vec[2] = actor->m_rot.m_z;
        }
        objTurnFromTo(self->m_oid, self->m_rot.f[1], ang, 1.0f);
        cnt = self->m_cnt;
        if (cnt >= 6) {
            self->m_halfCnt = cnt / 2;
        } else {
            self->m_halfCnt = 0;
        }
    }
    self->m_cnt--;
    return 0;
}

int TskMoveSectaFindPath::exec(int, int, void *)
{
    TskMoveSectaFindPath *self = this;
    if (self->m_cnt > 0) {
        return (self->*(self->m_func))();
    }
    if (self->m_waypointIdx++ >= self->m_waypointNum - 1) {
        if (self->m_parentState != 0) {
            *self->m_parentState |= 2;
        }
        return 1;
    }
    moveSectaAim((TskMoveSectaFindPath *)self);
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStepMotionFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStepHitFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStepFunc);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_moveSectaStartFunc);

extern const int s_moveSectaStartFunc[2];

extern "C" void moveSectaAim(TskMoveSectaFindPath *self)
{
    float dist, angle;
    GET_ACTOR_VEC(self->m_pos, self->m_chrID, m_pos);
    self->m_rot.f[0] = 0.0f;
    self->m_rot.f[1] = g_magSystem.m_scene.getActor(self->m_chrID)->getCurRotY();
    self->m_rot.f[2] = 0.0f;
    TskPathWaypoint **list = self->m_waypoints;
    TskPathWaypoint *target = list[self->m_waypointIdx];
    angle = vecToYawLength(&dist, target->m_x - self->m_pos.f[0], target->m_z - self->m_pos.f[2]);
    if (self->m_turnMode <= 0) {
        if (self->m_speedVec.f[0] == 0.0f) self->m_speedVec.f[0] = 1.0f;
        self->m_vel.f[0] = sinf(angle) * self->m_speedVec.f[0];
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[2] = cosf(angle) * self->m_speedVec.f[0];
        self->m_cnt = (int)(dist / self->m_speedVec.f[0]);
        chrPlayMotion(self->m_chrID, self->m_mtn, 0, 0x100, self->m_oid, self->m_mtnSpeed, 0);
    } else {
        self->m_cnt = mtnStepsForWay(self->m_oid, (unsigned short)self->m_chrID, angle, dist, &self->m_mtnTask, self->m_mtn, self->m_mtnSpeed);
    }
    float yaw = self->m_rot.f[1];
    TURN_TO(self, self->m_turnMode <= 0, angle, self->m_turnThreshold, s_moveSectaStartFunc)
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
    TskMoveSecta *self = this;
    if (taskIsAlive(&g_gamTaskMan, *self->m_taskSlot) != 0) {
        taskKill(&g_gamTaskMan, *self->m_taskSlot);
    }
}


extern "C" int TskMoveSecta__vfunc_04(TskMoveSecta *self)
{
    int isMove = self->m_type < 6;
    int isTurn = !isMove;
    if (self->m_state != 0) {
    if (self->m_state & 8) {
        if (self->m_remain-- <= 0) {
            if (taskIsAlive(&g_gamTaskMan, *self->m_taskSlot)) taskKill(&g_gamTaskMan, *self->m_taskSlot);
        self->m_remain = self->m_count;
        self->m_state = (self->m_state & ~8) | 2;
        }
    } else if (self->m_state & 2) {
        self->m_state = (self->m_state & ~2) | 1;
        return 0;
    } else switch (self->m_type) {
    case 0:
    case 6:
        if (--self->m_remain > 0) {
            self->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(self->m_oid, *(int *)(self->m_sectaPtr += 4), &self->m_state, self->m_mtn, isTurn, 0x20, self->m_speed, self->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
        } else {
            objPlayMotionTurned(self->m_oid, 1, -1, 0x100, 0, self->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            return 1;
        }
        break;
    case 1:
    case 7: {
        if (--self->m_remain > 0) {
            self->m_sectaPtr += 4;
        } else {
            self->m_remain = self->m_count;
            self->m_sectaPtr = self->m_target;
        }
        self->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(self->m_oid, *(int *)self->m_sectaPtr, &self->m_state, self->m_mtn, isTurn, 0x20, self->m_speed, self->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
        break;
    }
    case 2:
    case 8:
        if (--self->m_remain > 0) {
            self->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(self->m_oid, ((int *)self->m_target)[rand() % self->m_count], &self->m_state, self->m_mtn, isTurn, 0x20, self->m_speed, self->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
        } else {
            objPlayMotionTurned(self->m_oid, 1, -1, 0x100, 0, self->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            return 1;
        }
        break;
    case 3:
    case 9: {
        if (--self->m_remain <= 0) self->m_remain = self->m_count;
        self->m_state = 0;
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(self->m_oid, ((int *)self->m_target)[rand() % self->m_count], &self->m_state, self->m_mtn, isTurn, 0x20, self->m_speed, self->m_mtnSpeed);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
        break;
    }
    case 4:
    case 5:
    case 10:
    case 11:
        if (self->m_state & 4) {
            objPlayMotionTurned(self->m_oid, 1, -1, 0x100, 0, self->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            self->m_state = (self->m_state & ~4) | 8;
            self->m_remain = self->m_count = 60;
        } else {
            int isMove = self->m_type < 6;
            int isTurn = !isMove;
            int secta = gamGetSectorIdIn(&g_gamMan, self->m_target, oidIsCharacter(self->m_oid));
            if (secta == -1) {
            objPlayMotionTurned(self->m_oid, 1, -1, 0x100, 0, self->m_mtnSpeed * (1.0f / 60.0f), 32769.0f);
            self->m_state = (self->m_state & ~4) | 8;
            self->m_remain = self->m_count = 60;
            } else {
            GamTaskMan *man = &g_gamTaskMan;
            if (taskIsAlive(man, *self->m_taskSlot)) taskKill(man, *self->m_taskSlot);
            if (gamGetSectorIdIn(&g_gamMan, self->m_oid, oidIsCharacter(self->m_oid)) == secta) {
                if (gamGetSectorIdIn(&g_gamMan, self->m_oid, oidIsCharacter(self->m_oid)) == secta) {
                    if (self->m_type < 6) {
                    TskMoveTypeGen *task = new TskMoveTypeGen(self->m_oid, 3, self->m_target, self->m_mtn, 1.0f, self->m_mtnSpeed);
                    taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
                    } else {
                    TskMoveTypeGen *task = new TskMoveTypeGen(self->m_oid, 11, self->m_target, self->m_mtn, 1.0f, self->m_mtnSpeed);
                    taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
                    }
                } else {
                    TskMoveSectaFindPath *task = new TskMoveSectaFindPath(self->m_oid, secta, &self->m_state, self->m_mtn, isTurn, 0x20, self->m_speed, self->m_mtnSpeed);
                    taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
                }
            } else {
            TskMoveSectaFindPath *task = new TskMoveSectaFindPath(self->m_oid, secta, &self->m_state, self->m_mtn, isTurn, 0x20, self->m_speed, self->m_mtnSpeed);
            taskAdd(man, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, self->m_taskSlot, 0x11);
            }
            self->m_state = 0;
            }
        }
        if (self->m_type == 5 || self->m_type == 11) self->m_state |= 8;
        break;
    }
    }
    return 0;
}

extern "C" u_long128 *moveAdjCtor(TskMoveAdj *self, int chrId, int objPtr, int cnt, u_long128 *pos, int arg5, float fparg0)
{
    register u_long128 *posPtr PS2_REG("$2");
    register void *vtable PS2_REG("$2") = (void *)&_vt$10TskMoveAdj;

    self->m_chrID = chrId;
    *(void **)self = vtable;
    self->m_cnt = cnt;
    self->m_offsetVec = (float *)(objPtr + 0x10);
    self->m_unk24 = fparg0;
    self->m_unk34 = arg5;
    posPtr = (u_long128 *)&self->m_pos;
    register u_long128 qpos PS2_REG("$6") = *pos;
    *posPtr = qpos;
    return posPtr;
}

TskMoveAdj::~TskMoveAdj()
{
}

void TskMoveAdj::term()
{
}


int TskMoveAdj::exec(int, int, void *)
{
    TskMoveAdj *self = this;
    float vec[4];
    float *basePos = self->m_pos.f;
    int steps = self->m_cnt;
    if (steps >= 0) {
        vec[0] = 0.0f;
        int interp = getDogActor(&g_magSystem.m_scene, self->m_chrID)->m_interpolation;
        self->m_interpolation = interp;
        float height = self->m_offsetVec[2];
        vec[2] = 0.0f;
        vec[1] = height * ((float)steps / (float)interp) - 7.5f;
        sceVu0AddVector((float *)vec, (float *)vec, (const float *)basePos);
        DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        actor->m_pos.m_x = vec[0];
        actor->m_pos.m_y = vec[1];
        actor->m_pos.m_z = vec[2];
        actor->m_dirty = 1;
        self->m_cnt--;
        return 0;
    }
    sceVu0AddVector((float *)vec, (float *)vec, (const float *)basePos);
    int idx = self->m_chrID;
    DogActor *actor = getDogActor(&g_magSystem.m_scene, idx);
    actor->m_pos.m_x = basePos[0];
    actor->m_pos.m_y = basePos[1];
    actor->m_pos.m_z = basePos[2];
    actor->m_dirty = 1;
    return 1;
}

extern "C" void rotAdjCtor(TskRotAdj *self, int chrId, int frames, float fparg0)
{
    float turn;
    float yaw;
    double turnD;
    double yawD1;
    double yawD2;
    double pi;
    double negPi;
    float *rot;
    int temp_v0_2;

    turn = fparg0;
    *(void **)self = (void *)&_vt$9TskRotAdj;
    negPi = -3.14159265358979323846;
    self->m_chrID = chrId;
    if ((double)fparg0 < negPi) {
        turn = (float)((double)fparg0 + 6.28318530717958647692);
    }
    pi = 3.14159265358979323846;
    turnD = (double)turn;
    if (turnD > pi) {
        turn = (float)(turnD - 6.28318530717958647692);
    }
    self->m_turn = turn;
    rot = self->m_rot.f;
    DogActor *actor = &g_magSystem.m_scene.m_actor[chrId];
    rot[0] = actor->m_rot.m_x;
    rot[1] = actor->m_rot.m_y;
    rot[2] = actor->m_rot.m_z;
    if (frames <= 0) {
        self->m_rot.f[1] += fparg0;
        yaw = self->m_rot.f[1];
        yawD1 = (double)yaw;
        if (yawD1 < negPi) {
            yaw = (float)(yawD1 + 6.28318530717958647692);
        }
        yawD2 = (double)yaw;
        if (yawD2 > pi) {
            yaw = (float)(yawD2 - 6.28318530717958647692);
        }
        self->m_rot.f[1] = yaw;
        g_magSystem.setActorRot(self->m_chrID, rot);
        self->m_turnStep = 0.0f;
        self->m_frameLeft = 0;
        self->m_frameNum = 0;
        return;
    }
    self->m_frameNum = frames;
    self->m_frameLeft = frames;
    self->m_turnStep = (float)(fparg0 / (float)frames);
}

TskRotAdj::~TskRotAdj()
{
}

void TskRotAdj::term()
{
}

int TskRotAdj::exec(int, int, void *)
{
    TskRotAdj *self = this;
    float yaw;

    if (self->m_frameLeft-- >= 0) {
        self->m_rot.f[1] += self->m_turnStep;
        yaw = self->m_rot.f[1];
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        self->m_rot.f[1] = yaw;
        g_magSystem.setActorRot(self->m_chrID, self->m_rot.f);
        return 0;
    }
    return 1;
}

extern "C" int mtnStepsForWay(unsigned int oid, unsigned short chrId, float yaw, float targetDist, int *outTask, int mtn, float mtnSpeed)
{
    TskVec4 vec;
    float time;
    float dist;
    float speed;
    float ratio;
    MagSystem *sys;

    if (*outTask == 0) {
        *outTask = (int)objPlayMotionTurned(oid, mtn, -1, 0x100, 0, mtnSpeed, yaw);
    }
    sys = &g_magSystem;
    time = sceneGetMotionLength(&sys->m_scene, chrId, mtn);
    sys->getActorAuxMove(chrId, 0.0f, time * 50.0f, *(DogVector *)&vec, &yaw, 0);
    dist = sqrtf(vec.f[0] * vec.f[0] + vec.f[2] * vec.f[2]);
    speed = dist * (mtnSpeed / 0.016666666f);
    if (speed <= 0.0f) {
        ratio = 0.0f;
    } else {
        ratio = targetDist / speed;
    }
    return (int)(ratio * time * 25.0f);
}

extern "C" void mtnPlayForSteps(unsigned int oid, unsigned short chrId, int *outTask, int mtn, int steps, float yaw, float targetDist)
{
    float vec[4];
    MagSystem *sys = &g_magSystem;
    MagScene *scene = &sys->m_scene;
    float time;
    float dist;
    float ratio;

    time = sceneGetMotionLength(scene, chrId, mtn);
    sceneChangeMotion(scene, chrId, mtn, 0, 0x100, 0, 0.016666694f);
    sys->getActorAuxMove(chrId, 0.0f, time * 50.0f, *(DogVector *)vec, &yaw, 0);
    dist = sqrtf(vec[0] * vec[0] + vec[2] * vec[2]);
    if (dist <= 0.0f || steps == 0) {
        dist = 0.0f;
    } else {
        dist = speedForSteps(steps, targetDist / dist);
    }
    if (*outTask == 0) {
        *outTask = (int)objPlayMotionTurned(oid, mtn, -1, 0x100, 0, dist, 32769.0f);
    }
}

extern "C" void movePhysicCtor(TskMovePhysic *self, unsigned int oid, void *)
{
    int kind = (oid >> 28) & 3;
    *(void **)self = (void *)&_vt$13TskMovePhysic;
    self->m_oid = oid;
    self->m_unk58 = 0;
    switch (kind) {
    case 1:
        break;
    case 2:
        self->m_obj = (ObjStat *)g_gamMan.getObjStat(oid);
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_movePhysicStepFunc;
        self->m_chrID = self->m_obj->getChrID();
        break;
    }
    {
        DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        float *pos = self->m_pos.f;
        pos[0] = actor->m_pos.m_x;
        pos[1] = actor->m_pos.m_y;
        pos[2] = actor->m_pos.m_z;
    }
    {
        DogActor *actor = getDogActor(&g_magSystem.m_scene, self->m_chrID);
        float *vel = self->m_vel.f;
        vel[0] = actor->m_rot.m_x;
        vel[1] = actor->m_rot.m_y;
        vel[2] = actor->m_rot.m_z;
    }
    float sinYaw = sinf(self->m_vel.f[1]);
    self->m_acc.f[1] = 1.0f;
    self->m_acc.f[0] = sinYaw;
    self->m_acc.f[2] = cosf(self->m_vel.f[1]);
    self->m_flg |= 1;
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
extern "C" int movePhysicStep(TskMovePhysic *self)
{
    TskVec4 step;
    TskVec4 next;
    DogModelHit hit;
    self->m_frame++;
    gamGetPos(&g_gamMan, self->m_oid, self->m_pos.f);
    float time = (float)self->m_frame / 30.0f;
    float up, len;
    if (time > 0.5f) up = movePhysicHeightAt(self, time) - movePhysicHeightAt(self, time - 0.5f);
    else up = movePhysicHeightAt(self, time);
    if (time > 0.5f) len = movePhysicSpeedAt(self, time) - movePhysicSpeedAt(self, time - 0.5f);
    else len = movePhysicSpeedAt(self, time);
    if (len < 16.0f) len = self->m_lastStep;
    self->m_lastStep = len;
    step.f[0] = self->m_acc.f[0] * len;
    step.f[1] = self->m_acc.f[1] * -up;
    step.f[2] = self->m_acc.f[2] * len;
    sceVu0AddVector(next.f, self->m_pos.f, step.f);
    float hitRatio = hitMap(&hit, next.f, step.f);
    if (!(hitRatio >= 0.0f && hitRatio <= 1.0f)) {
        vu0CopyVector(self->m_pos.f, next.f);
    } else {
        step.f[0] *= hitRatio;
        step.f[2] *= hitRatio;
        sceVu0AddVector(next.f, self->m_pos.f, step.f);
        vu0CopyVector(self->m_pos.f, next.f);
        self->m_acc.f[0] = -(self->m_acc.f[0] * 0.25f);
        self->m_acc.f[2] = -(self->m_acc.f[2] * 0.25f);
        step.f[0] = self->m_acc.f[0] * len;
        step.f[1] = self->m_acc.f[1] * -up;
        step.f[2] = self->m_acc.f[2] * len;
        sceVu0AddVector(next.f, next.f, step.f);
        hitRatio = hitMap(&hit, next.f, step.f);
        if (hitRatio >= 0.0f && hitRatio <= 1.0f) {
            self->m_acc.f[2] = self->m_acc.f[0] = 0.0f;
        }
    }
    fchrSetPos(self->m_obj, self->m_pos.f);
    if (self->m_flg & 1) {
        if (objIsNear(self->m_oid, getPCOid(&g_gamMan), 100.0f)) {
            damageHit(4, self->m_oid, 0, 0, 0x15, 0, 0);
            self->m_flg &= ~1;
        } else if (objIsNear(self->m_oid, getDogOid(&g_gamMan), 100.0f)) {
            damageHit(3, self->m_oid, 0, 0, 0x15, 0, 0);
            self->m_flg &= ~1;
        }
    }
    SctCell *cell = gamFindSectorAt(&g_gamMan, self->m_pos.f, 0);
    if (cell && self->m_pos.f[1] > cell->m_center[1]) return 1;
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
    TskMovePhysic *self = this;
    return (self->*(self->m_func))();
}

static inline int oidKind(const unsigned int *oid) { return (*oid >> 23) & 0x1F; }
extern "C" void avoidAimFar(TskAvoidMove *self, unsigned int targetOid, float *pos, int stepNum);
extern "C" void avoidAimNear(TskAvoidMove *self, unsigned int targetOid, float *pos, int stepNum);
extern "C" void avoidAimToward(TskAvoidMove *self, int oid, float *pos, float *targetDir, int steps);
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
    TskAvoidMove *self = this;
    ObjStat *obj;

    if (gamExists(&g_gamMan, self->m_oid) != 0) {
        obj = self->m_obj;
        if (obj != 0) {
            obj->unsetFlg(0x4000);
        }
    }
}

extern "C" int avoidStepProbe(TskAvoidMove *self) {
    float next[4] ALIGNED(16);
    float probe[4] ALIGNED(16);
    GamStatOut hit;
    hit.m_oid = 0;
    objGetPos(self->m_obj, self->m_pos.f);
    sceVu0AddVector(next, self->m_pos.f, self->m_vel.f);
    sceVu0AddVector(probe, self->m_pos.f, self->m_probe.f);
    if (!objCanStandAt(self->m_obj, probe)) {
        int i = 0;
        float angle = self->m_yaw + 3.14159265358979323846 / 4;
        for (;;) {
            if (i < 16) {
                if (objCanStandAt(self->m_obj, probe)) goto done;
            } else break;
            i++;
            self->m_probe.f[0] = sinf(angle) * self->m_speed * 1.25f;
            self->m_probe.f[1] = 0.0f;
            self->m_probe.f[2] = cosf(angle) * self->m_speed * 1.25f;
            sceVu0AddVector(probe, self->m_pos.f, self->m_probe.f);
            angle = wrapPi(angle + 3.14159265358979323846 / 4);
        }
        self->m_speed = gamGetRadius(&g_gamMan, self->m_oid, 0);
        i = 0;
        while (i < 16) {
            if (objCanStandAt(self->m_obj, probe)) break;
            i++;
            self->m_probe.f[0] = sinf(angle) * self->m_speed * 1.25f;
            self->m_probe.f[1] = 0.0f;
            self->m_probe.f[2] = cosf(angle) * self->m_speed * 1.25f;
            sceVu0AddVector(probe, self->m_pos.f, self->m_probe.f);
            angle = wrapPi(angle + 3.14159265358979323846 / 4);
        }
        self->m_step = self->m_stepNum + 1;
done:
        self->m_vel.f[0] = sinf(angle) * self->m_speed;
        self->m_vel.f[1] = 0.0f;
        self->m_vel.f[2] = cosf(angle) * self->m_speed;
        if (i >= 16) return 1;
        self->m_yaw = angle;
    } else {
        objSetPos(self->m_obj, next);
        if (self->m_step++ > self->m_stepNum) {
            if (!gamFindHit(&g_gamMan, next, self->m_oid, 0, 0, &hit)) return 1;
        }
    }
    return self->m_time++ > self->m_timeLimit;
}

extern "C" int avoidStepPast(TskAvoidMove *self)
{
    TskVec4 pos;
    TskVec4 node;
    GamStatOut info;
    info.m_oid = 0;
    objGetPos(self->m_obj, self->m_pos.f);
    if (objGetNodePos(self->m_oid, node.f, D_002FDFE0) == 0) {
        vu0CopyVector(node.f, self->m_pos.f);
    }
    sceVu0AddVector(pos.f, node.f, self->m_vel.f);
    for (int i = 0; i < 1; i++) {
        if (gamFindHit(&g_gamMan, pos.f, self->m_oid, 0, 0, &info) == 0) {
            return 1;
        }
    }
    sceVu0AddVector(pos.f, self->m_pos.f, self->m_vel.f);
    objSetPos(self->m_obj, pos.f);
    GamMan *man;
    int *step;
    register GamStatOut *out PS2_REG("$9");
    register float *next PS2_REG("$5");
    int check;
    man = &g_gamMan;
    do {
        step = &self->m_step;
        out = &info;
    } while (0);
    next = pos.f;
    check = 0;
    self->m_moveCnt = 0;
    if ((*step)++ > self->m_stepNum && gamFindHit(man, next, self->m_oid, check, 0, out) == 0) {
        return 1;
    }
    return self->m_time++ > self->m_timeLimit;
}

extern "C" int avoidStepAway(TskAvoidMove *self)
{
    TskVec4 pos;
    GamHitInfo info;
    TskVec4 *basePos;

    basePos = &self->m_pos;
    objGetPos(self->m_obj, (float *)basePos);
    sceVu0AddVector((float *)&pos, (float *)basePos, (const float *)&self->m_vel);
    if (objCanStandAt(self->m_obj, (float *)&pos) != 0) {
        objSetPos(self->m_obj, (float *)&pos);
        if (self->m_moveCnt++ >= 9) {
            return 1;
        }
    } else {
        self->m_moveCnt = 0;
    }
    if (self->m_time++ > self->m_timeLimit) {
        self->m_vel.f[0] *= 1.25f;
        self->m_vel.f[2] *= 1.25f;
        self->m_time = 0;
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


extern "C" void avoidAimFar(TskAvoidMove *self, unsigned int targetOid, float *pos, int stepNum) {
    float dist;
    float point[4] ALIGNED(16);
    int i;
    self->m_avoidOid = targetOid;
    gamGetRadius(&g_gamMan, targetOid, 0);
    gamGetRadius(&g_gamMan, self->m_oid, 0);
    if (!objGetNodePos(targetOid, point, D_002FDFE0)) gamGetPos(&g_gamMan, targetOid, point);
    float angle = vecToYawLength(&dist, pos[0] - point[0], pos[2] - point[2]);
    float length = dist;
    self->m_yaw = angle;
    self->m_speed = length / (float)stepNum * 0.5f;
    point[0] = pos[0] + sinf(angle) * length;
    point[1] = pos[1];
    point[2] = pos[2] + cosf(angle) * length;
    if (!objCanStandAt(self->m_obj, point)) {
        i = 0;
        angle += 3.14159265358979323846 / 4;
        for (;;) {
            bool more = i < 16;
            i++;
            if (more) {
                if (objCanStandAt(self->m_obj, point)) goto done;
            } else break;
            point[0] = pos[0] + sinf(angle) * length;
            point[1] = pos[1];
            point[2] = pos[2] + cosf(angle) * length;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
        self->m_speed = gamGetRadius(&g_gamMan, self->m_oid, 0);
        i = 0;
        while (i < 16) {
            i++;
            if (objCanStandAt(self->m_obj, point)) break;
            point[0] = pos[0] + sinf(angle) * self->m_speed;
            point[1] = pos[1];
            point[2] = pos[2] + cosf(angle) * self->m_speed;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
    }
done:
    self->m_vel.f[0] = sinf(angle) * self->m_speed;
    self->m_vel.f[1] = 0.0f;
    self->m_vel.f[2] = cosf(angle) * self->m_speed;
    self->m_stepNum = stepNum;
    self->m_probe.f[0] = self->m_vel.f[0] * 1.25f;
    self->m_probe.f[1] = 0.0f;
    self->m_step = 0;
    self->m_probe.f[2] = self->m_vel.f[2] * 1.25f;
}

extern "C" void avoidAimNear(TskAvoidMove *self, unsigned int targetOid, float *pos, int stepNum) {
    float dist;
    float point[4] ALIGNED(16);
    int i;
    self->m_avoidOid = targetOid;
    gamGetRadius(&g_gamMan, targetOid, 0);
    gamGetRadius(&g_gamMan, self->m_oid, 0);
    if (!objGetNodePos(targetOid, point, D_002FDFE0)) gamGetPos(&g_gamMan, targetOid, point);
    float angle = vecToYawLength(&dist, pos[0] - point[0], pos[2] - point[2]);
    float len = dist;
    float radius = gamGetRadius(&g_gamMan, targetOid, 0);
    point[0] = pos[0] + sinf(angle) * radius;
    point[1] = pos[1];
    point[2] = pos[2] + cosf(angle) * radius;
    if (!objCanStandAt(self->m_obj, point)) {
        i = 0;
        angle += 3.14159265358979323846 / 4;
        for (;;) {
            bool more = i < 16;
            i++;
            if (more) {
                if (objCanStandAt(self->m_obj, point)) goto done;
            } else break;
            len = dist;
            point[0] = pos[0] + sinf(angle) * len;
            point[1] = pos[1];
            point[2] = pos[2] + cosf(angle) * len;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
        len = radius;
        i = 0;
        for (;;) {
            bool more = i < 16;
            i++;
            if (!more || objCanStandAt(self->m_obj, point)) break;
            point[0] = pos[0] + sinf(angle) * radius;
            point[1] = pos[1];
            point[2] = pos[2] + cosf(angle) * radius;
            angle += 3.14159265358979323846 / 4;
            angle = wrapPi(angle);
        }
    }
done:
    self->m_yaw = angle;
    self->m_speed = len / (float)stepNum;
    self->m_vel.f[0] = sinf(angle) * self->m_speed;
    self->m_vel.f[1] = 0.0f;
    self->m_vel.f[2] = cosf(angle) * self->m_speed;
    self->m_stepNum = stepNum;
    self->m_step = 0;
}

extern "C" void avoidAimToward(TskAvoidMove *self, int oid, float *pos, float *targetDir, int steps)
{
    float dist;
    float ang;
    float stepDist;

    self->m_moveCnt = 0;
    ang = vecToYawLength(&dist, targetDir[0] - pos[0], targetDir[2] - pos[2]);
    stepDist = (dist * 1.5f) / (float) steps;
    if (stepDist > (1.0f / 30.0f)) {
        stepDist = 1.0f / 30.0f;
    }
    float sinAng = sinf(ang);
    self->m_vel.f[1] = 0.0f;
    self->m_vel.f[0] = sinAng * stepDist;
    float cosAng = cosf(ang);
    self->m_step = 0;
    self->m_stepNum = steps;
    self->m_vel.f[2] = cosAng * stepDist;
}

extern "C" void avoidAimBack(TskAvoidMove *self, int arg1, float *dir, int stepNum)
{
    float stepsF;

    stepsF = (float) stepNum;
    self->m_vel.f[0] = -dir[0] / stepsF;
    self->m_vel.f[1] = 0.0f;
    self->m_vel.f[2] = -dir[2] / stepsF;
}

int TskAvoidMove::exec(int, int, void *)
{
    TskAvoidMove *self = this;
    if (gamExists(&g_gamMan, self->m_oid) == 0) {
        return 1;
    }
    return (self->*(self->m_func))();
}

extern const int s_chrRotCheckDoneFunc[2];
extern const int s_chrRotStepFunc[2];
INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FE110);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_chrRotCheckDoneFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", s_chrRotStepFunc);

extern "C" void chrRotCtor(void *theTask, unsigned int oid, int frames, int mtnNo, float deltaYaw, float startYaw, float mtnSpeed, int stopIdle, int unused) {
    TskChrRot *self = (TskChrRot *)theTask;
    *(void **)self = (void *)&_vt$9TskChrRot;
    self->m_oid = oid;
    self->m_chrID = gamGetChrID(&g_gamMan, oid);
    self->m_targetYaw = wrapPi(deltaYaw);
    self->m_stopIdle = stopIdle;
    ACHRstat *obj = g_gamMan.getACHRstat(self->m_oid);
    self->m_achr = obj;
    self->m_actor = g_magSystem.m_scene.getActor(self->m_chrID);
    self->m_mtn = mtnNo;
    self->m_mtnTask = 0;
    bool special = obj->checkFlg(0x80000);
    if (self->m_targetYaw < -3.14159265358979323846 || self->m_targetYaw > 3.14159265358979323846) {
        self->m_targetYaw = 0.0f;
        frames = 0;
    }
    if (startYaw >= 32769.0f) {
        self->m_rot.f[0] = 0.0f;
        self->m_rot.f[1] = self->m_actor->getCurRotY();
        self->m_rot.f[2] = 0.0f;
        self->m_rot.f[3] = 0.0f;
    } else {
        self->m_rot.f[0] = 0.0f;
        self->m_rot.f[1] = startYaw;
        self->m_rot.f[2] = 0.0f;
        self->m_rot.f[3] = 0.0f;
    }
    if (special) {
        if (deltaYaw < 0.0f) achrGetValue(self->m_achr, 0x1102, (void *)&self->m_mtn);
        else achrGetValue(self->m_achr, 0x1101, (void *)&self->m_mtn);
    }
    if (self->m_mtn != -1) {
        self->m_mtnSpeed = mtnSpeed * (1.0f / 60.0f);
        float angle = wrapPi(self->m_rot.f[1] + self->m_targetYaw);
        register int mtn PS2_REG("$5");
        register int flag PS2_REG("$6");
        register float speed PS2_REG("$f12");
        register float rot PS2_REG("$f13");
        self->m_yawStep = 0.0f;
        do {
            mtn = self->m_mtn;
            self->m_targetYaw = angle;
        } while (0);
        flag = 0;
        speed = self->m_mtnSpeed;
        do {
            rot = self->m_rot.f[1];
        } while (0);
        self->m_mtnTask = (TskMtnMove *)objPlayMotion(oid, mtn, flag, 0x100, 0, speed, rot);
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_chrRotCheckDoneFunc;
    } else {
        if (frames <= 0) {
            self->m_rot.f[1] = wrapPi(self->m_rot.f[1] + self->m_targetYaw);
            g_magSystem.setActorRot(self->m_chrID, &self->m_rot.f[0]);
            self->m_yawStep = 0.0f;
            self->m_unk3C = self->m_step = 0;
        } else {
            self->m_unk3C = self->m_step = frames - 1;
            self->m_yawStep = self->m_targetYaw / (float)frames;
        }
        *(m2c_block8 *)&self->m_func = *(m2c_block8 *)&s_chrRotStepFunc;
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
    TskChrRot *self = this;
    return (self->*(self->m_func))();
}

extern "C" int chrRotStep(TskChrRot *self) {
    if (self->m_step-- >= 0) {
        float angle = self->m_rot.f[1] + self->m_yawStep;
        if (angle < -3.14159265358979323846) angle += 6.28318530717958647692;
        if (angle > 3.14159265358979323846) angle -= 6.28318530717958647692;
        self->m_rot.f[1] = angle;
        gamSetRot(&g_gamMan, self->m_oid, self->m_rot.f);
        int *taskIdPtr = &self->m_achr->m_mtnTaskID;
        if (taskIsAlive(&g_gamTaskMan, *taskIdPtr)) {
        self->m_mtnTask = (TskMtnMove *)taskFind(&g_gamTaskMan, *taskIdPtr);
        if (self->m_rot.f[1] < -3.14159265358979323846 || self->m_rot.f[1] > 3.14159265358979323846) {
            float wrappedYaw = self->m_rot.f[1];
            if (wrappedYaw < -3.14159265358979323846) wrappedYaw += 6.28318530717958647692;
            if (wrappedYaw > 3.14159265358979323846) wrappedYaw -= 6.28318530717958647692;
            self->m_rot.f[1] = wrappedYaw;
            if (wrappedYaw < -3.14159265358979323846 || wrappedYaw > 3.14159265358979323846) self->m_rot.f[1] = 0.0f;
        }
        self->m_mtnTask->m_yaw = self->m_rot.f[1];
        }
        return 0;
    }
    return 1;
}

static inline float wrap0B50(float angle) { if(angle < -3.14159265358979323846) angle += 6.28318530717958647692; if(angle > 3.14159265358979323846) angle -= 6.28318530717958647692; return angle; }
// Ends a turn once the player faces the target angle.
extern "C" int chrRotCheckDone(TskChrRot *self) {
    float yaw = self->m_actor->getCurRotY();
    if(ABS_F(wrap0B50(yaw - self->m_targetYaw)) <= 0.1f) {
        if(self->m_stopIdle) objPlayMotion(self->m_oid, 1, 0, 0, 0, 1.0f / 60.0f, 32769.0f);
        int *slot = &self->m_achr->m_mtnTaskID;
        if(taskIsAlive(&g_gamTaskMan, *slot)) {
            taskKill(&g_gamTaskMan, *slot);
            *slot = -1;
        }
        self->m_rot.f[1] = yaw;
        self->m_rot.f[3] = 1.0f;
        self->m_rot.f[0] = 0.0f;
        self->m_rot.f[2] = 0.0f;
        gamSetRot(&g_gamMan, self->m_oid, &self->m_rot.f[0]);
        return 1;
    }
    return 0;
}

extern "C" int chrRotHasReached(TskChrRot *self)
{
    float diff;
    int reached;

    diff = self->m_actor->getCurRotY() - self->m_targetYaw;
    reached = 0;
    if (diff < 0.0f) {
        if (!(diff >= -0.09999999590218067f)) {

        } else {
            goto block_4;
        }
    } else if (diff <= 0.09999999590218067f) {
block_4:
        reached = 1;
    }
    return reached;
}

extern "C" void objTurnBy(unsigned int oid, float fparg0, int frames)
{
    int *slot;
    void *task;

    slot = &g_gamMan.getACHRstat(oid)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, oid, frames, -1, fparg0, 32769.0f, 1.0f, 1, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void objTurnTo(unsigned int oid, float fparg0, float fparg1)
{
    TskVec4 rot;
    float diff;

    gamGetRot(&g_gamMan, oid, (float *)&rot);
    if (rot.f[1] != fparg0) {
        diff = fparg0 - rot.f[1];
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        objTurnBy(oid, diff, stepsForTurn(diff, fparg1));
    }
}

extern "C" void objTurnToIn(unsigned int oid, float fparg0, int frames)
{
    TskVec4 rot;
    float diff;

    gamGetRot(&g_gamMan, oid, (float *)&rot);
    if (rot.f[1] != fparg0) {
        diff = fparg0 - rot.f[1];
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        objTurnBy(oid, diff, frames);
    }
}

extern "C" void objTurnFromTo(int oid, float fparg0, float fparg1, float fparg2)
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
        objTurnByFrom(oid, diff, stepsForTurn(diff, fparg2), fparg0);
    }
}

extern "C" void objTurnByFrom(unsigned int oid, float fparg0, int frames, float fparg1)
{
    int *slot;
    void *task;

    slot = &g_gamMan.getACHRstat(oid)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, oid, frames, -1, fparg0, fparg1, 1.0f, 1, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void objTurnByMotion(unsigned int oid, int mtn, int stopIdle, int arg3, float fparg0, float fparg1, float fparg2)
{
    int *slot;
    void *task;

    slot = &g_gamMan.getACHRstat(oid)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        task = operator new(0x80);
        chrRotCtor(task, oid, 0, mtn, fparg0, fparg2, fparg1, stopIdle, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

extern "C" void objTurnByMotions(unsigned int oid, int negMtn, int posMtn, float fparg0, float fparg1, float fparg2, int stopIdle)
{
    int *slot = &g_gamMan.getACHRstat(oid)->m_rotTaskID;
    void *task;

    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg0 != 0.0f) {
        if (fparg0 < 0.0f) {
            task = operator new(0x80);
            chrRotCtor(task, oid, 0, negMtn, fparg0, fparg2, fparg1, stopIdle, 1);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
        } else {
            task = operator new(0x80);
            chrRotCtor(task, oid, 0, posMtn, fparg0, fparg2, fparg1, stopIdle, 1);
            taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
        }
    }
}

extern "C" void objTurnToByMotion(unsigned int oid, float fparg0, int mtn, float fparg1, float fparg2, int stopIdle, int unused)
{
    TskVec4 rot;
    int *slot;
    float diff;
    void *task;

    slot = &g_gamMan.getACHRstat(oid)->m_rotTaskID;
    if (taskIsAlive(&g_gamTaskMan, *slot) != 0) {
        taskKill(&g_gamTaskMan, *slot);
        *slot = -1;
    }
    if (fparg2 >= 32769.0f) {
        gamGetRot(&g_gamMan, oid, (float *)&rot);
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
        chrRotCtor(task, oid, 0, mtn, diff, fparg2, fparg1, stopIdle, 1);
        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, slot, 0x11);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMoveTypeGen", D_002FE2A0);
