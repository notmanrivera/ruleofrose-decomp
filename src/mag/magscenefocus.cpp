#include "include_asm.h"
#include "ror.h"
#include "sdk/string.h"
#include "mag/magscenefocus.h"
#include "bed/bedmemory.h"
#include "dog/dogcamera.h"
extern "C" int func_0021B148(int, void *);
extern "C" void func_00223240(int, int);
extern "C" int func_00226C58(int, void *, float (*)[4]);
extern "C" void func_00223260(int, int);
extern "C" void *func_00223378(int);
extern "C" void func_00223398(int, void *);
int i3dCallLocked(void *, void *, void *, void *, void *);
extern BedMemory D_006E9800;
extern "C" void func_002375D8(float *, float *);
extern "C" void func_00237560(float *, float *, float *);
extern "C" float func_00237580(float *, float *);
extern "C" float func_0026CAD0(float);
static inline float calcAngleSpeed(float ang, float crossY, float dur)
{
    float denom = dur * 30.0f;
    if (crossY < 0.0f) {
        return -ang / denom;
    } else {
        return ang / denom;
    }
}
extern "C" int strncmp(const char *, const char *, size_t);
extern const MagSceneFocusTexName D_002EEB10;
extern const char D_002EEB40[];
extern const char D_002EEB58[];
extern "C" MagSceneFocusGif *func_0021B4D0(void *, int, int, int);
extern "C" MagSceneFocusGif *func_00140990(void *, int, int, int, int, int, int, int, int, int);
extern "C" void func_00140B20(MagScene *, int);
extern "C" float func_00140D40(MagScene *, MagSceneFocusLerp *);
extern "C" float func_00140E60(MagScene *, MagSceneFocusLerp *, float, float, int);
extern "C" void func_00140FDC(MagScene *, int, int);
extern "C" void func_00141184(MagScene *, int, int, float);
extern "C" int func_0021F7E0(int, float);
extern "C" void *func_00223298(int, float);
extern "C" void *func_0021B550(void *, int, unsigned long long);
extern "C" void func_002232F0(int, void *);
extern "C" void func_0014186C(MagScene *);
extern "C" int func_001419D8(MagScene *, char *);
extern "C" char *strlwr(char *);
extern "C" int strcmp(const char *, const char *);
extern "C" int atoi(const char *);
extern "C" double func_00278288(const char *);
// Translated mechanically from m2c drafts: only what matches byte for byte.

extern "C" void func_00140390(MagScene *arg0, MagSceneFocusAnimInfo *arg1, void *arg2)
{
    int size = arg1->m_num * sizeof(tag_I3mPosture_s) + arg1->m_num * sizeof(float[4][4]) * 2 + (arg1->m_num + 1) * sizeof(short);
    void *buf = D_006E9800.alloc(size, -1);
    tag_I3mPosture_s *posture = (tag_I3mPosture_s *)buf;
    int n = arg1->m_num;
    float (*localMat)[4][4] = (float (*)[4][4])((char *)posture + n * 0x30);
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
        arg1->m_speed[i] = calcAngleSpeed(func_0026CAD0(func_00237580(v0, v1)), cross[1], dur);
    }
    D_006E9800.free(buf);
}

extern "C" void func_0014062C(MagScene *arg0)
{
    MagSceneFocusObj *obj = (MagSceneFocusObj *)arg0->m_unk29540;
    for (int i = 0; i < 4; i++, obj++) {
        for (int j = 0; j < obj->m_unk510; j++) {
            func_00237830(obj->m_unk508[j], obj->m_unk508[j], obj->m_unk50C[j]);
        }
    }
}

extern "C" void func_001406B8(MagScene *arg0, int arg1)
{
    MagSceneFocusObj *obj = (MagSceneFocusObj *)arg0->m_unk29540;
    int i;
    for (i = 0; i < 4; i++, obj++) {
        if (obj->m_unk504 != 0) {
            break;
        }
    }
    if (i == 4) {
        return;
    }

    int stage = func_0021F7E0(arg1, 490.0f);
    MagSceneFocusLight light;
    memset(&light, 0, sizeof(light));
    light.m_ambient[2] = light.m_ambient[1] = light.m_ambient[0] = 1.0f;
    func_00223240(stage, func_0021B148(arg1, &light));

    MagSceneFocusView view = *(MagSceneFocusView *)&arg0->m_unk2AA10;
    view.m_unk00[1] = 100000.0f;
    view.m_unk00[6] = view.m_unk00[7] = 0.0f;
    DogCamera *cam = (DogCamera *)&arg0->m_soundTransform;
    func_00223260(stage, func_00226C58(arg1, &view, cam->getViewMatrix()));

    void *pkt = func_00223378(stage);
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
        if (obj->m_unk504 != 0) {
            i3dCallLocked((void *)stage, obj->m_unk504, obj->m_unk508, mat, 0);
        }
    }
}

extern "C" MagSceneFocusGif *func_00140990(void *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9)
{
    // Pin callee-saved and tag registers so arg8 stays in $s5 (using $fp for arg2)
    // and GIF tag stores match the game's register assignment.
    register int r5 PS2_REG("$16") = arg5;
    register int r7 PS2_REG("$17") = arg7;
    register int r1 PS2_REG("$19") = arg1;
    register int r4 PS2_REG("$22") = arg4;
    register int r6 PS2_REG("$23") = arg6;
    register long long r8 PS2_REG("$21") = arg8;
    MagSceneFocusGif *q = func_0021B4D0(arg0, 4, 0x10, 0);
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
    return q + 1;
}

extern "C" void func_00140A84(MagScene *arg0)
{
    memset(arg0->m_focus_state, 0, sizeof(arg0->m_focus_state));
    MAG_FOCUS_I(arg0, MAG_FOCUS_TEX) = -1;
    MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) = 1.0f;
    MAG_FOCUS_F(arg0, MAG_FOCUS_FAR1) = 300.0f;
    MAG_FOCUS_F(arg0, MAG_FOCUS_FAR2) = 600.0f;
    MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) = 0;
    MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_POS) = 0;
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", D_002EEB10);

extern "C" void func_00140B20(MagScene *arg0, int arg1) {
    int tex = MAG_FOCUS_I(arg0, MAG_FOCUS_TEX);
    if (arg1 == 0) {
        if (tex != -1) {
            arg0->m_tex_info.releaseTex(tex);
            MAG_FOCUS_I(arg0, MAG_FOCUS_TEX) = -1;
        }
        MAG_FOCUS_I(arg0, MAG_FOCUS_MODE) = 0;
        MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) = 0;
        MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_POS) = 0;
        return;
    }
    if (tex == -1) {
        MagSceneFocusTexName buf = D_002EEB10;
        int idx = arg0->m_tex_info.func_00116B5C(&buf, "efffocus");
        MAG_FOCUS_I(arg0, MAG_FOCUS_TEX) = idx;
        if (idx == tex) {
            ror_assert(D_002EEB40, 0x89, D_002EEB58);
        }
    }
    MAG_FOCUS_I(arg0, MAG_FOCUS_MODE) = arg1;
}

extern "C" void func_00140C68(MagScene *arg0)
{
    if (MAG_FOCUS_I(arg0, MAG_FOCUS_LERP_STR_MAX) > 0) {
        MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) = func_00140D40(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_STRENGTH));
    }
    if (MAG_FOCUS_I(arg0, MAG_FOCUS_LERP_FAR1_MAX) > 0) {
        MAG_FOCUS_F(arg0, MAG_FOCUS_FAR1) = func_00140D40(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_FAR1));
    }
    if (MAG_FOCUS_I(arg0, MAG_FOCUS_LERP_FAR2_MAX) > 0) {
        MAG_FOCUS_F(arg0, MAG_FOCUS_FAR2) = func_00140D40(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_FAR2));
    }
    if (MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) != 0) {
        func_0014186C(arg0);
    }
}

extern "C" float func_00140D40(MagScene *arg0, MagSceneFocusLerp *arg1)
{
    int count = arg1->m_unk08 + 1;
    int max = arg1->m_unk0C;
    float start = arg1->m_unk00;
    arg1->m_unk08 = count;
    float res = start + ((arg1->m_unk04 - start) * (float)count) / (float)max;
    if (count >= max) {
        arg1->m_unk0C = 0;
    }
    return res;
}

extern "C" void func_00140D94(MagScene *arg0, int arg1, float fparg0, float fparg1, int arg2)
{
    switch (arg1) {
    case 1:
        MAG_FOCUS_F(arg0, MAG_FOCUS_FAR1) = func_00140E60(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_FAR1),
                                                          (fparg0 < 0.0f) ? MAG_FOCUS_F(arg0, MAG_FOCUS_FAR1) : fparg0, fparg1, arg2);
        break;
    case 2:
        MAG_FOCUS_F(arg0, MAG_FOCUS_FAR2) = func_00140E60(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_FAR2),
                                                          (fparg0 < 0.0f) ? MAG_FOCUS_F(arg0, MAG_FOCUS_FAR2) : fparg0, fparg1, arg2);
        break;
    default:
        break;
    }
}

extern "C" float func_00140E60(MagScene *arg0, MagSceneFocusLerp *arg1, float fparg0, float fparg1, int arg2)
{
    if (arg2 == 0) {
        arg1->m_unk0C = 0;
        return fparg1;
    }
    arg1->m_unk0C = arg2;
    arg1->m_unk04 = fparg1;
    arg1->m_unk08 = 0;
    arg1->m_unk00 = fparg0;
    return fparg0;
}

extern "C" void func_00140E88(MagScene *arg0, int arg1, int arg2)
{
    if (MAG_FOCUS_I(arg0, MAG_FOCUS_TEX) != -1) {
        float temp = MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH);
        int flag = (arg2 & 1) ? 0 : 0x70;
        float f;
        MAG_FOCUS_F(arg0, MAG_FOCUS_ZBIAS) = 0.0f;
        if (temp <= 0.0f) {
            f = 0.01f;
        } else {
            f = temp;
        }
        MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) = f;
        if (MAG_FOCUS_I(arg0, MAG_FOCUS_MODE) & 2) {
            func_00140FDC(arg0, arg1, flag);
            func_00141184(arg0, arg1, flag, MAG_FOCUS_F(arg0, MAG_FOCUS_FAR2));
            func_00140FDC(arg0, arg1, flag);
            func_00141184(arg0, arg1, flag, MAG_FOCUS_F(arg0, MAG_FOCUS_FAR2));
        }
        if (MAG_FOCUS_I(arg0, MAG_FOCUS_MODE) & 1) {
            func_00140FDC(arg0, arg1, flag);
            func_00141184(arg0, arg1, flag, MAG_FOCUS_F(arg0, MAG_FOCUS_FAR1));
        }
        MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) = temp;
    }
}

extern "C" void func_00140FDC(MagScene *arg0, int arg1, int arg2)
{
    int temp_s2 = func_0021F7E0(arg1, MAG_FOCUS_F(arg0, MAG_FOCUS_ZBIAS) + 860.0f);
    MAG_FOCUS_F(arg0, MAG_FOCUS_ZBIAS) += 0.01f;
    void *p = func_00223298(temp_s2, 0.0f);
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
    p = func_00140990(p, 1, 0, 0, 0x2000, 0x1C00, 0, 0, 0x1000, 0x1000);
    p = func_0021B550(p, 0x4A, 0ULL);
    func_002232F0(temp_s2, p);
}

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", D_002EEB40);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", D_002EEB58);

// NON_MATCHING: 23/262 differ, 17 edits
#ifdef NON_MATCHING
#include "mw/i3dpacket.h"
extern "C" int func_00223558(int, Arg223558 *);
extern "C" void func_00223228(int, int);
extern "C" void *func_0021B5A0(void *, int);
extern "C" void *func_0021B260(int, int);
extern "C" void *func_0021B4F8(void *, void *);
extern "C" void *func_0021E5A0(void *, int, int);
extern "C" void *func_0021E488(void *, const float *);
extern "C" void func_00237360(float *, const float *, float);
extern "C" void func_002373D8(float *, const float *, const float *);
extern "C" void func_00237A40(float (*)[4], float (*)[4], const float *);
extern "C" void *func_0021E428(void *, float (*)[4]);
extern "C" void *func_0021E690(void *, const float *, const float *);
extern "C" void *func_0021E688(void *);
struct MagSceneFocusVec4 {
    float m_f[4];
} __attribute__((aligned(8)));
extern const MagSceneFocusVec4 D_002EEB90;
extern const MagSceneFocusVec4 D_002EEBA0;
extern "C" void func_00141184(MagScene *arg0, int arg1, int arg2, float fparg0)
{
    DogCamera *cam = arg0->getCamera();
    void *viewParam = &arg0->m_unk2AA10;
    int stage = func_0021F7E0(arg1, MAG_FOCUS_F(arg0, MAG_FOCUS_ZBIAS) + 860.0f);
    MAG_FOCUS_F(arg0, MAG_FOCUS_ZBIAS) += 0.01f;

    int view = func_00226C58(arg1, viewParam, cam->getViewMatrix());
    if (!view) {
        ror_assert(D_002EEB40, 0x1F0, "view");
    }
    func_00223260(stage, view);

    {
        MagSceneFocusLight light;
        memset(&light, 0, sizeof(light));
        light.m_ambient[0] = 1.0f;
        light.m_ambient[1] = 1.0f;
        light.m_ambient[2] = 1.0f;
        light.m_ambient[3] = 1.0f;
        int lstate = func_0021B148(arg1, &light);
        if (!lstate) {
            ror_assert(D_002EEB40, 0x1FF, "light");
        }
        func_00223240(stage, lstate);
    }

    int texId;
    int node;
    {
        Arg223558 q;
        register int t PS2_REG("$2") = MAG_FOCUS_I(arg0, MAG_FOCUS_TEX);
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

    void *p = func_00223298(stage, 1.0f);
    p = func_0021B550(p, 0x4C, (unsigned int)(arg2 | 0x80000));
    p = func_0021B550(p, 0x18, 0x720000007000ULL);
    p = func_0021B550(p, 0x3F, 0ULL);
    p = func_0021B550(p, 0x08, 5ULL);
    p = func_0021B550(p, 0x47, 0x5000DULL);
    p = func_0021B550(p, 0x42, 0x44ULL);
    p = func_0021B5A0(p, stage);
    p = func_0021B4F8(p, func_0021B260(node, 0));
    p = func_0021E5A0(p, stage, 1);

    MagSceneFocusVec4 uv = D_002EEB90;
    p = func_0021E488(p, uv.m_f);

    cam->transform();

    float pos[4];
    MagSceneFocusVec4 scale;
    MagSceneFocusVec4 col;
    float mat[4][4];
    float colTmp[4];
    // Pin matrix-copy and vector-init registers so the 8 doubleword copies stay
    // paired (ld/sd) in $v1/$v0 and scale/color loads match the game's schedule.
    register long long m1 PS2_REG("$3");
    register long long m0 PS2_REG("$2");
    m1 = ((const long long *)cam->m_mat)[0];
    ((long long *)mat)[0] = m1;
    float strength = MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH);
    register const long long *pScale PS2_REG("$2") = (const long long *)&D_002EEBA0;
    m1 = ((const long long *)cam->m_mat)[1];
    ((long long *)mat)[1] = m1;
    register long long sc1 PS2_REG("$7") = pScale[1];
    register long long sc0 PS2_REG("$6") = pScale[0];
    m0 = ((const long long *)cam->m_mat)[2];
    ((long long *)mat)[2] = m0;
    m0 = ((const long long *)cam->m_mat)[3];
    ((long long *)mat)[3] = m0;
    m0 = ((const long long *)cam->m_mat)[4];
    ((long long *)mat)[4] = m0;
    m0 = ((const long long *)cam->m_mat)[5];
    ((long long *)mat)[5] = m0;
    m0 = ((const long long *)cam->m_mat)[6];
    ((long long *)mat)[6] = m0;
    m0 = ((const long long *)cam->m_mat)[7];
    ((long long *)mat)[7] = m0;

    colTmp[3] = strength;
    colTmp[0] = 1.0f;
    colTmp[1] = 1.0f;
    colTmp[2] = 1.0f;
    m1 = ((const long long *)colTmp)[1];
    m0 = ((const long long *)colTmp)[0];
    ((long long *)&scale)[0] = sc0;
    ((long long *)&scale)[1] = sc1;
    ((long long *)&col)[0] = m0;
    ((long long *)&col)[1] = m1;

    func_00237360(pos, mat[2], fparg0);
    func_002373D8(pos, pos, mat[3]);
    pos[3] = 1.0f;

    scale.m_f[0] = ((((MagSceneFocusView *)&arg0->m_unk2AA10)->m_unk00[3] - ((MagSceneFocusView *)&arg0->m_unk2AA10)->m_unk00[2]) * fparg0) / ((MagSceneFocusView *)&arg0->m_unk2AA10)->m_unk00[0];
    scale.m_f[1] = ((((MagSceneFocusView *)&arg0->m_unk2AA10)->m_unk00[5] - ((MagSceneFocusView *)&arg0->m_unk2AA10)->m_unk00[4]) * fparg0) / ((MagSceneFocusView *)&arg0->m_unk2AA10)->m_unk00[0];

    func_00237A40(mat, mat, scale.m_f);
    p = func_0021E428(p, mat);
    p = func_0021E690(p, pos, col.m_f);
    p = func_0021E688(p);
    func_002232F0(stage, p);
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/magscenefocus", func_00141184);
#endif

extern "C" int func_0014159C(const char *arg0, const char *arg1)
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

extern "C" int func_00141634(const char *arg0, const char *arg1, char *arg2)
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

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", D_002EEB90);

INCLUDE_RODATA("asm/nonmatchings/mag/magscenefocus", D_002EEBA0);

extern "C" int func_00141770(const char *arg0)
{
    if (strcmp(arg0, "far1far2") == 0) {
        return 3;
    }
    if (strcmp(arg0, "far1") == 0) {
        return 1;
    }
    return (strcmp(arg0, "far2") == 0) ? 2 : 0;
}

extern "C" void func_001417E4(MagScene *arg0, int arg1, int arg2)
{
    if (arg1 != 0) {
        func_00140B20(arg0, 3);
        MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) = arg1;
        MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_SIZE) = arg2;
        MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_POS) = 0;
        MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_COUNT) = -1;
        MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_MAX) = -1;
    }
}

extern "C" void func_0014186C(MagScene *arg0)
{
    int n = MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_COUNT) + 1;
    int max = MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_MAX);
    MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_COUNT) = n;
    if (n >= max) {
        int len;
        char buf[0x80];
        goto next;
        do {
            strlwr(buf);
            if (!func_001419D8(arg0, buf)) {
                return;
            }
            MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_POS) += len;
        next:
            buf[0] = '\r';
            buf[1] = '\n';
            buf[2] = '\0';
            len = func_0014159C((const char *)(MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) + MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_POS)), buf);
            register int off PS2_REG("$5") = MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_POS); // pin $a1 so base+off stays in each branch
            if (len >= 0 && MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_SIZE) >= off + len) {
                memcpy(buf, (void *)(MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) + off), len);
                buf[len] = '\0';
                len += 2;
            } else {
                len = MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_SIZE) - off;
                memcpy(buf, (void *)(MAG_FOCUS_I(arg0, MAG_FOCUS_SCRIPT_BUF) + off), len);
                buf[len] = '\0';
            }
        } while (strlen(buf) != 0);
        func_00140B20(arg0, 0);
    }
}

extern "C" int func_001419D8(MagScene *arg0, char *arg1)
{
    char buf[0x80] = "";
    int num = func_00141634(arg1, " \t", buf);
    if (num < 2) {
        return 1;
    }

    int val = atoi(buf);
    if (MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_COUNT) < val) {
        MAG_FOCUS_I(arg0, MAG_FOCUS_WAIT_MAX) = val;
        return 0;
    }

    char *p = buf + strlen(buf) + 1;
    float f0, f1;
    if (strcmp(p, "start") == 0) {
        if (num < 3) {
            ror_assert(D_002EEB40, 0x389, "num>=(2+1)");
        }
        p += strlen(p) + 1;
        func_00140B20(arg0, func_00141770(p));
    } else if (strcmp(p, "term") == 0) {
        func_00140B20(arg0, 0);
        return 0;
    } else if (strcmp(p, "setalpha") == 0) {
        if (num < 5) {
            ror_assert(D_002EEB40, 0x395, "num>=(2+3)");
        }
        p += strlen(p) + 1;
        f0 = (float)func_00278288(p);
        p += strlen(p) + 1;
        f1 = (float)func_00278288(p);
        p += strlen(p) + 1;
        val = atoi(p);
        MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) = func_00140E60(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_STRENGTH),
                                                              (f0 < 0.0f) ? MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) : f0, f1, val);
    } else if (strcmp(p, "setdist") == 0) {
        if (num < 6) {
            ror_assert(D_002EEB40, 0x39D, "num>=(2+4)");
        }
        p += strlen(p) + 1;
        val = func_00141770(p);
        p += strlen(p) + 1;
        f0 = (float)func_00278288(p);
        p += strlen(p) + 1;
        f1 = (float)func_00278288(p);
        p += strlen(p) + 1;
        int frames = atoi(p);
        func_00140D94(arg0, val, f0, f1, frames);
    } else if (strcmp(p, "movealpha") == 0) {
        if (num < 4) {
            ror_assert(D_002EEB40, 0x3A6, "num>=(2+2)");
        }
        p += strlen(p) + 1;
        f0 = (float)func_00278288(p);
        p += strlen(p) + 1;
        int frames = atoi(p);
        MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH) = func_00140E60(arg0, MAG_FOCUS_LERP(arg0, MAG_FOCUS_LERP_STRENGTH),
                                                              MAG_FOCUS_F(arg0, MAG_FOCUS_STRENGTH), f0, frames);
    } else if (strcmp(p, "movedist") == 0) {
        if (num < 5) {
            ror_assert(D_002EEB40, 0x3AD, "num>=(2+3)");
        }
        p += strlen(p) + 1;
        val = func_00141770(p);
        p += strlen(p) + 1;
        f0 = (float)func_00278288(p);
        p += strlen(p) + 1;
        int frames = atoi(p);
        func_00140D94(arg0, val, -1.0f, f0, frames);
    } else {
        ror_assert(D_002EEB40, 0x3B5, "0");
    }
    return 1;
}
