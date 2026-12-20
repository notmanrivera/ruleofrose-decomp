#include "include_asm.h"
#include "mag/maglifepc.h"
#include "mag/magscene.h"
#include "sdk/math.h"
extern float D_00297380;
extern const char *D_00297388[8];
extern const float D_002EAC38[8];
extern float D_002973A8;
extern const char *D_002973B0[8];
extern const float D_002EACC0[8];
extern float D_006646B0;
extern float D_006646B4;
extern const char D_002EABA8[];
extern const char D_002EAC58[];
extern "C" int func_0011CCD4(MagLifePC *, const u_long128 *, int *);
extern "C" void func_0011CD20(MagLifePC *, DogVector *, DogVector *, int);
extern "C" float func_00133D10(MagScene *, const float *, const float *, int, DogModelHit *, float);
float vecLength(float *);
extern DogModelHit D_00664640;
extern int D_00297340;
extern int D_00297344;
extern DogVector D_00297350[3];
extern const char D_002EA9E8[];
extern "C" float func_0011D720(MagLifePC *);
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
extern const MagPCMoveMotions D_00297240[];
extern "C" float func_00133454(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern "C" int func_00133F68(MagScene *, int, int, unsigned int, int);
extern "C" int func_00133E94(MagScene *, int, int, int, int, int);
void vecCross(float *, float *, float *);
extern DogModelHit D_00664590;
extern DogVector D_00664600[4];
extern DogVector D_00297310[3];
extern int D_00297300;
extern int D_00297304;
extern int D_00297308;
extern "C" float func_0011EA04(MagLifePC *, DogVector *, DogVector *, DogVector *, float, float);
extern "C" float func_0011E4C4(MagLifePC *, DogVector *, DogVector *, DogVector *, float, float);
extern "C" void func_00215BB4(float *);
void vecNormalize(float *) ASM_NOTHROW;
float vecDot(float *, float *);
void vecDirToRot(float *, float *);
extern const char D_002EAB88[];
extern const char D_002EABC0[];
extern const char *D_002973D0[];
void vecTurnY(float *, float);
extern "C" int func_0011D7C0(MagLifePC *, const char *, int, const char *, int, float);
extern "C" void func_0011EE00(MagLifePC *, DogVector *, float, float);
void vecTurnY(float *, float);
extern const char D_002EA9C0[];
extern const char D_002EAA58[];

extern "C" void X_func_0010B328__8DogActoriiPPCc(DogActor *, int, int, const char **) asm("func_0010B328__8DogActoriiPPCc");
extern const char *D_00297160[];
extern const char *D_002971A0[];
extern int D_00297220[];
extern const char *D_00297238[];

extern "C" void func_0011DF7C(MagLifePC *arg0)
{
    int id = D_00297220[arg0->m_unkDC];
    const char **tbl;
    if (arg0->m_unkDC == 4) {
        tbl = D_002971A0;
    } else {
        tbl = D_00297160;
    }
    X_func_0010B328__8DogActoriiPPCc(arg0->m_actor, 0, id, tbl);
}

extern "C" void func_0011DFD0(MagLifePC *arg0)
{
    X_func_0010B328__8DogActoriiPPCc(arg0->m_actor, 0, -1, 0);
}

extern "C" void func_0011DFF8(MagLifePC *arg0, int arg1)
{
    int wep = arg0->m_weapon;
    if (wep == 3) {
        return X_func_0010B328__8DogActoriiPPCc(arg0->m_actor, 0, 0xA5, D_002971A0);
    }
    if (wep == 0) {
        return X_func_0010B328__8DogActoriiPPCc(arg0->m_actor, 0, -1, D_00297238);
    }
    if (arg1 == 0) {
        return X_func_0010B328__8DogActoriiPPCc(arg0->m_actor, 0, 0x19, D_00297238);
    }
    X_func_0010B328__8DogActoriiPPCc(arg0->m_actor, 0, -1, D_00297238);
}

int MagLifePC::func_0011E080()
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

extern "C" int func_0011E0AC(MagLifePC *arg0)
{
    int temp_a0 = arg0->m_no;
    int var_v1 = 0;
    if (((unsigned int) (temp_a0 - 1) < 0xAU) || (temp_a0 == 0xE)) {
        var_v1 = 1;
    }
    return var_v1;
}

extern "C" float func_0011E0D8(MagLifePC *self, DogVector *out, const DogVector *move, float radius)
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
    if (D_00297300 == 0) {
        D_00664590.m_pos.clear();
        D_00664590.m_normal.clear();
        DogVector *tri = D_00664590.m_tri;
        int remaining = 2;
        do {
            tri->clear();
            ++tri;
        } while (--remaining != -1);
        D_00297300 = 1;
    }
    DogModelHit *hit = &D_00664590;
    hit->m_node = -1;
    float distance = func_00133454(self->m_scene, hit, &pos, &ray, -1);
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
    if (self->m_unk218 != 0.0f) {
        if (D_00297304 == 0) {
            DogVector *point = D_00664600;
            int remaining = 3;
            do {
                point->clear();
                ++point;
            } while (--remaining != -1);
            D_00297304 = 1;
        }
        D_00664600[0] = pos;
        D_00664600[1] = pos;
        int initialized = D_00297308;
        DogVector delta(*out);
        DogVector *offset = &delta;
        offset->m_x *= 50.0f;
        offset->m_w = 1.0f;
        offset->m_y *= 50.0f;
        offset->m_z *= 50.0f;
        DogVector *end = &D_00664600[1];
        float endX = end->m_x;
        end->m_w = 1.0f;
        float endY = end->m_y;
        float endZ = end->m_z;
        end->m_y = endY + offset->m_y;
        end->m_z = endZ + offset->m_z;
        end->m_x = endX + offset->m_x;
        if (initialized == 0) {
            D_00297308 = 1;
            func_00133F68(self->m_scene, 2, (int)D_00664600, 0x80FF8030U, 0);
            func_00133E94(self->m_scene, 3, (int)D_00664590.m_tri, (int)D_00297310, 0, -1);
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

extern "C" float func_0011E4C4(MagLifePC *self, DogVector *origin, DogVector *move, DogVector *out, float radius, float offset)
{
    DogVector end(*origin);
    end.m_x += move->m_x;
    end.m_y += move->m_y;
    end.m_z += move->m_z;
    end.m_w = 1.0f;
    if (func_0011CCD4(self, (const u_long128 *)&end, 0)) {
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
    float leftDist = func_00133454(self->m_scene, &leftHit, leftPosPtr, &ray, -1);
    float rightDist = func_00133454(self->m_scene, &rightHit, rightPosPtr, &ray, -1);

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

extern "C" float func_0011EA04(MagLifePC *self, DogVector *origin, DogVector *move, DogVector *out, float radius, float offset)
{
    DogVector end(*origin);
    int node;
    end.m_x += move->m_x;
    end.m_y += move->m_y;
    end.m_z += move->m_z;
    end.m_w = 1.0f;
    if (func_0011CCD4(self, (const u_long128 *)&end, &node)) {
        if (out) {
            func_0011CD20(self, out, move, node);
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
    if (D_00297340 == 0) {
        D_00664640.m_pos.clear();
        D_00664640.m_normal.clear();
        DogVector *tri = D_00664640.m_tri;
        int remaining = 2;
        do {
            tri->clear();
            ++tri;
        } while (--remaining != -1);
        D_00297340 = 1;
    }
    if (!self->m_scene) {
        ror_assert(D_002EA9C0, 0x1AC, D_002EA9E8);
    }
    DogModelHit *hit = &D_00664640;
    float result = func_00133D10(self->m_scene, &posPtr->m_x, &down.m_x, -1, hit, distance);
    if (out && result >= 0.0f) {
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
    if (self->m_unk218 != 0.0f && D_00297344 == 0) {
        D_00297344 = 1;
        func_00133E94(self->m_scene, 3, (int)D_00664640.m_tri, (int)D_00297350, 0, -1);
    }
    return result;
}

extern "C" void func_0011EE00(MagLifePC *self, DogVector *move, float rot, float turn)
{
    DogActor *actor = self->m_actor;
    if (self->m_health_stat >= 3) {
        DogVector zero;
        zero.m_w = 0.0f;
        zero.m_z = 0.0f;
        zero.m_y = 0.0f;
        zero.m_x = 0.0f;
        actor->func_0010A038(zero, rot, turn);
    } else if (self->m_scene->m_unk022B8 != 0) {
        actor->func_0010A038(*move, rot, turn);
    } else {
        DogVector origin(actor->m_pos);
        DogVector adjusted;
        if (func_0011EA04(self, &origin, move, &adjusted, self->m_unk210, self->m_unk214) < 0.0f) {
            self->m_actor->func_0010A038(*move, rot, turn);
        } else {
            func_00215BB4(&adjusted.m_x);
            DogVector current(self->m_actor->m_pos);
            if (func_0011EA04(self, &current, &adjusted, 0, self->m_unk210, self->m_unk214) < 0.0f) {
                self->m_actor->func_0010A038(adjusted, rot, turn);
            } else {
                DogVector moveDir(*move);
                vecNormalize(&moveDir.m_x);
                DogVector adjustedDir(adjusted);
                vecNormalize(&adjustedDir.m_x);
                float dot = vecDot(&adjustedDir.m_x, &moveDir.m_x);
                bool canMove;
                if (dot >= 0.7999999523162842f || dot <= -0.7999999523162842f) {
                    canMove = false;
                    if (func_0011E4C4(self, &origin, move, &adjusted, self->m_unk210, self->m_unk214) == 0.0f) {
                        canMove = true;
                    }
                } else {
                    canMove = true;
                }
                if (canMove) {
                    float result = func_0011EA04(self, &current, &adjusted, 0, self->m_unk210, self->m_unk214);
                    register DogActor *adjustedActor PS2_REG("$3") = self->m_actor;
                    if (result < 0.0f) {
                        adjustedActor->func_0010A038(adjusted, rot, turn);
                    } else {
                        DogVector stopped;
                        adjustedActor->func_0010A038(stopped, rot, turn);
                    }
                } else {
                    DogVector stopped;
                    self->m_actor->func_0010A038(stopped, rot, turn);
                }
            }
        }
        self->func_00119E1C();
    }
    self->func_0011A6B0();
}

extern "C" int func_0011F0B4(MagLifePC *self, BedPad *pad)
{
    float stickX, stickY;
    float magnitude = pad->getStick(&stickX, &stickY);
    if (magnitude <= self->m_analog_stick_min) {
        return 0;
    }
    if (self->m_unkE0 == 0) {
        ror_assert(D_002EA9C0, 0x2AC, D_002EA9F8);
    }

    float turnStick = 0.0f;
    float dt = func_0011D720(self) * magnitude;
    float x = stickX;
    float absX = x;
    if (absX < 0.0f) {
        absX = -x;
    }
    const char *startMotion = 0;
    const char *motion;
    int forwardOrBackward = 0;
    if (absX / magnitude < self->m_unk1FC) {
        turnStick = x;
        int startIndex;
        int index;
        if (self->m_unkE0 == 1) {
            startIndex = self->m_health_stat;
            index = startIndex;
        } else {
            if (self->m_unkE0 != 2) {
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
                startMotion = (startIndex + D_00297240)->m_startForward;
            }
            motion = (index + D_00297240)->m_forward;
        } else {
            if (startIndex >= 0) {
                startMotion = (startIndex + D_00297240)->m_startBackward;
            }
            motion = D_00297240[index].m_backward;
        }
        forwardOrBackward = 1;
    } else if (self->m_unkDC == 0) {
        if (x > 0.0f) {
            motion = D_00297240[self->m_health_stat].m_right;
        } else {
            motion = D_00297240[self->m_health_stat].m_left;
        }
    } else if (x > 0.0f) {
        motion = D_002EAA38;
    } else {
        motion = D_002EAA48;
    }

    if (startMotion != 0) {
        func_0011D7C0(self, startMotion, 6, motion, -1, dt * 0.01666669361293316f);
    } else {
        func_0011D7C0(self, motion, 5, 0, -1, dt * 0.01666669361293316f);
    }

    DogActor *actor = self->m_actor;
    DogVector move;
    move.m_z = 0.0f;
    move.m_y = 0.0f;
    float rot = 0.0f;
    DogVector abs;
    float animTurn;
    if (actor->func_0010DB18() < 0) {
        float t = self->m_actor->func_0010DA80();
        if (t >= 0.0f) {
            self->m_actor->func_00109348(t, t + 2.0f * dt, move, &animTurn, &abs);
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
        turn = turnStick * self->m_unk204;
        vry = actor->func_0010A650();
    } else {
        vry = actor->m_base_rot.m_y;
    }
    if (!(vry >= -DOG_PI && vry < DOG_PI)) {
        ror_assert(D_002EA9C0, 0x33E, D_002EAA58);
    }
    vecTurnY(&delta->m_x, vry);
    func_0011EE00(self, delta, rot, 0.0f);
    self->m_actor->addRotY(turn);
    self->m_actor->func_0010E7DC(turn);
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

extern "C" void func_0011F4A8(MagLifePC *pc, const char *theTurnMotion, const char *theMotion,
                                const char *theOtherMotion, float theRotY, float thePlyY, float theDt)
{
    register MagLifePC *self PS2_REG("$17") = pc;
    const char *motion = theOtherMotion;
    if (!((-DOG_PI <= theRotY) && (theRotY < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x418, "(-DOG_PI <= theRotY) && (theRotY < DOG_PI)");
    }
    if (!((-DOG_PI <= thePlyY) && (thePlyY < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x419, "(-DOG_PI <= thePlyY) && (thePlyY < DOG_PI)");
    }

    float ry = theRotY - thePlyY;
    int usePlyY = 0;
    if (ry < -DOG_PI) {
        ry += DOG_PI2;
    }
    if (ry >= DOG_PI) {
        ry -= DOG_PI2;
    }
    if (!((-DOG_PI <= ry) && (ry < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x422, "(-DOG_PI <= ry) && (ry < DOG_PI)");
    }

    if (-3.1384511f < ry && ry < 3.1384511f) {
        if (ry > 0.19999999f) {
            ry = 0.19999999f;
        }
        if (ry < -0.19999999f) {
            ry = -0.19999999f;
        }
        self->m_actor->addRotY(ry);
        motion = theTurnMotion;
        self->m_actor->func_0010E7DC(ry);
    } else {
        usePlyY = 1;
    }

    if (func_0011F4A0(self, self->m_actor->getMotionNo()) == 0) {
        int result;
        if (motion != 0) {
            if (usePlyY) {
                result = func_0011D7C0(self, motion, 2, theMotion, -1, theDt * 0.01666669361293316f);
            } else {
                result = func_0011D7C0(self, motion, 6, theMotion, -1, theDt * 0.01666669361293316f);
            }
        } else {
            result = func_0011D7C0(self, theMotion, 5, 0, -1, theDt * 0.01666669361293316f);
        }
        if (result >= 0) {
            func_0011DF7C(self);
        }
    }

    DogActor *actor = self->m_actor;
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    DogVector abs;
    if (actor->func_0010DB18() < 0) {
        float t = self->m_actor->func_0010DA4C();
        if (t >= 0.0f) {
            self->m_actor->func_00109348(t * 2.0f, (t + theDt) * 2.0f, move, &turn, &abs);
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
    func_0011EE00(self, &move, rot, turn);
}

extern "C" void func_0011F884(MagLifePC *arg0, const char *theMotion, float theRotY, float theDt)
{
    if (!((theRotY >= -DOG_PI) && (theRotY < DOG_PI))) {
        ror_assert(D_002EA9C0, 0x48C, "(theRotY >= -DOG_PI) && (theRotY < DOG_PI)");
    }
    if (func_0011D7C0(arg0, theMotion, 0x45, 0, 5, theDt * 0.01666669361293316f) >= 0) {
        func_0011DF7C(arg0);
    }
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    DogVector abs;
    if (arg0->m_actor->func_0010DB18() < 0) {
        float t = arg0->m_actor->func_0010DA4C();
        if (t >= 0.0f) {
            arg0->m_actor->func_00109348(t * 2.0f, (t + theDt) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
    }
    move.m_y = 0.0f;
    move.m_w = 1.0f;
    vecTurnY(&move.m_x, theRotY);
    func_0011EE00(arg0, &move, rot, turn);
}

extern "C" int func_0011F9F8(MagLifePC *self, BedPad *pad)
{
    if (self->m_unkDC != 0) {
        ror_assert(D_002EA9C0, 0x4D5, "m_attack_stat == ATK_STAT_NONE");
    }
    float x, y;
    pad->getStick(&x, &y);
    if (self->m_unk114 > self->m_unk20C) {
        DogVector dir;
        dir.m_y = 0.0f;
        dir.m_x = x;
        dir.m_w = 1.0f;
        dir.m_z = -y;
        DogVector rot;
        vecDirToRot(&dir.m_x, &rot.m_x);
        float yaw = rot.m_y;
        DogEntityEx *camera = &self->m_scene->m_soundTransform;
        const float *axis = camera->m_mat[2];
        camera->transform();
        DogVector front;
        front.set(axis);
        front.m_y = 0.0f;
        vecNormalize(&front.m_x);
        DogVector cameraRot;
        vecDirToRot(&front.m_x, &cameraRot.m_x);
        D_00297380 = yaw + cameraRot.m_y;
        if (D_00297380 < -DOG_PI) {
            D_00297380 += DOG_PI2;
        }
        if (D_00297380 >= DOG_PI) {
            D_00297380 -= DOG_PI2;
        }
    }

    float dt = func_0011D720(self);
    if (self->m_unkE0 == 0) {
        ror_assert(D_002EA9C0, 0x525, D_002EA9F8);
    }
    if (self->m_unkDC == 0) {
        int index, startIndex;
        const char *turnMotion;
        if (self->m_unkE0 == 1) {
            index = self->m_health_stat;
            startIndex = index;
            if (self->m_prev_move_input == 0) {
                turnMotion = "turn_r180";
            } else {
                turnMotion = "walk_turn_r180";
            }
        } else {
            if (self->m_unkE0 != 2) {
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
            startMotion = D_00297240[startIndex].m_startForward;
        } else {
            startMotion = 0;
        }
        register DogActor *actor PS2_REG("$2") = self->m_actor;
        register float rotY PS2_REG("$f12") = D_00297380;
        register float plyY PS2_REG("$f13") = actor->m_rot.m_y;
        register const char *forward PS2_REG("$6") = D_00297240[index].m_forward;
        func_0011F4A8(self, startMotion, forward, turnMotion, rotY, plyY, dt);
    } else {
        float yyy = D_00297380 + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x55D, D_002EAB88);
        }
        int py = (int)(yyy * 8.0f / DOG_PI);
        if (!(py >= 0 && py < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x560, D_002EABA8);
        }
        py = ((py + 1) / 2) & 7;
        yyy = self->m_actor->m_rot.m_y + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x565, D_002EAB88);
        }
        int ay = (int)(yyy * 8.0f / DOG_PI);
        if (!(ay >= 0 && ay < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x568, D_002EABC0);
        }
        ay = ((ay + 1) / 2) & 7;
        int index = (py - ay) & 7;
        const char *motion = D_00297388[index];
        float ppp = D_00297380 - D_002EAC38[index];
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
        func_0011F4A8(self, 0, motion, 0, rotY, plyY, dt);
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

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAC38);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EAC58);

extern "C" int func_0011FF10(MagLifePC *self, BedPad *pad)
{
    if (self->m_unkDC == 0) {
        ror_assert(D_002EA9C0, 0x681, "m_attack_stat != ATK_STAT_NONE");
    }
    float x, y;
    pad->getStick(&x, &y);
    if (self->m_unk114 > self->m_unk20C) {
        DogVector dir;
        dir.m_y = 0.0f;
        dir.m_x = x;
        dir.m_w = 1.0f;
        dir.m_z = -y;
        DogVector rot;
        vecDirToRot(&dir.m_x, &rot.m_x);
        float yaw = rot.m_y;
        DogEntityEx *camera = &self->m_scene->m_soundTransform;
        const float *axis = camera->m_mat[2];
        camera->transform();
        DogVector front;
        front.set(axis);
        front.m_y = 0.0f;
        vecNormalize(&front.m_x);
        DogVector cameraRot;
        vecDirToRot(&front.m_x, &cameraRot.m_x);
        D_002973A8 = yaw + cameraRot.m_y;
        if (D_002973A8 < -DOG_PI) {
            D_002973A8 += DOG_PI2;
        }
        if (D_002973A8 >= DOG_PI) {
            D_002973A8 -= DOG_PI2;
        }
    }

    float dt = func_0011D720(self);
    int moveState = self->m_unkE0;
    register int result PS2_REG("$2") = 0;
    if (moveState != 0) {
        float yyy = D_002973A8 + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x707, D_002EAB88);
        }
        int py = (int)(yyy * 8.0f / DOG_PI);
        if (!(py >= 0 && py < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x70A, D_002EABA8);
        }
        py = ((py + 1) / 2) & 7;
        float tmpry = self->m_actor->m_rot.m_y;
        if (!(-DOG_PI <= tmpry && tmpry < DOG_PI)) {
            ror_assert(D_002EA9C0, 0x70F, "-DOG_PI <= tmpry && tmpry < DOG_PI");
        }
        yyy = self->m_actor->m_rot.m_y + DOG_PI;
        if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
            ror_assert(D_002EA9C0, 0x711, D_002EAB88);
        }
        int ay = (int)(yyy * 8.0f / DOG_PI);
        if (!(ay >= 0 && ay < 8 * 2)) {
            ror_assert(D_002EA9C0, 0x714, D_002EABC0);
        }
        ay = ((ay + 1) / 2) & 7;
        int index = (py - ay) & 7;
        const char *motion = D_002973B0[index];
        D_006646B4 = D_002973A8 - D_002EACC0[index];
        if (D_006646B4 < -DOG_PI) {
            D_006646B4 += DOG_PI2;
        }
        if (D_006646B4 >= DOG_PI) {
            D_006646B4 -= DOG_PI2;
        }
        if (!(D_006646B4 >= -DOG_PI && D_006646B4 < DOG_PI)) {
            ror_assert(D_002EA9C0, 0x729, D_002EAC58);
        }
        D_006646B0 = dt;
        func_0011F884(self, motion, D_006646B4, dt);
        result = 1;
    }
    return result;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifepcmove", D_002EACC0);

extern "C" int func_001203A0(MagLifePC *self, BedPad *pad)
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
    int py = (int)(yyy * 4.0f / DOG_PI);
    if (!(py >= 0 && py < 4 * 2)) {
        ror_assert(D_002EA9C0, 0x759, "py >= 0 && py < (4)*2");
    }
    py = ((py + 1) / 2) & 3;

    yyy = self->m_actor->m_rot.m_y + DOG_PI;
    if (!(yyy >= 0.0f && yyy < DOG_PI2)) {
        ror_assert(D_002EA9C0, 0x75E, D_002EAB88);
    }
    int ay = (int)(yyy * 8.0f / DOG_PI);
    if (!(ay >= 0 && ay < 8 * 2)) {
        ror_assert(D_002EA9C0, 0x761, D_002EABC0);
    }
    func_0011D7C0(self, D_002973D0[(py - (ay + 1) / 2) & 3], 5, 0, -1, 0.01666669361293316f);
    return 1;
}

extern "C" int func_0011F9F8(MagLifePC *, BedPad *);
extern "C" int func_0011FF10(MagLifePC *, BedPad *);
extern "C" int func_001203A0(MagLifePC *, BedPad *);
extern "C" int func_001205DC(MagLifePC *arg0, BedPad *arg1)
{
    int ret;
    if (arg0->m_unkF4 >= 0) {
        if (arg0->m_unkDC) {
            ret = func_0011FF10(arg0, arg1);
        } else {
            ret = func_0011F9F8(arg0, arg1);
        }
        return ret;
    } if (arg0->m_unkE0 == 0) {
        ret = 0;
        return ret;
    } else if ((unsigned int)(arg0->m_health_stat - 3) < 2U) {
        ret = func_001203A0(arg0, arg1);
    } else if (arg0->m_unkDC == 0)
    {
        ret = func_0011F9F8(arg0, arg1);
    }
    else
    {
        ret = func_0011FF10(arg0, arg1);
    }
    return ret;
}

extern "C" void func_00120668(MagLifePC *arg0)
{
    DogVector move;
    float rot = 0.0f;
    float turn = rot;
    if (arg0->m_actor->func_0010DB18() < 0) {
        float t = arg0->m_actor->func_0010DA4C();
        if (t >= 0.0f) {
            DogVector abs;
            arg0->m_actor->func_00109348(t * 2.0f, (t + 1.0f) * 2.0f, move, &turn, &abs);
            rot = abs.m_y;
        }
        move.m_w = 1.0f;
        float vry = arg0->m_actor->m_base_rot.m_y;
        if (!((vry >= -DOG_PI) && (vry < DOG_PI))) {
            ror_assert(D_002EA9C0, 0x7EB, D_002EAA58);
        }
        vecTurnY(&move.m_x, vry);
        arg0->m_actor->func_0010A038(move, rot, turn);
    }
}
