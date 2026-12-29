#include "include_asm.h"
#include "mag/maglifepc.h"
#include "mag/magscene.h"
#include "sdk/math.h"
extern float g_pcMoveTargetYaw;
extern const char *s_pcWalkOctantMotions[8];
extern const float s_pcWalkOctantAngles[8];
extern float g_pcStrafeTargetYaw;
extern const char *s_pcStrafeOctantMotions[8];
extern const float s_pcStrafeOctantAngles[8];
extern float D_006646B0;
extern float g_pcStrafeYaw;
extern const char D_002EABA8[];
extern const char D_002EAC58[];
extern "C" int pcFindHitAt(MagLifePC *, const u_long128 *, int *);
extern "C" void pcSlideAlongObject(MagLifePC *, DogVector *, DogVector *, int);
extern "C" float sceneCollideWall(MagScene *, const float *, const float *, int, float, DogModelHit *);
float vecLength(float *);
extern DogModelHit g_pcWallSlideHit;
extern int s_pcWallCollideHitInit;
extern int s_pcWallCollideDbgAdded;
extern DogVector s_pcWallSlideStripColors[3];
extern const char D_002EA9E8[];
extern "C" float pcGetMotionSpeed(MagLifePC *);
extern const char D_002EA9F8[];
extern const char D_002EAA18[];
extern const char D_002EAA38[];
extern const char D_002EAA48[];
struct MagPCMoveMotions {
    const char *m_wait;
    const char *m_startForward;
    const char *m_forward;
    const char *m_startBackward;
    const char *m_backward;
    const char *m_left;
    const char *m_right;
    const char *m_unk1C;
};
extern const MagPCMoveMotions s_pcMoveMotionTable[];
extern "C" float sceneCollideSegment(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern "C" int sceneAddLineStrip(MagScene *, int, int, unsigned int, int);
extern "C" int sceneAddStrip(MagScene *, int, int, int, int, int);
void vecCross(float *, float *, float *);
extern DogModelHit g_pcMoveSegHit;
extern DogVector g_pcMoveDebugPts[4];
extern DogVector s_pcSegHitStripColors[3];
extern int s_pcWallSlideHitInit;
extern int s_pcWallSlideDbgPtsInit;
extern int s_pcWallSlideDbgAdded;
extern "C" float pcCheckMove(MagLifePC *, DogVector *, DogVector *, DogVector *, float, float);
extern "C" float pcSlideBetweenWalls(MagLifePC *, DogVector *, DogVector *, DogVector *, float, float);
extern "C" void mimuPrintVec(float *);
void vecNormalize(float *) ASM_NOTHROW;
float vecDot(float *, float *);
void vecDirToRot(float *, float *);
extern const char D_002EAB88[];
extern const char D_002EABC0[];
extern const char *s_pcTurnQuadMotions[];
void vecTurnY(float *, float);
extern "C" int pcPlayMotion(MagLifePC *, const char *, int, const char *, int, float);
extern "C" void pcMoveBy(MagLifePC *, DogVector *, float, float);
void vecTurnY(float *, float);
extern const char D_002EA9C0[];
extern const char D_002EAA58[];

extern const char *g_pcUpperBodyBoneNames[];
extern const char *g_pcBothArmBones[];
extern int s_pcAttackMotionIds[];
extern const char *s_pcRightHandBones[];

extern "C" void pcPlayArmMotion(MagLifePC *pc)
{
    int motionId = s_pcAttackMotionIds[pc->m_attack_stat];
    const char **tbl;
    if (pc->m_attack_stat == 4) {
        tbl = g_pcBothArmBones;
    } else {
        tbl = g_pcUpperBodyBoneNames;
    }
    pc->m_actor->playSubMotionByID(0, motionId, tbl);
}

extern "C" void pcStopArmMotion(MagLifePC *pc)
{
    pc->m_actor->playSubMotionByID(0, -1, 0);
}

extern "C" void pcPlayHandMotion(MagLifePC *pc, int clearHand)
{
    int wep = pc->m_weapon;
    if (wep == 3) {
        return (void)pc->m_actor->playSubMotionByID(0, 0xA5, g_pcBothArmBones);
    }
    if (wep == 0) {
        return (void)pc->m_actor->playSubMotionByID(0, -1, s_pcRightHandBones);
    }
    if (clearHand == 0) {
        return (void)pc->m_actor->playSubMotionByID(0, 0x19, s_pcRightHandBones);
    }
    pc->m_actor->playSubMotionByID(0, -1, s_pcRightHandBones);
}

int MagLifePC::getMoveState()
{
    switch (m_prev_move_input) {
    case 1:
        return 6;
    case 2:
        return 7;
    default:
        return 5;
    }
}

extern "C" int pcIsModeMoving(MagLifePC *pc)
{
    int modeNo = pc->m_no;
    int isMoving = 0;
    if (((unsigned int) (modeNo - 1) < 0xAU) || (modeNo == 0xE)) {
        isMoving = 1;
    }
    return isMoving;
}

extern "C" float pcSlideAlongWall(MagLifePC *self, DogVector *out, const DogVector *move, float radius)
{
    float x = move->m_x;
    float z = move->m_z;
    DogVector pos(self->m_actor->m_pos);
    pos.m_y -= 30.0f;
    float length = sqrtf(x * x + z * z);
    if (length <= 0.0f) {
        return -1.0f;
    }

    float scaledX = x * radius;
    float scaledZ = z * radius;
    DogVector ray(scaledX / length, 0.0f, scaledZ / length, 1.0f);
    if (s_pcWallSlideHitInit == 0) {
        g_pcMoveSegHit.m_pos.clear();
        g_pcMoveSegHit.m_normal.clear();
        DogVector *tri = g_pcMoveSegHit.m_tri;
        int remaining = 2;
        do {
            tri->clear();
            ++tri;
        } while (--remaining != -1);
        s_pcWallSlideHitInit = 1;
    }
    DogModelHit *hit = &g_pcMoveSegHit;
    hit->m_node = -1;
    float distance = sceneCollideSegment(self->m_scene, hit, &pos, &ray, -1);
    if (distance >= 0.0f) {
        DogVector normalVec(hit->m_normal);
        DogVector *normal = &normalVec;
        if (vecDot(&normal->m_x, &ray.m_x) < 0.0f) {
            normal->m_x = -normal->m_x;
            normal->m_w = 1.0f;
            normal->m_y = -normal->m_y;
            normal->m_z = -normal->m_z;
        }
        DogVector cross;
        vecCross(&cross.m_x, &ray.m_x, &normal->m_x);
        if (cross.m_y > 0.0f) {
            vecTurnY(&normal->m_x, -1.5707963f);
        } else {
            vecTurnY(&normal->m_x, 1.5707963f);
        }
        normal->m_x *= length;
        normalVec.m_w = 1.0f;
        normalVec.m_y *= length;
        normalVec.m_z *= length;
        *out = normalVec;
    }
    if (self->m_debug_draw != 0.0f) {
        if (s_pcWallSlideDbgPtsInit == 0) {
            DogVector *point = g_pcMoveDebugPts;
            int remaining = 3;
            do {
                point->clear();
                ++point;
            } while (--remaining != -1);
            s_pcWallSlideDbgPtsInit = 1;
        }
        g_pcMoveDebugPts[0] = pos;
        g_pcMoveDebugPts[1] = pos;
        int initialized = s_pcWallSlideDbgAdded;
        DogVector delta(*out);
        DogVector *offset = &delta;
        offset->m_x *= 50.0f;
        offset->m_w = 1.0f;
        offset->m_y *= 50.0f;
        offset->m_z *= 50.0f;
        DogVector *end = &g_pcMoveDebugPts[1];
        float endX = end->m_x;
        end->m_w = 1.0f;
        float endY = end->m_y;
        float endZ = end->m_z;
        end->m_y = endY + offset->m_y;
        end->m_z = endZ + offset->m_z;
        end->m_x = endX + offset->m_x;
        if (initialized == 0) {
            s_pcWallSlideDbgAdded = 1;
            sceneAddLineStrip(self->m_scene, 2, (int)g_pcMoveDebugPts, 0x80FF8030U, 0);
            sceneAddStrip(self->m_scene, 3, (int)g_pcMoveSegHit.m_tri, (int)s_pcSegHitStripColors, 0, -1);
        }
    }
    return distance;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA8D0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA8D8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA8E0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA8E8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA8F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA900);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA908);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA910);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA918);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA920);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA928);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA930);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA940);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA950);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA960);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA970);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA980);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA990);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA998);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA9A0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA9B0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA9B8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA9C0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA9E8);

extern "C" float pcSlideBetweenWalls(MagLifePC *self, DogVector *origin, DogVector *move, DogVector *out, float radius, float offset)
{
    DogVector end(*origin);
    end.m_x += move->m_x;
    end.m_y += move->m_y;
    end.m_z += move->m_z;
    end.m_w = 1.0f;
    if (pcFindHitAt(self, (const u_long128 *)&end, 0)) {
        return 1.0f;
    }
    float distance = radius - offset;
    if (distance <= 0.1f) {
        distance = 10.0f;
    }
    DogVector dir(*move);
    DogVector *direction = &dir;
    float length = vecLength(&direction->m_x);
    dir.m_x /= length;
    dir.m_y = 0.0f;
    dir.m_z /= length;

    DogVector ray(dir.m_x * radius, dir.m_y, dir.m_z * radius, 1.0f);
    DogVector left(dir);
    DogVector *leftPtr = &left;
    vecTurnY(&leftPtr->m_x, 1.5707963f);
    leftPtr->m_x *= distance;
    left.m_w = 1.0f;
    left.m_y = 0.0f;
    left.m_z *= distance;

    DogVector right(dir);
    DogVector *rightPtr = &right;
    vecTurnY(&rightPtr->m_x, -1.5707963f);
    rightPtr->m_x *= distance;
    right.m_y = 0.0f;
    right.m_w = 1.0f;
    right.m_z *= distance;

    DogVector leftPos(*origin);
    DogVector *leftPosPtr = &leftPos;
    leftPosPtr->m_x += leftPtr->m_x;
    leftPos.m_w = 1.0f;
    leftPos.m_y += left.m_y;
    leftPos.m_z += left.m_z;
    leftPos.m_y -= 50.0f;

    DogVector rightPos(*origin);
    DogVector *rightPosPtr = &rightPos;
    rightPosPtr->m_x += rightPtr->m_x;
    rightPos.m_w = 1.0f;
    rightPos.m_y += right.m_y;
    rightPos.m_z += right.m_z;
    rightPos.m_y -= 50.0f;

    DogModelHit leftHit;
    DogModelHit rightHit;
    if (!self->m_scene) {
        ror_assert(D_002EA9C0, 0x123, D_002EA9E8);
    }
    float leftDist = sceneCollideSegment(self->m_scene, &leftHit, leftPosPtr, &ray, -1);
    float rightDist = sceneCollideSegment(self->m_scene, &rightHit, rightPosPtr, &ray, -1);

    int hit = 0;
    if (leftDist >= 0.0f && leftDist <= 1.0f) {
        hit = 1;
    }
    if (rightDist >= 0.0f && rightDist <= 1.0f) {
        hit |= 2;
    }
    if (hit == 3) {
        hit = rightDist < leftDist ? 2 : 1;
    }

    switch (hit) {
    case 0:
        return -1.0f;
    case 1:
        rightPtr->m_x /= distance;
        right.m_w = 1.0f;
        right.m_y /= distance;
        right.m_z /= distance;
        rightPtr->m_x *= length;
        right.m_w = 1.0f;
        right.m_y *= length;
        right.m_z *= length;
        if (out) {
            *out = right;
        }
        return 0.0f;
    case 2:
        leftPtr->m_x /= distance;
        left.m_w = 1.0f;
        left.m_y /= distance;
        left.m_z /= distance;
        leftPtr->m_x *= length;
        left.m_w = 1.0f;
        left.m_y *= length;
        left.m_z *= length;
        if (out) {
            *out = left;
        }
        return 0.0f;
    default:
        ror_assert(D_002EA9C0, 0x15D, "0");
        return 1.0f;
    }
}

extern "C" float pcCheckMove(MagLifePC *self, DogVector *origin, DogVector *move, DogVector *out, float radius, float offset)
{
    DogVector end(*origin);
    int node;
    end.m_x += move->m_x;
    end.m_y += move->m_y;
    end.m_z += move->m_z;
    end.m_w = 1.0f;
    if (pcFindHitAt(self, (const u_long128 *)&end, &node)) {
        if (out) {
            pcSlideAlongObject(self, out, move, node);
        }
        return 1.0f;
    }
    DogVector ray(*move);
    DogVector *rayPtr = &ray;
    float distance = radius - offset;
    float length = vecLength(&rayPtr->m_x);
    ray.m_x = ray.m_x * offset / length;
    ray.m_y = 0.0f;
    ray.m_z = ray.m_z * offset / length;
    DogVector pos(*origin);
    DogVector *posPtr = &pos;
    posPtr->m_x += rayPtr->m_x;
    pos.m_w = 1.0f;
    pos.m_y += ray.m_y;
    pos.m_z += ray.m_z;
    pos.m_y -= radius + 50.0f;
    DogVector down(0.0f, -50.0f, 0.0f, 1.0f);
    if (distance <= 0.1f) {
        distance = 10.0f;
    }
    if (s_pcWallCollideHitInit == 0) {
        g_pcWallSlideHit.m_pos.clear();
        g_pcWallSlideHit.m_normal.clear();
        DogVector *tri = g_pcWallSlideHit.m_tri;
        int remaining = 2;
        do {
            tri->clear();
            ++tri;
        } while (--remaining != -1);
        s_pcWallCollideHitInit = 1;
    }
    if (!self->m_scene) {
        ror_assert(D_002EA9C0, 0x1AC, D_002EA9E8);
    }
    DogModelHit *hit = &g_pcWallSlideHit;
    float collideDist = sceneCollideWall(self->m_scene, &posPtr->m_x, &down.m_x, -1, distance, hit);
    if (out && collideDist >= 0.0f) {
        DogVector normalVec(hit->m_normal);
        DogVector *normal = &normalVec;
        if (vecDot(&normal->m_x, &rayPtr->m_x) < 0.0f) {
            normal->m_x = -normal->m_x;
            normal->m_w = 1.0f;
            normal->m_y = -normal->m_y;
            normal->m_z = -normal->m_z;
        }
        DogVector cross;
        vecCross(&cross.m_x, &rayPtr->m_x, &normal->m_x);
        if (cross.m_y > 0.0f) {
            vecTurnY(&normal->m_x, -1.5707963f);
        } else {
            vecTurnY(&normal->m_x, 1.5707963f);
        }
        normal->m_x *= length;
        normalVec.m_w = 1.0f;
        normalVec.m_y *= length;
        normalVec.m_z *= length;
        *out = normalVec;
    }
    if (self->m_debug_draw != 0.0f && s_pcWallCollideDbgAdded == 0) {
        s_pcWallCollideDbgAdded = 1;
        sceneAddStrip(self->m_scene, 3, (int)g_pcWallSlideHit.m_tri, (int)s_pcWallSlideStripColors, 0, -1);
    }
    return collideDist;
}

extern "C" void pcMoveBy(MagLifePC *self, DogVector *move, float rot, float turn)
{
    DogActor *actor = self->m_actor;
    if (self->m_health_stat >= 3) {
        DogVector zero;
        zero.m_w = 0.0f;
        zero.m_z = 0.0f;
        zero.m_y = 0.0f;
        zero.m_x = 0.0f;
        actor->moveBy(zero, rot, turn);
    } else if (self->m_scene->m_noMoveClip != 0) {
        actor->moveBy(*move, rot, turn);
    } else {
        DogVector origin(actor->m_pos);
        DogVector adjusted;
        if (pcCheckMove(self, &origin, move, &adjusted, self->m_move_radius, self->m_wall_offset) < 0.0f) {
            self->m_actor->moveBy(*move, rot, turn);
        } else {
            mimuPrintVec(&adjusted.m_x);
            DogVector current(self->m_actor->m_pos);
            if (pcCheckMove(self, &current, &adjusted, 0, self->m_move_radius, self->m_wall_offset) < 0.0f) {
                self->m_actor->moveBy(adjusted, rot, turn);
            } else {
                DogVector moveDir(*move);
                vecNormalize(&moveDir.m_x);
                DogVector adjustedDir(adjusted);
                vecNormalize(&adjustedDir.m_x);
                float dot = vecDot(&adjustedDir.m_x, &moveDir.m_x);
                bool canMove;
                if (dot >= 0.7999999523162842f || dot <= -0.7999999523162842f) {
                    canMove = false;
                    if (pcSlideBetweenWalls(self, &origin, move, &adjusted, self->m_move_radius, self->m_wall_offset) == 0.0f) {
                        canMove = true;
                    }
                } else {
                    canMove = true;
                }
                if (canMove) {
                    float checkDist = pcCheckMove(self, &current, &adjusted, 0, self->m_move_radius, self->m_wall_offset);
                    register DogActor *adjustedActor PS2_REG("$3") = self->m_actor;
                    if (checkDist < 0.0f) {
                        adjustedActor->moveBy(adjusted, rot, turn);
                    } else {
                        DogVector stopped;
                        adjustedActor->moveBy(stopped, rot, turn);
                    }
                } else {
                    DogVector stopped;
                    self->m_actor->moveBy(stopped, rot, turn);
                }
            }
        }
        self->adjustGroundHeight();
    }
    self->updateSector();
}

extern "C" int pcTankMove(MagLifePC *self, BedPad *pad)
{
    float stickX, stickY;
    float magnitude = pad->getStick(&stickX, &stickY);
    if (magnitude <= self->m_analog_stick_min) {
        return 0;
    }
    if (self->m_move_input == 0) {
        ror_assert(D_002EA9C0, 0x2AC, D_002EA9F8);
    }

    float turnStick = 0.0f;
    float dt = pcGetMotionSpeed(self) * magnitude;
    float x = stickX;
    float absX = x;
    if (absX < 0.0f) {
        absX = -x;
    }
    const char *startMotion = 0;
    const char *motion;
    int forwardOrBackward = 0;
    if (absX / magnitude < self->m_forward_cos) {
        turnStick = x;
        int startIndex;
        int index;
        if (self->m_move_input == 1) {
            startIndex = self->m_health_stat;
            index = startIndex;
        } else {
            if (self->m_move_input != 2) {
                ror_assert(D_002EA9C0, 0x2C5, D_002EAA18);
            }
            startIndex = 6;
            if (self->m_prev_move_input != 0) {
                startIndex = -1;
            }
            index = 6;
        }

        if (stickY < 0.0f) {
            if (startIndex >= 0) {
                startMotion = (startIndex + s_pcMoveMotionTable)->m_startForward;
            }
            motion = (index + s_pcMoveMotionTable)->m_forward;
        } else {
            if (startIndex >= 0) {
                startMotion = (startIndex + s_pcMoveMotionTable)->m_startBackward;
            }
            motion = s_pcMoveMotionTable[index].m_backward;
        }
        forwardOrBackward = 1;
    } else if (self->m_attack_stat == 0) {
        if (x > 0.0f) {
            motion = s_pcMoveMotionTable[self->m_health_stat].m_right;
        } else {
            motion = s_pcMoveMotionTable[self->m_health_stat].m_left;
        }
    } else if (x > 0.0f) {
        motion = D_002EAA38;
    } else {
        motion = D_002EAA48;
    }

    if (startMotion != 0) {
        pcPlayMotion(self, startMotion, 6, motion, -1, dt * 0.01666669361293316f);
    } else {
        pcPlayMotion(self, motion, 5, 0, -1, dt * 0.01666669361293316f);
    }

    DogActor *actor = self->m_actor;
    DogVector move;
    move.m_z = 0.0f;
    move.m_y = 0.0f;
    float rot = 0.0f;
    DogVector abs;
    float animTurn;
    if (actor->getBlendStep() < 0) {
        float mtnFrame = self->m_actor->getMotionFrame120();
        if (mtnFrame >= 0.0f) {
            self->m_actor->getAuxMove(mtnFrame, mtnFrame + 2.0f * dt, move, &animTurn, &abs);
            rot = abs.m_y;
        }
    }
    DogVector *delta = &move;
    move.m_y = 0.0f;
    move.m_w = 1.0f;
    float turn = delta->m_y;
    float vry;
    actor = self->m_actor;
    if (forwardOrBackward == 1) {
        turn = turnStick * self->m_turn_rate;
        vry = actor->getCurRotY();
    } else {
        vry = actor->m_base_rot.m_y;
    }
    if (!(vry >= -DOG_PI && vry < DOG_PI)) {
        ror_assert(D_002EA9C0, 0x33E, D_002EAA58);
    }
    vecTurnY(&delta->m_x, vry);
    pcMoveBy(self, delta, rot, 0.0f);
    self->m_actor->addRotY(turn);
    self->m_actor->addBaseRotY(turn);
    return 1;
}

extern "C" int func_0011F4A0(MagLifePC *, int)
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EA9F8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAA18);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAA38);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAA48);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAA58);

extern "C" void pcWalkToward(MagLifePC *pcArg, const char *theTurnMotion, const char *theMotion,
                                const char *theOtherMotion, float theRotY, float thePlyY, float theDt)
{
    register MagLifePC *self PS2_REG("$17") = pcArg;
    const char *motion = theOtherMotion;
    if (!((-DOG_PI <= theRotY) && (theRotY < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x418, "(-DOG_PI <= theRotY) && (theRotY < DOG_PI)");
    }
    if (!((-DOG_PI <= thePlyY) && (thePlyY < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x419, "(-DOG_PI <= thePlyY) && (thePlyY < DOG_PI)");
    }

    float deltaYaw = theRotY - thePlyY;
    int usePlyY = 0;
    if (deltaYaw < -DOG_PI) {
        deltaYaw += DOG_PI2;
    }
    if (deltaYaw >= DOG_PI) {
        deltaYaw -= DOG_PI2;
    }
    if (!((-DOG_PI <= deltaYaw) && (deltaYaw < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x422, "(-DOG_PI <= ry) && (ry < DOG_PI)");
    }

    if (-3.1384511f < deltaYaw && deltaYaw < 3.1384511f) {
        if (deltaYaw > 0.19999999f) {
            deltaYaw = 0.19999999f;
        }
        if (deltaYaw < -0.19999999f) {
            deltaYaw = -0.19999999f;
        }
        self->m_actor->addRotY(deltaYaw);
        motion = theTurnMotion;
        self->m_actor->addBaseRotY(deltaYaw);
    } else {
        usePlyY = 1;
    }

    if (func_0011F4A0(self, self->m_actor->getMotionNo()) == 0) {
        int playResult;
        if (motion != 0) {
            if (usePlyY) {
                playResult = pcPlayMotion(self, motion, 2, theMotion, -1, theDt * 0.01666669361293316f);
            } else {
                playResult = pcPlayMotion(self, motion, 6, theMotion, -1, theDt * 0.01666669361293316f);
            }
        } else {
            playResult = pcPlayMotion(self, theMotion, 5, 0, -1, theDt * 0.01666669361293316f);
        }
        if (playResult >= 0) {
            pcPlayArmMotion(self);
        }
    }

    DogActor *actor = self->m_actor;
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    DogVector abs;
    if (actor->getBlendStep() < 0) {
        float mtnFrame = self->m_actor->getMotionFrame();
        if (mtnFrame >= 0.0f) {
            self->m_actor->getAuxMove(mtnFrame * 2.0f, (mtnFrame + theDt) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
    }
    move.m_y = 0.0f;
    move.m_w = 1.0f;
    if (usePlyY == 0) {
        vecTurnY(&move.m_x, theRotY);
    } else {
        vecTurnY(&move.m_x, thePlyY);
    }
    pcMoveBy(self, &move, rot, turn);
}

extern "C" void pcStrafe(MagLifePC *pc, const char *theMotion, float theRotY, float theDt)
{
    if (!((theRotY >= -DOG_PI) && (theRotY < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x48C, "(theRotY >= -DOG_PI) && (theRotY < DOG_PI)");
    }
    if (pcPlayMotion(pc, theMotion, 0x45, 0, 5, theDt * 0.01666669361293316f) >= 0) {
        pcPlayArmMotion(pc);
    }
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    DogVector abs;
    if (pc->m_actor->getBlendStep() < 0) {
        float mtnFrame = pc->m_actor->getMotionFrame();
        if (mtnFrame >= 0.0f) {
            pc->m_actor->getAuxMove(mtnFrame * 2.0f, (mtnFrame + theDt) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
    }
    move.m_y = 0.0f;
    move.m_w = 1.0f;
    vecTurnY(&move.m_x, theRotY);
    pcMoveBy(pc, &move, rot, turn);
}

extern "C" int pcQuickTurn(MagLifePC *self, BedPad *pad)
{
    if (self->m_attack_stat != 0) {
        ror_assert(D_002EA9C0, 0x4D5, "m_attack_stat == ATK_STAT_NONE");
    }
    float x, y;
    pad->getStick(&x, &y);
    if (self->m_stick_change > self->m_stick_change_min) {
        DogVector dir;
        dir.m_y = 0.0f;
        dir.m_x = x;
        dir.m_w = 1.0f;
        dir.m_z = -y;
        DogVector rot;
        vecDirToRot(&dir.m_x, &rot.m_x);
        float yaw = rot.m_y;
        DogEntityEx *camera = &self->m_scene->m_camera;
        const float *axis = camera->m_mat[2];
        camera->transform();
        DogVector front;
        front.set(axis);
        front.m_y = 0.0f;
        vecNormalize(&front.m_x);
        DogVector cameraRot;
        vecDirToRot(&front.m_x, &cameraRot.m_x);
        g_pcMoveTargetYaw = yaw + cameraRot.m_y;
        if (g_pcMoveTargetYaw < -DOG_PI) {
            g_pcMoveTargetYaw += DOG_PI2;
        }
        if (g_pcMoveTargetYaw >= DOG_PI) {
            g_pcMoveTargetYaw -= DOG_PI2;
        }
    }

    float dt = pcGetMotionSpeed(self);
    if (self->m_move_input == 0) {
        ror_assert(D_002EA9C0, 0x525, D_002EA9F8);
    }
    if (self->m_attack_stat == 0) {
        int index, startIndex;
        const char *turnMotion;
        if (self->m_move_input == 1) {
            index = self->m_health_stat;
            startIndex = index;
            if (self->m_prev_move_input == 0) {
                turnMotion = "turn_r180";
            } else {
                turnMotion = "walk_turn_r180";
            }
        } else {
            if (self->m_move_input != 2) {
                ror_assert(D_002EA9C0, 0x53C, D_002EAA18);
            }
            startIndex = -1;
            index = self->m_health_stat + 5;
            if (index >= 7) {
                index = 6;
            }
            turnMotion = "run_turn_r180";
            if (self->m_prev_move_input == 0) {
                startIndex = index;
            }
        }
        const char *startMotion;
        if (startIndex >= 0) {
            startMotion = s_pcMoveMotionTable[startIndex].m_startForward;
        } else {
            startMotion = 0;
        }
        register DogActor *actor PS2_REG("$2") = self->m_actor;
        register float rotY PS2_REG("$f12") = g_pcMoveTargetYaw;
        register float plyY PS2_REG("$f13") = actor->m_rot.m_y;
        register const char *forward PS2_REG("$6") = s_pcMoveMotionTable[index].m_forward;
        pcWalkToward(self, startMotion, forward, turnMotion, rotY, plyY, dt);
    } else {
        float yyy = g_pcMoveTargetYaw + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x55D, D_002EAB88);
        }
        int targetOctant = (int)(yyy * 8.0f / DOG_PI);
        if (!(targetOctant >= 0 && targetOctant < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x560, D_002EABA8);
        }
        targetOctant = ((targetOctant + 1) / 2) & 7;
        yyy = self->m_actor->m_rot.m_y + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x565, D_002EAB88);
        }
        int actorOctant = (int)(yyy * 8.0f / DOG_PI);
        if (!(actorOctant >= 0 && actorOctant < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x568, D_002EABC0);
        }
        actorOctant = ((actorOctant + 1) / 2) & 7;
        int index = (targetOctant - actorOctant) & 7;
        const char *motion = s_pcWalkOctantMotions[index];
        float ppp = g_pcMoveTargetYaw - s_pcWalkOctantAngles[index];
        if (ppp < -DOG_PI) {
            ppp += DOG_PI2;
        }
        if (ppp >= DOG_PI) {
            ppp -= DOG_PI2;
        }
        if (!(ppp >= -DOG_PI && ppp < DOG_PI)) {
            ror_assert(D_002EA9C0, 0x57C, D_002EAC58);
        }
        register float rotY PS2_REG("$f12") = ppp;
        register float plyY PS2_REG("$f13") = rotY;
        pcWalkToward(self, 0, motion, 0, rotY, plyY, dt);
    }
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAB88);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EABA8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EABC0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EABD8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EABE8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EABF8);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAC08);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAC18);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAC28);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", s_pcWalkOctantAngles);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAC58);

extern "C" int pcAimMove(MagLifePC *self, const BedPad *pad)
{
    if (self->m_attack_stat == 0) {
        ror_assert(D_002EA9C0, 0x681, "m_attack_stat != ATK_STAT_NONE");
    }
    float x, y;
    pad->getStick(&x, &y);
    if (self->m_stick_change > self->m_stick_change_min) {
        DogVector dir;
        dir.m_y = 0.0f;
        dir.m_x = x;
        dir.m_w = 1.0f;
        dir.m_z = -y;
        DogVector rot;
        vecDirToRot(&dir.m_x, &rot.m_x);
        float yaw = rot.m_y;
        DogEntityEx *camera = &self->m_scene->m_camera;
        const float *axis = camera->m_mat[2];
        camera->transform();
        DogVector front;
        front.set(axis);
        front.m_y = 0.0f;
        vecNormalize(&front.m_x);
        DogVector cameraRot;
        vecDirToRot(&front.m_x, &cameraRot.m_x);
        g_pcStrafeTargetYaw = yaw + cameraRot.m_y;
        if (g_pcStrafeTargetYaw < -DOG_PI) {
            g_pcStrafeTargetYaw += DOG_PI2;
        }
        if (g_pcStrafeTargetYaw >= DOG_PI) {
            g_pcStrafeTargetYaw -= DOG_PI2;
        }
    }

    float dt = pcGetMotionSpeed(self);
    int moveState = self->m_move_input;
    register int moved PS2_REG("$2") = 0;
    if (moveState != 0) {
        float yyy = g_pcStrafeTargetYaw + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x707, D_002EAB88);
        }
        int targetOctant = (int)(yyy * 8.0f / DOG_PI);
        if (!(targetOctant >= 0 && targetOctant < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x70A, D_002EABA8);
        }
        targetOctant = ((targetOctant + 1) / 2) & 7;
        float actorYaw = self->m_actor->m_rot.m_y;
        if (!(-DOG_PI <= actorYaw && actorYaw < DOG_PI)) {
            ror_assert(D_002EA9C0, 0x70F, "-DOG_PI <= tmpry && tmpry < DOG_PI");
        }
        yyy = self->m_actor->m_rot.m_y + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x711, D_002EAB88);
        }
        int actorOctant = (int)(yyy * 8.0f / DOG_PI);
        if (!(actorOctant >= 0 && actorOctant < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x714, D_002EABC0);
        }
        actorOctant = ((actorOctant + 1) / 2) & 7;
        int index = (targetOctant - actorOctant) & 7;
        const char *motion = s_pcStrafeOctantMotions[index];
        g_pcStrafeYaw = g_pcStrafeTargetYaw - s_pcStrafeOctantAngles[index];
        if (g_pcStrafeYaw < -DOG_PI) {
            g_pcStrafeYaw += DOG_PI2;
        }
        if (g_pcStrafeYaw >= DOG_PI) {
            g_pcStrafeYaw -= DOG_PI2;
        }
        if (!(g_pcStrafeYaw >= -DOG_PI && g_pcStrafeYaw < DOG_PI)) {
            ror_assert(D_002EA9C0, 0x729, D_002EAC58);
        }
        D_006646B0 = dt;
        pcStrafe(self, motion, g_pcStrafeYaw, dt);
        moved = 1;
    }
    return moved;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", s_pcStrafeOctantAngles);

extern "C" int pcHeldMove(MagLifePC *self, BedPad *pad)
{
    float x, y;
    pad->getStick(&x, &y);
    DogVector dir;
    dir.m_y = 0.0f;
    dir.m_x = x;
    dir.m_w = 1.0f;
    dir.m_z = -y;
    DogVector rot;
    vecDirToRot(&dir.m_x, &rot.m_x);

    float yyy = rot.m_y + DOG_PI;
    if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
        ror_assert(D_002EA9C0, 0x756, D_002EAB88);
    }
    int targetQuad = (int)(yyy * 4.0f / DOG_PI);
    if (!(targetQuad >= 0 && targetQuad < 4 * 2)) {
        ror_assert(D_002EA9C0, 0x759, "py >= 0 && py < (4)*2");
    }
    targetQuad = ((targetQuad + 1) / 2) & 3;

    yyy = self->m_actor->m_rot.m_y + DOG_PI;
    if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
        ror_assert(D_002EA9C0, 0x75E, D_002EAB88);
    }
    int actorOctant = (int)(yyy * 8.0f / DOG_PI);
    if (!(actorOctant >= 0 && actorOctant < 8 * 2)) {
        ror_assert(D_002EA9C0, 0x761, D_002EABC0);
    }
    pcPlayMotion(self, s_pcTurnQuadMotions[(targetQuad - (actorOctant + 1) / 2) & 3], 5, 0, -1, 0.01666669361293316f);
    return 1;
}

extern "C" int pcQuickTurn(MagLifePC *, BedPad *);
extern "C" int pcHeldMove(MagLifePC *, BedPad *);
extern "C" int pcMove(MagLifePC *pc, BedPad *pad)
{
    int moved;
    if (pc->m_forced_motion_no >= 0) {
        if (pc->m_attack_stat) {
            moved = pcAimMove(pc, pad);
        } else {
            moved = pcQuickTurn(pc, pad);
        }
        return moved;
    } if (pc->m_move_input == 0) {
        moved = 0;
        return moved;
    } else if ((unsigned int)(pc->m_health_stat - 3) < 2U) {
        moved = pcHeldMove(pc, pad);
    } else if (pc->m_attack_stat == 0)
    {
        moved = pcQuickTurn(pc, pad);
    }
    else
    {
        moved = pcAimMove(pc, pad);
    }
    return moved;
}

extern "C" void pcMoveByMotion(MagLifePC *pc)
{
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    if (pc->m_actor->getBlendStep() < 0) {
        float mtnFrame = pc->m_actor->getMotionFrame();
        if (mtnFrame >= 0.0f) {
            DogVector abs;
            pc->m_actor->getAuxMove(mtnFrame * 2.0f, (mtnFrame + 1.0f) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
        move.m_w = 1.0f;
        float vry = pc->m_actor->m_base_rot.m_y;
        if (!((vry >= -DOG_PI) && (vry < DOG_PI))) {
            ror_assert(D_002EA9C0, 0x7EB, D_002EAA58);
        }
        vecTurnY(&move.m_x, vry);
        pc->m_actor->moveBy(move, rot, turn);
    }
}
