#include "include_asm.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "mag/maglifebwn.h"
#include "unk/MagLifeWindowDebug.h"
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
static inline int check_001D19A8(int arg0, int d)
{
    int ret = func_001D19A8((GamMan *)d, (*(int *)(arg0 + 0)));
    if (ret != 0) {
        (*(int *)((*(int *)(arg0 + 0xC)) + 0x2C)) = 1;
    }
    return ret;
}
extern int _vt$7HfmMain;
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
extern "C" int func_0012AB18(...);
extern "C" int func_0012BA54(MagLifePC *self);
extern "C" void func_00215BB4(float *theVec);
extern MagScene D_006FBD80;

// The scene's BWN controller, which every debug hook below forwards to.
static inline MagLifeBwnCtrl *getBwnCtrl()
{
    MagScene *scene = &D_006FBD80;
    return (MagLifeBwnCtrl *)&scene->m_bwn_ctrl;
}
extern int D_00727AE4;
extern int D_00727B0C;
extern int D_00727B1C;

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
    return func_0012BA54((MagLifePC *)getBwnCtrl());
}

// func_0012A6A8 takes two arguments, but this hook passes its own second one
// on as a third ($a2), which the game's code does; hence the alias.
extern "C" void func_0012A6A8_3(MagLifeBwnCtrl *, int, int) asm("func_0012A6A8");
extern "C" void func_0014426C(int arg0, int arg1)
{
    func_0012A6A8_3(getBwnCtrl(), arg0, arg1);
}

extern "C" int func_001442A4()
{
    return func_0012A6CC(getBwnCtrl());
}

extern "C" void func_001442CC(void) {
}

extern "C" int func_001442D4()
{
    return 0;
}


extern "C" int func_001442DC(int arg0)
{
    return func_0012A6DC(getBwnCtrl(), arg0);
}

extern "C" void func_00144308(int arg0)
{
    return func_0012A71C(getBwnCtrl(), arg0);
}

extern "C" void func_00144334(int arg0)
{
    if (arg0 != 0) {
        return func_0012B7CC(getBwnCtrl(), 0);
    }
    func_0012B7CC(getBwnCtrl(), 2);
}

extern "C" int func_00144388()
{
    return D_00727B0C == 0;
}


extern "C" void func_00144398(int arg0)
{
    func_00215BB4((float *)arg0);
    func_0012A808(getBwnCtrl(), (MagBwnVec4 *)arg0);
}

extern "C" void func_001443D8(int arg0)
{
    func_00215BB4((float *)arg0);
    func_0012A89C(getBwnCtrl(), (MagBwnVec4 *)arg0);
}

extern "C" void func_00144418(float *arg0)
{
    MagBwnVec4 stack;
    float zero;
    float a;
    float b;
    float c;

    if (arg0 != 0) {
        zero = 0.0f;
        stack.x = stack.y = stack.z = zero;
        stack.w = 1.0f;
        func_0012A974(getBwnCtrl(), &stack);
        a = stack.x;
        b = stack.y;
        c = stack.z;
        arg0[2] = c;
        arg0[1] = b;
        arg0[0] = a;
    }
}

extern "C" void func_0014448C(float *arg0)
{
    MagBwnVec4 stack;
    float zero;
    float a;
    float b;
    float c;

    if (arg0 != 0) {
        zero = 0.0f;
        stack.x = stack.y = stack.z = zero;
        stack.w = 1.0f;
        func_0012A9EC(getBwnCtrl(), &stack);
        a = stack.x;
        b = stack.y;
        c = stack.z;
        arg0[2] = c;
        arg0[1] = b;
        arg0[0] = a;
    }
}

extern "C" void func_00144500(int arg0)
{
    func_0012A758(getBwnCtrl(), arg0, 0, 0);
}

extern "C" void func_00144538()
{
    func_0012AB18(getBwnCtrl());
}

extern "C" void func_00144564(void) {
}

extern "C" float func_0014456C()
{
    return 10.0f;
}

extern "C" void func_0014457C(int arg0)
{
    MagLifeBwnCtrl *addr = getBwnCtrl();

    if (arg0 != 0) {
        return func_0012B7CC(addr, 1);
    }
    func_0012B7CC(addr, 0);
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























