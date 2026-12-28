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

    D_006E9800.getInfo(&info, 0);
    return info.m_maxFree;
}

void printFreeMem()
{
    static const char msg[0x30] = "free mem   max/total/size   = %d/%d \n";
    BedMemoryInfo info;

    D_006E9800.getInfo(&info, 0);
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

extern "C" void cameraLookInit(TskCamera *self, void *arg1)
{
    TskCameraParam0 *param = (TskCameraParam0 *)arg1;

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

extern "C" void cameraShootTwo(TskCamera *, void *arg1)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    sceVu0FVECTOR v2;
    sceVu0FVECTOR v3;
    sceVu0FVECTOR v4;
    sceVu0FVECTOR v5;
    sceVu0FVECTOR v6;
    sceVu0FVECTOR v7;
    TskCameraParam1 *param = (TskCameraParam1 *)arg1;
    unsigned int oid0 = param->m_oid0;
    unsigned int oid1 = param->m_oid1;
    int flag = param->m_flag;

    gamGetPos(&D_007812C0, oid0, v3);
    gamGetPos(&D_007812C0, oid1, v4);
    sceVu0SubVector(v0, v4, v3);
    gamGetRot(&D_007812C0, oid0, v7);
    v7[1] = atan2f(v0[0], v0[2]);
    gamSetRot(&D_007812C0, oid0, v7);
    if (flag != 0) {
        gamGetRot(&D_007812C0, oid1, v7);
        v7[1] = atan2f(v0[0], v0[2]) + 3.1415918f;
        gamSetRot(&D_007812C0, oid1, v7);
    }
    memset(v7, 0, sizeof(v7));
    v7[0] = -0.2f;
    gamSetCameraMode(&D_007812C0, 1, 0, 0);
    gamGetPos(&D_007812C0, oid0, v5);
    gamGetRot(&D_007812C0, oid0, v6);

    sceVu0FVECTOR v8 = { 30.0f, 0.0f, 0.0f, 1.0f };
    float rotY = v6[1];
    v3[0] = (cosf(rotY) * v8[0]) + (sinf(rotY) * v8[2]) + v5[0];
    v3[1] = v8[1] + v5[1];
    v3[2] = (-sinf(rotY) * v8[0]) + (cosf(rotY) * v8[2]) + v5[2];

    gamGetPos(&D_007812C0, oid1, v4);
    v3[1] -= 160.0f;
    v4[1] -= 160.0f;
    sceVu0SubVector(v0, v3, v4);
    sceVu0ScaleVector(v1, v0, 0.0f);
    sceVu0SubVector(v4, v4, v1);
    sceVu0Normalize(v1, v0);
    sceVu0ScaleVector(v1, v1, -70.0f);
    sceVu0SubVector(v8, v3, v1);
    sceVu0SubVector(v2, v4, v8);

    DogModelHit hit;
    hit.m_node = -1;
    DogVector from(v8);
    DogVector to(v1);
    MagSystem *sys = &D_006E9840;
    float r = sceneCollideSegment(&sys->m_scene, &hit, &from, &to, 0);
    if (r >= 0.0f && r <= 1.0f) {
        sceVu0Normalize(v1, v2);
        sceVu0ScaleVector(v1, v1, 15.0f);
        sceVu0AddVector(v8, v8, v1);
    }

    DogEntityEx *sound = (DogEntityEx *)D_006FBD80.getCamera();
    sound->setPos(v8);
    v7[1] = atan2f(v2[0], v2[2]);
    sound->setRot(v7);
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
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    MagSystem *sys = &D_006E9840;
    BedPad *pad = &sys->m_pad[0];
    float dy = pad->getLeftY() * self->m_lookSpeed;
    float dx = pad->getLeftX() * self->m_lookSpeed;
    float x = self->m_lookPitch - dy;
    float y;

    self->m_lookPitch = (x < self->m_vec30.f[0]) ? self->m_vec30.f[0]
                  : (self->m_vec40.f[0] < x) ? self->m_vec40.f[0] : x;

    y = self->m_lookAngles[0] + dx;
    self->m_lookAngles[0] = (y < self->m_vec30.f[1]) ? self->m_vec30.f[1]
                     : (self->m_vec40.f[1] < y) ? self->m_vec40.f[1] : y;

    self->m_vec70.f[0] += ((float)rand() / 2147483520.0f - 0.5f) * 0.01f;
    self->m_vec70.f[1] += ((float)rand() / 2147483520.0f - 0.5f) * 0.01f;

    sceVu0ScaleVectorXYZ(self->m_vec70.f, self->m_vec70.f, 0.9f);
    sceVu0ScaleVectorXYZ(v0, self->m_vec80.f, 0.85f);
    sceVu0ScaleVectorXYZ(v1, self->m_vec70.f, 0.1f);
    sceVu0AddVector(self->m_vec80.f, v0, v1);
    sceVu0ScaleVectorXYZ(v0, &self->m_lookAngles[3], 0.9f);
    sceVu0ScaleVectorXYZ(v1, &self->m_lookPitch, 0.1f);
    sceVu0AddVector(&self->m_lookAngles[3], v0, v1);
    sceVu0AddVector(v0, self->m_vec20.f, &self->m_lookAngles[3]);
    sceVu0AddVector(v0, v0, self->m_vec80.f);

    DogEntityEx *sound = (DogEntityEx *)D_006FBD80.getCamera();
    sound->m_rot.m_x = v0[0];
    sound->m_rot.m_y = v0[1];
    sound->m_rot.m_z = v0[2];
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
