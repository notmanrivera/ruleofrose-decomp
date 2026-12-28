#include "include_asm.h"
#include "mag/magscene.h"
#include "m2c.h"
#include "unk/EffBreath2Prim.h"
#include "unk/EffLight2.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "mw/i3d.h"
#include "unk/EffMan.h"
#include "mw/i3dbuild.h"
#include "dog/dogcamera.h"

// Moves the camera, as an inline would: the values are read before the stores.
static inline void effCamSetPos(DogCamera *cam, float x, float y, float z)
{
    cam->m_pos.m_x = x;
    cam->m_pos.m_y = y;
    cam->m_pos.m_z = z;
    cam->m_dirty = 1;
}

extern "C" void func_002373A8(void *, void *, void *);

struct Param_f55c { float *sp10; float sp14; float sp18; float sp1C; int sp20; int sp24; unsigned long long *sp28; };



void effApplyAmbient(float *);        // unk/Eff0.cpp

struct Bg8Pair { long long a, b; };
extern const float s_effBreathGroundScales[4];
extern const float s_effBreathGroundAlphas[4];
extern const int s_effBreathGroundDelays[4];
extern "C" unsigned long long *breath2DrawGround(EffBreath2Ground *, Param_f55c *);



struct Mat4_fda0 { EffVec4A8 x, y, z, w; };

class MagScene;
// mag/magscenecamera.h declares these; not included, it clashes with the
// local i3d declarations in this file.
extern "C" int getCameraMode__8MagScenePi(MagScene *, int *);
extern "C" void setCameraMode__8MagSceneiiPi(MagScene *, int, int, int *);
extern "C" void effCameraAnimApply(EffCameraAnim1 *, EffCamAnimFrame *);
extern BedMemory g_bedMemory;
int effRand();                        // unk/Eff0.cpp

extern "C" int init__10EffBreath2P7Eff0Arg(EffBreath2 *arg0, EffBreath2Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_posPtr = arg1->m_posPtr;
    arg0->m_dirPtr = arg1->m_dirPtr;
    arg0->m_life = arg1->m_life;
    arg0->m_speed = arg1->m_speed;
    arg0->m_lift = arg1->m_lift;
    arg0->m_unk34 = arg1->m_unk20;
    arg0->m_color = arg1->m_color;
    int rnd = effRand();
    arg0->m_frame = 0;
    arg0->m_unk50 = rnd;
    return 1;
}

extern "C" int liveExec__10EffBreath2(EffBreath2 *arg0)
{
    int frame = arg0->m_frame + 1;
    arg0->m_frame = frame;
    if ((0xDA >> (frame & 7)) & 1) {
        EffVec4A8 dir;
        EffVec4A8 tmp;
        float mat[4][4] __attribute__((aligned(8)));
        EffBreath2PrimArg param;
        float rx = (0.26179937f - ((float)effRand() * 0.52359879f) / 255.0f) / arg0->m_speed;
        float ry = (0.26179937f - ((float)effRand() * 0.52359879f) / 255.0f) / arg0->m_speed;
        float *src = (float *)arg0->m_dirPtr;
        tmp.x = src[0];
        tmp.y = src[1];
        tmp.z = src[2];
        tmp.w = 0.0f;
        dir = tmp;
        func_00237340(mat);
        func_00237818(mat, mat, rx);
        func_00237848((float (*)[4])mat[0], (float (*)[4])mat[0], ry);
        func_002373A8(&tmp, mat, &dir);
        param.m_kind = 0xB;
        param.m_delay = 0;
        param.m_speed = arg0->m_speed;
        param.m_lift = arg0->m_lift;
        param.m_unk30 = arg0->m_unk34;
        param.m_pos = *(EffVec3 *)arg0->m_posPtr;
        *(EffVec3 *)&param.m_dirX = *(EffVec3 *)&tmp;
        param.m_color = arg0->m_color;
        param.m_uvHalf = arg0->m_frame & 1;
        effSpawn((EffMan *)((g_effScene->m_eff_man)), &param);
    }
    if ((unsigned int)arg0->m_frame < (unsigned int)arg0->m_life) {
        if (!(arg0->m_flags & 2)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int init__14EffBreath2PrimP7Eff0Arg(EffBreath2Prim *arg0, EffBreath2PrimArg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
    arg0->m_posW = 1.0f;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    arg0->m_vel.x = arg1->m_dirX * 7.5f * arg1->m_speed;
    arg0->m_vel.y = arg1->m_dirY * 7.5f * arg1->m_speed;
    arg0->m_vel.z = arg1->m_dirZ * 7.5f * arg1->m_speed;
    arg0->m_unk4C = 0;
    arg0->m_unk50 = arg1->m_unk30;
    arg0->m_lift = arg1->m_lift;
    arg0->m_uvHalf = arg1->m_uvHalf;
    arg0->m_size += 5.0f;
    return 1;
}

// Slows the puff down sideways (an inline method in the game).
static inline void effBreath2Damp(EffBreath2Prim *p, float s)
{
    p->m_vel.x *= s;
    p->m_vel.z *= s;
}
extern "C" int EffBreath2Prim__vfunc_05(EffBreath2Prim *arg0)
{
    func_002373D8(&arg0->m_pos.x, &arg0->m_pos.x, &arg0->m_vel.x);
    if (arg0->m_pos.y > 0.0f) {
        return 0;
    }
    float drag = 1.0f - arg0->m_lift * 0.025f;
    drag = drag > 1.0f ? 1.0f : drag;
    effBreath2Damp(arg0, drag);
    arg0->m_vel.y += arg0->m_lift * 0.5f;
    arg0->m_size += 2.5f;
    return 1;
}

extern "C" void EffBreath2Prim__vfunc_08(EffBreath2Prim *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    EffMat4 mat;
    EffVec4A8 color;
    EffVec4A8 vec;
    DogCamera *cam = g_effScene->getCamera();
    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;
    color = *(EffVec4A8 *)&arg0->m_color;
    arg3 = func_0021B550(func_0021B5A0(arg3, arg1->m_curStage), 0x42, 0x44);
    arg3 = func_0021B4F8(arg3, func_0021B260(arg2, 0));
    {
        EffVec4A8 tmp;
        tmp.x = (float)arg0->m_uvHalf * 0.5f;
        tmp.y = 0.0f;
        tmp.z = (float)(arg0->m_uvHalf + 1) * 0.5f;
        tmp.w = 1.0f;
        vec = tmp;
    }
    arg3 = func_0021E488(func_0021E5A0(arg3, arg1->m_curStage, 1), &vec.x);
    {
        EffVec4A8 tmp;
        tmp.x = arg0->m_size;
        tmp.y = arg0->m_size;
        tmp.z = 1.0f;
        tmp.w = 1.0f;
        vec = tmp;
    }
    func_00237A40(mat.m, mat.m, &vec.x);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, arg0->m_zDepth);
    func_0021E688(func_0021E690(func_0021E428(arg3, mat.m), (const u_long128 *)&arg0->m_pos, (const u_long128 *)&color));
}

extern "C" void updateZDepth__14EffBreath2Prim(EffBreath2Prim *arg0)
{
    arg0->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_pos);
}

extern "C" int EffBreath2Ground__vfunc_02(EffBreath2Ground *arg0, EffBreath2GroundArg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_flags = (unsigned short)(arg0->m_flags | 0x10);
    arg0->m_x = arg1->m_x;
    arg0->m_y = arg1->m_y - 2.0f;
    arg0->m_z = arg1->m_z;
    arg0->m_w = 1.0f;
    arg0->m_scale = arg1->m_scale;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    int min_life = 0x11;
    arg0->m_life = min_life;
    int life = arg1->m_life;
    arg0->m_age = 0;
    if (life < min_life) {
        life = min_life;
    }
    arg0->m_life = life;
    for (int i = 0; i < 4; i++) {
        arg0->m_parts[i].m_pos[0] = arg0->m_scale * (effRand() / 255.0f * 1.2f - 0.6f);
        arg0->m_parts[i].m_pos[1] = arg0->m_scale * (effRand() / 255.0f * 1.2f - 0.6f);
        arg0->m_parts[i].m_rot = effRand() * 360.0f / 255.0f * 3.14159265f / 180.0f;
    }
    arg0->m_parts[0].m_pos[0] = arg0->m_parts[0].m_pos[1] = 0.0f;
    return 1;
}

extern "C" int liveExec__16EffBreath2Ground(EffBreath2Ground *arg0)
{
    if (++arg0->m_age >= arg0->m_life) {
        return 0;
    }
    if (arg0->m_flags & 2) {
        int v = arg0->m_life - 0xF;
        if (arg0->m_age < v) {
            arg0->m_age = v;
        }
    }
    return 1;
}

extern "C" void renderMain__16EffBreath2GroundPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBreath2Ground *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    struct { int sp0[4]; EffBreath2GroundPart *sp10; float sp14; float sp18; float sp1C; int sp20; EffRenderParam *sp24; unsigned long long *sp28; } stack;
    int var_s4;
    unsigned long long *temp_s0;
    unsigned long long *temp_v0;

    var_s4 = 0;
    temp_s0 = func_0021B550(func_0021B5A0(arg3, arg1->m_curStage), 0x42, 0x44);
    temp_v0 = func_0021B550(func_0021B4F8(temp_s0, func_0021B260(arg2, 1)), 0x47, 0x51001);
    I3dRenderStage *texture = arg1->m_curStage;
    *(Bg8Pair *)&stack.sp0 = *(const Bg8Pair *)&g_breathTexUv;
    temp_v0 = func_0021E488(func_0021E5A0(temp_v0, texture, 1), (const float *)&stack);
    stack.sp24 = arg1;
    stack.sp10 = arg0->m_parts;
    stack.sp28 = temp_v0;
    stack.sp14 = effGetCameraDepth(&g_effScene->m_camera, &arg0->m_x);
    do {
        int temp_v1 = arg0->m_age;
        int thresh = s_effBreathGroundDelays[var_s4];
        if (temp_v1 >= thresh) {
            int val = ((arg0->m_life - temp_v1) < 0x10) ? (temp_v1 - thresh) : temp_v1;
            stack.sp18 = s_effBreathGroundScales[var_s4];
            stack.sp1C = s_effBreathGroundAlphas[var_s4];
            stack.sp20 = val;
            stack.sp28 = breath2DrawGround(arg0, (Param_f55c *)&stack.sp10);
        }
        var_s4 += 1;
        stack.sp10 += 1;
    } while (var_s4 < 4);
    func_0021B550(func_0021E688(stack.sp28), 0x47, 0x5000D);
}

extern "C" unsigned long long *breath2DrawGround(EffBreath2Ground *arg0, Param_f55c *arg1)
{
    float mat[4][4] __attribute__((aligned(8)));
    EffVec4A8 scale;
    EffVec4A8 color;
    float var_f3;
    float temp_f2;
    float var_f2;

    func_00237340(mat);
    temp_f2 = (float)arg0->m_age * 0.5f;
    scale = g_breathBaseScale;
    var_f3 = (temp_f2 > 1.0f) ? 1.0f : temp_f2;
    float s = arg0->m_scale * arg1->sp18 * var_f3;
    scale.y = s;
    scale.x = s;
    func_00237A40(mat, mat, &scale.x);
    func_00237818(mat, mat, -1.5707962f);
    func_00237830(mat, mat, arg1->sp10[2]);
    float *pos = arg1->sp10;
    mat[3][0] = arg0->m_x + pos[0];
    mat[3][1] = arg0->m_y;
    mat[3][2] = arg0->m_z + pos[1];
    color = arg0->m_color;
    int temp_a3 = arg1->sp20;
    if (temp_a3 < 2) {
        var_f2 = (float)temp_a3 * 0.5f;
    } else {
        int rem = arg0->m_life - temp_a3;
        var_f2 = (rem < 0xF) ? ((float)rem / 15.0f) : 1.0f;
    }
    color.w *= var_f2 * arg1->sp1C;
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, arg1->sp14);
    unsigned long long *pkt = func_0021E428(arg1->sp28, mat);
    arg1->sp28 = pkt;
    return func_0021E690(pkt, (const u_long128 *)mat[3], (const u_long128 *)&color);
}

extern "C" int init__14EffCameraAnim1P7Eff0Arg(EffCameraAnim1 *arg0, EffCameraAnim1Arg *arg1)
{
    DogCamera *cam;
    EffCameraAnimData *data;

    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    data = arg1->m_data;
    if (data->m_magic != 1) {
        return 0;
    }
    cam = g_effScene->getCamera();
    arg0->m_savedCamId = getCameraMode__8MagScenePi((MagScene *)g_effScene, 0);
    arg0->m_savedPosX = cam->m_pos.m_x;
    arg0->m_savedPosY = cam->m_pos.m_y;
    arg0->m_savedPosZ = cam->m_pos.m_z;
    arg0->m_savedRotX = cam->m_rot.m_x;
    arg0->m_savedRotY = cam->m_rot.m_y;
    arg0->m_savedRotZ = cam->m_rot.m_z;
    arg0->m_savedFov = cam->m_fov;
    arg0->m_frame = 0;
    arg0->m_frameCount = data->m_frameCount;
    arg0->m_curFrame = data->m_frames;
    setCameraMode__8MagSceneiiPi((MagScene *)g_effScene, 0, 0, 0);
    effCameraAnimApply(arg0, arg0->m_curFrame);
    return 1;
}

extern "C" void effCameraAnimApply(EffCameraAnim1 *arg0, EffCamAnimFrame *frame)
{
    if (getCameraMode__8MagScenePi((MagScene *)g_effScene, 0) != 0) {
        setCameraMode__8MagSceneiiPi((MagScene *)g_effScene, 0, 0, 0);
    }
    EffVec3 rot;
    {
        EffVec3 tmp;
        tmp.x = frame->rx;
        tmp.y = frame->ry;
        tmp.z = frame->rz;
        rot = tmp;
    }
    while (rot.x < -3.14159255f) {
        rot.x += 6.2831851f;
    }
    while (rot.x >= 3.14159255f) {
        rot.x -= 6.2831851f;
    }
    while (rot.y < -3.14159255f) {
        rot.y += 6.2831851f;
    }
    while (rot.y >= 3.14159255f) {
        rot.y -= 6.2831851f;
    }
    while (rot.z < -3.14159255f) {
        rot.z += 6.2831851f;
    }
    while (rot.z >= 3.14159255f) {
        rot.z -= 6.2831851f;
    }
    DogCamera *cam = g_effScene->getCamera();
    effCamSetPos(cam, frame->x, frame->y, frame->z);
    cam->setRot(rot.x, rot.y, rot.z);
    cam->m_fov = (frame->fov * 3.141593f) / 180.0f;
}

extern "C" int liveExec__14EffCameraAnim1(EffCameraAnim1 *arg0)
{
    int temp_v0;
    DogCamera *cam;
    EffCamAnimFrame *next;

    temp_v0 = arg0->m_frame + 1;
    arg0->m_frame = temp_v0;
    if (temp_v0 < arg0->m_frameCount) {
        next = arg0->m_curFrame + 1;
        arg0->m_curFrame = next;
        effCameraAnimApply(arg0, next);
        return 1;
    }
    cam = g_effScene->getCamera();
    effCamSetPos(cam, arg0->m_savedPosX, arg0->m_savedPosY, arg0->m_savedPosZ);
    cam->setRot(arg0->m_savedRotX, arg0->m_savedRotY, arg0->m_savedRotZ);
    cam->m_fov = arg0->m_savedFov;
    setCameraMode__8MagSceneiiPi((MagScene *)g_effScene, arg0->m_savedCamId, 0, 0);
    return 0;
}

// The index of the first theNeedle in theStr, or -1.
extern "C" int effStrFind(const char *theStr, const char *theNeedle)
{
    int needleLen;
    int strLen;
    int matched;
    int at;
    const char *p;

    strLen = strlen(theStr);
    at = 0;
    needleLen = strlen(theNeedle);
    if (strLen > 0) {
loop_1:
        matched = 0;
        if (needleLen > 0) {
            p = theStr + at;
            if (*p == *theNeedle) {
loop_3:
                matched += 1;
                p += 1;
                if (matched < needleLen) {
                    if (*p == theNeedle[matched]) {
                        goto loop_3;
                    }
                }
            }
        }
        if (matched == needleLen) {
            return at;
        }
        at += 1;
        if (at < strLen) {
            goto loop_1;
        }
    }
    return -1;
}

float effVecLength3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

extern "C" void effMakeUpright(float *arg0)
{
    float *temp_s1 = arg0 + 8;
    float f20 = effVecLength3(arg0);
    float f21 = effVecLength3(temp_s1);
    arg0[9] = 0.0f;
    if (effVecLength3(temp_s1) <= 1.1754945e-38f) {
        temp_s1[0] = 0.0f;
        arg0[10] = 1.0f;
    } else {
        func_002375D8(temp_s1, temp_s1);
    }
    arg0[4] = 0.0f;
    arg0[5] = 1.0f;
    arg0[6] = 0.0f;
    func_00237560(arg0, arg0 + 4, temp_s1);
    func_00237390(arg0, arg0, f20);
    func_00237390(temp_s1, temp_s1, f21);
}

extern "C" void effMatRotateZ(float (*theMat)[4], float theRot)
{
    float mat[4][4];
    func_00237340(mat);
    func_00237848(mat, mat, theRot);
    func_002377D0(theMat, theMat, mat);
}

extern "C" void effMatFromDir(Mat4_fda0 *arg0, const EffVec4A8 *arg1)
{
    float stack[4];
    float temp_f1;

    memset(stack, 0, 0x10);
    temp_f1 = arg1->y;
    if (temp_f1 > 0.9999990016222f) {
        stack[2] = -1.0f;
    } else if (temp_f1 < -0.9999990016222f) {
        stack[2] = 1.0f;
    } else {
        stack[1] = 1.0f;
    }
    func_00237560(&arg0->x.x, stack, (float *)&arg1->x);
    func_00237560(&arg0->y.x, (float *)&arg1->x, &arg0->x.x);
    arg0->z = *arg1;
    arg0->w.x = arg0->w.y = arg0->w.z = 0.0f;
    arg0->w.w = 1.0f;
}

float effWrapAngle(float fparg0)
{
    while (fparg0 < -3.1415923f) {
        fparg0 += 6.2831847f;
    }
    while (fparg0 > 3.1415923f) {
        fparg0 -= 6.2831847f;
    }
    return fparg0;
}

extern "C" float effGetCameraDepth(DogEntityEx *theCamera, const void *thePos)
{
    float v[4];

    theCamera->transform();
    func_00237408(v, (const float *)thePos, theCamera->m_mat[3]);
    return func_00237580(theCamera->m_mat[2], v);
}

extern "C" void effMoveToward(float *theOut, const float *theFrom, const float *theTo, float theDist)
{
    float v[4];
    func_00237408(v, theTo, theFrom);
    func_002375D8(v, v);
    func_00237360(v, v, theDist);
    func_002373D8(theOut, v, theFrom);
}

extern "C" short *effMakeNodeTable(void *arg0, void *arg1)
{
    short *temp_v0;
    short *var_s0;
    int temp_v0_2;
    int temp_v0_3;
    int var_s3;

    var_s3 = 0;
    temp_v0_2 = func_0022B6F8(arg1);
    temp_v0 = (short *)g_bedMemory.alloc((temp_v0_2 * 2) + 2, -1);
    *temp_v0 = temp_v0_2;
    if (temp_v0_2 > 0) {
        var_s0 = temp_v0 + 1;
        do {
            int temp_a1 = var_s3 & 0xFFFF;
            var_s3 += 1;
            temp_v0_3 = func_0022B3D8(arg0, func_0022B730(arg1, temp_a1));
            if (temp_v0_3 >= 0) {
                *var_s0 = temp_v0_3;
            } else {
                *var_s0 = -1;
            }
            var_s0 += 1;
        } while (var_s3 < temp_v0_2);
    }
    return temp_v0;
}

extern "C" void *effFindMaterial(void *arg0, const char *arg1, int *arg2)
{
    int n = func_0022AEC0(arg0);
    for (int i = 0; i < n; i++) {
        if (strstr(func_0022AF08(arg0, i), arg1)) {
            if (arg2) {
                *arg2 = i;
            }
            return func_0022AED8(arg0, i);
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", s_effBreathGroundScales);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", s_effBreathGroundAlphas);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", s_effBreathGroundDelays);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22A8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22C0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22D0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22E0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F22F8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffBreath2Prim", D_002F2310);

extern "C" void effCheckFootNode(EffFoot1CheckArg *arg0, int arg1, const char *arg2)
{
    DogVector pos;
    pos.m_z = pos.m_y = pos.m_x = 0.0f;
    pos.m_w = 1.0f;
    DogActor *actor = (DogActor *)arg0->m_actor;
    actor->vfunc18(pos, actor->getNodeIndexByName(arg2));
    float cx = arg0->m_cx;
    float hx = arg0->m_r1;
    if (!(pos.m_x < cx - hx) && !(cx + hx < pos.m_x)) {
        float cz = arg0->m_cz;
        float hz = arg0->m_hz;
        if (!(pos.m_z < cz - hz) && !(cz + hz < pos.m_z)) {
            float cy = arg0->m_cy;
            float hy = arg0->m_hy;
            if (!(pos.m_y < cy - hy) && !(cy + hy < pos.m_y)) {
                arg0->m_flags |= 1 << arg1;
                arg0->m_pts[arg1][0] = pos.m_x;
                arg0->m_pts[arg1][1] = pos.m_y;
                arg0->m_pts[arg1][2] = pos.m_z;
            }
        }
    }
}
