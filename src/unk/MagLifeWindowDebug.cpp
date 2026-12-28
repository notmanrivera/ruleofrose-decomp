#include "include_asm.h"
#include "game/gamman.h"
#include "mag/magsystem.h"
#include "mag/maglifebwn.h"
#include "unk/MagLifeWindowDebug.h"
#include "vtable.h"
extern "C" int __13MagLifeWindow(int);
extern int _vt$18MagLifeWindowDebug;
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int bwnCtrlIsBarking(MagLifePC *self);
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

extern "C" void sceneFadeFogDist(int arg0, const MagFogParam *arg1, int arg2, float f0, float f1, float f2, float f3)
{
    MagFogParam local;

    local.m_w[0] = arg1->m_w[0];
    local.m_w[1] = arg1->m_w[1];
    local.m_near = f0;
    local.m_min = f1;
    local.m_far = f2;
    local.m_max = f3;
    sceneFadeFog((MagScene *)arg0, &local, arg2);
}

extern "C" void sceneFadeFog(MagScene *arg0, MagFogParam *arg1, int arg2)
{
    MagFogParam *p = &arg0->m_fogBlock.m_to;

    if (arg2 > 0) {
        arg0->m_fogBlock.m_from = arg0->m_fogBlock.m_cur;
        arg0->m_fogBlock.m_to = *arg1;
        arg0->m_fogBlock.m_frames = arg2;
        arg0->m_fogBlock.m_frame = 0;
        return;
    }
    arg0->m_fogBlock.m_to = *arg1;
    arg0->m_fogBlock.m_cur = *p;
    arg0->m_fogBlock.m_frames = 0;
    arg0->m_fogBlock.m_frame = 0;
}

extern "C" void sceneAddFog(MagScene *arg0, float *arg1, int arg2)
{
    MagFogParam local = arg0->m_fogBlock.m_to;
    local.m_color[0] += arg1[0];
    local.m_color[1] += arg1[1];
    local.m_color[2] += arg1[2];
    local.m_color[3] += arg1[3];
    local.m_near += arg1[4];
    local.m_min += arg1[5];
    local.m_far += arg1[6];
    local.m_max += arg1[7];
    sceneFadeFog(arg0, &local, arg2);
}

extern "C" void sceneStepFog(MagScene *arg0)
{
    if (arg0->m_fogBlock.m_frame < arg0->m_fogBlock.m_frames) {
        arg0->m_fogBlock.m_frame++;
        if (arg0->m_fogBlock.m_frame < arg0->m_fogBlock.m_frames) {
            float t = (float)arg0->m_fogBlock.m_frame / (float)arg0->m_fogBlock.m_frames;
            arg0->m_fogBlock.m_cur.m_color[0] = arg0->m_fogBlock.m_from.m_color[0] + (arg0->m_fogBlock.m_to.m_color[0] - arg0->m_fogBlock.m_from.m_color[0]) * t;
            arg0->m_fogBlock.m_cur.m_color[1] = arg0->m_fogBlock.m_from.m_color[1] + (arg0->m_fogBlock.m_to.m_color[1] - arg0->m_fogBlock.m_from.m_color[1]) * t;
            arg0->m_fogBlock.m_cur.m_color[2] = arg0->m_fogBlock.m_from.m_color[2] + (arg0->m_fogBlock.m_to.m_color[2] - arg0->m_fogBlock.m_from.m_color[2]) * t;
            arg0->m_fogBlock.m_cur.m_color[3] = arg0->m_fogBlock.m_from.m_color[3] + (arg0->m_fogBlock.m_to.m_color[3] - arg0->m_fogBlock.m_from.m_color[3]) * t;
            arg0->m_fogBlock.m_cur.m_min = arg0->m_fogBlock.m_from.m_min + (arg0->m_fogBlock.m_to.m_min - arg0->m_fogBlock.m_from.m_min) * t;
            arg0->m_fogBlock.m_cur.m_near = arg0->m_fogBlock.m_from.m_near + (arg0->m_fogBlock.m_to.m_near - arg0->m_fogBlock.m_from.m_near) * t;
            arg0->m_fogBlock.m_cur.m_max = arg0->m_fogBlock.m_from.m_max + (arg0->m_fogBlock.m_to.m_max - arg0->m_fogBlock.m_from.m_max) * t;
            arg0->m_fogBlock.m_cur.m_far = arg0->m_fogBlock.m_from.m_far + (arg0->m_fogBlock.m_to.m_far - arg0->m_fogBlock.m_from.m_far) * t;
        } else {
            arg0->m_fogBlock.m_cur = arg0->m_fogBlock.m_to;
        }
    }
}

// MagLifeWindowDebug's constructor (declared in mag/maglifewindow.h). Kept as
// an extern "C" function under the mangled name because it stores the vtable
// pointer by hand after calling the MagLifeWindow constructor.
extern "C" void __18MagLifeWindowDebug(int arg0)
{
    __13MagLifeWindow(arg0);
    SET_VTABLE(arg0, 0x14, &_vt$18MagLifeWindowDebug);
}

extern "C" int func_00144244()
{
    return bwnCtrlIsBarking((MagLifePC *)getBwnCtrl());
}

// bwnCtrlDamage takes two arguments, but this hook passes its own second one
// on as a third ($a2), which the game's code does; hence the alias.
extern "C" void func_0012A6A8_3(MagLifeBwnCtrl *, int, int) asm("bwnCtrlDamage");
extern "C" void func_0014426C(int arg0, int arg1)
{
    func_0012A6A8_3(getBwnCtrl(), arg0, arg1);
}

extern "C" int func_001442A4()
{
    return bwnCtrlIsInDamage(getBwnCtrl());
}

extern "C" void func_001442CC(void *) {
}

extern "C" int func_001442D4()
{
    return 0;
}


extern "C" int func_001442DC(int arg0)
{
    return bwnCtrlIsBiting(getBwnCtrl(), arg0);
}

extern "C" void func_00144308(int arg0)
{
    return bwnCtrlUnbite(getBwnCtrl(), arg0);
}

extern "C" void func_00144334(int arg0)
{
    if (arg0 != 0) {
        return bwnCtrlSetLevel(getBwnCtrl(), 0);
    }
    bwnCtrlSetLevel(getBwnCtrl(), 2);
}

extern "C" int func_00144388()
{
    return D_00727B0C == 0;
}


extern "C" void func_00144398(float *arg0)
{
    func_00215BB4(arg0);
    bwnCtrlSetPos(getBwnCtrl(), (MagBwnVec4 *)arg0);
}

extern "C" void func_001443D8(float *arg0)
{
    func_00215BB4(arg0);
    bwnCtrlSetRot(getBwnCtrl(), (MagBwnVec4 *)arg0);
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
        bwnCtrlGetPos(getBwnCtrl(), &stack);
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
        bwnCtrlGetRot(getBwnCtrl(), &stack);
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
    bwnCtrlSetFind(getBwnCtrl(), arg0, 0, 0);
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
        return bwnCtrlSetLevel(addr, 1);
    }
    bwnCtrlSetLevel(addr, 0);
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























