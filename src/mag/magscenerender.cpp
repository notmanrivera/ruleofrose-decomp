#include "include_asm.h"
#include "sdk/math.h"
#include "mag/magscene.h"
#include "dog/dogcamera.h"
#include "mw/i3dbuild.h"
#include "unk/Eff0.h"
extern "C" void func_00139664(MagScene *, I3dDraw *, DogActor *, DogEntity *);
extern "C" void func_00139B4C(MagScene *, int, I3dDraw *, DogActor *, float (*)[4]);
extern "C" int func_0021A8E0(tag_I3rRoot_s *);
extern "C" void func_0013AB30(MagScene *, int, int, I3dDraw *, int, int, I3dViewState *);
extern "C" void func_0013B870(MagScene *, DogActor *, void *);
extern "C" void func_0013B20C(MagScene *, I3dRenderStage *);
float vecDist(const float *, const float *);
#include "dog/doglightpool.h"
extern "C" void func_002372D0(float *, const float *);
extern "C" void func_00237BA0(float (*)[4], const float *, const float *, const float *);
extern const float D_002EDFB0[4];
extern const float D_002EDFC0[4];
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
extern MagSceneQuad298C78 D_00298C40;
extern MagSceneQuad298C78 D_00298C78;
struct MagSceneSortItem {
    DogActor *m_unk00;
    int m_key;
    int m_unk08;
    int m_unk0C;
};
extern const char D_002EE000[];
extern const char D_002EE0B8[];
static inline bool isAliveModel2EE(const DogModel *m)
{
    if (m->m_i3r_root) {
        ((I3D_OK == I3rRoot__CheckIdString(m->m_i3r_root)) ? (void)0 : ror_assert(D_002EE000, 248, D_002EE0B8));
    }
    return m->m_i3r_root != 0;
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
extern "C" void func_00139540(MagScene *scene, int theN)
{
    scene->m_tex_info.releaseTex(theN);
}


extern "C" void func_00139568(MagScene *scene, const char *theTo, const char *theFrom)
{
    scene->m_tex_info.func_001173D4(theTo, theFrom);
}


extern "C" void func_00139590(I3dRenderStage *arg0, int arg1, int arg2)
{
    unsigned long long *p;

    p = func_0021B490(func_00223378(arg0), 1, 0x10, 0, 0x11000000, 0x50000001);
    p[0] = ((unsigned long long)0x10000000 << 0x20) | 0x8008;
    p[1] = 0xE;
    func_00223398(arg0, func_0021B490(p + 2, 8, 0x30, (arg2 & 1) ? (arg1 + 0x150) : (arg1 + 0x60), 0, 0x50000008));
}

extern "C" int func_0013963C(MagScene *scene)
{
    int mode = scene->m_sub_mode.m_mode;
    if (mode == 8) {
        return 0;
    }
    return (mode == 7) ? 0x200 : 0x101;
}

extern "C" void func_00139664(MagScene *scene, I3dDraw *arg1, DogActor *actor, DogEntity *arg3)
{
    I3dLightList light;
    float mat[4][4];
    float sp80[4];
    float sp90[4];
    float spA0[4];
    float tmpB0[4];
    float radius;

    func_0021AC80(&light);
    func_002372D0(light.m_ambient.m_color, D_002EDFB0);
    I3dRenderStage *renderStage = func_0021F7E0(arg1, 1000.0f);
    ((renderStage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0xAE, D_002EDFE8));

    unsigned long long *pkt = func_00223378(renderStage);
    pkt = func_0021B550(pkt, 0x4C, 0x40118ULL);
    pkt = func_0021B550(pkt, 0x4E, 0x3A000200ULL);
    pkt = func_0021B550(pkt, 0x18, 0ULL);
    pkt = func_0021B550(pkt, 0x47, 0x5000DULL);
    pkt = func_0021B550(pkt, 0x42, 0ULL);
    unsigned long long p0 = func_0021C940(0, 0, 0);
    unsigned long long p1 = func_0021C940(0x1000, 0x1000, 0);
    unsigned long long p2 = func_0021C8C8(0, 0, 0, 0x80, 1.0f);
    func_00223398(renderStage, func_0021C140(pkt, p0, p1, p2));

    func_0021A828(actor->m_i3r_root, sp90, &radius);
    float dist = radius * 4.0f;
    tmpB0[0] = 0.0f;
    tmpB0[1] = 0.0f;
    tmpB0[2] = -dist;
    tmpB0[3] = 1.0f;
    func_002372D0(spA0, tmpB0);
    func_00237408(sp80, sp90, spA0);
    func_00237BA0(mat, spA0, sp80, D_002EDFC0);

    float s = radius / dist;
    float f1 = s / sqrtf(1.0f - s * s);
    MagSceneQuad298C78 *q = &D_00298C40;
    float w = q->m_w;
    float a = f1 * w;
    float b = -f1 * w;
    q->m_y1 = a;
    q->m_y0 = a;
    q->m_x1 = b;
    q->m_x0 = b;

    func_00223240(renderStage, func_0021B148(arg1, &light));
    func_00223260(renderStage, func_00226C58(arg1, q, mat));
    actor->vfunc19((void *)renderStage, 1, arg3);
}

extern "C" void func_00139920(MagScene *scene, I3dDraw *arg1, I3dLightState *arg2, const float *arg3, const float *arg4)
{
    I3dRenderStage *renderStage = func_0021F7E0(arg1, 1000.0f);
    ((renderStage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x127, D_002EDFE8));
    unsigned long long *pkt = func_00223378(renderStage);
    pkt = func_0021B550(pkt, 0x4C, 0x200ULL);
    pkt = func_0021B550(pkt, 0x4E, 0x3A000200ULL);
    pkt = func_0021B550(pkt, 0x18, 0ULL);
    pkt = func_0021B550(pkt, 0x47, 0x30000ULL);
    pkt = func_0021B550(pkt, 0x42, 0ULL);
    unsigned long long p0 = func_0021C940(0, 0, 0);
    unsigned long long p1 = func_0021C940(0, 0, 0);
    unsigned long long p2 = func_0021C8C8(0, 0, 0, 0x80, 1.0f);
    func_00223398(renderStage, func_0021B550(func_0021C140(pkt, p0, p1, p2), 0x47, 0x70000ULL));
    func_00223240(renderStage, arg2);
    float mat[4][4];
    func_00237340(mat);
    func_00237848(mat, mat, arg4[2]);
    func_00237818(mat, mat, arg4[0]);
    func_00237830(mat, mat, arg4[1]);
    func_00237640(mat, mat, arg3);
    func_00237678(mat, mat);
    MagSceneQuad298C78 *q = &D_00298C78;
    float w = q->m_w;
    float half = 0.5f;
    float a = w * half;
    float b = w * -half;
    q->m_y1 = a;
    q->m_y0 = a;
    q->m_x1 = b;
    q->m_x0 = b;
    func_00223260(renderStage, func_00226C58(arg1, q, mat));
    func_0013B20C(scene, renderStage);
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EDFB0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EDFC0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EDFD0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EDFE8);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE000);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE020);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE040);

extern "C" void func_002373A8(void *, void *, void *);
extern "C" void func_00237468(float *, const float *);
extern "C" unsigned long long *func_0021C538(unsigned long long *thePacket, unsigned long long theVertex0,
                                             unsigned long long theVertex1, unsigned long long theColor);
extern "C" void *memset(void *, int, unsigned int);
extern const float D_002EE040[4];
extern MagSceneQuad298C78 D_00298CB0;
extern const float D_00298CF0[4];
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
extern "C" void func_00139B4C(MagScene *scene, int theCount, I3dDraw *theDraw, DogActor *actor, float (*theOut)[4])
{
    I3dLightList light;
    float mat[4][4];
    float dir[4];
    float target[4];
    float eye[4];
    float tmp[4];
    float center[4];
    float radius;

    ((theCount >= 0 && theCount < 10) ? (void)0 : ror_assert(D_002EDFD0, 0x1D2, D_002EE020));
    func_0021AC80(&light);
    func_002372E0(light.m_ambient.m_color, D_002EE040);
    I3dRenderStage *renderStage = func_0021F7E0(theDraw, (float)theCount * 10.0f + 700.0f);
    ((renderStage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x1F2, D_002EDFE8));

    unsigned long long *pkt = func_00223378(renderStage);
    pkt = func_0021B550(pkt, 0x4C, 0x40118ULL);
    pkt = func_0021B550(pkt, 0x18, 0ULL);
    pkt = func_0021B550(pkt, 0x47, 0x31001ULL);
    pkt = func_0021B550(pkt, 0x42, 0ULL);
    unsigned long long p0 = func_0021C940(0, 0, 0);
    unsigned long long p1 = func_0021C940(0x1000, 0x1000, 0);
    unsigned long long c = func_0021C8C8(0, 0, 0, 0, 1.0f);
    pkt = func_0021C140(pkt, p0, p1, c);
    pkt = func_0021B550(pkt, 0x4A, 1ULL);
    func_00223398(renderStage, pkt);

    pkt = func_002233E8(renderStage);
    pkt = func_0021B550(pkt, 0x4A, 0ULL);
    pkt = func_0021B550(pkt, 0x47, 0x31001ULL);
    p0 = func_0021C940(0, 0, 0);
    p1 = func_0021C940(0, 0xFF0, 0);
    c = func_0021C8C8(0, 0, 0, 0, 1.0f);
    pkt = func_0021C538(pkt, p0, p1, c);
    p0 = func_0021C940(0, 0xFF0, 0);
    p1 = func_0021C940(0xFF0, 0xFF0, 0);
    c = func_0021C8C8(0, 0, 0, 0, 1.0f);
    pkt = func_0021C538(pkt, p0, p1, c);
    p0 = func_0021C940(0xFF0, 0xFF0, 0);
    p1 = func_0021C940(0xFF0, 0, 0);
    c = func_0021C8C8(0, 0, 0, 0, 1.0f);
    pkt = func_0021C538(pkt, p0, p1, c);
    p0 = func_0021C940(0xFF0, 0, 0);
    p1 = func_0021C940(0, 0, 0);
    c = func_0021C8C8(0, 0, 0, 0, 1.0f);
    pkt = func_0021C538(pkt, p0, p1, c);
    func_00223408(renderStage, pkt);

    if (scene->m_shadow_type >= 0) {
        float dist;
        float fade = 1.0f;
        func_0021A828(actor->m_i3r_root, center, &radius);
        if (scene->m_shadow_type == 1) {
            func_00237468(dir, ((DogLightDirect *)scene->m_shadow_light)->m_dir);
            actor->transform();
            func_002373A8(tmp, actor->m_mat, center);
            func_00237408(target, tmp, &actor->m_offsetPos.m_x);
            target[3] = 1.0f;
            dist = radius * 10.0f;
            float ofs[4];
            func_00237360(ofs, dir, dist);
            func_00237408(eye, target, ofs);
        } else {
            int no;
            int count = actor->stepShadowCount();
            if (count >= 0 && count < 60) {
                if (count < 30) {
                    fade = (float)(30 - count) / 30.0f;
                    no = actor->m_shadow_light_old;
                } else {
                    fade = (float)(count - 30) / 30.0f;
                    no = actor->m_shadow_light;
                }
            } else {
                DogVector pos = actor->m_pos;
                int near = ((DogLightPool *)scene->m_light_pool)->getNearestPoint(actor->getLightID(), &pos.m_x);
                if (near < 0) return;
                int now = actor->m_shadow_light;
                if (near != now) {
                    no = now;
                    actor->m_shadow_light = near;
                    actor->m_shadow_light_old = no;
                    actor->m_shadow_count = 0;
                    if (count < 0) {
                        actor->m_shadow_count = 60;
                    }
                } else {
                    no = near;
                }
            }
            if (no < 0) return;
            const DogLightPoint *plight = ((DogLightPool *)scene->m_light_pool)->getPoint(no);
            ((plight) ? (void)0 : ror_assert(D_002EDFD0, 0x447, "plight"));
            func_002372D0(eye, plight->m_pos);
            actor->transform();
            func_002373A8(tmp, actor->m_mat, center);
            func_00237408(target, tmp, &actor->m_offsetPos.m_x);
            target[3] = 1.0f;
            func_00237408(dir, target, eye);
            dist = sqrtf(func_00237580(dir, dir));
            if (dist < radius * 3.0f) {
                float ofs[4];
                func_00237360(ofs, dir, radius * 3.0f / dist);
                func_00237408(eye, target, ofs);
                if (eye[1] > 0.0f) eye[1] = 0.0f;
                dist = radius * 3.0f;
            }
        }
        func_00237BA0(mat, eye, dir, D_00298CF0);
        float s = radius / dist;
        float t = s / sqrtf(1.0f - s * s);
        MagSceneQuad298C78 *q = &D_00298CB0;
        float w = q->m_w;
        ShadowMat proj;
        {
            ShadowMat projInit = {{ {1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {t, t, t + t, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f} }};
            proj = projInit;
        }
        q->m_x0 = q->m_x1 = -t * w;
        q->m_y0 = q->m_y1 = t * w;
        func_00223240(renderStage, func_0021B148(theDraw, &light));
        func_00223260(renderStage, func_00226C58(theDraw, q, mat));
        actor->vfunc20(renderStage);
        func_002377D0(theOut, proj.m_m, mat);
        if (scene->m_shadow_type == 1) {
            ShadowVec col = { 0.0f, 0.0f, 0.0f, scene->m_opt_shadow_blackness * scene->m_unk2A9CC };
            func_002372D0(scene->m_shadow_as_direct.m_dir, ((DogLightDirect *)scene->m_shadow_light)->m_dir);
            func_002372E0(scene->m_shadow_as_direct.m_color, &col.m_x);
        } else {
            ShadowVec col = { 0.0f, 0.0f, 0.0f, 1000000.0f / dist * scene->m_opt_shadow_blackness * fade * scene->m_unk2A9CC };
            func_002372D0(scene->m_shadow_as_spot.m_pos, eye);
            func_002372D0(scene->m_shadow_as_spot.m_dir, dir);
            func_002372E0(scene->m_shadow_as_spot.m_color, &col.m_x);
            if (t > 0.7f) t = 0.7f;
            scene->m_shadow_as_spot.m_angle[1] = t;
            float in = t - 0.1f;
            if (in < 0.0f) in = 0.0f;
            scene->m_shadow_as_spot.m_angle[0] = in;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE0B8);

extern "C" void func_0013A464(MagScene *scene, I3dDraw *arg1, int arg2, int arg3)
{
    if (scene->m_unk2A9C4 >= 0) {
        if (isAliveModel2EE(scene->getActor(scene->m_unk2A9C4))) {
            func_00139664(scene, arg1, scene->getActor(scene->m_unk2A9C4), 0);
            I3dRenderStage *renderstage = func_0021F7E0(arg1, 1000.0f);
            ((0 != renderstage) ? (void)0 : ror_assert(D_002EDFD0, 0x4BB, "__null != renderstage"));
            func_00139590(renderstage, arg2, arg3);
        }
    }
}

extern "C" float func_00133454(MagScene *, DogModelHit *, DogVector *, DogVector *, int);
extern "C" void *func_0021DB18(void *, const EffMat4 *, int, const EffVec4A8 *,
                               const EffVec4A8 *, const EffVec4A8 *, const unsigned char *);
extern I3dVector D_00298D00[4];
extern I3dVector D_00298D40[4];

static inline int nodeIndexForShadow(const DogModel *model, const char *p)
{
    ((model->m_i3r_root) ? (void)0 : ror_assert(D_002EE000, 0x131, "m_i3r_root"));
    ((p) ? (void)0 : ror_assert(D_002EE000, 0x131, "p"));
    return func_0022B3D8(model->m_i3r_root, p);
}

extern "C" void func_0013A57C(MagScene *scene, I3dRenderStage *stage)
{
    Arg223558 q = { 1.0f, &scene->m_common_tex[0], 1, 0, 0, 0 };
    I3dRenderNode *tex = func_00223558(stage, &q);
    func_00223228(stage, tex);
    unsigned long long *pkt = func_0021B550(func_00223298(stage, 0.0f), 0x42, 0x44ULL);
    pkt = func_0021B4F8(pkt, func_0021B260(tex, 0));
    int *flg = scene->m_unk29120;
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
                float dist = func_00133454(scene, &hit, &pos, &ray, -1);
                if (dist >= 0.0f) {
                    pos.m_y += dist;
                } else {
                    pos.m_y = 0.0f;
                }
                pos.m_y -= 1.0f;
                float radius = scene->getActor(i)->getClipRadius();
                float plus = radius * 0.5f;
                float minus = -radius * 0.5f;
                D_00298D00[3][0] = plus;
                D_00298D00[1][2] = plus;
                D_00298D00[1][0] = plus;
                D_00298D00[3][2] = minus;
                D_00298D00[0][2] = plus;
                D_00298D00[2][2] = minus;
                D_00298D00[2][0] = minus;
                D_00298D00[0][0] = minus;
                I3dMatrix mat;
                func_00237340(mat);
                func_00237640(mat, mat, &pos.m_x);
                pkt = (unsigned long long *)func_0021DB18(pkt, (const EffMat4 *)&mat, 4, (const EffVec4A8 *)D_00298D40,
                                                     0, (const EffVec4A8 *)D_00298D00, 0);
            }
        }
    }
    func_002232F0(stage, pkt);
}

extern "C" void func_0013A924(MagScene *scene, I3dDraw *arg1, int arg2, int arg3)
{
    int *flg = scene->m_unk29120;
    int count = 0;
    for (int i = 0; i < 128; i++, flg++) {
        if (isAliveModel2EE(scene->getActor(i))) {
            if (!scene->getActor(i)->isHide() && (*flg & 0x60) == 0x60) {
                if (scene->m_shadow_fade != 1.0f) {
                    float f = (scene->m_opt_shadow_offset - 1.0f) * scene->m_shadow_fade + 1.0f;
                    scene->m_shadow_view.m_unk1C = f;
                    scene->m_shadow_view.m_unk18 = f * 65530.0f;
                } else {
                    scene->m_shadow_view.m_unk1C = scene->m_opt_shadow_offset;
                    scene->m_shadow_view.m_unk18 = scene->m_opt_shadow_offset * 65530.0f;
                }
                I3dViewState *vs = func_00226C58(arg1, &scene->m_shadow_view, scene->getCamera()->getViewMatrix());
                ((vs != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x587, "vs != __null"));
                func_0013AB30(scene, i, count++, arg1, arg2, arg3, vs);
            }
        }
    }
}

extern "C" void func_0013AB30(MagScene *scene, int theChara, int theCount, I3dDraw *arg3, int arg4, int arg5, I3dViewState *arg6)
{
    ((theChara >= 0 && theChara < 128) ? (void)0 : ror_assert(D_002EDFD0, 0x592, "theChara >= 0 && theChara < 128"));
    ((theCount >= 0 && theCount < 10) ? (void)0 : ror_assert(D_002EDFD0, 0x593, D_002EE020));
    if (theChara >= 0) {
        func_00139B4C(scene, theCount, arg3, scene->getActor(theChara), (float (*)[4])&scene->m_fogBlock);
        I3dRenderStage *renderstage = func_0021F7E0(arg3, (float)theCount * 10.0f + 705.0f);
        ((renderstage != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x5A2, "renderstage != __null"));
        func_00139590(renderstage, arg4, arg5);
        func_00223240(renderstage, func_0021B148(arg3, (I3dLightList *)scene->m_shadow));
        func_00223260(renderstage, arg6);
        DogModel *m = &((MagSceneLayerView *)scene)->m_layers[0].m_model[1];
        for (int i = 3; i >= 0; i--, m = (DogModel *)((char *)m + sizeof(MagSceneLayerEntry))) {
            if (isAliveModel2EE(m)) {
                int r = func_0021A8E0(m->m_i3r_root);
                ((r == I3D_OK) ? (void)0 : ror_assert(D_002EDFD0, 0x5FA, "r == I3D_OK"));
                m->DogModel::vfunc13((void *)renderstage);
            }
        }
    }
}

#include "mag/magscenecamera.h"
extern "C" void *func_0021DD10(void *, I3dRenderStage *, const I3dMatrix *, int, const I3dVector *, const I3dVector *, const I3dVector *, const unsigned char *);
extern "C" unsigned long long *func_0021E1D8(unsigned long long *, I3dRenderStage *, const I3dMatrix *, int, const I3dVector, const I3dVector *, const unsigned char *);
extern "C" void func_00134698(MagScene *, int);
extern "C" int func_002230E8(I3dRenderStage *, const I3dMatrix, const I3dVector, const I3dVector, const I3dVector);
extern "C" int func_00222F88(I3dRenderStage *, const I3dVector, const I3dVector, const I3dVector);
extern "C" int func_00223050(I3dRenderStage *, const I3dMatrix, const I3dVector, float);
extern const float D_002EE190[4];
extern const char D_002EE1A0[];
extern const float D_002EE1C0[4];
extern float D_006646F0[][256][4];
extern "C" void func_0013AD24(MagScene *scene, I3dRenderStage *arg1)
{
    int i;
    int found = 0;
    for (i = 0; i < 0x2000; i++) {
        if (scene->m_strip[i].m_sub.m_unk0E != -1) {
            found = 1;
            break;
        }
    }
    if (found > 0) {
        float mat[4][4];
        func_00237340(mat);
        func_00223228(arg1, func_00223270(arg1));
        void *pkt = func_00223298(arg1, 0.0f);
        for (i = 0; i < 0x2000; i++) {
            switch (scene->m_strip[i].m_sub.m_unk0E) {
            case 0:
                ((scene->m_strip[i].m_sub.m_count > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x62A, "m_strip[i].m_count > 0"));
                pkt = func_0021DB18(pkt, (const EffMat4 *)&mat, scene->m_strip[i].m_sub.m_count, 0,
                                   (const EffVec4A8 *)scene->m_strip[i].m_unk00_i,
                                   (const EffVec4A8 *)scene->m_strip[i].m_sub.m_unk00, 0);
                break;
            case 1:
                ((scene->m_strip[i].m_sub.m_count > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x636, "m_strip[i].m_count > 0"));
                pkt = func_0021DD10(pkt, arg1, &mat, scene->m_strip[i].m_sub.m_count, 0, (const I3dVector *)scene->m_strip[i].m_unk00_i, (const I3dVector *)scene->m_strip[i].m_sub.m_unk00, 0);
                break;
            case 2:
                ((scene->m_strip[i].m_sub.m_count > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x642, "m_strip[i].m_count > 0"));
                pkt = func_0021E1D8((unsigned long long *)pkt, arg1, &mat, scene->m_strip[i].m_sub.m_count, &scene->m_strip[i].m_unk00, (const I3dVector *)scene->m_strip[i].m_sub.m_unk00, 0);
                break;
            }
            if (scene->m_strip[i].m_sub.m_unk08 > 0) {
                if (--scene->m_strip[i].m_sub.m_unk08 <= 0) {
                    func_00134698(scene, i);
                }
            }
        }
        func_002232F0(arg1, (unsigned long long *)pkt);
        for (i = 0; i < 0x2000; i++) {
            switch (scene->m_strip[i].m_sub.m_unk0E) {
            case 3:
                func_002230E8(arg1, (const float (*)[4])scene->m_strip[i].m_sub.m_unk04, D_002EE190, (const float *)scene->m_strip[i].m_sub.m_unk00, &scene->m_strip[i].m_unk00);
                break;
            case 4: {
                float (*v)[4] = (float (*)[4])scene->m_strip[i].m_sub.m_unk00;
                func_00222F88(arg1, v[0], v[1], &scene->m_strip[i].m_unk00);
                break;
            }
            case 5:
                func_00223050(arg1, (const float (*)[4])scene->m_strip[i].m_sub.m_unk04, D_002EE190, scene->m_strip[i].m_unk00);
                break;
            }
        }
    }
    if (scene->m_unk022B4_i != 0) {
        func_00223228(arg1, func_00223270(arg1));
        void *pkt = func_00223298(arg1, 0.0f);
        for (i = 0; i < 4; i++) {
            MagSceneMapModels *e = scene->getMap(i);
            if (e->m_unk4F0 >= 0 && e->m_unk4F4 != 0) {
                for (int k = 0; k < e->m_path_num; k++) {
                    ((e->m_path[k] != 0) ? (void)0 : ror_assert(D_002EDFD0, 0x694, D_002EE1A0));
                    if (e->m_path[k]->m_pos_num >= 2) {
                        if (scene->m_unk022B4_i == 1) {
                            for (int j = 0; j < e->m_path[k]->m_pos_num; j++) {
                                D_006646F0[k][j][0] = (e->m_path[k]->m_pos + j)->m_x;
                                D_006646F0[k][j][1] = (e->m_path[k]->m_pos + j)->m_y;
                                D_006646F0[k][j][2] = (e->m_path[k]->m_pos + j)->m_z;
                                D_006646F0[k][j][3] = 1.0f;
                            }
                        }
                        pkt = func_0021E1D8((unsigned long long *)pkt, arg1, 0, e->m_path[k]->m_pos_num, D_002EE1C0, D_006646F0[k], 0);
                    }
                }
            }
        }
        func_002232F0(arg1, (unsigned long long *)pkt);
        if (scene->m_unk022B4_i == 1) {
            scene->m_unk022B4_i = 2;
        }
    }
}

extern "C" void func_0013B20C(MagScene *scene, I3dRenderStage *arg1)
{
    MagSceneLayerEntry *p = ((MagSceneLayerView *)scene)->m_layers;
    for (int i = 0; i < 4; i++, p++) {
        if (isAliveModel2EE(&p->m_model[0])) {
            p->m_model[0].DogModel::vfunc12(arg1, 0, 0);
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE190);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE1A0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE1C0);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE1D0);

static inline bool isOpaque(int trans)
{
    return trans == 0;
}
static inline bool isClear(int trans)
{
    return trans != 0;
}
extern "C" int func_0013B2AC(MagScene *scene, int *theNumChild, MagSceneSortItem *theArray, int theMax, int theTransparent)
{
    ((theArray) ? (void)0 : ror_assert(D_002EDFD0, 0x6E6, D_002EE1D0));
    ((128 <= theMax) ? (void)0 : ror_assert(D_002EDFD0, 0x6E7, "128 <= theMax"));
    int count = 0;
    int trans = (theTransparent != 0);
    int childCount = 0;
    int i = 0;
    int *flg = scene->m_unk29120;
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
                        theArray[count].m_unk0C = (unsigned int)((char *)parent - (char *)scene->m_actor) / sizeof(DogActor);
                    } else {
                        theArray[count].m_unk0C = -1;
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
                    theArray[count].m_unk00 = actor;
                    theArray[count].m_unk08 = i;
                    count++;
                }
            }
        }
    }
    *theNumChild = childCount;
    return count;
}

extern "C" void func_0013B580(MagScene *scene, MagSceneSortItem *theArray, int theMax)
{
    ((theArray) ? (void)0 : ror_assert(D_002EDFD0, 0x738, D_002EE1D0));
    ((128 >= theMax) ? (void)0 : ror_assert(D_002EDFD0, 0x739, "128 >= theMax"));
    for (int i = 0; i < theMax - 1; i++) {
        for (int j = theMax - 1; j > i; j--) {
            if (theArray[j].m_key < theArray[j - 1].m_key) {
                u_long128 tmp = *(u_long128 *)&theArray[j];
                *(u_long128 *)&theArray[j] = *(u_long128 *)&theArray[j - 1];
                *(u_long128 *)&theArray[j - 1] = tmp;
            }
        }
    }
}

extern "C" void func_0013B650(MagScene *scene, MagSceneSortItem *theArray, int theMaxArray, I3dRenderStage **theRenderStage, int theMaxStage, int arg5)
{
    ((theArray) ? (void)0 : ror_assert(D_002EDFD0, 0x75E, D_002EE1D0));
    ((theMaxArray > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x75F, "theMaxArray > 0"));
    ((theRenderStage) ? (void)0 : ror_assert(D_002EDFD0, 0x760, "theRenderStage"));
    ((theMaxStage > 0) ? (void)0 : ror_assert(D_002EDFD0, 0x761, "theMaxStage > 0"));

    int lightsetno;
    DogActor *pactor;
    if (arg5 == 0 && scene->m_unk85494 != 0) {
        for (int i = 0; i < theMaxArray; i++) {
            pactor = theArray[i].m_unk00;
            ((pactor) ? (void)0 : ror_assert(D_002EDFD0, 0x770, "pactor"));
            lightsetno = pactor->getLightID();
            ((lightsetno < theMaxStage) ? (void)0 : ror_assert(D_002EDFD0, 0x773, "lightsetno < theMaxStage"));
            func_0013B870(scene, pactor, theRenderStage[lightsetno]);
        }
    }
    if (theMaxArray <= 0) return;
    MagSceneSortItem *p = theArray;
    int i = theMaxArray;
    do {
        pactor = p->m_unk00;
        ((pactor) ? (void)0 : ror_assert(D_002EDFD0, 0x781, "pactor"));
        lightsetno = pactor->getLightID();
        ((lightsetno < theMaxStage) ? (void)0 : ror_assert(D_002EDFD0, 0x785, "lightsetno < theMaxStage"));
        pactor->vfunc12(theRenderStage[lightsetno], &scene->m_camera.m_rot, &scene->m_camera.m_pos);
        p++;
    } while (--i != 0);
}

// NON_MATCHING: 8/274 differ, 7 edits
#ifdef NON_MATCHING
struct MagSceneReflectionAxes {
    int axis[4];
};
extern const MagSceneReflectionAxes D_002EE258;

extern "C" void func_0013B870(MagScene *arg0, DogActor *arg1, void *arg2)
{
    register MagScene *scene PS2_REG("$20") = arg0;
    register DogActor *actor PS2_REG("$22") = arg1;
    register int mode PS2_REG("$3") = scene->m_unk85494;
    register const MagSceneReflectionAxes *axes PS2_REG("$8") = &D_002EE258;
    const MagSceneReflectionAxes tbl = *axes;
    float pos[4];
    float rot[4];
    float scale[4];
    float *pPos = pos;

    register float x PS2_REG("$f0") = actor->m_pos.m_x;
    register const int *entry PS2_REG("$3") = &tbl.axis[mode];
    register float y PS2_REG("$f1") = actor->m_pos.m_y;
    register float z PS2_REG("$f2") = actor->m_pos.m_z;
    int ax;
    {
        register int axisValue PS2_REG("$3") = *entry;
        ax = axisValue;
    }
    pPos[0] = x;
    pos[1] = y;
    pos[2] = z;
    DogEntityEx *camera = &scene->m_camera;
    camera->transform();
    float *camTranslation = scene->m_camera.m_mat[3];

    float *axisPos = pPos + ax;
    if (!(*axisPos > scene->m_unk85498
              ? camTranslation[ax] < scene->m_unk85498
              : camTranslation[ax] > scene->m_unk85498)) {
        DogEntityEx *root = actor;
        while (root->getParent() != 0) {
            root = root->getParent();
        }

        float *pScale = scale;
        int currentMode = scene->m_unk85494;
        DogVector *camPos = &scene->m_camera.m_pos;
        DogVector *camRot = &scene->m_camera.m_rot;
        pPos[0] = root->m_pos.m_x;
        pos[1] = root->m_pos.m_y;
        pos[2] = root->m_pos.m_z;
        rot[0] = root->m_rot.m_x;
        rot[1] = root->m_rot.m_y;
        rot[2] = root->m_rot.m_z;
        pScale[0] = root->m_scale.m_x;
        scale[1] = root->m_scale.m_y;
        scale[2] = root->m_scale.m_z;

        if (currentMode != 2) {
            float *axisPos = pPos + ax;
            float *axisScale = pScale + ax;
            float distance = *axisPos - scene->m_unk85498;
            pos[3] = *axisPos;
            *axisPos -= 2.0f * distance;
            root->m_pos.m_x = pPos[0];
            root->m_pos.m_y = pos[1];
            root->m_pos.m_z = pos[2];
            root->m_dirty = 1;

            register float rotation PS2_REG("$f0") = rot[1];
            rot[3] = rotation;
            rot[1] = -rotation;
            rotation = rot[0];
            root->m_rot.m_x = rotation;
            root->m_rot.m_y = rot[1];
            root->m_rot.m_z = rot[2];
            root->normalizeRot();
            root->m_dirty = 1;

            float tmpScale = *axisScale;
            scale[3] = tmpScale;
            *axisScale = -tmpScale;
            root->m_scale.m_x = pScale[0];
            root->m_scale.m_y = scale[1];
            root->m_scale.m_z = scale[2];
            root->m_dirty = 1;

            actor->vfunc12(arg2, camRot, camPos);

            *axisPos = pos[3];
            root->m_pos.m_x = pPos[0];
            root->m_pos.m_y = pos[1];
            root->m_pos.m_z = pos[2];
            root->m_dirty = 1;

            rotation = rot[3];
            rot[1] = rotation;
            rotation = rot[0];
            root->m_rot.m_x = rotation;
            root->m_rot.m_y = rot[1];
            root->m_rot.m_z = rot[2];
            root->normalizeRot();
            root->m_dirty = 1;

            *axisScale = scale[3];
            root->m_scale.m_x = pScale[0];
            root->m_scale.m_y = scale[1];
            root->m_scale.m_z = scale[2];
            root->m_dirty = 1;
        } else {
            float *axisPos = pPos + ax;
            float *axisScale = pScale + ax;
            root->transform();
            float saved = *axisPos;
            float plane = scene->m_unk85498;
            pos[3] = saved;
            float *translation = root->m_mat[3];
            float distance = translation[ax] - plane;
            *axisPos -= 2.0f * distance;
            root->m_pos.m_x = pPos[0];
            root->m_pos.m_y = pos[1];
            root->m_pos.m_z = pos[2];
            root->m_dirty = 1;

            float tmpScale = *axisScale;
            scale[3] = tmpScale;
            *axisScale = -tmpScale;
            root->m_scale.m_x = pScale[0];
            root->m_scale.m_y = scale[1];
            root->m_scale.m_z = scale[2];
            root->m_dirty = 1;

            actor->vfunc12(arg2, camRot, camPos);

            *axisPos = pos[3];
            root->m_pos.m_x = pPos[0];
            root->m_pos.m_y = pos[1];
            float posZ = pos[2];
            root->m_dirty = 1;
            root->m_pos.m_z = posZ;

            *axisScale = scale[3];
            root->m_scale.m_x = pScale[0];
            root->m_scale.m_y = scale[1];
            float scaleZ = scale[2];
            root->m_dirty = 1;
            root->m_scale.m_z = scaleZ;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscenerender", func_0013B870);
#endif

extern "C" void func_0013BCB8(void) {
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenerender", D_002EE258);

// NON_MATCHING: 75/375 differ, 75 edits
#ifdef NON_MATCHING
struct EffMan;
struct S2dMan;
struct MagSceneSortItem;
extern "C" I3dLightState *apply__C12DogLightPoolPvifi(const void *, void *, int, float, int);
extern "C" int func_0013B2AC(MagScene *, int *, MagSceneSortItem *, int, int);
extern "C" void func_0013B650(MagScene *, MagSceneSortItem *, int, I3dRenderStage **, int, int);
extern "C" void func_0013AD24(MagScene *, I3dRenderStage *);
extern "C" void func_001406B8(MagScene *, I3dDraw *);
extern "C" void func_00140E88(MagScene *, I3dDraw *, int);
#include "unk/EffMan.h"
#include "unk/S2dMan.h"

void MagScene::func_0013BCC0(I3dDraw *theDraw, sceGsDBuff *theDb, int theFrame)
{
    MagScene *v = this;
    DogTexInfo *tex = &m_tex_info;
    if (tex->m_dirty) {
        tex->func_0011756C(theDraw);
    }

    DogCamera *cam = getCamera();
    if (m_unk2AA80 != cam->m_fov) {
        m_unk2AA80 = cam->m_fov;
        float h = tanf(cam->func_0010FAC0() * 0.5f) * -0.5f * m_view.m_dist;
        float w = h * 0.75f;
        m_shadow_view.m_minX = h;
        m_view.m_minX = h;
        m_shadow_view.m_minY = w;
        m_shadow_view.m_maxX = -h;
        m_view.m_maxX = -h;
        m_view.m_minY = w;
        m_shadow_view.m_maxY = -w;
        m_view.m_maxY = -w;
    }

    void *pParam = &m_view;
    I3dViewState *pViewStatus = func_00226C58(theDraw, pParam, cam->getViewMatrix());
    if (!pViewStatus) {
        ror_assert(D_002EDFD0, 0x8C9, "pViewStatus != __null");
    }

    I3dFogState *pFogStatus = 0;
    if (m_unk2AA84) {
        pFogStatus = func_0021A158(theDraw, &v->m_fogBlock.m_cur);
        if (!pFogStatus) {
            ror_assert(D_002EDFD0, 0x8D1, "pFogStatus != __null");
        }
    }

    I3dRenderStage *renderstage[8];
    I3dLightState *lightstatus[8];
    for (int i = 0; i < 8; i++) {
        if (i == 1 || i == 2) {
            lightstatus[i] = apply__C12DogLightPoolPvifi(m_light_pool, theDraw, i, m_opt_ambient_extra, m_unk022CC);
        } else {
            lightstatus[i] = apply__C12DogLightPoolPvifi(m_light_pool, theDraw, i, 1.0f, m_unk022CC);
        }
        if (!lightstatus[i]) {
            ror_assert(D_002EDFD0, 0x8EA, "lightstatus[i] != __null");
        }
        renderstage[i] = func_0021F7E0(theDraw, 500.0f);
        if (!renderstage[i]) {
            ror_assert(D_002EDFD0, 0x8EE, "renderstage[i] != __null");
        }
        func_00223240(renderstage[i], lightstatus[i]);
        func_00223260(renderstage[i], pViewStatus);
        if (pFogStatus) {
            func_00223250(renderstage[i], pFogStatus);
        }
        func_00223398(
            renderstage[i],
            func_0021B550(
                func_0021B550(
                    func_0021B550(
                        func_0021B550(
                            func_0021B550(func_00223378(renderstage[i]), 0x4A, 0),
                            0x42, 0),
                        0x47, 0x5001D),
                    0x3B, (unsigned long long)0x8000 << 24),
                0x49, 0));
    }

    int res = func_0013963C(this);
    if (res & 0xFF00) {
        MagSceneSortItem sort[128];
        int numChild;
        int transparent = (res >> 9) & 1;
        int n = func_0013B2AC(this, &numChild, sort, 0x80, transparent);
        if (n > 0) {
            if (numChild > 0) {
                func_0013B580(this, sort, n);
            }
            func_0013B650(this, sort, n, renderstage, 8, transparent);
        }
    }

    I3dLightState *pLightStatus = lightstatus[0];
    I3dRenderStage *pStage0 = renderstage[0];
    if (res & 1) {
        func_0013AD24(this, pStage0);
        func_001406B8(this, theDraw);
        func_0013B20C(this, pStage0);
        m_life_man.render(pStage0, 0);
        m_life_man.render(pStage0, 0x4000);
        if (v->m_unk2A9C8 & 2) {
            I3dRenderStage *pStage = func_0021F7E0(theDraw, 800.0f);
            if (!pLightStatus) {
                ror_assert(D_002EDFD0, 0x9A3, "pLightStatus != __null");
            }
            func_00223240(pStage, pLightStatus);
            if (pFogStatus) {
                func_00223250(pStage, pFogStatus);
            }
            if (!pViewStatus) {
                ror_assert(D_002EDFD0, 0x9AC, "pViewStatus != __null");
            }
            func_00223260(pStage, pViewStatus);
            func_0013A57C(this, pStage);
        }
        if (m_unk2A9C4 >= 0) {
            func_0013A464(this, theDraw, (int)theDb, theFrame);
        } else {
            func_0013A924(this, theDraw, (int)theDb, theFrame);
        }
        func_00177830((EffMan *)m_eff_man, theDraw);
    }

    func_0019241C((S2dMan *)m_s2d_man, theDraw, pLightStatus, pViewStatus);
    I3dRenderStage *pRenderStage = func_0021F7E0(theDraw, 900.0f);
    if (!pRenderStage) {
        ror_assert(D_002EDFD0, 0x9E2, "pRenderStage");
    } else {
        func_00223240(pRenderStage, lightstatus[6]);
        func_00223260(pRenderStage, pViewStatus);
        func_00223398(pRenderStage, func_0021B550(func_00223378(pRenderStage), 0x47, 0x5000D));
        m_life_man.render(pRenderStage, 0x8000);
    }
    func_00140E88(this, theDraw, theFrame);
    func_001924E0((S2dMan *)m_s2d_man, theDraw, pLightStatus, pViewStatus);
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscenerender", func_0013BCC0__8MagSceneP7I3dDrawP10sceGsDBuffi);
#endif
