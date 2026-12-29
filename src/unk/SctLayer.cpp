#include "include_asm.h"
#include "unk/WrdSrv.h"
#include "unk/EffWater1.h"
#include "mag/magscene.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
int effRand();                        // unk/Eff0.cpp
extern "C" void i3dVuIdentityMatrix(float (*)[4]);
struct Vec4_17BA54 { float v[4]; } ALIGNED(8);
extern "C" SctCell *sctLayerFindCellNear(SctLayer *, const float *, SctCell *, float, float);   // unk/WrdSrv.cpp
extern "C" void sctLayerClearFlags(SctLayer *, const char *, int);   // unk/WrdSrv.cpp
extern "C" void release__6SctMap(SctMap *);
struct SctLayerDtorStub_17C14C {
    char pad[20];
    virtual void dtor(int) throw();
}; // SctLayerDtorStub_17C14C
extern "C" int sctLayerCalcSize(SctLayerHeader *);
extern "C" void __8SctLayer(SctLayer *) throw();
extern "C" void sctLayerSetFlags(SctLayer *, const char *, int);   // unk/WrdSrv.cpp

extern int _vt$8SctLayer;
extern BedMemory g_bedMemory;

extern "C" int calcSize__6SctMapP12SctMapHeader(SctMapHeader *);
extern "C" int sctLayerSetData(SctLayer *, SctLayerHeader *, int);   // unk/WrdSrv.cpp
extern "C" void sctLayerFree(SctLayer *);

extern "C" void effWater3NewDrop(const EffWater3 *eff, EffVec4 *outDrop, const EffWater3Entry *entry)
{
    outDrop->x = eff->m_dropSpace * ((float)effRand() / 255.0f);
    outDrop->y = eff->m_minY - eff->m_dropHeight;
    outDrop->z = eff->m_dropSpace * ((float)effRand() / 255.0f);
    outDrop->w = eff->m_dropSpace + eff->m_dropSpace * 0.5f * ((float)effRand() / 255.0f);
    float x = outDrop->x;
    register float cellW PS2_REG("$f0") = entry->m_header.z - entry->m_header.x;
    if (cellW <= x) {
        float nextX;
        do {
            nextX = x - cellW;
            x = nextX;
        } while (cellW <= nextX);
        outDrop->x = nextX;
    }
    float z = outDrop->z;
    float cellH = entry->m_header.w - entry->m_header.y;
    if (cellH <= z) {
        float nextZ;
        do {
            nextZ = z - cellH;
            z = nextZ;
        } while (cellH <= nextZ);
        outDrop->z = nextZ;
    }
}

extern "C" void effWater3NewRipple(const EffWater3 *eff, EffVec4 *outRipple, const EffWater3Entry *entry)
{
    register float randScale PS2_REG("$f20") = 255.0f;
    float span = eff->m_dropSpace * eff->m_rippleSpace;
    float randBase = (float)effRand();
    *(int *)&outRipple->y = 0;
    outRipple->x = span * (randBase / randScale);
    outRipple->z = span * ((float)effRand() / randScale);
    outRipple->w = span + span * 0.5f * ((float)effRand() / randScale);
    float x = outRipple->x;
    span = entry->m_header.z - entry->m_header.x;
    if (span <= x) {
        float nextX;
        do {
            nextX = x - span;
            x = nextX;
        } while (span <= nextX);
        outRipple->x = nextX;
    }
    float z = outRipple->z;
    span = entry->m_header.w - entry->m_header.y;
    if ((entry->m_header.w - entry->m_header.y) <= z) {
        float nextZ;
        do {
            nextZ = z - span;
            z = nextZ;
        } while (span <= nextZ);
        outRipple->z = nextZ;
    }
}

extern "C" int effWater3IsCellSeen(const SctCell *cell, const float *bounds, I3dViewState *viewState)
{
    Vec4_17BA54 scale = { { 1.0f, 1.0f, 1.0f, 1.0f } };
    float mat[4][4];
    i3dVuIdentityMatrix(mat);
    scale.v[0] = (bounds[2] - bounds[0]) * 0.5f;
    scale.v[1] = (cell->m_yX - cell->m_y0) * 0.5f;
    scale.v[2] = (bounds[3] - bounds[1]) * 0.5f;
    i3dVuScaleMatrixAll(mat, mat, scale.v);
    mat[3][0] = bounds[0] + scale.v[0];
    mat[3][1] = cell->m_y0 + scale.v[1];
    mat[3][2] = bounds[1] + scale.v[2];
    return (unsigned int)(i3dViewStateClassifyBox(viewState, mat) - 1) < 2;
}

extern "C" const EffVec4A8 s_effRainDropUvBounds;

void effApplyAmbient(float *);        // unk/Eff0.cpp
extern "C" void effMakeUpright(float *);
extern "C" void i3dVuRotateX(float (*)[4], float (*)[4], float);

extern "C" unsigned long long *effWater3DrawCell(EffWater3 *eff, unsigned long long *pkt, EffWater3Entry *entry)
{
    EffVec4A8 color = { eff->m_dropColor, eff->m_dropColor, eff->m_dropColor, eff->m_dropAlpha };
    effApplyAmbient(&color.x);

    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();

    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    effMakeUpright((float *)&mat);

    EffVec4A8 scale = { eff->m_dropWidth, eff->m_dropHeight, 1.0f, 1.0f };
    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);

    EffVec4A8 uvBounds = s_effRainDropUvBounds;
    int idx = -1;
    EffVec4 *drop = entry->m_drops;
    int i;
    for (i = 7; i >= 0; i--, drop++) {
        mat.m[3][0] = drop->x + entry->m_header.x;
        mat.m[3][1] = drop->y + eff->m_dropHeight * 0.5f;
        mat.m[3][2] = drop->z + entry->m_header.y;
        while (mat.m[3][2] < entry->m_header.w) {
            while (mat.m[3][0] < entry->m_header.z) {
                idx++;
                if ((idx & 0x1F) == 0) {
                    uvBounds.x = 0.5f;
                    uvBounds.z = 1.0f;
                    pkt = i3dWriteVuVectorUnpack(pkt, &uvBounds.x);
                }
                pkt = i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pkt, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                mat.m[3][0] += drop->w;
            }
            mat.m[3][0] -= entry->m_header.z - entry->m_header.x;
            mat.m[3][2] += drop->w;
        }
    }

    if (eff->m_rippleAlpha > 0.0f) {
        color.w = eff->m_rippleAlpha;
        uvBounds.x = 0.0f;
        uvBounds.y = 0.0f;
        uvBounds.z = 1.0f;
        uvBounds.w = 0.125f;
        pkt = i3dWriteVuVectorUnpack(pkt, &uvBounds.x);

        drop = entry->m_ripples;
        for (i = 3; i >= 0; i--, drop++) {
            i3dVuIdentityMatrix(mat.m);
            i3dVuRotateX(mat.m, mat.m, 1.57079615f);
            scale.x = scale.y = (eff->m_rippleSize * drop->y) / -3.0f;
            i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
            mat.m[3][0] = drop->x + entry->m_header.x;
            mat.m[3][1] = drop->y + eff->m_maxY;
            mat.m[3][2] = drop->z + entry->m_header.y;
            while (mat.m[3][2] < entry->m_header.w) {
                while (mat.m[3][0] < entry->m_header.z) {
                    pkt = i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pkt, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                    mat.m[3][0] += drop->w;
                }
                mat.m[3][0] -= entry->m_header.z - entry->m_header.x;
                mat.m[3][2] += drop->w;
            }
        }
    }

    if (eff->m_splashAlpha > 0.0f) {
        color.w = eff->m_splashAlpha;
        uvBounds.x = 0.0f;
        uvBounds.y = 0.125f;
        uvBounds.z = 1.0f;
        uvBounds.w = 0.25f;
        pkt = i3dWriteVuVectorUnpack(pkt, &uvBounds.x);

        drop = entry->m_ripples;
        for (i = 3; i >= 0; i--, drop++) {
            scale.x = scale.y = (eff->m_splashScale * eff->m_rippleSize * drop->y) / -3.0f;
            DogEntityEx *cam2 = &g_effScene->m_camera;
            cam2->transform();
            i3dVuScaleMatrixAll(mat.m, cam2->m_mat, &scale.x);
            mat.m[3][0] = drop->x + entry->m_header.x;
            mat.m[3][1] = drop->y + eff->m_maxY - 1.0f;
            mat.m[3][2] = drop->z + entry->m_header.y;
            while (mat.m[3][2] < entry->m_header.w) {
                while (mat.m[3][0] < entry->m_header.z) {
                    pkt = i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(pkt, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                    mat.m[3][0] += drop->w;
                }
                mat.m[3][0] -= entry->m_header.z - entry->m_header.x;
                mat.m[3][2] += drop->w;
            }
        }
    }

    return pkt;
}

// SctMap's constructor, release and calcSize keep extern "C" under their GCC 2
// mangled names, as in round 3 of the Duet renames (where member declarations
// in unk/WrdSrv.h made ee-gcc 2.96 crash on task/tsk_scene.cpp), and a real
// constructor would also be called by MagScene, which embeds an SctMap.
// calcSize takes the map file header, not a map, so it is a static member
// (GCC 2 mangles it like any other method). On main 9c672725 (2026-12-14),
// release as a member declared in unk/WrdSrv.h changes matched code in
// unk/EventTestTask.cpp.
extern "C" void __6SctMap(SctMap *self)
{
    SctLayer *layer = self->m_layers;
    int remCount = 3;
    do {
        __8SctLayer(layer++);
        remCount--;
    } while (remCount != -1);
    self->m_flags = 0;
    self->m_data = 0;
}

extern "C" void sctMapDtor(SctMap *self, int delFlag)
{
    release__6SctMap(self);
    if (self->m_layers != 0) {
        SctLayerDtorStub_17C14C *layer = (SctLayerDtorStub_17C14C *)self->m_layers + 4;
        SctLayerDtorStub_17C14C *begin = (SctLayerDtorStub_17C14C *)self->m_layers;
        while (begin != layer) {
            layer--;
            layer->dtor(2);
        }
    }
    if (delFlag & 1) {
        return __builtin_delete(self);
    }
}

extern "C" int sctMapSetData(SctMap *self, SctMapHeader *hdr, int copy)
{
    if (copy != 0) {
        int size = calcSize__6SctMapP12SctMapHeader(hdr);
        SctMapHeader *buf = (SctMapHeader *)g_bedMemory.alloc(size, -1);
        memcpy(buf, hdr, size);
        self->m_data = buf;
        self->m_flags |= 2;
    } else {
        self->m_data = hdr;
    }
    for (int i = 0; i < 4; i++) {
        SctMapHeader *data = self->m_data;
        int off = data->m_layerOff[i];
        if (off != 0) {
            sctLayerSetData(&self->m_layers[i], (SctLayerHeader *)((char *)data + off), 0);
        }
    }
    return 1;
}

extern "C" void release__6SctMap(SctMap *self)
{
    for (int i = 0; i < 4; i++) {
        sctLayerFree(&self->m_layers[i]);
    }
    if ((self->m_flags & 2) && self->m_data != 0) {
        g_bedMemory.free(self->m_data);
    }
    self->m_data = 0;
    self->m_flags = 0;
}

extern "C" void sctMapFindCells(SctMap *self, float *thePos, SctCell **outCells, int keepPrev, float fparg0, float fparg1)
{
    int i;
    if (keepPrev == 0) {
        for (i = 3; i >= 0; i--) {
            outCells[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        outCells[i] = sctLayerFindCellNear(&self->m_layers[i], thePos, outCells[i], fparg0, fparg1);
    }
}

extern "C" int calcSize__6SctMapP12SctMapHeader(SctMapHeader *hdr)
{
    int size = 0x20;
    for (int i = 0; i < 4; i++) {
        int off = hdr->m_layerOff[i];
        if (off != 0) {
            size += sctLayerCalcSize((SctLayerHeader *)((char *)hdr + off));
        }
    }
    return size;
}

extern "C" void sctMapSetFlags(SctMap *self, int flagName, int flags, int layerIdx)
{
    if (layerIdx < 0) {
        for (int i = 0; i < 4; i++) {
            sctLayerSetFlags(&self->m_layers[i], (const char *)flagName, flags);
        }
    } else {
        sctLayerSetFlags(&self->m_layers[layerIdx], (const char *)flagName, flags);
    }
}

extern "C" void sctMapClearFlags(SctMap *self, int flagName, int flags, int layerIdx)
{
    if (layerIdx < 0) {
        for (int i = 0; i < 4; i++) {
            sctLayerClearFlags(&self->m_layers[i], (const char *)flagName, flags);
        }
    } else {
        sctLayerClearFlags(&self->m_layers[layerIdx], (const char *)flagName, flags);
    }
}

extern "C" void __8SctLayer(SctLayer *self)
{
    self->m_vtbl = &_vt$8SctLayer;
    self->m_flags = 0;
    self->m_layer = 0;
    self->m_groups = 0;
    self->m_cells = 0;
    self->m_areas = 0;
}


extern "C" void dtor_8SctLayer(SctLayer *self, int flags)
{
    self->m_vtbl = &_vt$8SctLayer;
    sctLayerFree(self);
    if (flags & 1) {
        return __builtin_delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/SctLayer", s_effRainDropUvBounds);
