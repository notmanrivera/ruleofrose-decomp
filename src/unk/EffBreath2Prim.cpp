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

extern "C" void i3dVuTransformVector(void *, void *, void *);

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

extern "C" int init__10EffBreath2P7Eff0Arg(EffBreath2 *self, EffBreath2Arg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_posPtr = initArg->m_posPtr;
    self->m_dirPtr = initArg->m_dirPtr;
    self->m_life = initArg->m_life;
    self->m_speed = initArg->m_speed;
    self->m_lift = initArg->m_lift;
    self->m_unk34 = initArg->m_unk20;
    self->m_color = initArg->m_color;
    int rnd = effRand();
    self->m_frame = 0;
    self->m_unk50 = rnd;
    return 1;
}

extern "C" int liveExec__10EffBreath2(EffBreath2 *self)
{
    int frame = self->m_frame + 1;
    self->m_frame = frame;
    if ((0xDA >> (frame & 7)) & 1) {
        EffVec4A8 dir;
        EffVec4A8 dirVec;
        float mat[4][4] __attribute__((aligned(8)));
        EffBreath2PrimArg param;
        float rotX = (0.26179937f - ((float)effRand() * 0.52359879f) / 255.0f) / self->m_speed;
        float rotY = (0.26179937f - ((float)effRand() * 0.52359879f) / 255.0f) / self->m_speed;
        float *src = (float *)self->m_dirPtr;
        dirVec.x = src[0];
        dirVec.y = src[1];
        dirVec.z = src[2];
        dirVec.w = 0.0f;
        dir = dirVec;
        i3dVuIdentityMatrix(mat);
        i3dVuRotateX(mat, mat, rotX);
        i3dVuRotateZ((float (*)[4])mat[0], (float (*)[4])mat[0], rotY);
        i3dVuTransformVector(&dirVec, mat, &dir);
        param.m_kind = 0xB;
        param.m_delay = 0;
        param.m_speed = self->m_speed;
        param.m_lift = self->m_lift;
        param.m_unk30 = self->m_unk34;
        param.m_pos = *(EffVec3 *)self->m_posPtr;
        *(EffVec3 *)&param.m_dirX = *(EffVec3 *)&dirVec;
        param.m_color = self->m_color;
        param.m_uvHalf = self->m_frame & 1;
        effSpawn((EffMan *)((g_effScene->m_eff_man)), &param);
    }
    if ((unsigned int)self->m_frame < (unsigned int)self->m_life) {
        if (!(self->m_flags & 2)) {
            return 1;
        }
    }
    return 0;
}

extern "C" int init__14EffBreath2PrimP7Eff0Arg(EffBreath2Prim *self, EffBreath2PrimArg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    *(m2c_block12 *)&self->m_pos = *(m2c_block12 *)&initArg->m_pos;
    self->m_posW = 1.0f;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
    self->m_vel.x = initArg->m_dirX * 7.5f * initArg->m_speed;
    self->m_vel.y = initArg->m_dirY * 7.5f * initArg->m_speed;
    self->m_vel.z = initArg->m_dirZ * 7.5f * initArg->m_speed;
    self->m_unk4C = 0;
    self->m_unk50 = initArg->m_unk30;
    self->m_lift = initArg->m_lift;
    self->m_uvHalf = initArg->m_uvHalf;
    self->m_size += 5.0f;
    return 1;
}

// Slows the puff down sideways (an inline method in the game).
static inline void effBreath2Damp(EffBreath2Prim *prim, float damp)
{
    prim->m_vel.x *= damp;
    prim->m_vel.z *= damp;
}
extern "C" int EffBreath2Prim__vfunc_05(EffBreath2Prim *self)
{
    i3dVuAddVector(&self->m_pos.x, &self->m_pos.x, &self->m_vel.x);
    if (self->m_pos.y > 0.0f) {
        return 0;
    }
    float drag = 1.0f - self->m_lift * 0.025f;
    drag = drag > 1.0f ? 1.0f : drag;
    effBreath2Damp(self, drag);
    self->m_vel.y += self->m_lift * 0.5f;
    self->m_size += 2.5f;
    return 1;
}

extern "C" void EffBreath2Prim__vfunc_08(EffBreath2Prim *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packet)
{
    EffMat4 mat;
    EffVec4A8 color;
    EffVec4A8 vec;
    DogCamera *cam = g_effScene->getCamera();
    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;
    color = *(EffVec4A8 *)&self->m_color;
    packet = i3dPackGsRegWrite(i3dPackViewDmaCall(packet, render->m_curStage), 0x42, 0x44);
    packet = i3dPackDmaRefGif(packet, i3dRenderNodeGetPacketSlot(node, 0));
    {
        EffVec4A8 vecTmp;
        vecTmp.x = (float)self->m_uvHalf * 0.5f;
        vecTmp.y = 0.0f;
        vecTmp.z = (float)(self->m_uvHalf + 1) * 0.5f;
        vecTmp.w = 1.0f;
        vec = vecTmp;
    }
    packet = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(packet, render->m_curStage, 1), &vec.x);
    {
        EffVec4A8 vecTmp;
        vecTmp.x = self->m_size;
        vecTmp.y = self->m_size;
        vecTmp.z = 1.0f;
        vecTmp.w = 1.0f;
        vec = vecTmp;
    }
    i3dVuScaleMatrixAll(mat.m, mat.m, &vec.x);
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, self->m_zDepth);
    i3dKeepPacketCursor(i3dWriteVuTwoVectors(i3dWriteVuMatrixUnpack(packet, mat.m), (const u_long128 *)&self->m_pos, (const u_long128 *)&color));
}

extern "C" void updateZDepth__14EffBreath2Prim(EffBreath2Prim *self)
{
    self->m_zDepth = effGetCameraDepth(&g_effScene->m_camera, &self->m_pos);
}

extern "C" int EffBreath2Ground__vfunc_02(EffBreath2Ground *self, EffBreath2GroundArg *initArg)
{
    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    self->m_flags = (unsigned short)(self->m_flags | 0x10);
    self->m_x = initArg->m_x;
    self->m_y = initArg->m_y - 2.0f;
    self->m_z = initArg->m_z;
    self->m_w = 1.0f;
    self->m_scale = initArg->m_scale;
    *(m2c_block16 *)&self->m_color = *(m2c_block16 *)&initArg->m_color;
    int min_life = 0x11;
    self->m_life = min_life;
    int life = initArg->m_life;
    self->m_age = 0;
    if (life < min_life) {
        life = min_life;
    }
    self->m_life = life;
    for (int i = 0; i < 4; i++) {
        self->m_parts[i].m_pos[0] = self->m_scale * (effRand() / 255.0f * 1.2f - 0.6f);
        self->m_parts[i].m_pos[1] = self->m_scale * (effRand() / 255.0f * 1.2f - 0.6f);
        self->m_parts[i].m_rot = effRand() * 360.0f / 255.0f * 3.14159265f / 180.0f;
    }
    self->m_parts[0].m_pos[0] = self->m_parts[0].m_pos[1] = 0.0f;
    return 1;
}

extern "C" int liveExec__16EffBreath2Ground(EffBreath2Ground *self)
{
    if (++self->m_age >= self->m_life) {
        return 0;
    }
    if (self->m_flags & 2) {
        int fadeStart = self->m_life - 0xF;
        if (self->m_age < fadeStart) {
            self->m_age = fadeStart;
        }
    }
    return 1;
}

extern "C" void renderMain__16EffBreath2GroundPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffBreath2Ground *self, EffRenderParam *render, I3dRenderNode *node, unsigned long long *packet)
{
    struct { int sp0[4]; EffBreath2GroundPart *sp10; float sp14; float sp18; float sp1C; int sp20; EffRenderParam *sp24; unsigned long long *sp28; } stack;
    int partIdx;
    unsigned long long *cmd0;
    unsigned long long *cmdOut;

    partIdx = 0;
    cmd0 = i3dPackGsRegWrite(i3dPackViewDmaCall(packet, render->m_curStage), 0x42, 0x44);
    cmdOut = i3dPackGsRegWrite(i3dPackDmaRefGif(cmd0, i3dRenderNodeGetPacketSlot(node, 1)), 0x47, 0x51001);
    I3dRenderStage *texture = render->m_curStage;
    *(Bg8Pair *)&stack.sp0 = *(const Bg8Pair *)&g_breathTexUv;
    cmdOut = i3dWriteVuVectorUnpack(i3dEmitStageStateUnpack(cmdOut, texture, 1), (const float *)&stack);
    stack.sp24 = render;
    stack.sp10 = self->m_parts;
    stack.sp28 = cmdOut;
    stack.sp14 = effGetCameraDepth(&g_effScene->m_camera, &self->m_x);
    do {
        int age = self->m_age;
        int thresh = s_effBreathGroundDelays[partIdx];
        if (age >= thresh) {
            int drawAge = ((self->m_life - age) < 0x10) ? (age - thresh) : age;
            stack.sp18 = s_effBreathGroundScales[partIdx];
            stack.sp1C = s_effBreathGroundAlphas[partIdx];
            stack.sp20 = drawAge;
            stack.sp28 = breath2DrawGround(self, (Param_f55c *)&stack.sp10);
        }
        partIdx += 1;
        stack.sp10 += 1;
    } while (partIdx < 4);
    i3dPackGsRegWrite(i3dKeepPacketCursor(stack.sp28), 0x47, 0x5000D);
}

extern "C" unsigned long long *breath2DrawGround(EffBreath2Ground *self, Param_f55c *drawParam)
{
    float mat[4][4] __attribute__((aligned(8)));
    EffVec4A8 scale;
    EffVec4A8 color;
    float growScale;
    float growRaw;
    float fadeAlpha;

    i3dVuIdentityMatrix(mat);
    growRaw = (float)self->m_age * 0.5f;
    scale = g_breathBaseScale;
    growScale = (growRaw > 1.0f) ? 1.0f : growRaw;
    float quadScale = self->m_scale * drawParam->sp18 * growScale;
    scale.y = quadScale;
    scale.x = quadScale;
    i3dVuScaleMatrixAll(mat, mat, &scale.x);
    i3dVuRotateX(mat, mat, -1.5707962f);
    i3dVuRotateY(mat, mat, drawParam->sp10[2]);
    float *pos = drawParam->sp10;
    mat[3][0] = self->m_x + pos[0];
    mat[3][1] = self->m_y;
    mat[3][2] = self->m_z + pos[1];
    color = self->m_color;
    int drawAge = drawParam->sp20;
    if (drawAge < 2) {
        fadeAlpha = (float)drawAge * 0.5f;
    } else {
        int rem = self->m_life - drawAge;
        fadeAlpha = (rem < 0xF) ? ((float)rem / 15.0f) : 1.0f;
    }
    color.w *= fadeAlpha * drawParam->sp1C;
    effApplyAmbient(&color.x);
    effApplyFog((EffVec3 *)&color, drawParam->sp14);
    unsigned long long *pkt = i3dWriteVuMatrixUnpack(drawParam->sp28, mat);
    drawParam->sp28 = pkt;
    return i3dWriteVuTwoVectors(pkt, (const u_long128 *)mat[3], (const u_long128 *)&color);
}

extern "C" int init__14EffCameraAnim1P7Eff0Arg(EffCameraAnim1 *self, EffCameraAnim1Arg *initArg)
{
    DogCamera *cam;
    EffCameraAnimData *data;

    if (!init__4Eff0P7Eff0Arg(self, initArg)) {
        return 0;
    }
    data = initArg->m_data;
    if (data->m_magic != 1) {
        return 0;
    }
    cam = g_effScene->getCamera();
    self->m_savedCamId = getCameraMode__8MagScenePi((MagScene *)g_effScene, 0);
    self->m_savedPosX = cam->m_pos.m_x;
    self->m_savedPosY = cam->m_pos.m_y;
    self->m_savedPosZ = cam->m_pos.m_z;
    self->m_savedRotX = cam->m_rot.m_x;
    self->m_savedRotY = cam->m_rot.m_y;
    self->m_savedRotZ = cam->m_rot.m_z;
    self->m_savedFov = cam->m_fov;
    self->m_frame = 0;
    self->m_frameCount = data->m_frameCount;
    self->m_curFrame = data->m_frames;
    setCameraMode__8MagSceneiiPi((MagScene *)g_effScene, 0, 0, 0);
    effCameraAnimApply(self, self->m_curFrame);
    return 1;
}

extern "C" void effCameraAnimApply(EffCameraAnim1 *self, EffCamAnimFrame *frame)
{
    if (getCameraMode__8MagScenePi((MagScene *)g_effScene, 0) != 0) {
        setCameraMode__8MagSceneiiPi((MagScene *)g_effScene, 0, 0, 0);
    }
    EffVec3 rot;
    {
        EffVec3 rotTmp;
        rotTmp.x = frame->rx;
        rotTmp.y = frame->ry;
        rotTmp.z = frame->rz;
        rot = rotTmp;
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

extern "C" int liveExec__14EffCameraAnim1(EffCameraAnim1 *self)
{
    int nextFrame;
    DogCamera *cam;
    EffCamAnimFrame *next;

    nextFrame = self->m_frame + 1;
    self->m_frame = nextFrame;
    if (nextFrame < self->m_frameCount) {
        next = self->m_curFrame + 1;
        self->m_curFrame = next;
        effCameraAnimApply(self, next);
        return 1;
    }
    cam = g_effScene->getCamera();
    effCamSetPos(cam, self->m_savedPosX, self->m_savedPosY, self->m_savedPosZ);
    cam->setRot(self->m_savedRotX, self->m_savedRotY, self->m_savedRotZ);
    cam->m_fov = self->m_savedFov;
    setCameraMode__8MagSceneiiPi((MagScene *)g_effScene, self->m_savedCamId, 0, 0);
    return 0;
}

// The index of the first theNeedle in theStr, or -1.
extern "C" int effStrFind(const char *theStr, const char *theNeedle)
{
    int needleLen;
    int strLen;
    int matched;
    int pos;
    const char *cursor;

    strLen = strlen(theStr);
    pos = 0;
    needleLen = strlen(theNeedle);
    if (strLen > 0) {
loop_1:
        matched = 0;
        if (needleLen > 0) {
            cursor = theStr + pos;
            if (*cursor == *theNeedle) {
loop_3:
                matched += 1;
                cursor += 1;
                if (matched < needleLen) {
                    if (*cursor == theNeedle[matched]) {
                        goto loop_3;
                    }
                }
            }
        }
        if (matched == needleLen) {
            return pos;
        }
        pos += 1;
        if (pos < strLen) {
            goto loop_1;
        }
    }
    return -1;
}

float effVecLength3(const float *vec)
{
    return sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
}

extern "C" void effMakeUpright(float *mat)
{
    float *fwd = mat + 8;
    float rightLen = effVecLength3(mat);
    float fwdLen = effVecLength3(fwd);
    mat[9] = 0.0f;
    if (effVecLength3(fwd) <= 1.1754945e-38f) {
        fwd[0] = 0.0f;
        mat[10] = 1.0f;
    } else {
        i3dVuNormalizeVector(fwd, fwd);
    }
    mat[4] = 0.0f;
    mat[5] = 1.0f;
    mat[6] = 0.0f;
    i3dVuCrossVector(mat, mat + 4, fwd);
    func_00237390(mat, mat, rightLen);
    func_00237390(fwd, fwd, fwdLen);
}

extern "C" void effMatRotateZ(float (*theMat)[4], float theRot)
{
    float mat[4][4];
    i3dVuIdentityMatrix(mat);
    i3dVuRotateZ(mat, mat, theRot);
    i3dVuMultiplyMatrix(theMat, theMat, mat);
}

extern "C" void effMatFromDir(Mat4_fda0 *outMat, const EffVec4A8 *dirVec)
{
    float stack[4];
    float dirY;

    memset(stack, 0, 0x10);
    dirY = dirVec->y;
    if (dirY > 0.9999990016222f) {
        stack[2] = -1.0f;
    } else if (dirY < -0.9999990016222f) {
        stack[2] = 1.0f;
    } else {
        stack[1] = 1.0f;
    }
    i3dVuCrossVector(&outMat->x.x, stack, (float *)&dirVec->x);
    i3dVuCrossVector(&outMat->y.x, (float *)&dirVec->x, &outMat->x.x);
    outMat->z = *dirVec;
    outMat->w.x = outMat->w.y = outMat->w.z = 0.0f;
    outMat->w.w = 1.0f;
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
    float delta[4];

    theCamera->transform();
    i3dVuSubtractVector(delta, (const float *)thePos, theCamera->m_mat[3]);
    return i3dVecDot(theCamera->m_mat[2], delta);
}

extern "C" void effMoveToward(float *theOut, const float *theFrom, const float *theTo, float theDist)
{
    float delta[4];
    i3dVuSubtractVector(delta, theTo, theFrom);
    i3dVuNormalizeVector(delta, delta);
    i3dVuScaleVector(delta, delta, theDist);
    i3dVuAddVector(theOut, delta, theFrom);
}

extern "C" short *effMakeNodeTable(void *modelRoot, void *boneList)
{
    short *table;
    short *outPtr;
    int boneCount;
    int nodeIdx;
    int boneIdx;

    boneIdx = 0;
    boneCount = i3mRootGetMotionNodeCount(boneList);
    table = (short *)g_bedMemory.alloc((boneCount * 2) + 2, -1);
    *table = boneCount;
    if (boneCount > 0) {
        outPtr = table + 1;
        do {
            int idxU16 = boneIdx & 0xFFFF;
            boneIdx += 1;
            nodeIdx = i3rRootGetNodeIndexByName(modelRoot, i3mRootGetMotionNodeName(boneList, idxU16));
            if (nodeIdx >= 0) {
                *outPtr = nodeIdx;
            } else {
                *outPtr = -1;
            }
            outPtr += 1;
        } while (boneIdx < boneCount);
    }
    return table;
}

extern "C" void *effFindMaterial(void *matRoot, const char *matName, int *outIdx)
{
    int matCount = i3rItemGetRootMaterialCount(matRoot);
    for (int i = 0; i < matCount; i++) {
        if (strstr(i3dGetMaterialName(matRoot, i), matName)) {
            if (outIdx) {
                *outIdx = i;
            }
            return i3rItemGetRootMaterialAt(matRoot, i);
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

extern "C" void effCheckFootNode(EffFoot1CheckArg *chk, int footIdx, const char *nodeName)
{
    DogVector pos;
    pos.m_z = pos.m_y = pos.m_x = 0.0f;
    pos.m_w = 1.0f;
    DogActor *actor = (DogActor *)chk->m_actor;
    actor->vfunc18(pos, actor->getNodeIndexByName(nodeName));
    float centerX = chk->m_cx;
    float halfX = chk->m_r1;
    if (!(pos.m_x < centerX - halfX) && !(centerX + halfX < pos.m_x)) {
        float centerZ = chk->m_cz;
        float halfZ = chk->m_hz;
        if (!(pos.m_z < centerZ - halfZ) && !(centerZ + halfZ < pos.m_z)) {
            float centerY = chk->m_cy;
            float halfY = chk->m_hy;
            if (!(pos.m_y < centerY - halfY) && !(centerY + halfY < pos.m_y)) {
                chk->m_flags |= 1 << footIdx;
                chk->m_pts[footIdx][0] = pos.m_x;
                chk->m_pts[footIdx][1] = pos.m_y;
                chk->m_pts[footIdx][2] = pos.m_z;
            }
        }
    }
}
