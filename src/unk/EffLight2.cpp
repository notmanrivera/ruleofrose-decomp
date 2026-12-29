extern "C" const char D_002F2720[];
class DogActor;
struct EffMan;
#include "include_asm.h"
#include "unk/EffLight2.h"
#include "mw/i3dmath.h"
#include "bed/bedmemory.h"
#include "dog/doglightpool.h"
#include "bed/bedpfh.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
// mag/magscene.h's inline asserts name this file's D_002F2720; the code
// before the EffMan part below still asserts with __FILE__.
#undef ASSERT_FILE
#define ASSERT_FILE D_002F2720
#include "mag/magscene.h"
#include "dog/dogcamera.h"
#undef ASSERT_FILE
#define ASSERT_FILE __FILE__

struct EffRetSub {
    unsigned char m_pad0[8];
    unsigned short m_count;
};

extern "C" const char D_002F2700[];
extern "C" const char D_002F2710[];
extern "C" const char D_002F2730[];
extern "C" const char D_002F28D0[];
extern "C" const char D_002F28E8[];
extern "C" const char D_002F2910[];
extern "C" const char D_002F2930[];
extern "C" const char D_002F2958[];
extern "C" const char D_002F2978[];
extern "C" const char D_002F29A0[];
extern "C" const char D_002F29C0[];
extern "C" const char D_002F29E0[];
extern "C" void ror_assert(const char *file, int line, const char *expr);

// DogLightPool::getAmbient, with the assert strings this file's .rodata
// already holds (line 0x81 is getAmbient's line in dog/doglightpool.h).
static inline DogLightAmbient *getAmbient(DogLightPool *pool, int lightIdx)
{
    if (!(lightIdx >= 0 && lightIdx < pool->m_num[0])) ror_assert(D_002F28D0, 0x81, D_002F28E8);
    if (!pool->m_light[0]) ror_assert(D_002F28D0, 0x81, D_002F2910);
    return &((DogLightAmbient *)pool->m_light[0])[lightIdx];
}

static inline DogLightDirect *getDirect(DogLightPool *pool, int lightIdx)
{
    if (!(lightIdx >= 0 && lightIdx < pool->m_num[1])) ror_assert(D_002F28D0, 0x82, D_002F2930);
    if (!pool->m_light[1]) ror_assert(D_002F28D0, 0x82, D_002F2958);
    return &((DogLightDirect *)pool->m_light[1])[lightIdx];
}

static inline DogLightPoint *getPoint(DogLightPool *pool, int lightIdx)
{
    if (!(lightIdx >= 0 && lightIdx < pool->m_num[2])) ror_assert(D_002F28D0, 0x83, D_002F2978);
    if (!pool->m_light[2]) ror_assert(D_002F28D0, 0x83, D_002F29A0);
    return &((DogLightPoint *)pool->m_light[2])[lightIdx];
}

static inline DogLightSpot *getSpot(DogLightPool *pool, int lightIdx)
{
    if (!(lightIdx >= 0 && lightIdx < pool->m_num[3])) ror_assert(D_002F28D0, 0x84, D_002F29C0);
    if (!pool->m_light[3]) ror_assert(D_002F28D0, 0x84, D_002F29E0);
    return &((DogLightSpot *)pool->m_light[3])[lightIdx];
}

// Copies the lights of one type to the ones allocated for them: entry [1]
// takes entry [0]. (A do-while around it changes the generated code.)
#define COPY_LIGHTS(theGet, theType)                                                                 \
    {                                                                                                \
        int type = theType;                                                                          \
        for (i = 0; self->m_entries[type][i][0] != -1; i++) {                                        \
            *theGet(pool, self->m_entries[type][i][1]) = *theGet(pool, self->m_entries[type][i][0]); \
        }                                                                                            \
    }

// Gives the copies the originals' colors, scaled by the flash's step.
#define SCALE_LIGHTS(theClass, theGet, theType, theScale)                 \
    {                                                                     \
        float scale = self->m_flashTimer * theScale / 5.0f;                   \
        for (i = 0; self->m_entries[theType][i][0] != -1; i++) {          \
            theClass *src = theGet(pool, self->m_entries[theType][i][0]); \
            theClass *dst = theGet(pool, self->m_entries[theType][i][1]); \
            dst->m_color[0] = src->m_color[0] * scale;                    \
            dst->m_color[1] = src->m_color[1] * scale;                    \
            dst->m_color[2] = src->m_color[2] * scale;                    \
        }                                                                 \
    }

extern "C" void __4Eff0(Eff0 *);      // unk/Eff0.cpp
float effVecLength3(const float *);   // unk/EffBreath2Prim.cpp
extern "C" void foot1SpawnPrints(EffFoot1 *, void *);
extern "C" int foot1PrimStep(EffFoot1Prim *);
extern "C" unsigned long long *foot1PrimDraw(EffFoot1Prim *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" int func_00173610();
extern "C" unsigned long long *func_00173618(EffFoot1Prim *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" int func_00173620();
extern "C" unsigned long long *func_00173628(EffFoot1Prim *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" void foot2CheckEvents(void *, DogActor *, EffFoot2State *);
extern "C" float getMotionFrame__8DogActor(DogActor *);
extern "C" int getMotionEvents__8DogActoriff(DogActor *, int, float, float);
extern "C" void foot2SpawnPrint(void *, DogActor *, const char *, EffFoot2State *);
extern "C" void effGenericSetUv(EffGeneric1 *, float *, float, float);
extern "C" float effGenericGetTrackValue(EffGeneric1 *, EffGenericTrack *);
extern "C" void light3CopyLights(EffLight3 *, int);
extern "C" int light3GetFlashSteps(EffLight3 *, int);
extern "C" void light3SetMaterials(EffLight3 *);
int effRand();                        // unk/Eff0.cpp
extern "C" int effSpawn(EffMan *, Eff0Arg *);
void effApplyAmbient(float *);        // unk/Eff0.cpp
extern "C" float powf(float, float);
extern const EffVec4A8 s_effFootRippleUv;
extern const EffVec4A8 s_effFootRippleScale;
extern "C" const EffVec4A8 s_effFootPrintColor;
extern const EffVec4A8 s_lightUnitZVec;
extern const EffVec4A8 s_effFindItemScale;
extern const EffVec4A8 s_effFindItemColor;

extern BedMemory g_bedMemory;
extern EffFoot2State g_dogFootprintState;
extern EffFoot2State g_pcFootprintState;
extern int _vt$11EffGeneric1;
extern int _vt$9EffLight3;

// DogModel::isAlive (dog/dogmodel.h line 0xF8), with the assert's file and
// text as this file's .rodata symbols.
static inline int effIsAlive(DogModel *theModel)
{
    if (theModel->m_i3r_root != 0 && I3rRoot__CheckIdString(theModel->m_i3r_root) != 0) {
        ror_assert(D_002F2720, 0xF8, D_002F2730);
    }
    return theModel->m_i3r_root != 0;
}

// The scene's dog (MagScene::m_bwn_actor_no), asserted to be set.
static inline DogActor *getCurDog(MagScene *theScene)
{
    if (theScene->m_bwn_actor_no < 0) {
        ror_assert(D_002F2700, 0x2C4, D_002F2710);
    }
    return &theScene->m_actor[theScene->m_bwn_actor_no];
}


extern "C" int init__8EffFoot1P7Eff0Arg(EffFoot1 *self, EffFoot1Arg *initArg)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)initArg) == 0) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        if (initArg->m_p0[i] <= initArg->m_p1[i]) {
            self->m_center[i] = initArg->m_p0[i];
            self->m_size[i] = initArg->m_p1[i];
        } else {
            self->m_center[i] = initArg->m_p1[i];
            self->m_size[i] = initArg->m_p0[i];
        }
        self->m_size[i] -= self->m_center[i];
        self->m_center[i] += self->m_size[i] * 0.5f;
    }
    self->m_texNo = initArg->m_texNo;
    self->m_mode = initArg->m_mode;
    self->m_sizeScale = initArg->m_sizeScale;
    self->m_alpha = initArg->m_alpha;
    return 1;
}

extern "C" int liveExec__8EffFoot1(EffFoot1 *self)
{
    MagLifePC *lifePc = &g_effScene->m_pc;
    DogActor *pcActor = lifePc->getActor();
    DogActor *dog = getCurDog(g_effScene);
    if (pcActor != 0) {
        if (effIsAlive(pcActor) && pcActor->isHide() == 0) {
            foot1SpawnPrints(self, pcActor);
        }
    }
    if (effIsAlive(dog) && dog->isHide() == 0) {
        foot1SpawnPrints(self, dog);
    }
    return 1;
}

extern "C" void foot1SpawnPrints(EffFoot1 *self, void *actor)
{
    EffFoot1CheckArg chk;
    chk.m_actor = actor;
    chk.m_cx = self->m_center[0];
    chk.m_cy = self->m_center[1];
    chk.m_cz = self->m_center[2];
    chk.m_r1 = self->m_size[0];
    chk.m_hy = self->m_size[1];
    chk.m_hz = self->m_size[2];
    chk.m_r2 = 100.0f;
    chk.m_flags = 0;
    if (effIsActorNear(&chk) != 0) {
        EffFoot1SpawnParam param;
        param.m_kind = 0x1E;
        param.m_texNo = self->m_texNo;
        param.m_mode = self->m_mode;
        param.m_sizeScale = self->m_sizeScale;
        param.m_alpha = self->m_alpha;
        param.m_unk08 = 0;
        effCheckFeet(&chk);
        for (int i = 0; i < 4; i++) {
            if (chk.m_flags & (1 << i)) {
                param.m_pos[0] = chk.m_pts[i][0];
                param.m_pos[1] = chk.m_pts[i][1];
                param.m_pos[2] = chk.m_pts[i][2];
                effSpawn((EffMan *)(g_effScene->m_eff_man), (Eff0Arg *)&param);
            }
        }
    }
}

extern "C" int init__12EffFoot1PrimP7Eff0Arg(EffFoot1Prim *self, EffFoot1PrimArg *initArg)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)initArg) == 0) {
        return 0;
    }
    self->m_pos.x = initArg->m_x;
    self->m_pos.y = initArg->m_y;
    self->m_pos.z = initArg->m_z;
    self->m_pos.w = 1.0f;
    self->m_texNo = initArg->m_texNo;
    self->m_mode = initArg->m_mode;
    self->m_sizeScale = initArg->m_sizeScale;
    self->m_alpha = initArg->m_alpha;
    self->m_frame = 0;
    return 1;
}

extern "C" int liveExec__12EffFoot1Prim(EffFoot1Prim *self)
{
    switch (self->m_mode) {
    case 0:
        return foot1PrimStep(self);
    case 1:
        return func_00173610();
    case 2:
        return func_00173620();
    }
    return 0;
}

extern "C" unsigned long long *renderMain__12EffFoot1PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffFoot1Prim *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    switch (self->m_mode) {
    case 0:
        return foot1PrimDraw(self, renderParam, node, pkt);
    case 1:
        return func_00173618(self, renderParam, node, pkt);
    case 2:
        return func_00173628(self, renderParam, node, pkt);
    }
    return pkt;
}

extern "C" void updateZDepth__12EffFoot1Prim(EffFoot1Prim *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" int foot1PrimStep(EffFoot1Prim *self)
{
    int keepAlive = 1;
    int frame = self->m_frame + 1;
    self->m_frame = frame;
    if (!((((float)frame * -0.049999997951090336f) + 1.0f) > 0.0f)) {
        keepAlive = 0;
    }
    return keepAlive;
}

#define ASSERT_FILE D_002F2720
#include "mag/magscene.h"
#undef ASSERT_FILE

extern "C" unsigned long long *foot1PrimDraw(EffFoot1Prim *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    EffVec4A8 vec;
    EffMat4 mat;
    EffVec4A8 scale;
    unsigned long long *pktPtr = i3dPackViewDmaCall(i3dPackGsRegWrite(pkt, 0x42, 0x44), renderParam->m_curStage);
    pktPtr = i3dPackDmaRefGif(pktPtr, i3dRenderNodeGetPacketSlot(node, self->m_texNo));
    I3dRenderStage *stage = renderParam->m_curStage;
    vec = s_effFootRippleUv;
    unsigned long long *drawPkt = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(pktPtr, stage, 1), &vec.x);
    float frameFloat = (float)self->m_frame;
    DogEntityEx *cam = &((MagScene *)g_effScene)->m_camera;
    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;
    vec = *(EffVec4A8 *)&self->m_pos;
    scale = s_effFootRippleScale;
    EffVec4A8 color = { 1.0f, 1.0f, 1.0f, (frameFloat * -0.05f + 1.0f) * self->m_alpha };
    float size = (frameFloat + 15.0f) * self->m_sizeScale;
    scale.x = scale.y = size;
    vec.y -= size * 0.5f;
    effMoveToward(&vec.x, &vec.x, mat.m[3], 20.0f);
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = vec;
    effApplyAmbient(&color.x);
    return i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(drawPkt, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color));
}

extern "C" int func_00173610()
{
    return 0;
}

extern "C" unsigned long long *func_00173618(EffFoot1Prim *prim, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    (void)prim;
    (void)renderParam;
    (void)node;
    return pkt;
}

extern "C" int func_00173620()
{
    return 0;
}

extern "C" unsigned long long *func_00173628(EffFoot1Prim *prim, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    (void)prim;
    (void)renderParam;
    (void)node;
    return pkt;
}

extern "C" int init__8EffFoot2P7Eff0Arg(void *self, void *initArg)
{
    if (init__4Eff0P7Eff0Arg((Eff0 *)self, (Eff0Arg *)initArg) == 0) {
        return 0;
    }
    g_pcFootprintState.m_printStyle = 0;
    g_pcFootprintState.m_remCount = 0;
    g_pcFootprintState.m_size = 10.0f;
    g_dogFootprintState.m_printStyle = 0x10;
    g_dogFootprintState.m_remCount = 0;
    g_dogFootprintState.m_size = 10.0f;
    return 1;
}

extern "C" int liveExec__8EffFoot2(void *self)
{
    if (g_pcFootprintState.m_remCount > 0) {
        MagLifePC *lifePc = &g_effScene->m_pc;
        DogActor *pcActor = lifePc->getActor();
        if (pcActor != 0) {
            if (effIsAlive(pcActor) && pcActor->isHide() == 0) {
                foot2CheckEvents(self, (DogActor *)pcActor, &g_pcFootprintState);
            }
        }
    }
    if (g_dogFootprintState.m_remCount > 0) {
        DogActor *dog = getCurDog(g_effScene);
        if (effIsAlive(dog) && dog->isHide() == 0) {
            foot2CheckEvents(self, (DogActor *)dog, &g_dogFootprintState);
        }
    }
    return 1;
}

// D_002F2698..D_002F26E8: the end of unk/EffFire1's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2700);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2710);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2720);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2730);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effFootRippleUv);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effFootRippleScale);

extern "C" void foot2CheckEvents(void *self, DogActor *actor, EffFoot2State *state)
{
    float mtnFrame = getMotionFrame__8DogActor(actor);
    if (mtnFrame >= 0.0f) {
        int bits = getMotionEvents__8DogActoriff(actor, -1, mtnFrame, mtnFrame + 1.0f);
        if (bits & 0x10000000) {
            foot2SpawnPrint(self, actor, "Bip01 L Toe0", state);
        }
        if (bits & 0x20000000) {
            foot2SpawnPrint(self, actor, "Bip01 R Toe0", state);
        }
        if (bits & 0x04000000) {
            foot2SpawnPrint(self, actor, "Bip01 L Finger0", state);
        }
        if (bits & 0x08000000) {
            foot2SpawnPrint(self, actor, "Bip01 R Finger0", state);
        }
    }
}

#define ASSERT_FILE D_002F2720
#include "unk/EffMan.h"
#include "sdk/stdio.h"
#undef ASSERT_FILE
extern "C" void foot2SpawnPrint(void *, DogActor *actor, const char *name, EffFoot2State *state)
{
    EffVec3 pos;
    pos.x = actor->m_pos.m_x;
    pos.y = actor->m_pos.m_y;
    pos.z = actor->m_pos.m_z;
    DogVector vec(0.0f, 0.0f, 0.0f, 1.0f);
    actor->vfunc18(vec, actor->getNodeIndexByName(name));
    EffFoot2PrimArg param;
    param.m_kind = 0x20;
    param.m_printStyle = state->m_printStyle;
    param.m_pos.x = vec.m_x;
    param.m_pos.y = pos.y;
    param.m_pos.z = vec.m_z;
    param.m_rotY = actor->m_rot.m_y;
    param.m_size = state->m_size;
    param.m_delay = 0;
    effSpawn((EffMan *)g_effScene->m_eff_man, &param);
    --state->m_remCount;
}

extern "C" int init__12EffFoot2PrimP7Eff0Arg(EffFoot2Prim *self, EffFoot2PrimArg *initArg)
{
    if (init__4Eff0P7Eff0Arg(self, initArg) == 0) {
        return 0;
    }
    self->m_flags |= 0x10;
    self->m_printStyle = initArg->m_printStyle;
    self->m_pos = initArg->m_pos;
    self->m_w = 1.0f;
    self->m_pos.y += -2.0f;
    self->m_rotY = initArg->m_rotY;
    self->m_size = initArg->m_size;
    self->m_frame = 0;
    return 1;
}

extern "C" int liveExec__12EffFoot2Prim(EffFoot2Prim *self)
{
    if ((self->m_flags & 2) && (self->m_frame < 0xA5)) {
        self->m_frame = 0xA5;
    }
    int frame = self->m_frame + 1;
    self->m_frame = frame;
    return frame < 0xB4;
}

extern "C" unsigned long long *renderMain__12EffFoot2PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffFoot2Prim *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    EffMat4 mat;
    EffVec4A8 color = s_effFootPrintColor;
    EffVec4A8 vec;
    unsigned long long *pktPtr = i3dPackGsRegWrite(i3dPackViewDmaCall(pkt, renderParam->m_curStage), 0x42, 0x44);
    pktPtr = i3dPackGsRegWrite(i3dPackDmaRefGif(pktPtr, i3dRenderNodeGetPacketSlot(node, 0)), 0x47, 0x51001);
    float heightScale;
    if (self->m_printStyle & 0x10) {
        vec.w = 1.0f;
        heightScale = 1.0f;
        vec.y = 0.75f;
    } else {
        vec.y = 0.0f;
        vec.w = 0.75f;
        heightScale = 3.0f;
    }
    int idx = (self->m_printStyle & 0x10) << 4;
    vec.x = (float)idx * 0.015625f;
    vec.z = (float)(idx + 0x10) * 0.015625f;
    pktPtr = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(pktPtr, renderParam->m_curStage, 1), &vec.x);
    vec.x = vec.z = vec.w = 0.0f;
    vec.y = 1.0f;
    effMatFromDir((Mat4_fda0 *)&mat, (const EffVec4A8 *)&vec);
    i3dVuRotateY(mat.m, mat.m, self->m_rotY);
    vec.x = self->m_size;
    vec.w = 1.0f;
    vec.z = 1.0f;
    vec.y = self->m_size * heightScale;
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);
    *(EffVec4A8 *)mat.m[3] = *(EffVec4A8 *)&self->m_pos;
    float dist = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, dist);
    int frame = self->m_frame;
    if (frame < 15) {
        color.w = (float)frame / 15.0f;
    } else if (frame < 165) {
        color.w = 1.0f;
    } else {
        color.w = (float)(180 - frame) / 15.0f;
    }
    return i3dPackGsRegWrite(i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pktPtr, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color)), 0x47, 0x5000D);
}

EffGeneric1::EffGeneric1()
{
    __4Eff0(this);
    m_zDepth = 0.0f;
    m_buf24 = 0;
    m_motion = 0;
    m_buf2C = 0;
    m_posture = 0;
    m_matrix = 0;
    m_buf38 = 0;
    m_data = 0;
    m_vtbl = &_vt$11EffGeneric1;
}

EffGeneric1::~EffGeneric1()
{
    m_vtbl = &_vt$11EffGeneric1;
    if (m_buf24 != 0) {
        g_bedMemory.free(m_buf24);
        m_buf24 = 0;
    }
    if (m_buf2C != 0) {
        g_bedMemory.free(m_buf2C);
        m_buf2C = 0;
        m_posture = 0;
        m_matrix = 0;
    }
    if (m_buf38 != 0) {
        g_bedMemory.free(m_buf38);
        m_buf38 = 0;
    }
    if (m_uvList != 0) {
        g_bedMemory.free(m_uvList);
        m_uvList = 0;
    }
    if (m_data != 0) {
        g_bedMemory.free(m_data);
        m_data = 0;
    }
}

// The following vector is 16-aligned in the original read-only data.
extern "C" const EffVec4A8 s_effFootPrintColor __attribute__((section(".rodata"), aligned(16))) = {1.0f, 1.0f, 1.0f, 1.0f};

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F27F0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2800);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2810);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2820);

extern "C" int strcasecmp(const char *, const char *);
extern "C" int EffGeneric1__vfunc_02(EffGeneric1 *self, EffGeneric1Arg *arg)
{
    int initOk = init__4Eff0P7Eff0Arg(self, arg);
    if (initOk != 0) {
        BedPfh pfh;
        DogTexInfo *tex = (DogTexInfo *)(&g_effScene->m_tex_info);
        pfh.setTop(((EffGeneric1Res *)arg->m_parent)->m_pfhTop);

        int count = pfh.getFileSize(0);
        self->m_buf24 = (char *)g_bedMemory.alloc(count, -1);
        tag_I3rRoot_s *fileRoot = (tag_I3rRoot_s *)pfh.getFileTop(0);
        i3rRootPackRoot(fileRoot);
        memcpy(self->m_buf24, pfh.getFileTop(0), count);
        i3rRootUnpackRoot((tag_I3rRoot_s *)self->m_buf24);

        EffGeneric1Res *effRes = (EffGeneric1Res *)arg->m_parent;
        if (effRes->m_modelCount > 0) {
            self->m_motion = effRes->m_res[effRes->m_binCount];
        }
        i3rRootAssignTextures((tag_I3rRoot_s *)self->m_buf24, tex->m_tex_info, tex->m_num_tex);

        EffGeneric1Res *trackRes = (EffGeneric1Res *)arg->m_parent;
        int index = trackRes->m_binCount + trackRes->m_modelCount + trackRes->m_texCount;
        if (strcasecmp(pfh.getName(index), "eff") == 0) {
            count = pfh.getFileSize(index);
            self->m_data = (EffGenericData *)g_bedMemory.alloc(count, -1);
            BedPfh *pack = &pfh;
            memcpy(self->m_data, pack->getFileTop(index), count);
        } else {
            self->m_data = (EffGenericData *)g_bedMemory.alloc(0x10, -1);
            memset(self->m_data, 0, 0x10);
            self->m_data->m_flags = 7;
        }

        if (self->m_motion != 0) {
            self->m_buf38 = effMakeNodeTable(self->m_buf24, (void *)self->m_motion);
            self->m_maxFrame = (unsigned short)(i3mRootGetMotionFrameCount((void *)self->m_motion) * 60.0f);
        } else {
            self->m_maxFrame = self->m_data->m_maxFrame;
        }
        self->m_curFrame = 0;

        if (self->m_motion != 0) {
            count = i3rRootGetRootNodeCount((tag_I3rRoot_s *)self->m_buf24);
            char *buf = (char *)g_bedMemory.alloc(count * 0xB0, -1);
            self->m_buf2C = buf;
            EffMat4 *mats = (EffMat4 *)(buf + count * 0x30);
            self->m_posture = mats;
            self->m_matrix = mats + count;
            i3rRootCopyLocalMatrices((tag_I3rRoot_s *)self->m_buf24, self->m_posture);
        } else if (self->m_data->m_flags & 4) {
            count = i3rRootGetRootNodeCount((tag_I3rRoot_s *)self->m_buf24);
            EffMat4 *mats = (EffMat4 *)g_bedMemory.alloc(count * sizeof(EffMat4) * 2, -1);
            self->m_buf2C = mats;
            self->m_matrix = mats + count;
            self->m_posture = mats;
            i3rRootCopyLocalMatrices((tag_I3rRoot_s *)self->m_buf24, self->m_posture);
        }

        count = i3rItemGetRootMaterialCount(((EffGenericI3rRoot *)self->m_buf24)->m_itemData);
        if (count > 0) {
            self->m_uvList = (EffVec4 *)g_bedMemory.alloc(count * sizeof(EffVec4), -1);
            for (int uvIdx = 0; uvIdx < count; uvIdx++) {
                self->m_uvList[uvIdx].x = self->m_uvList[uvIdx].y = 0.0f;
                self->m_uvList[uvIdx].z = self->m_uvList[uvIdx].w = 1.0f;
            }
        } else {
            self->m_uvList = 0;
        }

        self->m_pos = arg->m_pos;
        self->m_posW = 1.0f;
        self->m_rot = arg->m_rot;
        self->m_rotW = 0;
        self->m_scale = arg->m_scale;
        self->m_scaleW = 1.0f;
        self->m_color = arg->m_color;
        initOk = 1;
    }
    return initOk;
}

extern "C" int liveExec__11EffGeneric1(EffGeneric1 *self)
{
    float ipart;
    self->m_curFrame++;
    if (self->m_curFrame > self->m_maxFrame) {
        self->m_curFrame = self->m_curFrame - self->m_maxFrame - 1;
    }
    char *chunkPtr = self->m_data->m_chunks;
    for (int i = 0; i < self->m_data->m_chunkCount; i++) {
        EffGenericChunk *chunk = (EffGenericChunk *)chunkPtr;
        if (chunk->m_type == 4) {
            chunk->m_u += chunk->m_du / 60.0f;
            chunk->m_v += chunk->m_dv / 60.0f;
            chunk->m_u = modff(chunk->m_u, &ipart);
            chunk->m_v = modff(chunk->m_v, &ipart);
        }
        chunkPtr += chunk->m_size;
    }
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effGenericInitScale);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effGenericInitColor);

struct tag_I3mPosture_s;
extern const EffVec4A8 s_effGenericInitScale;
extern const EffVec4A8 s_effGenericInitColor;
extern "C" void effGenericApplyPos(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void effGenericApplyRot(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void effGenericApplyScale(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void effGenericApplyColor(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void effGenericApplyUvScroll(EffGeneric1 *, EffGenericChunk *);
extern "C" void effGenericApplyUvTrack(EffGeneric1 *, EffUvTrack *);
extern "C" void func_00174C44(EffGeneric1 *, EffGenericChunk *);
extern "C" void i3mRootSamplePosture(void *, tag_I3mPosture_s *, int, float);
extern "C" void func_0022F7A0(tag_I3mPosture_s *, void *, short *);
extern "C" void i3rRootComposeModelMatrices(void *, const void *, const void *);
extern "C" int i3rItemGetModelNodeCount(void *);
extern "C" void i3dVuIdentityMatrix(float (*)[4]);
extern "C" void func_00237438(float *, const float *, const float *);
extern "C" void i3dVuTransformVector(void *, void *, void *);
int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" void renderPreMain__11EffGeneric1PQ24Eff011RENDERPARAM(EffGeneric1 *self, EffRenderParam *param)
{
    int i = 0;
    char *chunk = reinterpret_cast<char *>(self->m_data + 1);
    EffVec4A8 pos;
    EffVec4A8 rot;
    EffVec4A8 scale;
    EffVec4A8 col;
    EffMat4 mat;
    void *savedUser[16];
    EffGenericMatUser user;
    EffGenericMatUser matUser;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    scale = s_effGenericInitScale;
    col = s_effGenericInitColor;

    if (self->m_data->m_chunkCount != 0) {
        do {
            EffGenericChunk *chunkEntry = (EffGenericChunk *)chunk;
            switch (chunkEntry->m_type) {
            case 0:
                effGenericApplyPos(self, (EffGenericTrack *)chunkEntry, &pos.x);
                break;
            case 1:
                effGenericApplyRot(self, (EffGenericTrack *)chunkEntry, &rot.x);
                break;
            case 2:
                effGenericApplyScale(self, (EffGenericTrack *)chunkEntry, &scale.x);
                break;
            case 3:
                effGenericApplyColor(self, (EffGenericTrack *)chunkEntry, &col.x);
                break;
            case 4:
                effGenericApplyUvScroll(self, chunkEntry);
                break;
            case 5:
                effGenericApplyUvTrack(self, (EffUvTrack *)chunkEntry);
                break;
            case 6:
                func_00174C44(self, chunkEntry);
                break;
            }
            i++;
            chunk += chunkEntry->m_size;
        } while (i < (int)self->m_data->m_chunkCount);
    }

    if (self->m_motion != 0) {
        i3mRootSamplePosture((void *)self->m_motion, (tag_I3mPosture_s *)self->m_buf2C, 0x111, (float)self->m_curFrame / 60.0f);
        func_0022F7A0((tag_I3mPosture_s *)self->m_buf2C, self->m_posture, (short *)self->m_buf38);
        i3rRootComposeModelMatrices(self->m_buf24, self->m_matrix, self->m_posture);
    } else if (self->m_data->m_flags & 4) {
        i3rRootComposeModelMatrices(self->m_buf24, self->m_matrix, self->m_posture);
    }

    char *item = (char *)((EffGenericI3rRoot *)self->m_buf24)->m_itemData;
    int count = i3rItemGetModelNodeCount(item);
    i3dVuIdentityMatrix(mat.m);
    i3dVuAddVector(&rot.x, &self->m_rot.x, &rot.x);
    i3dVuRotateZxy(mat.m, mat.m, &rot.x);
    func_00237438(&scale.x, &self->m_scale.x, &scale.x);
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    i3dVuAddVector(mat.m[3], &self->m_pos.x, &pos.x);
    mat.m[3][3] = 1.0f;

    if (self->m_data->m_flags & 4) {
        EffMat4 *matPtr = (EffMat4 *)self->m_matrix;
        DogCamera *cam = g_effScene->getCamera();
        cam->transform();
        for (i = 0; i < count; i++, matPtr++) {
            i3dVuTransformVector(&pos, &mat, matPtr->m[3]);
            *matPtr = *(EffMat4 *)cam->m_mat;
            i3dVuScaleMatrixAll((float (*)[4])matPtr, (float (*)[4])matPtr, &scale.x);
            *(EffVec4A8 *)matPtr->m[3] = pos;
        }
        i3dVuIdentityMatrix(mat.m);
    }

    memset(&matUser, 0, 0x10);
    matUser.m_color[0] = self->m_color.x * col.x;
    matUser.m_color[1] = self->m_color.y * col.y;
    matUser.m_color[2] = self->m_color.z * col.z;
    matUser.m_color[3] = self->m_color.w * col.w;
    matUser.m_unk20 = 1000.0f;
    matUser.m_unk24 = 1;
    matUser.m_unk25 = 1;
    user = matUser;

    for (i = 1; i < count; i++) {
        void **userPtr = (void **)i3rItemGetNodeUserData(i3rItemGetModelNodeAt(item, i));
        savedUser[i] = *userPtr;
        *userPtr = &user;
    }

    i3dCallLocked((void *)param->m_curStage, self->m_buf24, self->m_matrix, &mat, 0);

    for (i = 1; i < count; i++) {
        *(void **)i3rItemGetNodeUserData(i3rItemGetModelNodeAt(item, i)) = savedUser[i];
    }
}

extern "C" void effGenericApplyPos(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    float trackScalar = effGenericGetTrackValue(self, track);
    if (track->m_mask & 1) {
        out[0] = trackScalar;
    }
    if (track->m_mask & 2) {
        out[1] = trackScalar;
    }
    if (track->m_mask & 4) {
        out[2] = trackScalar;
    }
}

extern "C" void effGenericApplyRot(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    if (!(self->m_data->m_flags & 4)) {
        float trackScalar = effGenericGetTrackValue(self, track);
        if (track->m_mask & 1) {
            out[0] = trackScalar;
        }
        if (track->m_mask & 2) {
            out[1] = trackScalar;
        }
        if (track->m_mask & 4) {
            out[2] = trackScalar;
        }
    }
}

extern "C" void effGenericApplyScale(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    float trackScalar = effGenericGetTrackValue(self, track);
    if (track->m_mask & 1) {
        out[0] = trackScalar;
    }
    if (track->m_mask & 2) {
        out[1] = trackScalar;
    }
    if (track->m_mask & 4) {
        out[2] = trackScalar;
    }
}

extern "C" void effGenericApplyColor(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    float trackScalar = effGenericGetTrackValue(self, track);
    if (track->m_mask & 1) {
        out[0] = trackScalar;
    }
    if (track->m_mask & 2) {
        out[1] = trackScalar;
    }
    if (track->m_mask & 4) {
        out[2] = trackScalar;
    }
    if (track->m_mask & 8) {
        out[3] = trackScalar;
    }
}

extern "C" void effGenericApplyUvScroll(EffGeneric1 *self, EffGenericChunk *chunk)
{
    effGenericSetUv(self, chunk->m_tag, chunk->m_u, chunk->m_v);
}

extern "C" void effGenericApplyUvTrack(EffGeneric1 *self, EffUvTrack *track)
{
    unsigned short num = track->m_numKeys;
    int i = num - 1;
    EffUvKey *uvKey = &track->m_keys[num - 1];   // the last key
    if (i >= 0) {
        for (;;) {
            if (self->m_curFrame >= uvKey->m_frame) {
                break;
            }
            i--;
            if (i < 0) {
                return;
            }
            uvKey--;
        }
        if (i >= 0) {
            effGenericSetUv(self, track->m_tag, uvKey->m_u, uvKey->m_v);
        }
    }
}

extern "C" void func_00174C44(EffGeneric1 *, EffGenericChunk *)
{
}

extern "C" void effGenericSetUv(EffGeneric1 *self, float *tag, float uvU, float uvV)
{
    int idx;
    EffRetSub **matList = (EffRetSub **)effFindMaterial(self->m_buf24 + 0x10, (const char *)tag, &idx);
    if (matList != 0) {
        EffVec4 *item = &self->m_uvList[idx];
        item->x = uvU;
        item->y = uvV;
        int subCount = i3rItemGetMaterialTexCount(matList);
        for (idx = 0; idx < subCount; idx++) {
            i3rItemSetTextureRect(i3rItemGetMaterialTexEntry(matList, idx), &item->x);
        }
        (*matList)->m_count++;
    }
}

static inline float trackValue(EffGeneric1 *self, EffGenericTrack *track)
{
    int i;
    EffGenericKey *key = track->m_keys;
    int numKeys = track->m_numKeys;
    for (i = 0; i < numKeys; i++, key++) {
        if (self->m_curFrame < key->m_frame) {
            break;
        }
    }
    if (i > 0) {
        if (i == track->m_numKeys) {
            return (key - 1)->m_value;
        }
        if (((unsigned short)(key->m_flags & 1)) != 0) {
            EffGenericKey *prev = key - 1;
            return prev->m_value + ((key->m_value - prev->m_value) * (float)(self->m_curFrame - prev->m_frame)) / (float)(key->m_frame - prev->m_frame);
        }
        return (key - 1)->m_value;
    }
    return 0.0f;
}

extern "C" float effGenericGetTrackValue(EffGeneric1 *self, EffGenericTrack *track)
{
    return trackValue(self, track);
}

extern "C" int init__9EffLight1P7Eff0Arg(EffLight1 *self, EffLight1Arg *initArg)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)initArg) == 0) {
        return 0;
    }
    self->m_pos = initArg->m_pos;
    self->m_w = 1.0f;
    self->m_size = initArg->m_size;
    self->m_color = initArg->m_color;
    self->m_nearBias = initArg->m_nearBias;
    self->m_frame = 0;
    int flags = self->m_flags;
    if (initArg->m_flag) {
        flags |= 0x8000;
    }
    self->m_fade = 0;
    self->m_zDepth = 1.1754945259845955e-38f;
    self->m_flags = flags;
    return 1;
}

extern "C" int liveExec__9EffLight1(EffLight1 *self)
{
    self->m_frame++;
    return 1;
}

extern "C" unsigned long long *EffLight1__vfunc_08(EffLight1 *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    unsigned long long *pktPtr = pkt;
    if ((self->m_flags & 0xC) == 4) {
        return pktPtr;
    }
    pktPtr = i3dPackViewDmaCall(i3dPackGsRegWrite(pktPtr, 0x42, 0x48), renderParam->m_curStage);
    pktPtr = i3dPackDmaRefGif(pktPtr, i3dRenderNodeGetPacketSlot(node, 0));
    I3dRenderStage *stage = renderParam->m_curStage;
    EffVec4A8 vec = s_lightUnitZVec;
    pktPtr = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(pktPtr, stage, 1), &vec.x);
    DogCamera *cam = g_effScene->getCamera();
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale = {self->m_size.x, self->m_size.y, 1.0f, 1.0f};
    EffVec4A8 color = *(EffVec4A8 *)&self->m_color;
    if (self->m_flags & 8) {
        color.w = (float)self->m_fade / 5.0f;
    }
    color.w *= (float)((((unsigned int)self->m_frame / 3) & 1) * 8 + 0x40) * 0.0078125f;
    if (self->m_flags & 0x8000) {
        effApplyFog((EffVec3 *)&color, effGetCameraDepth(g_effScene->getCamera(), &self->m_pos));
    }
    effMoveToward((float *)&vec, (const float *)&self->m_pos, mat.m[3], self->m_nearBias);
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    return i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pktPtr, mat.m), (const u_long128 *)&vec, (const u_long128 *)&color));
}

extern "C" void liveActivateExec__9EffLight1(EffLight1 *self)
{
    int fade = self->m_fade;
    unsigned short flags = self->m_flags;
    int dec = fade - 1;
    int inc = fade + 1;
    if (flags & 4) {
        self->m_fade = inc;
        if (inc >= 5) {
            self->m_flags = flags & 0xFFF7;
        }
    } else {
        self->m_fade = dec;
        if (dec <= 0) {
            self->m_flags = flags & 0xFFF7;
        }
    }
}

extern "C" int init__9EffLight2P7Eff0Arg(EffLight2 *self, EffLight2Arg *initArg)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)initArg) == 0) {
        return 0;
    }
    self->m_pos = initArg->m_pos;
    self->m_w = 1.0f;
    self->m_scaleX = initArg->m_scaleX;
    self->m_scaleY = initArg->m_scaleY;
    self->m_scaleW = 1.0f;
    self->m_scaleZ = 1.0f;
    self->m_color = initArg->m_color;
    self->m_alpha = self->m_color.w;
    unsigned int flags = self->m_flags;
    self->m_fadeStart = initArg->m_fadeStart;
    self->m_fadeEnd = initArg->m_fadeEnd;
    self->m_texNo = initArg->m_texNo;
    if (initArg->m_flag) {
        flags |= 0x8000;
    }
    self->m_zDepth = 1.1754945259845955e-38f;
    self->m_frame = 0;
    self->m_flags = flags;
    self->m_fade = 0;
    return 1;
}

extern "C" int liveExec__9EffLight2(EffLight2 *self)
{
    self->m_frame++;
    return 1;
}

extern "C" void render__9EffLight2PQ24Eff011RENDERPARAM(EffLight2 *self, EffRenderParam *renderParam)
{
    if ((self->m_delay < 0) && ((self->m_flags & 0xC) != 4)) {
        DogCamera *cam = g_effScene->getCamera();
        cam->transform();
        EffMat4 mat = *(EffMat4 *)cam->m_mat;
        EffVec4A8 vec;
        i3dVuSubtractVector((float *)&vec, (const float *)&self->m_pos, mat.m[3]);
        float dist = effVecLength3(&vec.x);
        self->m_dist = dist;
        if (!(self->m_fadeEnd <= dist)) {
            renderParam->m_curStage = renderParam->m_lightStage;
            ((Eff0VCall *)self)->renderPreMain(renderParam);
        }
    }
}

extern "C" unsigned long long *renderMain__9EffLight2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffLight2 *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    unsigned long long *pktPtr = i3dPackViewDmaCall(i3dPackGsRegWrite(pkt, 0x42, 0x48), renderParam->m_curStage);
    pktPtr = i3dPackDmaRefGif(pktPtr, i3dRenderNodeGetPacketSlot(node, self->m_texNo));
    I3dRenderStage *stage = renderParam->m_curStage;
    EffVec4A8 vec = s_lightUnitZVec;
    pktPtr = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(pktPtr, stage, 1), &vec.x);
    DogCamera *cam = g_effScene->getCamera();
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    i3dVuScaleMatrixAll(mat.m, mat.m, &self->m_scaleX);
    vec = *(EffVec4A8 *)&self->m_color;
    float alpha = ((float)(((unsigned int)self->m_frame >> 2) & 1) * 0.024999998975545168f + 0.5f) * self->m_alpha;
    if (!(self->m_dist <= self->m_fadeStart)) {
        alpha *= 1.0f - powf((self->m_dist - self->m_fadeStart) / (self->m_fadeEnd - self->m_fadeStart), 2.0f);
    }
    vec.w = alpha;
    if (self->m_flags & 0x8000) {
        effApplyFog((EffVec3 *)&vec, effGetCameraDepth(&g_effScene->m_camera, &self->m_pos));
    }
    if (self->m_flags & 8) {
        vec.w = (vec.w * (float)self->m_fade) / 5.0f;
    }
    return i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pktPtr, mat.m), (const u_long128 *)&self->m_pos, (const u_long128 *)&vec));
}

extern "C" void liveActivateExec__9EffLight2(EffLight2 *self)
{
    int fade = self->m_fade;
    unsigned short flags = self->m_flags;
    int dec = fade - 1;
    int inc = fade + 1;
    if (flags & 4) {
        self->m_fade = inc;
        if (inc >= 5) {
            self->m_flags = flags & 0xFFF7;
        }
    } else {
        self->m_fade = dec;
        if (dec <= 0) {
            self->m_flags = flags & 0xFFF7;
        }
    }
}

extern "C" void __9EffLight3(EffLight3 *);
struct EffLight3Ctor_17562C : EffLight3 {
    EffLight3Ctor_17562C() asm("__9EffLight3");
};

EffLight3Ctor_17562C::EffLight3Ctor_17562C()
{
    __4Eff0(this);
    m_vtbl = &_vt$9EffLight3;
    m_mode = -1;
}

EffLight3::~EffLight3()
{
    m_vtbl = &_vt$9EffLight3;
    if (m_mode != -1) {
        m_f365 = m_f364 = 1;
        m_f360 = m_f340[0] = m_f340[1] = m_f340[2] = m_f340[3] = 0.0f;
        m_f350[0] = m_f350[1] = m_f350[2] = m_f350[3] = 1.0f;
        light3SetMaterials(this);
        applyAmbient(1.0f);
        DogLightPool *pool = g_effScene->m_light_pool;
        for (int i = 0; i < 6; i++) {
            for (int j = 0; m_entries[i][j][1] != -1; j++) {
                pool->freeID(i, m_entries[i][j][1]);
            }
        }
    }
}

extern "C" int EffLight3__vfunc_02(EffLight3 *self, EffLight3Arg *arg)
{
    if (!init__4Eff0P7Eff0Arg(self, arg)) {
        return 0;
    }

    self->m_mode = arg->m_mode;
    self->m_f360 = self->m_f340[0] = self->m_f340[1] = self->m_f340[2] = self->m_f340[3] = 0.0f;
    self->m_f350[0] = self->m_f350[1] = self->m_f350[2] = self->m_f350[3] = 1.0f;
    self->m_f365 = self->m_f364 = 1;

    DogLightPool *pool = (DogLightPool *)(&g_effScene->m_light_pool);
    *(DogLightAmbient *)self->m_ambColor = *getAmbient(pool, 0);
    memset(self->m_entries, -1, sizeof(self->m_entries));

    if (self->m_mode == 0) {
        light3CopyLights(self, 1);
        light3CopyLights(self, 2);
        light3CopyLights(self, 3);

        int i;
        COPY_LIGHTS(getDirect, DOG_LIGHT_DIRECT)
        COPY_LIGHTS(getPoint, DOG_LIGHT_POINT)
        COPY_LIGHTS(getSpot, DOG_LIGHT_SPOT)

        self->m_ambBase = 0.9f;
        self->m_ambPeak = 0.3f;
    } else {
        self->m_ambBase = 1.0f;
        self->m_ambPeak = 2.0f;
    }

    self->m_waitTimer = 0x58;
    self->m_waitDuration = 0x5A;
    self->m_decayTimer = 0;
    self->m_flashTimer = 0;
    ((Eff0VCall *)self)->liveExec();
    self->m_waitTimer = 0x10;
    self->m_waitDuration = self->m_waitTimer + (effRand() * 0x78) / 255;
    return 1;
}

extern "C" int EffLight3__vfunc_05(EffLight3 *self)
{
    DogLightPool *pool = (DogLightPool *)(&g_effScene->m_light_pool);

    if (++self->m_waitTimer >= self->m_waitDuration) {
        self->m_waitTimer = 0;
        self->m_waitDuration = effRand() * 0x78 / 255 + 0x5A;
        self->m_flashMask = light3GetFlashSteps(self, effRand() & 3);
        self->m_flashStep = 0;
        int seId = gamSndPlaySeAt(g_gamMan.getGamSnd(), 0xB030352, 0, 0, 0);
        sndSeSetLoop(&g_sndMan, seId, 0);
    }
    if (self->m_waitTimer < 0x10 && !(self->m_waitTimer & 3)) {
        int bit = 1 << self->m_flashStep;
        if (self->m_flashMask & bit) {
            self->m_flashTimer = 5;
            self->m_decayTimer = 0x1E;
        }
        self->m_flashStep++;
    }
    if (self->m_flashTimer >= 0) {
        if (self->m_flashTimer > 0) {
            self->m_f340[0] = self->m_f340[1] = self->m_f340[2] = self->m_flashTimer / 5.0f;
            self->m_f350[0] = self->m_f350[1] = self->m_f350[2] = 1.0f;
        } else {
            self->m_f340[0] = self->m_f340[1] = self->m_f340[2] = 0.0f;
            self->m_f350[0] = self->m_f350[1] = self->m_f350[2] = 0.0f;
        }
        light3SetMaterials(self);
        if (self->m_mode == 1) {
            self->applyAmbient(self->m_ambBase + (self->m_ambPeak - self->m_ambBase) * self->m_flashTimer / 5.0f);
        } else {
            int i;
            SCALE_LIGHTS(DogLightDirect, getDirect, DOG_LIGHT_DIRECT, 2.0f)
            SCALE_LIGHTS(DogLightPoint, getPoint, DOG_LIGHT_POINT, 4.0f)
            SCALE_LIGHTS(DogLightSpot, getSpot, DOG_LIGHT_SPOT, 4.0f)
        }
        self->m_flashTimer--;
    }
    if (self->m_decayTimer >= 0) {
        if (self->m_mode != 1) {
            self->applyAmbient(self->m_ambBase + (self->m_ambPeak - self->m_ambBase) * self->m_decayTimer / 30.0f);
        }
        self->m_decayTimer--;
    }
    return 1;
}

// Lights of type `group` in light set 1 (the set that addLight's mask 2
// adds to): record each one's index and a newly allocated light ID.
extern "C" void light3CopyLights(EffLight3 *self, int group)
{
    unsigned int mask =
        ((DogLightPool *)g_effScene->m_light_pool)->m_set[1][group];
    int cnt = 0;
    for (int i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            self->m_entries[group][cnt][0] = i;
            self->m_entries[group][cnt][1] = g_effScene->addLight(group, 2);
            cnt++;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28B0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_lightUnitZVec);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28D0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28E8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2910);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2930);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2958);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2978);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F29A0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F29C0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F29E0);

extern "C" int light3GetFlashSteps(EffLight3 *self, int theNo)
{
    int tbl[4] = { 0x0D, 3, 11, 7 };
    return tbl[theNo];
}

struct EffSceneObj_17653C {
    char pad0[0x11C];
    char *f11C;
};
extern "C" void light3SetMaterials(EffLight3 *self)
{
    char buf[0x20];
    EffSceneObj_17653C *sceneObj = (EffSceneObj_17653C *)&g_effScene->m_map[0].m_model0;
    if (sceneObj != 0) {
        char *obj = sceneObj->f11C;
        if (obj != 0) {
            char *sub = obj + 0x10;
            for (int i = 0; ; i++) {
                sprintf(buf, "light3_%02d", i);
                int idx = i3rRootGetNodeIndexByName(obj, buf);
                if (idx < 0) {
                    break;
                }
                *i3rItemGetNodeUserData(i3rItemGetModelNodeAt(sub, idx)) = (int)self->m_f340;
            }
        }
    }
}

void EffLight3::applyAmbient(float theScale)
{
    DogLightAmbient *amb = getAmbient((DogLightPool *)(&g_effScene->m_light_pool), 0);
    amb->m_color[0] = m_ambColor[0] * theScale;
    amb->m_color[1] = m_ambColor[1] * theScale;
    amb->m_color[2] = m_ambColor[2] * theScale;
}

extern "C" int init__12EffFindItem1P7Eff0Arg(EffFindItem1 *self, EffFindItem1Arg *initArg)
{
    int initOk = init__4Eff0P7Eff0Arg(self, (Eff0Arg *)initArg);
    if (initOk != 0) {
        initOk = 1;
        self->m_pos.x = initArg->m_x;
        self->m_pos.y = initArg->m_y;
        self->m_pos.z = initArg->m_z;
        self->m_pos.w = 1.0f;
        self->m_zBias = initArg->m_zBias;
        self->m_phase = 0;
    }
    return initOk;
}

extern "C" int liveExec__12EffFindItem1(EffFindItem1 *self)
{
    self->m_phase = (unsigned char)((int)(self->m_phase + 1) % 45);
    return 1;
}

extern "C" void render__12EffFindItem1PQ24Eff011RENDERPARAM(EffFindItem1 *self, EffRenderParam *param)
{
    if (self->m_phase < 0xFU) {
        render__4Eff0PQ24Eff011RENDERPARAM(self, param);
    }
}

struct EffFindItemTable {
    int m_values[8];
};

extern const EffFindItemTable s_effFindItemFrameThresholds;
extern const EffFindItemTable s_effFindItemTexIds;

extern "C" unsigned long long *EffFindItem1__vfunc_08(EffFindItem1 *self, EffRenderParam *renderParam, I3dRenderNode *node, unsigned long long *pkt)
{
    register unsigned long long *startPacket PS2_REG("$19") = pkt;
    int i;
    const EffFindItemTable tbl1 = s_effFindItemFrameThresholds;
    const EffFindItemTable tbl2 = s_effFindItemTexIds;
    EffFindItem1 *effect = self;
    for (i = 0; tbl2.m_values[i] != -1; i++) {
        if ((unsigned int)tbl1.m_values[i] >= effect->m_phase) {
            break;
        }
    }
    unsigned long long *pktPtr = i3dPackViewDmaCall(i3dPackGsRegWrite((unsigned long long *)startPacket, 0x42, 0x48), renderParam->m_curStage);
    pktPtr = i3dPackDmaRefGif((unsigned long long *)pktPtr, i3dRenderNodeGetPacketSlot(node, tbl2.m_values[i]));
    I3dRenderStage *stage = renderParam->m_curStage;
    EffVec4A8 vec = s_lightUnitZVec;
    pktPtr = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack((unsigned long long *)pktPtr, stage, 1), &vec.x);
    DogEntityEx *cam = &((MagScene *)g_effScene)->m_camera;
    cam->transform();
    EffMat4 mat;
    EffVec4A8 scale;
    mat = *(EffMat4 *)cam->m_mat;
    scale = s_effFindItemScale;
    effMoveToward(&vec.x, (const float *)&effect->m_pos, mat.m[3], effect->m_zBias);
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    EffVec4A8 color = s_effFindItemColor;
    return i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack((unsigned long long *)pktPtr, mat.m), (const u_long128 *)&vec, (const u_long128 *)&color));
}

extern "C" void updateZDepth__12EffFindItem1(EffFindItem1 *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos) - self->m_zBias;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effFindItemFrameThresholds);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effFindItemTexIds);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effFindItemScale);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", s_effFindItemColor);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A80);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A90);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2AA0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2AB0);
