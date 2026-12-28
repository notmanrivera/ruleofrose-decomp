#include "include_asm.h"
#include "unk/WrdSrv.h"
#include "unk/EffWater1.h"
#include "mag/magscene.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
int effRand();                        // unk/Eff0.cpp
extern "C" void func_00237340(float (*)[4]);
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

extern "C" void effWater3NewDrop(const EffWater3 *arg0, EffVec4 *arg1, const EffWater3Entry *arg2)
{
    arg1->x = arg0->m_dropSpace * ((float)effRand() / 255.0f);
    arg1->y = arg0->m_minY - arg0->m_dropHeight;
    arg1->z = arg0->m_dropSpace * ((float)effRand() / 255.0f);
    arg1->w = arg0->m_dropSpace + arg0->m_dropSpace * 0.5f * ((float)effRand() / 255.0f);
    float x = arg1->x;
    register float w PS2_REG("$f0") = arg2->m_header.z - arg2->m_header.x;
    if (w <= x) {
        float nx;
        do {
            nx = x - w;
            x = nx;
        } while (w <= nx);
        arg1->x = nx;
    }
    float z = arg1->z;
    float h = arg2->m_header.w - arg2->m_header.y;
    if (h <= z) {
        float nz;
        do {
            nz = z - h;
            z = nz;
        } while (h <= nz);
        arg1->z = nz;
    }
}

extern "C" void effWater3NewRipple(const EffWater3 *arg0, EffVec4 *arg1, const EffWater3Entry *arg2)
{
    register float c PS2_REG("$f20") = 255.0f;
    float s = arg0->m_dropSpace * arg0->m_rippleSpace;
    float r0 = (float)effRand();
    *(int *)&arg1->y = 0;
    arg1->x = s * (r0 / c);
    arg1->z = s * ((float)effRand() / c);
    arg1->w = s + s * 0.5f * ((float)effRand() / c);
    float x = arg1->x;
    s = arg2->m_header.z - arg2->m_header.x;
    if (s <= x) {
        float nx;
        do {
            nx = x - s;
            x = nx;
        } while (s <= nx);
        arg1->x = nx;
    }
    float z = arg1->z;
    s = arg2->m_header.w - arg2->m_header.y;
    if ((arg2->m_header.w - arg2->m_header.y) <= z) {
        float nz;
        do {
            nz = z - s;
            z = nz;
        } while (s <= nz);
        arg1->z = nz;
    }
}

extern "C" int effWater3IsCellSeen(const SctCell *arg0, const float *arg1, I3dViewState *arg2)
{
    Vec4_17BA54 scale = { { 1.0f, 1.0f, 1.0f, 1.0f } };
    float mat[4][4];
    func_00237340(mat);
    scale.v[0] = (arg1[2] - arg1[0]) * 0.5f;
    scale.v[1] = (arg0->m_yX - arg0->m_y0) * 0.5f;
    scale.v[2] = (arg1[3] - arg1[1]) * 0.5f;
    func_00237A40(mat, mat, scale.v);
    mat[3][0] = arg1[0] + scale.v[0];
    mat[3][1] = arg0->m_y0 + scale.v[1];
    mat[3][2] = arg1[1] + scale.v[2];
    return (unsigned int)(func_002268B0(arg2, mat) - 1) < 2;
}

extern "C" const EffVec4A8 s_effRainDropUvBounds;

void effApplyAmbient(float *);        // unk/Eff0.cpp
extern "C" void effMakeUpright(float *);
extern "C" void func_00237818(float (*)[4], float (*)[4], float);

extern "C" unsigned long long *effWater3DrawCell(EffWater3 *arg0, unsigned long long *arg1, EffWater3Entry *arg2)
{
    EffVec4A8 color = { arg0->m_dropColor, arg0->m_dropColor, arg0->m_dropColor, arg0->m_dropAlpha };
    effApplyAmbient(&color.x);

    DogEntityEx *cam = &g_effScene->m_camera;
    cam->transform();

    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    effMakeUpright((float *)&mat);

    EffVec4A8 scale = { arg0->m_dropWidth, arg0->m_dropHeight, 1.0f, 1.0f };
    func_00237A40(mat.m, mat.m, &scale.x);

    EffVec4A8 uv = s_effRainDropUvBounds;
    int idx = -1;
    EffVec4 *drop = arg2->m_drops;
    int i;
    for (i = 7; i >= 0; i--, drop++) {
        mat.m[3][0] = drop->x + arg2->m_header.x;
        mat.m[3][1] = drop->y + arg0->m_dropHeight * 0.5f;
        mat.m[3][2] = drop->z + arg2->m_header.y;
        while (mat.m[3][2] < arg2->m_header.w) {
            while (mat.m[3][0] < arg2->m_header.z) {
                idx++;
                if ((idx & 0x1F) == 0) {
                    uv.x = 0.5f;
                    uv.z = 1.0f;
                    arg1 = func_0021E488(arg1, &uv.x);
                }
                arg1 = func_0021E690(func_0021E428(arg1, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                mat.m[3][0] += drop->w;
            }
            mat.m[3][0] -= arg2->m_header.z - arg2->m_header.x;
            mat.m[3][2] += drop->w;
        }
    }

    if (arg0->m_rippleAlpha > 0.0f) {
        color.w = arg0->m_rippleAlpha;
        uv.x = 0.0f;
        uv.y = 0.0f;
        uv.z = 1.0f;
        uv.w = 0.125f;
        arg1 = func_0021E488(arg1, &uv.x);

        drop = arg2->m_ripples;
        for (i = 3; i >= 0; i--, drop++) {
            func_00237340(mat.m);
            func_00237818(mat.m, mat.m, 1.57079615f);
            scale.x = scale.y = (arg0->m_rippleSize * drop->y) / -3.0f;
            func_00237A40(mat.m, mat.m, &scale.x);
            mat.m[3][0] = drop->x + arg2->m_header.x;
            mat.m[3][1] = drop->y + arg0->m_maxY;
            mat.m[3][2] = drop->z + arg2->m_header.y;
            while (mat.m[3][2] < arg2->m_header.w) {
                while (mat.m[3][0] < arg2->m_header.z) {
                    arg1 = func_0021E690(func_0021E428(arg1, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                    mat.m[3][0] += drop->w;
                }
                mat.m[3][0] -= arg2->m_header.z - arg2->m_header.x;
                mat.m[3][2] += drop->w;
            }
        }
    }

    if (arg0->m_splashAlpha > 0.0f) {
        color.w = arg0->m_splashAlpha;
        uv.x = 0.0f;
        uv.y = 0.125f;
        uv.z = 1.0f;
        uv.w = 0.25f;
        arg1 = func_0021E488(arg1, &uv.x);

        drop = arg2->m_ripples;
        for (i = 3; i >= 0; i--, drop++) {
            scale.x = scale.y = (arg0->m_splashScale * arg0->m_rippleSize * drop->y) / -3.0f;
            DogEntityEx *cam2 = &g_effScene->m_camera;
            cam2->transform();
            func_00237A40(mat.m, cam2->m_mat, &scale.x);
            mat.m[3][0] = drop->x + arg2->m_header.x;
            mat.m[3][1] = drop->y + arg0->m_maxY - 1.0f;
            mat.m[3][2] = drop->z + arg2->m_header.y;
            while (mat.m[3][2] < arg2->m_header.w) {
                while (mat.m[3][0] < arg2->m_header.z) {
                    arg1 = func_0021E690(func_0021E428(arg1, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                    mat.m[3][0] += drop->w;
                }
                mat.m[3][0] -= arg2->m_header.z - arg2->m_header.x;
                mat.m[3][2] += drop->w;
            }
        }
    }

    return arg1;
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
    SctLayer *p = self->m_layers;
    int n = 3;
    do {
        __8SctLayer(p++);
        n--;
    } while (n != -1);
    self->m_flags = 0;
    self->m_data = 0;
}

extern "C" void sctMapDtor(SctMap *self, int arg1)
{
    release__6SctMap(self);
    if (self->m_layers != 0) {
        SctLayerDtorStub_17C14C *p = (SctLayerDtorStub_17C14C *)self->m_layers + 4;
        SctLayerDtorStub_17C14C *begin = (SctLayerDtorStub_17C14C *)self->m_layers;
        while (begin != p) {
            p--;
            p->dtor(2);
        }
    }
    if (arg1 & 1) {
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

extern "C" void sctMapFindCells(SctMap *self, float *thePos, SctCell **arg2, int arg3, float fparg0, float fparg1)
{
    int i;
    if (arg3 == 0) {
        for (i = 3; i >= 0; i--) {
            arg2[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        arg2[i] = sctLayerFindCellNear(&self->m_layers[i], thePos, arg2[i], fparg0, fparg1);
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

extern "C" void sctMapSetFlags(SctMap *self, int arg1, int arg2, int arg3)
{
    if (arg3 < 0) {
        for (int i = 0; i < 4; i++) {
            sctLayerSetFlags(&self->m_layers[i], (const char *)arg1, arg2);
        }
    } else {
        sctLayerSetFlags(&self->m_layers[arg3], (const char *)arg1, arg2);
    }
}

extern "C" void sctMapClearFlags(SctMap *self, int arg1, int arg2, int arg3)
{
    if (arg3 < 0) {
        for (int i = 0; i < 4; i++) {
            sctLayerClearFlags(&self->m_layers[i], (const char *)arg1, arg2);
        }
    } else {
        sctLayerClearFlags(&self->m_layers[arg3], (const char *)arg1, arg2);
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
