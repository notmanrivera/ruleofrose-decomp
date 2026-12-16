#include "include_asm.h"
#include "unk/TskCamera.h"
#include "mag/magsystem.h"
#include "sdk/libvu0.h"
extern MagScene D_006FBD80;
extern "C" int rand(void);

struct TskCameraParam0 {
    int m_unk00;                        // +0x00
    float m_pos[3];                     // +0x04..+0x0F
    float m_target[3];                  // +0x10..+0x1B
    float m_up[3];                      // +0x1C..+0x27
    float m_unk28;                      // +0x28
};

extern int (TskCamera::*D_002FEFB0)();

extern "C" char vtbl_9TskCamera[] asm("_vt$9TskCamera");
extern "C" void func_001FBC6C(TskCamera *, void *);
extern "C" void func_001FBD2C(TskCamera *, void *);
extern "C" int func_001FC210(TskCamera *);
extern "C" int func_001FC46C();
void dbgPrintf(const char *, ...);      // unk/EventTestTask.h
extern "C" int Xiii_getInfo__9BedMemoryP13BedMemoryInfoi(int, int, int) asm("getInfo__9BedMemoryP13BedMemoryInfoi");
extern int D_006E9800;

int getFreeMem()
{
    int info[4];

    Xiii_getInfo__9BedMemoryP13BedMemoryInfoi((int)&D_006E9800, (int)info, 0);
    return info[0];
}

void printFreeMem()
{
    static const char msg[0x30] = "free mem   max/total/size   = %d/%d \n";
    int info[4];

    Xiii_getInfo__9BedMemoryP13BedMemoryInfoi((int)&D_006E9800, (int)info, 0);
    dbgPrintf(msg, info[0], info[1]);
}

extern "C" int func_001FBC0C(TskCamera *self, int mode, void *param)
{
    *(void **)self = vtbl_9TskCamera;
    self->m_mode = mode;
    switch (mode) {
    case 0:
        func_001FBC6C(self, param);
        break;
    case 1:
        func_001FBD2C(self, param);
        break;
    }
}

extern "C" void func_001FBC6C(TskCamera *self, void *arg1)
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
    self->m_unk10 = param->m_unk28;
    self->m_vec70.f[0] = self->m_vec70.f[1] = self->m_vec70.f[2] = self->m_vec70.f[3] = 0.0f;
    self->m_vec80.f[0] = self->m_vec80.f[1] = self->m_vec80.f[2] = self->m_vec80.f[3] = 0.0f;
    self->m_unk50 = self->m_unk54[0] = self->m_unk54[1] = self->m_unk54[2] = self->m_unk54[3] = self->m_unk54[4] = self->m_unk54[5] = self->m_unk54[6] = 0.0f;
}

INCLUDE_ASM("asm/nonmatchings/unk/TskCamera", func_001FBD2C);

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
        return func_001FC210(this);
    case 1:
        return func_001FC46C();
    }
    return (this->*m_func)();
}

extern "C" int func_001FC210(TskCamera *self)
{
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;
    MagSystem *sys = &D_006E9840;
    BedPad *pad = &sys->m_pad[0];
    float dy = pad->getLeftY() * self->m_unk10;
    float dx = pad->getLeftX() * self->m_unk10;
    float x = self->m_unk50 - dy;
    float y;

    self->m_unk50 = (x < self->m_vec30.f[0]) ? self->m_vec30.f[0]
                  : (self->m_vec40.f[0] < x) ? self->m_vec40.f[0] : x;

    y = self->m_unk54[0] + dx;
    self->m_unk54[0] = (y < self->m_vec30.f[1]) ? self->m_vec30.f[1]
                     : (self->m_vec40.f[1] < y) ? self->m_vec40.f[1] : y;

    self->m_vec70.f[0] += ((float)rand() / 2147483520.0f - 0.5f) * 0.01f;
    self->m_vec70.f[1] += ((float)rand() / 2147483520.0f - 0.5f) * 0.01f;

    sceVu0ScaleVectorXYZ(self->m_vec70.f, self->m_vec70.f, 0.9f);
    sceVu0ScaleVectorXYZ(v0, self->m_vec80.f, 0.85f);
    sceVu0ScaleVectorXYZ(v1, self->m_vec70.f, 0.1f);
    sceVu0AddVector(self->m_vec80.f, v0, v1);
    sceVu0ScaleVectorXYZ(v0, &self->m_unk54[3], 0.9f);
    sceVu0ScaleVectorXYZ(v1, &self->m_unk50, 0.1f);
    sceVu0AddVector(&self->m_unk54[3], v0, v1);
    sceVu0AddVector(v0, self->m_vec20.f, &self->m_unk54[3]);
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

INCLUDE_RODATA("asm/nonmatchings/unk/TskCamera", D_002FEFB0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskCamera", D_002FEFC0);

INCLUDE_RODATA("asm/nonmatchings/unk/TskCamera", D_002FEFD0);
