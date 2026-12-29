#include "include_asm.h"
#include "unk/TskEnemyMove.h"

extern int g_emyMoveStdSndIds[];
extern int g_emyMoveAltSndIds[];

void TskEnemyMove::init()
{
}

void TskEnemyMove::term()
{
    int sndHandle = m_sndHandle;
    if (sndHandle >= 0) {
        sndSeStop(&g_sndMan, sndHandle);
    }
}

TskEnemyMove::TskEnemyMove()
{
    m_active = 0;
    m_actor = 0;
    m_paused = 0;
}

TskEnemyMove::~TskEnemyMove()
{
}

extern "C" void enemyMoveInit(TskEnemyMove *self, TskEnemyMoveParam *moveParam)
{
    float targetRadius;
    int *donePtr;
    unsigned int oid;
    int targetOid;
    int chrId;

    self->m_active = 1;
    self->m_paused = 0;
    oid = moveParam->m_oid;
    self->m_oid = oid;
    chrId = g_gamMan.getACHRstat(oid)->m_chrID;
    self->m_work.m_moveState = 0;
    self->m_chrID = chrId;
    self->m_actor = &g_magSystem.m_scene.m_actor[chrId];
    donePtr = moveParam->m_donePtr;
    self->m_work.m_donePtr = donePtr;
    *donePtr = 0;
    self->m_work.m_initMove = 1;
    self->m_work.m_targetOid = moveParam->m_targetOid;
    self->m_work.m_destX = moveParam->m_destX;
    self->m_work.m_destY = moveParam->m_destY;
    self->m_work.m_destZ = moveParam->m_destZ;
    self->m_work.m_unk48 = moveParam->m_unk38;
    self->m_moveKind = moveParam->m_moveKind;
    self->m_work.m_mtnSpeed = moveParam->m_speedScale * 0.016666694078594446f;
    self->m_work.m_farSpeed = moveParam->m_walkSpeed * moveParam->m_speedScale;
    self->m_work.m_nearSpeed = moveParam->m_nearSpeed * moveParam->m_speedScale;
    self->m_sideDist = moveParam->m_sideDist;
    self->m_sideAngle = moveParam->m_sideAngle;
    self->m_work.m_walkSpeed = moveParam->m_walkSpeed;
    self->m_work.m_unk60 = 0x40;
    self->m_work.m_curMtn = 0;
    self->m_work.m_walkMtn = moveParam->m_moveMode + 3;
    self->m_work.m_altWalk = 0;
    self->m_work.m_unk6C = 0;
    self->m_work.m_useAltMtn = moveParam->m_useAltMtn;
    self->m_work.m_pathCount = 0;
    self->m_stopAngle = moveParam->m_stopAngle;
    self->m_selfRadius = gamGetRadius2(&g_gamMan, self->m_oid, 0);
    targetOid = self->m_work.m_targetOid;
    if (targetOid != 0) {
        targetRadius = gamGetRadius(&g_gamMan, targetOid, 0);
    } else {
        targetRadius = 0.0f;
    }
    self->m_stopDist = targetRadius;
    self->m_stopDist = targetRadius + (self->m_selfRadius + moveParam->m_stopMargin);
    self->m_sectaId = emyManGetSectaNo(&g_emyManager, self->m_oid);
    self->m_pausePeriod = moveParam->m_pausePeriod;
    self->m_repathPeriod = moveParam->m_repathPeriod;
    self->m_actPeriod = moveParam->m_actPeriod;
    self->m_actMtn = moveParam->m_actMtn;
    self->m_nearDist = moveParam->m_nearDist;
    self->m_sndTimer = utlRandRange(0xF, 0x1E);
    self->m_sndHandle = -1;
    self->m_sndType = moveParam->m_sndType;
}

int TskEnemyMove::exec(int, int, void *)
{
    struct { float v[4]; } stack;
    DogActor *actor;

    if (m_paused != 0) {
        return 0;
    }
    if (m_active == 0) {
        return 0;
    }
    actor = m_actor;
    g_enemyMoveStartPos[0] = actor->m_pos.m_x;
    g_enemyMoveStartPos[1] = actor->m_pos.m_y;
    g_enemyMoveStartPos[2] = actor->m_pos.m_z;
    gamGetBodyPos(m_oid, stack.v);
    if (enemyMoveStart(this, stack.v) != 0) {
        enemyMoveStep(this, stack.v);
    }
    enemyMoveTickVoice(this, stack.v);
    return 0;
}

extern "C" int enemyMoveStart(TskEnemyMove *self, float *bodyPos)
{
    SctPathReq req;
    SctCell *startCells[4];
    SctCell *endCells[4];
    SctMap *sctMap;

    switch (enemyMovePickEvent(self)) {
    case 0:
        return 1;
    case 1:
    case 2: {
        float *cur = g_enemyMoveStartPos;
        req.m_index = 1;
        sctMapFindCells(g_magSystem.m_scene.getSctMap(), cur, startCells, 0, 40.0f, 30.0f);
        req.m_startCells = startCells;
        if (self->m_work.m_targetOid != 0) {
            if (gamExists(&g_gamMan, self->m_work.m_targetOid) == 0) {
                *self->m_work.m_donePtr = 2;
                self->m_work.m_targetPos[0] = self->m_work.m_targetPos[1] = self->m_work.m_targetPos[2] = 0.0f;
                return 0;
            }
            enemyMoveGetTargetPos(self, self->m_work.m_targetOid, self->m_work.m_targetPos);
        } else {
            self->m_work.m_targetPos[0] = self->m_work.m_destX;
            self->m_work.m_targetPos[1] = self->m_work.m_destY;
            self->m_work.m_targetPos[2] = self->m_work.m_destZ;
        }
        sctMap = g_magSystem.m_scene.getSctMap();
        sctMapFindCells(sctMap, self->m_work.m_targetPos, endCells, 0, 40.0f, 80.0f);
        req.m_endCells = endCells;
        req.m_outPath = &self->m_work.m_cellPath;
        if (sctLayerSearchPath(&sctMap->m_layers[req.m_index], &req) != 0 && self->m_work.m_cellPath.m_num > 0) {
            enemyMoveMakePath(self);
            self->m_work.m_moveState = enemyMovePickWalk(self, bodyPos);
            return 1;
        } else {
            self->m_work.m_altWalk = 0;
            self->m_actor->changeMotion((self->m_work.m_useAltMtn == 0) ? 2 : 0xA, 0, self->m_work.m_mtnSpeed, -1, -1);
            self->m_work.m_curMtn = 0;
            self->m_work.m_moveState = 1;
            return 0;
        }
        break;
    }
    case 4:
        self->m_work.m_altWalk = 0;
        self->m_actor->changeMotion((self->m_work.m_useAltMtn == 0) ? 2 : 0xA, 0, self->m_work.m_mtnSpeed, -1, -1);
        self->m_work.m_curMtn = 0;
        self->m_work.m_moveState = 1;
        break;
    case 3:
        self->m_actor->changeMotion(self->m_actMtn, 0, self->m_work.m_mtnSpeed, -1, -1);
        self->m_work.m_curMtn = 0;
        self->m_work.m_moveState = 1;
        break;
    }
    return 1;
}

extern "C" int enemyMovePickEvent(TskEnemyMove *self)
{
    int eventKind = 0;

    if (self->m_work.m_moveState != 0) {
        return 0;
    }
    if (self->m_work.m_initMove != 0) {
        self->m_work.m_initMove = 0;
        eventKind = 1;
    } else {
        if (self->m_pausePeriod != 0 && self->m_work.m_pathCount == 0) {
            if (--self->m_pauseTimer < 0) {
                self->m_pauseTimer = self->set_random(self->m_pausePeriod);
                eventKind = 4;
            }
        }
        if (self->m_actMtn != 0) {
            if (--self->m_actTimer < 0) {
                self->m_actTimer = self->set_random(self->m_actPeriod);
                eventKind = 3;
            }
        }
        if (self->m_repathPeriod != 0) {
            if (--self->m_repathTimer < 0) {
                self->m_repathTimer = self->set_random(self->m_repathPeriod);
                eventKind = 2;
            }
        }
    }
    return eventKind;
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

extern "C" void enemyMoveStep(TskEnemyMove *self, float *bodyPos)
{
    float destRot;
    float startRot;

    switch (self->m_work.m_moveState) {
    case 0:
        if (enemyMoveNextPoint(self, bodyPos) != 0) {
            enemyMoveWalk(self, bodyPos);
        }
        break;
    case 1:
        if (g_magSystem.m_scene.m_actor[self->m_chrID].isMotionRunning() == 0) {
            if (enemyMovePlayBump(self, bodyPos) == 0) {
                self->m_work.m_moveState = enemyMovePickWalk(self, bodyPos);
            }
        } else {
            enemyMoveTravelAround(self);
        }
        break;
    case 2: {
        self->get_dest_and_start_rot(g_enemyMoveStartPos, destRot, startRot);
        float angle = wrap_angle(destRot - startRot);
        if (angle > 0.0f) {
            if (self->m_turnDir != 0) {
                self->m_work.m_moveState = 0;
                self->m_repathTimer = 0;
                break;
            }
        } else {
            if (self->m_turnDir == 0) {
                self->m_work.m_moveState = 0;
                self->m_repathTimer = 0;
                break;
            }
        }
        if (g_magSystem.m_scene.m_actor[self->m_chrID].isMotionRunning() == 0) {
            enemyMoveTurn(self, angle);
        }
        float mag = angle;
        if (mag < 0.0f) {
            mag = -mag;
        }
        if (self->m_work.m_pathIdx < self->m_work.m_pathNum - 1) {
            if (mag < 3.14159265358979323846 / 6.0) {
                self->get_dest_and_start_rot(bodyPos, destRot, startRot);
                float diff = destRot - startRot;
                if (diff < -3.14159265358979323846) {
                    diff += 2.0 * 3.14159265358979323846;
                }
                if (diff > 3.14159265358979323846) {
                    diff -= 2.0 * 3.14159265358979323846;
                }
                if (diff < 0.0f) {
                    diff = -diff;
                }
                if (enemyMoveCheckAhead(self, bodyPos) == 0) {
                    self->m_work.m_moveState = enemyMovePickWalk(self, bodyPos);
                }
            }
        } else {
            if (mag < self->m_stopAngle) {
                if (isNearXZ(bodyPos, self->m_work.m_targetPos, self->m_stopDist) != 0) {
                    *self->m_work.m_donePtr = 1;
                } else {
                    *self->m_work.m_donePtr = 0;
                    self->get_dest_and_start_rot(bodyPos, destRot, startRot);
                    float diff = destRot - startRot;
                    if (diff < -3.14159265358979323846) {
                        diff += 2.0 * 3.14159265358979323846;
                    }
                    if (diff > 3.14159265358979323846) {
                        diff -= 2.0 * 3.14159265358979323846;
                    }
                    if (diff < 0.0f) {
                        diff = -diff;
                    }
                    if (enemyMoveCheckAhead(self, bodyPos) == 0) {
                        self->m_work.m_moveState = enemyMovePickWalk(self, bodyPos);
                    }
                }
            }
        }
        break;
    }
    case 3:
        if (self->m_actor->isBlending() == 0) {
            if (self->m_work.m_altWalk != 0) {
                self->m_work.m_moveState = 4;
            } else {
                self->m_work.m_moveState = 0;
            }
        }
        break;
    case 4:
        if (g_magSystem.m_scene.m_actor[self->m_chrID].isMotionRunning() == 0) {
            int mot = (self->m_work.m_pathCount != 0) ? 7 : self->m_work.m_walkMtn;
            self->m_actor->changeMotion(mot, 0x41, self->m_work.m_mtnSpeed, -1, -1);
            self->m_work.m_curMtn = mot;
            self->m_work.m_altWalk = 0;
            self->m_work.m_moveState = 3;
            self->m_work.m_unk60 = 0x41;
            return;
        }
        enemyMoveTravelAround(self);
        break;
    case 5:
        break;
    }
}

extern "C" int enemyMoveNextPoint(TskEnemyMove *self, float *bodyPos)
{
    float destRot;
    float startRot;

    if (self->m_work.m_pathIdx < self->m_work.m_pathNum - 1) {
        if (isNearXZ(bodyPos, self->m_work.m_pathPts[self->m_work.m_pathIdx], 2.0f * self->m_selfRadius) != 0) {
            self->m_work.m_pathIdx++;
        }
        if (self->m_work.m_pathIdx < self->m_work.m_pathNum - 1) {
            goto ret1;
        }
    }
    if (isNearXZ(bodyPos, self->m_work.m_targetPos, self->m_stopDist) != 0) {
        self->get_dest_and_start_rot(bodyPos, destRot, startRot);
        float absangle = ABS_F(wrap_angle(destRot - startRot));
        if (absangle > self->m_stopAngle) {
            enemyMoveTurn(self, wrap_angle(destRot - startRot));
            return 0;
        }
    }
    if (self->m_work.m_targetOid != 0) {
        enemyMoveGetTargetPos(self, self->m_work.m_targetOid, self->m_work.m_targetPos);
        self->m_work.m_pathPts[self->m_work.m_pathIdx][0] = self->m_work.m_targetPos[0];
        self->m_work.m_pathPts[self->m_work.m_pathIdx][1] = self->m_work.m_targetPos[1];
        self->m_work.m_pathPts[self->m_work.m_pathIdx][2] = self->m_work.m_targetPos[2];
    }
ret1:
    return 1;
}

extern "C" void enemyMoveWalk(TskEnemyMove *self, float *bodyPos)
{
    float destRot;
    float startRot;
    float pos[4];

    self->get_dest_and_start_rot(bodyPos, destRot, startRot);
    float angle = wrap_angle(destRot - startRot);
    float mag = (angle < 0.0f) ? -angle : angle;
    if (self->m_moveKind != 0 || enemyMoveLookAhead(self, bodyPos, angle, mag) == 0) {
        float turn;
        if (mag > 3.14159265358979323846 / 4.0) {
            self->m_work.m_pathCount = 0;
            turn = 0.0f;
        } else {
            float deltaX = self->m_work.m_pathPts[self->m_work.m_pathIdx][0] - g_enemyMoveStartPos[0];
            float deltaZ = self->m_work.m_pathPts[self->m_work.m_pathIdx][2] - g_enemyMoveStartPos[2];
            float dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
            turn = mag / (dist / self->m_work.m_walkSpeed);
            if (turn > self->m_stopAngle) {
                turn = self->m_stopAngle;
            }
            if (angle > 0.0f) {
                turn = -turn;
            }
        }
        switch (enemyMoveTravel(self, turn)) {
        case 0:
            break;
        case 1:
            enemyMoveTurn(self, angle);
            break;
        case 2:
            enemyMovePickSide(self, bodyPos, startRot);
            break;
        }
        if (self->m_work.m_pathIdx == self->m_work.m_pathNum - 1) {
            gamGetBodyPos(self->m_oid, pos);
            if (isNearXZ(bodyPos, self->m_work.m_targetPos, self->m_stopDist) != 0) {
                self->get_dest_and_start_rot(pos, destRot, startRot);
                float absangle = ABS_F(wrap_angle(destRot - startRot));
                if (absangle < self->m_stopAngle) {
                    *self->m_work.m_donePtr = 1;
                    return;
                }
            }
            *self->m_work.m_donePtr = 0;
        }
    }
}

extern "C" void enemyMoveMakePath(TskEnemyMove *self)
{
    float prev[4];
    float next[4];
    SctCell *hits[4];
    int count;
    float angle;

    self->m_work.m_pathIdx = 0;
    if (self->m_work.m_cellPath.m_num == 1) {
        self->m_work.m_pathNum = 1;
        self->m_work.m_pathPts[0][0] = self->m_work.m_targetPos[0];
        self->m_work.m_pathPts[0][1] = self->m_work.m_targetPos[1];
        self->m_work.m_pathPts[0][2] = self->m_work.m_targetPos[2];
        return;
    }
    next[1] = 0.0f;
    prev[0] = g_enemyMoveStartPos[0];
    prev[1] = g_enemyMoveStartPos[1];
    prev[2] = g_enemyMoveStartPos[2];
    for (int i = 0; i < self->m_work.m_cellPath.m_num - 1; i++) {
        if (i + 1 == self->m_work.m_cellPath.m_num - 1) {
            next[0] = self->m_work.m_targetPos[0];
            next[1] = self->m_work.m_targetPos[1];
            next[2] = self->m_work.m_targetPos[2];
        } else {
            SctCell *cell = self->m_work.m_cellPath.m_cells[i + 1];
            next[0] = cell->m_center[0];
            next[1] = cell->m_center[1];
            next[2] = cell->m_center[2];
        }
        float yaw = atan2f(next[0] - prev[0], next[2] - prev[2]);
        if (i == 0) {
            count = 0;
        } else {
            sctMapFindCells(g_magSystem.m_scene.getSctMap(), self->m_work.m_targetPos, hits, 0, 40.0f, 0.0f);
            if (hits[1] != 0) {
                if (ABS_F(wrap_angle(yaw - angle)) < 3.14159265358979323846 / 4.0) {
                    count--;
                }
            }
        }
        self->m_work.m_pathPts[count][0] = next[0];
        self->m_work.m_pathPts[count][1] = next[1];
        self->m_work.m_pathPts[count][2] = next[2];
        count++;
        angle = yaw;
        prev[0] = next[0];
        prev[1] = next[1];
        prev[2] = next[2];
    }
    self->m_work.m_pathNum = count;
}

extern "C" unsigned int enemyMovePickWalk(TskEnemyMove *self, float *bodyPos)
{
    float startRot;
    float destRot;
    int near = 0;

    self->get_dest_and_start_rot(g_enemyMoveStartPos, destRot, startRot);
    float diff = destRot - startRot;
    if (diff < -3.14159265358979323846) {
        diff += 2.0 * 3.14159265358979323846;
    }
    if (diff > 3.14159265358979323846) {
        diff -= 2.0 * 3.14159265358979323846;
    }
    float absDiff = (diff < 0.0f) ? -diff : diff;
    if (absDiff > 3.14159265358979323846 / 4.0) {
        enemyMoveTurn(self, diff);
        return 2;
    }
    if (self->m_work.m_pathIdx == self->m_work.m_pathNum - 1) {
        float deltaX = self->m_work.m_targetPos[0] - bodyPos[0];
        float deltaZ = self->m_work.m_targetPos[2] - bodyPos[2];
        float nearDist = self->m_nearDist;
        if (deltaX * deltaX + deltaZ * deltaZ < nearDist * nearDist) {
            self->m_work.m_walkSpeed = self->m_work.m_nearSpeed;
            near = 1;
        } else {
            self->m_work.m_walkSpeed = self->m_work.m_farSpeed;
        }
    }
    self->m_work.m_pathCount = near;
    int flag;
    int mot;
    unsigned int nextState;
    if (self->m_moveKind == 0) {
        flag = 0x41;
        if (self->m_work.m_useAltMtn != 0) {
            mot = 0xB;
        } else {
            mot = (near != 0) ? 7 : self->m_work.m_walkMtn;
        }
        nextState = 0;
    } else {
        if (self->m_work.m_altWalk != 0) {
            flag = 0x40;
            mot = (near != 0) ? 0xB : 0xA;
            self->m_work.m_unk6C = 1;
            self->m_work.m_unk60 = 0x40;
            nextState = 3;
        } else {
            flag = 0x41;
            mot = (near != 0) ? 7 : self->m_work.m_walkMtn;
            nextState = 0;
        }
    }
    if (self->m_work.m_curMtn != mot) {
        self->m_actor->changeMotion(mot, flag, self->m_work.m_mtnSpeed, -1, -1);
        self->m_work.m_curMtn = mot;
    } else {
        nextState = 0;
    }
    return nextState;
}

extern "C" int enemyMoveLookAhead(TskEnemyMove *self, float *bodyPos, float, float)
{
  float rayBody[4];
  float rayStart[4];
  float yaw;
  float dist = 70.0f;
  yaw = self->m_actor->getCurRotY();
  rayBody[1] = (rayStart[1] = bodyPos[1]);
  rayBody[0] = bodyPos[0] + (sinf(yaw) * dist);
  rayBody[2] = bodyPos[2] + (cosf(yaw) * dist);
  rayStart[0] = g_enemyMoveStartPos[0] + (sinf(yaw) * dist);
  rayStart[2] = g_enemyMoveStartPos[2] + (cosf(yaw) * dist);
  if (enemyMoveIsBlocked(self, rayBody, rayStart, self->m_work.m_targetOid) != 0)
  {
    enemyMovePickSide(self, bodyPos, yaw);
    return 1;
  }
  dist = 30.0f;
  rayBody[0] = bodyPos[0] + (sinf(yaw) * dist);
  rayBody[2] = bodyPos[2] + (cosf(yaw) * dist);
  rayStart[0] = g_enemyMoveStartPos[0] + (sinf(yaw) * dist);
  rayStart[2] = g_enemyMoveStartPos[2] + (cosf(yaw) * dist);
  if (enemyMoveIsBlocked(self, rayBody, rayStart, self->m_work.m_targetOid) != 0)
  {
    enemyMovePickSide(self, bodyPos, yaw);
 do { } while (0);
    return 1;
  }
  return 0;
}

extern "C" int enemyMoveCheckAhead(TskEnemyMove *self, float *bodyPos)
{
    float rayBody[4];
    float rayStart[4];
    float yaw;
    int blocked;

    rayBody[1] = rayStart[1] = bodyPos[1];
    yaw = self->m_actor->getCurRotY();
    rayBody[0] = bodyPos[0] + sinf(yaw) * self->m_work.m_walkSpeed;
    rayBody[2] = bodyPos[2] + cosf(yaw) * self->m_work.m_walkSpeed;
    rayStart[0] = g_enemyMoveStartPos[0] + sinf(yaw) * self->m_work.m_walkSpeed;
    rayStart[2] = g_enemyMoveStartPos[2] + cosf(yaw) * self->m_work.m_walkSpeed;
    blocked = enemyMoveIsBlocked(self, rayBody, rayStart, self->m_work.m_targetOid);
    if (blocked != 0) {
        enemyMovePickSide(self, bodyPos, yaw);
        blocked = 1;
    }
    return blocked;
}

extern "C" int enemyMovePlayBump(TskEnemyMove *self, float *bodyPos)
{
    float pos[4];
    int info[8];
    float yaw;
    int mot;

    if (gamFindHit(&g_gamMan, bodyPos, self->m_oid, 0, 0, info) != 0) {
        gamGetBodyPos(info[4], pos);
        yaw = atan2f(pos[0] - bodyPos[0], pos[2] - bodyPos[2]) - self->m_actor->getCurRotY();
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        mot = (yaw > 0.0f) ? 0x10 : 0x11;
        self->m_actor->changeMotion(mot, 0, self->m_work.m_mtnSpeed, -1, -1);
        self->m_work.m_curMtn = mot;
        self->m_work.m_moveState = 1;
        return 1;
    }
    return 0;
}

extern "C" int enemyMoveTravel(TskEnemyMove *self, float angle)
{
    DogVector delta;
    DogVector rot;
    DogVector pos;
    float auxVal;
    SctCell *ground[4];
    float auxRotY;
    DogVector *posPtr = &pos;
    DogActor *actor0 = self->m_actor;
    auxRotY = 0.0f;
    auxVal = auxRotY;
    float yaw = actor0->getCurRotY();
    if (self->m_actor->getBlendStep() < 0) {
        float frame = self->m_actor->getMotionFrame();
        if (frame >= auxRotY) {
            DogActor *actor = self->m_actor;
            actor->getAuxMove(2.0f * frame, 2.0f * (frame + actor->m_motion_now.m_main.m_speed / 0.016666694f), delta, &auxVal, &rot);
            auxRotY = rot.m_y;
        }
        delta.m_w = 1.0f;
        vecTurnY(&delta.m_x, self->m_actor->m_base_rot.m_y);
        DogActor *actor = self->m_actor;
        SctMap *world = g_magSystem.m_scene.getSctMap();
        posPtr->m_x = actor->m_pos.m_x + delta.m_x;
        pos.m_y = actor->m_pos.m_y + delta.m_y;
        pos.m_z = actor->m_pos.m_z + delta.m_z;
        sctMapFindCells(world, g_enemyMoveStartPos, ground, 0, 40.0f, 0.0f);
        if (ground[self->m_sectaId] != 0) {
            sctMapFindCells(world, &posPtr->m_x, self->m_hitTbl, 0, 40.0f, 0.0f);
            if (self->m_hitTbl[self->m_sectaId] == 0) {
                return 1;
            }
        }
        if (gamFindHit(&g_gamMan, &posPtr->m_x, self->m_oid, 0, 0, 0) != 0) {
            return 2;
        }
        float diff = yaw - angle;
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        self->m_actor->moveByAndTurn(delta, auxRotY, diff);
    }
    return 0;
}

extern "C" int enemyMoveTravelAround(TskEnemyMove *self)
{
    DogVector delta;
    DogVector rot;
    DogVector pos;
    float auxVal;
    int hit[8];
    SctCell *ground[4];
    float auxRotY;
    DogVector *posPtr = &pos;
    DogActor *actor0 = self->m_actor;
    auxRotY = 0.0f;
    auxVal = auxRotY;
    float yaw = actor0->getCurRotY();
    if (self->m_actor->getBlendStep() < 0) {
        float frame = self->m_actor->getMotionFrame();
        if (frame >= auxRotY) {
            DogActor *actor = self->m_actor;
            actor->getAuxMove(2.0f * frame, 2.0f * (frame + actor->m_motion_now.m_main.m_speed / 0.016666694f), delta, &auxVal, &rot);
            auxRotY = rot.m_y;
        }
        delta.m_w = 1.0f;
        vecTurnY(&delta.m_x, self->m_actor->m_base_rot.m_y);
        DogActor *actor = self->m_actor;
        SctMap *world = g_magSystem.m_scene.getSctMap();
        posPtr->m_x = actor->m_pos.m_x + delta.m_x;
        pos.m_y = actor->m_pos.m_y + delta.m_y;
        pos.m_z = actor->m_pos.m_z + delta.m_z;
        sctMapFindCells(world, g_enemyMoveStartPos, ground, 0, 40.0f, 0.0f);
        if (ground[self->m_sectaId] != 0) {
            sctMapFindCells(world, &posPtr->m_x, self->m_hitTbl, 0, 40.0f, 0.0f);
            if (self->m_hitTbl[self->m_sectaId] == 0) {
                return 1;
            }
        }
        if (gamFindHit(&g_gamMan, &posPtr->m_x, self->m_oid, 0, 0, hit) != 0 &&
            (((unsigned int)hit[4] >> 23) & 31) != 2) {
            return 2;
        }
        self->m_actor->moveByAndTurn(delta, auxRotY, yaw);
    }
    return 0;
}

extern "C" void enemyMoveTurn(TskEnemyMove *self, float fparg0)
{
    int turnMtn;
    int useAltMtn = self->m_work.m_useAltMtn;
    int f5C = self->m_work.m_curMtn;

    if (fparg0 > 0.0f) {
        turnMtn = (useAltMtn != 0) ? 0xF : 9;
        self->m_turnDir = 0;
    } else {
        turnMtn = (useAltMtn != 0) ? 0xE : 8;
        self->m_turnDir = 1;
    }
    if (f5C != turnMtn) {
        self->m_actor->changeMotion(turnMtn, 1, self->m_work.m_mtnSpeed, -1, -1);
        self->m_work.m_curMtn = turnMtn;
    }
    self->m_work.m_moveState = 2;
}

extern "C" void enemyMovePickSide(TskEnemyMove *self, float *bodyPos, float facing)
{
    float start[4];
    float end[4];
    int motion;
    float angle;

    start[1] = end[1] = bodyPos[1];
    if (utlRandRange(0, 99) < 50) {
        angle = wrap_angle(facing - self->m_sideAngle);
        start[0] = bodyPos[0] + sinf(angle) * self->m_sideDist;
        start[2] = bodyPos[2] + cosf(angle) * self->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * self->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * self->m_sideDist;
        if (enemyMoveIsBlocked(self, start, end, self->m_work.m_targetOid) == 0) {
            goto left;
        }
        angle = wrap_angle(facing + self->m_sideAngle);
        start[0] = bodyPos[0] + sinf(angle) * self->m_sideDist;
        start[2] = bodyPos[2] + cosf(angle) * self->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * self->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * self->m_sideDist;
        if (enemyMoveIsBlocked(self, start, end, self->m_work.m_targetOid) == 0) {
            goto right;
        }
        self->m_work.m_moveState = 0;
        self->m_repathTimer = 0;
        return;
    } else {
        angle = wrap_angle(facing + self->m_sideAngle);
        start[0] = bodyPos[0] + sinf(angle) * self->m_sideDist;
        start[2] = bodyPos[2] + cosf(angle) * self->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * self->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * self->m_sideDist;
        if (enemyMoveIsBlocked(self, start, end, self->m_work.m_targetOid) == 0) {
            goto right;
        }
        angle = wrap_angle(facing - self->m_sideAngle);
        start[0] = bodyPos[0] + sinf(angle) * self->m_sideDist;
        start[2] = bodyPos[2] + cosf(angle) * self->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * self->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * self->m_sideDist;
        if (enemyMoveIsBlocked(self, start, end, self->m_work.m_targetOid) == 0) {
            goto left;
        }
        self->m_work.m_moveState = 0;
        self->m_repathTimer = 0;
        return;
    }
left:
    motion = 0x10;
    goto play;
right:
    motion = 0x11;
play:
    self->m_actor->changeMotion(motion, 0, self->m_work.m_mtnSpeed, -1, -1);
    self->m_work.m_curMtn = motion;
    self->m_work.m_moveState = 1;
}

extern "C" int enemyMoveIsBlocked(TskEnemyMove *self, float *bodyPos, float *probePos, int ignoreOid)
{
    sctMapFindCells(g_magSystem.m_scene.getSctMap(), probePos, self->m_hitTbl, 0, 40.0f, 0.0f);
    if (self->m_hitTbl[self->m_sectaId] == 0) {
        return 1;
    }
    return gamFindHit(&g_gamMan, bodyPos, self->m_oid, ignoreOid, 0, 0) != 0;
}

void TskEnemyMove::pause(bool paused)
{
    DogActor *actor;

    if (m_active != 0) {
        actor = m_actor;
        if (paused) {
            if (actor != 0) {
                actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
            }
        } else if (actor != 0) {
            actor->m_motion_now.m_main.m_speed = m_work.m_mtnSpeed;
        }
    }
}

void TskEnemyMove::stop()
{
    m_active = 0;
    sndSeStop(&g_sndMan, m_sndHandle);
    m_sndHandle = -1;
    emyManSetSlotVal(&g_emyManager, m_oid, 0);
}

void TskEnemyMove::suspend()
{
    DogActor *actor;

    m_paused = 1;
    sndSeStop(&g_sndMan, m_sndHandle);
    if (m_active == 0) {
        return;
    }
    actor = m_actor;
    if (actor != 0) {
        actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
    }
}

void TskEnemyMove::resume()
{
    DogActor *actor;

    m_paused = 0;
    if (m_active != 0) {
        actor = m_actor;
        if (actor != 0) {
            actor->m_motion_now.m_main.m_speed = m_work.m_mtnSpeed;
        }
    }
}

extern "C" void enemyMoveTickVoice(TskEnemyMove *self, float *bodyPos)
{
    if (self->m_sndHandle >= 0) {
        int sndState = sndSeGetState(&g_sndMan, self->m_sndHandle);
        if (sndState != -1) {
            return;
        }
        self->m_sndHandle = sndState;
        emyManSetSlotVal(&g_emyManager, self->m_oid, 0);
    }
    if (--self->m_sndTimer > 0) {
        return;
    }
    if (isNearXZ(bodyPos, self->m_work.m_targetPos, 60.0f) != 0) {
        return;
    }
    self->m_sndTimer = utlRandRange(0x1E, 0x50);
    if (emyManCountSlotVal(&g_emyManager) >= 4) {
        return;
    }
    switch (self->m_sndType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        self->m_sndHandle = emyPlaySound(self->m_oid, 0xC);
        break;
    case 6:
        self->m_sndHandle = emyPlaySound(self->m_oid, g_emyMoveStdSndIds[utlRandRange(0, 0xF)]);
        break;
    case 10:
        self->m_sndHandle = emyPlaySound(self->m_oid, g_emyMoveAltSndIds[utlRandRange(0, 3)]);
        break;
    }
    emyManSetSlotVal(&g_emyManager, self->m_oid, 1);
}

extern "C" void enemyMoveGetTargetPos(TskEnemyMove *self, unsigned int targetOid, float *outPos)
{
    float pos[4];
    unsigned int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
    if (targetOid != pcOid) {
        gamGetBodyPos(targetOid, outPos);
        return;
    }
    gamGetPos(&g_gamMan, targetOid, outPos);
    {
        float mtx[4][4];
        const char *nodeName = "Bip01 Spine1";
        DogActor *actor = &g_magSystem.m_scene.m_actor[gamGetChrID(&g_gamMan, targetOid)];
        actor->vfunc17(mtx, actor->getNodeIndexByName(nodeName));
        pos[0] = mtx[3][0];
        pos[1] = mtx[3][1];
        pos[2] = mtx[3][2];
        outPos[0] = pos[0];
        outPos[2] = pos[2];
    }
    gamGetBodyPos(self->m_oid, pos);
    float deltaX = outPos[0] - pos[0];
    float deltaZ = outPos[2] - pos[2];
    float dist = sqrtf(deltaX * deltaX + deltaZ * deltaZ) / self->m_work.m_walkSpeed;
    if (dist > 250.0f) {
        dist = 250.0f;
    }
    float speed;
    switch (g_magSystem.getPcState()) {
    case 6:
        speed = 2.575f;
        if (g_magSystem.getPcHealthStat() == 0) {
            speed = 26.0f / 7.0f;
        }
        break;
    case 7:
        speed = 2.575f;
        if (g_magSystem.getPcHealthStat() == 0) {
            speed = 90.0f / 13.0f;
        }
        break;
    case 8:
        speed = 2.5f;
        break;
    default:
        speed = 0.0f;
        break;
    }
    float lead = speed * dist;
    float yaw = self->m_actor->getCurRotY();
    {
        float target[4];
        SctCell *hits[4];
        target[0] = outPos[0] + sinf(yaw) * lead;
        target[1] = outPos[1];
        target[2] = outPos[2] + cosf(yaw) * lead;
        sctMapFindCells(g_magSystem.m_scene.getSctMap(), target, hits, 0, 40.0f, 0.0f);
        if (hits[self->m_sectaId] != 0) {
            outPos[0] = target[0];
            outPos[1] = target[1];
            outPos[2] = target[2];
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskEnemyMove", D_002FF5B0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskEnemyMove", g_emyMoveStdSndIds);

INCLUDE_RODATA("asm/nonmatchings/unk/TskEnemyMove", g_emyMoveAltSndIds);
