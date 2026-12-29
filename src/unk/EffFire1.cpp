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
extern "C" void *i3dBuildTexColorStripPacket(void *, const EffMat4 *, int, const EffVec4A8 *,
                               const EffVec4A8 *, const EffVec4A8 *, const unsigned char *);

static inline EffVec4A8 MakeEffVec4A8(float x, float y, float z, float w)
{
    EffVec4A8 vec;
    vec.y = y;
    vec.z = z;
    vec.x = x;
    vec.w = w;
    return vec;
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

extern "C" int effIsActorNear(EffFoot1CheckArg *chk)
{
    DogActor *actor = (DogActor *)chk->m_actor;
    float radius = chk->m_r1 + chk->m_r2;
    EffVec3 pos;
    pos.x = actor->m_pos.m_x;
    pos.y = actor->m_pos.m_y;
    pos.z = actor->m_pos.m_z;
    EffVec3 half = { radius, chk->m_hy, radius };
    float centerX = chk->m_cx;
    if (pos.x < centerX - half.x || centerX + half.x < pos.x) {
        return 0;
    }
    float centerZ = chk->m_cz;
    if (pos.z < centerZ - half.z || centerZ + half.z < pos.z) {
        return 0;
    }
    float centerY = chk->m_cy;
    if (pos.y < centerY - half.y || centerY + half.y < pos.y) {
        return 0;
    }
    return 1;
}

extern "C" void effCheckFeet(EffFoot1CheckArg *chk)
{
    float frame;
    DogActor *actor;
    int events;

    actor = (DogActor *)chk->m_actor;
    frame = actor->getMotionFrame();
    if (frame >= 0.0f) {
        events = actor->getMotionEvents(-1, frame, frame + 1.0f);
        if (events & 0x10000000) {
            effCheckFootNode(chk, 0, "Bip01 L Toe0");
        }
        if (events & 0x20000000) {
            effCheckFootNode(chk, 1, "Bip01 R Toe0");
        }
        if (events & 0x04000000) {
            effCheckFootNode(chk, 2, "Bip01 L Finger0");
        }
        if (events & 0x08000000) {
            effCheckFootNode(chk, 3, "Bip01 R Finger0");
        }
    }
}

extern "C" int init__8EffDust2P7Eff0Arg(EffDust2 *self, EffDust2Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&initArg->m_pos;
    self->m_posW = 1.0f;
    self->m_minScale = initArg->m_minScale;
    *(m2c_block12 *)&self->m_vel = *(m2c_block12 *)&initArg->m_vel;
    self->m_velW = 1.0f;
    self->m_maxScale = initArg->m_maxScale;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
    self->m_primSize = initArg->m_primSize;
    self->m_spawnStep = 0;
    for (int i = 0; i < 12; i++) {
        self->m_prims[i] = dust2EmitPrim(self, i * 8);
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

extern "C" int dust2EmitPrim(EffDust2 *self, int delay)
{
    EffMat4 mat;
    EffVec4A8 vec;
    EffDust2PrimArg param;
    self->m_spawnStep += 3;
    float frac = effRand() * 0.125f / 255.0f + (self->m_spawnStep & 7) * 0.125f;
    i3dVuIdentityMatrix(mat.m);
    vec.x = effRand() * 6.2831852f / 255.0f - 3.1415926f;
    vec.y = effRand() * 6.2831852f / 255.0f;
    vec.z = vec.w = 0.0f;
    i3dVuRotateZxy(mat.m, mat.m, &vec.x);
    vec.x = vec.y = vec.z = self->m_minScale + (self->m_maxScale - self->m_minScale) * frac * effRand() / 255.0f;
    vec.w = 1.0f;
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);
    i3dVuSubtractVector(&vec.x, &self->m_vel.x, &self->m_pos.x);
    vec.w = 1.0f;
    i3dVuScaleVector(&vec.x, &vec.x, frac);
    i3dVuAddVector(&vec.x, &self->m_pos.x, &vec.x);
    param.m_kind = 0x13;
    param.m_delay = delay;
    param.m_pos.x = vec.x + mat.m[2][0];
    param.m_pos.y = vec.y + mat.m[2][1];
    param.m_pos.z = vec.z + mat.m[2][2];
    param.m_color = self->m_color;
    param.m_size = self->m_primSize;
    // The matrix is done: its first rows hold the two directions.
    i3dVuSubtractVector(mat.m[0], &self->m_vel.x, &self->m_pos.x);
    frac = effVecLength3(mat.m[0]);
    i3dVuNormalizeVector(mat.m[0], mat.m[0]);
    mat.m[0][3] = 1.0f;
    vec.x = param.m_pos.x;
    vec.y = param.m_pos.y;
    vec.z = param.m_pos.z;
    i3dVuSubtractVector(mat.m[1], &vec.x, &self->m_pos.x);
    i3dVuScaleVector(mat.m[1], mat.m[1], 1.0f / frac);
    mat.m[1][3] = 1.0f;
    frac = i3dVecDot(mat.m[0], mat.m[1]);
    float alphaScale = 0.0f;
    if (!(1.0f < frac)) {
        alphaScale = 1.0f;
        if (!(frac < 0.0f)) {
            alphaScale = 1.0f - frac;
        }
    }
    param.m_color.w *= alphaScale * (1.0f - 0.2f) + 0.2f;
    return effSpawn(g_effScene->getEffMan(), &param);
}

extern "C" int init__12EffDust2PrimP7Eff0Arg(EffDust2Prim *self, EffDust2PrimArg *initArg)
{
    int initOk;

    initOk = init__4Eff0P7Eff0Arg(self, initArg);
    if (initOk != 0) {
        *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&initArg->m_pos;
        initOk = 1;
        self->m_posW = 1.0f;
        self->m_size = initArg->m_size;
        *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
        self->m_age = 0;
    }
    return initOk;
}

extern "C" int liveExec__12EffDust2Prim(EffDust2Prim *self)
{
    int nextAge;

    nextAge = self->m_age + 1;
    self->m_age = nextAge;
    self->m_pos.y = self->m_pos.y + -0.024999998975545168f;
    return nextAge < 0x96;
}

extern "C" void EffDust2Prim__vfunc_08(EffDust2Prim *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packetPtr)
{
    unsigned long long *packet = i3dPackViewDmaCall(func_0021B550_i32(packetPtr, 0x42, 0x48), render->m_curStage);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 0));
    I3dRenderStage *stage = render->m_curStage;
    EffVec4A8 vec = { 0.0f, 0.0f, 1.0f, 1.0f };
    packet = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(packet, stage, 1), &vec.x);
    EffMat4 mat;
    i3dVuIdentityMatrix(mat.m);
    i3dVuRotateZ(mat.m, mat.m, self->m_age * 0.06f * 3.1415926f / 180.0f);
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    i3dVuMultiplyMatrix(mat.m, mat.m, cam->m_mat);
    {
        register float quadSize PS2_REG("$f1") = self->m_size;
        EffVec4A8 scale = { quadSize, quadSize, 1.0f, 1.0f };
        vec = scale;
    }
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);
    vec = self->m_color;
    float fade[6] = { 0.0f, 0.8f, 1.0f, 0.8f, 0.0f, 0.0f };
    int fadeIdx = self->m_age / 30;
    vec.w *= fade[fadeIdx] + (fade[fadeIdx + 1] - fade[fadeIdx]) * (self->m_age % 30) / 30.0f;
    if (self->m_age & 4) {
        vec.w *= 0.9f;
    }
    i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(packet, mat.m), (const u_long128 *)&self->m_pos, (const u_long128 *)&vec));
}

extern "C" void updateZDepth__12EffDust2Prim(EffDust2Prim *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" int init__8EffFire1P7Eff0Arg(EffFire1 *self, EffFire1Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_pos.x = initArg->m_x;
    self->m_pos.y = initArg->m_y;
    self->m_pos.z = initArg->m_z;
    self->m_pos.w = 1.0f;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
    self->m_scale = initArg->m_scale;
    int rnd = effRand();
    self->m_intensity = 1.0f;
    self->m_fade = 0;
    self->m_tick = rnd;
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F23B8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F23C8);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", s_effFireFlickerBitmask);

extern int s_effFireFlickerBitmask;
extern "C" int liveExec__8EffFire1(EffFire1 *self)
{
    unsigned int bits[3];
    float nextIntensity;
    register float clampedIntensity PS2_REG("$f0");
    float intensity;
    unsigned int bitIdx;

    intensity = 0.0f;
    nextIntensity = self->m_intensity + -0.25f;
    self->m_tick = self->m_tick + 1;
    self->m_intensity = nextIntensity;
    if (!(nextIntensity < 0.0f)) {
        intensity = nextIntensity;
    }
    self->m_intensity = intensity;
    bitIdx = ((*(volatile unsigned int *)&self->m_tick) >> 1) % 96U;
    *(m2c_block12 *)bits = *(m2c_block12 *)&s_effFireFlickerBitmask;
    if (bits[bitIdx >> 5] & (1 << SHIFT_COUNT(bitIdx))) {
        clampedIntensity = 1.0f;
        intensity += 0.75f;
        self->m_intensity = intensity;
        if (!(intensity > 1.0f)) {
            clampedIntensity = intensity;
        }
        self->m_intensity = clampedIntensity;
    }
    return 1;
}

extern "C" void effMakeUpright(float *mat);
extern "C" unsigned long long *EffFire1__vfunc_08(EffFire1 *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packet)
{
    if ((self->m_flags & 0xC) == 4) {
        return packet;
    }
    packet = i3dPackViewDmaCall(packet, render->m_curStage);
    packet = i3dEmitStageStateUnpack(packet, render->m_curStage, 1);
    struct { float u0, v0, u1, v1; } texUv;
    EffVec4A8 color = { 1.0f, 1.0f, 1.0f, 1.0f };
    if (self->m_flags & 8) {
        color.w = self->m_fade / 5.0f;
    }
    packet = func_0021B550_i32(packet, 0x42, 0x44);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    EffMat4 mat;
    mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale = { 5.0f, 10.0f, 1.0f, 1.0f };
    effMakeUpright(mat.m[0]);
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = self->m_pos;
    mat.m[3][1] += -5.0f;
    packet = i3dWriteVuMatrixUnpack(packet, mat.m);
    unsigned int idx = (self->m_tick / 6) & 7;
    unsigned int row = idx / 4;
    unsigned int col = idx - row * 4;
    texUv.u0 = (float)(int)col * 0.25f;
    texUv.v0 = (float)(int)row * 0.5f;
    texUv.u1 = texUv.u0 + 0.25f;
    texUv.v1 = texUv.v0 + 0.5f;
    packet = i3dWriteVuVectorUnpack(packet, &texUv.u0);
    packet = i3dWriteVuTwoVectors(packet, (const u_long128 *)mat.m[3], (const u_long128 *)&color);
    packet = func_0021B550_i32(packet, 0x42, 0x48);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 1));
    mat = *(EffMat4 *)cam->m_mat;
    scale.x = scale.y = 100.0f;
    EffVec4A8 eye = *(EffVec4A8 *)mat.m[3];
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = self->m_pos;
    mat.m[3][1] += -1.9999999f;
    effMoveToward(mat.m[3], mat.m[3], &eye.x, self->m_scale + 10.0f);
    packet = i3dWriteVuMatrixUnpack(packet, mat.m);
    texUv.u0 = texUv.v0 = 0.0f;
    texUv.u1 = texUv.v1 = 1.0f;
    packet = i3dWriteVuVectorUnpack(packet, &texUv.u0);
    color.x = self->m_color.x;
    color.y = self->m_color.y;
    color.z = self->m_color.z;
    color.w *= self->m_color.w * (self->m_intensity * 0.15f + 0.85f);
    return i3dKeepPacketCursor(i3dWriteVuTwoVectors(packet, (const u_long128 *)mat.m[3], (const u_long128 *)&color));
}

extern "C" void updateZDepth__8EffFire1(EffFire1 *self)
{
    EffVec4A8 pos = self->m_pos;
    pos.y += -1.9999999f;
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &pos) - (self->m_scale + 10.0f);
}

extern "C" void liveActivateExec__8EffFire1(EffFire1 *self)
{
    int incFade;
    int fade;
    int decFade;
    unsigned short flags;

    fade = self->m_fade;
    flags = self->m_flags;
    decFade = fade - 1;
    incFade = fade + 1;
    if (flags & 4) {
        self->m_fade = incFade;
        if (incFade >= 5) {
            self->m_flags = (unsigned short)(flags & 0xFFF7);
        }
    } else {
        self->m_fade = decFade;
        if (decFade <= 0) {
            self->m_flags = (unsigned short)(flags & 0xFFF7);
        }
    }
}

extern "C" int init__10EffFire1ExP7Eff0Arg(EffFire1Ex *self, EffFire1ExArg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_actor = initArg->m_actor;
    *(m2c_block32 *)self->m_nodeName = *(m2c_block32 *)initArg->m_nodeName;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
    self->m_pos.w = 1.0f;
    self->m_tick = 0;
    self->m_fade = 0;
    *(int *)&self->m_scale = 0;
    return 1;
}

#include "dog/dogactor.h"

extern "C" void updateZDepth__8EffFire1(EffFire1 *self);   // still asm
extern "C" void updateZDepth__10EffFire1Ex(EffFire1Ex *self)
{
    DogVector pos;
    pos.m_z = pos.m_y = pos.m_x = 0.0f;
    pos.m_w = 1.0f;
    DogActor *actor = (DogActor *)self->m_actor;
    int node = actor->getNodeIndexByName(self->m_nodeName);
    ((DogActor *)self->m_actor)->vfunc18(pos, node);
    float x = pos.m_x;
    float y = pos.m_y;
    float z = pos.m_z;
    self->m_pos.x = x;
    self->m_pos.y = y;
    self->m_pos.z = z;
    updateZDepth__8EffFire1(self);
}

extern "C" int init__8EffFire2P7Eff0Arg(EffFire2 *self, EffFire2Arg *initArg)
{
    int initOk;

    void *mat = &self->m_mat;
    initOk = init__4Eff0P7Eff0Arg(self, initArg);
    if (initOk != 0) {
        EffVec4A8 vec = MakeEffVec4A8(initArg->m_rotX, initArg->m_rotY, initArg->m_rotZ, 0.0f);
        i3dVuIdentityMatrix((float (*)[4])mat);
        i3dVuRotateZxy((float (*)[4])mat, (float (*)[4])mat, (const float *)&vec);
        float scaleVal = initArg->m_scale;
        vec.w = 1.0f;
        vec.z = 1.0f;
        vec.y = scaleVal;
        vec.x = scaleVal;
        i3dVuScaleMatrixAll((float (*)[4])mat, (float (*)[4])mat, &vec.x);
        *(m2c_block12 *)self->m_mat.m[3] = *(m2c_block12 *)&initArg->m_pos;
        initOk = 1;
        self->m_alpha = initArg->m_alpha;
        self->m_tick = 0;
    }
    return initOk;
}

extern "C" int liveExec__8EffFire2(EffFire2 *self)
{
    self->m_tick = self->m_tick + 1;
    return 1;
}


extern "C" void renderMain__8EffFire2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffFire2 *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packet)
{
    unsigned long long *cmd0 = i3dPackViewDmaCall(func_0021B550_i32(packet, 0x42, 0x44), render->m_curStage);
    cmd0 = i3dPackDmaRefGif(cmd0, i3dRenderNodeGetPacketSlot(node, 0));
    unsigned long long *cmd1 = i3dEmitStageStateUnpack(cmd0, render->m_curStage, 1);
    unsigned int idx = (self->m_tick >> 2) & 3;
    unsigned int row = idx / 2;
    unsigned int col = idx - row * 2;
    struct { float u0, v0, u1, v1; } texUv;
    texUv.v0 = (float)(int)row * 0.5f;
    texUv.u0 = (float)(int)col * 0.5f;
    texUv.v1 = texUv.v0 + 0.5f;
    texUv.u1 = texUv.u0 + 0.5f;
    unsigned long long *cmd2 = i3dWriteVuVectorUnpack(cmd1, &texUv.u0);
    struct Color4 {
        float x, y, z, w;
        static inline Color4 make(float x, float y, float z, float w) {
            Color4 made;
            made.x = x;
            made.y = y;
            made.z = z;
            made.w = w;
            return made;
        }
    } __attribute__((aligned(8)));
    Color4 color = Color4::make(1.0f, 1.0f, 1.0f, self->m_alpha);
    i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(cmd2, self->m_mat.m), (const u_long128 *)self->m_mat.m[3], (const u_long128 *)&color));
}

extern "C" void updateZDepth__8EffFire2(EffFire2 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, self->m_mat.m[3]);
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2438);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2448);
INCLUDE_RODATA("asm/nonmatchings/unk/EffFire1", D_002F2458);

extern "C" int init__7EffFog1P7Eff0Arg(EffFog1 *self, EffFog1Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_sizeX = initArg->m_sizeX;
    self->m_sizeY = initArg->m_sizeY;
    self->m_unk58 = self->m_unk5C = 1.0f;
    *(m2c_block16 *)&self->m_pos = *(m2c_block16 *)&initArg->m_pos;
    self->m_pos.w = 1.0f;
    if (initArg->m_centerY != 0) {
        self->m_pos.y -= self->m_sizeY * 0.5f;
    }
    self->m_basePos = self->m_pos;
    self->m_alpha = initArg->m_alpha;
    self->m_driftSpeed = initArg->m_driftSpeed;
    self->m_tick = (effRand() * 540) / 255;
    return 1;
}

extern "C" int liveExec__7EffFog1(EffFog1 *self)
{
    int nextTick;

    nextTick = (self->m_tick + 1) % 540;
    self->m_tick = nextTick;
    if (nextTick == 0) {
        self->m_pos = self->m_basePos;
    }
    return 1;
}

extern "C" void EffFog1__vfunc_08(EffFog1 *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packetPtr)
{
    unsigned long long *packet = i3dPackViewDmaCall(func_0021B550_i32(packetPtr, 0x42, 0x44), render->m_curStage);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    self->m_pos.x += mat.m[0][0] * self->m_driftSpeed;
    self->m_pos.z += mat.m[0][2] * self->m_driftSpeed;
    i3dVuScaleMatrixAll(mat.m, mat.m, &self->m_sizeX);
    *(EffVec4A8 *)mat.m[3] = self->m_pos;
    float fade[10] = { 0.0f, 0.0f, 0.5f, 1.0f, 0.6f, 1.0f, 0.6f, 1.0f, 0.5f, 0.0f };
    EffFire1Quad colors = {
        { { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f },
          { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } }
    };
    effApplyFog((EffVec3 *)&colors.m_v[0], self->m_zDepth);
    effApplyAmbient(&colors.m_v[0].x);
    colors.m_v[1] = colors.m_v[2] = colors.m_v[3] = colors.m_v[0];
    int fadeIdx2 = (self->m_tick + 45) % 540 / 60;
    colors.m_v[2].w = colors.m_v[0].w = (fade[fadeIdx2] + (fade[fadeIdx2 + 1] - fade[fadeIdx2]) * ((self->m_tick + 45) % 60) / 60.0f) * self->m_alpha;
    int fadeIdx = self->m_tick % 540 / 60;
    colors.m_v[3].w = colors.m_v[1].w = (fade[fadeIdx] + (fade[fadeIdx + 1] - fade[fadeIdx]) * (self->m_tick % 60) / 60.0f) * self->m_alpha;
    EffFire1Quad positions = {
        { { -0.5f, -0.5f, 0.0f, 1.0f }, { 0.5f, -0.5f, 0.0f, 1.0f },
          { -0.5f, 0.5f, 0.0f, 1.0f }, { 0.5f, 0.5f, 0.0f, 1.0f } }
    };
    EffFire1Quad texCoords = {
        { { 0.0f, 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 1.0f, 0.0f },
          { 0.0f, 1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f, 0.0f } }
    };
    i3dBuildTexColorStripPacket(packet, &mat, 4, texCoords.m_v, colors.m_v, positions.m_v, 0);
}

extern "C" void updateZDepth__7EffFog1(EffFog1 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" int init__7EffFog2P7Eff0Arg(EffFog2 *self, EffFog2Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_tick = -1;
    *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&initArg->m_pos;
    self->m_radius = initArg->m_radius;
    self->m_angle = effWrapAngle(initArg->m_angle);
    self->m_scale = initArg->m_scale;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
    return 1;
}

struct EffFog2PrimArg : public Eff0Arg {
    EffVec3 m_pos;                      // +0x10..+0x1B
    float m_angle;                      // +0x1C
    float m_scale;                      // +0x20
    EffVec4 m_color;                    // +0x24..+0x33
    unsigned char m_pad34[0x4C];        // +0x34..+0x7F
}; // size 0x80
extern "C" int EffFog2__vfunc_05(EffFog2 *self)
{
    self->m_tick++;
    if (self->m_tick % 30 == 0) {
        EffMat4 mat;
        float randOfs = (float)((effRand() + self->m_tick) % 255) / 255.0f - 0.5f;
        i3dVuIdentityMatrix(mat.m);
        i3dVuRotateY(mat.m, mat.m, self->m_angle);
        EffFog2PrimArg param;
        param.m_kind = 0x19;
        param.m_delay = 0;
        param.m_pos.x = self->m_pos.x + mat.m[0][0] * self->m_radius * randOfs;
        param.m_pos.y = self->m_pos.y + mat.m[0][1] * self->m_radius * randOfs;
        param.m_pos.z = self->m_pos.z + mat.m[0][2] * self->m_radius * randOfs;
        param.m_angle = effWrapAngle(self->m_angle + (randOfs * 90.0f * 3.1415926f) / 180.0f);
        param.m_scale = self->m_scale;
        param.m_color = self->m_color;
        effSpawn(g_effScene->getEffMan(), &param);
    }
    return 1;
}

extern "C" int EffFog2Prim__vfunc_02(EffFog2Prim *obj, EffFog2PrimArg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(obj, initArg)) {
        return 0;
    }
    register EffFog2Prim *self PS2_REG("$16") = obj;
    self->m_size = effRand() * 40.0f / 255.0f + 60.0f;
    float percent = 100.0f;
    *(EffVec4 *)&self->m_color = initArg->m_color;
    self->m_from = initArg->m_pos;
    float dist = self->m_size * 0.2f + 15.0f;
    float height = -self->m_from.y;
    EffMat4 mat;
    i3dVuIdentityMatrix(mat.m);
    i3dVuRotateY(mat.m, mat.m, initArg->m_angle);
    float fromX = self->m_from.x;
    dist *= height;
    float dirX = mat.m[2][0];
    register float dirZ PS2_REG("$f1") = mat.m[2][2];
    height *= 150.0f;
    float fromZ = self->m_from.z;
    float toY = self->m_size;
    dist /= percent;
    int posZ = *(int *)&self->m_from.z;
    register float ratio PS2_REG("$f6") = 0.4f;
    toY = -toY;
    float fromY = self->m_from.y;
    toY *= ratio;
    mat.m[0][3] = 1.0f;
    height /= percent;
    dirX *= dist;
    dirZ *= dist;
    self->m_to.y = toY;
    float deltaY = toY - fromY;
    fromX += dirX;
    dirZ = fromZ + dirZ;
    self->m_to.x = fromX;
    self->m_to.z = dirZ;
    *(long64 *)&self->m_pos.x = *(long64 *)&self->m_from.x;
    self->m_moveFrames = (int)height;
    *(int *)&self->m_pos.z = posZ;
    self->m_posW = 1.0f;
    self->m_tick = 0;
    mat.m[0][1] = deltaY;
    float deltaZ = dirZ - fromZ;
    mat.m[0][2] = deltaZ;
    mat.m[0][0] = fromX - self->m_from.x;
    float moveSpeed = effVecLength3(mat.m[0]) / self->m_moveFrames;
    mat.m[0][1] = 0.0f;
    self->m_speed = moveSpeed;
    self->m_life = self->m_moveFrames + (int)((initArg->m_scale - effVecLength3(mat.m[0])) / self->m_speed);
    return 1;
}

extern "C" float cosf(float);
extern "C" float sinf(float);
extern "C" int EffFog2Prim__vfunc_05(EffFog2Prim *self)
{
    if (++self->m_tick >= self->m_life) {
        return 0;
    }
    self->m_step = self->m_nextStep;
    switch (self->m_nextStep) {
    case 0: {
        EffVec4A8 from = { self->m_from.x, self->m_from.y, self->m_from.z, 1.0f };
        EffVec4A8 endPos = { self->m_to.x, self->m_to.y, self->m_to.z, 1.0f };
        float cosLerp = 1.0f - cosf(self->m_tick * 90.0f / self->m_moveFrames * 3.1415926f / 180.0f);
        float sinLerp = sinf(self->m_tick * 90.0f / self->m_moveFrames * 3.1415926f / 180.0f);
        EffVec3 deltaVec;
        i3dVuSubtractVector(&deltaVec.x, &endPos.x, &from.x);
        self->m_pos.x = self->m_from.x + deltaVec.x * cosLerp;
        self->m_pos.y = self->m_from.y + deltaVec.y * sinLerp;
        self->m_pos.z = self->m_from.z + deltaVec.z * cosLerp;
        if (self->m_tick == self->m_moveFrames) {
            deltaVec.y = 0.0f;
            i3dVuNormalizeVector(&deltaVec.x, &deltaVec.x);
            i3dVuScaleVector(&deltaVec.x, &deltaVec.x, self->m_speed);
            *(long64 *)&self->m_from.x = *(long64 *)&deltaVec.x;
            *(int *)&self->m_from.z = *(int *)&deltaVec.z;
            self->m_nextStep = 10;
        }
        break;
    }
    case 10:
        self->m_pos.x += self->m_from.x;
        self->m_pos.z += self->m_from.z;
        break;
    }
    return 1;
}

extern "C" void EffFog2Prim__vfunc_08(EffFog2Prim *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packetPtr)
{
    unsigned long long *packet = i3dPackViewDmaCall(func_0021B550_i32(packetPtr, 0x42, 0x44), render->m_curStage);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale;
    {
        float quadSize = self->m_size;
        EffVec4A8 scaleVec = { quadSize, quadSize, 1.0f, 1.0f };
        scale = scaleVec;
    }
    effMatRotateZ(mat.m, effWrapAngle((self->m_tick + self->m_moveFrames * 3) * 0.005235987f));
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = *(EffVec4A8 *)&self->m_pos;
    EffFire1Quad colors;
    colors.m_v[0] = self->m_color;
    effApplyFog((EffVec3 *)&colors.m_v[0], self->m_zDepth);
    effApplyAmbient(&colors.m_v[0].x);
    colors.m_v[1] = colors.m_v[2] = colors.m_v[3] = colors.m_v[0];
    float alpha;
    if (self->m_tick < 30) {
        alpha = self->m_tick / 30.0f;
    } else if (self->m_life - self->m_tick < 30) {
        alpha = (self->m_life - self->m_tick) / 30.0f;
    } else {
        alpha = 1.0f;
    }
    for (int i = 0; i < 4; i++) {
        int sampleTick = self->m_tick + i * 20;
        float fade[5] = { 0.0f, 1.0f, 1.0f, 1.0f, 0.0f };
        int fadeIdx = sampleTick % 80 / 20;
        colors.m_v[i].w *= (fade[fadeIdx] + (fade[fadeIdx + 1] - fade[fadeIdx]) * (sampleTick % 20) / 20.0f) * alpha;
    }
    EffFire1Quad positions = {
        { { -0.5f, -0.5f, 0.0f, 1.0f }, { 0.5f, -0.5f, 0.0f, 1.0f },
          { -0.5f, 0.5f, 0.0f, 1.0f }, { 0.5f, 0.5f, 0.0f, 1.0f } }
    };
    EffFire1Quad texCoords = {
        { { 0.0f, 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 1.0f, 0.0f },
          { 0.0f, 1.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f, 0.0f } }
    };
    i3dBuildTexColorStripPacket(packet, &mat, 4, texCoords.m_v, colors.m_v, positions.m_v, 0);
}

extern "C" void updateZDepth__11EffFog2Prim(EffFog2Prim *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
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
static inline const MagFogParam &fogBase(MagScene *scene) { return scene->m_fogBlock.m_base; }

extern "C" void fog3Apply(int fadeIn, int frames)
{
    MagFogParam src = fogBase(&D_006FBD80);
    Fog3Entry *entry = g_fogCurEntry;
    MagFogParam dst;
    dst.m_near = src.m_near * entry->m_distScale;
    float fadeRange = src.m_max - src.m_min;
    dst.m_min = src.m_min + fadeRange * entry->m_minLerp;
    dst.m_far = src.m_far * entry->m_distScale;
    dst.m_max = src.m_max * entry->m_maxScale;
    dst.m_color[0] = (float)entry->r / 255.0f;
    dst.m_color[1] = (float)entry->g / 255.0f;
    dst.m_color[2] = (float)entry->b / 255.0f;
    dst.m_color[3] = 0.0f;
    if (fadeIn != 0) {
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
    sceneAddFog(g_magSystem.getScene(), color, frames);
}

EffFog3::~EffFog3()
{
    m_vtbl = _vt$7EffFog3;
    g_fogCurEntry = 0;
}

extern "C" int init__7EffFog3P7Eff0Arg(EffFog3 *self, Eff0Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    BedPfh pfh;
    int target = D_007A3210;
    pfh.setTop(((EffFog3Res *)self->m_parent)->m_pfhTop);
    EffFog3Res *fogRes = (EffFog3Res *)self->m_parent;
    g_fogCurEntry = (Fog3Entry *)pfh.getFileTop(fogRes->m_cnt0 + fogRes->m_cnt1 + fogRes->m_cnt2);
    while (g_fogCurEntry->id != -1 && g_fogCurEntry->id != target) {
        g_fogCurEntry++;
    }
    g_fogActiveBits = 0;
    self->m_interval = 0x1E;
    self->m_tick = 0;
    if (emyIsAnyAlive()) {
        g_fogActiveBits |= 1;
        fog3Apply(1, 0);
    }
    return 1;
}

extern "C" int liveExec__7EffFog3(EffFog3 *self)
{
    EffSpawnParam param;
    unsigned int nextTick;
    int nextInterval;

    nextTick = self->m_tick + 1;
    self->m_tick = nextTick;
    if ((nextTick % self->m_interval) == 0) {
        if (g_fogActiveBits & 1) {
            if (emyAreAllDead()) {
                param.m_kind = 0x1C;
                param.m_delay = 0x96;
                effSpawn((EffMan *)((g_effScene->m_eff_man)), (Eff0Arg *)&param);
                nextInterval = 0xB4;
                goto done;
            }
        } else {
            if (emyIsAnyAlive()) {
                param.m_delay = 0;
                param.m_kind = 0x1B;
                effSpawn((EffMan *)((g_effScene->m_eff_man)), (Eff0Arg *)&param);
            }
        }
        nextInterval = 0x1E;
    done:
        self->m_interval = nextInterval;
        self->m_tick = 0;
    }
    return 1;
}

extern "C" int init__11EffFog3DarkP7Eff0Arg(Eff0 *self, Eff0Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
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
