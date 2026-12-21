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
extern "C" SctCell *func_0017C994(SctLayer *, const float *, SctCell *, float, float);   // unk/WrdSrv.cpp
extern "C" void func_0017E4D0(SctLayer *, const char *, int);   // unk/WrdSrv.cpp
extern "C" void release__6SctMap(SctMap *);
struct SctLayerDtorStub_17C14C {
    char pad[20];
    virtual void dtor(int) throw();
}; // SctLayerDtorStub_17C14C
extern "C" int func_0017C7B0(SctLayerHeader *);
extern "C" void func_0017C58C(SctLayer *) throw();
extern "C" void func_0017E464(SctLayer *, const char *, int);   // unk/WrdSrv.cpp

extern int _vt$8SctLayer;
extern BedMemory D_006E9800;

extern "C" int calcSize__6SctMapP12SctMapHeader(SctMapHeader *);
extern "C" int func_0017C60C(SctLayer *, SctLayerHeader *, int);   // unk/WrdSrv.cpp
extern "C" void func_0017C754(SctLayer *);

extern "C" void func_0017B7CC(const EffWater3 *arg0, EffVec4 *arg1, const EffWater3Entry *arg2)
{
    arg1->x = arg0->m_unk34 * ((float)effRand() / 255.0f);
    arg1->y = arg0->m_minY - arg0->m_unk40;
    arg1->z = arg0->m_unk34 * ((float)effRand() / 255.0f);
    arg1->w = arg0->m_unk34 + arg0->m_unk34 * 0.5f * ((float)effRand() / 255.0f);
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

extern "C" void func_0017B918(const EffWater3 *arg0, EffVec4 *arg1, const EffWater3Entry *arg2)
{
    register float c PS2_REG("$f20") = 255.0f;
    float s = arg0->m_unk34 * arg0->m_unk54;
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

extern "C" int func_0017BA54(const SctCell *arg0, const float *arg1, I3dViewState *arg2)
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

// NON_MATCHING: 51/360 differ, 53 edits
#ifdef NON_MATCHING
extern "C" const EffVec4A8 D_002F3070;

void effApplyAmbient(float *);        // unk/Eff0.cpp
extern "C" void func_0016FC74(float *);
extern "C" void func_00237818(float (*)[4], float (*)[4], float);

extern "C" unsigned long long *func_0017BB50(EffWater3 *arg0, unsigned long long *arg1, EffWater3Entry *arg2)
{
    EffVec4A8 color = { arg0->m_unk44, arg0->m_unk44, arg0->m_unk44, arg0->m_unk48 };
    effApplyAmbient(&color.x);

    DogEntityEx *cam = &D_00298E08->m_soundTransform;
    cam->transform();

    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    func_0016FC74((float *)&mat);

    EffVec4A8 scale = { arg0->m_unk3C, arg0->m_unk40, 1.0f, 1.0f };
    func_00237A40(mat.m, mat.m, &scale.x);

    EffVec4A8 uv = D_002F3070;
    int idx = -1;
    EffVec4 *drop = arg2->m_drops;
    for (register int i PS2_REG("$21") = 7; i >= 0; i--, drop++) {
        register float rx PS2_REG("$f0") = drop->x;
        rx += arg2->m_header.x;
        mat.m[3][0] = rx;
        register float ry PS2_REG("$f0") = drop->y;
        ry += arg0->m_unk40 * 0.5f;
        mat.m[3][1] = ry;
        register float rz PS2_REG("$f0") = drop->z;
        rz += arg2->m_header.y;
        mat.m[3][2] = rz;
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
            register float x2 PS2_REG("$f0") = mat.m[3][0];
            x2 -= arg2->m_header.z - arg2->m_header.x;
            mat.m[3][0] = x2;
            register float step PS2_REG("$f0") = drop->w;
            mat.m[3][2] += step;
        }
    }

    if (arg0->m_unk4C > 0.0f) {
        color.w = arg0->m_unk4C;
        uv.x = 0.0f;
        uv.y = 0.0f;
        uv.z = 1.0f;
        uv.w = 0.125f;
        arg1 = func_0021E488(arg1, &uv.x);

        register EffVec4 *ripple PS2_REG("$18") = arg2->m_ripples;
        for (int i = 3; i >= 0; i--, ripple++) {
            func_00237340(mat.m);
            func_00237818(mat.m, mat.m, 1.57079615f);
            scale.x = scale.y = (arg0->m_unk50 * ripple->y) / -3.0f;
            func_00237A40(mat.m, mat.m, &scale.x);
            register float rx PS2_REG("$f0") = ripple->x;
            rx += arg2->m_header.x;
            mat.m[3][0] = rx;
            register float ry PS2_REG("$f0") = ripple->y;
            ry += arg0->m_maxY;
            mat.m[3][1] = ry;
            register float rz PS2_REG("$f0") = ripple->z;
            rz += arg2->m_header.y;
            mat.m[3][2] = rz;
            while (mat.m[3][2] < arg2->m_header.w) {
                while (mat.m[3][0] < arg2->m_header.z) {
                    arg1 = func_0021E690(func_0021E428(arg1, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                    mat.m[3][0] += ripple->w;
                }
                register float x2 PS2_REG("$f0") = mat.m[3][0];
                x2 -= arg2->m_header.z - arg2->m_header.x;
                mat.m[3][0] = x2;
                register float step PS2_REG("$f0") = ripple->w;
                mat.m[3][2] += step;
            }
        }
    }

    if (arg0->m_unk58 > 0.0f) {
        color.w = arg0->m_unk58;
        uv.x = 0.0f;
        uv.y = 0.125f;
        uv.z = 1.0f;
        uv.w = 0.25f;
        arg1 = func_0021E488(arg1, &uv.x);

        EffVec4 *ripple = arg2->m_ripples;
        for (int i = 3; i >= 0; i--, ripple++) {
            scale.x = scale.y = (arg0->m_unk5C * arg0->m_unk50 * ripple->y) / -3.0f;
            DogEntityEx *cam2 = &D_00298E08->m_soundTransform;
            cam2->transform();
            func_00237A40(mat.m, cam2->m_mat, &scale.x);
            register float rx PS2_REG("$f0") = ripple->x;
            rx += arg2->m_header.x;
            mat.m[3][0] = rx;
            register float ry PS2_REG("$f0") = ripple->y;
            ry += arg0->m_maxY;
            ry -= 1.0f;
            mat.m[3][1] = ry;
            register float rz PS2_REG("$f0") = ripple->z;
            rz += arg2->m_header.y;
            mat.m[3][2] = rz;
            while (mat.m[3][2] < arg2->m_header.w) {
                while (mat.m[3][0] < arg2->m_header.z) {
                    arg1 = func_0021E690(func_0021E428(arg1, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color.x);
                    mat.m[3][0] += ripple->w;
                }
                register float x2 PS2_REG("$f0") = mat.m[3][0];
                x2 -= arg2->m_header.z - arg2->m_header.x;
                mat.m[3][0] = x2;
                register float step PS2_REG("$f0") = ripple->w;
                mat.m[3][2] += step;
            }
        }
    }

    return arg1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/SctLayer", func_0017BB50);
#endif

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
        func_0017C58C(p++);
        n--;
    } while (n != -1);
    self->m_flags = 0;
    self->m_data = 0;
}

extern "C" void func_0017C14C(SctMap *self, int arg1)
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

extern "C" int func_0017C1F4(SctMap *self, SctMapHeader *hdr, int copy)
{
    if (copy != 0) {
        int size = calcSize__6SctMapP12SctMapHeader(hdr);
        SctMapHeader *buf = (SctMapHeader *)D_006E9800.alloc(size, -1);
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
            func_0017C60C(&self->m_layers[i], (SctLayerHeader *)((char *)data + off), 0);
        }
    }
    return 1;
}

extern "C" void release__6SctMap(SctMap *self)
{
    for (int i = 0; i < 4; i++) {
        func_0017C754(&self->m_layers[i]);
    }
    if ((self->m_flags & 2) && self->m_data != 0) {
        D_006E9800.free(self->m_data);
    }
    self->m_data = 0;
    self->m_flags = 0;
}

extern "C" void func_0017C340(SctMap *self, float *thePos, SctCell **arg2, int arg3, float fparg0, float fparg1)
{
    int i;
    if (arg3 == 0) {
        for (i = 3; i >= 0; i--) {
            arg2[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        arg2[i] = func_0017C994(&self->m_layers[i], thePos, arg2[i], fparg0, fparg1);
    }
}

extern "C" int calcSize__6SctMapP12SctMapHeader(SctMapHeader *hdr)
{
    int size = 0x20;
    for (int i = 0; i < 4; i++) {
        int off = hdr->m_layerOff[i];
        if (off != 0) {
            size += func_0017C7B0((SctLayerHeader *)((char *)hdr + off));
        }
    }
    return size;
}

extern "C" void func_0017C45C(SctMap *self, int arg1, int arg2, int arg3)
{
    if (arg3 < 0) {
        for (int i = 0; i < 4; i++) {
            func_0017E464(&self->m_layers[i], (const char *)arg1, arg2);
        }
    } else {
        func_0017E464(&self->m_layers[arg3], (const char *)arg1, arg2);
    }
}

extern "C" void func_0017C4F4(SctMap *self, int arg1, int arg2, int arg3)
{
    if (arg3 < 0) {
        for (int i = 0; i < 4; i++) {
            func_0017E4D0(&self->m_layers[i], (const char *)arg1, arg2);
        }
    } else {
        func_0017E4D0(&self->m_layers[arg3], (const char *)arg1, arg2);
    }
}

extern "C" void func_0017C58C(SctLayer *self)
{
    self->m_vtbl = &_vt$8SctLayer;
    self->m_flags = 0;
    self->m_layer = 0;
    self->m_groups = 0;
    self->m_cells = 0;
    self->m_areas = 0;
}

extern "C" void SctLayer_dtor(SctLayer *self, int flags) asm("SctLayer__vfunc_01");
extern "C" void SctLayer_dtor(SctLayer *self, int flags)
{
    self->m_vtbl = &_vt$8SctLayer;
    func_0017C754(self);
    if (flags & 1) {
        return __builtin_delete(self);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/SctLayer", D_002F3070);
