#include "include_asm.h"
#include "unk/TskEnemyTurn.h"
#include "task/cmnitask.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "emy/emy.h"
#include "snd/sndman.h"
#include "snd/rxmpeg.h"
#include "mag/magscene.h"

extern "C" int utlRandRange(int, int);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" int isMotionRunning__8DogActor(void *);
extern "C" int changeMotion__8DogActoriifii(void *, int, int, float, int, int);
extern "C" void enemyTurnStep(TskEnemyTurn *, float *);
extern "C" void enemyTurnPickMotion(TskEnemyTurn *, float *);
extern "C" void enemyTurnTickVoice(TskEnemyTurn *, const float *);
extern "C" void enemyTurnAimAhead(TskEnemyTurn *, int, float *);
extern "C" float atan2f(float, float);
extern DogActor D_006FE6A0[];
extern MagScene D_006FBD80;

void TskEnemyTurn::term()
{
    TskEnemyTurn *self = this;
    int sndHandle = self->m_sndHandle;
    if (sndHandle >= 0) {
        sndSeStop(&g_sndMan, sndHandle);
    }
}

void TskEnemyTurn::init()
{
    TskEnemyTurn *self = this;
    int sndHandle = self->m_sndHandle;
    if (sndHandle >= 0) {
        sndSeStop(&g_sndMan, sndHandle);
    }
}

TskEnemyTurn::TskEnemyTurn()
{
    m_active = 0;
    m_actor = 0;
}

TskEnemyTurn::~TskEnemyTurn()
{
}

extern "C" void enemyTurnInit(TskEnemyTurn *self, TskEnemyTurnParam *turnParam)
{
    self->m_active = 1;
    int oid = turnParam->m_oid;
    self->m_oid = oid;
    int chrId = g_gamMan.getACHRstat(oid)->m_chrID;
    self->m_chrID = chrId;
    self->m_actor = &D_006FE6A0[chrId];
    int *done = turnParam->m_donePtr;
    self->m_donePtr = done;
    *done = 0;
    self->m_targetOid = turnParam->m_targetOid;
    self->m_mtnSpeed = turnParam->m_speed * 0.016666694078594446f;
    self->m_turnDir = 1;
    self->m_curMtn = 0;
    self->m_stopAngle = turnParam->m_stopAngle;
    self->m_sndTimer = utlRandRange(0xF, 0x1E);
    self->m_sndHandle = -1;
    self->m_sndType = turnParam->m_sndType;
}

int TskEnemyTurn::exec(int, int, void *)
{
    TskEnemyTurn *self = this;
    float pos[4];

    if (self->m_paused != 0) {
        return 0;
    }
    if (self->m_active == 0) {
        return 0;
    }
    if (gamExists(&g_gamMan, self->m_targetOid) == 0) {
        *self->m_donePtr = 2;
        self->m_targetPos[0] = self->m_targetPos[1] = self->m_targetPos[2] = 0.0f;
    } else {
        gamGetBodyPos(self->m_oid, pos);
        enemyTurnAimAhead(self, self->m_targetOid, self->m_targetPos);
        enemyTurnPickMotion(self, pos);
        enemyTurnStep(self, pos);
        enemyTurnTickVoice(self, pos);
    }
    return 0;
}


static inline float absF(float input)
{
    return (input < 0.0f) ? -input : input;
}

static inline float angleSub(const float &lhs, const float &rhs)
{
    return lhs - rhs;
}

extern "C" void enemyTurnStep(TskEnemyTurn *self, float *pos)
{
    volatile float yaw0;
    volatile float yaw1;
    volatile float *yaw1Ptr = &yaw1;
    float diff;

    yaw0 = atan2f(self->m_targetPos[0] - pos[0], self->m_targetPos[2] - pos[2]);
    *yaw1Ptr = getCurRotY__8DogActor(self->m_actor);
    diff = yaw0 - yaw1;
    if (diff < -3.14159265358979323846) {
        diff = diff + 6.28318530717958647692;
    }
    if (diff > 3.14159265358979323846) {
        diff = diff - 6.28318530717958647692;
    }
    if (diff > 0.0f) {
        if (self->m_turnDir != 0) {
            enemyTurnPickMotion(self, pos);
        }
    } else {
        if (self->m_turnDir == 0) {
            enemyTurnPickMotion(self, pos);
        }
    }
    if (isMotionRunning__8DogActor(D_006FBD80.getActor(self->m_chrID)) == 0) {
        enemyTurnPickMotion(self, pos);
    }
    if (absF(diff) < self->m_stopAngle) {
        *self->m_donePtr = 1;
    }
}

extern "C" void enemyTurnPickMotion(TskEnemyTurn *self, float *pos)
{
    volatile float yaw1;
    volatile float yaw0;
    volatile float *yaw0Ptr = &yaw0;
    float diff;
    int mtn;

    *yaw0Ptr = atan2f(self->m_targetPos[0] - pos[0], self->m_targetPos[2] - pos[2]);
    yaw1 = getCurRotY__8DogActor(self->m_actor);
    diff = yaw0 - yaw1;
    if (diff < -3.14159265358979323846) {
        diff = diff + 6.28318530717958647692;
    }
    if (diff > 3.14159265358979323846) {
        diff = diff - 6.28318530717958647692;
    }
    if (diff > 0.0f) {
        self->m_turnDir = 0;
        mtn = 9;
    } else {
        mtn = 8;
        self->m_turnDir = 1;
    }
    if (self->m_curMtn != mtn) {
        changeMotion__8DogActoriifii(self->m_actor, mtn, 1, self->m_mtnSpeed, -1, -1);
        self->m_curMtn = mtn;
    }
}

void TskEnemyTurn::pause(bool paused)
{
    TskEnemyTurn *self = this;
    if (self->m_active != 0) {
        DogActor *actor = self->m_actor;
        if (paused != 0) {
            if (actor != 0) {
                actor->m_motion_now.setMainSpeed(9.999999583953922e-08f);
            }
        } else if (actor != 0) {
            actor->m_motion_now.setMainSpeed(self->m_mtnSpeed);
        }
    }
}
