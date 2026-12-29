#include "include_asm.h"
#include "unk/MagLifeWindowDebug.h"
#include "mag/magscene.h"
#include "m2c.h"
#include "unk/EffWater1.h"
#include "mw/i3d.h"
#include "bed/bedmemory.h"
#include "dog/dogtexinfo.h"
#include "unk/EffMan.h"
#include "mw/i3dbuild.h"
#include "dog/dogcamera.h"
#include "dog/doglightpool.h"

extern "C" int addLight__8MagSceneii(int, int, int);
int effRand();                        // unk/Eff0.cpp

struct Steam2Param {
    int m_kind;
    int unk04;
    int m_delay;
    unsigned long long *m_parent;
    float pos[4];
    float m_alpha;
    char pad24[0x5C];
};

extern "C" {
extern char D_002F2E10[];
extern char D_002F2E28[];
extern char D_002F2E50[];
void ror_assert(const char *file, int line, const char *expr);
void muzzleStepLayer(EffMuzzleFlash1 *arg0, EffMuzzleFlashLayer *layer, short alphaAccel, float fparg0);
}

// DogLightPool::getPoint (line 0x83 of dog/doglightpool.h), with the
// assert strings this file's .rodata holds.
static inline DogLightPoint *effGetPoint(DogLightPool *pool, int idx)
{
    ((idx >= 0 && idx < pool->m_num[2]) ? (void)0 : ror_assert(D_002F2E10, 0x83, D_002F2E28));
    ((pool->m_light[2]) ? (void)0 : ror_assert(D_002F2E10, 0x83, D_002F2E50));
    return &((DogLightPoint *)pool->m_light[2])[idx];
}

struct EffResEntry {
    int m_active;                          // +0x00
    signed char m_name;                  // +0x04
    char pad05[0x1F];                   // +0x05..+0x23
    int m_keepMask;                          // +0x24
    void *m_buf;                        // +0x28
    int m_refCount;                          // +0x2C
    int m_res[8];                       // +0x30..+0x4F
    int m_binCount;                          // +0x50
    int m_modelCount;                          // +0x54
    int m_texCount;                          // +0x58
};

struct EffTexWrap {
    char pad00[0x8];
    unsigned short unk08;
};

typedef EffVec4A8 MfVec;
struct SteamV4 { float x; float y; int z; int w; } __attribute__((aligned(8)));

// The argument of muzzleDrawLayer: one layer of a muzzle flash, drawn facing
// the scene camera.
struct EffMfDrawArg {
    EffMuzzleFlashLayer *m_layer;       // +0x00
    DogCamera *m_camera;                // +0x04
    I3dRenderNode *m_node;              // +0x08
    unsigned long long *m_pkt;          // +0x0C: the packet, advanced
    float m_depth;                      // +0x10: moved along the view's Z
    short m_nodeNo;                     // +0x14
};

extern "C" void __4Eff0(Eff0 *);      // unk/Eff0.cpp
extern "C" void cloud1SetRandomPos(EffCloud1 *);
struct SctCell;
extern "C" void effWater3NewDrop(const EffWater3 *, EffVec4 *, const EffWater3Entry *);   // unk/SctLayer.cpp
extern "C" void effWater3NewRipple(const EffWater3 *, EffVec4 *, const EffWater3Entry *);   // unk/SctLayer.cpp
extern "C" int effWater3IsCellSeen(const SctCell *, const float *, I3dViewState *);
extern "C" unsigned long long *effWater3DrawCell(EffWater3 *, unsigned long long *, EffWater3Entry *);
extern "C" void muzzleDrawLayer(EffMuzzleFlash1 *, EffMfDrawArg *);
int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" unsigned long long *muzzleDrawSmoke(EffMuzzleFlash1 *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" unsigned long long *muzzleDrawFlash(EffMuzzleFlash1 *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern MfVec s_effMuzzleUvRect;
extern float D_002F2FB0;
extern "C" char _vt$9EffWater1[];
extern "C" char _vt$10EffReload1[];
extern "C" char _vt$9EffWater3[];
extern BedMemory g_bedMemory;
extern int g_effWaterActiveCount;

extern "C" void effManFreeRes(EffMan *self, int resIdx, int force)
{
    int *texIds;
    int texInfo;
    int texIdx;
    EffResEntry *entry;

    entry = (EffResEntry *)&self->m_entries[resIdx];
    if (entry->m_active == 0) {
        return;
    }
    if (force == 0 && (entry->m_keepMask & 1)) {
        return;
    }
    texIds = entry->m_res;
    texIdx = 0;
    texInfo = (int)&((MagScene *)self->m_scene)->m_tex_info;
    entry->m_binCount = 0;
    entry->m_modelCount = 0;
    if (entry->m_texCount > 0) {
        do {
            ((DogTexInfo *)texInfo)->releaseTex(*texIds++);
            texIdx++;
        } while (texIdx < entry->m_texCount);
    }
    entry->m_texCount = 0;
    if (entry->m_buf != 0) {
        g_bedMemory.free(entry->m_buf);
        entry->m_buf = 0;
    }
    entry->m_active = 0;
    entry->m_name = 0;
    entry->m_keepMask = 0;
    entry->m_refCount = 0;
}

extern "C" void effManFreeAllRes(EffMan *self, int force)
{
    int i;

    for (i = 0; i < 16; i++) {
        effManFreeRes(self, i, force);
    }
}

extern "C" int init__15EffMuzzleFlash1P7Eff0Arg(EffMuzzleFlash1 *self, EffMuzzleFlash1Arg *args)
{
    if (!init__4Eff0P7Eff0Arg(self, args)) {
        return 0;
    }
    unsigned char rnd = (unsigned int)effRand() % 18U;
    *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&args->m_pos;
    self->m_flash.m_alpha = 0x7F00;
    self->m_pos.w = 1.0f;
    self->m_flash.m_size = 10.0f;
    self->m_flash.m_alphaVel = -0x3200;
    self->m_smoke.m_size = 40.0f;
    self->m_smoke.m_alpha = 0x6000;
    self->m_smoke.m_alphaVel = -0x700;
    *(int *)&self->m_flash.m_offsetY = 0;
    *(int *)&self->m_smoke.m_offsetY = 0;
    self->m_flash.m_angle = ((float)(rnd * 17) * 3.14159265f) / 180.0f;
    self->m_smoke.m_angle = ((float)(rnd * 20) * 3.14159265f) / 180.0f;
    int lightId = addLight__8MagSceneii((int)g_effScene, 2, 3);
    self->m_lightId = lightId;
    DogLightPoint *lightPt = effGetPoint(g_effScene->m_light_pool, lightId);
    *(MfVec *)lightPt->m_pos = *(MfVec *)&self->m_pos;
    lightPt->m_color[0] = lightPt->m_color[1] = lightPt->m_color[2] = lightPt->m_color[3] = 0.0f;
    return 1;
}

extern "C" int liveExec__15EffMuzzleFlash1(EffMuzzleFlash1 *self)
{
    if (self->m_flash.m_alpha >= 0x100) {
        muzzleStepLayer(self, &self->m_flash, -0x180, 20.0f);
        DogLightPoint *lightPt = effGetPoint(g_effScene->m_light_pool, self->m_lightId);
        float glow = (float)self->m_flash.m_alpha * 150.0f * (1.0f / 32768.0f);
        lightPt->m_color[3] = 0.0f;
        lightPt->m_color[0] = lightPt->m_color[1] = lightPt->m_color[2] = glow;
    } else {
        int lightId = self->m_lightId;
        if (lightId != -1) {
            ((DogLightPool *)g_effScene->m_light_pool)->freeID(2, lightId);
            self->m_lightId = -1;
        }
    }
    if (self->m_smoke.m_alpha >= 0x100) {
        muzzleStepLayer(self, &self->m_smoke, 0x40, 2.5f);
        self->m_smoke.m_offsetY -= 2.25f;
        self->m_smoke.m_angle += 0.026179936f;
    }
    if (self->m_smoke.m_alpha >= 0x100 || self->m_flash.m_alpha >= 0x100) {
        return 1;
    }
    return 0;
}

extern "C" void muzzleStepLayer(EffMuzzleFlash1 *arg0, EffMuzzleFlashLayer *layer, short alphaAccel, float fparg0)
{
    int temp = (unsigned short)layer->m_alphaVel;

    layer->m_alpha = (short)((unsigned short)layer->m_alpha + temp);
    layer->m_alphaVel = (short)(alphaAccel + temp);
    layer->m_size = layer->m_size + fparg0;
}

extern "C" void renderMain__15EffMuzzleFlash1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffMuzzleFlash1 *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    MfVec vec;
    float baseDepth;
    float smokeDepth;
    unsigned long long *outPkt;
    unsigned long long *basePkt;

    basePkt = i3dPackViewDmaCall(pkt, renderParam->m_curStage);
    I3dRenderStage *stage = renderParam->m_curStage;
    vec = s_effMuzzleUvRect;
    outPkt = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(basePkt, stage, 1), (const float *)&vec);
    vec = self->m_pos;
    baseDepth = effGetCameraDepth(&g_effScene->m_camera, &vec);
    vec.y += self->m_smoke.m_offsetY;
    smokeDepth = effGetCameraDepth(&g_effScene->m_camera, &vec);
    if (baseDepth < smokeDepth) {
        outPkt = muzzleDrawSmoke(self, renderParam, node, outPkt);
        outPkt = muzzleDrawFlash(self, renderParam, node, outPkt);
    } else {
        outPkt = muzzleDrawFlash(self, renderParam, node, outPkt);
        outPkt = muzzleDrawSmoke(self, renderParam, node, outPkt);
    }
    i3dKeepPacketCursor(outPkt);
}

extern "C" unsigned long long *muzzleDrawSmoke(EffMuzzleFlash1 *self, EffRenderParam *arg1, I3dRenderNode *node, unsigned long long *pkt)
{
    EffMfDrawArg stack;

    if (self->m_smoke.m_alpha < 0x100) {
        return pkt;
    }
    stack.m_node = node;
    stack.m_camera = g_effScene->getCamera();
    stack.m_pkt = func_0021B550_i32(pkt, 0x42, 0x44);
    stack.m_layer = &self->m_smoke;
    stack.m_depth = 1.0f;
    stack.m_nodeNo = 1;
    muzzleDrawLayer(self, &stack);
    return stack.m_pkt;
}

extern "C" unsigned long long *muzzleDrawFlash(EffMuzzleFlash1 *self, EffRenderParam *arg1, I3dRenderNode *node, unsigned long long *pkt)
{
    EffMfDrawArg stack;

    if (self->m_flash.m_alpha < 0x100) {
        return pkt;
    }
    stack.m_node = node;
    stack.m_camera = g_effScene->getCamera();
    stack.m_pkt = func_0021B550_i32(pkt, 0x42, 0x48);
    stack.m_layer = &self->m_flash;
    stack.m_depth = 0.0f;
    stack.m_nodeNo = 0;
    muzzleDrawLayer(self, &stack);
    return stack.m_pkt;
}

extern "C" void muzzleDrawLayer(EffMuzzleFlash1 *self, EffMfDrawArg *drawArg)
{
    EffMat4 mat;
    DogCamera *cam = drawArg->m_camera;
    unsigned long long *ctx = drawArg->m_pkt;

    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;

    EffMuzzleFlashLayer *layer = drawArg->m_layer;
    EffVec4A8 scale = { layer->m_size, layer->m_size, 1.0f, 1.0f };
    EffVec4A8 color = { 1.0f, 1.0f, 1.0f, (float)layer->m_alpha * (1.0f / 32768.0f) };
    effMatRotateZ(mat.m, layer->m_angle);
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);

    *(EffVec4A8 *)mat.m[3] = self->m_pos;
    mat.m[3][0] += mat.m[2][0] * drawArg->m_depth;
    mat.m[3][1] += mat.m[2][1] * drawArg->m_depth + drawArg->m_layer->m_offsetY;
    mat.m[3][2] += mat.m[2][2] * drawArg->m_depth;

    drawArg->m_pkt = i3dWriteVuTwoVectors(
        i3dWriteVuMatrixUnpack(
            i3dPackDmaRefGif(ctx, i3dRenderNodeGetPacketSlot(drawArg->m_node, drawArg->m_nodeNo)),
            mat.m),
        (const u_long128 *)mat.m[3],
        (const u_long128 *)&color);
}

extern "C" void updateZDepth__15EffMuzzleFlash1(EffMuzzleFlash1 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" void __10EffReload1(EffReload1 *);
struct EffReload1Ctor_1790E4 : EffReload1 {
    EffReload1Ctor_1790E4() asm("__10EffReload1");
};

EffReload1Ctor_1790E4::EffReload1Ctor_1790E4()
{
    __4Eff0(this);
    m_vtbl = _vt$10EffReload1;
    m_buf = 0;
    m_nodeMap = 0;
}

EffReload1::~EffReload1()
{
    m_vtbl = _vt$10EffReload1;
    if (m_buf != 0) {
        g_bedMemory.free(m_buf);
    }
    if (m_nodeMap != 0) {
        g_bedMemory.free(m_nodeMap);
    }
}

extern "C" int init__10EffReload1P7Eff0Arg(EffReload1 *self, EffReload1Arg *args)
{
    struct { float x, y, z; int w; } stack;
    int model;
    int bulletCount;
    int posturePtr;
    int nodeCount;
    EffMat4 *mat;
    EffResEntry *res;
    char *animBuf;
    DogTexInfo *texInfo;

    if (!init__4Eff0P7Eff0Arg(self, args)) {
        return 0;
    }
    bulletCount = args->m_bulletCount;
    if (bulletCount > 6) {
        bulletCount = 6;
    }
    if (bulletCount <= 0) {
        self->m_model = 0;
        return 1;
    }
    mat = &self->m_mat;
    model = ((EffResEntry *)args->m_parent)->m_res[0];
    texInfo = &g_effScene->m_tex_info;
    self->m_model = model;
    res = (EffResEntry *)args->m_parent;
    self->m_motion = res->m_res[res->m_binCount + bulletCount - 1];
    i3rRootAssignTextures((tag_I3rRoot_s *)model, texInfo->m_tex_info, texInfo->m_num_tex);
    self->m_nodeMap = effMakeNodeTable((void *)self->m_model, (void *)self->m_motion);
    nodeCount = i3rRootGetRootNodeCount((tag_I3rRoot_s *)self->m_model);
    animBuf = (char *)g_bedMemory.alloc(nodeCount * 0xB0, -1);
    posturePtr = (int)(animBuf + (nodeCount * 0x30));
    self->m_buf = animBuf;
    self->m_posture = posturePtr;
    self->m_matrix = posturePtr + (nodeCount << 6);
    i3rRootCopyLocalMatrices((tag_I3rRoot_s *)self->m_model, (void *)posturePtr);
    i3dVuIdentityMatrix((float (*)[4])mat);
    float rotX = args->m_rotX;
    float rotY = args->m_rotY;
    float rotZ = args->m_rotZ;
    stack.y = rotY;
    stack.x = rotX;
    stack.z = rotZ;
    stack.w = 0;
    i3dVuRotateZxy((float (*)[4])mat, (float (*)[4])mat, &stack.x);
    self->m_mat.m[3][0] = args->m_posX;
    self->m_mat.m[3][1] = args->m_posY;
    self->m_mat.m[3][2] = args->m_posZ;
    self->m_frame = 0;
    return 1;
}

extern "C" int liveExec__10EffReload1(EffReload1 *self)
{
    int nextFrame;

    if (self->m_model != 0) {
        nextFrame = self->m_frame + 1;
        self->m_frame = nextFrame;
        if (((float)nextFrame / 60.0f) < i3mRootGetMotionFrameCount((void *)self->m_motion)) {
            return 1;
        }
    }
    return 0;
}

extern "C" void renderPreMain__10EffReload1PQ24Eff011RENDERPARAM(EffReload1 *self, EffRenderParam *renderParam)
{
    if (self->m_model != 0) {
        i3mRootSamplePosture((void *)self->m_motion, (tag_I3mPosture_s *)self->m_buf, 0x111, (float)self->m_frame / 60.0f);
        func_0022F7A0((tag_I3mPosture_s *)self->m_buf, (void *)self->m_posture, (short *)self->m_nodeMap);
        i3rRootComposeModelMatrices((void *)self->m_model, (const void *)self->m_matrix, (const void *)self->m_posture);
        i3dCallLocked((void *)renderParam->m_curStage, (void *)self->m_model, (void *)self->m_matrix, &self->m_mat, 0);
    }
}

extern "C" int init__9EffSteam1P7Eff0Arg(EffSteam1 *self, EffSteam1Arg *args)
{
    SteamV4 rotVec;
    SteamV4 tmpVec;
    int minTime;
    int period;
    EffMat4 *mat;

    mat = &self->m_mat;
    if (init__4Eff0P7Eff0Arg(self, args) != 0) {
        self->m_scale = args->m_scale;
        self->m_speed = args->m_speed;
        minTime = args->m_minTime;
        self->m_minTime = minTime;
        int clampedMin = (minTime >= 0) ? minTime : 0;
        period = minTime + args->m_addTime;
        self->m_minTime = clampedMin;
        self->m_period = (period >= 1) ? period : 1;
        int rnd = effRand();
        float periodF = (float)self->m_period;
        tmpVec.z = 0;
        tmpVec.w = 0;
        *(long long *)&rotVec.z = *(long long *)&tmpVec.z;
        self->m_timer24 = (int)((periodF * (float)rnd) / 255.0f);
        float rotX = args->m_rotX;
        float rotY = args->m_rotY;
        tmpVec.x = rotX;
        tmpVec.y = rotY;
        *(long long *)&rotVec.x = *(long long *)&tmpVec.x;
        i3dVuIdentityMatrix((float (*)[4])mat);
        i3dVuRotateZxy((float (*)[4])mat, (float (*)[4])mat, &rotVec.x);
        *(m2c_block12 *)self->m_mat.m[3] = *(m2c_block12 *)&args->m_pos;
        *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&args->m_color;
        return 1;
    }
    return 0;
}

#include "mag/magscene.h"
struct SteamV4yz { int x; float y; float z; int w; } __attribute__((aligned(8)));
struct EffSteam1Param : EffSteam1PrimArg { int m_pad[17]; };
extern "C" void i3dVuRotateXyz(float (*)[4], float (*)[4], const float *);

extern "C" int EffSteam1__vfunc_05(EffSteam1 *self)
{
    if (self->m_flags & 4) {
        return 1;
    }
    int timer = (self->m_timer24 + 1) % self->m_period;
    self->m_timer24 = timer;
    if (timer < self->m_minTime) {
        if ((timer % 3) == 0) {
            int burstIdx = timer / 3;
            EffMat4 mat;
            SteamV4yz rotVec;
            SteamV4yz randVec;
            EffSteam1Param param;

            randVec.x = 0;
            randVec.y = (((((float)effRand() * 30.0f) / 255.0f) - 15.0f) * 3.1415926f) / 180.0f;
            {
                int rndZ = effRand();
                randVec.w = 0;
                *(long long *)&rotVec.x = *(long long *)&randVec.x;
                randVec.z = (((((float)rndZ * 360.0f) / 255.0f) - 180.0f) * 3.1415926f) / 180.0f;
                *(long long *)&rotVec.z = *(long long *)&randVec.z;
            }
            i3dVuIdentityMatrix(mat.m);
            i3dVuRotateXyz(mat.m, mat.m, (const float *)&rotVec);
            i3dVuMultiplyMatrix(mat.m, self->m_mat.m, mat.m);

            param.m_kind = 0x2A;
            param.m_posPtr = (EffVec4 *)self->m_mat.m[3];
            param.m_delay = 0;
            *(m2c_block12 *)&param.m_dirX = *(m2c_block12 *)mat.m[2];
            {
                float rnd = ((float)effRand() * 0.34999990463256836f) / 255.0f;
                register float half PS2_REG("$f2") = 0.5f;
                float fadeSpeed = half;
                param.m_scale = self->m_scale;
                param.m_speed = self->m_speed * (rnd + 0.75f);
                register float fade PS2_REG("$f4") = 1.0f - ((float)(burstIdx * burstIdx) * 0.0009999999310821295f);
                *(m2c_block16 *)&param.m_color = *(m2c_block16 *)&self->m_color;
                param.m_fadeSpeed = fade;
                if (!(fade < half)) {
                    fadeSpeed = fade;
                }
                param.m_fadeSpeed = fadeSpeed;
            }
            effSpawn((EffMan *)g_effScene->m_eff_man, &param);
        }
    }
    return 1;
}

extern "C" int init__13EffSteam1PrimP7Eff0Arg(EffSteam1Prim *self, EffSteam1PrimArg *args)
{
    float speed;
    EffVec4 *posPtr;

    if (!init__4Eff0P7Eff0Arg(self, args)) {
        return 0;
    }
    self->m_scale = args->m_scale;
    posPtr = args->m_posPtr;
    *(m2c_block16 *)&self->m_pos = *(m2c_block16 *)posPtr;
    self->m_pos.w = 1.0f;
    speed = args->m_speed * 15.0f;
    self->m_vel.x = args->m_dirX * speed;
    self->m_vel.y = args->m_dirY * speed;
    self->m_vel.z = args->m_dirZ * speed;
    self->m_size = 20.0f;
    self->m_alpha = 0.3999999836087227f;
    self->m_alphaVel = 0.029999999795109034f;
    self->m_unk4C = 0;
    self->m_fadeSpeed = args->m_fadeSpeed;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&args->m_color;
    return 1;
}

extern "C" int liveExec__13EffSteam1Prim(EffSteam1Prim *self)
{
    float nextAlpha;
    int alive;
    EffVec4 *pos;
    EffVec3 *vel;

    vel = &self->m_vel;
    alive = 0;
    nextAlpha = self->m_alpha + self->m_alphaVel;
    self->m_alpha = nextAlpha;
    if (!(nextAlpha <= 0.0f)) {
        if (nextAlpha >= 1.0f) {
            self->m_alpha = 1.0f;
            self->m_alphaVel = self->m_fadeSpeed * -0.06999999471008778f;
        }
        i3dVuScaleVector((float *)vel, (float *)vel, 0.95f);
        pos = &self->m_pos;
        i3dVuAddVector((float *)pos, (float *)pos, (float *)vel);
        self->m_size = self->m_size + 4.5f;
        alive = 1;
    }
    return alive;
}

extern EffVec4A8 s_waterUnitZVec;
extern EffVec4A8 s_effSteamPrimScale;

void effApplyAmbient(float *);        // unk/Eff0.cpp

extern "C" void EffSteam1Prim__vfunc_08(EffSteam1Prim *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    EffVec4A8 vec;
    EffMat4 mat;
    unsigned long long *pktBuf = i3dPackViewDmaCall(func_0021B550_i32(pkt, 0x42, 0x44), renderParam->m_curStage);
    pktBuf = i3dPackDmaRefGif(pktBuf, i3dRenderNodeGetPacketSlot(node, 0));
    I3dRenderStage *stage = renderParam->m_curStage;
    vec = s_waterUnitZVec;
    unsigned long long *outPkt = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(pktBuf, stage, 1), &vec.x);
    DogCamera *cam = g_effScene->getCamera();
    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;
    float alpha = self->m_color.w * self->m_alpha;
    vec = s_effSteamPrimScale;
    EffVec4A8 color = {
        self->m_color.x,
        self->m_color.y,
        self->m_color.z,
        alpha
    };
    vec.x = vec.y = self->m_size * self->m_scale;
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);
    effApplyAmbient(&color.x);
    i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(outPkt, mat.m), (const u_long128 *)&self->m_pos, (const u_long128 *)&color));
}

extern "C" void updateZDepth__13EffSteam1Prim(EffSteam1Prim *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" int init__9EffSteam2P7Eff0Arg(EffSteam2 *self, EffSteam2Arg *args)
{
    if (!init__4Eff0P7Eff0Arg(self, args)) {
        return 0;
    }
    *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&args->m_pos;
    self->m_scale = args->m_scale;
    self->m_alpha = args->m_alpha;
    self->m_wait = (unsigned char)((effRand() * 0x96) / 255);
    return 1;
}

extern "C" int liveExec__9EffSteam2(EffSteam2 *self)
{
    Steam2Param param;
    float mat[16];
    if (self->m_wait == 0) {
        param.m_kind = 0x2C;
        param.m_delay = 0;
        i3dVuIdentityMatrix((float (*)[4])mat);
        mat[12] = (self->m_scale * (float)effRand()) / 510.0f;
        i3dVuRotateY((float (*)[4])mat, (float (*)[4])mat, (((float)effRand() * 6.2831853f) / 255.0f) - 3.14159265f);
        float x = self->m_pos.x + mat[12];
        float scale = self->m_scale;
        float y = self->m_pos.y + mat[13] + (-scale * 0.5f);
        float z = self->m_pos.z + mat[14];
        param.pos[3] = scale;
        param.pos[0] = x;
        param.pos[2] = z;
        param.pos[1] = y;
        int rnd = effRand();
        param.m_alpha = self->m_alpha * (1.0 - (float)rnd / 510.0f);
        effSpawn((EffMan *)((g_effScene->m_eff_man)), (Eff0Arg *)&param);
        self->m_wait = (effRand() * 0x1E) / 255 - 0x4C;
    } else {
        self->m_wait--;
    }
    return 1;
}

extern "C" int init__13EffSteam2PrimP7Eff0Arg(EffSteam2Prim *self, EffSteam2PrimArg *args)
{
    int ok;

    ok = init__4Eff0P7Eff0Arg(self, args);
    if (ok != 0) {
        *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&args->m_pos;
        ok = 1;
        self->m_posW = 1.0f;
        self->m_alpha = args->m_alpha;
        self->m_scale = args->m_scale;
        self->m_age = 0;
    }
    return ok;
}

extern "C" int liveExec__13EffSteam2Prim(EffSteam2Prim *self)
{
    int nextAge;

    nextAge = self->m_age + 1;
    self->m_age = nextAge;
    if ((unsigned int)(nextAge & 0xFF) >= 0x96U) {
        return 0;
    }
    self->m_pos.y = self->m_pos.y + ((self->m_scale * -0.09999999590218067f) / 30.0f);
    return 1;
}

#include "mag/magscene.h"

struct EffSteamQuad {
    EffVec4A8 m_vertices[4];
};

struct EffSteamAlphaTable {
    float m_alpha[6];
};

extern const EffSteamQuad s_effSteamQuadColors;
extern const EffSteamAlphaTable s_effSteamAlphaTable;
extern const EffSteamQuad s_effSteamQuadPositions;
extern const EffSteamQuad s_effSteamQuadUvs;
void effApplyAmbient(float *);
extern "C" void *i3dBuildTexColorStripPacket(void *, const EffMat4 *, int, const EffVec4A8 *,
                               const EffVec4A8 *, const EffVec4A8 *, const unsigned char *);

extern "C" void renderMain__13EffSteam2PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffSteam2Prim *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    EffMat4 mat;
    EffVec4A8 vec;
    EffVec4A8 scale;
    EffSteamQuad colors;
    EffSteamAlphaTable alphaTable;
    EffSteamQuad positions;
    EffSteamQuad texCoords;

    unsigned long long *packet = i3dPackViewDmaCall(func_0021B550_i32(pkt, 0x42, 0x44), renderParam->m_curStage);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 0));
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    *(long long *)&mat.m[0][0] = *(long long *)&cam->m_mat[0][0];
    *(long long *)&mat.m[0][2] = *(long long *)&cam->m_mat[0][2];
    *(long long *)&mat.m[1][0] = *(long long *)&cam->m_mat[1][0];
    *(long long *)&mat.m[1][2] = *(long long *)&cam->m_mat[1][2];
    *(long long *)&mat.m[2][0] = *(long long *)&cam->m_mat[2][0];
    *(long long *)&mat.m[2][2] = *(long long *)&cam->m_mat[2][2];
    *(long long *)&mat.m[3][0] = *(long long *)&cam->m_mat[3][0];
    register long long last PS2_REG("$2") = *(long long *)&cam->m_mat[3][2];
    *(long long *)&mat.m[3][2] = last;
    scale.y = scale.x = self->m_scale;
    scale.w = scale.z = 1.0f;
    register long long scaleHigh PS2_REG("$3") = *(long long *)&scale.z;
    register long long scaleLow PS2_REG("$2") = *(long long *)&scale.x;
    *(long long *)&vec.z = scaleHigh;
    *(long long *)&vec.x = scaleLow;
    effMatRotateZ(mat.m, ((float)self->m_age + self->m_alpha * 100.0f) * 0.005235987f);
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);

    *(EffVec4A8 *)mat.m[3] = *(EffVec4A8 *)&self->m_pos;
    colors = s_effSteamQuadColors;
    effApplyFog((EffVec3 *)&colors.m_vertices[0], self->m_zDepth);
    effApplyAmbient(&colors.m_vertices[0].x);
    register long long colorLow PS2_REG("$2") = *(long long *)&colors.m_vertices[0].x;
    register long long colorHigh PS2_REG("$3") = *(long long *)&colors.m_vertices[0].z;
    *(long long *)&colors.m_vertices[2].x = colorLow;
    *(long long *)&colors.m_vertices[3].z = colorHigh;
    *(long long *)&colors.m_vertices[2].z = colorHigh;
    *(long long *)&colors.m_vertices[1].x = colorLow;
    *(long long *)&colors.m_vertices[3].x = colorLow;
    *(long long *)&colors.m_vertices[1].z = colorHigh;
    alphaTable = s_effSteamAlphaTable;
    register unsigned char age PS2_REG("$10") = self->m_age;
    register unsigned int fadeAge PS2_REG("$11") = age;
    float phase = (float)(int)(age % 20U) / 20.0f;
    unsigned char frame = age / 20U;
    register float alpha PS2_REG("$f2") = self->m_alpha;
    if (fadeAge < 15) {
        alpha = ((float)age / 15.0f) * alpha;
    } else {
        register int beforeFade PS2_REG("$2") = fadeAge < 136;
        if (!beforeFade) {
            alpha = ((float)(150 - age) / 15.0f) * alpha;
        }
    }
    for (int i = 0; i < 4; i++) {
        int frameIndex = (frame + i) % 5;
        float alphaCur = alphaTable.m_alpha[frameIndex];
        float alphaNext = alphaTable.m_alpha[frameIndex + 1];
        colors.m_vertices[i].w = (alphaCur + (alphaNext - alphaCur) * phase) * alpha;
    }
    positions = s_effSteamQuadPositions;
    texCoords = s_effSteamQuadUvs;
    i3dBuildTexColorStripPacket((void *)packet, &mat, 4, texCoords.m_vertices, colors.m_vertices,
                  positions.m_vertices, 0);
}

extern "C" void updateZDepth__13EffSteam2Prim(EffSteam2Prim *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" int init__9EffCloud1P7Eff0Arg(EffCloud1 *self, EffCloud1Arg *args)
{
    float mat[16];
    int moveDur;

    if (init__4Eff0P7Eff0Arg(self, args)) {
        *(m2c_block12 *)&self->m_origin = *(m2c_block12 *)&args->m_origin;
        *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&args->m_color;
        self->m_radius = args->m_radius;
        i3dVuIdentityMatrix((float (*)[4])mat);
        float speed = args->m_speed;
        float rot = args->m_rotY;
        mat[10] = speed;
        i3dVuRotateY((float (*)[4])mat, (float (*)[4])mat, rot);
        *(m2c_block12 *)&self->m_vel = *(m2c_block12 *)(mat + 8);
        cloud1SetRandomPos(self);
        self->m_posW = 1.0f;
        moveDur = (int)(args->m_dist / args->m_speed) + 1;
        self->m_moveDur = moveDur;
        int totalDur = moveDur + (moveDur % 30);
        self->m_tick = moveDur;
        self->m_zDepth = D_002F2FB0;
        self->m_totalDur = totalDur;
        return 1;
    }
    return 0;
}

extern "C" void cloud1SetRandomPos(EffCloud1 *self)
{
    float mat[16];

    i3dVuIdentityMatrix((float (*)[4])mat);
    mat[12] = (self->m_radius * (float)effRand()) / 510.0f;
    i3dVuRotateX((float (*)[4])mat, (float (*)[4])mat, (((float)effRand() * 6.283185124397278f) / 255.0f) - 3.141592562198639f);
    i3dVuRotateY((float (*)[4])mat, (float (*)[4])mat, (((float)effRand() * 6.283185124397278f) / 255.0f) - 3.141592562198639f);
    register float x PS2_REG("$f3") = self->m_origin.x;
    register float offX PS2_REG("$f0") = mat[12];
    register float offY PS2_REG("$f4") = mat[13];
    register float offZ PS2_REG("$f2") = mat[14];
    x += offX;
    register float y PS2_REG("$f1") = self->m_origin.y;
    register float z PS2_REG("$f0") = self->m_origin.z;
    y += offY;
    z += offZ;
    self->m_pos.x = x;
    self->m_pos.y = y;
    self->m_pos.z = z;
    self->m_seed = effRand();
}

extern "C" int liveExec__9EffCloud1(EffCloud1 *self)
{
    int tick;
    int step;

    step = self->m_nextStep;
    tick = self->m_tick + 1;
    self->m_tick = tick;
    self->m_step = step;
    switch (step) {
    case 0:
        if (tick < self->m_moveDur) {
            self->m_pos.x += self->m_vel.x;
            self->m_pos.y += self->m_vel.y;
            self->m_pos.z += self->m_vel.z;
        } else {
            self->m_nextStep = 0xA;
        }
        break;
    case 10:
        if (tick >= self->m_totalDur) {
            cloud1SetRandomPos(self);
            self->m_tick = 0;
            self->m_nextStep = 0;
        }
        break;
    }
    return 1;
}

#include "mag/magscene.h"
extern EffVec4A8 s_waterUnitZVec;
float effWrapAngle(float);     // unk/EffBreath2Prim.cpp

extern "C" unsigned long long *EffCloud1__vfunc_08(EffCloud1 *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    if (self->m_step != 0) {
        return pkt;
    }
    EffVec4A8 color = *(EffVec4A8 *)&self->m_color;
    float dist = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
    MagFogParam *fog = &g_effScene->m_fogBlock.m_cur;
    if (fog->m_far <= dist) {
        color.w = 0.0f;
    } else if (fog->m_near < dist) {
        float fogFrac = (dist - fog->m_near) / (fog->m_far - fog->m_near);
        color.w = (1.0f - fogFrac * fogFrac) * self->m_color.w;
    }
    if (color.w <= 0.0f) {
        return pkt;
    }
    EffVec4A8 vec;
    EffMat4 mat;
    pkt = i3dPackViewDmaCall(func_0021B550_i32(pkt, 0x42, 0x44), renderParam->m_curStage);
    pkt = i3dPackDmaRefGif(pkt, i3dRenderNodeGetPacketSlot(node, 0));
    I3dRenderStage *stage = renderParam->m_curStage;
    vec = s_waterUnitZVec;
    pkt = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(pkt, stage, 1), &vec.x);
    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;
    float radius = self->m_radius;
    EffVec4A8 scale = { radius, radius, 1.0f, 1.0f };
    vec = scale;
    effMatRotateZ(mat.m, effWrapAngle((float)(self->m_tick + self->m_seed) * 0.0034906578f));
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);
    float alpha = color.w;
    if (self->m_moveDur - 60 < self->m_tick) {
        alpha *= (float)(self->m_moveDur - self->m_tick) / 60.0f;
    } else if (self->m_tick < 60) {
        alpha *= (float)self->m_tick / 60.0f;
    }
    color.w = alpha;
    return i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pkt, mat.m), (const u_long128 *)&self->m_pos, (const u_long128 *)&color));
}

extern "C" void updateZDepth__9EffCloud1(EffCloud1 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

EffWater1::EffWater1()
{
    __4Eff0(this);
    m_modelBuf = 0;
    m_vtbl = _vt$9EffWater1;
}

EffWater1::~EffWater1()
{
    m_vtbl = _vt$9EffWater1;
    if (m_modelBuf != 0) {
        g_bedMemory.free(m_modelBuf);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E10);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E28);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E50);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_effMuzzleUvRect);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E80);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E98);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_waterUnitZVec);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_effSteamPrimScale);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_effSteamQuadColors);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_effSteamAlphaTable);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_effSteamQuadPositions);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", s_effSteamQuadUvs);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FB0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FB8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FC8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FD8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FE8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FF8);

#include "bed/bedpfh.h"
#include "utl/filereader.h"
#include "mag/magscene.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

struct EffWater1Arg : public Eff0Arg {
    EffVec3 m_pos;
    float m_rotY;
    float m_scale;
    float m_scrollU;
    float m_scrollV;
    EffVec4 m_color;
};

extern int g_effDrawCtx;
extern "C" int fileGetSize(const char *);

inline void *operator new(size_t, void *mem) { return mem; }

extern "C" int init__9EffWater1P7Eff0Arg(EffWater1 *self, EffWater1Arg *args)
{
    if (init__4Eff0P7Eff0Arg(self, args) == 0) {
        return 0;
    }
    {
        FileReader reader;
        FileReadReq req;
        BedPfh pfh;
        char path[0x40];
        DogTexInfo *texInfo = &g_effScene->m_tex_info;
        sprintf(path, "data/eff/EFFWATER1.RPK");
        int packSize = fileGetSize(path);
        void *packBuf = g_bedMemory.alloc(packSize, -1);
        memset(packBuf, 0, packSize);
        req.init();
        req.m_name = path;
        req.m_size = packSize;
        req.m_unk08 = 1;
        req.m_closeOnEnd = 1;
        req.m_seekMode = 0;
        req.m_offset = 0;
        req.m_buf = packBuf;
        req.m_state = 0;
        reader.beginRead(&req, 0);
        pfh.setTop(packBuf);
        int fileSize = pfh.getFileSize(0);
        void *modelBuf = g_bedMemory.alloc(fileSize, -1);
        self->m_modelBuf = modelBuf;
        memcpy(modelBuf, pfh.getFileTop(0), fileSize);
        i3rRootUnpackRoot((tag_I3rRoot_s *)self->m_modelBuf);
        texInfo->loadPack(&pfh, (tag_I3rRoot_s *)self->m_modelBuf, 1, 0);
        texInfo->sendToDraw((void *)g_effDrawCtx);
        i3rRootAssignTextures((tag_I3rRoot_s *)self->m_modelBuf, texInfo->m_tex_info, texInfo->m_num_tex);
        g_bedMemory.free(packBuf);
        *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&args->m_pos;
        self->m_pos.w = 1.0f;
        self->m_rotY = args->m_rotY;
        self->m_scale = args->m_scale;
        *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&args->m_color;
        self->m_scrollU = args->m_scrollU;
        self->m_scrollV = args->m_scrollV;
        self->m_uvU = self->m_uvV = 0.0f;
        self->m_unk7C = 1.0f;
        self->m_unk78 = 1.0f;
        self->m_fade = 0;
    }
    return 1;
}

extern "C" int liveExec__9EffWater1(EffWater1 *self)
{
    void *itemData;
    int texCount;
    int i;
    EffTexWrap **texWrap;
    float uvVal;

    itemData = ((EffGenericI3rRoot *)self->m_modelBuf)->m_itemData;
    texCount = i3rItemGetRootMaterialCount(itemData);
    float deltaU = self->m_scrollU / 30.0f;
    uvVal = self->m_uvU + deltaU;
    self->m_uvU = uvVal;
    if (uvVal >= 1.0f || uvVal <= -1.0f) {
        self->m_uvU = uvVal - (float)(int)uvVal;
    }
    self->m_uvV += self->m_scrollV / 30.0f;
    uvVal = self->m_uvV;
    if (uvVal >= 1.0f || uvVal <= -1.0f) {
        self->m_uvV = uvVal - (float)(int)uvVal;
    }
    i = 0;
    if (texCount > 0) {
        do {
            texWrap = (EffTexWrap **)i3rItemGetRootMaterialAt(itemData, i++);
            i3rItemSetTextureRect(i3rItemGetMaterialTexEntry(texWrap, 0), &self->m_uvU);
            (*texWrap)->unk08 = (*texWrap)->unk08 + 1;
        } while (i < texCount);
    }
    return 1;
}

extern "C" void liveActivateExec__9EffWater1(EffWater1 *self)
{
    int incFade;
    int curFade;
    int decFade;
    unsigned short flags;

    curFade = self->m_fade;
    flags = self->m_flags;
    decFade = curFade - 1;
    incFade = curFade + 1;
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

// The material's user data for this effect, like EffGenericMatUser.
struct WaterMatUser {
    int m_unk00[4];                     // +0x00
    float m_color[4];                   // +0x10
    float m_unk20;                      // +0x20
    char m_unk24;                       // +0x24
    char m_unk25;                       // +0x25
} __attribute__((aligned(16)));

struct WaterMat4 {
    EffVec4A8 row[4];
};

extern "C" void renderPreMain__9EffWater1PQ24Eff011RENDERPARAM(EffWater1 *self, EffRenderParam *renderParam)
{
    if ((self->m_flags & 0xC) != 4) {
        WaterMatUser user = {
            { 0 },
            { self->m_color.x, self->m_color.y, self->m_color.z, self->m_color.w },
            1.0f, 1, 1
        };

        void *model = ((EffGenericI3rRoot *)self->m_modelBuf)->m_itemData;
        int nodeCount = i3rItemGetModelNodeCount(model);
        for (int i = 0; i < nodeCount; i++) {
            *i3rItemGetNodeUserData(i3rItemGetModelNodeAt(model, i)) = (int)&user;
        }

        EffVec4A8 scale;
        {
            float scaleVal = self->m_scale;
            EffVec4A8 scaleVec = { scaleVal, scaleVal, scaleVal, 1.0f };
            scale = scaleVec;
        }
        if (self->m_flags & 8) {
            scale.x = scale.z = (scale.x * (float)self->m_fade) / 5.0f;
        }

        WaterMat4 mat;
        i3dVuIdentityMatrix((float (*)[4])&mat);
        i3dVuRotateY((float (*)[4])&mat, (float (*)[4])&mat, self->m_rotY);
        i3dVuScaleMatrixAll((float (*)[4])&mat, (float (*)[4])&mat, &scale.x);
        mat.row[3] = self->m_pos;
        i3dCallLocked((void *)renderParam->m_curStage, (void *)self->m_modelBuf, 0, &mat, 0);
    }
}

extern "C" void __9EffWater3(EffWater3 *);
struct EffWater3Ctor_17AFD8 : EffWater3 {
    EffWater3Ctor_17AFD8() asm("__9EffWater3");
};

EffWater3Ctor_17AFD8::EffWater3Ctor_17AFD8()
{
    __4Eff0(this);
    m_vtbl = _vt$9EffWater3;
    m_entries = 0;
    m_count = 0;
}

EffWater3::~EffWater3()
{
    m_vtbl = _vt$9EffWater3;
    if (m_entries != 0) {
        g_bedMemory.free(m_entries);
        m_entries = 0;
    }
    g_effWaterActiveCount--;
}

// NON_MATCHING: 19/335 differ, 1 reloc differs, 16 edits

extern "C" int EffWater3__vfunc_02(EffWater3 *self, EffWater3Arg *args)
{
    float bounds[4];
    MagFogParam rect;
    register float cellSize PS2_REG("$f4");

    if (!init__4Eff0P7Eff0Arg(self, args)) {
        return 0;
    }

    if (args->m_type == 0) {
        register float one PS2_REG("$f8") = 1.0f;
        register float rainAlpha PS2_REG("$f4") = 0.19999999f;
        register float size PS2_REG("$f0") = 100.0f;
        register float speed PS2_REG("$f1") = 30.0f;
        register float radius PS2_REG("$f2") = 60.0f;
        register float rippleAlpha PS2_REG("$f3") = 0.5f;
        register float rippleSize PS2_REG("$f5") = 15.0f;
        register float scale PS2_REG("$f6") = 1.5f;
        register float spread PS2_REG("$f7") = 1.75f;
        self->m_dropAlpha = rainAlpha;
        self->m_dropSpace = size;
        self->m_speedY = speed;
        self->m_dropHeight = radius;
        self->m_dropColor = rippleAlpha;
        self->m_rippleSize = rippleSize;
        self->m_rippleSpace = scale;
        self->m_dropWidth = one;
        self->m_splashAlpha = one;
        self->m_splashScale = spread;
        cellSize = 500.0f;
        self->m_rippleAlpha = 0.0f;
    } else {
        register float one PS2_REG("$f0") = 1.0f;
        register float size PS2_REG("$f7") = 120.0f;
        register float rippleSize PS2_REG("$f4") = 15.0f;
        register float speed PS2_REG("$f1") = 60.0f;
        register float density PS2_REG("$f2") = 2.0f;
        register float rainAlpha PS2_REG("$f3") = 0.19999999f;
        register float scale PS2_REG("$f5") = 1.5f;
        register float spread PS2_REG("$f6") = 1.75f;
        self->m_rippleSize = rippleSize;
        self->m_speedY = speed;
        self->m_dropWidth = density;
        self->m_dropSpace = size;
        self->m_dropHeight = size;
        self->m_dropAlpha = rainAlpha;
        self->m_dropColor = one;
        self->m_rippleSpace = scale;
        self->m_rippleAlpha = one;
        self->m_splashAlpha = one;
        self->m_splashScale = spread;
        cellSize = 200.0f;
    }

    if (args->m_pos0.x <= args->m_pos1.x) {
        bounds[0] = args->m_pos0.x;
        bounds[2] = args->m_pos1.x;
    } else {
        bounds[0] = args->m_pos1.x;
        bounds[2] = args->m_pos0.x;
    }

    if (args->m_pos0.z <= args->m_pos1.z) {
        bounds[1] = args->m_pos0.z;
        bounds[3] = args->m_pos1.z;
    } else {
        bounds[1] = args->m_pos1.z;
        bounds[3] = args->m_pos0.z;
    }

    if (args->m_pos0.y <= args->m_pos1.y) {
        self->m_minY = args->m_pos0.y;
        self->m_maxY = args->m_pos1.y;
    } else {
        self->m_minY = args->m_pos1.y;
        self->m_maxY = args->m_pos0.y;
    }

    register float twoCell PS2_REG("$f3") = 2.0f * cellSize;
    int nx = 1;
    float dx = bounds[2] - bounds[0];
    float dz = bounds[3] - bounds[1];
    if (!(dx < twoCell)) {
        nx = (int)(dx / cellSize);
    }
    int nz = 1;
    if (!(dz < twoCell)) {
        register float quotient PS2_REG("$f0") = dz / cellSize;
        nz = (int)quotient;
    }

    int count = nx * nz;
    self->m_count = count;
    self->m_entries = (EffWater3Entry *)g_bedMemory.alloc(count * sizeof(EffWater3Entry), -1);
    EffWater3Entry *entries = self->m_entries;

    for (int iz = 0; iz < nz; iz++) {
        for (int ix = 0; ix < nx; ix++) {
            entries->m_header.x = bounds[0] + (dx * (float)ix) / (float)nx;
            entries->m_header.y = bounds[1] + (dz * (float)iz) / (float)nz;
            entries->m_header.z = bounds[0] + (dx * (float)(ix + 1)) / (float)nx;
            entries->m_header.w = bounds[1] + (dz * (float)(iz + 1)) / (float)nz;
            EffVec4 *drop = entries->m_drops;
            for (int i = 0; i < 8; i++, drop++) {
                effWater3NewDrop(self, drop, entries);
                drop->y += (float)i * (self->m_maxY - self->m_minY) * 0.125f;
            }
            EffVec4 *ripple = entries->m_ripples;
            for (int i = 0; i < 4; i++, ripple++) {
                effWater3NewRipple(self, ripple, entries);
                ripple->y += (float)i * -3.0f * 0.25f;
            }
            entries++;
        }
    }

    if (g_effWaterActiveCount == 0) {
        MagFogParam *fogSrc = &g_effScene->m_fogBlock.m_to;
        rect = *fogSrc;
        if (args->m_type == 0) {
            rect.m_color[0] = 0.149999995f - rect.m_color[0];
            rect.m_color[1] = 0.149999995f - rect.m_color[1];
            rect.m_color[2] = 0.149999995f - rect.m_color[2];
            rect.m_color[3] = 0.0f;
            rect.m_near = 200.0f - rect.m_near;
            rect.m_min = 0.0f - rect.m_min;
            rect.m_far = 400.0f - rect.m_far;
            rect.m_max = 0.39999998f - rect.m_max;
        } else {
            rect.m_color[0] = 0.149999995f - rect.m_color[0];
            rect.m_color[1] = 0.149999995f - rect.m_color[1];
            rect.m_color[2] = 0.149999995f - rect.m_color[2];
            rect.m_color[3] = 0.0f;
            rect.m_near = 600.0f - rect.m_near;
            rect.m_min = 0.0f - rect.m_min;
            rect.m_far = 1500.0f - rect.m_far;
            rect.m_max = 0.5f - rect.m_max;
        }
        sceneAddFog(g_effScene, (float *)&rect, 0);
    }
    g_effWaterActiveCount++;
    return 1;
}

extern "C" int liveExec__9EffWater3(EffWater3 *self)
{
    EffWater3Entry *entry;
    EffVec4 *elem;
    int entryIdx;
    int rem;

    entryIdx = 0;
    entry = self->m_entries;
    if (self->m_count > 0) {
        do {
            elem = entry->m_drops;
            for (rem = 7; rem >= 0; rem--, elem++) {
                elem->y += self->m_speedY;
                if (self->m_maxY < elem->y) {
                    effWater3NewDrop(self, elem, entry);
                }
            }
            elem = entry->m_ripples;
            for (rem = 3; rem >= 0; rem--, elem++) {
                elem->y += -0.5f;
                if (elem->y < -3.0f) {
                    effWater3NewRipple(self, elem, entry);
                }
            }
            entryIdx += 1;
            entry += 1;
        } while (entryIdx < self->m_count);
    }
    return 1;
}

extern "C" unsigned long long *renderMain__9EffWater3PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffWater3 *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    I3dViewState *view;
    unsigned long long *outPkt;
    int entryIdx;
    EffWater3Entry *entry;

    entryIdx = 0;
    outPkt = i3dPackViewDmaCall(func_0021B550_i32(pkt, 0x42, 0x44), renderParam->m_curStage);
    outPkt = i3dEmitStageStateUnpack(i3dPackDmaRefGif(outPkt, i3dRenderNodeGetPacketSlot(node, 0)), renderParam->m_curStage, 1);
    view = i3dRenderStageGetViewState(renderParam->m_curStage);
    entry = self->m_entries;
    if (self->m_count > 0) {
        do {
            if (effWater3IsCellSeen((const SctCell *)self, (const float *)entry, view) != 0) {
                outPkt = effWater3DrawCell(self, outPkt, entry);
            }
            entry += 1;
            entryIdx += 1;
        } while (entryIdx < self->m_count);
    }
    return i3dKeepPacketCursor(outPkt);
}
