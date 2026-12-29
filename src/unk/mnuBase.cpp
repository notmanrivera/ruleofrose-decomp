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
inline void *operator new(size_t, void *mem) { return mem; }

void vecRotateZ(UtlVector *theOut, const UtlVector *theIn, float theAngle);
float vecLength3(const float *v);
extern "C" void mnuBaseScreenToPlane(MnuBase *self, float *outPlane, float *screen);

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

extern "C" void mnuBaseCtor(MnuBase *self)
{
    SET_VTABLE(self, 0x10C, _vt$7mnuBase);
    new (&self->m_fileReader) FileReader;
    self->m_type = 0;
    self->m_state = -1;
    self->m_drawState = -1;
    self->m_flags = 0;
    self->m_scene = 0;
    self->m_texInfo = 0;
    self->m_resSlots = 0;
    self->m_resNum = 0;
    self->m_resUsed = 0;
    self->m_readBuf = 0;
    self->m_rpkPath[0] = 0;
    self->m_models = 0;
    self->m_modelNum = 0;
    self->m_animSlots = 0;
    self->m_animSlotNum = 0;
    self->m_texSlots = 0;
    self->m_texSlotNum = 0;
}

extern "C" void dtor_7mnuBase(MnuBase *self, int flags)
{
    SET_VTABLE(self, 0x10C, _vt$7mnuBase);
    term__7mnuBase(self);
    self->m_fileReader.~FileReader();
    if (flags & 1) {
        return operator delete(self);
    }
}

extern "C" void mnuBaseAllocSlots(MnuBase *self, int texInfo, int resCount, int modelCount, int animCount, int texCount)
{
    char *modelBase;
    int modelBytes;
    int texOff;
    int texIdx;
    int resBytes;
    char *tailBase;
    int slotIdx;
    int animBytes;
    char *resBase;
    animBytes = animCount * sizeof(MnuAnimSlot);

    int resIdx;
    self->m_texInfo = (DogTexInfo *)texInfo;
    modelBytes = modelCount * sizeof(MnuModelSlot);
    mnuHeapJoin();
    register int tailBytes PS2_REG("$2") = animCount * sizeof(MnuAnimSlot) + texCount * sizeof(MnuTexSlot);
    resBytes = resCount * sizeof(MnuResSlot);
    resBase = mnuHeapAlloc(tailBytes + (resBytes + modelBytes));
    self->m_resNum = resCount;
    modelBase = resBase + resBytes;
    self->m_resSlots = reinterpret_cast<MnuResSlot *>(resBase);
    tailBase = modelBase + modelBytes;
    self->m_models = reinterpret_cast<MnuModelSlot *>(modelBase);
    self->m_animSlots = reinterpret_cast<MnuAnimSlot *>(tailBase);
    self->m_texSlots = reinterpret_cast<MnuTexSlot *>(tailBase + animBytes);
    resIdx = 0;
    if (resCount > 0) {
        slotIdx = 0;
        do {
            resIdx += 1;
            self->m_resSlots[slotIdx].m_type = 0;
            self->m_resSlots[slotIdx].m_name[0] = 0;
            self->m_resSlots[slotIdx].m_buf = 0;
            self->m_resSlots[slotIdx].m_size = 0;
            self->m_resSlots[slotIdx].m_slotIdx = -1;
            ++slotIdx;
        } while (resIdx < self->m_resNum);
    }
    self->m_modelNum = modelCount;
    memset(self->m_models, 0, modelBytes);
    self->m_animSlotNum = animCount;
    memset(self->m_animSlots, 0, animBytes);
    self->m_texSlotNum = texCount;
    texIdx = 0;
    if (texCount > 0) {
        do {
            texOff = texIdx * sizeof(MnuTexSlot);
            texIdx += 1;
            reinterpret_cast<MnuTexSlot *>(texOff + reinterpret_cast<int>(self->m_texSlots))->m_buf = 0;
            reinterpret_cast<MnuTexSlot *>(texOff + reinterpret_cast<int>(self->m_texSlots))->m_unk04 = 0;
            reinterpret_cast<MnuTexSlot *>(texOff + reinterpret_cast<int>(self->m_texSlots))->m_texId = -1;
            reinterpret_cast<MnuTexSlot *>(texOff + reinterpret_cast<int>(self->m_texSlots))->m_texSlot = -1;
        } while (texIdx < self->m_texSlotNum);
    }
    if (self->m_modelNum == 0) {
        self->m_models = 0;
    }
    if (self->m_animSlotNum == 0) {
        self->m_animSlots = 0;
    }
    if (self->m_texSlotNum == 0) {
        self->m_texSlots = 0;
    }
}

extern "C" void term__7mnuBase(MnuBase *self)
{
    MnuResSlot *resSlots;

    if (self->m_models != 0) {
        for (int i = 0; i < self->m_modelNum; i++) {
            mnuBaseFreeModel(self, i);
        }
        self->m_models = 0;
        self->m_modelNum = 0;
    }
    if (self->m_animSlots != 0) {
        for (int i = 0; i < self->m_animSlotNum; i++) {
            mnuBaseFreeAnim(self, i);
        }
        self->m_animSlots = 0;
        self->m_animSlotNum = 0;
    }
    if (self->m_texSlots != 0) {
        for (int i = 0; i < self->m_texSlotNum; i++) {
            mnuBaseFreeTexture(self, i);
        }
        self->m_texSlots = 0;
        self->m_texSlotNum = 0;
    }
    resSlots = self->m_resSlots;
    if (resSlots != 0) {
        mnuHeapFree(reinterpret_cast<char *>(resSlots));
        self->m_resSlots = 0;
    }
    self->m_resNum = 0;
    self->m_resUsed = 0;
    self->vfunc11();
    self->m_texInfo = 0;
    self->m_flags = 0;
    self->m_state = -1;
    self->m_drawState = -1;
}

extern "C" void mnuBaseSetCamera(MnuBase *self, float fparg0, float fparg1)
{
    MagScene *scene;
    DogCamera *cam;

    gamPushCamera(&g_gamMan);
    cam = reinterpret_cast<MagScene *>(self->m_scene)->getCamera();
    register float zero PS2_REG("$f0") = 0.0f;
    cam->m_dirty = 1;
    cam->m_pos.m_x = zero;
    cam->m_pos.m_y = zero;
    cam->m_pos.m_z = zero;
    cam->setRot(zero, zero, zero);
    cam->m_fov = fparg1;
    scene = reinterpret_cast<MagScene *>(self->m_scene);
    self->m_savedFov = scene->m_view.m_farClip;
    sceneSetFarClip(scene, fparg0);
}

// Name: Duet 2026-12.
void MnuBase::restoreCamera()
{
    sceneSetFarClip(reinterpret_cast<MagScene *>(m_scene), m_savedFov);
    gamPopCamera(&g_gamMan);
}

extern "C" void mnuBaseBeginDraw(MnuBase *self, I3dRenderStage *stage)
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
    float projScale;
    unsigned long long *pktStart;
    unsigned long long *pktStage;
    unsigned long long *pktHdr;
    MagScene *scene;
    DogEntityEx *transform;
    MagViewParam *projection;

    scene = reinterpret_cast<MagScene *>(self->m_scene);
    transform = &scene->m_camera;
    transform->transform();
    *reinterpret_cast<Mat64 *>(self->m_camMat) = *reinterpret_cast<const Mat64 *>(transform->m_mat);
    projection = &reinterpret_cast<MagScene *>(self->m_scene)->m_view;
    projScale = projection->m_farClip / projection->m_dist;
    self->m_projW = (projection->m_maxX - projection->m_minX) * projScale;
    self->m_projH = (projection->m_maxY - projection->m_minY) * projScale;
#ifdef ROR_ENHANCE
    if (ror_wide()) {
        self->m_projW = self->m_projW * 0.75f;
    }
#endif
    i3dVuIdentityMatrix(mat.m);
    long long camPosLo = reinterpret_cast<const Mat64 *>(self->m_camMat)->q[6];
    long long camPosHi = reinterpret_cast<const Mat64 *>(self->m_camMat)->q[7];
    mat.s.r3.p[0] = camPosLo;
    mat.s.r3.p[1] = camPosHi;
    float farClip = projection->m_farClip;
    mat.s.r3.f[2] += farClip;
    i3dVuMultiplyMatrix(self->m_camMat, mat.m, self->m_camMat);
    self->vfunc07((int)stage);
    pktStart = i3dRenderStageOpenSortedColorPacket(stage, 0.0f);
    self->m_pkt = pktStart;
    pktStage = i3dPackViewDmaCall(pktStart, stage);
    self->m_pkt = pktStage;
    pktHdr = i3dPackGsRegWrite(pktStage, 0x47, 0x5000D);
    self->m_pkt = pktHdr;
    self->m_pkt = i3dEmitStageStateUnpack(pktHdr, stage, 1);
}

extern "C" void mnuBaseEndDraw(MnuBase *self, I3dRenderStage *stage)
{
    i3dRenderStageCloseColorPacket(stage, i3dKeepPacketCursor(self->m_pkt));
    self->m_pkt = 0;
    self->m_renderNode = 0;
}

extern "C" void mnuBase__vfunc_07(MnuBase *self, I3dRenderStage *stage)
{
    int arr[64];
    struct {
        int unk00;
        int *unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
    } drawArg;
    int count = 0;
    int i = 0;
    if (self->m_texSlotNum > 0) {
        int *dst = arr;
        do {
            if (mnuBaseHasTexture(self, i) != 0) {
                MnuTexSlot *slot = (MnuTexSlot *)(i * sizeof(MnuTexSlot) + reinterpret_cast<int>(self->m_texSlots));
                *dst++ = slot->m_texId;
                slot->m_texSlot = count++;
            }
            i++;
        } while (i < self->m_texSlotNum);
    }
    drawArg.unk08 = count;
    drawArg.unk00 = 0;
    drawArg.unk04 = arr;
    drawArg.unk0C = 0;
    drawArg.unk10 = 0;
    drawArg.unk14 = 0;
    I3dRenderNode *renderNode = i3dRenderStageReserveRenderNode(stage, (const Arg223558 *)&drawArg);
    self->m_renderNode = renderNode;
    i3dRenderStageSetRenderNode(stage, renderNode);
}

extern "C" void mnuBaseSetTexture(MnuBase *self, int texIdx)
{
    self->m_pkt = i3dPackDmaRefGif(self->m_pkt, i3dRenderNodeGetPacketSlot(self->m_renderNode, self->m_texSlots[texIdx].m_texSlot));
}

extern "C" void mnuBaseDrawQuad(MnuBase *self, float x, float y, const MnuQuad *quad)
{
    float mat[4][4];
    UtlVector vec;
    memset(&vec, 0, sizeof(vec));
    UtlVector scale = { 1.0f, 1.0f, 1.0f, 0.0f };
    UtlVector pos;
    UtlVector vecU;
    UtlVector vecV;

    i3dVuIdentityMatrix(mat);

    if (quad->m_rot == 0.0f) {
        mat[3][0] = self->m_projW * (((x - quad->m_x) + (quad->m_w * 0.5f)) - 256.0f) / 512.0f;
        mat[3][1] = (self->m_projH * (((y - quad->m_y) + (quad->m_h * 0.5f)) - 224.0f)) / 448.0f;
        i3dVuMultiplyMatrix(mat, mat, self->m_camMat);
        vec.x = self->m_projW * quad->m_w / 512.0f;
        vec.y = (self->m_projH * quad->m_h) / 448.0f;
        vec.z = 1.0f;
        i3dVuScaleMatrixAxes(mat, mat, &vec.x);
        self->m_pkt = i3dWriteVuVectorUnpack(self->m_pkt, quad->m_uv);
        self->m_pkt = i3dWriteVuMatrixUnpack(self->m_pkt, mat);
        self->m_pkt = i3dWriteVuTwoVectors(self->m_pkt, (const u_long128 *)mat[3], (const u_long128 *)quad->m_color);
    } else {
        vec.x = quad->m_w;
        vec.y = 0.0f;
        vecRotateZ(&vec, &vec, quad->m_rot);
        vecU.x = self->m_projW * vec.x / 512.0f;
        vecU.y = (self->m_projH * vec.y) / 448.0f;

        vec.x = 0.0f;
        vec.y = quad->m_h;
        vecRotateZ(&vec, &vec, quad->m_rot);
        vecV.x = self->m_projW * vec.x / 512.0f;
        vecV.y = (self->m_projH * vec.y) / 448.0f;

        vec.x = quad->m_w * 0.5f - quad->m_x;
        vec.y = quad->m_h * 0.5f - quad->m_y;
        vecRotateZ(&vec, &vec, quad->m_rot);

        pos.x = x + vec.x;
        pos.y = y + vec.y;
        mnuBaseScreenToPlane(self, &pos.x, &pos.x);

        i3dVuRotateZ(mat, mat, quad->m_rot);
        mat[3][0] = pos.x;
        mat[3][1] = pos.y;
        i3dVuMultiplyMatrix(mat, mat, self->m_camMat);

        vec.x = vecU.x;
        vec.y = vecU.y;
        scale.x = vecLength3(&vec.x);
        vec.x = vecV.x;
        vec.y = vecV.y;
        scale.y = vecLength3(&vec.x);
        i3dVuScaleMatrixAxes(mat, mat, &scale.x);
        self->m_pkt = i3dWriteVuVectorUnpack(self->m_pkt, quad->m_uv);
        self->m_pkt = i3dWriteVuMatrixUnpack(self->m_pkt, mat);
        self->m_pkt = i3dWriteVuTwoVectors(self->m_pkt, (const u_long128 *)mat[3], (const u_long128 *)quad->m_color);
    }
}

extern "C" void mnuBaseDrawModel(MnuBase *self, int stage, const float *pos, const float *rot, const float *scale, int modelIdx, int animIdx, int frame)
{
    union Mat {
        float m[4][4];
        struct {
            float m3[3][4];
            long long p[2];
        } s;
    } mat;
    i3dVuIdentityMatrix(mat.m);
    i3dVuRotateZxy(mat.m, mat.m, rot);
    i3dVuScaleMatrixAll(mat.m, mat.m, scale);
    long long posLo = reinterpret_cast<const long long *>(pos)[0];
    long long posHi = reinterpret_cast<const long long *>(pos)[1];
    mat.s.p[0] = posLo;
    mat.s.p[1] = posHi;
    mnuBaseDrawModelMatrix(self, stage, mat.m, modelIdx, animIdx, frame);
}

extern "C" void mnuBaseDrawModelMatrix(MnuBase *self, int stage, float (*mat)[4], int modelIdx, int animIdx, int frame)
{
    int animBuf;
    int posture;
    MnuAnimSlot *anim;
    MnuModelSlot *model;

    model = &self->m_models[modelIdx];
    if (animIdx == -1) {
        i3dCallLocked(reinterpret_cast<void *>(stage), model->m_data, 0, mat, 0);
        return;
    }
    posture = model->m_posture;
    anim = &self->m_animSlots[animIdx];
    animBuf = anim->m_buf;
    i3mRootSamplePosture(reinterpret_cast<void *>(animBuf), reinterpret_cast<tag_I3mPosture_s *>(posture), 0x111, (i3mRootGetMotionFrameCount(reinterpret_cast<void *>(animBuf)) * (float)frame) / (float)anim->m_len);
    func_0022F7A0(reinterpret_cast<tag_I3mPosture_s *>(model->m_posture),
                   reinterpret_cast<void *>(model->m_localMat), reinterpret_cast<short *>(model->m_nodeTbl));
    i3rRootComposeModelMatrices(model->m_data, reinterpret_cast<const void *>(model->m_worldMat),
                  reinterpret_cast<const void *>(model->m_localMat));
    i3dCallLocked(reinterpret_cast<void *>(stage), model->m_data, reinterpret_cast<void *>(model->m_worldMat), mat, 0);
}

extern "C" void mnuBaseScreenToPlane(MnuBase *self, float *outPlane, float *screen)
{
    outPlane[0] = self->m_projW * (screen[0] - 256.0f) * 0.001953125f;
    outPlane[1] = (self->m_projH * (screen[1] - 224.0f)) / 448.0f;
}

extern "C" void mnuBaseHoldNoise(MnuBase *self)
{
    GamMan *manager = &g_gamMan;
    if (~manager->m_noiseSaved == 0) {
        self->m_flags = self->m_flags | 0x10;
        gamHoldNoise(manager, 0);
    }
}

extern "C" void mnuBasePutNoiseBack(MnuBase *self)
{
    int flags;

    flags = self->m_flags;
    if (flags & 0x10) {
        self->m_flags = flags & ~0x10;
        gamHoldNoise(&g_gamMan, 1);
    }
}

extern "C" void openRpk__7mnuBase(MnuBase *self)
{
    FileReadReq *req;

    req = &self->m_fileReq;
    self->m_readBuf = mnuHeapAlloc(0x1000);
    req->init();
    self->m_fileReq.m_name = self->m_rpkPath;
    self->m_fileReq.m_size = 0x1000;
    self->m_fileReq.m_buf = self->m_readBuf;
    self->m_fileReq.m_seekMode = 0;
    self->m_fileReq.m_offset = 0;
    self->m_fileReq.m_closeOnEnd = 0;
    self->m_fileReader.beginRead(req, 0);
    self->m_fileReq.m_buf = 0;
}

extern "C" void closeRpk__7mnuBase(MnuBase *self)
{
    if (self->m_readBuf != 0) {
        self->m_fileReq.m_seekMode = 0;
        self->m_fileReq.m_offset = 0;
        self->m_fileReq.m_size = 0;
        self->m_fileReq.m_buf = 0;
        self->m_fileReq.m_closeOnEnd = 1;
        self->m_fileReader.beginRead(&self->m_fileReq, 0);
        mnuHeapFree(static_cast<char *>(self->m_readBuf));
        self->m_readBuf = 0;
    }
}

// The loader queue, the model/texture slots and the menu heap. MnuMap::exec
// (unk/MnuPBook.cpp) only matches when these come from another file.
extern "C" void *memmove(void *, const void *, size_t);
struct PBookHeap;
extern PBookHeap *g_pbookHeap;

extern "C" void mnuBaseRequestFile(MnuBase *self, char *name, int type, int slotIdx)
{
    MnuResSlot *slot;
    int i;
    int count;

    count = self->m_resUsed;
    if (count == self->m_resNum) {
        return;
    }
    slot = self->m_resSlots;
    for (i = 0; i < count; i++) {
        if ((slot->m_type & 0xF) == (type & 0xF)) {
            if (slot->m_slotIdx == slotIdx) {
                return;
            }
        }
        slot++;
    }
    strcpy(slot->m_name, name);
    slot->m_type = type;
    slot->m_slotIdx = slotIdx;
    self->m_resUsed = self->m_resUsed + 1;
}

extern "C" void mnuBaseClearRequest(MnuBase *, int);
extern "C" void mnuBaseStepLoading(MnuBase *self)
{
    MnuResSlot *slot;

    for (;;) {
        slot = self->m_resSlots;
        if (self->m_flags & 4) {
            if (fileReaderRun(&self->m_fileReader, 1) != 0) {
                return;
            }
            if (self->m_flags & 8) {
                mnuBaseClearRequest(self, 0);
                self->m_flags &= ~8;
            } else {
                switch (slot->m_type & 0xFU) {
                case 1: {
                    MnuModelSlot *model = &self->m_models[slot->m_slotIdx];
                    model->m_data = (char *)slot->m_buf;
                    i3rRootUnpackRoot((tag_I3rRoot_s *)model->m_data);
                    model->m_size = slot->m_size;
                    int nodeCount = i3rRootGetRootNodeCount((tag_I3rRoot_s *)model->m_data);
                    model->allocBuffers(nodeCount);
                    i3rRootAssignTextures((tag_I3rRoot_s *)model->m_data, self->m_texInfo->m_tex_info, self->m_texInfo->m_num_tex);
                    i3rRootCopyLocalMatrices((tag_I3rRoot_s *)model->m_data, (void *)model->m_localMat);
                    break;
                }
                case 2: {
                    MnuAnimSlot *anim = &self->m_animSlots[slot->m_slotIdx];
                    anim->m_buf = slot->m_buf;
                    i3mRootUnpackMotion((void *)anim->m_buf);
                    anim->m_len = (int)(i3mRootGetMotionFrameCount((void *)anim->m_buf) * 30.0f);
                    break;
                }
                case 4: {
                    MnuTexSlot *tex = &self->m_texSlots[slot->m_slotIdx];
                    tex->m_texId = self->m_texInfo->loadTM2(slot->m_name, (void *)slot->m_buf, 0, -1);
                    tex->m_buf = slot->m_buf;
                    tex->m_unk04 = slot->m_size;
                    break;
                }
                }
            }
            slot->m_buf = 0;
            mnuBaseClearRequest(self, 0);
            memmove(self->m_resSlots, self->m_resSlots + 1, (self->m_resUsed - 1) * sizeof(MnuResSlot));
            self->m_resUsed--;
            self->m_flags &= ~4;
        }
        if (self->m_resUsed == 0) {
            return;
        }
        BedPfh pfh;
        slot = self->m_resSlots;
        pfh.setTop(self->m_readBuf);
        int idx = pfh.getIndex(slot->m_name);
        slot->m_size = pfh.getFileSize(idx);
        slot->m_buf = (int)mnuHeapAlloc(slot->m_size);
        self->m_fileReq.m_seekMode = 0;
        self->m_fileReq.m_offset = pfh.getFileOffset(idx);
        self->m_fileReq.m_size = slot->m_size;
        self->m_fileReq.m_buf = (void *)slot->m_buf;
        if (slot->m_type & 0x10) {
            self->m_fileReader.beginRead(&self->m_fileReq, 0);
            self->m_flags |= 4;
        } else {
            self->m_fileReader.beginRead(&self->m_fileReq, 1);
            self->m_flags |= 4;
            return;
        }
    }
}

extern "C" void mnuBaseCancelRequest(MnuBase *self, int type, int slotIdx)
{
    register MnuResSlot *slot PS2_REG("$3");
    register int count PS2_REG("$4");
    int i;

    count = self->m_resUsed;
    if (count <= 0) {
        return;
    }
    slot = self->m_resSlots;
    type &= 0xF;
    i = 1;
    if ((slot->m_type & 0xF) == type) {
        if (slot->m_slotIdx == slotIdx) {
            self->m_flags |= 8;
            return;
        }
    }
    goto test;
    do {
        if ((slot->m_type & 0xF) == type) {
            if (slot->m_slotIdx == slotIdx) {
                mnuBaseClearRequest(self, i);
                slot = &self->m_resSlots[i];
                memmove(slot, slot + 1, (self->m_resUsed - i) * 0x30 - 0x30);
                self->m_resUsed = self->m_resUsed - 1;
                return;
            }
        }
        i++;
    test:
        bool more = i < count;
        slot++;
        if (!more) break;
    } while (true);
}

extern "C" void mnuBaseCancelAll(MnuBase *self)
{
    if (self->m_resUsed > 0) {
        self->m_resUsed = 1;
        self->m_flags = self->m_flags | 8;
    }
}

extern "C" void mnuBaseClearRequest(MnuBase *self, int slotIdx)
{
    MnuResSlot *slot;
    int buf;

    slot = &self->m_resSlots[slotIdx];
    buf = slot->m_buf;
    if (buf != 0) {
        mnuHeapFree((char *)buf);
        slot->m_buf = 0;
    }
    slot->m_size = 0;
    slot->m_name[0] = 0;
    slot->m_type = 0;
    slot->m_slotIdx = -1;
}

extern "C" int mnuBaseReadFile(MnuBase *self, int name, int *outSize)
{
    if (self->m_readBuf == 0) {
        return 0;
    }
    if (self->m_flags & 4) {
        return 0;
    }

    BedPfh pfh;
    pfh.setTop(self->m_readBuf);
    int idx = pfh.getIndex((const char *)name);
    int size = pfh.getFileSize(idx);
    int buf = (int)mnuHeapAlloc(size);
    self->m_fileReq.m_seekMode = 0;
    self->m_fileReq.m_offset = pfh.getFileOffset(idx);
    self->m_fileReq.m_size = size;
    self->m_fileReq.m_buf = (void *)buf;
    self->m_fileReader.beginRead(&self->m_fileReq, 0);
    if (outSize != 0) {
        *outSize = size;
    }
    return buf;
}

extern "C" void mnuBaseFree(int arg0, int ptr)
{
    if (ptr != 0) {
        mnuHeapFree((char *)ptr);
    }
}

extern "C" void mnuBaseFreeModel(MnuBase *self, int modelIdx)
{
    MnuModelSlot *model;
    char *modelData;

    model = (MnuModelSlot *)((modelIdx << 5) + (int)self->m_models);
    modelData = model->m_data;
    if (modelData != 0) {
        mnuBaseFree((int)self, (int)modelData);
        mnuHeapFree((char *)model->m_posture);
        memset((void *)model, 0, 0x20);
    }
}

extern "C" void mnuBaseBindAnim(MnuBase *self, int modelIdx, int animIdx)
{
    register int modelOff PS2_REG("$5");
    register int animOff PS2_REG("$6");
    MnuAnimSlot *anim;
    MnuModelSlot *model;
    int nodeCount;
    int nodeIdx;
    int animNode;

    animNode = 0;
    modelOff = modelIdx << 5;
    animOff = animIdx << 4;
    anim = (MnuAnimSlot *)((char *)self->m_animSlots + animOff);
    model = (MnuModelSlot *)((char *)self->m_models + modelOff);
    nodeCount = i3mRootGetMotionNodeCount((void *)anim->m_buf);
    *(short *)model->m_nodeTbl = nodeCount;
    if (nodeCount > 0) {
        do {
            short *out;
            nodeIdx = i3rRootGetNodeIndexByName(model->m_data,
                                      i3mRootGetMotionNodeName((void *)anim->m_buf, animNode));
            out = (short *)(animNode * 2 + model->m_nodeTbl + 2);
            animNode++;
            if (nodeIdx >= 0) {
                out[0] = nodeIdx;
            } else {
                out[0] = -1;
            }
        } while (animNode < nodeCount);
    }
}

extern "C" int mnuBaseFindFreeModel(MnuBase *self, int minSlot, int maxSlot)
{
    MnuResSlot *resSlot;
    int i;
    int cap;
    int limit;

    cap = self->m_modelNum;
    limit = maxSlot + 1;
    if (cap < limit) {
        limit = cap;
    }
    for (; minSlot < limit; minSlot++) {
        if (self->m_models[minSlot].m_data != 0) {
            continue;
        }
        i = 0;
        resSlot = self->m_resSlots;
        for (; i < self->m_resUsed; i++) {
            if ((resSlot->m_type & 0xF) == 1) {
                if (resSlot->m_slotIdx == minSlot) {
                    break;
                }
            }
            resSlot++;
        }
        if (i == self->m_resUsed) {
            return minSlot;
        }
    }
    return -1;
}

extern "C" int mnuBaseCopyModel(MnuBase *self, int dstIdx, int srcIdx)
{
    MnuModelSlot *src;
    MnuModelSlot *dst;

    if (self->m_models[srcIdx].m_data == 0) {
        return 0;
    }
    if (mnuBaseFindFreeModel(self, dstIdx, dstIdx) != dstIdx) {
        return 0;
    }
    src = &self->m_models[srcIdx];
    dst = &self->m_models[dstIdx];
    i3rRootPackRoot((tag_I3rRoot_s *)src->m_data);
    dst->m_data = (char *)mnuHeapAlloc(src->m_size);
    memcpy(dst->m_data, src->m_data, (unsigned int)src->m_size);
    i3rRootUnpackRoot((tag_I3rRoot_s *)dst->m_data);
    dst->m_size = src->m_size;
    int nodeCount = i3rRootGetRootNodeCount((tag_I3rRoot_s *)dst->m_data);
    dst->allocBuffers(nodeCount);

    i3rRootAssignTextures((tag_I3rRoot_s *)dst->m_data, self->m_texInfo->m_tex_info, self->m_texInfo->m_num_tex);
    i3rRootCopyLocalMatrices((tag_I3rRoot_s *)dst->m_data, (void *)dst->m_localMat);
    i3rRootUnpackRoot((tag_I3rRoot_s *)src->m_data);
    return 1;
}

extern "C" void mnuBaseFreeAnim(MnuBase *self, int animIdx)
{
    MnuAnimSlot *anim;
    int buf;

    anim = (MnuAnimSlot *)((animIdx * 0x10) + (int)self->m_animSlots);
    buf = anim->m_buf;
    if (buf != 0) {
        mnuBaseFree((int)self, buf);
        memset((void *)anim, 0, 0x10);
    }
}

extern "C" int mnuBaseFindFreeAnim(MnuBase *self, int minSlot, int maxSlot)
{
    MnuResSlot *resSlot;
    int i;
    int cap;
    int limit;

    cap = self->m_animSlotNum;
    limit = maxSlot + 1;
    if (cap < limit) {
        limit = cap;
    }
    for (; minSlot < limit; minSlot++) {
        if (self->m_animSlots[minSlot].m_buf != 0) {
            continue;
        }
        i = 0;
        resSlot = self->m_resSlots;
        for (; i < self->m_resUsed; i++) {
            if ((resSlot->m_type & 0xF) == 2) {
                if (resSlot->m_slotIdx == minSlot) {
                    break;
                }
            }
            resSlot++;
        }
        if (i == self->m_resUsed) {
            return minSlot;
        }
    }
    return -1;
}

extern "C" void mnuBaseFreeTexture(MnuBase *self, int texIdx)
{
    MnuTexSlot *texSlot;

    if (mnuBaseHasTexture(self, texIdx) != 0) {
        texSlot = &self->m_texSlots[texIdx];
        self->m_texInfo->releaseTex(texSlot->m_texId);
        mnuBaseFree((int)self, texSlot->m_buf);
        texSlot->m_buf = 0;
        texSlot->m_unk04 = 0;
        texSlot->m_texId = -1;
    }
}

extern "C" int mnuBaseHasTexture(MnuBase *self, int texIdx)
{
    int loaded;
    MnuTexSlot *texSlot;

    texSlot = &self->m_texSlots[texIdx];
    loaded = 0;
    if (texSlot->m_buf != 0) {
        loaded = ~texSlot->m_texId != 0;
    }
    return loaded;
}

extern "C" int mnuBaseFindFreeTexture(MnuBase *base, int minSlot, int maxSlot)
{
    register MnuBase *self PS2_REG("$17");
    register int limit PS2_REG("$18");
    register int i PS2_REG("$5");
    register int count PS2_REG("$6");
    MnuResSlot *resSlot;
    int idx;

    idx = minSlot;
    self = base;
    limit = maxSlot + 1;
    if (self->m_texSlotNum < limit) {
        limit = self->m_texSlotNum;
    }
    while (idx < limit) {
        if (mnuBaseHasTexture(self, idx) == 0) {
            count = self->m_resUsed;
            i = 0;
            resSlot = self->m_resSlots;
            while (i < count) {
                if ((resSlot->m_type & 0xF) == 4) {
                    if (resSlot->m_slotIdx == idx) {
                        break;
                    }
                }
                i++;
                resSlot++;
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
    PBookHeap *heap;

    heap = (PBookHeap *)((BedMemory *)&g_bedMemory)->alloc(sizeof(PBookHeap), -1);
    g_pbookHeap = heap;
    memset(heap, 0, sizeof(PBookHeap));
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
    PBookHeapEnt *entry;
    PBookHeapEnt *best;
    unsigned int bestdiff;
    int i;

    size = (size + 0xF) >> 4 << 4;
    entry = g_pbookHeap->entries;
    best = 0;
    bestdiff = -1;
    for (i = 0x7F; i >= 0; i--, entry++) {
        if ((entry->flags & 3) == 1 && entry->size >= size && (best == 0 || entry->size - size < bestdiff)) {
            bestdiff = entry->size - size;
            best = entry;
        }
    }
    if (best == 0) {
        return 0;
    }
    if (bestdiff != 0) {
        entry = g_pbookHeap->entries;
        i = 0;
        if (((entry->flags ^ 1) & 1) == 0) {
            do {
                i++;
                entry++;
                if (i >= 0x80) {
                    break;
                }
            } while (((entry->flags ^ 1) & 1) == 0);
        }
        if (i == 0x80) {
            return 0;
        }
        entry->top = best->top;
        entry->flags = 3;
        entry->size = size;
        best->top += size;
        best->size -= size;
    } else {
        entry = best;
        entry->flags |= 2;
    }
    return entry->top;
}

extern "C" void mnuHeapFree(char *ptr)
{
    PBookHeapEnt *entry = g_pbookHeap->entries;
    for (int i = 0; i < 0x80; i++, entry++) {
        if ((entry->flags & 3) == 3 && entry->top == ptr) {
            entry->flags &= ~2;
            break;
        }
    }
}

extern "C" void mnuHeapJoin()
{
    PBookHeapEnt *cur;
    PBookHeapEnt *other;
    int i;
    int j;

    i = 0;
    cur = g_pbookHeap->entries;
    do {
        if ((cur->flags & 3) == 1) {
            do {
                j = i + 1;
                other = cur + 1;
                while (j < 0x80) {
                    if ((other->flags & 3) == 1) {
                        if ((unsigned int)cur->top + cur->size == (unsigned int)other->top) {
                            cur->size += other->size;
                            other->flags = 0;
                            break;
                        }
                        if ((unsigned int)other->top + other->size == (unsigned int)cur->top) {
                            cur->top = other->top;
                            cur->size += other->size;
                            other->flags = 0;
                            break;
                        }
                    }
                    j++;
                    other++;
                }
            } while (j < 0x80);
        }
        i++;
        cur++;
    } while (i < 0x7F);
}

INCLUDE_RODATA("asm/nonmatchings/unk/mnuBase", D_002F7D20);
