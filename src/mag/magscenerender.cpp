#include "include_asm.h"
#include "sdk/math.h"
#include "mag/magscene.h"
#include "unk/EffMan.h"
#include "unk/S2dMan.h"
#include "dog/dogcamera.h"
#include "mw/i3dbuild.h"
#include "unk/Eff0.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" void sceneRenderActorToTex(MagScene *, I3dDraw *, DogActor *, DogEntity *);
extern "C" void sceneRenderShadowTex(MagScene *, int, I3dDraw *, DogActor *, float (*)[4]);
extern "C" int i3rRootTickAnimationStates(tag_I3rRoot_s *);
extern "C" void sceneDrawShadow(MagScene *, int, int, I3dDraw *, int, int, I3dViewState *);
// Draws theActor (its topmost parent) mirrored in the plane m_mirrorAxis (0: x,
// 1: z, 2: y, the floor) at m_mirrorPos, when it and the camera are on the same
// side: position and scale are flipped, drawn and put back.
extern "C" void sceneDrawMirrored(MagScene *, DogActor *, void *);
extern "C" void sceneDrawMaps(MagScene *, I3dRenderStage *);
float vecDist(const float *, const float *);
#include "dog/doglightpool.h"
extern "C" void i3dCopyPointQuad(float *, const float *);
extern "C" void i3dVuBuildCameraMatrix(float (*)[4], const float *, const float *, const float *);
extern const float s_scenePortraitAmbient[4];
extern const float s_scenePortraitCamUp[4];
extern const char D_002EDFD0[];
extern const char D_002EDFE8[];
extern const char D_002EE020[];
extern const char D_002EE1D0[];
struct MagSceneQuad298C78 {
    float m_w;
    float m_h;
    float m_x0;
    float m_y0;
    float m_x1;
    float m_y1;
};
extern MagSceneQuad298C78 s_scenePortraitFrustum;
extern MagSceneQuad298C78 s_sceneMapTexFrustum;
struct MagSceneSortItem {
    DogActor *m_actor;
    int m_key;
    int m_actorNo;
    int m_parentNo;
};
extern const char D_002EE000[];
extern const char D_002EE0B8[];
static inline bool isAliveModel2EE(const DogModel *model)
{
    if (model->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(model->m_i3r_root)) ? (void)0 : ror_assert(D_002EE000, 248, D_002EE0B8));
    }
    return model->m_i3r_root != 0;
}
struct MagSceneLayerEntry {
    DogModel m_model[3];
    unsigned char m_pad4E0[0x40];
};
struct MagSceneLayerView {
    unsigned char m_pad00[0x29550];
    MagSceneLayerEntry m_layers[4];
};
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" void sceneReleaseTex(MagScene *scene, int theN)
{
    scene->m_tex_info.releaseTex(theN);
}


extern "C" void sceneReplaceTex(MagScene *scene, const char *theTo, const char *theFrom)
{
    scene->m_tex_info.replaceTex(theTo, theFrom);
}


extern "C" void stageSetFrameEnv(I3dRenderStage *stage, int frameBuf, int fieldIdx)
{
    unsigned long long *pkt;

    pkt = i3dPackDmaVifTag(i3dRenderStageOpenStagePacket(stage), 1, 0x10, 0, 0x11000000, 0x50000001);
    pkt[0] = ((unsigned long long)0x10000000 << 0x20) | 0x8008;
    pkt[1] = 0xE;
    i3dRenderStageCloseStagePacket(stage, i3dPackDmaVifTag(pkt + 2, 8, 0x30, (fieldIdx & 1) ? (frameBuf + 0x150) : (frameBuf + 0x60), 0, 0x50000008));
}

extern "C" int sceneGetDrawFlags(MagScene *scene)
{
    int mode = scene->m_sub_mode.m_mode;
    if (mode == 8) {
        return 0;
    }
    return (mode == 7) ? 0x200 : 0x101;
}

extern "C" void sceneRenderActorToTex(MagScene *scene, I3dDraw *theDraw, DogActor *actor, DogEntity *theEntity)
{
    I3dLightList light;
    float mat[4][4];
    float lookDir[4];
    float centerPos[4];
    float eyePos[4];
    float eyeLocal[4];
    float radius;

    i3dRenderDataClearLights(&light);
    i3dCopyPointQuad(light.m_ambient.m_color, s_scenePortraitAmbient);
    I3dRenderStage *renderStage = i3dDrawCreateStage(theDraw, 1000.0f);
    ((renderStage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0xAE, D_002EDFE8));

    unsigned long long *pkt = i3dRenderStageOpenStagePacket(renderStage);
    pkt = i3dPackGsRegWrite(pkt, 0x4C, 0x40118ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x4E, 0x3A000200ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x18, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x5000DULL);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0ULL);
    unsigned long long rectMin = i3dPackXyzWord(0, 0, 0);
    unsigned long long rectMax = i3dPackXyzWord(0x1000, 0x1000, 0);
    unsigned long long clearRgba = i3dPackRgbaqWord(0, 0, 0, 0x80, 1.0f);
    i3dRenderStageCloseStagePacket(renderStage, i3dPackSpriteFlatRaw(pkt, rectMin, rectMax, clearRgba));

    i3rRootGetClipSphere(actor->m_i3r_root, centerPos, &radius);
    float dist = radius * 4.0f;
    eyeLocal[0] = 0.0f;
    eyeLocal[1] = 0.0f;
    eyeLocal[2] = -dist;
    eyeLocal[3] = 1.0f;
    i3dCopyPointQuad(eyePos, eyeLocal);
    i3dVuSubtractVector(lookDir, centerPos, eyePos);
    i3dVuBuildCameraMatrix(mat, eyePos, lookDir, s_scenePortraitCamUp);

    float sinHalfFov = radius / dist;
    float tanHalfFov = sinHalfFov / sqrtf(1.0f - sinHalfFov * sinHalfFov);
    MagSceneQuad298C78 *quadView = &s_scenePortraitFrustum;
    float quadDist = quadView->m_w;
    float halfExtent = tanHalfFov * quadDist;
    float negExtent = -tanHalfFov * quadDist;
    quadView->m_y1 = halfExtent;
    quadView->m_y0 = halfExtent;
    quadView->m_x1 = negExtent;
    quadView->m_x0 = negExtent;

    i3dRenderStageSetLightState(renderStage, i3dDrawCreateLightState(theDraw, &light));
    i3dRenderStageSetViewState(renderStage, i3dDrawBuildPerspectiveView(theDraw, quadView, mat));
    actor->vfunc19((void *)renderStage, 1, theEntity);
}

extern "C" void sceneRenderMapToTex(MagScene *scene, I3dDraw *theDraw, I3dLightState *lightState, const float *eyePos, const float *eyeRot)
{
    I3dRenderStage *renderStage = i3dDrawCreateStage(theDraw, 1000.0f);
    ((renderStage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x127, D_002EDFE8));
    unsigned long long *pkt = i3dRenderStageOpenStagePacket(renderStage);
    pkt = i3dPackGsRegWrite(pkt, 0x4C, 0x200ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x4E, 0x3A000200ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x18, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x30000ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0ULL);
    unsigned long long rectMin = i3dPackXyzWord(0, 0, 0);
    unsigned long long rectMax = i3dPackXyzWord(0, 0, 0);
    unsigned long long clearRgba = i3dPackRgbaqWord(0, 0, 0, 0x80, 1.0f);
    i3dRenderStageCloseStagePacket(renderStage, i3dPackGsRegWrite(i3dPackSpriteFlatRaw(pkt, rectMin, rectMax, clearRgba), 0x47, 0x70000ULL));
    i3dRenderStageSetLightState(renderStage, lightState);
    float mat[4][4];
    i3dVuIdentityMatrix(mat);
    i3dVuRotateZ(mat, mat, eyeRot[2]);
    i3dVuRotateX(mat, mat, eyeRot[0]);
    i3dVuRotateY(mat, mat, eyeRot[1]);
    i3dVuTranslateMatrix(mat, mat, eyePos);
    i3dVuInvertAffineMatrix(mat, mat);
    MagSceneQuad298C78 *quadView = &s_sceneMapTexFrustum;
    float quadSpan = quadView->m_w;
    float half = 0.5f;
    float halfSpan = quadSpan * half;
    float negSpan = quadSpan * -half;
    quadView->m_y1 = halfSpan;
    quadView->m_y0 = halfSpan;
    quadView->m_x1 = negSpan;
    quadView->m_x0 = negSpan;
    i3dRenderStageSetViewState(renderStage, i3dDrawBuildPerspectiveView(theDraw, quadView, mat));
    sceneDrawMaps(scene, renderStage);
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", s_scenePortraitAmbient);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", s_scenePortraitCamUp);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EDFD0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EDFE8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE000);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE020);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", s_sceneShadowAmbient);

extern "C" void i3dVuTransformVector(void *, void *, void *);
extern "C" void i3dVuNegateVector(float *, const float *);
extern "C" unsigned long long *i3dWriteFlatLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
                                             unsigned long long theVertex1, unsigned long long theColor);
extern "C" void *memset(void *, int, unsigned int);
extern const float s_sceneShadowAmbient[4];
extern MagSceneQuad298C78 s_sceneShadowFrustum;
extern const float s_sceneShadowCamUp[4];
struct ShadowVec {
    float m_x, m_y, m_z, m_w;
} __attribute__((aligned(8)));
struct ShadowMat {
    float m_m[4][4];
} __attribute__((aligned(8)));
// Draws theChara's shadow texture number theCount: the model seen from its
// light (m_shadow_type 1: the directional one; else the nearest point light,
// cross-fading over 60 frames when it changes). theOut: the matrix that
// projects the scene onto that texture.
extern "C" void sceneRenderShadowTex(MagScene *scene, int theCount, I3dDraw *theDraw, DogActor *actor, float (*theOut)[4])
{
    I3dLightList light;
    float mat[4][4];
    float dir[4];
    float target[4];
    float eye[4];
    float worldCenter[4];
    float center[4];
    float radius;

    ((theCount >= 0 && theCount < 10) ? (void)0 : ror_assert(D_002EDFD0, 0x1D2, D_002EE020));
    i3dRenderDataClearLights(&light);
    i3dCopyColorQuad(light.m_ambient.m_color, s_sceneShadowAmbient);
    I3dRenderStage *renderStage = i3dDrawCreateStage(theDraw, (float)theCount * 10.0f + 700.0f);
    ((renderStage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x1F2, D_002EDFE8));

    unsigned long long *pkt = i3dRenderStageOpenStagePacket(renderStage);
    pkt = i3dPackGsRegWrite(pkt, 0x4C, 0x40118ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x18, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x31001ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0ULL);
    unsigned long long primP0 = i3dPackXyzWord(0, 0, 0);
    unsigned long long primP1 = i3dPackXyzWord(0x1000, 0x1000, 0);
    unsigned long long primColor = i3dPackRgbaqWord(0, 0, 0, 0, 1.0f);
    pkt = i3dPackSpriteFlatRaw(pkt, primP0, primP1, primColor);
    pkt = i3dPackGsRegWrite(pkt, 0x4A, 1ULL);
    i3dRenderStageCloseStagePacket(renderStage, pkt);

    pkt = i3dRenderStageOpenFrontPacket(renderStage);
    pkt = i3dPackGsRegWrite(pkt, 0x4A, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x31001ULL);
    primP0 = i3dPackXyzWord(0, 0, 0);
    primP1 = i3dPackXyzWord(0, 0xFF0, 0);
    primColor = i3dPackRgbaqWord(0, 0, 0, 0, 1.0f);
    pkt = i3dWriteFlatLinePacket(pkt, primP0, primP1, primColor);
    primP0 = i3dPackXyzWord(0, 0xFF0, 0);
    primP1 = i3dPackXyzWord(0xFF0, 0xFF0, 0);
    primColor = i3dPackRgbaqWord(0, 0, 0, 0, 1.0f);
    pkt = i3dWriteFlatLinePacket(pkt, primP0, primP1, primColor);
    primP0 = i3dPackXyzWord(0xFF0, 0xFF0, 0);
    primP1 = i3dPackXyzWord(0xFF0, 0, 0);
    primColor = i3dPackRgbaqWord(0, 0, 0, 0, 1.0f);
    pkt = i3dWriteFlatLinePacket(pkt, primP0, primP1, primColor);
    primP0 = i3dPackXyzWord(0xFF0, 0, 0);
    primP1 = i3dPackXyzWord(0, 0, 0);
    primColor = i3dPackRgbaqWord(0, 0, 0, 0, 1.0f);
    pkt = i3dWriteFlatLinePacket(pkt, primP0, primP1, primColor);
    i3dRenderStageCloseFrontPacket(renderStage, pkt);

    if (scene->m_shadow_type >= 0) {
        float dist;
        float fade = 1.0f;
        i3rRootGetClipSphere(actor->m_i3r_root, center, &radius);
        if (scene->m_shadow_type == 1) {
            i3dVuNegateVector(dir, ((DogLightDirect *)scene->m_shadow_light)->m_dir);
            actor->transform();
            i3dVuTransformVector(worldCenter, actor->m_mat, center);
            i3dVuSubtractVector(target, worldCenter, &actor->m_offsetPos.m_x);
            target[3] = 1.0f;
            dist = radius * 10.0f;
            float ofs[4];
            i3dVuScaleVector(ofs, dir, dist);
            i3dVuSubtractVector(eye, target, ofs);
        } else {
            int lightIdx;
            int count = actor->stepShadowCount();
            if (count >= 0 && count < 60) {
                if (count < 30) {
                    fade = (float)(30 - count) / 30.0f;
                    lightIdx = actor->m_shadow_light_old;
                } else {
                    fade = (float)(count - 30) / 30.0f;
                    lightIdx = actor->m_shadow_light;
                }
            } else {
                DogVector pos = actor->m_pos;
                int near = ((DogLightPool *)scene->m_light_pool)->getNearestPoint(actor->getLightID(), &pos.m_x);
                if (near < 0) return;
                int now = actor->m_shadow_light;
                if (near != now) {
                    lightIdx = now;
                    actor->m_shadow_light = near;
                    actor->m_shadow_light_old = lightIdx;
                    actor->m_shadow_count = 0;
                    if (count < 0) {
                        actor->m_shadow_count = 60;
                    }
                } else {
                    lightIdx = near;
                }
            }
            if (lightIdx < 0) return;
            const DogLightPoint *plight = ((DogLightPool *)scene->m_light_pool)->getPoint(lightIdx);
            ((plight) ? (void)0 : ror_assert(D_002EDFD0, 0x447, "plight"));
            i3dCopyPointQuad(eye, plight->m_pos);
            actor->transform();
            i3dVuTransformVector(worldCenter, actor->m_mat, center);
            i3dVuSubtractVector(target, worldCenter, &actor->m_offsetPos.m_x);
            target[3] = 1.0f;
            i3dVuSubtractVector(dir, target, eye);
            dist = sqrtf(i3dVecDot(dir, dir));
            if (dist < radius * 3.0f) {
                float ofs[4];
                i3dVuScaleVector(ofs, dir, radius * 3.0f / dist);
                i3dVuSubtractVector(eye, target, ofs);
                if (eye[1] > 0.0f) eye[1] = 0.0f;
                dist = radius * 3.0f;
            }
        }
        i3dVuBuildCameraMatrix(mat, eye, dir, s_sceneShadowCamUp);
        float sinHalfFov = radius / dist;
        float tanHalfFov = sinHalfFov / sqrtf(1.0f - sinHalfFov * sinHalfFov);
        MagSceneQuad298C78 *quadView = &s_sceneShadowFrustum;
        float quadDist = quadView->m_w;
        ShadowMat proj;
        {
            ShadowMat projInit = {{ {1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {tanHalfFov, tanHalfFov, tanHalfFov + tanHalfFov, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f} }};
            proj = projInit;
        }
        quadView->m_x0 = quadView->m_x1 = -tanHalfFov * quadDist;
        quadView->m_y0 = quadView->m_y1 = tanHalfFov * quadDist;
        i3dRenderStageSetLightState(renderStage, i3dDrawCreateLightState(theDraw, &light));
        i3dRenderStageSetViewState(renderStage, i3dDrawBuildPerspectiveView(theDraw, quadView, mat));
        actor->vfunc20(renderStage);
        i3dVuMultiplyMatrix(theOut, proj.m_m, mat);
        if (scene->m_shadow_type == 1) {
            ShadowVec col = { 0.0f, 0.0f, 0.0f, scene->m_opt_shadow_blackness * scene->m_shadowAlpha };
            i3dCopyPointQuad(scene->m_shadow_as_direct.m_dir, ((DogLightDirect *)scene->m_shadow_light)->m_dir);
            i3dCopyColorQuad(scene->m_shadow_as_direct.m_color, &col.m_x);
        } else {
            ShadowVec col = { 0.0f, 0.0f, 0.0f, 1000000.0f / dist * scene->m_opt_shadow_blackness * fade * scene->m_shadowAlpha };
            i3dCopyPointQuad(scene->m_shadow_as_spot.m_pos, eye);
            i3dCopyPointQuad(scene->m_shadow_as_spot.m_dir, dir);
            i3dCopyColorQuad(scene->m_shadow_as_spot.m_color, &col.m_x);
            if (tanHalfFov > 0.7f) tanHalfFov = 0.7f;
            scene->m_shadow_as_spot.m_angle[1] = tanHalfFov;
            float innerAngle = tanHalfFov - 0.1f;
            if (innerAngle < 0.0f) innerAngle = 0.0f;
            scene->m_shadow_as_spot.m_angle[0] = innerAngle;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE0B8);

extern "C" void sceneDrawActorPicture(MagScene *scene, I3dDraw *theDraw, int frameBuf, int fieldIdx)
{
    if (scene->m_picActorNo >= 0) {
        if (isAliveModel2EE(scene->getActor(scene->m_picActorNo))) {
            sceneRenderActorToTex(scene, theDraw, scene->getActor(scene->m_picActorNo), 0);
            I3dRenderStage *renderstage = i3dDrawCreateStage(theDraw, 1000.0f);
            ((0 != renderstage) ? (void)0 : ror_assert(D_002EDFD0, 0x4BB, "__null != renderstage"));
            stageSetFrameEnv(renderstage, frameBuf, fieldIdx);
        }
    }
}

extern "C" float sceneCollideSegment(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern "C" void *i3dBuildTexColorStripPacket(void *, const EffMat4 *, int, const EffVec4A8 *,
                               const EffVec4A8 *, const EffVec4A8 *, const unsigned char *);
extern I3dVector g_blobShadowQuad[4];
extern I3dVector s_blobShadowUvQuad[4];

static inline int nodeIndexForShadow(const DogModel *model, const char *nodeName)
{
    ((model->m_i3r_root) ? (void)0 : ror_assert(D_002EE000, 0x131, "m_i3r_root"));
    ((nodeName) ? (void)0 : ror_assert(D_002EE000, 0x131, "p"));
    return i3rRootGetNodeIndexByName(model->m_i3r_root, nodeName);
}

extern "C" void sceneDrawBlobShadows(MagScene *scene, I3dRenderStage *stage)
{
    Arg223558 nodeArgs = { 1.0f, &scene->m_common_tex[0], 1, 0, 0, 0 };
    I3dRenderNode *tex = i3dRenderStageReserveRenderNode(stage, &nodeArgs);
    i3dRenderStageSetRenderNode(stage, tex);
    unsigned long long *pkt = i3dPackGsRegWrite(i3dRenderStageOpenSortedColorPacket(stage, 0.0f), 0x42, 0x44ULL);
    pkt = i3dPackDmaRefGif(pkt, i3dRenderNodeGetPacketSlot(tex, 0));
    int *flg = scene->m_actorFlags;
    for (int i = 0; i < 128; i++, flg++) {
        if (isAliveModel2EE(scene->getActor(i))) {
            DogActor *actor = scene->getActor(i);
            if (!actor->isHide() && (*flg & 0x60) == 0x20) {
                int node = nodeIndexForShadow(actor, "Bip01");
                DogVector pos;
                if (node >= 0) {
                    actor->vfunc18(pos, node);
                } else {
                    float *out = &pos.m_x;
                    out[0] = actor->m_pos.m_x;
                    out[1] = actor->m_pos.m_y;
                    out[2] = actor->m_pos.m_z;
                }
                DogVector ray(0.0f, 1.0f, 0.0f, 1.0f);
                DogModelHit hit;
                hit.m_node = -1;
                float dist = sceneCollideSegment(scene, &hit, &pos, &ray, -1);
                if (dist >= 0.0f) {
                    pos.m_y += dist;
                } else {
                    pos.m_y = 0.0f;
                }
                pos.m_y -= 1.0f;
                float radius = scene->getActor(i)->getClipRadius();
                float plus = radius * 0.5f;
                float minus = -radius * 0.5f;
                g_blobShadowQuad[3][0] = plus;
                g_blobShadowQuad[1][2] = plus;
                g_blobShadowQuad[1][0] = plus;
                g_blobShadowQuad[3][2] = minus;
                g_blobShadowQuad[0][2] = plus;
                g_blobShadowQuad[2][2] = minus;
                g_blobShadowQuad[2][0] = minus;
                g_blobShadowQuad[0][0] = minus;
                I3dMatrix mat;
                i3dVuIdentityMatrix(mat);
                i3dVuTranslateMatrix(mat, mat, &pos.m_x);
                pkt = (unsigned long long *)i3dBuildTexColorStripPacket(pkt, (const EffMat4 *)&mat, 4, (const EffVec4A8 *)s_blobShadowUvQuad,
                                                     0, (const EffVec4A8 *)g_blobShadowQuad, 0);
            }
        }
    }
    i3dRenderStageCloseColorPacket(stage, pkt);
}

extern "C" void sceneDrawShadows(MagScene *scene, I3dDraw *theDraw, int frameBuf, int fieldIdx)
{
    int *flg = scene->m_actorFlags;
    int count = 0;
    for (int i = 0; i < 128; i++, flg++) {
        if (isAliveModel2EE(scene->getActor(i))) {
            if (!scene->getActor(i)->isHide() && (*flg & 0x60) == 0x60) {
                if (scene->m_shadow_fade != 1.0f) {
                    float scrZFar = (scene->m_opt_shadow_offset - 1.0f) * scene->m_shadow_fade + 1.0f;
                    scene->m_shadow_view.m_scrZFar = scrZFar;
                    scene->m_shadow_view.m_scrZNear = scrZFar * 65530.0f;
                } else {
                    scene->m_shadow_view.m_scrZFar = scene->m_opt_shadow_offset;
                    scene->m_shadow_view.m_scrZNear = scene->m_opt_shadow_offset * 65530.0f;
                }
                I3dViewState *viewState = i3dDrawBuildPerspectiveView(theDraw, &scene->m_shadow_view, scene->getCamera()->getViewMatrix());
                ((viewState != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x587, "vs != __null"));
                sceneDrawShadow(scene, i, count++, theDraw, frameBuf, fieldIdx, viewState);
            }
        }
    }
}

extern "C" void sceneDrawShadow(MagScene *scene, int theChara, int theCount, I3dDraw *theDraw, int frameBuf, int fieldIdx, I3dViewState *viewState)
{
    ((theChara >= 0 && theChara < 128) ? (void)0 : ror_assert(D_002EDFD0, 0x592, "theChara >= 0 && theChara < 128"));
    ((theCount >= 0 && theCount < 10) ? (void)0 : ror_assert(D_002EDFD0, 0x593, D_002EE020));
    if (theChara >= 0) {
        sceneRenderShadowTex(scene, theCount, theDraw, scene->getActor(theChara), (float (*)[4])&scene->m_fogBlock);
        I3dRenderStage *renderstage = i3dDrawCreateStage(theDraw, (float)theCount * 10.0f + 705.0f);
        ((renderstage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x5A2, "renderstage != __null"));
        stageSetFrameEnv(renderstage, frameBuf, fieldIdx);
        i3dRenderStageSetLightState(renderstage, i3dDrawCreateLightState(theDraw, (I3dLightList *)scene->m_shadow));
        i3dRenderStageSetViewState(renderstage, viewState);
        DogModel *model = &((MagSceneLayerView *)scene)->m_layers[0].m_model[1];
        for (int i = 3; i >= 0; i--, model = (DogModel *)((char *)model + sizeof(MagSceneLayerEntry))) {
            if (isAliveModel2EE(model)) {
                int checkResult = i3rRootTickAnimationStates(model->m_i3r_root);
                ((checkResult == I3D_OK) ? (void)0 : ror_assert(D_002EDFD0, 0x5FA, "r == I3D_OK"));
                model->DogModel::vfunc13((void *)renderstage);
            }
        }
    }
}

#include "mag/magscenecamera.h"
extern "C" void *func_0021DD10(void *, I3dRenderStage *, const I3dMatrix *, int, const I3dVector *, const I3dVector *, const I3dVector *, const unsigned char *);
extern "C" unsigned long long *i3dEmitClippedLineList(unsigned long long *, I3dRenderStage *, const I3dMatrix *, int, const I3dVector, const I3dVector *, const unsigned char *);
extern "C" void sceneClearStrip(MagScene *, int);
extern "C" int i3dRenderStageDrawDebugBox(I3dRenderStage *, const I3dMatrix, const I3dVector, const I3dVector, const I3dVector);
extern "C" int i3dRenderStageDrawDebugLine(I3dRenderStage *, const I3dVector, const I3dVector, const I3dVector);
extern "C" int i3dRenderStageDrawDebugSphere(I3dRenderStage *, const I3dMatrix, const I3dVector, float);
extern const float s_stripDefaultRgba[4];
extern const char D_002EE1A0[];
extern const float s_scenePathLineColor[4];
extern float g_dbgCamPathVerts[][256][4];
extern "C" void sceneDrawStrips(MagScene *scene, I3dRenderStage *stage)
{
    int i;
    int found = 0;
    for (i = 0; i < 0x2000; i++) {
        if (scene->m_strip[i].m_sub.m_kind != -1) {
            found = 1;
            break;
        }
    }
    if (found > 0) {
        float mat[4][4];
        i3dVuIdentityMatrix(mat);
        i3dRenderStageSetRenderNode(stage, i3dRenderStageGetOwnRenderNode(stage));
        void *pkt = i3dRenderStageOpenSortedColorPacket(stage, 0.0f);
        for (i = 0; i < 0x2000; i++) {
            switch (scene->m_strip[i].m_sub.m_kind) {
            case 0:
                ((scene->m_strip[i].m_sub.m_count > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x62A, "m_strip[i].m_count > 0"));
                pkt = i3dBuildTexColorStripPacket(pkt, (const EffMat4 *)&mat, scene->m_strip[i].m_sub.m_count, 0,
                                   (const EffVec4A8 *)scene->m_strip[i].m_cols,
                                   (const EffVec4A8 *)scene->m_strip[i].m_sub.m_pts, 0);
                break;
            case 1:
                ((scene->m_strip[i].m_sub.m_count > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x636, "m_strip[i].m_count > 0"));
                pkt = func_0021DD10(pkt, stage, &mat, scene->m_strip[i].m_sub.m_count, 0, (const I3dVector *)scene->m_strip[i].m_cols, (const I3dVector *)scene->m_strip[i].m_sub.m_pts, 0);
                break;
            case 2:
                ((scene->m_strip[i].m_sub.m_count > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x642, "m_strip[i].m_count > 0"));
                pkt = i3dEmitClippedLineList((unsigned long long *)pkt, stage, &mat, scene->m_strip[i].m_sub.m_count, &scene->m_strip[i].m_r, (const I3dVector *)scene->m_strip[i].m_sub.m_pts, 0);
                break;
            }
            if (scene->m_strip[i].m_sub.m_life > 0) {
                if (--scene->m_strip[i].m_sub.m_life <= 0) {
                    sceneClearStrip(scene, i);
                }
            }
        }
        i3dRenderStageCloseColorPacket(stage, (unsigned long long *)pkt);
        for (i = 0; i < 0x2000; i++) {
            switch (scene->m_strip[i].m_sub.m_kind) {
            case 3:
                i3dRenderStageDrawDebugBox(stage, (const float (*)[4])scene->m_strip[i].m_sub.m_mat, s_stripDefaultRgba, (const float *)scene->m_strip[i].m_sub.m_pts, &scene->m_strip[i].m_r);
                break;
            case 4: {
                float (*lineVerts)[4] = (float (*)[4])scene->m_strip[i].m_sub.m_pts;
                i3dRenderStageDrawDebugLine(stage, lineVerts[0], lineVerts[1], &scene->m_strip[i].m_r);
                break;
            }
            case 5:
                i3dRenderStageDrawDebugSphere(stage, (const float (*)[4])scene->m_strip[i].m_sub.m_mat, s_stripDefaultRgba, scene->m_strip[i].m_r);
                break;
            }
        }
    }
    if (scene->m_dbgCamMode != 0) {
        i3dRenderStageSetRenderNode(stage, i3dRenderStageGetOwnRenderNode(stage));
        void *pkt = i3dRenderStageOpenSortedColorPacket(stage, 0.0f);
        for (i = 0; i < 4; i++) {
            MagSceneMapModels *mapModels = scene->getMap(i);
            if (mapModels->m_id >= 0 && mapModels->m_pathBuf != 0) {
                for (int k = 0; k < mapModels->m_path_num; k++) {
                    ((mapModels->m_path[k] != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x694, D_002EE1A0));
                    if (mapModels->m_path[k]->m_pos_num >= 2) {
                        if (scene->m_dbgCamMode == 1) {
                            for (int j = 0; j < mapModels->m_path[k]->m_pos_num; j++) {
                                g_dbgCamPathVerts[k][j][0] = mapModels->m_path[k]->m_points[j][0];
                                g_dbgCamPathVerts[k][j][1] = mapModels->m_path[k]->m_points[j][1];
                                g_dbgCamPathVerts[k][j][2] = mapModels->m_path[k]->m_points[j][2];
                                g_dbgCamPathVerts[k][j][3] = 1.0f;
                            }
                        }
                        pkt = i3dEmitClippedLineList((unsigned long long *)pkt, stage, 0, mapModels->m_path[k]->m_pos_num, s_scenePathLineColor, g_dbgCamPathVerts[k], 0);
                    }
                }
            }
        }
        i3dRenderStageCloseColorPacket(stage, (unsigned long long *)pkt);
        if (scene->m_dbgCamMode == 1) {
            scene->m_dbgCamMode = 2;
        }
    }
}

extern "C" void sceneDrawMaps(MagScene *scene, I3dRenderStage *stage)
{
    MagSceneLayerEntry *layerEntry = ((MagSceneLayerView *)scene)->m_layers;
    for (int i = 0; i < 4; i++, layerEntry++) {
        if (isAliveModel2EE(&layerEntry->m_model[0])) {
            layerEntry->m_model[0].DogModel::vfunc12(stage, 0, 0);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", s_stripDefaultRgba);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE1A0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", s_scenePathLineColor);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE1D0);

static inline bool isOpaque(int trans)
{
    return trans == 0;
}
static inline bool isClear(int trans)
{
    return trans != 0;
}
extern "C" int sceneMakeActorList(MagScene *scene, int *theNumChild, MagSceneSortItem *theArray, int theMax, int theTransparent)
{
    ((theArray) ? (void)0 : ror_assert(D_002EDFD0, 0x6E6, D_002EE1D0));
    ((128 <= theMax) ? (void)0 : ror_assert(D_002EDFD0, 0x6E7, "128 <= theMax"));
    int count = 0;
    int trans = (theTransparent != 0);
    int childCount = 0;
    int i = 0;
    int *flg = scene->m_actorFlags;
    for (; i < 128; i++, flg++) {
        DogActor *actor = scene->getActor(i);
        if (isAliveModel2EE(actor)) {
            bool clear = trans != 0;
            if (((*flg >> 3) & 1) ? isOpaque(trans) : clear) continue;
            {
                DogEntityEx *parent = actor->getParent();
                if (parent && ((DogActor *)parent)->isHide()) {
                    actor->setHide(true);
                }
                if (!actor->isHide()) {
                    if (parent) {
                        theArray[count].m_key = 0x10000;
                        childCount++;
                        theArray[count].m_parentNo = (unsigned int)((char *)parent - (char *)scene->m_actor) / sizeof(DogActor);
                    } else {
                        theArray[count].m_parentNo = -1;
                        theArray[count].m_key = 0;
                    }
                    if (i != scene->m_pc_actor_no) {
                        DogVector camPos = scene->getCamera()->m_pos;
                        float dist = vecDist(&camPos.m_x, &actor->m_pos.m_x);
                        if (dist > 65535.0f) {
                            dist = 65535.0f;
                        }
                        if (dist < 0.0f) {
                            dist = 0.0f;
                        }
                        unsigned short depth = (int)(65535.0f - dist);
                        theArray[count].m_key |= depth;
                    } else {
                        theArray[count].m_key = 0;
                    }
                    theArray[count].m_actor = actor;
                    theArray[count].m_actorNo = i;
                    count++;
                }
            }
        }
    }
    *theNumChild = childCount;
    return count;
}

extern "C" void sceneSortActorList(MagScene *scene, MagSceneSortItem *theArray, int theMax, int theNumChild)
{
    ((theArray) ? (void)0 : ror_assert(D_002EDFD0, 0x738, D_002EE1D0));
    ((128 >= theMax) ? (void)0 : ror_assert(D_002EDFD0, 0x739, "128 >= theMax"));
    for (int i = 0; i < theMax - 1; i++) {
        for (int j = theMax - 1; j > i; j--) {
            if (theArray[j].m_key < theArray[j - 1].m_key) {
                u_long128 swapItem = *(u_long128 *)&theArray[j];
                *(u_long128 *)&theArray[j] = *(u_long128 *)&theArray[j - 1];
                *(u_long128 *)&theArray[j - 1] = swapItem;
            }
        }
    }
}

extern "C" void sceneDrawActors(MagScene *scene, MagSceneSortItem *theArray, int theMaxArray, I3dRenderStage **theRenderStage, int theMaxStage, int isTransparent)
{
    ((theArray) ? (void)0 : ror_assert(D_002EDFD0, 0x75E, D_002EE1D0));
    ((theMaxArray > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x75F, "theMaxArray > 0"));
    ((theRenderStage) ? (void)0 : ror_assert(D_002EDFD0, 0x760, "theRenderStage"));
    ((theMaxStage > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x761, "theMaxStage > 0"));

    int lightsetno;
    DogActor *pactor;
    if (isTransparent == 0 && scene->m_mirrorAxis != 0) {
        for (int i = 0; i < theMaxArray; i++) {
            pactor = theArray[i].m_actor;
            ((pactor) ? (void)0 : ror_assert(D_002EDFD0, 0x770, "pactor"));
            lightsetno = pactor->getLightID();
            ((lightsetno < theMaxStage) ? (void)0 : ror_assert(D_002EDFD0, 0x773, "lightsetno < theMaxStage"));
            sceneDrawMirrored(scene, pactor, theRenderStage[lightsetno]);
        }
    }
    if (theMaxArray <= 0) return;
    MagSceneSortItem *itemPtr = theArray;
    int i = theMaxArray;
    do {
        pactor = itemPtr->m_actor;
        ((pactor) ? (void)0 : ror_assert(D_002EDFD0, 0x781, "pactor"));
        lightsetno = pactor->getLightID();
        ((lightsetno < theMaxStage) ? (void)0 : ror_assert(D_002EDFD0, 0x785, "lightsetno < theMaxStage"));
        pactor->vfunc12(theRenderStage[lightsetno], &scene->m_camera.m_rot, &scene->m_camera.m_pos);
        itemPtr++;
    } while (--i != 0);
}

static inline void getPos3(const DogEntityEx *entity, float *outVec)
{
    outVec[0] = entity->m_pos.m_x;
    outVec[1] = entity->m_pos.m_y;
    outVec[2] = entity->m_pos.m_z;
}
static inline void getRot3(const DogEntityEx *entity, float *outVec)
{
    outVec[0] = entity->m_rot.m_x;
    outVec[1] = entity->m_rot.m_y;
    outVec[2] = entity->m_rot.m_z;
}
static inline void getScale3(const DogEntityEx *entity, float *outVec)
{
    outVec[0] = entity->m_scale.m_x;
    outVec[1] = entity->m_scale.m_y;
    outVec[2] = entity->m_scale.m_z;
}
static inline void setScale3(DogEntityEx *entity, const float *inVec)
{
    entity->m_scale.m_x = inVec[0];
    entity->m_scale.m_y = inVec[1];
    entity->m_scale.m_z = inVec[2];
    entity->m_dirty = 1;
}

extern "C" void sceneDrawMirrored(MagScene *scene, DogActor *actor, void *stage)
{
    const int axis_tbl[4] = { 0, 2, 1, 0 };
    float pos[4];
    float rot[4];
    float scale[4];
    int axisIdx = axis_tbl[scene->m_mirrorAxis];
    getPos3(actor, pos);
    DogEntityEx *camera = &scene->m_camera;
    camera->transform();
    float *camTrans = scene->m_camera.m_mat[3];
    if (pos[axisIdx] > scene->m_mirrorPos ? camTrans[axisIdx] < scene->m_mirrorPos : camTrans[axisIdx] > scene->m_mirrorPos) {
        return;
    }
    DogEntityEx *root = actor;
    while (root->getParent() != 0) {
        root = root->getParent();
    }
    DogVector *camPos = &scene->m_camera.m_pos;
    DogVector *camRot = &scene->m_camera.m_rot;
    getPos3(root, pos);
    getRot3(root, rot);
    getScale3(root, scale);
    if (scene->m_mirrorAxis != 2) {
        pos[3] = pos[axisIdx];
        pos[axisIdx] -= 2.0f * (pos[3] - scene->m_mirrorPos);
        root->setPos(pos);
        rot[3] = rot[1];
        rot[1] = -rot[3];
        root->setRot(rot);
        scale[3] = scale[axisIdx];
        scale[axisIdx] = -scale[3];
        setScale3(root, scale);
        actor->vfunc12(stage, camRot, camPos);
        pos[axisIdx] = pos[3];
        root->setPos(pos);
        rot[1] = rot[3];
        root->setRot(rot);
        scale[axisIdx] = scale[3];
        setScale3(root, scale);
    } else {
        root->transform();
        pos[3] = pos[axisIdx];
        float *trans = root->m_mat[3];
        pos[axisIdx] -= 2.0f * (trans[axisIdx] - scene->m_mirrorPos);
        root->setPos(pos);
        scale[3] = scale[axisIdx];
        scale[axisIdx] = -scale[3];
        setScale3(root, scale);
        actor->vfunc12(stage, camRot, camPos);
        pos[axisIdx] = pos[3];
        root->setPos(pos);
        scale[axisIdx] = scale[3];
        setScale3(root, scale);
    }
}

extern "C" void func_0013BCB8(void) {
}

extern "C" void sceneDrawTenkyu(MagScene *, I3dDraw *);
extern "C" void sceneDrawFocus(MagScene *, I3dDraw *, int);

// Draws the scene: updates the views when the field of view changes, makes a
// render stage per light set, then sorts and draws the actors, the map, the
// life objects, the effects and the 2D layer.
void MagScene::render(I3dDraw *theDraw, sceGsDBuff *theDb, int theFrame)
{
    DogTexInfo *tex = &m_tex_info;
    if (tex->m_dirty) {
        tex->sendToDraw(theDraw);
    }

    DogCamera *cam = getCamera();
    if (m_drawnFov != cam->m_fov) {
        m_drawnFov = cam->m_fov;
        float halfH = tanf(cam->getViewAngle() * 0.5f) * -0.5f * m_view.m_dist;
        float halfW = halfH * 0.75f;
        m_shadow_view.m_minX = halfH;
        m_view.m_minX = halfH;
        m_shadow_view.m_minY = halfW;
        m_shadow_view.m_maxX = -halfH;
        m_view.m_maxX = -halfH;
        m_view.m_minY = halfW;
        m_shadow_view.m_maxY = -halfW;
        m_view.m_maxY = -halfW;
    }
#ifdef ROR_ENHANCE
    ror_enhance_view(&m_view.m_minX, &m_view.m_maxX, m_view.m_minY, m_view.m_maxY);
    ror_enhance_view(&m_shadow_view.m_minX, &m_shadow_view.m_maxX, m_shadow_view.m_minY, m_shadow_view.m_maxY);
#endif

    void *pParam = &m_view;
    I3dViewState *pViewStatus = i3dDrawBuildPerspectiveView(theDraw, pParam, cam->getViewMatrix());
    if (!pViewStatus) {
        ror_assert(D_002EDFD0, 0x8C9, "pViewStatus != __null");
    }

    I3dFogState *pFogStatus = 0;
    if (m_fogOn) {
        pFogStatus = i3dBuildFogState(theDraw, &m_fogBlock.m_cur);
        if (!pFogStatus) {
            ror_assert(D_002EDFD0, 0x8D1, "pFogStatus != __null");
        }
    }

    I3dRenderStage *renderstage[8];
    I3dLightState *lightstatus[8];
    for (int i = 0; i < 8; i++) {
        if (i == 1 || i == 2) {
            lightstatus[i] = ((const DogLightPool *)m_light_pool)->apply(theDraw, i, m_opt_ambient_extra, m_sepiaOn);
        } else {
            lightstatus[i] = ((const DogLightPool *)m_light_pool)->apply(theDraw, i, 1.0f, m_sepiaOn);
        }
        if (!lightstatus[i]) {
            ror_assert(D_002EDFD0, 0x8EA, "lightstatus[i] != __null");
        }
        renderstage[i] = i3dDrawCreateStage(theDraw, 500.0f);
        if (!renderstage[i]) {
            ror_assert(D_002EDFD0, 0x8EE, "renderstage[i] != __null");
        }
        i3dRenderStageSetLightState(renderstage[i], lightstatus[i]);
        i3dRenderStageSetViewState(renderstage[i], pViewStatus);
        if (pFogStatus) {
            i3dRenderStageSetFogState(renderstage[i], pFogStatus);
        }
        i3dRenderStageCloseStagePacket(
            renderstage[i],
            i3dPackGsRegWrite(
                i3dPackGsRegWrite(
                    i3dPackGsRegWrite(
                        i3dPackGsRegWrite(
                            i3dPackGsRegWrite(i3dRenderStageOpenStagePacket(renderstage[i]), 0x4A, 0),
                            0x42, 0),
                        0x47, 0x5001D),
                    0x3B, (unsigned long long)0x8000 << 24),
                0x49, 0));
    }

    int drawFlags = sceneGetDrawFlags(this);
    if (drawFlags & 0xFF00) {
        MagSceneSortItem sort[128];
        int numChild;
        int transparent = (drawFlags >> 9) & 1;
        int drawCount = sceneMakeActorList(this, &numChild, sort, 0x80, transparent);
        if (drawCount > 0) {
            if (numChild > 0) {
                sceneSortActorList(this, sort, drawCount, numChild);
            }
            sceneDrawActors(this, sort, drawCount, renderstage, 8, transparent);
        }
    }

    I3dLightState *pLightStatus = lightstatus[0];
    // One variable for every stage below: their asserts name it differently.
    I3dRenderStage *pStage = renderstage[0];
    if (drawFlags & 1) {
        sceneDrawStrips(this, pStage);
        sceneDrawTenkyu(this, theDraw);
        sceneDrawMaps(this, pStage);
        m_life_man.render(pStage, 0);
        m_life_man.render(pStage, 0x4000);
        if (m_renderFlags & 2) {
            pStage = i3dDrawCreateStage(theDraw, 800.0f);
            if (!pLightStatus) {
                ror_assert(D_002EDFD0, 0x9A3, "pLightStatus != __null");
            }
            i3dRenderStageSetLightState(pStage, pLightStatus);
            if (pFogStatus) {
                i3dRenderStageSetFogState(pStage, pFogStatus);
            }
            if (!pViewStatus) {
                ror_assert(D_002EDFD0, 0x9AC, "pViewStatus != __null");
            }
            i3dRenderStageSetViewState(pStage, pViewStatus);
            sceneDrawBlobShadows(this, pStage);
        }
        if (m_picActorNo >= 0) {
            sceneDrawActorPicture(this, theDraw, (int)theDb, theFrame);
        } else {
            sceneDrawShadows(this, theDraw, (int)theDb, theFrame);
        }
        effManRender((EffMan *)m_eff_man, theDraw);
    }

    s2dManDrawFilm((S2dMan *)m_s2d_man, theDraw, pLightStatus, pViewStatus);
    pStage = i3dDrawCreateStage(theDraw, 900.0f);
    if (!pStage) {
        ror_assert(D_002EDFD0, 0x9E2, "pRenderStage");
    } else {
        i3dRenderStageSetLightState(pStage, lightstatus[6]);
        i3dRenderStageSetViewState(pStage, pViewStatus);
        i3dRenderStageCloseStagePacket(pStage, i3dPackGsRegWrite(i3dRenderStageOpenStagePacket(pStage), 0x47, 0x5000D));
        m_life_man.render(pStage, 0x8000);
    }
    sceneDrawFocus(this, theDraw, theFrame);
    s2dManDrawSprites((S2dMan *)m_s2d_man, theDraw, pLightStatus, pViewStatus);
}
