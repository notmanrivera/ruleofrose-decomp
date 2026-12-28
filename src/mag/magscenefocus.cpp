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

extern "C" void tenkyuInitMotion(MagScene *arg0, MagTenkyu *arg1, void *arg2)
{
    int size = arg1->m_num * sizeof(tag_I3mPosture_s) + arg1->m_num * sizeof(float[4][4]) * 2 + (arg1->m_num + 1) * sizeof(short);
    void *buf = g_bedMemory.alloc(size, -1);
    tag_I3mPosture_s *posture = (tag_I3mPosture_s *)buf;
    int n = arg1->m_num;
    float (*localMat)[4][4] = (float (*)[4][4])(posture + n);
    float (*modelMat)[4][4] = localMat + n;
    short *assign = (short *)(modelMat + n);
    assign[0] = arg1->m_num;

    int i;
    for (i = 0; i < arg1->m_num; i++) {
        const char *name = func_0022B730(arg2, (unsigned short)i);
        if (!name) {
            assign[i + 1] = -1;
        } else {
            int idx = func_0022B3D8(arg1->m_root, name);
            assign[i + 1] = (idx >= 0) ? (short)idx : (short)-1;
        }
    }

    func_0021A700(arg1->m_root, localMat);
    func_0022E960(arg2, posture, 0x111, 0.0f);
    func_0022F7A0(posture, localMat, assign);
    func_0021A760(arg1->m_root, arg1->m_mat, localMat);

    float dur = func_0022E958(arg2);
    dur += dur;
    func_0022E960(arg2, posture, 0x111, dur);
    func_0022F7A0(posture, localMat, assign);
    func_0021A760(arg1->m_root, modelMat, localMat);

    for (i = 0; i < arg1->m_num; i++) {
        float v0[4];
        float v1[4];
        float cross[4];
        func_002375D8(v0, arg1->m_mat[i][1]);
        func_002375D8(v1, modelMat[i][1]);
        func_00237560(cross, v0, v1);
        arg1->m_speed[i] = calcAngleSpeed(acosf(func_00237580(v0, v1)), cross[1], dur);
    }
    g_bedMemory.free(buf);
}

extern "C" void sceneTurnTenkyu(MagScene *arg0)
{
    MagSceneMapModels *obj = arg0->m_map;
    for (int i = 0; i < 4; i++, obj++) {
        for (int j = 0; j < obj->m_tenkyu.m_num; j++) {
            func_00237830(obj->m_tenkyu.m_mat[j], obj->m_tenkyu.m_mat[j], obj->m_tenkyu.m_speed[j]);
        }
    }
}

extern "C" void sceneDrawTenkyu(MagScene *arg0, I3dDraw *arg1)
{
    MagSceneMapModels *obj = arg0->m_map;
    int i;
    for (i = 0; i < 4; i++, obj++) {
        if (obj->m_tenkyu.m_root != 0) {
            break;
        }
    }
    if (i == 4) {
        return;
    }

    I3dRenderStage *stage = func_0021F7E0(arg1, 490.0f);
    I3dLightList light;
    memset(&light, 0, sizeof(light));
    light.m_ambient.m_color[2] = light.m_ambient.m_color[1] = light.m_ambient.m_color[0] = 1.0f;
    func_00223240(stage, func_0021B148(arg1, &light));

    MagViewParam view = arg0->m_view;
    view.m_farClip = 100000.0f;
    view.m_scrZNear = view.m_scrZFar = 0.0f;
    DogCamera *cam = &arg0->m_camera;
    func_00223260(stage, func_00226C58(arg1, &view, cam->getViewMatrix()));

    unsigned long long *pkt = func_00223378(stage);
    pkt = func_0021B550(pkt, 0x42, 0x44ULL);
    pkt = func_0021B550(pkt, 0x4A, 0ULL);
    pkt = func_0021B550(pkt, 0x08, 0ULL);
    pkt = func_0021B550(pkt, 0x47, 0x13001ULL);
    func_00223398(stage, pkt);

    float mat[4][4];
    func_00237340(mat);
    float *dst = mat[3];
    // Pin to $f0 so the three component copies stay serialized like the game's
    // lwc1/swc1 pairs and sched2 fills the last load delay slot with mat[3][1] = 0.
    register float f PS2_REG("$f0");
    f = cam->m_pos.m_x;
    *dst++ = f;
    f = cam->m_pos.m_y;
    *dst++ = f;
    f = cam->m_pos.m_z;
    *dst++ = f;
    mat[3][1] = 0.0f;

    for (i = 0; i < 4; i++, obj++) {
        if (obj->m_tenkyu.m_root != 0) {
            i3dCallLocked((void *)stage, obj->m_tenkyu.m_root, obj->m_tenkyu.m_mat, mat, 0);
        }
    }
}

extern "C" unsigned long long *packTexturedQuad(unsigned long long *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9)
{
    // Pin callee-saved and tag registers so arg8 stays in $s5 (using $fp for arg2)
    // and GIF tag stores match the game's register assignment.
    register int r5 PS2_REG("$16") = arg5;
    register int r7 PS2_REG("$17") = arg7;
    register int r1 PS2_REG("$19") = arg1;
    register int r4 PS2_REG("$22") = arg4;
    register int r6 PS2_REG("$23") = arg6;
    register long long r8 PS2_REG("$21") = arg8;
    MagSceneFocusGif *q = (MagSceneFocusGif *)func_0021B4D0(arg0, 4, 0x10, 0);
    long long a9 = (long long)arg9 << 16;
    q->m_prim = ((long long)r1 << 6) | 0x116;
    q->m_v0 = (long long)arg2 | ((long long)arg3 << 16);
    q->m_v2 = (long long)r4 | ((long long)r5 << 16);
    q->m_v1 = (long long)r6 | ((long long)r7 << 16);
    r8 |= a9;
    q->m_v3 = r8;
    register unsigned long long tag0 PS2_REG("$5") = 0x6400000000008001ULL;
    register unsigned long long tag1 PS2_REG("$4") = 0x5353F0ULL;
    q->m_tag0 = tag0;
    q->m_tag1 = tag1;
    return (unsigned long long *)(q + 1);
}

extern "C" void sceneInitFocus(MagScene *arg0)
{
    memset(&arg0->m_focus, 0, sizeof(arg0->m_focus));
    arg0->m_focus.m_tex = -1;
    arg0->m_focus.m_strength = 1.0f;
    arg0->m_focus.m_far1 = 300.0f;
    arg0->m_focus.m_far2 = 600.0f;
    arg0->m_focus.m_scriptBuf = 0;
    arg0->m_focus.m_scriptPos = 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", s_sceneFocusTmHeader);

extern "C" void sceneSetFocusMode(MagScene *arg0, int arg1) {
    int tex = arg0->m_focus.m_tex;
    if (arg1 == 0) {
        if (tex != -1) {
            arg0->m_tex_info.releaseTex(tex);
            arg0->m_focus.m_tex = -1;
        }
        arg0->m_focus.m_mode = 0;
        arg0->m_focus.m_scriptBuf = 0;
        arg0->m_focus.m_scriptPos = 0;
        return;
    }
    if (tex == -1) {
        MagSceneFocusTexName buf = s_sceneFocusTmHeader;
        int idx = arg0->m_tex_info.addPicture(&buf, "efffocus");
        arg0->m_focus.m_tex = idx;
        if (idx == tex) {
            ror_assert("mag/magscenefocus.cpp", 0x89, "m_focus.m_texindex != -1");
        }
    }
    arg0->m_focus.m_mode = arg1;
}

extern "C" void sceneStepFocus(MagScene *arg0)
{
    if (arg0->m_focus.m_lerpStrength.m_len > 0) {
        arg0->m_focus.m_strength = focusLerpStep(arg0, &arg0->m_focus.m_lerpStrength);
    }
    if (arg0->m_focus.m_lerpFar1.m_len > 0) {
        arg0->m_focus.m_far1 = focusLerpStep(arg0, &arg0->m_focus.m_lerpFar1);
    }
    if (arg0->m_focus.m_lerpFar2.m_len > 0) {
        arg0->m_focus.m_far2 = focusLerpStep(arg0, &arg0->m_focus.m_lerpFar2);
    }
    if (arg0->m_focus.m_scriptBuf != 0) {
        focusRunScript(arg0);
    }
}

extern "C" float focusLerpStep(MagScene *arg0, MagSceneFocusLerp *arg1)
{
    int count = arg1->m_count + 1;
    int max = arg1->m_len;
    float start = arg1->m_from;
    arg1->m_count = count;
    float res = start + ((arg1->m_to - start) * (float)count) / (float)max;
    if (count >= max) {
        arg1->m_len = 0;
    }
    return res;
}

extern "C" void sceneMoveFocusDist(MagScene *arg0, int arg1, float fparg0, float fparg1, int arg2)
{
    switch (arg1) {
    case 1:
        arg0->m_focus.m_far1 = focusLerpStart(arg0, &arg0->m_focus.m_lerpFar1,
                                                          (fparg0 < 0.0f) ? arg0->m_focus.m_far1 : fparg0, fparg1, arg2);
        break;
    case 2:
        arg0->m_focus.m_far2 = focusLerpStart(arg0, &arg0->m_focus.m_lerpFar2,
                                                          (fparg0 < 0.0f) ? arg0->m_focus.m_far2 : fparg0, fparg1, arg2);
        break;
    default:
        break;
    }
}

extern "C" float focusLerpStart(MagScene *arg0, MagSceneFocusLerp *arg1, float fparg0, float fparg1, int arg2)
{
    if (arg2 == 0) {
        arg1->m_len = 0;
        return fparg1;
    }
    arg1->m_len = arg2;
    arg1->m_to = fparg1;
    arg1->m_count = 0;
    arg1->m_from = fparg0;
    return fparg0;
}

extern "C" void sceneDrawFocus(MagScene *arg0, I3dDraw *arg1, int arg2)
{
    if (arg0->m_focus.m_tex != -1) {
        float temp = arg0->m_focus.m_strength;
        int flag = (arg2 & 1) ? 0 : 0x70;
        float f;
        arg0->m_focus.m_zbias = 0.0f;
        if (temp <= 0.0f) {
            f = 0.01f;
        } else {
            f = temp;
        }
        arg0->m_focus.m_strength = f;
        if (arg0->m_focus.m_mode & 2) {
            focusCopyPicture(arg0, arg1, flag);
            focusDrawPicture(arg0, arg1, flag, arg0->m_focus.m_far2);
            focusCopyPicture(arg0, arg1, flag);
            focusDrawPicture(arg0, arg1, flag, arg0->m_focus.m_far2);
        }
        if (arg0->m_focus.m_mode & 1) {
            focusCopyPicture(arg0, arg1, flag);
            focusDrawPicture(arg0, arg1, flag, arg0->m_focus.m_far1);
        }
        arg0->m_focus.m_strength = temp;
    }
}

extern "C" void focusCopyPicture(MagScene *arg0, I3dDraw *arg1, int arg2)
{
    I3dRenderStage *temp_s2 = func_0021F7E0(arg1, arg0->m_focus.m_zbias + 860.0f);
    arg0->m_focus.m_zbias += 0.01f;
    unsigned long long *p = func_00223298(temp_s2, 0.0f);
    p = func_0021B550(p, 0x4C, 0x40138ULL);
    p = func_0021B550(p, 0x18, 0ULL);
    p = func_0021B550(p, 6, (((unsigned int)(arg2 << 13) >> 8) | 0x24020000U) | ((unsigned long long)0x9000 << 18));
    p = func_0021B550(p, 0x3F, 0ULL);
    p = func_0021B550(p, 8, 5ULL);
    p = func_0021B550(p, 0x4A, 1ULL);
    p = func_0021B550(p, 1, 0x80808080ULL);
    p = func_0021B550(p, 0x14, 0x60ULL);
    p = func_0021B550(p, 0x47, 0x31001ULL);
    p = func_0021B550(p, 0x42, 0ULL);
    p = packTexturedQuad(p, 1, 0, 0, 0x2000, 0x1C00, 0, 0, 0x1000, 0x1000);
    p = func_0021B550(p, 0x4A, 0ULL);
    func_002232F0(temp_s2, p);
}

#include "mw/i3dpacket.h"
struct MagSceneFocusVec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));
struct MagSceneFocusMat {
    float m[4][4];
} __attribute__((aligned(8)));
extern "C" void focusDrawPicture(MagScene *arg0, I3dDraw *arg1, int arg2, float fparg0)
{
    __PTRDIFF_TYPE__ cam = (__PTRDIFF_TYPE__)arg0->getCamera();     // held as a number: the matrix copy stays in order
    void *viewParam = &arg0->m_view;
    I3dRenderStage *stage = func_0021F7E0(arg1, arg0->m_focus.m_zbias + 860.0f);
    arg0->m_focus.m_zbias += 0.01f;

    I3dViewState *view = func_00226C58(arg1, viewParam, ((DogCamera *)cam)->getViewMatrix());
    if (!view) {
        ror_assert("mag/magscenefocus.cpp", 0x1F0, "view");
    }
    func_00223260(stage, view);

    {
        I3dLightList light;
        memset(&light, 0, sizeof(light));
        light.m_ambient.m_color[0] = 1.0f;
        light.m_ambient.m_color[1] = 1.0f;
        light.m_ambient.m_color[2] = 1.0f;
        light.m_ambient.m_color[3] = 1.0f;
        I3dLightState *lstate = func_0021B148(arg1, &light);
        if (!lstate) {
            ror_assert("mag/magscenefocus.cpp", 0x1FF, "light");
        }
        func_00223240(stage, lstate);
    }

    int texId;
    I3dRenderNode *node;
    {
        Arg223558 q;
        register int t PS2_REG("$2") = arg0->m_focus.m_tex;
        q.unk04 = &texId;
        q.unk08 = 1;
        q.unk00 = 1.0f;
        texId = t;
        q.unk0C = 0;
        q.unk10 = 0;
        q.unk14 = 0;
        node = func_00223558(stage, &q);
    }
    func_00223228(stage, node);

    unsigned long long *p = func_00223298(stage, 1.0f);
    p = func_0021B550(p, 0x4C, (unsigned int)(arg2 | 0x80000));
    p = func_0021B550(p, 0x18, 0x720000007000ULL);
    p = func_0021B550(p, 0x3F, 0ULL);
    p = func_0021B550(p, 0x08, 5ULL);
    p = func_0021B550(p, 0x47, 0x5000DULL);
    p = func_0021B550(p, 0x42, 0x44ULL);
    p = func_0021B5A0(p, stage);
    p = func_0021B4F8(p, func_0021B260(node, 0));
    p = func_0021E5A0(p, stage, 1);

    MagSceneFocusVec4 uv = { 0.0f, 0.0f, 1.0f, 1.0f };
    p = func_0021E488(p, &uv.x);

    ((DogCamera *)cam)->transform();

    float pos[4];
    MagSceneFocusMat mat = *(const MagSceneFocusMat *)((DogCamera *)cam)->m_mat;
    MagSceneFocusVec4 scale = { 1.0f, 1.0f, 1.0f, 1.0f };
    MagSceneFocusVec4 color = { 1.0f, 1.0f, 1.0f, arg0->m_focus.m_strength };
    func_00237360(pos, mat.m[2], fparg0);
    func_002373D8(pos, pos, mat.m[3]);
    pos[3] = 1.0f;

    scale.x = ((arg0->m_view.m_maxX - arg0->m_view.m_minX) * fparg0) / arg0->m_view.m_dist;
    scale.y = ((arg0->m_view.m_maxY - arg0->m_view.m_minY) * fparg0) / arg0->m_view.m_dist;

    func_00237A40(mat.m, mat.m, &scale.x);
    p = func_0021E428(p, mat.m);
    p = func_0021E690(p, (const u_long128 *)pos, (const u_long128 *)&color);
    p = func_0021E688(p);
    func_002232F0(stage, p);
}

extern "C" int strFindStr(const char *arg0, const char *arg1)
{
    int len = strlen(arg1);
    int n = strlen(arg0) - len;
    for (int i = 0; i <= n; i++) {
        if (strncmp(arg0 + i, arg1, len) == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" int strSplit(const char *arg0, const char *arg1, char *arg2)
{
    int out = 0;
    int i = 0;
    int count = 0;
    int len0 = strlen(arg0);
    int len1 = strlen(arg1);
    register int start PS2_REG("$5") = 0; // pin global-alloc register to match game's $a1/$a2/$a0 split

    if (len0 > 0) {
        do {
            register int j PS2_REG("$6");
            for (j = 0; j < len1; j++) {
                if (arg0[i] == arg1[j]) {
                    break;
                }
            }
            if (j != len1) {
                int n = i - start;
                if (n > 0) {
                    memcpy(&arg2[out], &arg0[start], n);
                    out += n;
                    arg2[out++] = 0;
                    count++;
                }
                start = i + 1;
            }
            i++;
        } while (i < len0);
    }

    int n = i - start;
    if (n > 0) {
        memcpy(&arg2[out], &arg0[start], n);
        out += n;
        arg2[out] = 0;
        count++;
    }
    return count;
}

extern "C" int focusGetDistKind(const char *arg0)
{
    if (strcmp(arg0, "far1far2") == 0) {
        return 3;
    }
    if (strcmp(arg0, "far1") == 0) {
        return 1;
    }
    return (strcmp(arg0, "far2") == 0) ? 2 : 0;
}

extern "C" void sceneStartFocusScript(MagScene *arg0, void *arg1, int arg2)
{
    if (arg1 != 0) {
        sceneSetFocusMode(arg0, 3);
        arg0->m_focus.m_scriptBuf = (int)arg1;
        arg0->m_focus.m_scriptSize = arg2;
        arg0->m_focus.m_scriptPos = 0;
        arg0->m_focus.m_waitCount = -1;
        arg0->m_focus.m_waitMax = -1;
    }
}

extern "C" void focusRunScript(MagScene *arg0)
{
    int n = arg0->m_focus.m_waitCount + 1;
    int max = arg0->m_focus.m_waitMax;
    arg0->m_focus.m_waitCount = n;
    if (n >= max) {
        int len;
        char buf[0x80];
        goto next;
        do {
            strlwr(buf);
            if (!focusRunScriptLine(arg0, buf)) {
                return;
            }
            arg0->m_focus.m_scriptPos += len;
        next:
            buf[0] = '\r';
            buf[1] = '\n';
            buf[2] = '\0';
            len = strFindStr((const char *)(arg0->m_focus.m_scriptBuf + arg0->m_focus.m_scriptPos), buf);
            register int off PS2_REG("$5") = arg0->m_focus.m_scriptPos; // pin $a1 so base+off stays in each branch
            if (len >= 0 && arg0->m_focus.m_scriptSize >= off + len) {
                memcpy(buf, (void *)(arg0->m_focus.m_scriptBuf + off), len);
                buf[len] = '\0';
                len += 2;
            } else {
                len = arg0->m_focus.m_scriptSize - off;
                memcpy(buf, (void *)(arg0->m_focus.m_scriptBuf + off), len);
                buf[len] = '\0';
            }
        } while (strlen(buf) != 0);
        sceneSetFocusMode(arg0, 0);
    }
}

extern "C" int focusRunScriptLine(MagScene *arg0, char *arg1)
{
    char buf[0x80] = "";
    int num = strSplit(arg1, " \t", buf);
    if (num < 2) {
        return 1;
    }

    int val = atoi(buf);
    if (arg0->m_focus.m_waitCount < val) {
        arg0->m_focus.m_waitMax = val;
        return 0;
    }

    char *p = buf + strlen(buf) + 1;
    float f0, f1;
    if (strcmp(p, "start") == 0) {
        if (num < 3) {
            ror_assert("mag/magscenefocus.cpp", 0x389, "num>=(2+1)");
        }
        p += strlen(p) + 1;
        sceneSetFocusMode(arg0, focusGetDistKind(p));
    } else if (strcmp(p, "term") == 0) {
        sceneSetFocusMode(arg0, 0);
        return 0;
    } else if (strcmp(p, "setalpha") == 0) {
        if (num < 5) {
            ror_assert("mag/magscenefocus.cpp", 0x395, "num>=(2+3)");
        }
        p += strlen(p) + 1;
        f0 = (float)atof(p);
        p += strlen(p) + 1;
        f1 = (float)atof(p);
        p += strlen(p) + 1;
        val = atoi(p);
        arg0->m_focus.m_strength = focusLerpStart(arg0, &arg0->m_focus.m_lerpStrength,
                                                              (f0 < 0.0f) ? arg0->m_focus.m_strength : f0, f1, val);
    } else if (strcmp(p, "setdist") == 0) {
        if (num < 6) {
            ror_assert("mag/magscenefocus.cpp", 0x39D, "num>=(2+4)");
        }
        p += strlen(p) + 1;
        val = focusGetDistKind(p);
        p += strlen(p) + 1;
        f0 = (float)atof(p);
        p += strlen(p) + 1;
        f1 = (float)atof(p);
        p += strlen(p) + 1;
        int frames = atoi(p);
        sceneMoveFocusDist(arg0, val, f0, f1, frames);
    } else if (strcmp(p, "movealpha") == 0) {
        if (num < 4) {
            ror_assert("mag/magscenefocus.cpp", 0x3A6, "num>=(2+2)");
        }
        p += strlen(p) + 1;
        f0 = (float)atof(p);
        p += strlen(p) + 1;
        int frames = atoi(p);
        arg0->m_focus.m_strength = focusLerpStart(arg0, &arg0->m_focus.m_lerpStrength,
                                                              arg0->m_focus.m_strength, f0, frames);
    } else if (strcmp(p, "movedist") == 0) {
        if (num < 5) {
            ror_assert("mag/magscenefocus.cpp", 0x3AD, "num>=(2+3)");
        }
        p += strlen(p) + 1;
        val = focusGetDistKind(p);
        p += strlen(p) + 1;
        f0 = (float)atof(p);
        p += strlen(p) + 1;
        int frames = atoi(p);
        sceneMoveFocusDist(arg0, val, -1.0f, f0, frames);
    } else {
        ror_assert("mag/magscenefocus.cpp", 0x3B5, "0");
    }
    return 1;
}
