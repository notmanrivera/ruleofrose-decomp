#include "include_asm.h"
#include "m2c.h"
#include "unk/EffWater1.h"
#include "mw/i3d.h"
#include "bed/bedmemory.h"
#include "dog/dogtexinfo.h"

extern "C" int func_0013FE64__8MagSceneii(int, int, int);
int effRand();                        // unk/Eff0.cpp
extern "C" void func_00176CC8(void *, void *);

struct Steam2Param {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    float pos[4];
    float unk20;
    char pad24[0x5C];
};

extern "C" {
extern char D_002F2E10[];
extern char D_002F2E28[];
extern char D_002F2E50[];
void ror_assert(const char *file, int line, const char *expr);
void func_00178C54(EffMuzzleFlash1 *arg0, EffMuzzleFlashLayer *arg1, short arg2, float fparg0);
void X_freeID__12DogLightPoolii(void *, int, int) asm("freeID__12DogLightPoolii");
}

struct MfLightPoint {
    float m_pos[4];
    float m_color[4];
};
class MfLightPool {
public:
    void *m_light[6];
    int m_num[6];
    MfLightPoint *getPoint(int n) {
        ((n >= 0 && n < m_num[2]) ? (void)0 : ror_assert(D_002F2E10, 0x83, D_002F2E28));
        ((m_light[2]) ? (void)0 : ror_assert(D_002F2E10, 0x83, D_002F2E50));
        return &((MfLightPoint *)m_light[2])[n];
    }
};

struct EffResEntry {
    int unk00;                          // +0x00
    signed char unk04;                  // +0x04
    char pad05[0x1F];                   // +0x05..+0x23
    int unk24;                          // +0x24
    void *unk28;                        // +0x28
    int unk2C;                          // +0x2C
    int unk30[8];                       // +0x30..+0x4F
    int unk50;                          // +0x50
    int unk54;                          // +0x54
    int unk58;                          // +0x58
};

struct DogTexInfoStub {
    int unk00;
    int unk04;
    int unk08;
};

struct EffTexWrap {
    char pad00[0x8];
    unsigned short unk08;
};

struct MfVec { int w[4]; } __attribute__((aligned(8)));
struct SteamV4 { float x; float y; int z; int w; } __attribute__((aligned(8)));

struct Stack8DD8 {
    EffMuzzleFlashLayer *unk00;
    int unk04;
    int unk08;
    int unk0C;
    float unk10;
    short unk14;
};

struct Stack8E68 {
    EffMuzzleFlashLayer *unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    short unk14;
};

extern "C" void *func_0016FFEC(void *, void *);
extern "C" int func_0021E488(int, void *);
extern "C" int func_0021E5A0(int, int, int);
extern "C" int func_0021B260(int, int);
extern "C" int func_0021B4F8(int, int);
extern "C" int func_0021B5A0(int, int);
extern "C" int func_0021B550(int, int, int);
extern "C" int func_0021E688(int);
extern "C" int func_00223290(int);
extern "C" void __4Eff0(Eff0 *);      // unk/Eff0.cpp
extern "C" float func_0016FF18(int, void *);
extern "C" int init__4Eff0P7Eff0Arg(Eff0 *, Eff0Arg *);
extern "C" void func_002378B0(void *, void *, void *);
extern "C" void func_0017A410(EffCloud1 *);
extern "C" void func_0016FD4C(void *, float);
extern "C" void func_00237A40(void *, void *, void *);
extern "C" int func_0021E428(int, void *);
extern "C" int func_0021E690(int, void *, void *);
struct SctCell;
extern "C" void func_0017B7CC(const float *, float *, const float *);
extern "C" void func_0017B918(const char *, float *, const float *);
extern "C" int func_0017BA54(const SctCell *, const float *, int);
extern "C" int func_0017BB50(EffWater3 *, int, EffWater3Entry *);
extern "C" void func_00237360(float *, float *, float);
extern "C" void func_002373D8(float *, float *, float *);
struct MfArg1;
extern "C" void func_00178EEC(EffMuzzleFlash1 *, MfArg1 *);
int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" int func_00178DD8(EffMuzzleFlash1 *, EffRenderParam *, int, int);
extern "C" int func_00178E68(EffMuzzleFlash1 *, EffRenderParam *, int, int);
extern MfVec D_002F2E70;
extern float D_002F2FB0;
extern int D_00298E08;
extern "C" char _vt$9EffWater1[];
extern "C" char _vt$10EffReload1[];
extern "C" char _vt$9EffWater3[];
extern BedMemory D_006E9800;
extern int D_00298E1C;
extern "C" void dtor_4Eff0(Eff0 *, int) asm("_$_4Eff0");

extern "C" void func_001787B0(int arg0, int arg1, int arg2)
{
    int *var_s1;
    int temp_s3;
    int var_s2;
    int temp_a1;
    EffResEntry *temp_s0;

    temp_a1 = arg0 + (arg1 * 0x60);
    temp_s0 = (EffResEntry *)(temp_a1 + 0xC94);
    if (temp_s0->unk00 == 0) {
        return;
    }
    if (arg2 == 0 && (temp_s0->unk24 & 1)) {
        return;
    }
    var_s1 = temp_s0->unk30;
    var_s2 = 0;
    temp_s3 = (*(int *)(arg0)) + 0x29520;
    temp_s0->unk50 = 0;
    temp_s0->unk54 = 0;
    if (temp_s0->unk58 > 0) {
        do {
            ((DogTexInfo *)temp_s3)->releaseTex(*var_s1++);
            var_s2++;
        } while (var_s2 < temp_s0->unk58);
    }
    temp_s0->unk58 = 0;
    if (temp_s0->unk28 != 0) {
        D_006E9800.free(temp_s0->unk28);
        temp_s0->unk28 = 0;
    }
    temp_s0->unk00 = 0;
    temp_s0->unk04 = 0;
    temp_s0->unk24 = 0;
    temp_s0->unk2C = 0;
}

extern "C" void func_00178894(int arg0, int arg1)
{
    int i;

    for (i = 0; i < 16; i++) {
        func_001787B0(arg0, i, arg1);
    }
}

extern "C" int init__15EffMuzzleFlash1P7Eff0Arg(EffMuzzleFlash1 *arg0, EffMuzzleFlash1Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    unsigned char rnd = (unsigned int)effRand() % 18U;
    *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
    arg0->m_flash.m_alpha = 0x7F00;
    arg0->m_pos.w = 1.0f;
    arg0->m_flash.m_size = 10.0f;
    arg0->m_flash.m_alphaVel = -0x3200;
    arg0->m_smoke.m_size = 40.0f;
    arg0->m_smoke.m_alpha = 0x6000;
    arg0->m_smoke.m_alphaVel = -0x700;
    *(int *)&arg0->m_flash.m_offsetY = 0;
    *(int *)&arg0->m_smoke.m_offsetY = 0;
    arg0->m_flash.m_angle = ((float)(rnd * 17) * 3.14159265f) / 180.0f;
    arg0->m_smoke.m_angle = ((float)(rnd * 20) * 3.14159265f) / 180.0f;
    int id = func_0013FE64__8MagSceneii(D_00298E08, 2, 3);
    arg0->m_lightId = id;
    MfLightPool *pool = (MfLightPool *)(D_00298E08 + 0x2050);
    MfLightPoint *pt = pool->getPoint(id);
    *(MfVec *)pt->m_pos = *(MfVec *)&arg0->m_pos;
    pt->m_color[0] = pt->m_color[1] = pt->m_color[2] = pt->m_color[3] = 0.0f;
    return 1;
}

extern "C" int liveExec__15EffMuzzleFlash1(EffMuzzleFlash1 *arg0)
{
    if (arg0->m_flash.m_alpha >= 0x100) {
        func_00178C54(arg0, &arg0->m_flash, -0x180, 20.0f);
        MfLightPool *pool = (MfLightPool *)(D_00298E08 + 0x2050);
        MfLightPoint *pt = pool->getPoint(arg0->m_lightId);
        float c = (float)arg0->m_flash.m_alpha * 150.0f * (1.0f / 32768.0f);
        pt->m_color[3] = 0.0f;
        pt->m_color[0] = pt->m_color[1] = pt->m_color[2] = c;
    } else {
        int id = arg0->m_lightId;
        if (id != -1) {
            X_freeID__12DogLightPoolii((void *)(D_00298E08 + 0x2050), 2, id);
            arg0->m_lightId = -1;
        }
    }
    if (arg0->m_smoke.m_alpha >= 0x100) {
        func_00178C54(arg0, &arg0->m_smoke, 0x40, 2.5f);
        arg0->m_smoke.m_offsetY -= 2.25f;
        arg0->m_smoke.m_angle += 0.026179936f;
    }
    if (arg0->m_smoke.m_alpha >= 0x100 || arg0->m_flash.m_alpha >= 0x100) {
        return 1;
    }
    return 0;
}

extern "C" void func_00178C54(EffMuzzleFlash1 *arg0, EffMuzzleFlashLayer *arg1, short arg2, float fparg0)
{
    int temp = (unsigned short)arg1->m_alphaVel;

    arg1->m_alpha = (short)((unsigned short)arg1->m_alpha + temp);
    arg1->m_alphaVel = (short)(arg2 + temp);
    arg1->m_size = arg1->m_size + fparg0;
}

extern "C" void renderMain__15EffMuzzleFlash1PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffMuzzleFlash1 *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    MfVec v;
    float f20;
    float f0;
    int x;
    int t;

    t = func_0021B5A0(arg3, arg1->m_unk08);
    int q = arg1->m_unk08;
    v = D_002F2E70;
    x = func_0021E488(func_0021E5A0(t, q, 1), &v);
    long long lo = ((long long *)&arg0->m_pos)[0];
    long long hi = ((long long *)&arg0->m_pos)[1];
    ((long long *)&v)[0] = lo;
    ((long long *)&v)[1] = hi;
    f20 = func_0016FF18(D_00298E08 + 0x2AB70, &v);
    ((float *)&v)[1] += arg0->m_smoke.m_offsetY;
    f0 = func_0016FF18(D_00298E08 + 0x2AB70, &v);
    if (f20 < f0) {
        x = func_00178DD8(arg0, arg1, arg2, x);
        x = func_00178E68(arg0, arg1, arg2, x);
    } else {
        x = func_00178E68(arg0, arg1, arg2, x);
        x = func_00178DD8(arg0, arg1, arg2, x);
    }
    func_0021E688(x);
}

extern "C" int func_00178DD8(EffMuzzleFlash1 *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    Stack8DD8 stack;

    if (arg0->m_smoke.m_alpha < 0x100) {
        return arg3;
    }
    stack.unk08 = arg2;
    stack.unk04 = (*(int *)&D_00298E08) + 0x2AB70;
    stack.unk0C = func_0021B550(arg3, 0x42, 0x44);
    stack.unk00 = &arg0->m_smoke;
    stack.unk10 = 1.0f;
    stack.unk14 = 1;
    func_00178EEC(arg0, (MfArg1 *)&stack);
    return stack.unk0C;
}

extern "C" int func_00178E68(EffMuzzleFlash1 *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    Stack8E68 stack;

    if (arg0->m_flash.m_alpha < 0x100) {
        return arg3;
    }
    stack.unk08 = arg2;
    stack.unk04 = (*(int *)&D_00298E08) + 0x2AB70;
    stack.unk0C = func_0021B550(arg3, 0x42, 0x48);
    stack.unk00 = &arg0->m_flash;
    stack.unk10 = 0;
    stack.unk14 = 0;
    func_00178EEC(arg0, (MfArg1 *)&stack);
    return stack.unk0C;
}

class MfCam {
public:
    EffMat4 m_mat;
    char pad40[0x54];
    virtual void vfunc0();
    virtual void transform();
};

struct MfArg1 {
    EffMuzzleFlashLayer *unk00;
    MfCam *unk04;
    int unk08;
    int unk0C;
    float unk10;
    short unk14;
};

extern "C" void func_00178EEC(EffMuzzleFlash1 *arg0, MfArg1 *arg1)
{
    EffMat4 mat;
    MfCam *cam = arg1->unk04;
    int ctx = arg1->unk0C;

    cam->transform();
    mat = cam->m_mat;

    EffMuzzleFlashLayer *p0 = arg1->unk00;
    EffVec4A8 scale = { p0->m_size, p0->m_size, 1.0f, 1.0f };
    EffVec4A8 color = { 1.0f, 1.0f, 1.0f, (float)p0->m_alpha * (1.0f / 32768.0f) };
    func_0016FD4C(&mat, p0->m_angle);
    func_00237A40(&mat, &mat, &scale);

    *(EffVec4A8 *)mat.m[3] = arg0->m_pos;
    mat.m[3][0] += mat.m[2][0] * arg1->unk10;
    mat.m[3][1] += mat.m[2][1] * arg1->unk10 + arg1->unk00->m_offsetY;
    mat.m[3][2] += mat.m[2][2] * arg1->unk10;

    arg1->unk0C = func_0021E690(
        func_0021E428(
            func_0021B4F8(ctx, func_0021B260(arg1->unk08, arg1->unk14)),
            &mat),
        mat.m[3],
        &color);
}

extern "C" void updateZDepth__15EffMuzzleFlash1(EffMuzzleFlash1 *arg0)
{
    arg0->m_zDepth = func_0016FF18(D_00298E08 + 0x2AB70, &arg0->m_pos);
}

extern "C" void func_001790E4(EffReload1 *);
struct EffReload1Ctor_1790E4 : EffReload1 {
    EffReload1Ctor_1790E4() asm("func_001790E4");
};

EffReload1Ctor_1790E4::EffReload1Ctor_1790E4()
{
    __4Eff0(this);
    m_vtbl = _vt$10EffReload1;
    m_buf = 0;
    m_nodeMap = 0;
}

EffReload1::~EffReload1()
{
    m_vtbl = _vt$10EffReload1;
    if (m_buf != 0) {
        D_006E9800.free(m_buf);
    }
    if (m_nodeMap != 0) {
        D_006E9800.free(m_nodeMap);
    }
    dtor_4Eff0(this, 0);
}

extern "C" int init__10EffReload1P7Eff0Arg(EffReload1 *arg0, EffReload1Arg *arg1)
{
    struct { float x, y, z; int w; } stack;
    int temp_a0;
    int n;
    int temp_s0;
    int temp_v0;
    EffMat4 *temp_s2;
    EffResEntry *res;
    char *temp_v0_2;
    DogTexInfoStub *texInfo;

    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    n = arg1->m_bulletCount;
    if (n > 6) {
        n = 6;
    }
    if (n <= 0) {
        arg0->m_model = 0;
        return 1;
    }
    temp_s2 = &arg0->m_mat;
    temp_a0 = ((EffResEntry *)arg1->m_parent)->unk30[0];
    texInfo = (DogTexInfoStub *)((*(int *)&D_00298E08) + 0x29520);
    arg0->m_model = temp_a0;
    res = (EffResEntry *)arg1->m_parent;
    arg0->m_motion = res->unk30[res->unk50 + n - 1];
    func_0021A5B0((tag_I3rRoot_s *)temp_a0, (const tag_I3dTexInfo_s *)texInfo->unk08, texInfo->unk04);
    arg0->m_nodeMap = func_0016FFEC((void *)arg0->m_model, (void *)arg0->m_motion);
    temp_v0 = func_0022B370((tag_I3rRoot_s *)arg0->m_model);
    temp_v0_2 = (char *)D_006E9800.alloc(temp_v0 * 0xB0, -1);
    temp_s0 = (int)(temp_v0_2 + (temp_v0 * 0x30));
    arg0->m_buf = temp_v0_2;
    arg0->m_posture = temp_s0;
    arg0->m_matrix = temp_s0 + (temp_v0 << 6);
    func_0021A700((tag_I3rRoot_s *)arg0->m_model, (void *)temp_s0);
    func_00237340((float (*)[4])temp_s2);
    float fx = arg1->m_rotX;
    float fy = arg1->m_rotY;
    float fz = arg1->m_rotZ;
    stack.y = fy;
    stack.x = fx;
    stack.z = fz;
    stack.w = 0;
    func_002378B0(temp_s2, temp_s2, &stack);
    arg0->m_mat.m[3][0] = arg1->m_posX;
    arg0->m_mat.m[3][1] = arg1->m_posY;
    arg0->m_mat.m[3][2] = arg1->m_posZ;
    arg0->m_frame = 0;
    return 1;
}

extern "C" int liveExec__10EffReload1(EffReload1 *arg0)
{
    int temp_v0;

    if (arg0->m_model != 0) {
        temp_v0 = arg0->m_frame + 1;
        arg0->m_frame = temp_v0;
        if (((float)temp_v0 / 60.0f) < func_0022E958((void *)arg0->m_motion)) {
            return 1;
        }
    }
    return 0;
}

extern "C" void renderPreMain__10EffReload1PQ24Eff011RENDERPARAM(EffReload1 *arg0, EffRenderParam *arg1)
{
    if (arg0->m_model != 0) {
        func_0022E960((void *)arg0->m_motion, (tag_I3mPosture_s *)arg0->m_buf, 0x111, (float)arg0->m_frame / 60.0f);
        func_0022F7A0((tag_I3mPosture_s *)arg0->m_buf, (void *)arg0->m_posture, (short *)arg0->m_nodeMap);
        func_0021A760((void *)arg0->m_model, (const void *)arg0->m_matrix, (const void *)arg0->m_posture);
        i3dCallLocked((void *)arg1->m_unk08, (void *)arg0->m_model, (void *)arg0->m_matrix, &arg0->m_mat, 0);
    }
}

extern "C" int init__9EffSteam1P7Eff0Arg(EffSteam1 *arg0, EffSteam1Arg *arg1)
{
    SteamV4 w;
    SteamV4 v;
    int temp_v0;
    int temp_v0_2;
    EffMat4 *temp_s2;

    temp_s2 = &arg0->m_mat;
    if (init__4Eff0P7Eff0Arg(arg0, arg1) != 0) {
        arg0->m_unk70 = arg1->m_unk24;
        arg0->m_unk74 = arg1->m_unk28;
        temp_v0 = arg1->m_minTime;
        arg0->m_minTime = temp_v0;
        int lo = (temp_v0 >= 0) ? temp_v0 : 0;
        temp_v0_2 = temp_v0 + arg1->m_addTime;
        arg0->m_minTime = lo;
        arg0->m_period = (temp_v0_2 >= 1) ? temp_v0_2 : 1;
        int rnd = effRand();
        float c2 = (float)arg0->m_period;
        v.z = 0;
        v.w = 0;
        *(long long *)&w.z = *(long long *)&v.z;
        arg0->m_timer24 = (int)((c2 * (float)rnd) / 255.0f);
        float fx = arg1->m_rotX;
        float fy = arg1->m_rotY;
        v.x = fx;
        v.y = fy;
        *(long long *)&w.x = *(long long *)&v.x;
        func_00237340((float (*)[4])temp_s2);
        func_002378B0(temp_s2, temp_s2, &w);
        *(m2c_block12 *)arg0->m_mat.m[3] = *(m2c_block12 *)&arg1->m_pos;
        *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
        return 1;
    }
    return 0;
}

// NON_MATCHING: 43/158 differ, 2 relocs differ (size 0x278, game 0x27C), 14 edits
#ifdef NON_MATCHING
#include "mag/magscene.h"
struct SteamV4yz { int x; float y; float z; int w; } __attribute__((aligned(8)));
struct EffSteam1Param : EffSteam1PrimArg { int m_pad[17]; };
extern "C" void func_00237900(float (*)[4], float (*)[4], const float *);

static inline float steamFadeAtLeast(float fade, float minimum)
{
    if (!(fade < minimum)) {
        minimum = fade;
    }
    return minimum;
}

extern "C" int EffSteam1__vfunc_05(EffSteam1 *arg0)
{
    if (arg0->m_flags & 4) {
        return 1;
    }
    int timer = (arg0->m_timer24 + 1) % arg0->m_period;
    arg0->m_timer24 = timer;
    if (timer < arg0->m_minTime) {
        if ((timer % 3) == 0) {
            int t = timer / 3;
            EffMat4 mat;
            SteamV4yz w;
            SteamV4yz v;
            EffSteam1Param param;

            v.x = 0;
            v.y = (((((float)effRand() * 30.0f) / 255.0f) - 15.0f) * 3.1415926f) / 180.0f;
            {
                int rndZ = effRand();
                v.w = 0;
                *(long long *)&w.x = *(long long *)&v.x;
                v.z = (((((float)rndZ * 360.0f) / 255.0f) - 180.0f) * 3.1415926f) / 180.0f;
                *(long long *)&w.z = *(long long *)&v.z;
            }
            func_00237340(mat.m);
            func_00237900(mat.m, mat.m, (const float *)&w);
            func_002377D0(mat.m, arg0->m_mat.m, mat.m);

            param.m_kind = 0x2A;
            param.m_posPtr = (EffVec4 *)arg0->m_mat.m[3];
            param.m_delay = 0;
            *(m2c_block12 *)&param.m_dirX = *(m2c_block12 *)mat.m[2];
            {
                float rnd = ((float)effRand() * 0.34999990463256836f) / 255.0f;
                param.m_scale = arg0->m_unk70;
                float fade = 1.0f - ((float)(t * t) * 0.0009999999310821295f);
                param.m_speed = arg0->m_unk74 * (rnd + 0.75f);
                *(m2c_block16 *)&param.m_color = *(m2c_block16 *)&arg0->m_color;
                param.m_fadeSpeed = fade;
                param.m_fadeSpeed = steamFadeAtLeast(fade, 0.5f);
            }
            func_00176CC8(((MagScene *)D_00298E08)->m_eff_man, &param);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffWater1", EffSteam1__vfunc_05);
#endif

extern "C" int init__13EffSteam1PrimP7Eff0Arg(EffSteam1Prim *arg0, EffSteam1PrimArg *arg1)
{
    float temp_f2;
    EffVec4 *temp_v1;

    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    arg0->m_scale = arg1->m_scale;
    temp_v1 = arg1->m_posPtr;
    *(m2c_block16 *)&arg0->m_pos = *(m2c_block16 *)temp_v1;
    arg0->m_pos.w = 1.0f;
    temp_f2 = arg1->m_speed * 15.0f;
    arg0->m_vel.x = arg1->m_dirX * temp_f2;
    arg0->m_vel.y = arg1->m_dirY * temp_f2;
    arg0->m_vel.z = arg1->m_dirZ * temp_f2;
    arg0->m_size = 20.0f;
    arg0->m_alpha = 0.3999999836087227f;
    arg0->m_alphaVel = 0.029999999795109034f;
    arg0->m_unk4C = 0;
    arg0->m_fadeSpeed = arg1->m_fadeSpeed;
    *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
    return 1;
}

extern "C" int liveExec__13EffSteam1Prim(EffSteam1Prim *arg0)
{
    float temp_f1;
    int var_v0;
    EffVec4 *temp_a0;
    EffVec3 *temp_s1;

    temp_s1 = &arg0->m_vel;
    var_v0 = 0;
    temp_f1 = arg0->m_alpha + arg0->m_alphaVel;
    arg0->m_alpha = temp_f1;
    if (!(temp_f1 <= 0.0f)) {
        if (temp_f1 >= 1.0f) {
            arg0->m_alpha = 1.0f;
            arg0->m_alphaVel = arg0->m_fadeSpeed * -0.06999999471008778f;
        }
        func_00237360((float *)temp_s1, (float *)temp_s1, 0.95f);
        temp_a0 = &arg0->m_pos;
        func_002373D8((float *)temp_a0, (float *)temp_a0, (float *)temp_s1);
        arg0->m_size = arg0->m_size + 4.5f;
        var_v0 = 1;
    }
    return var_v0;
}

// NON_MATCHING: 34/113 differ, 1 reloc differs, 30 edits
#ifdef NON_MATCHING
class SteamCam {
public:
    EffMat4 m_mat;
    char pad40[0x54];
    virtual void vfunc0();
    virtual void transform();
};

extern EffVec4A8 D_002F2EB0;
extern EffVec4A8 D_002F2EC0;

extern "C" int X_9998_func_0021B260(int, int) asm("func_0021B260");
extern "C" int X_9998_func_0021B4F8(int, int) asm("func_0021B4F8");
extern "C" int X_9998_func_0021B550(int, int, int) asm("func_0021B550");
extern "C" int X_9998_func_0021B5A0(int, int) asm("func_0021B5A0");
extern "C" int X_9998_func_0021E428(int, void *) asm("func_0021E428");
extern "C" int X_9998_func_0021E488(int, void *) asm("func_0021E488");
extern "C" int X_9998_func_0021E5A0(int, int, int) asm("func_0021E5A0");
extern "C" void X_9998_func_0021E688(int) asm("func_0021E688");
extern "C" int X_9998_func_0021E690(int, void *, void *) asm("func_0021E690");
extern "C" void X_9998_func_00237A40(void *, void *, void *) asm("func_00237A40");
void effApplyAmbient(float *);        // unk/Eff0.cpp

extern "C" void EffSteam1Prim__vfunc_08(EffSteam1Prim *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    EffVec4A8 v;
    EffMat4 mat;
    int s0 = X_9998_func_0021B5A0(X_9998_func_0021B550(arg3, 0x42, 0x44), arg1->m_unk08);
    s0 = X_9998_func_0021B4F8(s0, X_9998_func_0021B260(arg2, 0));
    int q = arg1->m_unk08;
    v = D_002F2EB0;
    int s3 = X_9998_func_0021E488(X_9998_func_0021E5A0(s0, q, 1), &v);
    SteamCam *cam = (SteamCam *)(D_00298E08 + 0x2AB70);
    cam->transform();
    mat = cam->m_mat;
    float alpha = arg0->m_color.w * arg0->m_alpha;
    EffVec4A8 color = {
        arg0->m_color.x,
        arg0->m_color.y,
        arg0->m_color.z,
        alpha
    };
    v = D_002F2EC0;
    v.x = v.y = arg0->m_size * arg0->m_scale;
    X_9998_func_00237A40(&mat, &mat, &v);
    effApplyAmbient(&color.x);
    X_9998_func_0021E688(X_9998_func_0021E690(X_9998_func_0021E428(s3, &mat), &arg0->m_pos, &color));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffWater1", EffSteam1Prim__vfunc_08);
#endif

extern "C" void updateZDepth__13EffSteam1Prim(EffSteam1Prim *arg0)
{
    arg0->m_zDepth = func_0016FF18(D_00298E08 + 0x2AB70, &arg0->m_pos);
}

extern "C" int init__9EffSteam2P7Eff0Arg(EffSteam2 *arg0, EffSteam2Arg *arg1)
{
    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }
    *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
    arg0->m_scale = arg1->m_scale;
    arg0->m_alpha = arg1->m_alpha;
    arg0->m_wait = (unsigned char)((effRand() * 0x96) / 255);
    return 1;
}

extern "C" int liveExec__9EffSteam2(EffSteam2 *arg0)
{
    Steam2Param param;
    float mat[16];
    if (arg0->m_wait == 0) {
        param.unk00 = 0x2C;
        param.unk08 = 0;
        func_00237340((float (*)[4])mat);
        mat[12] = (arg0->m_scale * (float)effRand()) / 510.0f;
        func_00237830((float (*)[4])mat, (float (*)[4])mat, (((float)effRand() * 6.2831853f) / 255.0f) - 3.14159265f);
        float x = arg0->m_pos.x + mat[12];
        float s = arg0->m_scale;
        float y = arg0->m_pos.y + mat[13] + (-s * 0.5f);
        float z = arg0->m_pos.z + mat[14];
        param.pos[3] = s;
        param.pos[0] = x;
        param.pos[2] = z;
        param.pos[1] = y;
        int rnd = effRand();
        param.unk20 = arg0->m_alpha * (1.0 - (float)rnd / 510.0f);
        func_00176CC8((void *)(D_00298E08 + 0x837E0), &param);
        arg0->m_wait = (effRand() * 0x1E) / 255 - 0x4C;
    } else {
        arg0->m_wait--;
    }
    return 1;
}

extern "C" int init__13EffSteam2PrimP7Eff0Arg(EffSteam2Prim *arg0, EffSteam2PrimArg *arg1)
{
    int var_v0;

    var_v0 = init__4Eff0P7Eff0Arg(arg0, arg1);
    if (var_v0 != 0) {
        *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
        var_v0 = 1;
        arg0->m_posW = 1.0f;
        arg0->m_alpha = arg1->m_alpha;
        arg0->m_scale = arg1->m_scale;
        arg0->m_age = 0;
    }
    return var_v0;
}

extern "C" int liveExec__13EffSteam2Prim(EffSteam2Prim *arg0)
{
    int temp_v1;

    temp_v1 = arg0->m_age + 1;
    arg0->m_age = temp_v1;
    if ((unsigned int)(temp_v1 & 0xFF) >= 0x96U) {
        return 0;
    }
    arg0->m_pos.y = arg0->m_pos.y + ((arg0->m_scale * -0.09999999590218067f) / 30.0f);
    return 1;
}

#include "mag/magscene.h"

struct EffSteamQuad {
    EffVec4A8 m_vertices[4];
};

struct EffSteamAlphaTable {
    float m_alpha[6];
};

extern const EffSteamQuad D_002F2ED0;
extern const EffSteamAlphaTable D_002F2F10;
extern const EffSteamQuad D_002F2F30;
extern const EffSteamQuad D_002F2F70;
extern "C" void func_0016AE00(EffVec3 *, float);
void effApplyAmbient(float *);
extern "C" void *func_0021DB18(void *, const EffMat4 *, int, const EffVec4A8 *,
                               const EffVec4A8 *, const EffVec4A8 *, const unsigned char *);

extern "C" void EffSteam2Prim__vfunc_08(EffSteam2Prim *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    EffMat4 mat;
    EffVec4A8 v;
    EffVec4A8 scale;
    EffSteamQuad colors;
    EffSteamAlphaTable alphaTable;
    EffSteamQuad positions;
    EffSteamQuad texCoords;

    int packet = func_0021B5A0(func_0021B550(arg3, 0x42, 0x44), arg1->m_unk08);
    packet = func_0021B4F8(packet, func_0021B260(arg2, 0));
    DogEntityEx *cam = &((MagScene *)D_00298E08)->m_soundTransform;
    cam->transform();
    *(long long *)&mat.m[0][0] = *(long long *)&cam->m_mat[0][0];
    *(long long *)&mat.m[0][2] = *(long long *)&cam->m_mat[0][2];
    *(long long *)&mat.m[1][0] = *(long long *)&cam->m_mat[1][0];
    *(long long *)&mat.m[1][2] = *(long long *)&cam->m_mat[1][2];
    *(long long *)&mat.m[2][0] = *(long long *)&cam->m_mat[2][0];
    *(long long *)&mat.m[2][2] = *(long long *)&cam->m_mat[2][2];
    *(long long *)&mat.m[3][0] = *(long long *)&cam->m_mat[3][0];
    register long long last PS2_REG("$2") = *(long long *)&cam->m_mat[3][2];
    *(long long *)&mat.m[3][2] = last;
    scale.y = scale.x = arg0->m_scale;
    scale.w = scale.z = 1.0f;
    register long long scaleHigh PS2_REG("$3") = *(long long *)&scale.z;
    register long long scaleLow PS2_REG("$2") = *(long long *)&scale.x;
    *(long long *)&v.z = scaleHigh;
    *(long long *)&v.x = scaleLow;
    func_0016FD4C(&mat, ((float)arg0->m_age + arg0->m_alpha * 100.0f) * 0.005235987f);
    func_00237A40(&mat, &mat, &v);

    *(EffVec4A8 *)mat.m[3] = *(EffVec4A8 *)&arg0->m_pos;
    colors = D_002F2ED0;
    func_0016AE00((EffVec3 *)&colors.m_vertices[0], arg0->m_zDepth);
    effApplyAmbient(&colors.m_vertices[0].x);
    register long long colorLow PS2_REG("$2") = *(long long *)&colors.m_vertices[0].x;
    register long long colorHigh PS2_REG("$3") = *(long long *)&colors.m_vertices[0].z;
    *(long long *)&colors.m_vertices[2].x = colorLow;
    *(long long *)&colors.m_vertices[3].z = colorHigh;
    *(long long *)&colors.m_vertices[2].z = colorHigh;
    *(long long *)&colors.m_vertices[1].x = colorLow;
    *(long long *)&colors.m_vertices[3].x = colorLow;
    *(long long *)&colors.m_vertices[1].z = colorHigh;
    alphaTable = D_002F2F10;
    register unsigned char age PS2_REG("$10") = arg0->m_age;
    register unsigned int fadeAge PS2_REG("$11") = age;
    float phase = (float)(int)(age % 20U) / 20.0f;
    unsigned char frame = age / 20U;
    register float alpha PS2_REG("$f2") = arg0->m_alpha;
    if (fadeAge < 15) {
        alpha = ((float)age / 15.0f) * alpha;
    } else {
        register int beforeFade PS2_REG("$2") = fadeAge < 136;
        if (!beforeFade) {
            alpha = ((float)(150 - age) / 15.0f) * alpha;
        }
    }
    for (int i = 0; i < 4; i++) {
        int frameIndex = (frame + i) % 5;
        float a = alphaTable.m_alpha[frameIndex];
        float b = alphaTable.m_alpha[frameIndex + 1];
        colors.m_vertices[i].w = (a + (b - a) * phase) * alpha;
    }
    positions = D_002F2F30;
    texCoords = D_002F2F70;
    func_0021DB18((void *)packet, &mat, 4, texCoords.m_vertices, colors.m_vertices,
                  positions.m_vertices, 0);
}

extern "C" void updateZDepth__13EffSteam2Prim(EffSteam2Prim *arg0)
{
    arg0->m_zDepth = func_0016FF18(D_00298E08 + 0x2AB70, &arg0->m_pos);
}

extern "C" int init__9EffCloud1P7Eff0Arg(EffCloud1 *arg0, EffCloud1Arg *arg1)
{
    float mat[16];
    int t;

    if (init__4Eff0P7Eff0Arg(arg0, arg1)) {
        *(m2c_block12 *)&arg0->m_origin = *(m2c_block12 *)&arg1->m_origin;
        *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
        arg0->m_radius = arg1->m_radius;
        func_00237340((float (*)[4])mat);
        float sc = arg1->m_speed;
        float rot = arg1->m_rotY;
        mat[10] = sc;
        func_00237830((float (*)[4])mat, (float (*)[4])mat, rot);
        *(m2c_block12 *)&arg0->m_vel = *(m2c_block12 *)(mat + 8);
        func_0017A410(arg0);
        arg0->m_posW = 1.0f;
        t = (int)(arg1->m_dist / arg1->m_speed) + 1;
        arg0->m_moveDur = t;
        int e = t + (t % 30);
        arg0->m_tick = t;
        arg0->m_zDepth = D_002F2FB0;
        arg0->m_totalDur = e;
        return 1;
    }
    return 0;
}

extern "C" void func_0017A410(EffCloud1 *arg0)
{
    float mat[16];

    func_00237340((float (*)[4])mat);
    mat[12] = (arg0->m_radius * (float)effRand()) / 510.0f;
    func_00237818((float (*)[4])mat, (float (*)[4])mat, (((float)effRand() * 6.283185124397278f) / 255.0f) - 3.141592562198639f);
    func_00237830((float (*)[4])mat, (float (*)[4])mat, (((float)effRand() * 6.283185124397278f) / 255.0f) - 3.141592562198639f);
    register float x PS2_REG("$f3") = arg0->m_origin.x;
    register float mx PS2_REG("$f0") = mat[12];
    register float my PS2_REG("$f4") = mat[13];
    register float mz PS2_REG("$f2") = mat[14];
    x += mx;
    register float y PS2_REG("$f1") = arg0->m_origin.y;
    register float z PS2_REG("$f0") = arg0->m_origin.z;
    y += my;
    z += mz;
    arg0->m_pos.x = x;
    arg0->m_pos.y = y;
    arg0->m_pos.z = z;
    arg0->m_seed = effRand();
}

extern "C" int liveExec__9EffCloud1(EffCloud1 *arg0)
{
    int temp_a1;
    int temp_v1;

    temp_v1 = arg0->m_unk0C;
    temp_a1 = arg0->m_tick + 1;
    arg0->m_tick = temp_a1;
    arg0->m_unk08 = temp_v1;
    switch (temp_v1) {
    case 0:
        if (temp_a1 < arg0->m_moveDur) {
            arg0->m_pos.x += arg0->m_vel.x;
            arg0->m_pos.y += arg0->m_vel.y;
            arg0->m_pos.z += arg0->m_vel.z;
        } else {
            arg0->m_unk0C = 0xA;
        }
        break;
    case 10:
        if (temp_a1 >= arg0->m_totalDur) {
            func_0017A410(arg0);
            arg0->m_tick = 0;
            arg0->m_unk0C = 0;
        }
        break;
    }
    return 1;
}

// NON_MATCHING: 6/187 differ, 6 edits
#ifdef NON_MATCHING
#include "mag/magscene.h"
struct EffCloudFog {
    unsigned char m_pad00[0x10];
    float m_near;
    unsigned char m_pad14[0x4];
    float m_far;
};

extern EffVec4A8 D_002F2EB0;
float effWrapAngle(float);     // unk/EffBreath2Prim.cpp

extern "C" int EffCloud1__vfunc_08(EffCloud1 *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    if (arg0->m_unk08 != 0) {
        return arg3;
    }
    EffVec4A8 color = *(EffVec4A8 *)&arg0->m_color;
    float dist = func_0016FF18((int)&((MagScene *)D_00298E08)->m_soundTransform, &arg0->m_pos);
    EffCloudFog *fog = (EffCloudFog *)(((MagScene *)D_00298E08)->m_unk2AA90 + 0x50);
    if (fog->m_far <= dist) {
        color.w = 0.0f;
    } else if (fog->m_near < dist) {
        float t = (dist - fog->m_near) / (fog->m_far - fog->m_near);
        color.w = (1.0f - t * t) * arg0->m_color.w;
    }
    if (color.w <= 0.0f) {
        return arg3;
    }
    EffVec4A8 v;
    EffMat4 mat;
    arg3 = func_0021B5A0(func_0021B550(arg3, 0x42, 0x44), arg1->m_unk08);
    arg3 = func_0021B4F8(arg3, func_0021B260(arg2, 0));
    int q = arg1->m_unk08;
    v = D_002F2EB0;
    arg3 = func_0021E488(func_0021E5A0(arg3, q, 1), &v);
    DogEntityEx *cam = &((MagScene *)D_00298E08)->m_soundTransform;
    cam->transform();
    mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale;
    scale.y = scale.x = arg0->m_radius;
    scale.w = scale.z = 1.0f;
    long long high = *(long long *)&scale.z;
    long long low = *(long long *)&scale.x;
    *(long long *)&v.z = high;
    *(long long *)&v.x = low;
    func_0016FD4C(&mat, effWrapAngle((float)(arg0->m_tick + arg0->m_seed) * 0.0034906578f));
    func_00237A40(&mat, &mat, &v);
    float alpha = color.w;
    if (arg0->m_moveDur - 60 < arg0->m_tick) {
        alpha *= (float)(arg0->m_moveDur - arg0->m_tick) / 60.0f;
    } else if (arg0->m_tick < 60) {
        alpha *= (float)arg0->m_tick / 60.0f;
    }
    color.w = alpha;
    return func_0021E688(func_0021E690(func_0021E428(arg3, &mat), &arg0->m_pos, &color));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffWater1", EffCloud1__vfunc_08);
#endif

extern "C" void updateZDepth__9EffCloud1(EffCloud1 *arg0)
{
    arg0->m_zDepth = func_0016FF18(D_00298E08 + 0x2AB70, &arg0->m_pos);
}

EffWater1::EffWater1()
{
    __4Eff0(this);
    m_modelBuf = 0;
    m_vtbl = _vt$9EffWater1;
}

EffWater1::~EffWater1()
{
    m_vtbl = _vt$9EffWater1;
    if (m_modelBuf != 0) {
        D_006E9800.free(m_modelBuf);
    }
    dtor_4Eff0(this, 0);
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E10);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E28);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E50);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E70);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E80);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2E98);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2EB0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2EC0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2ED0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2F10);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2F30);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2F70);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FB0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FB8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FC8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FD8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FE8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffWater1", D_002F2FF8);

#include "bed/bedpfh.h"
#include "utl/filereader.h"
#include "mag/magscene.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

struct EffWater1Arg : public Eff0Arg {
    EffVec3 m_pos;
    float m_rotY;
    float m_scale;
    float m_scrollU;
    float m_scrollV;
    EffVec4 m_color;
};

extern int D_00298E0C;
extern "C" int func_001BE768(const char *);

inline void *operator new(size_t, void *p) { return p; }

extern "C" int EffWater1__vfunc_02(EffWater1 *arg0, EffWater1Arg *arg1)
{
    if (init__4Eff0P7Eff0Arg(arg0, arg1) == 0) {
        return 0;
    }
    {
        FileReader reader;
        unsigned char reqStorage[sizeof(FileReadReq)] ALIGNED(16);
        BedPfh pfh;
        char path[0x40];
        DogTexInfo *texInfo = &((MagScene *)D_00298E08)->m_tex_info;
        sprintf(path, "data/eff/EFFWATER1.RPK");
        int packSize = func_001BE768(path);
        void *packBuf = D_006E9800.alloc(packSize, -1);
        memset(packBuf, 0, packSize);
        FileReadReq &req = *new (reqStorage) FileReadReq;
        req.m_name = path;
        req.m_size = packSize;
        req.m_unk08 = 1;
        req.m_unk20 = 1;
        req.m_unk14 = 0;
        req.m_offset = 0;
        req.m_buf = packBuf;
        req.m_unk04 = 0;
        reader.func_001BE524(&req, 0);
        pfh.setTop(packBuf);
        int fileSize = pfh.getFileSize(0);
        void *modelBuf = D_006E9800.alloc(fileSize, -1);
        arg0->m_modelBuf = modelBuf;
        memcpy(modelBuf, pfh.getFileTop(0), fileSize);
        func_0022B330((tag_I3rRoot_s *)arg0->m_modelBuf);
        texInfo->loadPack(&pfh, (tag_I3rRoot_s *)arg0->m_modelBuf, 1, 0);
        texInfo->func_0011756C((void *)D_00298E0C);
        func_0021A5B0((tag_I3rRoot_s *)arg0->m_modelBuf, texInfo->m_tex_info, texInfo->m_num_tex);
        D_006E9800.free(packBuf);
        *(m2c_block12 *)&arg0->m_pos = *(m2c_block12 *)&arg1->m_pos;
        arg0->m_pos.w = 1.0f;
        arg0->m_rotY = arg1->m_rotY;
        arg0->m_scale = arg1->m_scale;
        *(m2c_block16 *)&arg0->m_color = *(m2c_block16 *)&arg1->m_color;
        arg0->m_scrollU = arg1->m_scrollU;
        arg0->m_scrollV = arg1->m_scrollV;
        arg0->m_uvU = arg0->m_uvV = 0.0f;
        arg0->m_unk7C = 1.0f;
        arg0->m_unk78 = 1.0f;
        arg0->m_fade = 0;
    }
    return 1;
}

extern "C" int liveExec__9EffWater1(EffWater1 *arg0)
{
    void *s4;
    int n;
    int i;
    EffTexWrap **p;
    float f;

    s4 = (char *)arg0->m_modelBuf + 0x10;
    n = func_0022AEC0(s4);
    float d = arg0->m_scrollU / 30.0f;
    f = arg0->m_uvU + d;
    arg0->m_uvU = f;
    if (f >= 1.0f || f <= -1.0f) {
        arg0->m_uvU = f - (float)(int)f;
    }
    arg0->m_uvV += arg0->m_scrollV / 30.0f;
    f = arg0->m_uvV;
    if (f >= 1.0f || f <= -1.0f) {
        arg0->m_uvV = f - (float)(int)f;
    }
    i = 0;
    if (n > 0) {
        do {
            p = (EffTexWrap **)func_0022AED8(s4, i++);
            func_0021AB30(func_0022AAD0(p, 0), &arg0->m_uvU);
            (*p)->unk08 = (*p)->unk08 + 1;
        } while (i < n);
    }
    return 1;
}

extern "C" void liveActivateExec__9EffWater1(EffWater1 *arg0)
{
    int temp_a2;
    int temp_v0;
    int temp_v0_2;
    unsigned short temp_a1;

    temp_v0 = arg0->m_fade;
    temp_a1 = arg0->m_flags;
    temp_v0_2 = temp_v0 - 1;
    temp_a2 = temp_v0 + 1;
    if (temp_a1 & 4) {
        arg0->m_fade = temp_a2;
        if (temp_a2 >= 5) {
            arg0->m_flags = (unsigned short)(temp_a1 & 0xFFF7);
        }
    } else {
        arg0->m_fade = temp_v0_2;
        if (temp_v0_2 <= 0) {
            arg0->m_flags = (unsigned short)(temp_a1 & 0xFFF7);
        }
    }
}

// NON_MATCHING: 4/117 differ, 4 edits: the color's x and y loads take
// $f4/$f3 in the game and $f3/$f4 here (register allocation only).
#ifdef NON_MATCHING
struct WaterNodeParam {
    char unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    char unk24;
    char unk25;
    char pad26[0xA];
} __attribute__((aligned(8)));

struct WaterMat4 {
    EffVec4A8 row[4];
};

extern "C" void *X_AE04_memset(void *, int, int) asm("memset");
extern "C" int X_AE04_func_0022B0D0(void *) asm("func_0022B0D0");
extern "C" int X_AE04_func_0022B0E8(void *, int) asm("func_0022B0E8");
extern "C" int *X_AE04_func_0022AC08(int) asm("func_0022AC08");
extern "C" void X_AE04_func_00237A40(void *, void *, void *) asm("func_00237A40");

extern "C" void renderPreMain__9EffWater1PQ24Eff011RENDERPARAM(EffWater1 *arg0, EffRenderParam *arg1)
{
    if ((arg0->m_flags & 0xC) != 4) {
        WaterNodeParam dst;
        int i = 0;
        {
            WaterNodeParam tmp;
            X_AE04_memset(&tmp, 0, 0x10);
            float c0 = arg0->m_color.x;
            float c1 = arg0->m_color.y;
            float c2 = arg0->m_color.z;
            float c3 = arg0->m_color.w;
            tmp.unk10 = c0;
            tmp.unk14 = c1;
            tmp.unk18 = c2;
            tmp.unk1C = c3;
            tmp.unk20 = 1.0f;
            tmp.unk24 = 1;
            tmp.unk25 = 1;
            dst = tmp;
        }

        void *model = (char *)arg0->m_modelBuf + 0x10;
        int n = X_AE04_func_0022B0D0(model);
        for (; i < n; i++) {
            *X_AE04_func_0022AC08(X_AE04_func_0022B0E8(model, i)) = (int)&dst;
        }

        EffVec4A8 scale;
        {
            float s = arg0->m_scale;
            EffVec4A8 v = { s, s, s, 1.0f };
            scale = v;
        }
        if (arg0->m_flags & 8) {
            scale.x = scale.z = (scale.x * (float)arg0->m_fade) / 5.0f;
        }

        WaterMat4 mat;
        func_00237340((float (*)[4])&mat);
        func_00237830((float (*)[4])&mat, (float (*)[4])&mat, arg0->m_rotY);
        X_AE04_func_00237A40(&mat, &mat, &scale);
        mat.row[3] = arg0->m_pos;
        i3dCallLocked((void *)arg1->m_unk08, (void *)arg0->m_modelBuf, 0, &mat, 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffWater1", renderPreMain__9EffWater1PQ24Eff011RENDERPARAM);
#endif

extern "C" void func_0017AFD8(EffWater3 *);
struct EffWater3Ctor_17AFD8 : EffWater3 {
    EffWater3Ctor_17AFD8() asm("func_0017AFD8");
};

EffWater3Ctor_17AFD8::EffWater3Ctor_17AFD8()
{
    __4Eff0(this);
    m_vtbl = _vt$9EffWater3;
    m_entries = 0;
    m_count = 0;
}

EffWater3::~EffWater3()
{
    m_vtbl = _vt$9EffWater3;
    if (m_entries != 0) {
        D_006E9800.free(m_entries);
        m_entries = 0;
    }
    D_00298E1C--;
    dtor_4Eff0(this, 0);
}

// NON_MATCHING: 19/335 differ, 1 reloc differs, 16 edits
#ifdef NON_MATCHING
struct Water3Rect {
    float f[8];
} __attribute__((aligned(8)));

extern "C" void func_00143EEC(void *, float *, int);

extern "C" int EffWater3__vfunc_02(EffWater3 *arg0, EffWater3Arg *arg1)
{
    float bounds[4];
    Water3Rect rect;
    register float cellSize PS2_REG("$f4");

    if (!init__4Eff0P7Eff0Arg(arg0, arg1)) {
        return 0;
    }

    if (arg1->m_type == 0) {
        register float one PS2_REG("$f8") = 1.0f;
        register float rainAlpha PS2_REG("$f4") = 0.19999999f;
        register float size PS2_REG("$f0") = 100.0f;
        register float speed PS2_REG("$f1") = 30.0f;
        register float radius PS2_REG("$f2") = 60.0f;
        register float rippleAlpha PS2_REG("$f3") = 0.5f;
        register float rippleSize PS2_REG("$f5") = 15.0f;
        register float scale PS2_REG("$f6") = 1.5f;
        register float spread PS2_REG("$f7") = 1.75f;
        arg0->m_unk48 = rainAlpha;
        arg0->m_unk34 = size;
        arg0->m_speedY = speed;
        arg0->m_unk40 = radius;
        arg0->m_unk44 = rippleAlpha;
        arg0->m_unk50 = rippleSize;
        arg0->m_unk54 = scale;
        arg0->m_unk3C = one;
        arg0->m_unk58 = one;
        arg0->m_unk5C = spread;
        cellSize = 500.0f;
        arg0->m_unk4C = 0.0f;
    } else {
        register float one PS2_REG("$f0") = 1.0f;
        register float size PS2_REG("$f7") = 120.0f;
        register float rippleSize PS2_REG("$f4") = 15.0f;
        register float speed PS2_REG("$f1") = 60.0f;
        register float density PS2_REG("$f2") = 2.0f;
        register float rainAlpha PS2_REG("$f3") = 0.19999999f;
        register float scale PS2_REG("$f5") = 1.5f;
        register float spread PS2_REG("$f6") = 1.75f;
        arg0->m_unk50 = rippleSize;
        arg0->m_speedY = speed;
        arg0->m_unk3C = density;
        arg0->m_unk34 = size;
        arg0->m_unk40 = size;
        arg0->m_unk48 = rainAlpha;
        arg0->m_unk44 = one;
        arg0->m_unk54 = scale;
        arg0->m_unk4C = one;
        arg0->m_unk58 = one;
        arg0->m_unk5C = spread;
        cellSize = 200.0f;
    }

    if (arg1->m_pos0.x <= arg1->m_pos1.x) {
        bounds[0] = arg1->m_pos0.x;
        bounds[2] = arg1->m_pos1.x;
    } else {
        bounds[0] = arg1->m_pos1.x;
        bounds[2] = arg1->m_pos0.x;
    }

    if (arg1->m_pos0.z <= arg1->m_pos1.z) {
        bounds[1] = arg1->m_pos0.z;
        bounds[3] = arg1->m_pos1.z;
    } else {
        bounds[1] = arg1->m_pos1.z;
        bounds[3] = arg1->m_pos0.z;
    }

    if (arg1->m_pos0.y <= arg1->m_pos1.y) {
        arg0->m_minY = arg1->m_pos0.y;
        arg0->m_maxY = arg1->m_pos1.y;
    } else {
        arg0->m_minY = arg1->m_pos1.y;
        arg0->m_maxY = arg1->m_pos0.y;
    }

    register float twoCell PS2_REG("$f3") = 2.0f * cellSize;
    int nx = 1;
    float dx = bounds[2] - bounds[0];
    float dz = bounds[3] - bounds[1];
    if (!(dx < twoCell)) {
        nx = (int)(dx / cellSize);
    }
    int nz = 1;
    if (!(dz < twoCell)) {
        register float quotient PS2_REG("$f0") = dz / cellSize;
        nz = (int)quotient;
    }

    int count = nx * nz;
    arg0->m_count = count;
    register EffWater3Entry *allocated PS2_REG("$2") = (EffWater3Entry *)D_006E9800.alloc(count * sizeof(EffWater3Entry), -1);
    arg0->m_entries = allocated;
    EffWater3Entry *entries = allocated;

    for (int iz = 0; iz < nz; iz++) {
        for (int ix = 0; ix < nx; ix++) {
            entries->m_header.x = bounds[0] + (dx * (float)ix) / (float)nx;
            entries->m_header.y = bounds[1] + (dz * (float)iz) / (float)nz;
            entries->m_header.z = bounds[0] + (dx * (float)(ix + 1)) / (float)nx;
            entries->m_header.w = bounds[1] + (dz * (float)(iz + 1)) / (float)nz;
            EffVec4 *drop = entries->m_drops;
            for (int i = 0; i < 8; i++, drop++) {
                func_0017B7CC((const float *)arg0, (float *)drop, (const float *)entries);
                drop->y += (float)i * (arg0->m_maxY - arg0->m_minY) * 0.125f;
            }
            EffVec4 *ripple = entries->m_ripples;
            for (int i = 0; i < 4; i++, ripple++) {
                func_0017B918((const char *)arg0, (float *)ripple, (const float *)entries);
                ripple->y += (float)i * -3.0f * 0.25f;
            }
            entries++;
        }
    }

    if (D_00298E1C == 0) {
        Water3Rect *p = (Water3Rect *)(D_00298E08 + 0x2AB40);
        rect = *p;
        register float old0 PS2_REG("$f10") = rect.f[0];
        register float old1 PS2_REG("$f11") = rect.f[1];
        register float old2 PS2_REG("$f0") = rect.f[2];
        register float old4 PS2_REG("$f6") = rect.f[4];
        register float old5 PS2_REG("$f7") = rect.f[5];
        register float old6 PS2_REG("$f8") = rect.f[6];
        register float old7 PS2_REG("$f9") = rect.f[7];
        register float c0 PS2_REG("$f3");
        register float c2 PS2_REG("$f5");
        register float target4 PS2_REG("$f1");
        register float target5 PS2_REG("$f4");
        register float target6 PS2_REG("$f2");
        register float target7 PS2_REG("$f0");
        if (arg1->m_type == 0) {
            c0 = 0.149999995f;
            rect.f[3] = 0.0f;
            c2 = c0 - old2;
            target7 = 0.39999998f;
            target4 = 200.0f;
            target6 = 400.0f;
            target5 = rect.f[3];
            target7 -= old7;
        } else {
            c0 = 0.149999995f;
            rect.f[3] = 0.0f;
            c2 = c0 - old2;
            target7 = 0.5f;
            target4 = 600.0f;
            target5 = rect.f[3];
            target6 = 1500.0f;
            target7 -= old7;
        }
        rect.f[2] = c2;
        rect.f[7] = target7;
        rect.f[4] = target4 - old4;
        rect.f[5] = target5 - old5;
        rect.f[6] = target6 - old6;
        rect.f[1] = c0 - old1;
        rect.f[0] = c0 - old0;
        func_00143EEC((void *)D_00298E08, rect.f, 0);
    }
    D_00298E1C++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffWater1", EffWater3__vfunc_02);
#endif

extern "C" int liveExec__9EffWater3(EffWater3 *arg0)
{
    EffWater3Entry *var_s3;
    EffVec4 *var_s0;
    int var_s4;
    int var_s2;

    var_s4 = 0;
    var_s3 = arg0->m_entries;
    if (arg0->m_count > 0) {
        do {
            var_s0 = var_s3->m_drops;
            for (var_s2 = 7; var_s2 >= 0; var_s2--, var_s0++) {
                var_s0->y += arg0->m_speedY;
                if (arg0->m_maxY < var_s0->y) {
                    func_0017B7CC((const float *)arg0, (float *)var_s0, (const float *)var_s3);
                }
            }
            var_s0 = var_s3->m_ripples;
            for (var_s2 = 3; var_s2 >= 0; var_s2--, var_s0++) {
                var_s0->y += -0.5f;
                if (var_s0->y < -3.0f) {
                    func_0017B918((const char *)arg0, (float *)var_s0, (const float *)var_s3);
                }
            }
            var_s4 += 1;
            var_s3 += 1;
        } while (var_s4 < arg0->m_count);
    }
    return 1;
}

extern "C" int renderMain__9EffWater3PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffWater3 *arg0, EffRenderParam *arg1, int arg2, int arg3)
{
    int temp_s1;
    int var_s2;
    int var_s4;
    EffWater3Entry *var_s0;

    var_s4 = 0;
    var_s2 = func_0021B5A0(func_0021B550(arg3, 0x42, 0x44), arg1->m_unk08);
    var_s2 = func_0021E5A0(func_0021B4F8(var_s2, func_0021B260(arg2, 0)), arg1->m_unk08, 1);
    temp_s1 = func_00223290(arg1->m_unk08);
    var_s0 = arg0->m_entries;
    if (arg0->m_count > 0) {
        do {
            if (func_0017BA54((const SctCell *)arg0, (const float *)var_s0, temp_s1) != 0) {
                var_s2 = func_0017BB50(arg0, var_s2, var_s0);
            }
            var_s0 += 1;
            var_s4 += 1;
        } while (var_s4 < arg0->m_count);
    }
    return func_0021E688(var_s2);
}
