#include "include_asm.h"
#include "unk/TskCamera.h"
#include "mag/magsystem.h"
#include "sdk/libvu0.h"
#include "bed/bedmemory.h"
#include "game/gamstat.h"
extern MagScene D_006FBD80;
extern "C" int rand(void);

struct TskCameraParam0 {
    int m_unk00;                        // +0x00
    float m_pos[3];                     // +0x04..+0x0F
    float m_target[3];                  // +0x10..+0x1B
    float m_up[3];                      // +0x1C..+0x27
    float m_lookSpeed;                      // +0x28
};

extern int (TskCamera::*D_002FEFB0)();

#ifdef TARGET_PC
extern int _vt$9TskCamera;
#endif
extern "C" void cameraLookInit(TskCamera *, void *);
extern "C" void cameraShootTwo(TskCamera *, void *);
extern "C" int cameraLookStep(TskCamera *);
extern "C" int func_001FC46C();
void dbgPrintf(const char *, ...);      // unk/EventTestTask.h

int getFreeMem()
{
    BedMemoryInfo info;

    g_bedMemory.getInfo(&info, 0);
    return info.m_maxFree;
}

void printFreeMem()
{
    static const char msg[0x30] = "free mem   max/total/size   = %d/%d \n";
    BedMemoryInfo info;

    g_bedMemory.getInfo(&info, 0);
    dbgPrintf(msg, info.m_maxFree, info.m_totalFree);
}

extern "C" int cameraTaskInit(TskCamera *self, int mode, void *param)
{
    *(void **)self = (void *)&_vt$9TskCamera;
    self->m_mode = mode;
    switch (mode) {
    case 0:
        cameraLookInit(self, param);
        break;
    case 1:
        cameraShootTwo(self, param);
        break;
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}

extern "C" void cameraLookInit(TskCamera *self, void *rawParam)
{
    TskCameraParam0 *param = (TskCameraParam0 *)rawParam;

    self->m_unk0C = 0;
    self->m_func = D_002FEFB0;
    self->m_vec20.f[0] = param->m_pos[0];
    self->m_vec20.f[1] = param->m_pos[1];
    self->m_vec20.f[2] = param->m_pos[2];
    self->m_vec20.f[3] = 0.0f;
    self->m_vec30.f[0] = param->m_target[0];
    self->m_vec30.f[1] = param->m_target[1];
    self->m_vec30.f[2] = param->m_target[2];
    self->m_vec30.f[3] = 0.0f;
    self->m_vec40.f[0] = param->m_up[0];
    self->m_vec40.f[1] = param->m_up[1];
    self->m_vec40.f[2] = param->m_up[2];
    self->m_vec40.f[3] = 0.0f;
    self->m_lookSpeed = param->m_lookSpeed;
    self->m_vec70.f[0] = self->m_vec70.f[1] = self->m_vec70.f[2] = self->m_vec70.f[3] = 0.0f;
    self->m_vec80.f[0] = self->m_vec80.f[1] = self->m_vec80.f[2] = self->m_vec80.f[3] = 0.0f;
    self->m_lookPitch = self->m_lookAngles[0] = self->m_lookAngles[1] = self->m_lookAngles[2] = self->m_lookAngles[3] = self->m_lookAngles[4] = self->m_lookAngles[5] = self->m_lookAngles[6] = 0.0f;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskCamera", D_002FEFB0);

#include "game/gamman.h"
#include "mag/magscenecamera.h"
#include "sdk/math.h"
#include "sdk/string.h"

struct TskCameraParam1 {
    unsigned int m_oid0;                // +0x00
    unsigned int m_oid1;                // +0x04
    int m_flag;                         // +0x08
};

extern "C" void gamSetCameraMode(GamMan *, unsigned int, unsigned short, int);
extern "C" float atan2f(float, float);

extern "C" void cameraShootTwo(TskCamera *, void *rawParam)
{
    sceVu0FVECTOR deltaPos;
    sceVu0FVECTOR workVec;
    sceVu0FVECTOR lookVec;
    sceVu0FVECTOR posA;
    sceVu0FVECTOR posB;
    sceVu0FVECTOR basePos;
    sceVu0FVECTOR baseRot;
    sceVu0FVECTOR camRot;
    TskCameraParam1 *param = (TskCameraParam1 *)rawParam;
    unsigned int oid0 = param->m_oid0;
    unsigned int oid1 = param->m_oid1;
    int flag = param->m_flag;

    gamGetPos(&g_gamMan, oid0, posA);
    gamGetPos(&g_gamMan, oid1, posB);
    sceVu0SubVector(deltaPos, posB, posA);
    gamGetRot(&g_gamMan, oid0, camRot);
    camRot[1] = atan2f(deltaPos[0], deltaPos[2]);
    gamSetRot(&g_gamMan, oid0, camRot);
    if (flag != 0) {
        gamGetRot(&g_gamMan, oid1, camRot);
        camRot[1] = atan2f(deltaPos[0], deltaPos[2]) + 3.1415918f;
        gamSetRot(&g_gamMan, oid1, camRot);
    }
    memset(camRot, 0, sizeof(camRot));
    camRot[0] = -0.2f;
    gamSetCameraMode(&g_gamMan, 1, 0, 0);
    gamGetPos(&g_gamMan, oid0, basePos);
    gamGetRot(&g_gamMan, oid0, baseRot);

    sceVu0FVECTOR camPos = { 30.0f, 0.0f, 0.0f, 1.0f };
    float rotY = baseRot[1];
    posA[0] = (cosf(rotY) * camPos[0]) + (sinf(rotY) * camPos[2]) + basePos[0];
    posA[1] = camPos[1] + basePos[1];
    posA[2] = (-sinf(rotY) * camPos[0]) + (cosf(rotY) * camPos[2]) + basePos[2];

    gamGetPos(&g_gamMan, oid1, posB);
    posA[1] -= 160.0f;
    posB[1] -= 160.0f;
    sceVu0SubVector(deltaPos, posA, posB);
    sceVu0ScaleVector(workVec, deltaPos, 0.0f);
    sceVu0SubVector(posB, posB, workVec);
    sceVu0Normalize(workVec, deltaPos);
    sceVu0ScaleVector(workVec, workVec, -70.0f);
    sceVu0SubVector(camPos, posA, workVec);
    sceVu0SubVector(lookVec, posB, camPos);

    DogModelHit hit;
    hit.m_node = -1;
    DogVector from(camPos);
    DogVector toVec(workVec);
    MagSystem *sys = &g_magSystem;
    float hitFrac = sceneCollideSegment(&sys->m_scene, &hit, &from, &toVec, 0);
    if (hitFrac >= 0.0f && hitFrac <= 1.0f) {
        sceVu0Normalize(workVec, lookVec);
        sceVu0ScaleVector(workVec, workVec, 15.0f);
        sceVu0AddVector(camPos, camPos, workVec);
    }

    DogEntityEx *sound = (DogEntityEx *)D_006FBD80.getCamera();
    sound->setPos(camPos);
    camRot[1] = atan2f(lookVec[0], lookVec[2]);
    sound->setRot(camRot);
}

void TskCamera::init()
{
}

void TskCamera::term()
{
}

int TskCamera::exec(int, int, void *)
{
    switch (m_mode) {
    case 0:
        return cameraLookStep(this);
    case 1:
        return func_001FC46C();
    }
    return (this->*m_func)();
}

extern "C" int cameraLookStep(TskCamera *self)
{
    sceVu0FVECTOR vecA;
    sceVu0FVECTOR vecB;
    MagSystem *sys = &g_magSystem;
    BedPad *pad = &sys->m_pad[0];
    float deltaY = pad->getLeftY() * self->m_lookSpeed;
    float deltaX = pad->getLeftX() * self->m_lookSpeed;
    float nextPitch = self->m_lookPitch - deltaY;
    float nextYaw;

    self->m_lookPitch = (nextPitch < self->m_vec30.f[0]) ? self->m_vec30.f[0]
                  : (self->m_vec40.f[0] < nextPitch) ? self->m_vec40.f[0] : nextPitch;

    nextYaw = self->m_lookAngles[0] + deltaX;
    self->m_lookAngles[0] = (nextYaw < self->m_vec30.f[1]) ? self->m_vec30.f[1]
                     : (self->m_vec40.f[1] < nextYaw) ? self->m_vec40.f[1] : nextYaw;

    self->m_vec70.f[0] += ((float)rand() / 2147483520.0f - 0.5f) * 0.01f;
    self->m_vec70.f[1] += ((float)rand() / 2147483520.0f - 0.5f) * 0.01f;

    sceVu0ScaleVectorXYZ(self->m_vec70.f, self->m_vec70.f, 0.9f);
    sceVu0ScaleVectorXYZ(vecA, self->m_vec80.f, 0.85f);
    sceVu0ScaleVectorXYZ(vecB, self->m_vec70.f, 0.1f);
    sceVu0AddVector(self->m_vec80.f, vecA, vecB);
    sceVu0ScaleVectorXYZ(vecA, &self->m_lookAngles[3], 0.9f);
    sceVu0ScaleVectorXYZ(vecB, &self->m_lookPitch, 0.1f);
    sceVu0AddVector(&self->m_lookAngles[3], vecA, vecB);
    sceVu0AddVector(vecA, self->m_vec20.f, &self->m_lookAngles[3]);
    sceVu0AddVector(vecA, vecA, self->m_vec80.f);

    DogEntityEx *sound = (DogEntityEx *)D_006FBD80.getCamera();
    sound->m_rot.m_x = vecA[0];
    sound->m_rot.m_y = vecA[1];
    sound->m_rot.m_z = vecA[2];
    sound->normalizeRot();
    sound->m_dirty = 1;
    return 0;
}

extern "C" int func_001FC46C()
{
    return 0;
}

extern "C" int func_001FC474()
{
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/TskCamera", D_002FEFD0);
