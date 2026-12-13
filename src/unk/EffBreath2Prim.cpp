#include "include_asm.h"
#include "m2c.h"
#include "unk/EffBreath2Prim.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
struct EffCamAnimFrame {
    float x, y, z;
    float rx, ry, rz;
    float fov;
};
struct EffCamStub;
extern "C" void setRot__9DogEntityfff(EffCamStub *, float, float, float);
extern "C" void func_002373A8(void *, void *, void *);
extern "C" void func_00176CC8(void *, void *);

struct Param_f55c { float *sp10; float sp14; float sp18; float sp1C; int sp20; int sp24; int sp28; };
extern const EffVec4A8 D_002F2230;
extern "C" void func_00237340(void *) throw();
extern "C" void func_00237A40(void *, void *, void *) throw();
extern "C" void func_00237818(void *, void *, float) throw();
extern "C" void func_00237830(void *, void *, float) throw();
void effApplyAmbient(float *);        // unk/Eff0.cpp
extern "C" void func_0016AE00(void *, float) throw();
extern "C" int func_0021E428(int, void *) throw();
extern "C" int func_0021E690(int, void *, void *) throw();

struct Bg8Pair { long long a, b; };
extern const int D_002F2200;
extern const float D_002F2278[4];
extern const float D_002F2288[4];
extern const int D_002F2298[4];
extern "C" int func_0021B260(int, int);
extern "C" int func_0021B4F8(int, int);
extern "C" int func_0021B550(int, int, unsigned long long);
extern "C" int func_0021B5A0(int, int);
extern "C" int func_0021E488(int, void *);
extern "C" int func_0021E5A0(int, int, int);
extern "C" int func_0021E688(int);
extern "C" int func_0016F55C(EffBreath2Ground *, Param_f55c *);


struct EffCamStub {
    unsigned char m_pad0[0x40];
    float m_posX;                       // +0x40
    float m_posY;                       // +0x44
    float m_posZ;                       // +0x48
    unsigned char m_pad4C[0x4];
    float m_rotX;                       // +0x50
    float m_rotY;                       // +0x54
    float m_rotZ;                       // +0x58
    unsigned char m_pad5C[0x34];
    int m_dirty;                        // +0x90
    unsigned char m_pad94[0xAC];
    float m_fov;                        // +0x140
    void setPos(float x, float y, float z) { m_posX = x; m_posY = y; m_posZ = z; m_dirty = 1; }
};

struct Mat4_fda0 { EffVec4A8 x, y, z, w; };

class MagScene;
// mag/magscenecamera.h declares these; not included, it clashes with the
// local i3d declarations in this file.
extern "C" int func_0013D5AC__8MagScenePi(MagScene *, int *);
extern "C" void func_0013CAF0__8MagSceneii(MagScene *, int, int, int *);
extern "C" void func_0016F80C(EffCameraAnim1 *, int);
extern "C" void func_00237560(float *, float *, float *);
extern "C" void func_00237390(float *, float *, float);
extern "C" int func_0022B3D8(void *, int);
extern "C" int func_0022B6F8(void *);
extern "C" int func_0022B730(void *, int);
extern BedMemory D_006E9800;
extern "C" int Xii_strlen(int) asm("strlen");
extern "C" int func_0022AEC0(void *);
extern "C" void *func_0022AED8(void *, int);
extern "C" const char *func_0022AF08(void *, int);
extern "C" int Xiii_init__4Eff0P7Eff0Arg(Eff0 *, Eff0Arg *) asm("init__4Eff0P7Eff0Arg");
int effRand();                        // unk/Eff0.cpp
extern "C" void func_00237360(float *, float *, float);
extern "C" void func_002373D8(int, float *, int);
extern "C" void func_00237408(void *, const void *, const void *);
extern "C" void func_002375D8(float *, float *);
extern "C" void func_00237848(float *, float *, float);
extern "C" void func_002377D0(int, int, float *);
extern "C" float Xii_func_0016FF18(int, void *) asm("func_0016FF18");
extern int D_00298E08;
struct m2c_v94_10_i { char pad[148]; virtual void v1(); virtual int call(); };
extern "C" int func_00237580(...);

extern "C" int init__10EffBreath2P7Eff0Arg(EffBreath2 *arg0, EffBreath2Arg *arg1)
{
    if (!Xiii_init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_unk24 = arg1->m_unk10;
    arg0->m_unk28 = arg1->m_unk14;
    arg0->m_unk4C = arg1->m_unk34;
    arg0->m_unk2C = arg1->m_unk18;
    arg0->m_unk30 = arg1->m_unk1C;
    arg0->m_unk34 = arg1->m_unk20;
    arg0->m_color = arg1->m_color;
    int rnd = effRand();
    arg0->m_unk48 = 0;
    arg0->m_unk50 = rnd;
    return 1;
}

extern "C" int EffBreath2__vfunc_05(EffBreath2 *arg0)
{
    int frame = arg0->m_unk48 + 1;
    arg0->m_unk48 = frame;
    if ((0xDA >> (frame & 7)) & 1) {
        EffVec4A8 dir;
        EffVec4A8 tmp;
        float mat[4][4] __attribute__((aligned(8)));
        EffBreath2PrimArg param;
        float rx = (0.26179937f - ((float)effRand() * 0.52359879f) / 255.0f) / arg0->m_unk2C;
        float ry = (0.26179937f - ((float)effRand() * 0.52359879f) / 255.0f) / arg0->m_unk2C;
        float *src = (float *)arg0->m_unk28;
        tmp.x = src[0];
        tmp.y = src[1];
        tmp.z = src[2];
        tmp.w = 0.0f;
        dir = tmp;
        func_00237340(mat);
        func_00237818(mat, mat, rx);
        func_00237848(mat[0], mat[0], ry);
        func_002373A8(&tmp, mat, &dir);
        param.m_kind = 0xB;
        param.m_delay = 0;
        param.m_speed = arg0->m_unk2C;
        param.m_unk2C = arg0->m_unk30;
        param.m_unk30 = arg0->m_unk34;
        param.m_pos = *(EffVec3 *)arg0->m_unk24;
        *(EffVec3 *)&param.m_dirX = *(EffVec3 *)&tmp;
        param.m_color = arg0->m_color;
        param.m_unk44 = arg0->m_unk48 & 1;
        func_00176CC8((void *)(D_00298E08 + 0x837E0), &param);
    }
    if ((unsigned int)arg0->m_unk48 < (unsigned int)arg0->m_unk4C) {
        if (!(arg0->m_flags & 2)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int init__14EffBreath2PrimP7Eff0Arg(EffBreath2Prim *arg0, EffBreath2PrimArg *arg1)
{
    if (!Xiii_init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
    arg0->m_posW = 1.0f;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    arg0->m_vel.x = arg1->m_dirX * 7.5f * arg1->m_speed;
    arg0->m_vel.y = arg1->m_dirY * 7.5f * arg1->m_speed;
    arg0->m_vel.z = arg1->m_dirZ * 7.5f * arg1->m_speed;
    arg0->m_unk4C = 0;
    arg0->m_unk50 = arg1->m_unk30;
    arg0->m_unk58 = arg1->m_unk2C;
    arg0->m_unk70 = arg1->m_unk44;
    arg0->m_size += 5.0f;
    return 1;
}

// NON_MATCHING: 47/50 differ, 1 reloc differs (size 0xC8, game 0xC0), 24 edits
#ifdef NON_MATCHING
extern "C" void X_func_002373D8(float *, float *, float *) asm("func_002373D8");
extern "C" int EffBreath2Prim__vfunc_05(EffBreath2Prim *arg0)
{
    X_func_002373D8(&arg0->m_pos.x, &arg0->m_pos.x, &arg0->m_vel.x);
    if (arg0->m_pos.y > 0.0f) {
        return 0;
    }
    float temp_f0 = arg0->m_unk58;
    float temp_f0_2 = 1.0f - (temp_f0 * 0.024999998975545168f);
    float var_f2 = 1.0f;
    if (!(temp_f0_2 > 1.0f)) {
        var_f2 = temp_f0_2;
    }
    float vx = arg0->m_vel.x * var_f2;
    float vz = arg0->m_vel.z * var_f2;
    float vy = arg0->m_vel.y + temp_f0 * 0.5f;
    float s = arg0->m_size + 2.5f;
    arg0->m_vel.x = vx;
    arg0->m_vel.z = vz;
    arg0->m_vel.y = vy;
    arg0->m_size = s;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffBreath2Prim", EffBreath2Prim__vfunc_05);
#endif

// NON_MATCHING: 18/123 differ, 18 edits
#ifdef NON_MATCHING
class EffCamView { public: EffMat4 m_mat; char m_pad40[0x54]; virtual void vfunc0(); virtual void transform(); };
extern "C" void EffBreath2Prim__vfunc_08(EffBreath2Prim *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    register int pkt PS2_REG("$20") = arg3;
    EffMat4 mat;
    EffVec4A8 color;
    EffVec4A8 vec;
    EffCamView *cam = (EffCamView *)(D_00298E08 + 0x2AB70);
    cam->transform();
    mat = cam->m_mat;
    color = *(EffVec4A8 *)&arg0->m_color;
    pkt = func_0021B550(func_0021B5A0(pkt, arg1->m_unk08), 0x42, 0x44);
    int cmd = func_0021B4F8(pkt, func_0021B260(arg2, 0));
    {
        EffVec4A8 tmp;
        tmp.x = (float)arg0->m_unk70 * 0.5f;
        tmp.y = 0.0f;
        tmp.z = (float)(arg0->m_unk70 + 1) * 0.5f;
        tmp.w = 1.0f;
        vec = tmp;
    }
    pkt = func_0021E488(func_0021E5A0(cmd, arg1->m_unk08, 1), &vec);
    {
        EffVec4A8 tmp;
        tmp.x = arg0->m_size;
        tmp.y = arg0->m_size;
        tmp.z = 1.0f;
        tmp.w = 1.0f;
        vec = tmp;
    }
    func_00237A40(&mat, &mat, &vec);
    effApplyAmbient(&color.x);
    func_0016AE00(&color, arg0->m_zDepth);
    func_0021E688(func_0021E690(func_0021E428(pkt, &mat), &arg0->m_pos, &color));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffBreath2Prim", EffBreath2Prim__vfunc_08);
#endif

extern "C" void updateZDepth__14EffBreath2Prim(EffBreath2Prim *arg0)
{
    arg0->m_zDepth = Xii_func_0016FF18(D_00298E08 + 0x2AB70, &arg0->m_pos);
}

// NON_MATCHING: 62/120 differ, 1 reloc differs, 44 edits
#ifdef NON_MATCHING
extern "C" int EffBreath2Ground__vfunc_02(EffBreath2Ground *arg0, EffBreath2GroundArg *arg1)
{
    if (!Xiii_init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_flags = (unsigned short)(arg0->m_flags | 0x10);
    arg0->m_x = arg1->m_x;
    arg0->m_y = arg1->m_y - 2.0f;
    arg0->m_w = 1.0f;
    arg0->m_z = arg1->m_z;
    arg0->m_scale = arg1->m_scale;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    int min_life = 0x11;
    arg0->m_life = min_life;
    int life = arg1->m_life;
    arg0->m_age = 0;
    if (life < min_life) {
        life = min_life;
    }
    arg0->m_life = life;
    for (int i = 0; i < 4; i++) {
        float r0 = (float)effRand();
        arg0->m_parts[i].x = arg0->m_scale * (((r0 / 255.0f) * 1.1999999582767487f) - 0.5999999791383743f);
        arg0->m_parts[i].y = arg0->m_scale * ((((float)effRand() / 255.0f) * 1.1999999582767487f) - 0.5999999791383743f);
        arg0->m_parts[i].z = ((((float)effRand() * 360.0f) / 255.0f) * 3.141592562198639f) / 180.0f;
    }
    arg0->m_parts[0].x = arg0->m_parts[0].y = 0.0f;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffBreath2Prim", EffBreath2Ground__vfunc_02);
#endif

extern "C" int liveExec__16EffBreath2Ground(EffBreath2Ground *arg0)
{
    if (++arg0->m_age >= arg0->m_life) {
        return 0;
    }
    if (arg0->m_flags & 2) {
        int v = arg0->m_life - 0xF;
        if (arg0->m_age < v) {
            arg0->m_age = v;
        }
    }
    return 1;
}

extern "C" void renderMain__16EffBreath2GroundPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBreath2Ground *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    struct { int sp0[4]; EffVec4 *sp10; float sp14; float sp18; float sp1C; int sp20; EffRenderParam *sp24; int sp28; } stack;
    int var_s4;
    int temp_s0;
    int temp_v0;

    var_s4 = 0;
    temp_s0 = func_0021B550(func_0021B5A0(arg3, arg1->m_unk08), 0x42, 0x44);
    temp_v0 = func_0021B550(func_0021B4F8(temp_s0, func_0021B260(arg2, 1)), 0x47, 0x51001);
    int texture = arg1->m_unk08;
    *(Bg8Pair *)&stack.sp0 = *(const Bg8Pair *)&D_002F2200;
    temp_v0 = func_0021E488(func_0021E5A0(temp_v0, texture, 1), &stack);
    stack.sp24 = arg1;
    stack.sp10 = arg0->m_parts;
    stack.sp28 = temp_v0;
    stack.sp14 = Xii_func_0016FF18((*(int *)&D_00298E08) + 0x2AB70, &arg0->m_x);
    do {
        int temp_v1 = arg0->m_age;
        int thresh = D_002F2298[var_s4];
        if (temp_v1 >= thresh) {
            int val = ((arg0->m_life - temp_v1) < 0x10) ? (temp_v1 - thresh) : temp_v1;
            stack.sp18 = D_002F2278[var_s4];
            stack.sp1C = D_002F2288[var_s4];
            stack.sp20 = val;
            stack.sp28 = func_0016F55C(arg0, (Param_f55c *)&stack.sp10);
        }
        var_s4 += 1;
        stack.sp10 += 1;
    } while (var_s4 < 4);
    func_0021B550(func_0021E688(stack.sp28), 0x47, 0x5000D);
}

extern "C" int func_0016F55C(EffBreath2Ground *arg0, Param_f55c *arg1)
{
    float mat[4][4] __attribute__((aligned(8)));
    EffVec4A8 scale;
    EffVec4A8 color;
    float var_f3;
    float temp_f2;
    float var_f2;

    func_00237340(mat);
    temp_f2 = (float)arg0->m_age * 0.5f;
    scale = D_002F2230;
    var_f3 = (temp_f2 > 1.0f) ? 1.0f : temp_f2;
    float s = arg0->m_scale * arg1->sp18 * var_f3;
    scale.y = s;
    scale.x = s;
    func_00237A40(mat, mat, &scale);
    func_00237818(mat, mat, -1.5707962f);
    func_00237830(mat, mat, arg1->sp10[2]);
    float *pos = arg1->sp10;
    mat[3][0] = arg0->m_x + pos[0];
    mat[3][1] = arg0->m_y;
    mat[3][2] = arg0->m_z + pos[1];
    color = arg0->m_color;
    int temp_a3 = arg1->sp20;
    if (temp_a3 < 2) {
        var_f2 = (float)temp_a3 * 0.5f;
    } else {
        int rem = arg0->m_life - temp_a3;
        var_f2 = (rem < 0xF) ? ((float)rem / 15.0f) : 1.0f;
    }
    color.w *= var_f2 * arg1->sp1C;
    effApplyAmbient(&color.x);
    func_0016AE00(&color, arg1->sp14);
    int pkt = func_0021E428(arg1->sp28, mat);
    arg1->sp28 = pkt;
    return func_0021E690(pkt, mat[3], &color);
}

extern "C" int init__14EffCameraAnim1P7Eff0Arg(EffCameraAnim1 *arg0, EffCameraAnim1Arg *arg1)
{
    EffCamStub *cam;
    EffCameraAnimData *data;

    if (!Xiii_init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    data = arg1->m_data;
    if (data->m_magic != 1) {
        return 0;
    }
    cam = (EffCamStub *)((*(int *)&D_00298E08) + 0x2AB70);
    arg0->m_savedCamId = func_0013D5AC__8MagScenePi((MagScene *)(*(int *)&D_00298E08), 0);
    arg0->m_savedPosX = cam->m_posX;
    arg0->m_savedPosY = cam->m_posY;
    arg0->m_savedPosZ = cam->m_posZ;
    arg0->m_savedRotX = cam->m_rotX;
    arg0->m_savedRotY = cam->m_rotY;
    arg0->m_savedRotZ = cam->m_rotZ;
    arg0->m_savedFov = cam->m_fov;
    arg0->m_frame = 0;
    arg0->m_frameCount = data->m_frameCount;
    arg0->m_curFramePtr = (int)data + 0x10;
    func_0013CAF0__8MagSceneii((MagScene *)(*(int *)&D_00298E08), 0, 0, 0);
    func_0016F80C(arg0, arg0->m_curFramePtr);
    return 1;
}

extern "C" void func_0016F80C(EffCameraAnim1 *arg0, int arg1)
{
    EffCamAnimFrame *frame = (EffCamAnimFrame *)arg1;
    if (func_0013D5AC__8MagScenePi((MagScene *)(*(int *)&D_00298E08), 0) != 0) {
        func_0013CAF0__8MagSceneii((MagScene *)(*(int *)&D_00298E08), 0, 0, 0);
    }
    EffVec3 rot;
    {
        EffVec3 tmp;
        tmp.x = frame->rx;
        tmp.y = frame->ry;
        tmp.z = frame->rz;
        rot = tmp;
    }
    while (rot.x < -3.14159255f) {
        rot.x += 6.2831851f;
    }
    while (rot.x >= 3.14159255f) {
        rot.x -= 6.2831851f;
    }
    while (rot.y < -3.14159255f) {
        rot.y += 6.2831851f;
    }
    while (rot.y >= 3.14159255f) {
        rot.y -= 6.2831851f;
    }
    while (rot.z < -3.14159255f) {
        rot.z += 6.2831851f;
    }
    while (rot.z >= 3.14159255f) {
        rot.z -= 6.2831851f;
    }
    EffCamStub *cam = (EffCamStub *)((*(int *)&D_00298E08) + 0x2AB70);
    cam->setPos(frame->x, frame->y, frame->z);
    setRot__9DogEntityfff(cam, rot.x, rot.y, rot.z);
    cam->m_fov = (frame->fov * 3.141593f) / 180.0f;
}

extern "C" void Xiifff_setRot__9DogEntityfff(EffCamStub *, float, float, float) asm("setRot__9DogEntityfff");
extern "C" int liveExec__14EffCameraAnim1(EffCameraAnim1 *arg0)
{
    int temp_v0;
    EffCamStub *cam;
    int temp_v0_2;

    temp_v0 = arg0->m_frame + 1;
    arg0->m_frame = temp_v0;
    if (temp_v0 < arg0->m_frameCount) {
        temp_v0_2 = arg0->m_curFramePtr + 0x1C;
        arg0->m_curFramePtr = temp_v0_2;
        func_0016F80C(arg0, temp_v0_2);
        return 1;
    }
    cam = (EffCamStub *)((*(int *)&D_00298E08) + 0x2AB70);
    cam->setPos(arg0->m_savedPosX, arg0->m_savedPosY, arg0->m_savedPosZ);
    Xiifff_setRot__9DogEntityfff(cam, arg0->m_savedRotX, arg0->m_savedRotY, arg0->m_savedRotZ);
    cam->m_fov = arg0->m_savedFov;
    func_0013CAF0__8MagSceneii((MagScene *)(*(int *)&D_00298E08), arg0->m_savedCamId, 0, 0);
    return 0;
}

extern "C" int func_0016FB70(int arg0, int arg1)
{
    int temp_a1;
    int temp_s1;
    int var_a2;
    int var_a3;
    int var_a0;

    temp_s1 = Xii_strlen((int) arg0);
    var_a3 = 0;
    temp_a1 = Xii_strlen(arg1);
    if (temp_s1 > 0) {
loop_1:
        var_a2 = 0;
        if (temp_a1 > 0) {
            var_a0 = arg0 + var_a3;
            if ((*(signed char *)(var_a0)) == (*(signed char *)(arg1))) {
loop_3:
                var_a2 += 1;
                var_a0 += 1;
                if (var_a2 < temp_a1) {
                    if ((*(signed char *)(var_a0)) == ((signed char *)(arg1))[var_a2]) {
                        goto loop_3;
                    }
                }
            }
        }
        if (var_a2 == temp_a1) {
            return var_a3;
        }
        var_a3 += 1;
        if (var_a3 < temp_s1) {
            goto loop_1;
        }
    }
    return -1;
}

extern "C" float func_0016FC20(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

extern "C" void func_0016FC74(float *arg0)
{
    float *temp_s1 = arg0 + 8;
    float f20 = func_0016FC20(arg0);
    float f21 = func_0016FC20(temp_s1);
    arg0[9] = 0.0f;
    if (func_0016FC20(temp_s1) <= 1.1754945e-38f) {
        temp_s1[0] = 0.0f;
        arg0[10] = 1.0f;
    } else {
        func_002375D8(temp_s1, temp_s1);
    }
    arg0[4] = 0.0f;
    arg0[5] = 1.0f;
    arg0[6] = 0.0f;
    func_00237560(arg0, arg0 + 4, temp_s1);
    func_00237390(arg0, arg0, f20);
    func_00237390(temp_s1, temp_s1, f21);
}

extern "C" void func_0016FD4C(int arg0, float fparg0)
{
    float mat[16];
    func_00237340(mat);
    func_00237848(mat, mat, fparg0);
    func_002377D0(arg0, arg0, mat);
}

extern "C" void func_0016FDA0(Mat4_fda0 *arg0, const EffVec4A8 *arg1)
{
    float stack[4];
    float temp_f1;

    memset(stack, 0, 0x10);
    temp_f1 = arg1->y;
    if (temp_f1 > 0.9999990016222f) {
        stack[2] = -1.0f;
    } else if (temp_f1 < -0.9999990016222f) {
        stack[2] = 1.0f;
    } else {
        stack[1] = 1.0f;
    }
    func_00237560(&arg0->x.x, stack, (float *)&arg1->x);
    func_00237560(&arg0->y.x, (float *)&arg1->x, &arg0->x.x);
    arg0->z = *arg1;
    arg0->w.x = arg0->w.y = arg0->w.z = 0.0f;
    arg0->w.w = 1.0f;
}

extern "C" float func_0016FE88(float fparg0)
{
    while (fparg0 < -3.1415923f) {
        fparg0 += 6.2831847f;
    }
    while (fparg0 > 3.1415923f) {
        fparg0 -= 6.2831847f;
    }
    return fparg0;
}

extern "C" void func_0016FF18(int arg0, int arg1)
{
    struct { char pad0[16]; } stack;

    ((m2c_v94_10_i *)(arg0))->call();
    func_00237408(&stack, (const void *)arg1, (const void *)(arg0 + 0x30));
    func_00237580(arg0 + 0x20, (int)&stack);
}

extern "C" void func_0016FF78(int arg0, int arg1, int arg2, float fparg0)
{
    float v[4];
    func_00237408(v, (const void *)arg2, (const void *)arg1);
    func_002375D8(v, v);
    func_00237360(v, v, fparg0);
    func_002373D8(arg0, v, arg1);
}

extern "C" short *func_0016FFEC(void *arg0, void *arg1)
{
    short *temp_v0;
    short *var_s0;
    int temp_v0_2;
    int temp_v0_3;
    int var_s3;

    var_s3 = 0;
    temp_v0_2 = func_0022B6F8(arg1);
    temp_v0 = (short *)D_006E9800.alloc((temp_v0_2 * 2) + 2, -1);
    *temp_v0 = temp_v0_2;
    if (temp_v0_2 > 0) {
        var_s0 = temp_v0 + 1;
        do {
            int temp_a1 = var_s3 & 0xFFFF;
            var_s3 += 1;
            temp_v0_3 = func_0022B3D8(arg0, func_0022B730(arg1, temp_a1));
            if (temp_v0_3 >= 0) {
                *var_s0 = temp_v0_3;
            } else {
                *var_s0 = -1;
            }
            var_s0 += 1;
        } while (var_s3 < temp_v0_2);
    }
    return temp_v0;
}

extern "C" void *func_001700B0(void *arg0, const char *arg1, int *arg2)
{
    int n = func_0022AEC0(arg0);
    for (int i = 0; i < n; i++) {
        if (strstr(func_0022AF08(arg0, i), arg1)) {
            if (arg2) {
                *arg2 = i;
            }
            return func_0022AED8(arg0, i);
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F2278);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F2288);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F2298);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22A8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22C0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22D0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22E0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22F8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F2310);

// NON_MATCHING: 11/99 differ, 12 edits
#ifdef NON_MATCHING
extern "C" int X_170158_func_0022B3D8(int, const char *) asm("func_0022B3D8");
extern "C" void Xiiii_ror_assert(const char *, int, const char *) asm("ror_assert");
struct m2c_v94_90_iis { char pad[148]; virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual int call(void *, int); };
struct DogModel_170158 : public m2c_v94_90_iis { char pad1[0x11C - 0x98]; int m_i3r_root; int getNodeIndexByName(const char *p) { if (!m_i3r_root) Xiiii_ror_assert("dog/dogmodel.h", 0x131, "m_i3r_root"); if (!p) Xiiii_ror_assert("dog/dogmodel.h", 0x131, "p"); return X_170158_func_0022B3D8(m_i3r_root, p); } };
struct Sub_170158 {
    DogModel_170158 *model;
    float cx, cy, cz;
    float hx, hy, hz;
    int pad;
    EffVec3 pts[1];
    void setPt(int idx, float x, float y, float z) {
        pts[idx].x = x;
        pts[idx].y = y;
        pts[idx].z = z;
    }
};
struct Obj_170158 { int mask; Sub_170158 sub; };
extern "C" void func_00170158(Obj_170158 *arg0, int arg1, const char *arg2)
{
    EffVec4 stack;
    DogModel_170158 *temp_s1;

    stack.z = stack.y = stack.x = 0.0f;
    stack.w = 1.0f;
    temp_s1 = arg0->sub.model;
    temp_s1->call(&stack, temp_s1->getNodeIndexByName(arg2));
    float cx = arg0->sub.cx;
    float hx = arg0->sub.hx;
    if (!(stack.x < (cx - hx)) && !((cx + hx) < stack.x)) {
        float cz = arg0->sub.cz;
        float hz = arg0->sub.hz;
        if (!(stack.z < (cz - hz)) && !((cz + hz) < stack.z)) {
            float cy = arg0->sub.cy;
            float hy = arg0->sub.hy;
            if (!(stack.y < (cy - hy)) && !((cy + hy) < stack.y)) {
                arg0->mask |= (1 << arg1);
                arg0->sub.setPt(arg1, stack.x, stack.y, stack.z);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffBreath2Prim", func_00170158);
#endif
