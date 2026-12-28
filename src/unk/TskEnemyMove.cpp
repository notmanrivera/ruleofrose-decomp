#include "include_asm.h"
#include "unk/TskEnemyMove.h"

extern int g_emyMoveStdSndIds[];
extern int g_emyMoveAltSndIds[];

void TskEnemyMove::init()
{
}

void TskEnemyMove::term()
{
    int h = m_sndHandle;
    if (h >= 0) {
        sndSeStop(&g_sndMan, h);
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

extern "C" void enemyMoveInit(TskEnemyMove *arg0, TskEnemyMoveParam *arg1)
{
    float var_f2;
    int *temp_v0_2;
    unsigned int temp_a1;
    int temp_a1_2;
    int temp_v0;

    arg0->m_active = 1;
    arg0->m_paused = 0;
    temp_a1 = arg1->m_oid;
    arg0->m_oid = temp_a1;
    temp_v0 = g_gamMan.getACHRstat(temp_a1)->m_chrID;
    arg0->m_work.m_moveState = 0;
    arg0->m_chrID = temp_v0;
    arg0->m_actor = &D_006FE6A0[temp_v0];
    temp_v0_2 = arg1->m_donePtr;
    arg0->m_work.m_donePtr = temp_v0_2;
    *temp_v0_2 = 0;
    arg0->m_work.m_initMove = 1;
    arg0->m_work.m_targetOid = arg1->m_targetOid;
    arg0->m_work.m_destX = arg1->m_destX;
    arg0->m_work.m_destY = arg1->m_destY;
    arg0->m_work.m_destZ = arg1->m_destZ;
    arg0->m_work.m_unk48 = arg1->m_unk38;
    arg0->m_moveKind = arg1->m_moveKind;
    arg0->m_work.m_mtnSpeed = arg1->m_speedScale * 0.016666694078594446f;
    arg0->m_work.m_farSpeed = arg1->m_walkSpeed * arg1->m_speedScale;
    arg0->m_work.m_nearSpeed = arg1->m_nearSpeed * arg1->m_speedScale;
    arg0->m_sideDist = arg1->m_sideDist;
    arg0->m_sideAngle = arg1->m_sideAngle;
    arg0->m_work.m_walkSpeed = arg1->m_walkSpeed;
    arg0->m_work.m_unk60 = 0x40;
    arg0->m_work.m_curMtn = 0;
    arg0->m_work.m_walkMtn = arg1->m_moveMode + 3;
    arg0->m_work.m_altWalk = 0;
    arg0->m_work.m_unk6C = 0;
    arg0->m_work.m_useAltMtn = arg1->m_useAltMtn;
    arg0->m_work.m_pathCount = 0;
    arg0->m_stopAngle = arg1->m_stopAngle;
    arg0->m_selfRadius = gamGetRadius2(&g_gamMan, arg0->m_oid, 0);
    temp_a1_2 = arg0->m_work.m_targetOid;
    if (temp_a1_2 != 0) {
        var_f2 = gamGetRadius(&g_gamMan, temp_a1_2, 0);
    } else {
        var_f2 = 0.0f;
    }
    arg0->m_stopDist = var_f2;
    arg0->m_stopDist = var_f2 + (arg0->m_selfRadius + arg1->m_stopMargin);
    arg0->m_sectaId = emyManGetSectaNo(&g_emyManager, arg0->m_oid);
    arg0->m_pausePeriod = arg1->m_pausePeriod;
    arg0->m_repathPeriod = arg1->m_repathPeriod;
    arg0->m_actPeriod = arg1->m_actPeriod;
    arg0->m_actMtn = arg1->m_actMtn;
    arg0->m_nearDist = arg1->m_nearDist;
    arg0->m_sndTimer = utlRandRange(0xF, 0x1E);
    arg0->m_sndHandle = -1;
    arg0->m_sndType = arg1->m_sndType;
}

int TskEnemyMove::exec(int, int, void *)
{
    struct { float v[4]; } stack;
    DogActor *temp_v1;

    if (m_paused != 0) {
        return 0;
    }
    if (m_active == 0) {
        return 0;
    }
    temp_v1 = m_actor;
    g_enemyMoveStartPos[0] = temp_v1->m_pos.m_x;
    g_enemyMoveStartPos[1] = temp_v1->m_pos.m_y;
    g_enemyMoveStartPos[2] = temp_v1->m_pos.m_z;
    gamGetBodyPos(m_oid, stack.v);
    if (enemyMoveStart(this, stack.v) != 0) {
        enemyMoveStep(this, stack.v);
    }
    enemyMoveTickVoice(this, stack.v);
    return 0;
}

extern "C" int enemyMoveStart(TskEnemyMove *arg0, float *arg1)
{
    SctPathReq req;
    SctCell *startCells[4];
    SctCell *endCells[4];
    SctMap *sctMap;

    switch (enemyMovePickEvent(arg0)) {
    case 0:
        return 1;
    case 1:
    case 2: {
        float *cur = g_enemyMoveStartPos;
        req.m_index = 1;
        sctMapFindCells(D_006FBD80.getSctMap(), cur, startCells, 0, 40.0f, 30.0f);
        req.m_startCells = startCells;
        if (arg0->m_work.m_targetOid != 0) {
            if (gamExists(&g_gamMan, arg0->m_work.m_targetOid) == 0) {
                *arg0->m_work.m_donePtr = 2;
                arg0->m_work.m_targetPos[0] = arg0->m_work.m_targetPos[1] = arg0->m_work.m_targetPos[2] = 0.0f;
                return 0;
            }
            enemyMoveGetTargetPos(arg0, arg0->m_work.m_targetOid, arg0->m_work.m_targetPos);
        } else {
            arg0->m_work.m_targetPos[0] = arg0->m_work.m_destX;
            arg0->m_work.m_targetPos[1] = arg0->m_work.m_destY;
            arg0->m_work.m_targetPos[2] = arg0->m_work.m_destZ;
        }
        sctMap = D_006FBD80.getSctMap();
        sctMapFindCells(sctMap, arg0->m_work.m_targetPos, endCells, 0, 40.0f, 80.0f);
        req.m_endCells = endCells;
        req.m_outPath = &arg0->m_work.m_cellPath;
        if (sctLayerSearchPath(&sctMap->m_layers[req.m_index], &req) != 0 && arg0->m_work.m_cellPath.m_num > 0) {
            enemyMoveMakePath(arg0);
            arg0->m_work.m_moveState = enemyMovePickWalk(arg0, arg1);
            return 1;
        } else {
            arg0->m_work.m_altWalk = 0;
            arg0->m_actor->changeMotion((arg0->m_work.m_useAltMtn == 0) ? 2 : 0xA, 0, arg0->m_work.m_mtnSpeed, -1, -1);
            arg0->m_work.m_curMtn = 0;
            arg0->m_work.m_moveState = 1;
            return 0;
        }
        break;
    }
    case 4:
        arg0->m_work.m_altWalk = 0;
        arg0->m_actor->changeMotion((arg0->m_work.m_useAltMtn == 0) ? 2 : 0xA, 0, arg0->m_work.m_mtnSpeed, -1, -1);
        arg0->m_work.m_curMtn = 0;
        arg0->m_work.m_moveState = 1;
        break;
    case 3:
        arg0->m_actor->changeMotion(arg0->m_actMtn, 0, arg0->m_work.m_mtnSpeed, -1, -1);
        arg0->m_work.m_curMtn = 0;
        arg0->m_work.m_moveState = 1;
        break;
    }
    return 1;
}

extern "C" int enemyMovePickEvent(TskEnemyMove *arg0)
{
    int r = 0;

    if (arg0->m_work.m_moveState != 0) {
        return 0;
    }
    if (arg0->m_work.m_initMove != 0) {
        arg0->m_work.m_initMove = 0;
        r = 1;
    } else {
        if (arg0->m_pausePeriod != 0 && arg0->m_work.m_pathCount == 0) {
            if (--arg0->m_pauseTimer < 0) {
                arg0->m_pauseTimer = arg0->set_random(arg0->m_pausePeriod);
                r = 4;
            }
        }
        if (arg0->m_actMtn != 0) {
            if (--arg0->m_actTimer < 0) {
                arg0->m_actTimer = arg0->set_random(arg0->m_actPeriod);
                r = 3;
            }
        }
        if (arg0->m_repathPeriod != 0) {
            if (--arg0->m_repathTimer < 0) {
                arg0->m_repathTimer = arg0->set_random(arg0->m_repathPeriod);
                r = 2;
            }
        }
    }
    return r;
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

extern "C" void enemyMoveStep(TskEnemyMove *arg0, float *arg1)
{
    float destRot;
    float startRot;

    switch (arg0->m_work.m_moveState) {
    case 0:
        if (enemyMoveNextPoint(arg0, arg1) != 0) {
            enemyMoveWalk(arg0, arg1);
        }
        break;
    case 1:
        if (D_006FE6A0[arg0->m_chrID].isMotionRunning() == 0) {
            if (enemyMovePlayBump(arg0, arg1) == 0) {
                arg0->m_work.m_moveState = enemyMovePickWalk(arg0, arg1);
            }
        } else {
            enemyMoveTravelAround(arg0);
        }
        break;
    case 2: {
        arg0->get_dest_and_start_rot(g_enemyMoveStartPos, destRot, startRot);
        float angle = wrap_angle(destRot - startRot);
        if (angle > 0.0f) {
            if (arg0->m_turnDir != 0) {
                arg0->m_work.m_moveState = 0;
                arg0->m_repathTimer = 0;
                break;
            }
        } else {
            if (arg0->m_turnDir == 0) {
                arg0->m_work.m_moveState = 0;
                arg0->m_repathTimer = 0;
                break;
            }
        }
        if (D_006FE6A0[arg0->m_chrID].isMotionRunning() == 0) {
            enemyMoveTurn(arg0, angle);
        }
        float mag = angle;
        if (mag < 0.0f) {
            mag = -mag;
        }
        if (arg0->m_work.m_pathIdx < arg0->m_work.m_pathNum - 1) {
            if (mag < 3.14159265358979323846 / 6.0) {
                arg0->get_dest_and_start_rot(arg1, destRot, startRot);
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
                if (enemyMoveCheckAhead(arg0, arg1) == 0) {
                    arg0->m_work.m_moveState = enemyMovePickWalk(arg0, arg1);
                }
            }
        } else {
            if (mag < arg0->m_stopAngle) {
                if (isNearXZ(arg1, arg0->m_work.m_targetPos, arg0->m_stopDist) != 0) {
                    *arg0->m_work.m_donePtr = 1;
                } else {
                    *arg0->m_work.m_donePtr = 0;
                    arg0->get_dest_and_start_rot(arg1, destRot, startRot);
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
                    if (enemyMoveCheckAhead(arg0, arg1) == 0) {
                        arg0->m_work.m_moveState = enemyMovePickWalk(arg0, arg1);
                    }
                }
            }
        }
        break;
    }
    case 3:
        if (arg0->m_actor->isBlending() == 0) {
            if (arg0->m_work.m_altWalk != 0) {
                arg0->m_work.m_moveState = 4;
            } else {
                arg0->m_work.m_moveState = 0;
            }
        }
        break;
    case 4:
        if (D_006FE6A0[arg0->m_chrID].isMotionRunning() == 0) {
            int mot = (arg0->m_work.m_pathCount != 0) ? 7 : arg0->m_work.m_walkMtn;
            arg0->m_actor->changeMotion(mot, 0x41, arg0->m_work.m_mtnSpeed, -1, -1);
            arg0->m_work.m_curMtn = mot;
            arg0->m_work.m_altWalk = 0;
            arg0->m_work.m_moveState = 3;
            arg0->m_work.m_unk60 = 0x41;
            return;
        }
        enemyMoveTravelAround(arg0);
        break;
    case 5:
        break;
    }
}

extern "C" int enemyMoveNextPoint(TskEnemyMove *arg0, float *arg1)
{
    float destRot;
    float startRot;

    if (arg0->m_work.m_pathIdx < arg0->m_work.m_pathNum - 1) {
        if (isNearXZ(arg1, arg0->m_work.m_pathPts[arg0->m_work.m_pathIdx], 2.0f * arg0->m_selfRadius) != 0) {
            arg0->m_work.m_pathIdx++;
        }
        if (arg0->m_work.m_pathIdx < arg0->m_work.m_pathNum - 1) {
            goto ret1;
        }
    }
    if (isNearXZ(arg1, arg0->m_work.m_targetPos, arg0->m_stopDist) != 0) {
        arg0->get_dest_and_start_rot(arg1, destRot, startRot);
        float absangle = ABS_F(wrap_angle(destRot - startRot));
        if (absangle > arg0->m_stopAngle) {
            enemyMoveTurn(arg0, wrap_angle(destRot - startRot));
            return 0;
        }
    }
    if (arg0->m_work.m_targetOid != 0) {
        enemyMoveGetTargetPos(arg0, arg0->m_work.m_targetOid, arg0->m_work.m_targetPos);
        arg0->m_work.m_pathPts[arg0->m_work.m_pathIdx][0] = arg0->m_work.m_targetPos[0];
        arg0->m_work.m_pathPts[arg0->m_work.m_pathIdx][1] = arg0->m_work.m_targetPos[1];
        arg0->m_work.m_pathPts[arg0->m_work.m_pathIdx][2] = arg0->m_work.m_targetPos[2];
    }
ret1:
    return 1;
}

extern "C" void enemyMoveWalk(TskEnemyMove *arg0, float *arg1)
{
    float destRot;
    float startRot;
    float pos[4];

    arg0->get_dest_and_start_rot(arg1, destRot, startRot);
    float angle = wrap_angle(destRot - startRot);
    float mag = (angle < 0.0f) ? -angle : angle;
    if (arg0->m_moveKind != 0 || enemyMoveLookAhead(arg0, arg1, angle, mag) == 0) {
        float turn;
        if (mag > 3.14159265358979323846 / 4.0) {
            arg0->m_work.m_pathCount = 0;
            turn = 0.0f;
        } else {
            float dx = arg0->m_work.m_pathPts[arg0->m_work.m_pathIdx][0] - g_enemyMoveStartPos[0];
            float dz = arg0->m_work.m_pathPts[arg0->m_work.m_pathIdx][2] - g_enemyMoveStartPos[2];
            float dist = sqrtf(dx * dx + dz * dz);
            turn = mag / (dist / arg0->m_work.m_walkSpeed);
            if (turn > arg0->m_stopAngle) {
                turn = arg0->m_stopAngle;
            }
            if (angle > 0.0f) {
                turn = -turn;
            }
        }
        switch (enemyMoveTravel(arg0, turn)) {
        case 0:
            break;
        case 1:
            enemyMoveTurn(arg0, angle);
            break;
        case 2:
            enemyMovePickSide(arg0, arg1, startRot);
            break;
        }
        if (arg0->m_work.m_pathIdx == arg0->m_work.m_pathNum - 1) {
            gamGetBodyPos(arg0->m_oid, pos);
            if (isNearXZ(arg1, arg0->m_work.m_targetPos, arg0->m_stopDist) != 0) {
                arg0->get_dest_and_start_rot(pos, destRot, startRot);
                float absangle = ABS_F(wrap_angle(destRot - startRot));
                if (absangle < arg0->m_stopAngle) {
                    *arg0->m_work.m_donePtr = 1;
                    return;
                }
            }
            *arg0->m_work.m_donePtr = 0;
        }
    }
}

extern "C" void enemyMoveMakePath(TskEnemyMove *arg0)
{
    float prev[4];
    float next[4];
    SctCell *hits[4];
    int count;
    float angle;

    arg0->m_work.m_pathIdx = 0;
    if (arg0->m_work.m_cellPath.m_num == 1) {
        arg0->m_work.m_pathNum = 1;
        arg0->m_work.m_pathPts[0][0] = arg0->m_work.m_targetPos[0];
        arg0->m_work.m_pathPts[0][1] = arg0->m_work.m_targetPos[1];
        arg0->m_work.m_pathPts[0][2] = arg0->m_work.m_targetPos[2];
        return;
    }
    next[1] = 0.0f;
    prev[0] = g_enemyMoveStartPos[0];
    prev[1] = g_enemyMoveStartPos[1];
    prev[2] = g_enemyMoveStartPos[2];
    for (int i = 0; i < arg0->m_work.m_cellPath.m_num - 1; i++) {
        if (i + 1 == arg0->m_work.m_cellPath.m_num - 1) {
            next[0] = arg0->m_work.m_targetPos[0];
            next[1] = arg0->m_work.m_targetPos[1];
            next[2] = arg0->m_work.m_targetPos[2];
        } else {
            SctCell *cell = arg0->m_work.m_cellPath.m_cells[i + 1];
            next[0] = cell->m_center[0];
            next[1] = cell->m_center[1];
            next[2] = cell->m_center[2];
        }
        float yaw = atan2f(next[0] - prev[0], next[2] - prev[2]);
        if (i == 0) {
            count = 0;
        } else {
            sctMapFindCells(D_006FBD80.getSctMap(), arg0->m_work.m_targetPos, hits, 0, 40.0f, 0.0f);
            if (hits[1] != 0) {
                if (ABS_F(wrap_angle(yaw - angle)) < 3.14159265358979323846 / 4.0) {
                    count--;
                }
            }
        }
        arg0->m_work.m_pathPts[count][0] = next[0];
        arg0->m_work.m_pathPts[count][1] = next[1];
        arg0->m_work.m_pathPts[count][2] = next[2];
        count++;
        angle = yaw;
        prev[0] = next[0];
        prev[1] = next[1];
        prev[2] = next[2];
    }
    arg0->m_work.m_pathNum = count;
}

extern "C" unsigned int enemyMovePickWalk(TskEnemyMove *arg0, float *arg1)
{
    float startRot;
    float destRot;
    int near = 0;

    arg0->get_dest_and_start_rot(g_enemyMoveStartPos, destRot, startRot);
    float diff = destRot - startRot;
    if (diff < -3.14159265358979323846) {
        diff += 2.0 * 3.14159265358979323846;
    }
    if (diff > 3.14159265358979323846) {
        diff -= 2.0 * 3.14159265358979323846;
    }
    float absDiff = (diff < 0.0f) ? -diff : diff;
    if (absDiff > 3.14159265358979323846 / 4.0) {
        enemyMoveTurn(arg0, diff);
        return 2;
    }
    if (arg0->m_work.m_pathIdx == arg0->m_work.m_pathNum - 1) {
        float dx = arg0->m_work.m_targetPos[0] - arg1[0];
        float dz = arg0->m_work.m_targetPos[2] - arg1[2];
        float r = arg0->m_nearDist;
        if (dx * dx + dz * dz < r * r) {
            arg0->m_work.m_walkSpeed = arg0->m_work.m_nearSpeed;
            near = 1;
        } else {
            arg0->m_work.m_walkSpeed = arg0->m_work.m_farSpeed;
        }
    }
    arg0->m_work.m_pathCount = near;
    int flag;
    int mot;
    unsigned int ret;
    if (arg0->m_moveKind == 0) {
        flag = 0x41;
        if (arg0->m_work.m_useAltMtn != 0) {
            mot = 0xB;
        } else {
            mot = (near != 0) ? 7 : arg0->m_work.m_walkMtn;
        }
        ret = 0;
    } else {
        if (arg0->m_work.m_altWalk != 0) {
            flag = 0x40;
            mot = (near != 0) ? 0xB : 0xA;
            arg0->m_work.m_unk6C = 1;
            arg0->m_work.m_unk60 = 0x40;
            ret = 3;
        } else {
            flag = 0x41;
            mot = (near != 0) ? 7 : arg0->m_work.m_walkMtn;
            ret = 0;
        }
    }
    if (arg0->m_work.m_curMtn != mot) {
        arg0->m_actor->changeMotion(mot, flag, arg0->m_work.m_mtnSpeed, -1, -1);
        arg0->m_work.m_curMtn = mot;
    } else {
        ret = 0;
    }
    return ret;
}

extern "C" int enemyMoveLookAhead(TskEnemyMove *arg0, float *arg1, float, float)
{
  float v1[4];
  float v2[4];
  float yaw;
  float dist = 70.0f;
  yaw = arg0->m_actor->getCurRotY();
  v1[1] = (v2[1] = arg1[1]);
  v1[0] = arg1[0] + (sinf(yaw) * dist);
  v1[2] = arg1[2] + (cosf(yaw) * dist);
  v2[0] = g_enemyMoveStartPos[0] + (sinf(yaw) * dist);
  v2[2] = g_enemyMoveStartPos[2] + (cosf(yaw) * dist);
  if (enemyMoveIsBlocked(arg0, v1, v2, arg0->m_work.m_targetOid) != 0)
  {
    enemyMovePickSide(arg0, arg1, yaw);
    return 1;
  }
  dist = 30.0f;
  v1[0] = arg1[0] + (sinf(yaw) * dist);
  v1[2] = arg1[2] + (cosf(yaw) * dist);
  v2[0] = g_enemyMoveStartPos[0] + (sinf(yaw) * dist);
  v2[2] = g_enemyMoveStartPos[2] + (cosf(yaw) * dist);
  if (enemyMoveIsBlocked(arg0, v1, v2, arg0->m_work.m_targetOid) != 0)
  {
    enemyMovePickSide(arg0, arg1, yaw);
 do { } while (0);
    return 1;
  }
  return 0;
}

extern "C" int enemyMoveCheckAhead(TskEnemyMove *arg0, float *arg1)
{
    float v1[4];
    float v2[4];
    float yaw;
    int var_v0;

    v1[1] = v2[1] = arg1[1];
    yaw = arg0->m_actor->getCurRotY();
    v1[0] = arg1[0] + sinf(yaw) * arg0->m_work.m_walkSpeed;
    v1[2] = arg1[2] + cosf(yaw) * arg0->m_work.m_walkSpeed;
    v2[0] = g_enemyMoveStartPos[0] + sinf(yaw) * arg0->m_work.m_walkSpeed;
    v2[2] = g_enemyMoveStartPos[2] + cosf(yaw) * arg0->m_work.m_walkSpeed;
    var_v0 = enemyMoveIsBlocked(arg0, v1, v2, arg0->m_work.m_targetOid);
    if (var_v0 != 0) {
        enemyMovePickSide(arg0, arg1, yaw);
        var_v0 = 1;
    }
    return var_v0;
}

extern "C" int enemyMovePlayBump(TskEnemyMove *arg0, float *arg1)
{
    float pos[4];
    int info[8];
    float yaw;
    int mot;

    if (gamFindHit(&g_gamMan, arg1, arg0->m_oid, 0, 0, info) != 0) {
        gamGetBodyPos(info[4], pos);
        yaw = atan2f(pos[0] - arg1[0], pos[2] - arg1[2]) - arg0->m_actor->getCurRotY();
        if (yaw < -3.14159265358979323846) {
            yaw += 2.0 * 3.14159265358979323846;
        }
        if (yaw > 3.14159265358979323846) {
            yaw -= 2.0 * 3.14159265358979323846;
        }
        mot = (yaw > 0.0f) ? 0x10 : 0x11;
        arg0->m_actor->changeMotion(mot, 0, arg0->m_work.m_mtnSpeed, -1, -1);
        arg0->m_work.m_curMtn = mot;
        arg0->m_work.m_moveState = 1;
        return 1;
    }
    return 0;
}

extern "C" int enemyMoveTravel(TskEnemyMove *arg0, float angle)
{
    DogVector delta;
    DogVector rot;
    DogVector pos;
    float value;
    SctCell *ground[4];
    float y;
    DogVector *p = &pos;
    DogActor *actor0 = arg0->m_actor;
    y = 0.0f;
    value = y;
    float yaw = actor0->getCurRotY();
    if (arg0->m_actor->getBlendStep() < 0) {
        float t = arg0->m_actor->getMotionFrame();
        if (t >= y) {
            DogActor *actor = arg0->m_actor;
            actor->getAuxMove(2.0f * t, 2.0f * (t + actor->m_motion_now.m_main.m_speed / 0.016666694f), delta, &value, &rot);
            y = rot.m_y;
        }
        delta.m_w = 1.0f;
        vecTurnY(&delta.m_x, arg0->m_actor->m_base_rot.m_y);
        DogActor *actor = arg0->m_actor;
        SctMap *world = D_006FBD80.getSctMap();
        p->m_x = actor->m_pos.m_x + delta.m_x;
        pos.m_y = actor->m_pos.m_y + delta.m_y;
        pos.m_z = actor->m_pos.m_z + delta.m_z;
        sctMapFindCells(world, g_enemyMoveStartPos, ground, 0, 40.0f, 0.0f);
        if (ground[arg0->m_sectaId] != 0) {
            sctMapFindCells(world, &p->m_x, arg0->m_hitTbl, 0, 40.0f, 0.0f);
            if (arg0->m_hitTbl[arg0->m_sectaId] == 0) {
                return 1;
            }
        }
        if (gamFindHit(&g_gamMan, &p->m_x, arg0->m_oid, 0, 0, 0) != 0) {
            return 2;
        }
        float diff = yaw - angle;
        if (diff < -3.14159265358979323846) {
            diff += 2.0 * 3.14159265358979323846;
        }
        if (diff > 3.14159265358979323846) {
            diff -= 2.0 * 3.14159265358979323846;
        }
        arg0->m_actor->moveByAndTurn(delta, y, diff);
    }
    return 0;
}

extern "C" int enemyMoveTravelAround(TskEnemyMove *arg0)
{
    DogVector delta;
    DogVector rot;
    DogVector pos;
    float value;
    int hit[8];
    SctCell *ground[4];
    float y;
    DogVector *p = &pos;
    DogActor *actor0 = arg0->m_actor;
    y = 0.0f;
    value = y;
    float yaw = actor0->getCurRotY();
    if (arg0->m_actor->getBlendStep() < 0) {
        float t = arg0->m_actor->getMotionFrame();
        if (t >= y) {
            DogActor *actor = arg0->m_actor;
            actor->getAuxMove(2.0f * t, 2.0f * (t + actor->m_motion_now.m_main.m_speed / 0.016666694f), delta, &value, &rot);
            y = rot.m_y;
        }
        delta.m_w = 1.0f;
        vecTurnY(&delta.m_x, arg0->m_actor->m_base_rot.m_y);
        DogActor *actor = arg0->m_actor;
        SctMap *world = D_006FBD80.getSctMap();
        p->m_x = actor->m_pos.m_x + delta.m_x;
        pos.m_y = actor->m_pos.m_y + delta.m_y;
        pos.m_z = actor->m_pos.m_z + delta.m_z;
        sctMapFindCells(world, g_enemyMoveStartPos, ground, 0, 40.0f, 0.0f);
        if (ground[arg0->m_sectaId] != 0) {
            sctMapFindCells(world, &p->m_x, arg0->m_hitTbl, 0, 40.0f, 0.0f);
            if (arg0->m_hitTbl[arg0->m_sectaId] == 0) {
                return 1;
            }
        }
        if (gamFindHit(&g_gamMan, &p->m_x, arg0->m_oid, 0, 0, hit) != 0 &&
            (((unsigned int)hit[4] >> 23) & 31) != 2) {
            return 2;
        }
        arg0->m_actor->moveByAndTurn(delta, y, yaw);
    }
    return 0;
}

extern "C" void enemyMoveTurn(TskEnemyMove *arg0, float fparg0)
{
    int temp_s1;
    int f70 = arg0->m_work.m_useAltMtn;
    int f5C = arg0->m_work.m_curMtn;

    if (fparg0 > 0.0f) {
        temp_s1 = (f70 != 0) ? 0xF : 9;
        arg0->m_turnDir = 0;
    } else {
        temp_s1 = (f70 != 0) ? 0xE : 8;
        arg0->m_turnDir = 1;
    }
    if (f5C != temp_s1) {
        arg0->m_actor->changeMotion(temp_s1, 1, arg0->m_work.m_mtnSpeed, -1, -1);
        arg0->m_work.m_curMtn = temp_s1;
    }
    arg0->m_work.m_moveState = 2;
}

extern "C" void enemyMovePickSide(TskEnemyMove *arg0, float *arg1, float facing)
{
    float start[4];
    float end[4];
    int motion;
    float angle;

    start[1] = end[1] = arg1[1];
    if (utlRandRange(0, 99) < 50) {
        angle = wrap_angle(facing - arg0->m_sideAngle);
        start[0] = arg1[0] + sinf(angle) * arg0->m_sideDist;
        start[2] = arg1[2] + cosf(angle) * arg0->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * arg0->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * arg0->m_sideDist;
        if (enemyMoveIsBlocked(arg0, start, end, arg0->m_work.m_targetOid) == 0) {
            goto left;
        }
        angle = wrap_angle(facing + arg0->m_sideAngle);
        start[0] = arg1[0] + sinf(angle) * arg0->m_sideDist;
        start[2] = arg1[2] + cosf(angle) * arg0->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * arg0->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * arg0->m_sideDist;
        if (enemyMoveIsBlocked(arg0, start, end, arg0->m_work.m_targetOid) == 0) {
            goto right;
        }
        arg0->m_work.m_moveState = 0;
        arg0->m_repathTimer = 0;
        return;
    } else {
        angle = wrap_angle(facing + arg0->m_sideAngle);
        start[0] = arg1[0] + sinf(angle) * arg0->m_sideDist;
        start[2] = arg1[2] + cosf(angle) * arg0->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * arg0->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * arg0->m_sideDist;
        if (enemyMoveIsBlocked(arg0, start, end, arg0->m_work.m_targetOid) == 0) {
            goto right;
        }
        angle = wrap_angle(facing - arg0->m_sideAngle);
        start[0] = arg1[0] + sinf(angle) * arg0->m_sideDist;
        start[2] = arg1[2] + cosf(angle) * arg0->m_sideDist;
        end[0] = g_enemyMoveStartPos[0] + sinf(angle) * arg0->m_sideDist;
        end[2] = g_enemyMoveStartPos[2] + cosf(angle) * arg0->m_sideDist;
        if (enemyMoveIsBlocked(arg0, start, end, arg0->m_work.m_targetOid) == 0) {
            goto left;
        }
        arg0->m_work.m_moveState = 0;
        arg0->m_repathTimer = 0;
        return;
    }
left:
    motion = 0x10;
    goto play;
right:
    motion = 0x11;
play:
    arg0->m_actor->changeMotion(motion, 0, arg0->m_work.m_mtnSpeed, -1, -1);
    arg0->m_work.m_curMtn = motion;
    arg0->m_work.m_moveState = 1;
}

extern "C" int enemyMoveIsBlocked(TskEnemyMove *arg0, float *arg1, float *arg2, int arg3)
{
    sctMapFindCells(D_006FBD80.getSctMap(), arg2, arg0->m_hitTbl, 0, 40.0f, 0.0f);
    if (arg0->m_hitTbl[arg0->m_sectaId] == 0) {
        return 1;
    }
    return gamFindHit(&g_gamMan, arg1, arg0->m_oid, arg3, 0, 0) != 0;
}

void TskEnemyMove::pause(bool paused)
{
    DogActor *temp_v0;

    if (m_active != 0) {
        temp_v0 = m_actor;
        if (paused) {
            if (temp_v0 != 0) {
                temp_v0->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
            }
        } else if (temp_v0 != 0) {
            temp_v0->m_motion_now.m_main.m_speed = m_work.m_mtnSpeed;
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
    DogActor *temp_a0;

    m_paused = 1;
    sndSeStop(&g_sndMan, m_sndHandle);
    if (m_active == 0) {
        return;
    }
    temp_a0 = m_actor;
    if (temp_a0 != 0) {
        temp_a0->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
    }
}

void TskEnemyMove::resume()
{
    DogActor *temp_v0;

    m_paused = 0;
    if (m_active != 0) {
        temp_v0 = m_actor;
        if (temp_v0 != 0) {
            temp_v0->m_motion_now.m_main.m_speed = m_work.m_mtnSpeed;
        }
    }
}

extern "C" void enemyMoveTickVoice(TskEnemyMove *arg0, float *arg1)
{
    if (arg0->m_sndHandle >= 0) {
        int r = sndSeGetState(&g_sndMan, arg0->m_sndHandle);
        if (r != -1) {
            return;
        }
        arg0->m_sndHandle = r;
        emyManSetSlotVal(&g_emyManager, arg0->m_oid, 0);
    }
    if (--arg0->m_sndTimer > 0) {
        return;
    }
    if (isNearXZ(arg1, arg0->m_work.m_targetPos, 60.0f) != 0) {
        return;
    }
    arg0->m_sndTimer = utlRandRange(0x1E, 0x50);
    if (emyManCountSlotVal(&g_emyManager) >= 4) {
        return;
    }
    switch (arg0->m_sndType) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        arg0->m_sndHandle = emyPlaySound(arg0->m_oid, 0xC);
        break;
    case 6:
        arg0->m_sndHandle = emyPlaySound(arg0->m_oid, g_emyMoveStdSndIds[utlRandRange(0, 0xF)]);
        break;
    case 10:
        arg0->m_sndHandle = emyPlaySound(arg0->m_oid, g_emyMoveAltSndIds[utlRandRange(0, 3)]);
        break;
    }
    emyManSetSlotVal(&g_emyManager, arg0->m_oid, 1);
}

extern "C" void enemyMoveGetTargetPos(TskEnemyMove *arg0, unsigned int arg1, float *arg2)
{
    float pos[4];
    unsigned int pcOid = g_gamMan.getPCPtr() ? g_gamMan.getPCPtr()->getOID() : 0;
    if (arg1 != pcOid) {
        gamGetBodyPos(arg1, arg2);
        return;
    }
    gamGetPos(&g_gamMan, arg1, arg2);
    {
        float mtx[4][4];
        const char *nodeName = "Bip01 Spine1";
        DogActor *actor = &D_006FE6A0[gamGetChrID(&g_gamMan, arg1)];
        actor->vfunc17(mtx, actor->getNodeIndexByName(nodeName));
        pos[0] = mtx[3][0];
        pos[1] = mtx[3][1];
        pos[2] = mtx[3][2];
        arg2[0] = pos[0];
        arg2[2] = pos[2];
    }
    gamGetBodyPos(arg0->m_oid, pos);
    float dx = arg2[0] - pos[0];
    float dz = arg2[2] - pos[2];
    float dist = sqrtf(dx * dx + dz * dz) / arg0->m_work.m_walkSpeed;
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
    float yaw = arg0->m_actor->getCurRotY();
    {
        float target[4];
        SctCell *hits[4];
        target[0] = arg2[0] + sinf(yaw) * lead;
        target[1] = arg2[1];
        target[2] = arg2[2] + cosf(yaw) * lead;
        sctMapFindCells(D_006FBD80.getSctMap(), target, hits, 0, 40.0f, 0.0f);
        if (hits[arg0->m_sectaId] != 0) {
            arg2[0] = target[0];
            arg2[1] = target[1];
            arg2[2] = target[2];
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskEnemyMove", D_002FF5B0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskEnemyMove", g_emyMoveStdSndIds);

INCLUDE_RODATA("asm/nonmatchings/unk/TskEnemyMove", g_emyMoveAltSndIds);
