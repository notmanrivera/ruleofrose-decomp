#include "include_asm.h"
#include "unk/TskMtnMove.h"
#include "mag/magsystem.h"
#include "game/gamtrg.h"
#include "game/gamman.h"

#include "dog/dogactor.h"
#include "unk/001D1BEC.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/string.h"
struct GamStatOut;
extern "C" int gamFindHit(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
extern "C" int objCanStandAt(ObjStat *, float *);
inline void *operator new(unsigned int, void *place) { return place; }
extern "C" int sceneGetMotionNo(MagScene *, int);
extern "C" void sceneSetMotionSpeed(MagScene *, int, float);
extern "C" float sceneGetMotionLength(MagScene *, int, int);
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
extern int (TskMtnMove::* const D_002FD940)();
extern int (TskMtnMove::* const s_mtnMoveTravelHitFunc)();
extern int (TskMtnMove::* const s_mtnMoveTravelFunc)();
extern int (TskMtnMove2::* const D_002FDA60)();
extern int (TskMtnMove2::* const s_mtnMoveAltTravelHitFunc)();
extern int (TskMtnMove2::* const s_mtnMoveAltTravelFunc)();

extern "C" float sceneGetMotionSpeed(MagScene *, int);
extern "C" void achrSetValue(ACHRstat *, int, void *);


static inline float normMtnAngle(float angle)
{
    if (angle < -3.1415926535897932384626433832795) {
        angle = angle + 6.283185307179586476925286766559;
    }
    if (angle > 3.1415926535897932384626433832795) {
        angle = angle - 6.283185307179586476925286766559;
    }
    if (angle < -3.1415926535897932384626433832795 || angle > 3.1415926535897932384626433832795) {
        angle = 0.0f;
    }
    return angle;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FD940);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", s_mtnMoveTravelHitFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", s_mtnMoveTravelFunc);

extern "C" void mtnMoveInit(TskMtnMove *self, int chrNo, int mtnNo, int blendFlag, int packFlags, int oidArg, float fparg0, float fparg1)
{
    register float angle PS2_REG("$f20") = fparg1;
    float rot[4];
    new (self) TskMtnMove;
    self->m_chrID = chrNo;
    self->m_mtnNo = mtnNo;
    self->m_unk68 = (float)packFlags;
    self->m_oid = oidArg;
    self->m_unk78 = fparg0;
    self->m_flags = 0;

    if ((short)self->m_chrID == -1) {
        self->m_func = D_002FD940;
        return;
    }

    int kind = (oidArg >> 23) & 0x1F;
    MagScene *scene = g_magSystem.getScene();
    if (self->m_mtnNo != sceneGetMotionNo(scene, chrNo)) {
        DogActor *act = &scene->m_actor[self->m_chrID];
        if (kind != 2) {
            act->changeMotion(self->m_mtnNo, packFlags >> 8, fparg0, packFlags & 0xFF, (blendFlag != -1) ? blendFlag : 0);
        } else {
            act->changeMotion(self->m_mtnNo, packFlags >> 8, fparg0, packFlags & 0xFF, blendFlag);
        }
    }

    MagScene *scene2 = g_magSystem.getScene();
    float motSpeed = fparg0 / 0.016666666f;
    self->m_speedScale = motSpeed;
    sceneSetMotionSpeed(scene2, self->m_chrID, motSpeed);
    self->m_length = sceneGetMotionLength(scene2, self->m_chrID, self->m_mtnNo) * 120.0f;
    int chrID = self->m_chrID;
    DogActor *actor = &scene2->m_actor[chrID];
    self->m_yaw = actor->m_base_rot.m_y;

    if (blendFlag < 0) {
        if (angle >= 32769.0f) {
            rot[0] = actor->m_rot.m_x;
            rot[1] = actor->m_rot.m_y;
            rot[2] = actor->m_rot.m_z;
        } else {
            angle = normMtnAngle(angle);
            rot[1] = angle;
            rot[0] = 0.0f;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
            g_magSystem.setActorRot(chrID, rot);
        }
        self->m_yaw = rot[1];
    } else {
        if (actor->getMotionFrame120() < 0.001f) {
            angle = normMtnAngle(angle);
            rot[1] = angle;
            rot[0] = 0.0f;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
        } else {
            DogActor *sceneActor = &scene2->m_actor[self->m_chrID];
            rot[0] = sceneActor->m_rot.m_x;
            rot[1] = sceneActor->m_rot.m_y;
            rot[2] = sceneActor->m_rot.m_z;
            self->m_yaw = rot[1];
        }
        DogActor *globalActor = &g_magSystem.m_scene.m_actor[self->m_chrID];
        rot[0] = globalActor->m_rot.m_x;
        rot[1] = globalActor->m_rot.m_y;
        rot[2] = globalActor->m_rot.m_z;
        self->m_yaw = rot[1];
    }

    unsigned int oid = self->m_oid;
    if (((oid >> 28) & 3) == 1) {
        self->m_obj = g_gamMan.getACHRstat(oid);
        self->m_actor = (DogActor *)gamGetActor(&g_gamMan, self->m_oid);
    } else {
        self->m_obj = 0;
        self->m_actor = 0;
    }

    ACHRstat *obj = (ACHRstat *)self->m_obj;
    if (obj != 0) {
        if ((obj->checkFlg(0x40) && !obj->checkFlg(0x80)) || obj->checkFlg(0x04000000)) {
            self->m_func = s_mtnMoveTravelHitFunc;
            return;
        }
    }
    self->m_func = s_mtnMoveTravelFunc;
}

void TskMtnMove::term()
{
}

int TskMtnMove::exec(int, int, void *)
{
    return (this->*m_func)();
}

void TskMtnMove::pause(bool paused)
{
    float motSpeed;
    int oid = 0;

    if (g_gamMan.m_pc != 0) {
        oid = g_gamMan.m_pc->m_oid;
    }
    if (m_oid == oid) {
        return;
    }
    if (paused) {
        motSpeed = sceneGetMotionSpeed(g_magSystem.getScene(), m_chrID);
        if (!(m_flags & 2)) {
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
            }
            if (m_obj != 0) {
                achrSetValue((ACHRstat *)m_obj, 0x1201, &motSpeed);
            }
        }
        m_flags |= 2;
    } else {
        motSpeed = 0.016666666f;
        if (m_flags & 2) {
            if (m_obj != 0) {
                achrGetValue((ACHRstat *)m_obj, 0x1201, &motSpeed);
            }
            if ((motSpeed < 0.0f) ? (-motSpeed < 0.001f) : (motSpeed < 0.001f)) {
                motSpeed = 0.016666666f;
            }
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = motSpeed;
            }
        }
        m_flags &= ~2;
    }
}

static inline float wrapMtnAngle(float angle)
{
    if (angle < -3.1415926535897932384626433832795) {
        angle = angle + 6.283185307179586476925286766559;
    }
    if (angle > 3.1415926535897932384626433832795) {
        angle = angle - 6.283185307179586476925286766559;
    }
    return angle;
}

extern "C" int mtnMoveTravel(TskMtnMove *self)
{
    float turnDelta;
    MagScene *scene = g_magSystem.getScene();
    float motSpeed = sceneGetMotionSpeed(scene, self->m_chrID);
    float time = scene->m_actor[self->m_chrID].getMotionFrame120();

    if (time < 0.0f || (self->m_flags & 2) || motSpeed <= 0.0000001f || !(time < self->m_length)) {
        goto exitMove;
    }

    self->m_chrID = gamGetChrID(&g_gamMan, self->m_oid);
    if (self->m_chrID == -1) {
        return 1;
    }
    if (g_magSystem.getActorAuxMove(self->m_chrID, time, time + self->m_speedScale * 2.0f, *(DogVector *)&self->m_vec40, &turnDelta, (DogVector *)&self->m_vec30) != 0) {
        if (self->m_flags & 1) {
            return 0;
        }
        self->m_vec40.f[1] = 0.0f;
        self->m_vec40.f[3] = 1.0f;
        self->m_vec50.f[0] = self->m_vec40.f[0] * cosf(wrapMtnAngle(-self->m_yaw)) - self->m_vec40.f[2] * sinf(wrapMtnAngle(-self->m_yaw));
        self->m_vec50.f[2] = self->m_vec40.f[0] * sinf(wrapMtnAngle(-self->m_yaw)) + self->m_vec40.f[2] * cosf(wrapMtnAngle(-self->m_yaw));
        self->m_vec50.f[3] = 1.0f;
        self->m_vec50.f[1] = 0.0f;
        g_magSystem.moveActorBy(self->m_chrID, *(DogVector *)&self->m_vec50, self->m_vec30.f[1], turnDelta);
    }
exitMove:
    self->m_unk70 = self->m_yaw;
    return 0;
}

extern "C" int mtnMoveTravelHit(TskMtnMove *self)
{
    float turnDelta;
    TskVec4 zeroMove;
    register MagScene *scene PS2_REG("$16") = &g_magSystem.m_scene;

    memset(&zeroMove, 0, sizeof(zeroMove));
    float time = scene->m_actor[self->m_chrID].getMotionFrame120();
    float motSpeed = sceneGetMotionSpeed(scene, self->m_chrID);

    if (time < 0.001f || (self->m_flags & 2) || (motSpeed < 0.0f ? motSpeed >= -0.0000001f : motSpeed <= 0.0000001f)) {
        self->m_yaw = self->m_actor->getCurRotY();
    } else if (time < self->m_length && !(self->m_flags & 1)) {
        self->m_chrID = gamGetChrID(&g_gamMan, self->m_oid);
        if (self->m_chrID != -1) {
            if (g_magSystem.getActorAuxMove(self->m_chrID, time, time + self->m_speedScale * 2.0f, *(DogVector *)&self->m_vec40, &turnDelta, (DogVector *)&self->m_vec30) != 0) {
                self->m_vec40.f[1] = 0.0f;
                self->m_vec40.f[3] = 1.0f;
                if (self->m_yaw < -3.1415926535897932384626433832795 || self->m_yaw > 3.1415926535897932384626433832795) {
                    float ang = self->m_yaw;
                    if (ang < -3.1415926535897932384626433832795) {
                        ang = ang + 6.283185307179586476925286766559;
                    }
                    if (ang > 3.1415926535897932384626433832795) {
                        ang = ang - 6.283185307179586476925286766559;
                    }
                    self->m_yaw = ang;
                    if (ang < -3.1415926535897932384626433832795 || ang > 3.1415926535897932384626433832795) {
                        self->m_yaw = 0.0f;
                    }
                }
                self->m_vec50.f[0] = self->m_vec40.f[0] * cosf(wrapMtnAngle(-self->m_yaw)) - self->m_vec40.f[2] * sinf(wrapMtnAngle(-self->m_yaw));
                self->m_vec50.f[2] = self->m_vec40.f[0] * sinf(wrapMtnAngle(-self->m_yaw)) + self->m_vec40.f[2] * cosf(wrapMtnAngle(-self->m_yaw));
                self->m_vec50.f[1] = 0.0f;
                self->m_vec50.f[3] = 1.0f;
                objGetPos((ObjStat *)self->m_obj, self->m_vec20.f);
                self->m_vec20.f[0] += self->m_vec50.f[0];
                self->m_vec20.f[2] += self->m_vec50.f[2];
                if (gamFindHit(&g_gamMan, (const u_long128 *)self->m_vec20.f, self->m_oid, 0, 0, 0) != 0) {
                    g_magSystem.moveActorBy(self->m_chrID, *(DogVector *)&zeroMove, self->m_vec30.f[1], turnDelta);
                } else if (objCanStandAt((ObjStat *)self->m_obj, self->m_vec20.f) == 0) {
                    g_magSystem.moveActorBy(self->m_chrID, *(DogVector *)&zeroMove, self->m_vec30.f[1], turnDelta);
                } else {
                    g_magSystem.moveActorBy(self->m_chrID, *(DogVector *)&self->m_vec50, self->m_vec30.f[1], turnDelta);
                }
            }
        }
    }
    self->m_unk70 = self->m_yaw;
    return 0;
}

int TskMtnMove::isMotionDone()
{
    return g_magSystem.m_scene.m_actor[m_chrID].isMotionRunning() == 0;
}

extern "C" int func_001E8FBC()
{
    return 1;
}

extern "C" void mtnMove2Init(TskMtnMove2 *self, int chrNo, int mtnNo, int blendFlag, int packFlags, unsigned int oid, float fparg0)
{
    new (self) TskMtnMove2;
    self->m_chrID = chrNo;
    self->m_mtnNo = mtnNo;
    self->m_unk58 = (float)packFlags;
    self->m_oid = oid;
    self->m_unk68 = fparg0;
    self->m_flags = 0;
    self->m_unkC4 = 0;

    if ((short)self->m_chrID == -1) {
        self->m_func = D_002FDA60;
        return;
    }

    if (((oid >> 28) & 3) == 1) {
        self->m_obj = g_gamMan.getACHRstat(oid);
        self->m_actor = (DogActor *)gamGetActor(&g_gamMan, self->m_oid);
    } else {
        self->m_obj = 0;
        self->m_actor = 0;
    }

    MagScene *scene = g_magSystem.getScene();
    if (self->m_mtnNo != sceneGetMotionNo(scene, self->m_chrID)) {
        self->m_actor->changeMotion(self->m_mtnNo, packFlags >> 8, fparg0, packFlags & 0xFF, blendFlag);
        self->m_flags |= 4;
    }

    float motSpeed = fparg0 / 0.016666666f;
    self->m_speedScale = motSpeed;
    sceneSetMotionSpeed(scene, self->m_chrID, motSpeed);
    self->m_length = sceneGetMotionLength(scene, self->m_chrID, self->m_mtnNo) * 120.0f;
    self->m_unk5C = scene->m_actor[self->m_chrID].m_base_rot.m_y;

    ACHRstat *obj = (ACHRstat *)self->m_obj;
    if (obj != 0) {
        if ((obj->checkFlg(0x40) && !obj->checkFlg(0x80)) || obj->checkFlg(0x04000000)) {
            self->m_radius = gamGetRadius(&g_gamMan, self->m_oid, 0);
            self->m_func = s_mtnMoveAltTravelHitFunc;
            return;
        }
    }
    self->m_func = s_mtnMoveAltTravelFunc;
}

void TskMtnMove2::term()
{
}

int TskMtnMove2::exec(int, int, void *)
{
    return (this->*m_func)();
}

void TskMtnMove2::pause(bool paused)
{
    float motSpeed;
    int oid = 0;

    if (g_gamMan.m_pc != 0) {
        oid = g_gamMan.m_pc->m_oid;
    }
    if (m_oid == oid) {
        return;
    }
    if (paused) {
        motSpeed = sceneGetMotionSpeed(g_magSystem.getScene(), m_chrID);
        if (!(m_flags & 2)) {
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
            }
            if (m_obj != 0) {
                achrSetValue((ACHRstat *)m_obj, 0x1201, &motSpeed);
            }
        }
        m_flags |= 2;
    } else {
        motSpeed = 0.016666666f;
        if (m_flags & 2) {
            if (m_obj != 0) {
                achrGetValue((ACHRstat *)m_obj, 0x1201, &motSpeed);
            }
            if ((motSpeed < 0.0f) ? (-motSpeed < 0.001f) : (motSpeed < 0.001f)) {
                motSpeed = 0.016666666f;
            }
            if (m_actor != 0) {
                m_actor->m_motion_now.m_main.m_speed = motSpeed;
            }
        }
        m_flags &= ~2;
    }
}

extern "C" int mtnMove2Travel(TskMtnMove2 *self)
{
    float turn;
    DogVector zero;
    zero.m_y = 0.0f;
    zero.m_z = 0.0f;

    MagScene *scene = g_magSystem.getScene();
    float motSpeed = sceneGetMotionSpeed(scene, self->m_chrID);
    float time = scene->m_actor[self->m_chrID].getMotionFrame120();

    if (time < 0.0f || (self->m_flags & 2) || (motSpeed < 0.0f ? motSpeed >= -0.0000001f : motSpeed <= 0.0000001f)) {
        if (self->m_actor->getAuxMove(time, time + self->m_speedScale * 2.0f, self->m_auxMove, &turn, &self->m_absRot) != 0) {
            self->m_actor->moveBy(zero, self->m_absRot.m_y, turn);
        }
    } else if (time < self->m_length) {
        self->m_chrID = gamGetChrID(&g_gamMan, self->m_oid);
        if (self->m_chrID == -1) {
            return 1;
        }
        if (self->m_actor->getAuxMove(time, time + self->m_speedScale * 2.0f, self->m_auxMove, &turn, &self->m_absRot) != 0) {
            if (self->m_flags & 1) {
                return 0;
            }
            sceVu0FMATRIX mat;
            self->m_auxMove.m_w = 1.0f;
            self->m_auxMove.m_y = 0.0f;
            float rotY = self->m_actor->m_base_rot.m_y;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, rotY);
            sceVu0ApplyMatrix(&self->m_auxMove.m_x, mat, &self->m_auxMove.m_x);
            self->m_actor->moveBy(self->m_auxMove, self->m_absRot.m_y, turn);
        }
    }
    self->m_unk60 = self->m_unk5C;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA60);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", s_mtnMoveAltTravelHitFunc);

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", s_mtnMoveAltTravelFunc);

#include "unk/TskMsgMan.h"
#include "game/gamsnd.h"
struct GamStatOut;
extern GamTaskMan g_gamTaskMan;
extern "C" int gamFindHit(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
extern "C" int objCanStandAt(ObjStat *, float *);
extern "C" int mtnMove2TravelHit(TskMtnMove2 *self)
{
    TskVec4 probePos[2];
    float turnDelta;
    GamStatOut hitStat;
    DogVector zeroMove;
    sceVu0FMATRIX mat;
    int hit = 0;

    MagScene *scene = g_magSystem.getScene();
    zeroMove.m_y = 0.0f;
    zeroMove.m_z = 0.0f;
    float motSpeed = sceneGetMotionSpeed(scene, self->m_chrID);
    float time = scene->m_actor[self->m_chrID].getMotionFrame120();
    turnDelta = 0.0f;

    if (time < 0.0f || (self->m_flags & 2) || (motSpeed < 0.0f ? motSpeed >= -0.0000001f : motSpeed <= 0.0000001f)) {
        self->m_unk5C = self->m_actor->getCurRotY();
    } else if (time < self->m_length && !(self->m_flags & 1)) {
        self->m_chrID = gamGetChrID(&g_gamMan, self->m_oid);
        if (self->m_chrID != -1) {
            if (self->m_actor->getAuxMove(time, time + self->m_speedScale * 2.0f, self->m_auxMove, &turnDelta, &self->m_absRot) != 0) {
                objGetPos((ObjStat *)self->m_obj, self->m_vec70.f);
                self->m_auxMove.m_y = 0.0f;
                self->m_auxMove.m_w = 1.0f;
                if (objGetNodePos(self->m_oid, self->m_vec20.f, "Bip01 Spine1") == 0) {
                    objGetPos((ObjStat *)self->m_obj, self->m_vec20.f);
                }
                self->m_vec20.f[0] += self->m_auxMove.m_x;
                self->m_vec20.f[2] += self->m_auxMove.m_z;

                float rotY = self->m_actor->m_base_rot.m_y;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, rotY);
                sceVu0ApplyMatrix(&self->m_auxMove.m_x, mat, &self->m_auxMove.m_x);

                float x = self->m_vec20.f[0];
                float stepX = self->m_auxMove.m_x;
                float z = self->m_vec20.f[2];
                float stepZ = self->m_auxMove.m_z;
                float padX = self->m_radius * 1.25f;
                float padZ = padX;
                probePos[0].f[0] = x + stepX;
                probePos[0].f[1] = 0.0f;
                probePos[0].f[2] = z + stepZ;
                if (stepX < 0.0f) {
                    padX = -padX;
                }
                if (stepZ < 0.0f) {
                    padZ = -padZ;
                }
                probePos[1].f[0] = x + padX;
                probePos[1].f[1] = 0.0f;
                probePos[1].f[2] = z + padZ;
                if (padX < 0.0f) {
                    // compiled out; only this later use of rx shows, in the register it shares with rz
                }

                if (gamFindHit(&g_gamMan, (const u_long128 *)probePos, self->m_oid, 0, 1, &hitStat) != 0
                    && (((ACHRstat *)self->m_obj)->m_flg & 0x40)) {
                    hit = 1;
                    sceVu0ApplyMatrix(&zeroMove.m_x, mat, &zeroMove.m_x);
                    self->m_actor->moveBy(zeroMove, self->m_absRot.m_y, turnDelta);
                } else if (objCanStandAt((ObjStat *)self->m_obj, probePos[1].f) == 0) {
                    hit = 1;
                    sceVu0ApplyMatrix(&zeroMove.m_x, mat, &zeroMove.m_x);
                    self->m_actor->moveBy(zeroMove, self->m_absRot.m_y, turnDelta);
                } else {
                    self->m_actor->moveBy(self->m_auxMove, self->m_absRot.m_y, turnDelta);
                }

                if (hit != 0) {
                    if (objGetNodePos(self->m_oid, self->m_vec20.f, "Bip01 Spine1") == 0) {
                        objGetPos((ObjStat *)self->m_obj, self->m_vec20.f);
                    }
                    if (gamFindHit(&g_gamMan, (const u_long128 *)self->m_vec20.f, self->m_oid, 0, 1, &hitStat) != 0
                        && taskIsAlive(&g_gamTaskMan, ((ACHRstat *)self->m_obj)->m_avoidTaskID) == 0) {
                        TskAvoidMove *task = new TskAvoidMove(self->m_oid, &hitStat, 8, 0x10, 0, 0);
                        taskAdd(&g_gamTaskMan, 1, -1, 1, 0, task, 0, &((ACHRstat *)self->m_obj)->m_avoidTaskID, 0x11);
                    }
                }
            }
        }
    }
    self->m_unk60 = self->m_unk5C;
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA88);
INCLUDE_RODATA("asm/nonmatchings/unk/TskMtnMove", D_002FDA98);

extern "C" int func_001E9A34()
{
    return 1;
}
