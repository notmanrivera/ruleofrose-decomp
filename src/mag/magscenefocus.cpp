#include "include_asm.h"
#include "ror.h"
#include "sdk/string.h"
#include "mag/magscenefocus.h"
#include "bed/bedmemory.h"
#include "dog/dogcamera.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
#include "dog/doglightpool.h"
int i3dCallLocked(void *, void *, void *, void *, void *);
extern BedMemory g_bedMemory;
extern "C" float acosf(float);
static inline float calcAngleSpeed(float ang, float crossY, float dur)
{
    float denom = dur * 30.0f;
    if (crossY < 0.0f) {
        return -ang / denom;
    } else {
        return ang / denom;
    }
}
extern const MagSceneFocusTexName s_sceneFocusTmHeader;
extern "C" unsigned long long *packTexturedQuad(unsigned long long *, int, int, int, int, int, int, int, int, int);
extern "C" void sceneSetFocusMode(MagScene *, int);
extern "C" float focusLerpStep(MagScene *, MagSceneFocusLerp *);
extern "C" float focusLerpStart(MagScene *, MagSceneFocusLerp *, float, float, int);
extern "C" void focusCopyPicture(MagScene *, I3dDraw *, int);
extern "C" void focusDrawPicture(MagScene *, I3dDraw *, int, float);
extern "C" void focusRunScript(MagScene *);
extern "C" int focusRunScriptLine(MagScene *, char *);
extern "C" char *strlwr(char *);
extern "C" int strcmp(const char *, const char *);
extern "C" int atoi(const char *);
extern "C" double atof(const char *);
// Translated mechanically from m2c drafts: only what matches byte for byte.

extern "C" void tenkyuInitMotion(MagScene *scene, MagTenkyu *tenkyu, void *motData)
{
    int size = tenkyu->m_num * sizeof(tag_I3mPosture_s) + tenkyu->m_num * sizeof(float[4][4]) * 2 + (tenkyu->m_num + 1) * sizeof(short);
    void *buf = g_bedMemory.alloc(size, -1);
    tag_I3mPosture_s *posture = (tag_I3mPosture_s *)buf;
    int nodeCount = tenkyu->m_num;
    float (*localMat)[4][4] = (float (*)[4][4])(posture + nodeCount);
    float (*modelMat)[4][4] = localMat + nodeCount;
    short *assign = (short *)(modelMat + nodeCount);
    assign[0] = tenkyu->m_num;

    int i;
    for (i = 0; i < tenkyu->m_num; i++) {
        const char *name = i3mRootGetMotionNodeName(motData, (unsigned short)i);
        if (!name) {
            assign[i + 1] = -1;
        } else {
            int idx = i3rRootGetNodeIndexByName(tenkyu->m_root, name);
            assign[i + 1] = (idx >= 0) ? (short)idx : (short)-1;
        }
    }

    i3rRootCopyLocalMatrices(tenkyu->m_root, localMat);
    i3mRootSamplePosture(motData, posture, 0x111, 0.0f);
    func_0022F7A0(posture, localMat, assign);
    i3rRootComposeModelMatrices(tenkyu->m_root, tenkyu->m_mat, localMat);

    float dur = i3mRootGetMotionFrameCount(motData);
    dur += dur;
    i3mRootSamplePosture(motData, posture, 0x111, dur);
    func_0022F7A0(posture, localMat, assign);
    i3rRootComposeModelMatrices(tenkyu->m_root, modelMat, localMat);

    for (i = 0; i < tenkyu->m_num; i++) {
        float startUp[4];
        float endUp[4];
        float cross[4];
        i3dVuNormalizeVector(startUp, tenkyu->m_mat[i][1]);
        i3dVuNormalizeVector(endUp, modelMat[i][1]);
        i3dVuCrossVector(cross, startUp, endUp);
        tenkyu->m_speed[i] = calcAngleSpeed(acosf(i3dVecDot(startUp, endUp)), cross[1], dur);
    }
    g_bedMemory.free(buf);
}

extern "C" void sceneTurnTenkyu(MagScene *scene)
{
    MagSceneMapModels *obj = scene->m_map;
    for (int i = 0; i < 4; i++, obj++) {
        for (int j = 0; j < obj->m_tenkyu.m_num; j++) {
            i3dVuRotateY(obj->m_tenkyu.m_mat[j], obj->m_tenkyu.m_mat[j], obj->m_tenkyu.m_speed[j]);
        }
    }
}

extern "C" void sceneDrawTenkyu(MagScene *scene, I3dDraw *draw)
{
    MagSceneMapModels *obj = scene->m_map;
    int i;
    for (i = 0; i < 4; i++, obj++) {
        if (obj->m_tenkyu.m_root != 0) {
            break;
        }
    }
    if (i == 4) {
        return;
    }

    I3dRenderStage *stage = i3dDrawCreateStage(draw, 490.0f);
    I3dLightList light;
    memset(&light, 0, sizeof(light));
    light.m_ambient.m_color[2] = light.m_ambient.m_color[1] = light.m_ambient.m_color[0] = 1.0f;
    i3dRenderStageSetLightState(stage, i3dDrawCreateLightState(draw, &light));

    MagViewParam view = scene->m_view;
    view.m_farClip = 100000.0f;
    view.m_scrZNear = view.m_scrZFar = 0.0f;
    DogCamera *cam = &scene->m_camera;
    i3dRenderStageSetViewState(stage, i3dDrawBuildPerspectiveView(draw, &view, cam->getViewMatrix()));

    unsigned long long *pkt = i3dRenderStageOpenStagePacket(stage);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0x44ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x4A, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x08, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x13001ULL);
    i3dRenderStageCloseStagePacket(stage, pkt);

    float mat[4][4];
    i3dVuIdentityMatrix(mat);
    float *dst = mat[3];
    // Pin to $f0 so the three component copies stay serialized like the game's
    // lwc1/swc1 pairs and sched2 fills the last load delay slot with mat[3][1] = 0.
    register float coord PS2_REG("$f0");
    coord = cam->m_pos.m_x;
    *dst++ = coord;
    coord = cam->m_pos.m_y;
    *dst++ = coord;
    coord = cam->m_pos.m_z;
    *dst++ = coord;
    mat[3][1] = 0.0f;

    for (i = 0; i < 4; i++, obj++) {
        if (obj->m_tenkyu.m_root != 0) {
            i3dCallLocked((void *)stage, obj->m_tenkyu.m_root, obj->m_tenkyu.m_mat, mat, 0);
        }
    }
}

extern "C" unsigned long long *packTexturedQuad(unsigned long long *packet, int texReg, int texU0, int texV0, int posX0, int posY0, int texU1, int texV1, int posX1, int posY1)
{
    // Pin callee-saved and tag registers so arg8 stays in $s5 (using $fp for arg2)
    // and GIF tag stores match the game's register assignment.
    register int regPosY0 PS2_REG("$16") = posY0;
    register int regTexV1 PS2_REG("$17") = texV1;
    register int regTexReg PS2_REG("$19") = texReg;
    register int regPosX0 PS2_REG("$22") = posX0;
    register int regTexU1 PS2_REG("$23") = texU1;
    register long long regPosXY1 PS2_REG("$21") = posX1;
    MagSceneFocusGif *gifPkt = (MagSceneFocusGif *)i3dPackDmaDirectGif(packet, 4, 0x10, 0);
    long long posY1Hi = (long long)posY1 << 16;
    gifPkt->m_prim = ((long long)regTexReg << 6) | 0x116;
    gifPkt->m_v0 = (long long)texU0 | ((long long)texV0 << 16);
    gifPkt->m_v2 = (long long)regPosX0 | ((long long)regPosY0 << 16);
    gifPkt->m_v1 = (long long)regTexU1 | ((long long)regTexV1 << 16);
    regPosXY1 |= posY1Hi;
    gifPkt->m_v3 = regPosXY1;
    register unsigned long long tag0 PS2_REG("$5") = 0x6400000000008001ULL;
    register unsigned long long tag1 PS2_REG("$4") = 0x5353F0ULL;
    gifPkt->m_tag0 = tag0;
    gifPkt->m_tag1 = tag1;
    return (unsigned long long *)(gifPkt + 1);
}

extern "C" void sceneInitFocus(MagScene *scene)
{
    memset(&scene->m_focus, 0, sizeof(scene->m_focus));
    scene->m_focus.m_tex = -1;
    scene->m_focus.m_strength = 1.0f;
    scene->m_focus.m_far1 = 300.0f;
    scene->m_focus.m_far2 = 600.0f;
    scene->m_focus.m_scriptBuf = 0;
    scene->m_focus.m_scriptPos = 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", s_sceneFocusTmHeader);

extern "C" void sceneSetFocusMode(MagScene *scene, int mode) {
    int tex = scene->m_focus.m_tex;
    if (mode == 0) {
        if (tex != -1) {
            scene->m_tex_info.releaseTex(tex);
            scene->m_focus.m_tex = -1;
        }
        scene->m_focus.m_mode = 0;
        scene->m_focus.m_scriptBuf = 0;
        scene->m_focus.m_scriptPos = 0;
        return;
    }
    if (tex == -1) {
        MagSceneFocusTexName buf = s_sceneFocusTmHeader;
        int idx = scene->m_tex_info.addPicture(&buf, "efffocus");
        scene->m_focus.m_tex = idx;
        if (idx == tex) {
            ror_assert("mag/magscenefocus.cpp", 0x89, "m_focus.m_texindex != -1");
        }
    }
    scene->m_focus.m_mode = mode;
}

extern "C" void sceneStepFocus(MagScene *scene)
{
    if (scene->m_focus.m_lerpStrength.m_len > 0) {
        scene->m_focus.m_strength = focusLerpStep(scene, &scene->m_focus.m_lerpStrength);
    }
    if (scene->m_focus.m_lerpFar1.m_len > 0) {
        scene->m_focus.m_far1 = focusLerpStep(scene, &scene->m_focus.m_lerpFar1);
    }
    if (scene->m_focus.m_lerpFar2.m_len > 0) {
        scene->m_focus.m_far2 = focusLerpStep(scene, &scene->m_focus.m_lerpFar2);
    }
    if (scene->m_focus.m_scriptBuf != 0) {
        focusRunScript(scene);
    }
}

extern "C" float focusLerpStep(MagScene *scene, MagSceneFocusLerp *lerp)
{
    int count = lerp->m_count + 1;
    int max = lerp->m_len;
    float start = lerp->m_from;
    lerp->m_count = count;
    float curValue = start + ((lerp->m_to - start) * (float)count) / (float)max;
    if (count >= max) {
        lerp->m_len = 0;
    }
    return curValue;
}

extern "C" void sceneMoveFocusDist(MagScene *scene, int kind, float fparg0, float fparg1, int frames)
{
    switch (kind) {
    case 1:
        scene->m_focus.m_far1 = focusLerpStart(scene, &scene->m_focus.m_lerpFar1,
                                                          (fparg0 < 0.0f) ? scene->m_focus.m_far1 : fparg0, fparg1, frames);
        break;
    case 2:
        scene->m_focus.m_far2 = focusLerpStart(scene, &scene->m_focus.m_lerpFar2,
                                                          (fparg0 < 0.0f) ? scene->m_focus.m_far2 : fparg0, fparg1, frames);
        break;
    default:
        break;
    }
}

extern "C" float focusLerpStart(MagScene *scene, MagSceneFocusLerp *lerp, float fparg0, float fparg1, int frames)
{
    if (frames == 0) {
        lerp->m_len = 0;
        return fparg1;
    }
    lerp->m_len = frames;
    lerp->m_to = fparg1;
    lerp->m_count = 0;
    lerp->m_from = fparg0;
    return fparg0;
}

extern "C" void sceneDrawFocus(MagScene *scene, I3dDraw *draw, int flags)
{
    if (scene->m_focus.m_tex != -1) {
        float temp = scene->m_focus.m_strength;
        int flag = (flags & 1) ? 0 : 0x70;
        float strength;
        scene->m_focus.m_zbias = 0.0f;
        if (temp <= 0.0f) {
            strength = 0.01f;
        } else {
            strength = temp;
        }
        scene->m_focus.m_strength = strength;
        if (scene->m_focus.m_mode & 2) {
            focusCopyPicture(scene, draw, flag);
            focusDrawPicture(scene, draw, flag, scene->m_focus.m_far2);
            focusCopyPicture(scene, draw, flag);
            focusDrawPicture(scene, draw, flag, scene->m_focus.m_far2);
        }
        if (scene->m_focus.m_mode & 1) {
            focusCopyPicture(scene, draw, flag);
            focusDrawPicture(scene, draw, flag, scene->m_focus.m_far1);
        }
        scene->m_focus.m_strength = temp;
    }
}

extern "C" void focusCopyPicture(MagScene *scene, I3dDraw *draw, int fbFlags)
{
    I3dRenderStage *stage = i3dDrawCreateStage(draw, scene->m_focus.m_zbias + 860.0f);
    scene->m_focus.m_zbias += 0.01f;
    unsigned long long *pkt = i3dRenderStageOpenSortedColorPacket(stage, 0.0f);
    pkt = i3dPackGsRegWrite(pkt, 0x4C, 0x40138ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x18, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 6, (((unsigned int)(fbFlags << 13) >> 8) | 0x24020000U) | ((unsigned long long)0x9000 << 18));
    pkt = i3dPackGsRegWrite(pkt, 0x3F, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 8, 5ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x4A, 1ULL);
    pkt = i3dPackGsRegWrite(pkt, 1, 0x80808080ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x14, 0x60ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x31001ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0ULL);
    pkt = packTexturedQuad(pkt, 1, 0, 0, 0x2000, 0x1C00, 0, 0, 0x1000, 0x1000);
    pkt = i3dPackGsRegWrite(pkt, 0x4A, 0ULL);
    i3dRenderStageCloseColorPacket(stage, pkt);
}

#include "mw/i3dpacket.h"
struct MagSceneFocusVec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct MagSceneFocusMat {
    float m[4][4];
} __attribute__((aligned(8)));
extern "C" void focusDrawPicture(MagScene *scene, I3dDraw *draw, int gsFlags, float fparg0)
{
    __PTRDIFF_TYPE__ cam = (__PTRDIFF_TYPE__)scene->getCamera();     // held as a number: the matrix copy stays in order
    void *viewParam = &scene->m_view;
    I3dRenderStage *stage = i3dDrawCreateStage(draw, scene->m_focus.m_zbias + 860.0f);
    scene->m_focus.m_zbias += 0.01f;

    I3dViewState *view = i3dDrawBuildPerspectiveView(draw, viewParam, ((DogCamera *)cam)->getViewMatrix());
    if (!view) {
        ror_assert("mag/magscenefocus.cpp", 0x1F0, "view");
    }
    i3dRenderStageSetViewState(stage, view);

    {
        I3dLightList light;
        memset(&light, 0, sizeof(light));
        light.m_ambient.m_color[0] = 1.0f;
        light.m_ambient.m_color[1] = 1.0f;
        light.m_ambient.m_color[2] = 1.0f;
        light.m_ambient.m_color[3] = 1.0f;
        I3dLightState *lstate = i3dDrawCreateLightState(draw, &light);
        if (!lstate) {
            ror_assert("mag/magscenefocus.cpp", 0x1FF, "light");
        }
        i3dRenderStageSetLightState(stage, lstate);
    }

    int texId;
    I3dRenderNode *node;
    {
        Arg223558 nodeArgs;
        register int texIdx PS2_REG("$2") = scene->m_focus.m_tex;
        nodeArgs.unk04 = &texId;
        nodeArgs.unk08 = 1;
        nodeArgs.unk00 = 1.0f;
        texId = texIdx;
        nodeArgs.unk0C = 0;
        nodeArgs.unk10 = 0;
        nodeArgs.unk14 = 0;
        node = i3dRenderStageReserveRenderNode(stage, &nodeArgs);
    }
    i3dRenderStageSetRenderNode(stage, node);

    unsigned long long *pkt = i3dRenderStageOpenSortedColorPacket(stage, 1.0f);
    pkt = i3dPackGsRegWrite(pkt, 0x4C, (unsigned int)(gsFlags | 0x80000));
    pkt = i3dPackGsRegWrite(pkt, 0x18, 0x720000007000ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x3F, 0ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x08, 5ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x5000DULL);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0x44ULL);
    pkt = i3dPackViewDmaCall(pkt, stage);
    pkt = i3dPackDmaRefGif(pkt, i3dRenderNodeGetPacketSlot(node, 0));
    pkt = i3dEmitStageStateUnpack(pkt, stage, 1);

    MagSceneFocusVec4 uvRect = { 0.0f, 0.0f, 1.0f, 1.0f };
    pkt = i3dWriteVuVectorUnpack(pkt, &uvRect.x);

    ((DogCamera *)cam)->transform();

    float pos[4];
    MagSceneFocusMat mat = *(const MagSceneFocusMat *)((DogCamera *)cam)->m_mat;
    MagSceneFocusVec4 scale = { 1.0f, 1.0f, 1.0f, 1.0f };
    MagSceneFocusVec4 color = { 1.0f, 1.0f, 1.0f, scene->m_focus.m_strength };
    i3dVuScaleVector(pos, mat.m[2], fparg0);
    i3dVuAddVector(pos, pos, mat.m[3]);
    pos[3] = 1.0f;

    scale.x = ((scene->m_view.m_maxX - scene->m_view.m_minX) * fparg0) / scene->m_view.m_dist;
    scale.y = ((scene->m_view.m_maxY - scene->m_view.m_minY) * fparg0) / scene->m_view.m_dist;

    i3dVuScaleMatrixAll(mat.m, mat.m, &scale.x);
    pkt = i3dWriteVuMatrixUnpack(pkt, mat.m);
    pkt = i3dWriteVuTwoVectors(pkt, (const u_long128 *)pos, (const u_long128 *)&color);
    pkt = i3dKeepPacketCursor(pkt);
    i3dRenderStageCloseColorPacket(stage, pkt);
}

extern "C" int strFindStr(const char *haystack, const char *needle)
{
    int len = strlen(needle);
    int maxIdx = strlen(haystack) - len;
    for (int i = 0; i <= maxIdx; i++) {
        if (strncmp(haystack + i, needle, len) == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" int strSplit(const char *str, const char *delims, char *outBuf)
{
    int out = 0;
    int i = 0;
    int count = 0;
    int len0 = strlen(str);
    int len1 = strlen(delims);
    register int start PS2_REG("$5") = 0; // pin global-alloc register to match game's $a1/$a2/$a0 split

    if (len0 > 0) {
        do {
            register int j PS2_REG("$6");
            for (j = 0; j < len1; j++) {
                if (str[i] == delims[j]) {
                    break;
                }
            }
            if (j != len1) {
                int segLen = i - start;
                if (segLen > 0) {
                    memcpy(&outBuf[out], &str[start], segLen);
                    out += segLen;
                    outBuf[out++] = 0;
                    count++;
                }
                start = i + 1;
            }
            i++;
        } while (i < len0);
    }

    int segLen = i - start;
    if (segLen > 0) {
        memcpy(&outBuf[out], &str[start], segLen);
        out += segLen;
        outBuf[out] = 0;
        count++;
    }
    return count;
}

extern "C" int focusGetDistKind(const char *str)
{
    if (strcmp(str, "far1far2") == 0) {
        return 3;
    }
    if (strcmp(str, "far1") == 0) {
        return 1;
    }
    return (strcmp(str, "far2") == 0) ? 2 : 0;
}

extern "C" void sceneStartFocusScript(MagScene *scene, void *scriptBuf, int scriptSize)
{
    if (scriptBuf != 0) {
        sceneSetFocusMode(scene, 3);
        scene->m_focus.m_scriptBuf = (int)scriptBuf;
        scene->m_focus.m_scriptSize = scriptSize;
        scene->m_focus.m_scriptPos = 0;
        scene->m_focus.m_waitCount = -1;
        scene->m_focus.m_waitMax = -1;
    }
}

extern "C" void focusRunScript(MagScene *scene)
{
    int waitCount = scene->m_focus.m_waitCount + 1;
    int max = scene->m_focus.m_waitMax;
    scene->m_focus.m_waitCount = waitCount;
    if (waitCount >= max) {
        int len;
        char buf[0x80];
        goto next;
        do {
            strlwr(buf);
            if (!focusRunScriptLine(scene, buf)) {
                return;
            }
            scene->m_focus.m_scriptPos += len;
        next:
            buf[0] = '\r';
            buf[1] = '\n';
            buf[2] = '\0';
            len = strFindStr((const char *)(scene->m_focus.m_scriptBuf + scene->m_focus.m_scriptPos), buf);
            register int off PS2_REG("$5") = scene->m_focus.m_scriptPos; // pin $a1 so base+off stays in each branch
            if (len >= 0 && scene->m_focus.m_scriptSize >= off + len) {
                memcpy(buf, (void *)(scene->m_focus.m_scriptBuf + off), len);
                buf[len] = '\0';
                len += 2;
            } else {
                len = scene->m_focus.m_scriptSize - off;
                memcpy(buf, (void *)(scene->m_focus.m_scriptBuf + off), len);
                buf[len] = '\0';
            }
        } while (strlen(buf) != 0);
        sceneSetFocusMode(scene, 0);
    }
}

extern "C" int focusRunScriptLine(MagScene *scene, char *line)
{
    char buf[0x80] = "";
    int num = strSplit(line, " \t", buf);
    if (num < 2) {
        return 1;
    }

    int numArg = atoi(buf);
    if (scene->m_focus.m_waitCount < numArg) {
        scene->m_focus.m_waitMax = numArg;
        return 0;
    }

    char *tok = buf + strlen(buf) + 1;
    float startFloat, endFloat;
    if (strcmp(tok, "start") == 0) {
        if (num < 3) {
            ror_assert("mag/magscenefocus.cpp", 0x389, "num>=(2+1)");
        }
        tok += strlen(tok) + 1;
        sceneSetFocusMode(scene, focusGetDistKind(tok));
    } else if (strcmp(tok, "term") == 0) {
        sceneSetFocusMode(scene, 0);
        return 0;
    } else if (strcmp(tok, "setalpha") == 0) {
        if (num < 5) {
            ror_assert("mag/magscenefocus.cpp", 0x395, "num>=(2+3)");
        }
        tok += strlen(tok) + 1;
        startFloat = (float)atof(tok);
        tok += strlen(tok) + 1;
        endFloat = (float)atof(tok);
        tok += strlen(tok) + 1;
        numArg = atoi(tok);
        scene->m_focus.m_strength = focusLerpStart(scene, &scene->m_focus.m_lerpStrength,
                                                              (startFloat < 0.0f) ? scene->m_focus.m_strength : startFloat, endFloat, numArg);
    } else if (strcmp(tok, "setdist") == 0) {
        if (num < 6) {
            ror_assert("mag/magscenefocus.cpp", 0x39D, "num>=(2+4)");
        }
        tok += strlen(tok) + 1;
        numArg = focusGetDistKind(tok);
        tok += strlen(tok) + 1;
        startFloat = (float)atof(tok);
        tok += strlen(tok) + 1;
        endFloat = (float)atof(tok);
        tok += strlen(tok) + 1;
        int frames = atoi(tok);
        sceneMoveFocusDist(scene, numArg, startFloat, endFloat, frames);
    } else if (strcmp(tok, "movealpha") == 0) {
        if (num < 4) {
            ror_assert("mag/magscenefocus.cpp", 0x3A6, "num>=(2+2)");
        }
        tok += strlen(tok) + 1;
        startFloat = (float)atof(tok);
        tok += strlen(tok) + 1;
        int frames = atoi(tok);
        scene->m_focus.m_strength = focusLerpStart(scene, &scene->m_focus.m_lerpStrength,
                                                              scene->m_focus.m_strength, startFloat, frames);
    } else if (strcmp(tok, "movedist") == 0) {
        if (num < 5) {
            ror_assert("mag/magscenefocus.cpp", 0x3AD, "num>=(2+3)");
        }
        tok += strlen(tok) + 1;
        numArg = focusGetDistKind(tok);
        tok += strlen(tok) + 1;
        startFloat = (float)atof(tok);
        tok += strlen(tok) + 1;
        int frames = atoi(tok);
        sceneMoveFocusDist(scene, numArg, -1.0f, startFloat, frames);
    } else {
        ror_assert("mag/magscenefocus.cpp", 0x3B5, "0");
    }
    return 1;
}
