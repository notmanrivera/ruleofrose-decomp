#include "include_asm.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
struct HfmRect3 { float f[8]; } __attribute__((aligned(8)));
struct HfmObj3 {
    char pad[0x2AAE0];
    HfmRect3 prev;
    HfmRect3 pad2;
    HfmRect3 saved;
    HfmRect3 rect;
    int unk60;
    int unk64;
};
extern int D_002EF418[];
struct HfmRect { float f[8]; } __attribute__((aligned(8)));
struct HfmObj { char pad[0x2AB40]; HfmRect rect; };
extern "C" int func_001D19A8(...);
static inline int check_001D19A8(int arg0, int d)
{
    int ret = func_001D19A8(d, (*(int *)(arg0 + 0)));
    if (ret != 0) {
        (*(int *)((*(int *)(arg0 + 0xC)) + 0x2C)) = 1;
    }
    return ret;
}
extern "C" int func_0012A974(int, int);
extern "C" int func_0012A9EC(int, int);
extern int _vt$7HfmMain;
struct MagLifeBwnCtrl;
extern "C" void func_0012B7CC(MagLifeBwnCtrl *, int);
extern "C" void func_00143D7C(HfmObj3 *, HfmRect3 *, int);
struct HfmSub { u_long64 a; u_long64 b; };
struct HfmLocal { HfmSub sub; float f[4]; };
struct m2c_v200_10_i { char pad[512]; virtual void v1(); virtual int call(); };
struct m2c_v34_18_i { char pad[52]; virtual void v1(); virtual void v2(); virtual int call(); };
struct m2c_v34_20_i { char pad[52]; virtual void v1(); virtual void v2(); virtual void v3(); virtual int call(); };
extern "C" int func_001308BC(int);
extern int _vt$18MagLifeWindowDebug;
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int func_0012A6A8(...);
extern "C" int func_0012A6CC(...);
extern "C" int func_0012A6DC(...);
extern "C" int func_0012A71C(...);
extern "C" int func_0012A758(...);
extern "C" int func_0012A808(...);
extern "C" int func_0012A89C(...);
extern "C" int func_0012AB18(...);
extern "C" int func_0012BA54(...);
extern "C" int func_00215BB4(...);
extern int D_006FBD80;
extern int D_00727AE4;
extern int D_00727B0C;
extern int D_00727B1C;
extern int D_007B2580;

extern "C" void func_00143D3C(int arg0, HfmSub *arg1, int arg2, float f0, float f1, float f2, float f3)
{
    HfmLocal local;

    local.sub = *arg1;
    local.f[0] = f0;
    local.f[1] = f1;
    local.f[2] = f2;
    local.f[3] = f3;
    func_00143D7C((HfmObj3 *)arg0, (HfmRect3 *)&local, arg2);
}

extern "C" void func_00143D7C(HfmObj3 *arg0, HfmRect3 *arg1, int arg2)
{
    HfmRect3 *p = (HfmRect3 *)((int)arg0 + 0x2AB40);

    if (arg2 > 0) {
        arg0->saved = arg0->prev;
        arg0->rect = *arg1;
        arg0->unk64 = arg2;
        arg0->unk60 = 0;
        return;
    }
    arg0->rect = *arg1;
    arg0->prev = *p;
    arg0->unk64 = 0;
    arg0->unk60 = 0;
}

extern "C" void func_00143EEC(HfmObj *arg0, float *arg1, int arg2)
{
    HfmRect local = arg0->rect;
    local.f[0] += arg1[0];
    local.f[1] += arg1[1];
    local.f[2] += arg1[2];
    local.f[3] += arg1[3];
    local.f[4] += arg1[4];
    local.f[5] += arg1[5];
    local.f[6] += arg1[6];
    local.f[7] += arg1[7];
    func_00143D7C((HfmObj3 *)arg0, (HfmRect3 *)&local, arg2);
}

extern "C" void func_00143FD0(HfmObj3 *arg0)
{
    if (arg0->unk60 < arg0->unk64) {
        arg0->unk60++;
        if (arg0->unk60 < arg0->unk64) {
            float t = (float)arg0->unk60 / (float)arg0->unk64;
            arg0->prev.f[0] = arg0->saved.f[0] + (arg0->rect.f[0] - arg0->saved.f[0]) * t;
            arg0->prev.f[1] = arg0->saved.f[1] + (arg0->rect.f[1] - arg0->saved.f[1]) * t;
            arg0->prev.f[2] = arg0->saved.f[2] + (arg0->rect.f[2] - arg0->saved.f[2]) * t;
            arg0->prev.f[3] = arg0->saved.f[3] + (arg0->rect.f[3] - arg0->saved.f[3]) * t;
            arg0->prev.f[5] = arg0->saved.f[5] + (arg0->rect.f[5] - arg0->saved.f[5]) * t;
            arg0->prev.f[4] = arg0->saved.f[4] + (arg0->rect.f[4] - arg0->saved.f[4]) * t;
            arg0->prev.f[7] = arg0->saved.f[7] + (arg0->rect.f[7] - arg0->saved.f[7]) * t;
            arg0->prev.f[6] = arg0->saved.f[6] + (arg0->rect.f[6] - arg0->saved.f[6]) * t;
        } else {
            arg0->prev = arg0->rect;
        }
    }
}

// MagLifeWindowDebug's constructor (declared in mag/maglifewindow.h). Kept as
// an extern "C" function under the mangled name because it stores the vtable
// pointer by hand after calling the MagLifeWindow constructor.
extern "C" void __18MagLifeWindowDebug(int arg0)
{
    func_001308BC(arg0);
    M2C_FIELD(arg0, int *, 0x14) = (int)&_vt$18MagLifeWindowDebug;
}

extern "C" int func_00144244()
{
    int off = 0x2BD20;

    return func_0012BA54((int)&D_006FBD80 + off);
}

extern "C" void func_0014426C(int arg0, int arg1)
{
    int off = 0x2BD20;

    func_0012A6A8((int)&D_006FBD80 + off, arg0, arg1);
}

extern "C" int func_001442A4()
{
    int off = 0x2BD20;

    return func_0012A6CC((int)&D_006FBD80 + off);
}

extern "C" void func_001442CC(void) {
}

extern "C" int func_001442D4()
{
    return 0;
}


extern "C" int func_001442DC(int arg0)
{
    int off = 0x2BD20;

    return func_0012A6DC((int)&D_006FBD80 + off, arg0);
}

extern "C" int func_00144308(int arg0)
{
    int off = 0x2BD20;

    return func_0012A71C((int)&D_006FBD80 + off, arg0);
}

extern "C" void func_00144334(int arg0)
{
    int off = 0x2BD20;

    if (arg0 != 0) {
        return func_0012B7CC((MagLifeBwnCtrl *)((int)&D_006FBD80 + off), 0);
    }
    func_0012B7CC((MagLifeBwnCtrl *)((int)&D_006FBD80 + off), 2);
}

extern "C" int func_00144388()
{
    return D_00727B0C == 0;
}


extern "C" void func_00144398(int arg0)
{
    int off = 0x2BD20;

    func_00215BB4(arg0);
    func_0012A808((int)&D_006FBD80 + off, arg0);
}

extern "C" void func_001443D8(int arg0)
{
    int off = 0x2BD20;

    func_00215BB4(arg0);
    func_0012A89C((int)&D_006FBD80 + off, arg0);
}

extern "C" void func_00144418(int arg0)
{
    struct { float sp0; float sp4; float sp8; float spC; } stack;
    int off = 0x2BD20;
    float zero;
    float a;
    float b;
    float c;

    if (arg0 != 0) {
        zero = 0.0f;
        stack.sp0 = stack.sp4 = stack.sp8 = zero;
        stack.spC = 1.0f;
        func_0012A974((int)&D_006FBD80 + off, (int)&stack);
        a = stack.sp0;
        b = stack.sp4;
        c = stack.sp8;
        M2C_FIELD(arg0, float *, 8) = c;
        M2C_FIELD(arg0, float *, 4) = b;
        M2C_FIELD(arg0, float *, 0) = a;
    }
}

extern "C" void func_0014448C(int arg0)
{
    struct { float sp0; float sp4; float sp8; float spC; } stack;
    int off = 0x2BD20;
    float zero;
    float a;
    float b;
    float c;

    if (arg0 != 0) {
        zero = 0.0f;
        stack.sp0 = stack.sp4 = stack.sp8 = zero;
        stack.spC = 1.0f;
        func_0012A9EC((int)&D_006FBD80 + off, (int)&stack);
        a = stack.sp0;
        b = stack.sp4;
        c = stack.sp8;
        M2C_FIELD(arg0, float *, 8) = c;
        M2C_FIELD(arg0, float *, 4) = b;
        M2C_FIELD(arg0, float *, 0) = a;
    }
}

extern "C" void func_00144500(int arg0)
{
    int off = 0x2BD20;

    func_0012A758((int)&D_006FBD80 + off, arg0, 0, 0);
}

extern "C" void func_00144538()
{
    int off = 0x2BD20;

    func_0012AB18((int)&D_006FBD80 + off);
}

extern "C" void func_00144564(void) {
}

extern "C" float func_0014456C()
{
    return 10.0f;
}

extern "C" void func_0014457C(int arg0)
{
    int off = 0x2BD20;
    int addr = (int)&D_006FBD80 + off;

    if (arg0 != 0) {
        return func_0012B7CC((MagLifeBwnCtrl *)addr, 1);
    }
    func_0012B7CC((MagLifeBwnCtrl *)addr, 0);
}

extern "C" int func_001445C8()
{
    return 0;
}


extern "C" int func_001445D0()
{
    return 0;
}


INCLUDE_RODATA("asm/nonmatchings/unk/MagLifeWindowDebug", D_002EF238);























