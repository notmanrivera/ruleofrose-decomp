#include "include_asm.h"
#include "unk/WrdSrv.h"
#include "sdk/string.h"
extern "C" int func_0016AD94();
extern "C" void func_00237340(float (*)[4]);
extern "C" void func_00237A40(float (*)[4], float (*)[4], float *);
extern "C" int func_002268B0(int, float (*)[4]);
struct Vec4_17BA54 { float v[4]; } ALIGNED(8);
extern "C" SctCell *func_0017C994(SctLayer *, void *, SctCell *, float, float);
extern "C" void func_0017E4D0(SctLayer *, int, int);
extern "C" void func_0017C2C0(SctMap *);
struct SctLayerDtorStub_17C14C {
    char pad[20];
    virtual void dtor(int) throw();
}; // SctLayerDtorStub_17C14C
extern "C" void X_free__9BedMemoryPv_17C2C0(void *, void *) asm("free__9BedMemoryPv");
extern "C" int func_0017C7B0(void *);
extern "C" void func_0017C58C(SctLayer *) throw();
extern "C" void func_0017E464(SctLayer *, int, int);

extern int _vt$8SctLayer;
extern int D_006E9800;

extern "C" void *X_alloc__9BedMemoryii(void *, int, int) asm("alloc__9BedMemoryii");
extern "C" void __builtin_delete(void *);
extern "C" int func_0017C3F0(SctMapHeader *);
extern "C" void func_0017C60C(SctLayer *, void *, int);
extern "C" void func_0017C754(SctLayer *);

extern "C" void func_0017B7CC(const float *arg0, float *arg1, const float *arg2)
{
    arg1[0] = arg0[0x34 / 4] * ((float)func_0016AD94() / 255.0f);
    arg1[1] = arg0[0x2C / 4] - arg0[0x40 / 4];
    arg1[2] = arg0[0x34 / 4] * ((float)func_0016AD94() / 255.0f);
    arg1[3] = arg0[0x34 / 4] + arg0[0x34 / 4] * 0.5f * ((float)func_0016AD94() / 255.0f);
    float x = arg1[0];
    register float w PS2_REG("$f0") = arg2[2] - arg2[0];
    if (w <= x) {
        float nx;
        do {
            nx = x - w;
            x = nx;
        } while (w <= nx);
        arg1[0] = nx;
    }
    float z = arg1[2];
    float h = arg2[3] - arg2[1];
    if (h <= z) {
        float nz;
        do {
            nz = z - h;
            z = nz;
        } while (h <= nz);
        arg1[2] = nz;
    }
}

extern "C" void func_0017B918(const char *arg0, float *arg1, const float *arg2)
{
    register float c PS2_REG("$f20") = 255.0f;
    float s = *(const float *)(arg0 + 0x34) * *(const float *)(arg0 + 0x54);
    float r0 = (float)func_0016AD94();
    *(int *)(arg1 + 1) = 0;
    arg1[0] = s * (r0 / c);
    arg1[2] = s * ((float)func_0016AD94() / c);
    arg1[3] = s + s * 0.5f * ((float)func_0016AD94() / c);
    float x = arg1[0];
    s = arg2[2] - arg2[0];
    if (s <= x) {
        float nx;
        do {
            nx = x - s;
            x = nx;
        } while (s <= nx);
        arg1[0] = nx;
    }
    float z = arg1[2];
    s = arg2[3] - arg2[1];
    if ((arg2[3] - arg2[1]) <= z) {
        float nz;
        do {
            nz = z - s;
            z = nz;
        } while (s <= nz);
        arg1[2] = nz;
    }
}

extern "C" int func_0017BA54(const SctCell *arg0, const float *arg1, int arg2)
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

INCLUDE_ASM("asm/nonmatchings/unk/SctLayer", func_0017BB50);

extern "C" void func_0017C0F0(SctMap *self)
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
    func_0017C2C0(self);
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
        int size = func_0017C3F0(hdr);
        SctMapHeader *buf = (SctMapHeader *)X_alloc__9BedMemoryii(&D_006E9800, size, -1);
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
            func_0017C60C(&self->m_layers[i], (char *)data + off, 0);
        }
    }
    return 1;
}

extern "C" void func_0017C2C0(SctMap *self)
{
    for (int i = 0; i < 4; i++) {
        func_0017C754(&self->m_layers[i]);
    }
    if ((self->m_flags & 2) && self->m_data != 0) {
        X_free__9BedMemoryPv_17C2C0(&D_006E9800, self->m_data);
    }
    self->m_data = 0;
    self->m_flags = 0;
}

extern "C" void func_0017C340(SctMap *self, void *arg1, SctCell **arg2, int arg3, float fparg0, float fparg1)
{
    int i;
    if (arg3 == 0) {
        for (i = 3; i >= 0; i--) {
            arg2[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        arg2[i] = func_0017C994(&self->m_layers[i], arg1, arg2[i], fparg0, fparg1);
    }
}

extern "C" int func_0017C3F0(SctMapHeader *hdr)
{
    int size = 0x20;
    for (int i = 0; i < 4; i++) {
        int off = hdr->m_layerOff[i];
        if (off != 0) {
            size += func_0017C7B0((char *)hdr + off);
        }
    }
    return size;
}

extern "C" void func_0017C45C(SctMap *self, int arg1, int arg2, int arg3)
{
    if (arg3 < 0) {
        for (int i = 0; i < 4; i++) {
            func_0017E464(&self->m_layers[i], arg1, arg2);
        }
    } else {
        func_0017E464(&self->m_layers[arg3], arg1, arg2);
    }
}

extern "C" void func_0017C4F4(SctMap *self, int arg1, int arg2, int arg3)
{
    if (arg3 < 0) {
        for (int i = 0; i < 4; i++) {
            func_0017E4D0(&self->m_layers[i], arg1, arg2);
        }
    } else {
        func_0017E4D0(&self->m_layers[arg3], arg1, arg2);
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
