#include "include_asm.h"
#include "sdk/stddef.h"
#include "mag/magsystem.h"
#include "unk/MagLifeWindowDebug.h"
#include "mag/magscene.h"
#include "m2c.h"
#include "unk/EffFire1.h"
#include "unk/EffLight2.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "bed/bedpfh.h"
#include "unk/EffMan.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"

extern "C" int dust2EmitPrim(EffDust2 *, int);
extern int D_007A3210;

struct Fog3Entry {
    int id;
    float m_distScale;
    float m_minLerp;
    int unk0C;
    float m_maxScale;
    int r, g, b;
};

struct EffFog3Res {
    char pad00[0x28];
    void *m_pfhTop;                     // +0x28
    char pad2C[0x24];
    int m_cnt0;                         // +0x50
    int m_cnt1;                         // +0x54
    int m_cnt2;                         // +0x58
};

extern Fog3Entry *g_fogCurEntry;   // the fog table entry in use (EffFog3)
#include "unk/TskEnemyMove.h"
extern "C" int emyManGetState(EmyManager *, int);

struct EffSpawnParam {
    int m_kind;
    int unk04;
    int m_delay;
    char pad0C[0x74];
};
extern "C" int emyIsAnyAlive();
extern "C" int emyAreAllDead();

struct EffFire1Quad {
    EffVec4A8 m_v[4];
} __attribute__((aligned(16)));   // the game's tables of this type start at multiples of 16
void effApplyAmbient(float *);          // unk/Eff0.cpp
float effVecLength3(const float *);     // unk/EffBreath2Prim.cpp
extern "C" void *func_0021DB18(void *, const EffMat4 *, int, const EffVec4A8 *,
                               const EffVec4A8 *, const EffVec4A8 *, const unsigned char *);

static inline EffVec4A8 MakeEffVec4A8(float x, float y, float z, float w)
{
    EffVec4A8 r;
    r.y = y;
    r.z = z;
    r.x = x;
    r.w = w;
    return r;
}

struct m2c_block32 { int w[8]; };
int effRand();                        // unk/Eff0.cpp
float effWrapAngle(float);             // unk/EffBreath2Prim.cpp
extern MagScene D_006FBD80;
// Moves the scene fog to this EffFog3's entry (theOn) or back, over theFrames.
extern "C" void fog3Apply(int theOn, int theFrames);
extern "C" void effCheckFootNode(EffFoot1CheckArg *theArg, int theNo, const char *theNode);
extern int g_fogActiveBits;
extern "C" char _vt$7EffFog3[];

extern "C" int effIsActorNear(EffFoot1CheckArg *arg0)
{
    DogActor *p = (DogActor *)arg0->m_actor;
    float r = arg0->m_r1 + arg0->m_r2;
    EffVec3 pos;
    pos.x = p->m_pos.m_x;
    pos.y = p->m_pos.m_y;
    pos.z = p->m_pos.m_z;
    EffVec3 half = { r, arg0->m_hy, r };
    float cx = arg0->m_cx;
    if (pos.x < cx - half.x || cx + half.x < pos.x) {
        return 0;
    }
    float cz = arg0->m_cz;
    if (pos.z < cz - half.z || cz + half.z < pos.z) {
        return 0;
    }
    float cy = arg0->m_cy;
    if (pos.y < cy - half.y || cy + half.y < pos.y) {
        return 0;
    }
    return 1;
}

extern "C" void effCheckFeet(EffFoot1CheckArg *arg0)
{
    float temp_f0;
    DogActor *temp_s0;
    int temp_v0;

    temp_s0 = (DogActor *)arg0->m_actor;
    temp_f0 = temp_s0->getMotionFrame();
    if (temp_f0 >= 0.0f) {
        temp_v0 = temp_s0->getMotionEvents(-1, temp_f0, temp_f0 + 1.0f);
        if (temp_v0 & 0x10000000) {
            effCheckFootNode(arg0, 0, "Bip01 L Toe0");
        }
        if (temp_v0 & 0x20000000) {
            effCheckFootNode(arg0, 1, "Bip01 R Toe0");
        }
        if (temp_v0 & 0x04000000) {
            effCheckFootNode(arg0, 2, "Bip01 L Finger0");
        }
        if (temp_v0 & 0x08000000) {
            effCheckFootNode(arg0, 3, "Bip01 R Finger0");
        }
    }
}

extern "C" int init__8EffDust2P7Eff0Arg(EffDust2 *arg0, EffDust2Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
    arg0->m_posW = 1.0f;
    arg0->m_minScale = arg1->m_minScale;
    *(m2c_block12 *)&arg0->m_vel = *(m2c_block12 *)&arg1->m_vel;
    arg0->m_velW = 1.0f;
    arg0->m_maxScale = arg1->m_maxScale;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    arg0->m_primSize = arg1->m_primSize;
    arg0->m_spawnStep = 0;
    for (int i = 0; i < 12; i++) {
        arg0->m_prims[i] = dust2EmitPrim(arg0, i * 8);
    }
    return 1;
}

extern "C" int liveExec__8EffDust2(EffDust2 *self)
{
    for (int i = 0; i < 12; i++) {
        if (g_effScene->getEffMan()->m_ptrs[self->m_prims[i]] == 0) {
            self->m_prims[i] = dust2EmitPrim(self, 0);
        }
    }
    return 1;
}

extern "C" int dust2EmitPrim(EffDust2 *arg0, int arg1)
{
    EffMat4 mat;
    EffVec4A8 vec;
    EffDust2PrimArg param;
    arg0->m_spawnStep += 3;
    float t = effRand() * 0.125f / 255.0f + (arg0->m_spawnStep & 7) * 0.125f;
    func_00237340(mat.m);
    vec.x = effRand() * 6.2831852f / 255.0f - 3.1415926f;
    vec.y = effRand() * 6.2831852f / 255.0f;
    vec.z = vec.w = 0.0f;
    func_002378B0(mat.m, mat.m, &vec.x);
    vec.x = vec.y = vec.z = arg0->m_minScale + (arg0->m_maxScale - arg0->m_minScale) * t * effRand() / 255.0f;
    vec.w = 1.0f;
    func_00237A40(mat.m, mat.m, &vec.x);
    func_00237408(&vec.x, &arg0->m_vel.x, &arg0->m_pos.x);
    vec.w = 1.0f;
    func_00237360(&vec.x, &vec.x, t);
    func_002373D8(&vec.x, &arg0->m_pos.x, &vec.x);
    param.m_kind = 0x13;
    param.m_delay = arg1;
    param.m_pos.x = vec.x + mat.m[2][0];
    param.m_pos.y = vec.y + mat.m[2][1];
    param.m_pos.z = vec.z + mat.m[2][2];
    param.m_color = arg0->m_color;
    param.m_size = arg0->m_primSize;
    // The matrix is done: its first rows hold the two directions.
    func_00237408(mat.m[0], &arg0->m_vel.x, &arg0->m_pos.x);
    t = effVecLength3(mat.m[0]);
    func_002375D8(mat.m[0], mat.m[0]);
    mat.m[0][3] = 1.0f;
    vec.x = param.m_pos.x;
    vec.y = param.m_pos.y;
    vec.z = param.m_pos.z;
    func_00237408(mat.m[1], &vec.x, &arg0->m_pos.x);
    func_00237360(mat.m[1], mat.m[1], 1.0f / t);
    mat.m[1][3] = 1.0f;
    t = func_00237580(mat.m[0], mat.m[1]);
    float k = 0.0f;
    if (!(1.0f < t)) {
        k = 1.0f;
        if (!(t < 0.0f)) {
            k = 1.0f - t;
        }
    }
    param.m_color.w *= k * (1.0f - 0.2f) + 0.2f;
    return effSpawn(g_effScene->getEffMan(), &param);
}

extern "C" int init__12EffDust2PrimP7Eff0Arg(EffDust2Prim *arg0, EffDust2PrimArg *arg1)
{
    int var_v0;

    var_v0 = init__4Eff0P7Eff0Arg(arg0, arg1);
    if (var_v0 != 0) {
        *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
        var_v0 = 1;
        arg0->m_posW = 1.0f;
        arg0->m_size = arg1->m_size;
        *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
        arg0->m_age = 0;
    }
    return var_v0;
}

extern "C" int liveExec__12EffDust2Prim(EffDust2Prim *arg0)
{
    int temp_v0;

    temp_v0 = arg0->m_age + 1;
    arg0->m_age = temp_v0;
    arg0->m_pos.y = arg0->m_pos.y + -0.024999998975545168f;
    return temp_v0 < 0x96;
}

extern "C" void EffDust2Prim__vfunc_08(EffDust2Prim *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    unsigned long long *packet = func_0021B5A0(func_0021B550_i32(arg3, 0x42, 0x48), arg1->m_curStage);
    packet = func_0021B4F8(packet, func_0021B260(arg2, 0));
    I3dRenderStage *stage = arg1->m_curStage;
    EffVec4A8 v = { 0.0f, 0.0f, 1.0f, 1.0f };
    packet = func_0021E488(func_0021E5A0(packet, stage, 1), &v.x);
    EffMat4 mat;
    func_00237340(mat.m);
    func_00237848(mat.m, mat.m, arg0->m_age * 0.06f * 3.1415926f / 180.0f);
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    func_002377D0(mat.m, mat.m, cam->m_mat);
    {
        register float r PS2_REG("$f1") = arg0->m_size;
        EffVec4A8 scale = { r, r, 1.0f, 1.0f };
        v = scale;
    }
    func_00237A40(mat.m, mat.m, &v.x);
    v = arg0->m_color;
    float fade[6] = { 0.0f, 0.8f, 1.0f, 0.8f, 0.0f, 0.0f };
    int no = arg0->m_age / 30;
    v.w *= fade[no] + (fade[no + 1] - fade[no]) * (arg0->m_age % 30) / 30.0f;
    if (arg0->m_age & 4) {
        v.w *= 0.9f;
    }
    func_0021E688(func_0021E690(func_0021E428(packet, mat.m), (const u_long128 *)&arg0->m_pos, (const u_long128 *)&v));
}

extern "C" void updateZDepth__12EffDust2Prim(EffDust2Prim *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_pos);
}

extern "C" int init__8EffFire1P7Eff0Arg(EffFire1 *arg0, EffFire1Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_pos.x = arg1->m_x;
    arg0->m_pos.y = arg1->m_y;
    arg0->m_pos.z = arg1->m_z;
    arg0->m_pos.w = 1.0f;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    arg0->m_scale = arg1->m_scale;
    int rnd = effRand();
    arg0->m_intensity = 1.0f;
    arg0->m_fade = 0;
    arg0->m_tick = rnd;
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F23B8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F23C8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", s_effFireFlickerBitmask);

extern int s_effFireFlickerBitmask;
extern "C" int liveExec__8EffFire1(EffFire1 *arg0)
{
    unsigned int bits[3];
    float temp_f0;
    register float var_f0 PS2_REG("$f0");
    float var_f2;
    unsigned int temp_hi;

    var_f2 = 0.0f;
    temp_f0 = arg0->m_intensity + -0.25f;
    arg0->m_tick = arg0->m_tick + 1;
    arg0->m_intensity = temp_f0;
    if (!(temp_f0 < 0.0f)) {
        var_f2 = temp_f0;
    }
    arg0->m_intensity = var_f2;
    temp_hi = ((*(volatile unsigned int *)&arg0->m_tick) >> 1) % 96U;
    *(m2c_block12 *)bits = *(m2c_block12 *)&s_effFireFlickerBitmask;
    if (bits[temp_hi >> 5] & (1 << SHIFT_COUNT(temp_hi))) {
        var_f0 = 1.0f;
        var_f2 += 0.75f;
        arg0->m_intensity = var_f2;
        if (!(var_f2 > 1.0f)) {
            var_f0 = var_f2;
        }
        arg0->m_intensity = var_f0;
    }
    return 1;
}

extern "C" void effMakeUpright(float *arg0);
extern "C" unsigned long long *EffFire1__vfunc_08(EffFire1 *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    if ((arg0->m_flags & 0xC) == 4) {
        return arg3;
    }
    arg3 = func_0021B5A0(arg3, arg1->m_curStage);
    arg3 = func_0021E5A0(arg3, arg1->m_curStage, 1);
    struct { float u0, v0, u1, v1; } uv;
    EffVec4A8 color = { 1.0f, 1.0f, 1.0f, 1.0f };
    if (arg0->m_flags & 8) {
        color.w = arg0->m_fade / 5.0f;
    }
    arg3 = func_0021B550_i32(arg3, 0x42, 0x44);
    arg3 = func_0021B4F8(arg3, func_0021B260(arg2, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    EffMat4 mat;
    mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale = { 5.0f, 10.0f, 1.0f, 1.0f };
    effMakeUpright(mat.m[0]);
    func_00237A40(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = arg0->m_pos;
    mat.m[3][1] += -5.0f;
    arg3 = func_0021E428(arg3, mat.m);
    unsigned int idx = (arg0->m_tick / 6) & 7;
    unsigned int row = idx / 4;
    unsigned int col = idx - row * 4;
    uv.u0 = (float)(int)col * 0.25f;
    uv.v0 = (float)(int)row * 0.5f;
    uv.u1 = uv.u0 + 0.25f;
    uv.v1 = uv.v0 + 0.5f;
    arg3 = func_0021E488(arg3, &uv.u0);
    arg3 = func_0021E690(arg3, (const u_long128 *)mat.m[3], (const u_long128 *)&color);
    arg3 = func_0021B550_i32(arg3, 0x42, 0x48);
    arg3 = func_0021B4F8(arg3, func_0021B260(arg2, 1));
    mat = *(EffMat4 *)cam->m_mat;
    scale.x = scale.y = 100.0f;
    EffVec4A8 eye = *(EffVec4A8 *)mat.m[3];
    func_00237A40(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = arg0->m_pos;
    mat.m[3][1] += -1.9999999f;
    effMoveToward(mat.m[3], mat.m[3], &eye.x, arg0->m_scale + 10.0f);
    arg3 = func_0021E428(arg3, mat.m);
    uv.u0 = uv.v0 = 0.0f;
    uv.u1 = uv.v1 = 1.0f;
    arg3 = func_0021E488(arg3, &uv.u0);
    color.x = arg0->m_color.x;
    color.y = arg0->m_color.y;
    color.z = arg0->m_color.z;
    color.w *= arg0->m_color.w * (arg0->m_intensity * 0.15f + 0.85f);
    return func_0021E688(func_0021E690(arg3, (const u_long128 *)mat.m[3], (const u_long128 *)&color));
}

extern "C" void updateZDepth__8EffFire1(EffFire1 *arg0)
{
    EffVec4A8 v = arg0->m_pos;
    v.y += -1.9999999f;
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &v) - (arg0->m_scale + 10.0f);
}

extern "C" void liveActivateExec__8EffFire1(EffFire1 *arg0)
{
    int temp_a2;
    int temp_v0;
    int temp_v0_2;
    unsigned short temp_a1;

    temp_v0 = arg0->m_fade;
    temp_a1 = arg0->m_flags;
    temp_v0_2 = temp_v0 - 1;
    temp_a2 = temp_v0 + 1;
    if (temp_a1 & 4) {
        arg0->m_fade = temp_a2;
        if (temp_a2 >= 5) {
            arg0->m_flags = (unsigned short)(temp_a1 & 0xFFF7);
        }
    } else {
        arg0->m_fade = temp_v0_2;
        if (temp_v0_2 <= 0) {
            arg0->m_flags = (unsigned short)(temp_a1 & 0xFFF7);
        }
    }
}

extern "C" int init__10EffFire1ExP7Eff0Arg(EffFire1Ex *arg0, EffFire1ExArg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_actor = arg1->m_actor;
    *(m2c_block32 *)arg0->m_nodeName = *(m2c_block32 *)arg1->m_nodeName;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    arg0->m_pos.w = 1.0f;
    arg0->m_tick = 0;
    arg0->m_fade = 0;
    *(int *)&arg0->m_scale = 0;
    return 1;
}

#include "dog/dogactor.h"

extern "C" void updateZDepth__8EffFire1(EffFire1 *self);   // still asm
extern "C" void updateZDepth__10EffFire1Ex(EffFire1Ex *arg0)
{
    DogVector pos;
    pos.m_z = pos.m_y = pos.m_x = 0.0f;
    pos.m_w = 1.0f;
    DogActor *actor = (DogActor *)arg0->m_actor;
    int node = actor->getNodeIndexByName(arg0->m_nodeName);
    ((DogActor *)arg0->m_actor)->vfunc18(pos, node);
    float x = pos.m_x;
    float y = pos.m_y;
    float z = pos.m_z;
    arg0->m_pos.x = x;
    arg0->m_pos.y = y;
    arg0->m_pos.z = z;
    updateZDepth__8EffFire1(arg0);
}

extern "C" int init__8EffFire2P7Eff0Arg(EffFire2 *arg0, EffFire2Arg *arg1)
{
    int var_v0;

    void *mat = &arg0->m_mat;
    var_v0 = init__4Eff0P7Eff0Arg(arg0, arg1);
    if (var_v0 != 0) {
        EffVec4A8 v = MakeEffVec4A8(arg1->m_rotX, arg1->m_rotY, arg1->m_rotZ, 0.0f);
        func_00237340((float (*)[4])mat);
        func_002378B0((float (*)[4])mat, (float (*)[4])mat, (const float *)&v);
        float s = arg1->m_scale;
        v.w = 1.0f;
        v.z = 1.0f;
        v.y = s;
        v.x = s;
        func_00237A40((float (*)[4])mat, (float (*)[4])mat, &v.x);
        *(m2c_block12 *)arg0->m_mat.m[3] = *(m2c_block12 *)&arg1->m_pos;
        var_v0 = 1;
        arg0->m_alpha = arg1->m_alpha;
        arg0->m_tick = 0;
    }
    return var_v0;
}

extern "C" int liveExec__8EffFire2(EffFire2 *arg0)
{
    arg0->m_tick = arg0->m_tick + 1;
    return 1;
}


extern "C" void renderMain__8EffFire2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffFire2 *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    unsigned long long *s0 = func_0021B5A0(func_0021B550_i32(arg3, 0x42, 0x44), arg1->m_curStage);
    s0 = func_0021B4F8(s0, func_0021B260(arg2, 0));
    unsigned long long *s1 = func_0021E5A0(s0, arg1->m_curStage, 1);
    unsigned int idx = (arg0->m_tick >> 2) & 3;
    unsigned int row = idx / 2;
    unsigned int col = idx - row * 2;
    struct { float u0, v0, u1, v1; } uv;
    uv.v0 = (float)(int)row * 0.5f;
    uv.u0 = (float)(int)col * 0.5f;
    uv.v1 = uv.v0 + 0.5f;
    uv.u1 = uv.u0 + 0.5f;
    unsigned long long *t = func_0021E488(s1, &uv.u0);
    struct Color4 {
        float x, y, z, w;
        static inline Color4 make(float x, float y, float z, float w) {
            Color4 r;
            r.x = x;
            r.y = y;
            r.z = z;
            r.w = w;
            return r;
        }
    } __attribute__((aligned(8)));
    Color4 color = Color4::make(1.0f, 1.0f, 1.0f, arg0->m_alpha);
    func_0021E688(func_0021E690(func_0021E428(t, arg0->m_mat.m), (const u_long128 *)arg0->m_mat.m[3], (const u_long128 *)&color));
}

extern "C" void updateZDepth__8EffFire2(EffFire2 *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, arg0->m_mat.m[3]);
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2438);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2448);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2458);

extern "C" int init__7EffFog1P7Eff0Arg(EffFog1 *arg0, EffFog1Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_sizeX = arg1->m_sizeX;
    arg0->m_sizeY = arg1->m_sizeY;
    arg0->m_unk58 = arg0->m_unk5C = 1.0f;
    *(m2c_block16 *)&arg0->m_pos = *(m2c_block16 *)&arg1->m_pos;
    arg0->m_pos.w = 1.0f;
    if (arg1->m_centerY != 0) {
        arg0->m_pos.y -= arg0->m_sizeY * 0.5f;
    }
    arg0->m_basePos = arg0->m_pos;
    arg0->m_alpha = arg1->m_alpha;
    arg0->m_driftSpeed = arg1->m_driftSpeed;
    arg0->m_tick = (effRand() * 540) / 255;
    return 1;
}

extern "C" int liveExec__7EffFog1(EffFog1 *arg0)
{
    int temp_hi;

    temp_hi = (arg0->m_tick + 1) % 540;
    arg0->m_tick = temp_hi;
    if (temp_hi == 0) {
        arg0->m_pos = arg0->m_basePos;
    }
    return 1;
}

extern "C" void EffFog1__vfunc_08(EffFog1 *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    unsigned long long *packet = func_0021B5A0(func_0021B550_i32(arg3, 0x42, 0x44), arg1->m_curStage);
    packet = func_0021B4F8(packet, func_0021B260(arg2, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    arg0->m_pos.x += mat.m[0][0] * arg0->m_driftSpeed;
    arg0->m_pos.z += mat.m[0][2] * arg0->m_driftSpeed;
    func_00237A40(mat.m, mat.m, &arg0->m_sizeX);
    *(EffVec4A8 *)mat.m[3] = arg0->m_pos;
    float fade[10] = { 0.0f, 0.0f, 0.5f, 1.0f, 0.6f, 1.0f, 0.6f, 1.0f, 0.5f, 0.0f };
    EffFire1Quad colors = {
        { { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f },
          { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } }
    };
    effApplyFog((EffVec3 *)&colors.m_v[0], arg0->m_zDepth);
    effApplyAmbient(&colors.m_v[0].x);
    colors.m_v[1] = colors.m_v[2] = colors.m_v[3] = colors.m_v[0];
    int no2 = (arg0->m_tick + 45) % 540 / 60;
    colors.m_v[2].w = colors.m_v[0].w = (fade[no2] + (fade[no2 + 1] - fade[no2]) * ((arg0->m_tick + 45) % 60) / 60.0f) * arg0->m_alpha;
    int no = arg0->m_tick % 540 / 60;
    colors.m_v[3].w = colors.m_v[1].w = (fade[no] + (fade[no + 1] - fade[no]) * (arg0->m_tick % 60) / 60.0f) * arg0->m_alpha;
    EffFire1Quad positions = {
        { { -0.5f, -0.5f, 0.0f, 1.0f }, { 0.5f, -0.5f, 0.0f, 1.0f },
          { -0.5f, 0.5f, 0.0f, 1.0f }, { 0.5f, 0.5f, 0.0f, 1.0f } }
    };
    EffFire1Quad texCoords = {
        { { 0.0f, 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 1.0f, 0.0f },
          { 0.0f, 1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f, 0.0f } }
    };
    func_0021DB18(packet, &mat, 4, texCoords.m_v, colors.m_v, positions.m_v, 0);
}

extern "C" void updateZDepth__7EffFog1(EffFog1 *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_pos);
}

extern "C" int init__7EffFog2P7Eff0Arg(EffFog2 *arg0, EffFog2Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_tick = -1;
    *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
    arg0->m_radius = arg1->m_radius;
    arg0->m_angle = effWrapAngle(arg1->m_angle);
    arg0->m_scale = arg1->m_scale;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    return 1;
}

struct EffFog2PrimArg : public Eff0Arg {
    EffVec3 m_pos;                      // +0x10..+0x1B
    float m_angle;                      // +0x1C
    float m_scale;                      // +0x20
    EffVec4 m_color;                    // +0x24..+0x33
    unsigned char m_pad34[0x4C];        // +0x34..+0x7F
}; // size 0x80
extern "C" int EffFog2__vfunc_05(EffFog2 *arg0)
{
    arg0->m_tick++;
    if (arg0->m_tick % 30 == 0) {
        EffMat4 mat;
        float r = (float)((effRand() + arg0->m_tick) % 255) / 255.0f - 0.5f;
        func_00237340(mat.m);
        func_00237830(mat.m, mat.m, arg0->m_angle);
        EffFog2PrimArg param;
        param.m_kind = 0x19;
        param.m_delay = 0;
        param.m_pos.x = arg0->m_pos.x + mat.m[0][0] * arg0->m_radius * r;
        param.m_pos.y = arg0->m_pos.y + mat.m[0][1] * arg0->m_radius * r;
        param.m_pos.z = arg0->m_pos.z + mat.m[0][2] * arg0->m_radius * r;
        param.m_angle = effWrapAngle(arg0->m_angle + (r * 90.0f * 3.1415926f) / 180.0f);
        param.m_scale = arg0->m_scale;
        param.m_color = arg0->m_color;
        effSpawn(g_effScene->getEffMan(), &param);
    }
    return 1;
}

extern "C" int EffFog2Prim__vfunc_02(EffFog2Prim *arg0, EffFog2PrimArg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    register EffFog2Prim *self PS2_REG("$16") = arg0;
    self->m_size = effRand() * 40.0f / 255.0f + 60.0f;
    float percent = 100.0f;
    *(EffVec4 *)&self->m_color = arg1->m_color;
    self->m_from = arg1->m_pos;
    float dist = self->m_size * 0.2f + 15.0f;
    float h = -self->m_from.y;
    EffMat4 mat;
    func_00237340(mat.m);
    func_00237830(mat.m, mat.m, arg1->m_angle);
    float fromX = self->m_from.x;
    dist *= h;
    float dirX = mat.m[2][0];
    register float dirZ PS2_REG("$f1") = mat.m[2][2];
    h *= 150.0f;
    float fromZ = self->m_from.z;
    float toY = self->m_size;
    dist /= percent;
    int posZ = *(int *)&self->m_from.z;
    register float ratio PS2_REG("$f6") = 0.4f;
    toY = -toY;
    float fromY = self->m_from.y;
    toY *= ratio;
    mat.m[0][3] = 1.0f;
    h /= percent;
    dirX *= dist;
    dirZ *= dist;
    self->m_to.y = toY;
    float deltaY = toY - fromY;
    fromX += dirX;
    dirZ = fromZ + dirZ;
    self->m_to.x = fromX;
    self->m_to.z = dirZ;
    *(long64 *)&self->m_pos.x = *(long64 *)&self->m_from.x;
    self->m_moveFrames = (int)h;
    *(int *)&self->m_pos.z = posZ;
    self->m_posW = 1.0f;
    self->m_tick = 0;
    mat.m[0][1] = deltaY;
    float deltaZ = dirZ - fromZ;
    mat.m[0][2] = deltaZ;
    mat.m[0][0] = fromX - self->m_from.x;
    float speed = effVecLength3(mat.m[0]) / self->m_moveFrames;
    mat.m[0][1] = 0.0f;
    self->m_speed = speed;
    self->m_life = self->m_moveFrames + (int)((arg1->m_scale - effVecLength3(mat.m[0])) / self->m_speed);
    return 1;
}

extern "C" float cosf(float);
extern "C" float sinf(float);
extern "C" int EffFog2Prim__vfunc_05(EffFog2Prim *arg0)
{
    if (++arg0->m_tick >= arg0->m_life) {
        return 0;
    }
    arg0->m_step = arg0->m_nextStep;
    switch (arg0->m_nextStep) {
    case 0: {
        EffVec4A8 from = { arg0->m_from.x, arg0->m_from.y, arg0->m_from.z, 1.0f };
        EffVec4A8 to = { arg0->m_to.x, arg0->m_to.y, arg0->m_to.z, 1.0f };
        float c = 1.0f - cosf(arg0->m_tick * 90.0f / arg0->m_moveFrames * 3.1415926f / 180.0f);
        float s = sinf(arg0->m_tick * 90.0f / arg0->m_moveFrames * 3.1415926f / 180.0f);
        EffVec3 d;
        func_00237408(&d.x, &to.x, &from.x);
        arg0->m_pos.x = arg0->m_from.x + d.x * c;
        arg0->m_pos.y = arg0->m_from.y + d.y * s;
        arg0->m_pos.z = arg0->m_from.z + d.z * c;
        if (arg0->m_tick == arg0->m_moveFrames) {
            d.y = 0.0f;
            func_002375D8(&d.x, &d.x);
            func_00237360(&d.x, &d.x, arg0->m_speed);
            *(long64 *)&arg0->m_from.x = *(long64 *)&d.x;
            *(int *)&arg0->m_from.z = *(int *)&d.z;
            arg0->m_nextStep = 10;
        }
        break;
    }
    case 10:
        arg0->m_pos.x += arg0->m_from.x;
        arg0->m_pos.z += arg0->m_from.z;
        break;
    }
    return 1;
}

extern "C" void EffFog2Prim__vfunc_08(EffFog2Prim *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    unsigned long long *packet = func_0021B5A0(func_0021B550_i32(arg3, 0x42, 0x44), arg1->m_curStage);
    packet = func_0021B4F8(packet, func_0021B260(arg2, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale;
    {
        float r = arg0->m_size;
        EffVec4A8 v = { r, r, 1.0f, 1.0f };
        scale = v;
    }
    effMatRotateZ(mat.m, effWrapAngle((arg0->m_tick + arg0->m_moveFrames * 3) * 0.005235987f));
    func_00237A40(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = *(EffVec4A8 *)&arg0->m_pos;
    EffFire1Quad colors;
    colors.m_v[0] = arg0->m_color;
    effApplyFog((EffVec3 *)&colors.m_v[0], arg0->m_zDepth);
    effApplyAmbient(&colors.m_v[0].x);
    colors.m_v[1] = colors.m_v[2] = colors.m_v[3] = colors.m_v[0];
    float alpha;
    if (arg0->m_tick < 30) {
        alpha = arg0->m_tick / 30.0f;
    } else if (arg0->m_life - arg0->m_tick < 30) {
        alpha = (arg0->m_life - arg0->m_tick) / 30.0f;
    } else {
        alpha = 1.0f;
    }
    for (int i = 0; i < 4; i++) {
        int t = arg0->m_tick + i * 20;
        float fade[5] = { 0.0f, 1.0f, 1.0f, 1.0f, 0.0f };
        int no = t % 80 / 20;
        colors.m_v[i].w *= (fade[no] + (fade[no + 1] - fade[no]) * (t % 20) / 20.0f) * alpha;
    }
    EffFire1Quad positions = {
        { { -0.5f, -0.5f, 0.0f, 1.0f }, { 0.5f, -0.5f, 0.0f, 1.0f },
          { -0.5f, 0.5f, 0.0f, 1.0f }, { 0.5f, 0.5f, 0.0f, 1.0f } }
    };
    EffFire1Quad texCoords = {
        { { 0.0f, 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 1.0f, 0.0f },
          { 0.0f, 1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f, 0.0f } }
    };
    func_0021DB18(packet, &mat, 4, texCoords.m_v, colors.m_v, positions.m_v, 0);
}

extern "C" void updateZDepth__11EffFog2Prim(EffFog2Prim *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_pos);
}

extern "C" void effStartFog3()
{
    EffSpawnParam param;
    param.m_kind = 0x1A;
    param.m_delay = 0;
    MagScene *scene = &D_006FBD80;
    effSpawn(scene->getEffMan(), (Eff0Arg *)&param);
}

extern "C" int emyIsAnyAlive()
{
    GamList<ACHRstat *> *list = g_gamMan.getAchrListPtr();
    GamList<ACHRstat *>::iterator last = list->end();
    for (GamList<ACHRstat *>::iterator it = list->begin(); it != last; ++it) {
        int oid = (*it)->getOID();
        if (((unsigned int)oid >> 23 & 0x1F) == 2) {
            switch (emyManGetKind(&g_emyManager, oid)) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (emyManGetState(&g_emyManager, oid) == 4) {
                    break;
                }
                goto found;
            case 4:
                if (emyManGetState(&g_emyManager, oid) == 6) {
                    break;
                }
                goto found;
            case 5:
                if (emyManGetState(&g_emyManager, oid) == 6) {
                    break;
                }
            default:
            found:
                return 1;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            }
        }
    }
    return 0;
}

extern "C" int emyAreAllDead()
{
    GamList<ACHRstat *> *list = g_gamMan.getAchrListPtr();
    GamList<ACHRstat *>::iterator last = list->end();
    for (GamList<ACHRstat *>::iterator it = list->begin(); it != last; ++it) {
        int oid = (*it)->getOID();
        if (((unsigned int)oid >> 23 & 0x1F) == 2) {
            switch (emyManGetKind(&g_emyManager, oid)) {
            case 0:
                if (emyManGetState(&g_emyManager, oid) != 4) {
                    return 0;
                }
                break;
            case 1:
                if (emyManGetState(&g_emyManager, oid) != 4) {
                    return 0;
                }
                break;
            case 2:
                if (emyManGetState(&g_emyManager, oid) != 4) {
                    return 0;
                }
                break;
            case 3:
                if (emyManGetState(&g_emyManager, oid) != 4) {
                    return 0;
                }
                break;
            case 4:
            case 5:
                if (emyManGetState(&g_emyManager, oid) != 6) {
                    return 0;
                }
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            }
        }
    }
    return 1;
}

extern MagScene D_006FBD80;
static inline const MagFogParam &fogBase(MagScene *s) { return s->m_fogBlock.m_base; }

extern "C" void fog3Apply(int arg0, int arg1)
{
    MagFogParam src = fogBase(&D_006FBD80);
    Fog3Entry *e = g_fogCurEntry;
    MagFogParam dst;
    dst.m_near = src.m_near * e->m_distScale;
    float d = src.m_max - src.m_min;
    dst.m_min = src.m_min + d * e->m_minLerp;
    dst.m_far = src.m_far * e->m_distScale;
    dst.m_max = src.m_max * e->m_maxScale;
    dst.m_color[0] = (float)e->r / 255.0f;
    dst.m_color[1] = (float)e->g / 255.0f;
    dst.m_color[2] = (float)e->b / 255.0f;
    dst.m_color[3] = 0.0f;
    if (arg0 != 0) {
        dst.m_near -= src.m_near;
        dst.m_min -= src.m_min;
        dst.m_far -= src.m_far;
        dst.m_max -= src.m_max;
        dst.m_color[0] -= src.m_color[0];
        dst.m_color[1] -= src.m_color[1];
        dst.m_color[2] -= src.m_color[2];
        dst.m_color[3] -= src.m_color[3];
    } else {
        dst.m_near = src.m_near - dst.m_near;
        dst.m_min = src.m_min - dst.m_min;
        dst.m_far = src.m_far - dst.m_far;
        dst.m_max = src.m_max - dst.m_max;
        dst.m_color[0] = src.m_color[0] - dst.m_color[0];
        dst.m_color[1] = src.m_color[1] - dst.m_color[1];
        dst.m_color[2] = src.m_color[2] - dst.m_color[2];
        dst.m_color[3] = src.m_color[3] - dst.m_color[3];
    }
    float *color = (float *)&dst;
    sceneAddFog(g_magSystem.getScene(), color, arg1);
}

EffFog3::~EffFog3()
{
    m_vtbl = _vt$7EffFog3;
    g_fogCurEntry = 0;
}

extern "C" int init__7EffFog3P7Eff0Arg(EffFog3 *arg0, Eff0Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    BedPfh pfh;
    int target = D_007A3210;
    pfh.setTop(((EffFog3Res *)arg0->m_parent)->m_pfhTop);
    EffFog3Res *res = (EffFog3Res *)arg0->m_parent;
    g_fogCurEntry = (Fog3Entry *)pfh.getFileTop(res->m_cnt0 + res->m_cnt1 + res->m_cnt2);
    while (g_fogCurEntry->id != -1 && g_fogCurEntry->id != target) {
        g_fogCurEntry++;
    }
    g_fogActiveBits = 0;
    arg0->m_interval = 0x1E;
    arg0->m_tick = 0;
    if (emyIsAnyAlive()) {
        g_fogActiveBits |= 1;
        fog3Apply(1, 0);
    }
    return 1;
}

extern "C" int liveExec__7EffFog3(EffFog3 *arg0)
{
    EffSpawnParam param;
    unsigned int temp_v0;
    int var_v0;

    temp_v0 = arg0->m_tick + 1;
    arg0->m_tick = temp_v0;
    if ((temp_v0 % arg0->m_interval) == 0) {
        if (g_fogActiveBits & 1) {
            if (emyAreAllDead()) {
                param.m_kind = 0x1C;
                param.m_delay = 0x96;
                effSpawn((EffMan *)((g_effScene->m_eff_man)), (Eff0Arg *)&param);
                var_v0 = 0xB4;
                goto done;
            }
        } else {
            if (emyIsAnyAlive()) {
                param.m_delay = 0;
                param.m_kind = 0x1B;
                effSpawn((EffMan *)((g_effScene->m_eff_man)), (Eff0Arg *)&param);
            }
        }
        var_v0 = 0x1E;
    done:
        arg0->m_interval = var_v0;
        arg0->m_tick = 0;
    }
    return 1;
}

extern "C" int init__11EffFog3DarkP7Eff0Arg(Eff0 *arg0, Eff0Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    if (!(g_fogActiveBits & 1)) {
        g_fogActiveBits |= 1;
        fog3Apply(1, 0x1E);
    }
    return 1;
}

extern "C" int init__13EffFog3WeakUpP7Eff0Arg(Eff0 *self, Eff0Arg *theArg)
{
    return init__4Eff0P7Eff0Arg(self, theArg) != 0;
}


extern "C" int liveExec__13EffFog3WeakUp()
{
    if ((*(int *)&g_fogActiveBits) & 1) {
        (*(int *)&g_fogActiveBits) &= ~1;
        fog3Apply(0, 0x5A);
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2698);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F26A8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F26B8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F26C8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F26D8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F26E8);
