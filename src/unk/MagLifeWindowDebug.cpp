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
extern "C" void mimuPrintVec(float *theVec);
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

extern "C" void sceneFadeFogDist(int scenePtr, const MagFogParam *baseParam, int frames, float nearDist, float minDist, float farDist, float maxDist)
{
    MagFogParam local;

    local.m_w[0] = baseParam->m_w[0];
    local.m_w[1] = baseParam->m_w[1];
    local.m_near = nearDist;
    local.m_min = minDist;
    local.m_far = farDist;
    local.m_max = maxDist;
    sceneFadeFog((MagScene *)scenePtr, &local, frames);
}

extern "C" void sceneFadeFog(MagScene *scene, MagFogParam *fogParam, int frames)
{
    MagFogParam *toFog = &scene->m_fogBlock.m_to;

    if (frames > 0) {
        scene->m_fogBlock.m_from = scene->m_fogBlock.m_cur;
        scene->m_fogBlock.m_to = *fogParam;
        scene->m_fogBlock.m_frames = frames;
        scene->m_fogBlock.m_frame = 0;
        return;
    }
    scene->m_fogBlock.m_to = *fogParam;
    scene->m_fogBlock.m_cur = *toFog;
    scene->m_fogBlock.m_frames = 0;
    scene->m_fogBlock.m_frame = 0;
}

extern "C" void sceneAddFog(MagScene *scene, float *deltas, int frames)
{
    MagFogParam local = scene->m_fogBlock.m_to;
    local.m_color[0] += deltas[0];
    local.m_color[1] += deltas[1];
    local.m_color[2] += deltas[2];
    local.m_color[3] += deltas[3];
    local.m_near += deltas[4];
    local.m_min += deltas[5];
    local.m_far += deltas[6];
    local.m_max += deltas[7];
    sceneFadeFog(scene, &local, frames);
}

extern "C" void sceneStepFog(MagScene *scene)
{
    if (scene->m_fogBlock.m_frame < scene->m_fogBlock.m_frames) {
        scene->m_fogBlock.m_frame++;
        if (scene->m_fogBlock.m_frame < scene->m_fogBlock.m_frames) {
            float lerpRatio = (float)scene->m_fogBlock.m_frame / (float)scene->m_fogBlock.m_frames;
            scene->m_fogBlock.m_cur.m_color[0] = scene->m_fogBlock.m_from.m_color[0] + (scene->m_fogBlock.m_to.m_color[0] - scene->m_fogBlock.m_from.m_color[0]) * lerpRatio;
            scene->m_fogBlock.m_cur.m_color[1] = scene->m_fogBlock.m_from.m_color[1] + (scene->m_fogBlock.m_to.m_color[1] - scene->m_fogBlock.m_from.m_color[1]) * lerpRatio;
            scene->m_fogBlock.m_cur.m_color[2] = scene->m_fogBlock.m_from.m_color[2] + (scene->m_fogBlock.m_to.m_color[2] - scene->m_fogBlock.m_from.m_color[2]) * lerpRatio;
            scene->m_fogBlock.m_cur.m_color[3] = scene->m_fogBlock.m_from.m_color[3] + (scene->m_fogBlock.m_to.m_color[3] - scene->m_fogBlock.m_from.m_color[3]) * lerpRatio;
            scene->m_fogBlock.m_cur.m_min = scene->m_fogBlock.m_from.m_min + (scene->m_fogBlock.m_to.m_min - scene->m_fogBlock.m_from.m_min) * lerpRatio;
            scene->m_fogBlock.m_cur.m_near = scene->m_fogBlock.m_from.m_near + (scene->m_fogBlock.m_to.m_near - scene->m_fogBlock.m_from.m_near) * lerpRatio;
            scene->m_fogBlock.m_cur.m_max = scene->m_fogBlock.m_from.m_max + (scene->m_fogBlock.m_to.m_max - scene->m_fogBlock.m_from.m_max) * lerpRatio;
            scene->m_fogBlock.m_cur.m_far = scene->m_fogBlock.m_from.m_far + (scene->m_fogBlock.m_to.m_far - scene->m_fogBlock.m_from.m_far) * lerpRatio;
        } else {
            scene->m_fogBlock.m_cur = scene->m_fogBlock.m_to;
        }
    }
}

// MagLifeWindowDebug's constructor (declared in mag/maglifewindow.h). Kept as
// an extern "C" function under the mangled name because it stores the vtable
// pointer by hand after calling the MagLifeWindow constructor.
extern "C" void __18MagLifeWindowDebug(int window)
{
    __13MagLifeWindow(window);
    SET_VTABLE(window, 0x14, &_vt$18MagLifeWindowDebug);
}

extern "C" int bwnIsBarking()
{
    return bwnCtrlIsBarking((MagLifePC *)getBwnCtrl());
}

// bwnCtrlDamage takes two arguments, but this hook passes its own second one
// on as a third ($a2), which the game's code does; hence the alias.
extern "C" void bwnCtrlDamage_3(MagLifeBwnCtrl *, int, int) asm("bwnCtrlDamage");
extern "C" void bwnDamage(int dmgKind, int dmgAmount)
{
    bwnCtrlDamage_3(getBwnCtrl(), dmgKind, dmgAmount);
}

extern "C" int bwnIsInDamage()
{
    return bwnCtrlIsInDamage(getBwnCtrl());
}

extern "C" void func_001442CC(void *) {
}

extern "C" int func_001442D4()
{
    return 0;
}


extern "C" int bwnIsBiting(int biteType)
{
    return bwnCtrlIsBiting(getBwnCtrl(), biteType);
}

extern "C" void bwnUnbite(int unbiteMode)
{
    return bwnCtrlUnbite(getBwnCtrl(), unbiteMode);
}

extern "C" void bwnSetAuto(int enableAuto)
{
    if (enableAuto != 0) {
        return bwnCtrlSetLevel(getBwnCtrl(), 0);
    }
    bwnCtrlSetLevel(getBwnCtrl(), 2);
}

extern "C" int func_00144388()
{
    return D_00727B0C == 0;
}


extern "C" void bwnSetPos(float *posVec)
{
    mimuPrintVec(posVec);
    bwnCtrlSetPos(getBwnCtrl(), (MagBwnVec4 *)posVec);
}

extern "C" void bwnSetRot(float *rotVec)
{
    mimuPrintVec(rotVec);
    bwnCtrlSetRot(getBwnCtrl(), (MagBwnVec4 *)rotVec);
}

extern "C" void bwnGetPos(float *outPos)
{
    MagBwnVec4 stack;
    float zero;
    float posX;
    float posY;
    float posZ;

    if (outPos != 0) {
        zero = 0.0f;
        stack.x = stack.y = stack.z = zero;
        stack.w = 1.0f;
        bwnCtrlGetPos(getBwnCtrl(), &stack);
        posX = stack.x;
        posY = stack.y;
        posZ = stack.z;
        outPos[2] = posZ;
        outPos[1] = posY;
        outPos[0] = posX;
    }
}

extern "C" void bwnGetRot(float *outRot)
{
    MagBwnVec4 stack;
    float zero;
    float rotX;
    float rotY;
    float rotZ;

    if (outRot != 0) {
        zero = 0.0f;
        stack.x = stack.y = stack.z = zero;
        stack.w = 1.0f;
        bwnCtrlGetRot(getBwnCtrl(), &stack);
        rotX = stack.x;
        rotY = stack.y;
        rotZ = stack.z;
        outRot[2] = rotZ;
        outRot[1] = rotY;
        outRot[0] = rotX;
    }
}

extern "C" void bwnSetFind(int findTarget)
{
    bwnCtrlSetFind(getBwnCtrl(), findTarget, 0, 0);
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

extern "C" void bwnSetScripted(int isScripted)
{
    MagLifeBwnCtrl *addr = getBwnCtrl();

    if (isScripted != 0) {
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























