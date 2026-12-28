#include "include_asm.h"
#include "unk/mnuBase.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogcamera.h"
#include "dog/dogtexinfo.h"
#include "sdk/stdlib.h"
#include "sdk/stddef.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "mag/magsystem.h"
#include "unk/0018BD94.h"
#include "spr/sprtexture.h"
#include "snd/rxmpeg.h"
#include "sdk/string.h"
#include "game/gamtrg.h"
#include "unk/00106658.h"
#include "unk/WrdSrv.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
#include "vtable.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
inline void *operator new(size_t, void *p) { return p; }

void vecRotateZ(UtlVector *theOut, const UtlVector *theIn, float theAngle);
float vecLength3(const float *v);
extern "C" void mnuBaseScreenToPlane(MnuBase *arg0, float *arg1, float *arg2);

int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" void mnuBaseDrawModelMatrix(MnuBase *, int, float (*)[4], int, int, int);
extern "C" void sceneSetFarClip(MagScene *, float);
extern "C" void gamPopCamera(GamMan *);
extern "C" void gamPushCamera(GamMan *);
extern "C" void gamHoldNoise(GamMan *, int);
extern "C" int mnuBaseHasTexture(MnuBase *, int);
extern "C" void mnuBaseFreeTexture(MnuBase *, int);
extern "C" void mnuBaseFreeAnim(MnuBase *, int);
extern "C" void mnuBaseFreeModel(MnuBase *, int);
extern "C" void mnuHeapJoin();

extern "C" void mnuBaseCtor(MnuBase *arg0)
{
    SET_VTABLE(arg0, 0x10C, _vt$7mnuBase);
    new (&arg0->m_fileReader) FileReader;
    arg0->m_type = 0;
    arg0->m_state = -1;
    arg0->m_drawState = -1;
    arg0->m_flags = 0;
    arg0->m_scene = 0;
    arg0->m_texInfo = 0;
    arg0->m_resSlots = 0;
    arg0->m_resNum = 0;
    arg0->m_resUsed = 0;
    arg0->m_readBuf = 0;
    arg0->m_rpkPath[0] = 0;
    arg0->m_models = 0;
    arg0->m_modelNum = 0;
    arg0->m_animSlots = 0;
    arg0->m_animSlotNum = 0;
    arg0->m_texSlots = 0;
    arg0->m_texSlotNum = 0;
}

extern "C" void dtor_7mnuBase(MnuBase *arg0, int arg1)
{
    SET_VTABLE(arg0, 0x10C, _vt$7mnuBase);
    term__7mnuBase(arg0);
    arg0->m_fileReader.~FileReader();
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void mnuBaseAllocSlots(MnuBase *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    char *temp_s0_2;
    int temp_s3;
    int temp_v1;
    int var_a1_2;
    int temp_s0;
    char *temp_v0_2;
    int var_a0;
    int temp_s6;
    char *temp_v0;
    temp_s6 = arg4 * sizeof(MnuAnimSlot);

    int var_a1;
    arg0->m_texInfo = (DogTexInfo *)arg1;
    temp_s3 = arg3 * sizeof(MnuModelSlot);
    mnuHeapJoin();
    register int sz2 PS2_REG("$2") = arg4 * sizeof(MnuAnimSlot) + arg5 * sizeof(MnuTexSlot);
    temp_s0 = arg2 * sizeof(MnuResSlot);
    temp_v0 = mnuHeapAlloc(sz2 + (temp_s0 + temp_s3));
    arg0->m_resNum = arg2;
    temp_s0_2 = temp_v0 + temp_s0;
    arg0->m_resSlots = reinterpret_cast<MnuResSlot *>(temp_v0);
    temp_v0_2 = temp_s0_2 + temp_s3;
    arg0->m_models = reinterpret_cast<MnuModelSlot *>(temp_s0_2);
    arg0->m_animSlots = reinterpret_cast<MnuAnimSlot *>(temp_v0_2);
    arg0->m_texSlots = reinterpret_cast<MnuTexSlot *>(temp_v0_2 + temp_s6);
    var_a1 = 0;
    if (arg2 > 0) {
        var_a0 = 0;
        do {
            var_a1 += 1;
            arg0->m_resSlots[var_a0].m_type = 0;
            arg0->m_resSlots[var_a0].m_name[0] = 0;
            arg0->m_resSlots[var_a0].m_buf = 0;
            arg0->m_resSlots[var_a0].m_size = 0;
            arg0->m_resSlots[var_a0].m_slotIdx = -1;
            ++var_a0;
        } while (var_a1 < arg0->m_resNum);
    }
    arg0->m_modelNum = arg3;
    memset(arg0->m_models, 0, temp_s3);
    arg0->m_animSlotNum = arg4;
    memset(arg0->m_animSlots, 0, temp_s6);
    arg0->m_texSlotNum = arg5;
    var_a1_2 = 0;
    if (arg5 > 0) {
        do {
            temp_v1 = var_a1_2 * sizeof(MnuTexSlot);
            var_a1_2 += 1;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_buf = 0;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_unk04 = 0;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_texId = -1;
            reinterpret_cast<MnuTexSlot *>(temp_v1 + reinterpret_cast<int>(arg0->m_texSlots))->m_texSlot = -1;
        } while (var_a1_2 < arg0->m_texSlotNum);
    }
    if (arg0->m_modelNum == 0) {
        arg0->m_models = 0;
    }
    if (arg0->m_animSlotNum == 0) {
        arg0->m_animSlots = 0;
    }
    if (arg0->m_texSlotNum == 0) {
        arg0->m_texSlots = 0;
    }
}

extern "C" void term__7mnuBase(MnuBase *arg0)
{
    MnuResSlot *temp_a0;

    if (arg0->m_models != 0) {
        for (int i = 0; i < arg0->m_modelNum; i++) {
            mnuBaseFreeModel(arg0, i);
        }
        arg0->m_models = 0;
        arg0->m_modelNum = 0;
    }
    if (arg0->m_animSlots != 0) {
        for (int i = 0; i < arg0->m_animSlotNum; i++) {
            mnuBaseFreeAnim(arg0, i);
        }
        arg0->m_animSlots = 0;
        arg0->m_animSlotNum = 0;
    }
    if (arg0->m_texSlots != 0) {
        for (int i = 0; i < arg0->m_texSlotNum; i++) {
            mnuBaseFreeTexture(arg0, i);
        }
        arg0->m_texSlots = 0;
        arg0->m_texSlotNum = 0;
    }
    temp_a0 = arg0->m_resSlots;
    if (temp_a0 != 0) {
        mnuHeapFree(reinterpret_cast<char *>(temp_a0));
        arg0->m_resSlots = 0;
    }
    arg0->m_resNum = 0;
    arg0->m_resUsed = 0;
    arg0->vfunc11();
    arg0->m_texInfo = 0;
    arg0->m_flags = 0;
    arg0->m_state = -1;
    arg0->m_drawState = -1;
}

extern "C" void mnuBaseSetCamera(MnuBase *arg0, float fparg0, float fparg1)
{
    MagScene *scene;
    DogCamera *cam;

    gamPushCamera(&g_gamMan);
    cam = reinterpret_cast<MagScene *>(arg0->m_scene)->getCamera();
    register float zero PS2_REG("$f0") = 0.0f;
    cam->m_dirty = 1;
    cam->m_pos.m_x = zero;
    cam->m_pos.m_y = zero;
    cam->m_pos.m_z = zero;
    cam->setRot(zero, zero, zero);
    cam->m_fov = fparg1;
    scene = reinterpret_cast<MagScene *>(arg0->m_scene);
    arg0->m_savedFov = scene->m_view.m_farClip;
    sceneSetFarClip(scene, fparg0);
}

// Name: Duet 2026-12.
void MnuBase::restoreCamera()
{
    sceneSetFarClip(reinterpret_cast<MagScene *>(m_scene), m_savedFov);
    gamPopCamera(&g_gamMan);
}

extern "C" void mnuBaseBeginDraw(MnuBase *arg0, I3dRenderStage *arg1)
{
    struct Mat64 { long long q[8]; };
    union {
        float m[4][4];
        struct {
            float m3[3][4];
            union {
                long long p[2];
                float f[4];
            } r3;
        } s;
    } mat;
    float temp_f2;
    unsigned long long *temp_v0_3;
    unsigned long long *temp_v0_4;
    unsigned long long *temp_v0_5;
    MagScene *scene;
    DogEntityEx *transform;
    MagViewParam *projection;

    scene = reinterpret_cast<MagScene *>(arg0->m_scene);
    transform = &scene->m_camera;
    transform->transform();
    *reinterpret_cast<Mat64 *>(arg0->m_camMat) = *reinterpret_cast<const Mat64 *>(transform->m_mat);
    projection = &reinterpret_cast<MagScene *>(arg0->m_scene)->m_view;
    temp_f2 = projection->m_farClip / projection->m_dist;
    arg0->m_projW = (projection->m_maxX - projection->m_minX) * temp_f2;
    arg0->m_projH = (projection->m_maxY - projection->m_minY) * temp_f2;
#ifdef ROR_ENHANCE
    if (ror_wide()) {
        arg0->m_projW = arg0->m_projW * 0.75f;
    }
#endif
    func_00237340(mat.m);
    long long a = reinterpret_cast<const Mat64 *>(arg0->m_camMat)->q[6];
    long long b = reinterpret_cast<const Mat64 *>(arg0->m_camMat)->q[7];
    mat.s.r3.p[0] = a;
    mat.s.r3.p[1] = b;
    float y = projection->m_farClip;
    mat.s.r3.f[2] += y;
    func_002377D0(arg0->m_camMat, mat.m, arg0->m_camMat);
    arg0->vfunc07((int)arg1);
    temp_v0_3 = func_00223298(arg1, 0.0f);
    arg0->m_pkt = temp_v0_3;
    temp_v0_4 = func_0021B5A0(temp_v0_3, arg1);
    arg0->m_pkt = temp_v0_4;
    temp_v0_5 = func_0021B550(temp_v0_4, 0x47, 0x5000D);
    arg0->m_pkt = temp_v0_5;
    arg0->m_pkt = func_0021E5A0(temp_v0_5, arg1, 1);
}

extern "C" void mnuBaseEndDraw(MnuBase *arg0, I3dRenderStage *arg1)
{
    func_002232F0(arg1, func_0021E688(arg0->m_pkt));
    arg0->m_pkt = 0;
    arg0->m_renderNode = 0;
}

extern "C" void mnuBase__vfunc_07(MnuBase *arg0, I3dRenderStage *arg1)
{
    int arr[64];
    struct {
        int unk00;
        int *unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
    } q;
    int count = 0;
    int i = 0;
    if (arg0->m_texSlotNum > 0) {
        int *dst = arr;
        do {
            if (mnuBaseHasTexture(arg0, i) != 0) {
                MnuTexSlot *p = (MnuTexSlot *)(i * sizeof(MnuTexSlot) + reinterpret_cast<int>(arg0->m_texSlots));
                *dst++ = p->m_texId;
                p->m_texSlot = count++;
            }
            i++;
        } while (i < arg0->m_texSlotNum);
    }
    q.unk08 = count;
    q.unk00 = 0;
    q.unk04 = arr;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    I3dRenderNode *v = func_00223558(arg1, (const Arg223558 *)&q);
    arg0->m_renderNode = v;
    func_00223228(arg1, v);
}

extern "C" void mnuBaseSetTexture(MnuBase *arg0, int arg1)
{
    arg0->m_pkt = func_0021B4F8(arg0->m_pkt, func_0021B260(arg0->m_renderNode, arg0->m_texSlots[arg1].m_texSlot));
}

extern "C" void mnuBaseDrawQuad(MnuBase *arg0, float x, float y, const MnuQuad *arg1)
{
    float mat[4][4];
    UtlVector vec;
    memset(&vec, 0, sizeof(vec));
    UtlVector scale = { 1.0f, 1.0f, 1.0f, 0.0f };
    UtlVector pos;
    UtlVector v1;
    UtlVector v2;

    func_00237340(mat);

    if (arg1->m_rot == 0.0f) {
        mat[3][0] = arg0->m_projW * (((x - arg1->m_x) + (arg1->m_w * 0.5f)) - 256.0f) / 512.0f;
        mat[3][1] = (arg0->m_projH * (((y - arg1->m_y) + (arg1->m_h * 0.5f)) - 224.0f)) / 448.0f;
        func_002377D0(mat, mat, arg0->m_camMat);
        vec.x = arg0->m_projW * arg1->m_w / 512.0f;
        vec.y = (arg0->m_projH * arg1->m_h) / 448.0f;
        vec.z = 1.0f;
        func_00237A78(mat, mat, &vec.x);
        arg0->m_pkt = func_0021E488(arg0->m_pkt, arg1->m_uv);
        arg0->m_pkt = func_0021E428(arg0->m_pkt, mat);
        arg0->m_pkt = func_0021E690(arg0->m_pkt, (const u_long128 *)mat[3], (const u_long128 *)arg1->m_color);
    } else {
        vec.x = arg1->m_w;
        vec.y = 0.0f;
        vecRotateZ(&vec, &vec, arg1->m_rot);
        v1.x = arg0->m_projW * vec.x / 512.0f;
        v1.y = (arg0->m_projH * vec.y) / 448.0f;

        vec.x = 0.0f;
        vec.y = arg1->m_h;
        vecRotateZ(&vec, &vec, arg1->m_rot);
        v2.x = arg0->m_projW * vec.x / 512.0f;
        v2.y = (arg0->m_projH * vec.y) / 448.0f;

        vec.x = arg1->m_w * 0.5f - arg1->m_x;
        vec.y = arg1->m_h * 0.5f - arg1->m_y;
        vecRotateZ(&vec, &vec, arg1->m_rot);

        pos.x = x + vec.x;
        pos.y = y + vec.y;
        mnuBaseScreenToPlane(arg0, &pos.x, &pos.x);

        func_00237848(mat, mat, arg1->m_rot);
        mat[3][0] = pos.x;
        mat[3][1] = pos.y;
        func_002377D0(mat, mat, arg0->m_camMat);

        vec.x = v1.x;
        vec.y = v1.y;
        scale.x = vecLength3(&vec.x);
        vec.x = v2.x;
        vec.y = v2.y;
        scale.y = vecLength3(&vec.x);
        func_00237A78(mat, mat, &scale.x);
        arg0->m_pkt = func_0021E488(arg0->m_pkt, arg1->m_uv);
        arg0->m_pkt = func_0021E428(arg0->m_pkt, mat);
        arg0->m_pkt = func_0021E690(arg0->m_pkt, (const u_long128 *)mat[3], (const u_long128 *)arg1->m_color);
    }
}

extern "C" void mnuBaseDrawModel(MnuBase *arg0, int arg1, const float *arg2, const float *arg3, const float *arg4, int arg5, int arg6, int arg7)
{
    union Mat {
        float m[4][4];
        struct {
            float m3[3][4];
            long long p[2];
        } s;
    } mat;
    func_00237340(mat.m);
    func_002378B0(mat.m, mat.m, arg3);
    func_00237A40(mat.m, mat.m, arg4);
    long long a = reinterpret_cast<const long long *>(arg2)[0];
    long long b = reinterpret_cast<const long long *>(arg2)[1];
    mat.s.p[0] = a;
    mat.s.p[1] = b;
    mnuBaseDrawModelMatrix(arg0, arg1, mat.m, arg5, arg6, arg7);
}

extern "C" void mnuBaseDrawModelMatrix(MnuBase *arg0, int arg1, float (*arg2)[4], int arg3, int arg4, int arg5)
{
    int temp_s1;
    int temp_s2;
    MnuAnimSlot *temp_s0;
    MnuModelSlot *temp_s3;

    temp_s3 = &arg0->m_models[arg3];
    if (arg4 == -1) {
        i3dCallLocked(reinterpret_cast<void *>(arg1), temp_s3->m_data, 0, arg2, 0);
        return;
    }
    temp_s2 = temp_s3->m_posture;
    temp_s0 = &arg0->m_animSlots[arg4];
    temp_s1 = temp_s0->m_buf;
    func_0022E960(reinterpret_cast<void *>(temp_s1), reinterpret_cast<tag_I3mPosture_s *>(temp_s2), 0x111, (func_0022E958(reinterpret_cast<void *>(temp_s1)) * (float)arg5) / (float)temp_s0->m_len);
    func_0022F7A0(reinterpret_cast<tag_I3mPosture_s *>(temp_s3->m_posture),
                   reinterpret_cast<void *>(temp_s3->m_localMat), reinterpret_cast<short *>(temp_s3->m_nodeTbl));
    func_0021A760(temp_s3->m_data, reinterpret_cast<const void *>(temp_s3->m_worldMat),
                  reinterpret_cast<const void *>(temp_s3->m_localMat));
    i3dCallLocked(reinterpret_cast<void *>(arg1), temp_s3->m_data, reinterpret_cast<void *>(temp_s3->m_worldMat), arg2, 0);
}

extern "C" void mnuBaseScreenToPlane(MnuBase *arg0, float *arg1, float *arg2)
{
    arg1[0] = arg0->m_projW * (arg2[0] - 256.0f) * 0.001953125f;
    arg1[1] = (arg0->m_projH * (arg2[1] - 224.0f)) / 448.0f;
}

extern "C" void mnuBaseHoldNoise(MnuBase *arg0)
{
    GamMan *manager = &g_gamMan;
    if (~manager->m_noiseSaved == 0) {
        arg0->m_flags = arg0->m_flags | 0x10;
        gamHoldNoise(manager, 0);
    }
}

extern "C" void mnuBasePutNoiseBack(MnuBase *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_flags;
    if (temp_v1 & 0x10) {
        arg0->m_flags = temp_v1 & ~0x10;
        gamHoldNoise(&g_gamMan, 1);
    }
}

extern "C" void openRpk__7mnuBase(MnuBase *arg0)
{
    FileReadReq *temp_s1;

    temp_s1 = &arg0->m_fileReq;
    arg0->m_readBuf = mnuHeapAlloc(0x1000);
    temp_s1->init();
    arg0->m_fileReq.m_name = arg0->m_rpkPath;
    arg0->m_fileReq.m_size = 0x1000;
    arg0->m_fileReq.m_buf = arg0->m_readBuf;
    arg0->m_fileReq.m_seekMode = 0;
    arg0->m_fileReq.m_offset = 0;
    arg0->m_fileReq.m_closeOnEnd = 0;
    arg0->m_fileReader.beginRead(temp_s1, 0);
    arg0->m_fileReq.m_buf = 0;
}

extern "C" void closeRpk__7mnuBase(MnuBase *arg0)
{
    if (arg0->m_readBuf != 0) {
        arg0->m_fileReq.m_seekMode = 0;
        arg0->m_fileReq.m_offset = 0;
        arg0->m_fileReq.m_size = 0;
        arg0->m_fileReq.m_buf = 0;
        arg0->m_fileReq.m_closeOnEnd = 1;
        arg0->m_fileReader.beginRead(&arg0->m_fileReq, 0);
        mnuHeapFree(static_cast<char *>(arg0->m_readBuf));
        arg0->m_readBuf = 0;
    }
}

// The loader queue, the model/texture slots and the menu heap. MnuMap::exec
// (unk/MnuPBook.cpp) only matches when these come from another file.
extern "C" void *memmove(void *, const void *, size_t);
struct PBookHeap;
extern PBookHeap *g_pbookHeap;

extern "C" void mnuBaseRequestFile(MnuBase *arg0, char *arg1, int arg2, int arg3)
{
    MnuResSlot *p;
    int i;
    int count;

    count = arg0->m_resUsed;
    if (count == arg0->m_resNum) {
        return;
    }
    p = arg0->m_resSlots;
    for (i = 0; i < count; i++) {
        if ((p->m_type & 0xF) == (arg2 & 0xF)) {
            if (p->m_slotIdx == arg3) {
                return;
            }
        }
        p++;
    }
    strcpy(p->m_name, arg1);
    p->m_type = arg2;
    p->m_slotIdx = arg3;
    arg0->m_resUsed = arg0->m_resUsed + 1;
}

extern "C" void mnuBaseClearRequest(MnuBase *, int);
extern "C" void mnuBaseStepLoading(MnuBase *arg0)
{
    MnuResSlot *slot;

    for (;;) {
        slot = arg0->m_resSlots;
        if (arg0->m_flags & 4) {
            if (fileReaderRun(&arg0->m_fileReader, 1) != 0) {
                return;
            }
            if (arg0->m_flags & 8) {
                mnuBaseClearRequest(arg0, 0);
                arg0->m_flags &= ~8;
            } else {
                switch (slot->m_type & 0xFU) {
                case 1: {
                    MnuModelSlot *model = &arg0->m_models[slot->m_slotIdx];
                    model->m_data = (char *)slot->m_buf;
                    func_0022B330((tag_I3rRoot_s *)model->m_data);
                    model->m_size = slot->m_size;
                    int n = func_0022B370((tag_I3rRoot_s *)model->m_data);
                    model->allocBuffers(n);
                    func_0021A5B0((tag_I3rRoot_s *)model->m_data, arg0->m_texInfo->m_tex_info, arg0->m_texInfo->m_num_tex);
                    func_0021A700((tag_I3rRoot_s *)model->m_data, (void *)model->m_localMat);
                    break;
                }
                case 2: {
                    MnuAnimSlot *anim = &arg0->m_animSlots[slot->m_slotIdx];
                    anim->m_buf = slot->m_buf;
                    func_0022B518((void *)anim->m_buf);
                    anim->m_len = (int)(func_0022E958((void *)anim->m_buf) * 30.0f);
                    break;
                }
                case 4: {
                    MnuTexSlot *tex = &arg0->m_texSlots[slot->m_slotIdx];
                    tex->m_texId = arg0->m_texInfo->loadTM2(slot->m_name, (void *)slot->m_buf, 0, -1);
                    tex->m_buf = slot->m_buf;
                    tex->m_unk04 = slot->m_size;
                    break;
                }
                }
            }
            slot->m_buf = 0;
            mnuBaseClearRequest(arg0, 0);
            memmove(arg0->m_resSlots, arg0->m_resSlots + 1, (arg0->m_resUsed - 1) * sizeof(MnuResSlot));
            arg0->m_resUsed--;
            arg0->m_flags &= ~4;
        }
        if (arg0->m_resUsed == 0) {
            return;
        }
        BedPfh pfh;
        slot = arg0->m_resSlots;
        pfh.setTop(arg0->m_readBuf);
        int idx = pfh.getIndex(slot->m_name);
        slot->m_size = pfh.getFileSize(idx);
        slot->m_buf = (int)mnuHeapAlloc(slot->m_size);
        arg0->m_fileReq.m_seekMode = 0;
        arg0->m_fileReq.m_offset = pfh.getFileOffset(idx);
        arg0->m_fileReq.m_size = slot->m_size;
        arg0->m_fileReq.m_buf = (void *)slot->m_buf;
        if (slot->m_type & 0x10) {
            arg0->m_fileReader.beginRead(&arg0->m_fileReq, 0);
            arg0->m_flags |= 4;
        } else {
            arg0->m_fileReader.beginRead(&arg0->m_fileReq, 1);
            arg0->m_flags |= 4;
            return;
        }
    }
}

extern "C" void mnuBaseCancelRequest(MnuBase *arg0, int arg1, int arg2)
{
    register MnuResSlot *p PS2_REG("$3");
    register int count PS2_REG("$4");
    int i;

    count = arg0->m_resUsed;
    if (count <= 0) {
        return;
    }
    p = arg0->m_resSlots;
    arg1 &= 0xF;
    i = 1;
    if ((p->m_type & 0xF) == arg1) {
        if (p->m_slotIdx == arg2) {
            arg0->m_flags |= 8;
            return;
        }
    }
    goto test;
    do {
        if ((p->m_type & 0xF) == arg1) {
            if (p->m_slotIdx == arg2) {
                mnuBaseClearRequest(arg0, i);
                p = &arg0->m_resSlots[i];
                memmove(p, p + 1, (arg0->m_resUsed - i) * 0x30 - 0x30);
                arg0->m_resUsed = arg0->m_resUsed - 1;
                return;
            }
        }
        i++;
    test:
        bool more = i < count;
        p++;
        if (!more) break;
    } while (true);
}

extern "C" void mnuBaseCancelAll(MnuBase *arg0)
{
    if (arg0->m_resUsed > 0) {
        arg0->m_resUsed = 1;
        arg0->m_flags = arg0->m_flags | 8;
    }
}

extern "C" void mnuBaseClearRequest(MnuBase *arg0, int arg1)
{
    MnuResSlot *temp_s0;
    int temp_v0;

    temp_s0 = &arg0->m_resSlots[arg1];
    temp_v0 = temp_s0->m_buf;
    if (temp_v0 != 0) {
        mnuHeapFree((char *)temp_v0);
        temp_s0->m_buf = 0;
    }
    temp_s0->m_size = 0;
    temp_s0->m_name[0] = 0;
    temp_s0->m_type = 0;
    temp_s0->m_slotIdx = -1;
}

extern "C" int mnuBaseReadFile(MnuBase *arg0, int arg1, int *arg2)
{
    if (arg0->m_readBuf == 0) {
        return 0;
    }
    if (arg0->m_flags & 4) {
        return 0;
    }

    BedPfh pfh;
    pfh.setTop(arg0->m_readBuf);
    int idx = pfh.getIndex((const char *)arg1);
    int size = pfh.getFileSize(idx);
    int result = (int)mnuHeapAlloc(size);
    arg0->m_fileReq.m_seekMode = 0;
    arg0->m_fileReq.m_offset = pfh.getFileOffset(idx);
    arg0->m_fileReq.m_size = size;
    arg0->m_fileReq.m_buf = (void *)result;
    arg0->m_fileReader.beginRead(&arg0->m_fileReq, 0);
    if (arg2 != 0) {
        *arg2 = size;
    }
    return result;
}

extern "C" void mnuBaseFree(int arg0, int arg1)
{
    if (arg1 != 0) {
        mnuHeapFree((char *)arg1);
    }
}

extern "C" void mnuBaseFreeModel(MnuBase *arg0, int arg1)
{
    MnuModelSlot *temp_s0;
    char *temp_v0;

    temp_s0 = (MnuModelSlot *)((arg1 << 5) + (int)arg0->m_models);
    temp_v0 = temp_s0->m_data;
    if (temp_v0 != 0) {
        mnuBaseFree((int)arg0, (int)temp_v0);
        mnuHeapFree((char *)temp_s0->m_posture);
        memset((void *)temp_s0, 0, 0x20);
    }
}

extern "C" void mnuBaseBindAnim(MnuBase *arg0, int arg1, int arg2)
{
    register int temp_a1 PS2_REG("$5");
    register int temp_a2 PS2_REG("$6");
    MnuAnimSlot *temp_s3;
    MnuModelSlot *temp_s1;
    int temp_v0;
    int temp_a0;
    int var_s2;

    var_s2 = 0;
    temp_a1 = arg1 << 5;
    temp_a2 = arg2 << 4;
    temp_s3 = (MnuAnimSlot *)((char *)arg0->m_animSlots + temp_a2);
    temp_s1 = (MnuModelSlot *)((char *)arg0->m_models + temp_a1);
    temp_v0 = func_0022B6F8((void *)temp_s3->m_buf);
    *(short *)temp_s1->m_nodeTbl = temp_v0;
    if (temp_v0 > 0) {
        do {
            short *out;
            temp_a0 = func_0022B3D8(temp_s1->m_data,
                                      func_0022B730((void *)temp_s3->m_buf, var_s2));
            out = (short *)(var_s2 * 2 + temp_s1->m_nodeTbl + 2);
            var_s2++;
            if (temp_a0 >= 0) {
                out[0] = temp_a0;
            } else {
                out[0] = -1;
            }
        } while (var_s2 < temp_v0);
    }
}

extern "C" int mnuBaseFindFreeModel(MnuBase *arg0, int arg1, int arg2)
{
    MnuResSlot *p;
    int i;
    int cap;
    int limit;

    cap = arg0->m_modelNum;
    limit = arg2 + 1;
    if (cap < limit) {
        limit = cap;
    }
    for (; arg1 < limit; arg1++) {
        if (arg0->m_models[arg1].m_data != 0) {
            continue;
        }
        i = 0;
        p = arg0->m_resSlots;
        for (; i < arg0->m_resUsed; i++) {
            if ((p->m_type & 0xF) == 1) {
                if (p->m_slotIdx == arg1) {
                    break;
                }
            }
            p++;
        }
        if (i == arg0->m_resUsed) {
            return arg1;
        }
    }
    return -1;
}

extern "C" int mnuBaseCopyModel(MnuBase *arg0, int arg1, int arg2)
{
    MnuModelSlot *src;
    MnuModelSlot *dst;

    if (arg0->m_models[arg2].m_data == 0) {
        return 0;
    }
    if (mnuBaseFindFreeModel(arg0, arg1, arg1) != arg1) {
        return 0;
    }
    src = &arg0->m_models[arg2];
    dst = &arg0->m_models[arg1];
    func_0022B350((tag_I3rRoot_s *)src->m_data);
    dst->m_data = (char *)mnuHeapAlloc(src->m_size);
    memcpy(dst->m_data, src->m_data, (unsigned int)src->m_size);
    func_0022B330((tag_I3rRoot_s *)dst->m_data);
    dst->m_size = src->m_size;
    int n = func_0022B370((tag_I3rRoot_s *)dst->m_data);
    dst->allocBuffers(n);

    func_0021A5B0((tag_I3rRoot_s *)dst->m_data, arg0->m_texInfo->m_tex_info, arg0->m_texInfo->m_num_tex);
    func_0021A700((tag_I3rRoot_s *)dst->m_data, (void *)dst->m_localMat);
    func_0022B330((tag_I3rRoot_s *)src->m_data);
    return 1;
}

extern "C" void mnuBaseFreeAnim(MnuBase *arg0, int arg1)
{
    MnuAnimSlot *temp_s0;
    int temp_v0;

    temp_s0 = (MnuAnimSlot *)((arg1 * 0x10) + (int)arg0->m_animSlots);
    temp_v0 = temp_s0->m_buf;
    if (temp_v0 != 0) {
        mnuBaseFree((int)arg0, temp_v0);
        memset((void *)temp_s0, 0, 0x10);
    }
}

extern "C" int mnuBaseFindFreeAnim(MnuBase *arg0, int arg1, int arg2)
{
    MnuResSlot *p;
    int i;
    int cap;
    int limit;

    cap = arg0->m_animSlotNum;
    limit = arg2 + 1;
    if (cap < limit) {
        limit = cap;
    }
    for (; arg1 < limit; arg1++) {
        if (arg0->m_animSlots[arg1].m_buf != 0) {
            continue;
        }
        i = 0;
        p = arg0->m_resSlots;
        for (; i < arg0->m_resUsed; i++) {
            if ((p->m_type & 0xF) == 2) {
                if (p->m_slotIdx == arg1) {
                    break;
                }
            }
            p++;
        }
        if (i == arg0->m_resUsed) {
            return arg1;
        }
    }
    return -1;
}

extern "C" void mnuBaseFreeTexture(MnuBase *arg0, int arg1)
{
    MnuTexSlot *temp_s0;

    if (mnuBaseHasTexture(arg0, arg1) != 0) {
        temp_s0 = &arg0->m_texSlots[arg1];
        arg0->m_texInfo->releaseTex(temp_s0->m_texId);
        mnuBaseFree((int)arg0, temp_s0->m_buf);
        temp_s0->m_buf = 0;
        temp_s0->m_unk04 = 0;
        temp_s0->m_texId = -1;
    }
}

extern "C" int mnuBaseHasTexture(MnuBase *arg0, int arg1)
{
    int var_a0;
    MnuTexSlot *temp_v1;

    temp_v1 = &arg0->m_texSlots[arg1];
    var_a0 = 0;
    if (temp_v1->m_buf != 0) {
        var_a0 = ~temp_v1->m_texId != 0;
    }
    return var_a0;
}

extern "C" int mnuBaseFindFreeTexture(MnuBase *arg0, int arg1, int arg2)
{
    register MnuBase *self PS2_REG("$17");
    register int limit PS2_REG("$18");
    register int i PS2_REG("$5");
    register int count PS2_REG("$6");
    MnuResSlot *p;
    int idx;

    idx = arg1;
    self = arg0;
    limit = arg2 + 1;
    if (self->m_texSlotNum < limit) {
        limit = self->m_texSlotNum;
    }
    while (idx < limit) {
        if (mnuBaseHasTexture(self, idx) == 0) {
            count = self->m_resUsed;
            i = 0;
            p = self->m_resSlots;
            while (i < count) {
                if ((p->m_type & 0xF) == 4) {
                    if (p->m_slotIdx == idx) {
                        break;
                    }
                }
                i++;
                p++;
            }
            if (i == self->m_resUsed) {
                return idx;
            }
        }
        idx++;
    }
    return -1;
}

struct PBookHeapEnt {
    char *top;
    unsigned int size;
    int flags;
    int unk;
};

struct PBookHeap {
    PBookHeapEnt entries[0x80];
    char data[0x100000];
};

void pbookHeapCreate()
{
    PBookHeap *temp_v0;

    temp_v0 = (PBookHeap *)((BedMemory *)&g_bedMemory)->alloc(sizeof(PBookHeap), -1);
    g_pbookHeap = temp_v0;
    memset(temp_v0, 0, sizeof(PBookHeap));
    g_pbookHeap->entries[0].top = g_pbookHeap->data;
    g_pbookHeap->entries[0].size = 0x100000;
    g_pbookHeap->entries[0].flags = 1;
}

void pbookHeapDestroy()
{
    if (g_pbookHeap != 0) {
        ((BedMemory *)&g_bedMemory)->free(g_pbookHeap);
        g_pbookHeap = 0;
    }
}

extern "C" char *mnuHeapAlloc(unsigned int size)
{
    PBookHeapEnt *p;
    PBookHeapEnt *best;
    unsigned int bestdiff;
    int i;

    size = (size + 0xF) >> 4 << 4;
    p = g_pbookHeap->entries;
    best = 0;
    bestdiff = -1;
    for (i = 0x7F; i >= 0; i--, p++) {
        if ((p->flags & 3) == 1 && p->size >= size && (best == 0 || p->size - size < bestdiff)) {
            bestdiff = p->size - size;
            best = p;
        }
    }
    if (best == 0) {
        return 0;
    }
    if (bestdiff != 0) {
        p = g_pbookHeap->entries;
        i = 0;
        if (((p->flags ^ 1) & 1) == 0) {
            do {
                i++;
                p++;
                if (i >= 0x80) {
                    break;
                }
            } while (((p->flags ^ 1) & 1) == 0);
        }
        if (i == 0x80) {
            return 0;
        }
        p->top = best->top;
        p->flags = 3;
        p->size = size;
        best->top += size;
        best->size -= size;
    } else {
        p = best;
        p->flags |= 2;
    }
    return p->top;
}

extern "C" void mnuHeapFree(char *arg0)
{
    PBookHeapEnt *p = g_pbookHeap->entries;
    for (int i = 0; i < 0x80; i++, p++) {
        if ((p->flags & 3) == 3 && p->top == arg0) {
            p->flags &= ~2;
            break;
        }
    }
}

extern "C" void mnuHeapJoin()
{
    PBookHeapEnt *p;
    PBookHeapEnt *q;
    int i;
    int j;

    i = 0;
    p = g_pbookHeap->entries;
    do {
        if ((p->flags & 3) == 1) {
            do {
                j = i + 1;
                q = p + 1;
                while (j < 0x80) {
                    if ((q->flags & 3) == 1) {
                        if ((unsigned int)p->top + p->size == (unsigned int)q->top) {
                            p->size += q->size;
                            q->flags = 0;
                            break;
                        }
                        if ((unsigned int)q->top + q->size == (unsigned int)p->top) {
                            p->top = q->top;
                            p->size += q->size;
                            q->flags = 0;
                            break;
                        }
                    }
                    j++;
                    q++;
                }
            } while (j < 0x80);
        }
        i++;
        p++;
    } while (i < 0x7F);
}

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7D20);
