extern "C" const char D_002F2720[];
class DogActor;
struct EffMan;
#include "include_asm.h"
#include "unk/EffLight2.h"
#include "mw/i3dmath.h"
#include "bed/bedmemory.h"
#include "dog/doglightpool.h"
#include "bed/bedpfh.h"
#include "sdk/string.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
// mag/magscene.h's inline asserts name this file's D_002F2720; the code
// before the EffMan part below still asserts with __FILE__.
#undef ASSERT_FILE
#define ASSERT_FILE D_002F2720
#include "mag/magscene.h"
#undef ASSERT_FILE
#define ASSERT_FILE __FILE__

struct EffRetSub {
    unsigned char m_pad0[8];
    unsigned short m_count;
};

extern "C" const char D_002F2700[];
extern "C" const char D_002F2710[];
extern "C" const char D_002F2730[];
extern "C" const char D_002F28D0[];
extern "C" const char D_002F28E8[];
extern "C" const char D_002F2910[];
extern "C" const char D_002F2930[];
extern "C" const char D_002F2958[];
extern "C" const char D_002F2978[];
extern "C" const char D_002F29A0[];
extern "C" const char D_002F29C0[];
extern "C" const char D_002F29E0[];
extern "C" void ror_assert(const char *file, int line, const char *expr);

// DogLightPool::getAmbient, with the assert strings this file's .rodata
// already holds (line 0x81 is getAmbient's line in dog/doglightpool.h).
static inline DogLightAmbient *getAmbient(DogLightPool *pool, int n)
{
    if (!(n >= 0 && n < pool->m_num[0])) ror_assert(D_002F28D0, 0x81, D_002F28E8);
    if (!pool->m_light[0]) ror_assert(D_002F28D0, 0x81, D_002F2910);
    return &((DogLightAmbient *)pool->m_light[0])[n];
}

static inline DogLightDirect *getDirect(DogLightPool *pool, int n)
{
    if (!(n >= 0 && n < pool->m_num[1])) ror_assert(D_002F28D0, 0x82, D_002F2930);
    if (!pool->m_light[1]) ror_assert(D_002F28D0, 0x82, D_002F2958);
    return &((DogLightDirect *)pool->m_light[1])[n];
}

static inline DogLightPoint *getPoint(DogLightPool *pool, int n)
{
    if (!(n >= 0 && n < pool->m_num[2])) ror_assert(D_002F28D0, 0x83, D_002F2978);
    if (!pool->m_light[2]) ror_assert(D_002F28D0, 0x83, D_002F29A0);
    return &((DogLightPoint *)pool->m_light[2])[n];
}

static inline DogLightSpot *getSpot(DogLightPool *pool, int n)
{
    if (!(n >= 0 && n < pool->m_num[3])) ror_assert(D_002F28D0, 0x84, D_002F29C0);
    if (!pool->m_light[3]) ror_assert(D_002F28D0, 0x84, D_002F29E0);
    return &((DogLightSpot *)pool->m_light[3])[n];
}

static inline void copyLights(EffLight3 *self, DogLightPool *pool, int group)
{
    if (group == 1) {
        for (int i = 0; self->m_entries[group][i][0] != -1; i++) {
            *getDirect(pool, self->m_entries[group][i][1]) = *getDirect(pool, self->m_entries[group][i][0]);
        }
    } else if (group == 2) {
        for (int i = 0; self->m_entries[group][i][0] != -1; i++) {
            *getPoint(pool, self->m_entries[group][i][1]) = *getPoint(pool, self->m_entries[group][i][0]);
        }
    } else if (group == 3) {
        for (int i = 0; self->m_entries[group][i][0] != -1; i++) {
            *getSpot(pool, self->m_entries[group][i][1]) = *getSpot(pool, self->m_entries[group][i][0]);
        }
    }
}

extern "C" void __4Eff0(Eff0 *);      // unk/Eff0.cpp
extern "C" void X__$_4Eff0(void *, int) asm("_$_4Eff0");
extern "C" void X___builtin_delete(void *) asm("__builtin_delete");
extern "C" void X_freeID__12DogLightPoolii(void *, int, int) asm("freeID__12DogLightPoolii");
extern "C" int X_I3rRoot__CheckIdString(int) asm("I3rRoot__CheckIdString");
float effVecLength3(const float *);   // unk/EffBreath2Prim.cpp
extern "C" int func_001702E4(EffFoot1CheckArg *);
extern "C" void func_001703C0(EffFoot1CheckArg *);
extern "C" void func_001730D4(EffFoot1 *, void *);
extern "C" int func_00173380(EffFoot1Prim *);
extern "C" unsigned long long *func_001733CC(EffFoot1Prim *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" int func_00173610();
extern "C" unsigned long long *func_00173618(EffFoot1Prim *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" int func_00173620();
extern "C" unsigned long long *func_00173628(EffFoot1Prim *, EffRenderParam *, I3dRenderNode *, unsigned long long *);
extern "C" void func_00173840(void *, DogActor *, EffFoot2State *);
extern "C" float func_0010DA4C__8DogActor(DogActor *);
extern "C" int func_0010BCC8__8DogActoriff(DogActor *, int, float, float);
extern "C" void func_00173948(void *, DogActor *, const char *, EffFoot2State *);
extern "C" void func_00174C4C(EffGeneric1 *, float *, float, float);
extern "C" float func_00174D14(EffGeneric1 *, EffGenericTrack *);
extern "C" void func_00176430(EffLight3 *, int);
extern "C" void func_0017653C(char *);
int effRand();                        // unk/Eff0.cpp
extern "C" int func_00176CC8(EffMan *, Eff0Arg *);
extern "C" int func_0022AAB8(EffRetSub **);
extern "C" void *func_0022B0E8(char *, int);
extern "C" void **func_0022AC08(void *);
extern "C" int X_func_0022AAD0(EffRetSub **, int) asm("func_0022AAD0");
extern "C" void X_func_0021AB30(int, EffVec4 *) asm("func_0021AB30");
extern "C" float X_modff(float, float *) asm("modff");
extern "C" void X_render__4Eff0PQ24Eff011RENDERPARAM(...) asm("render__4Eff0PQ24Eff011RENDERPARAM");
extern "C" void func_0016FDA0(void *, void *);
void effApplyAmbient(float *);        // unk/Eff0.cpp
extern "C" float func_0026CB30(float, float);
extern const EffVec4A8 D_002F2760;
extern const EffVec4A8 D_002F2770;
extern "C" const EffVec4A8 D_002F27E0;
extern const EffVec4A8 D_002F28C0;
extern const EffVec4A8 D_002F2A60;
extern const EffVec4A8 D_002F2A70;

extern BedMemory D_006E9800;
extern EffFoot2State D_00828618;
extern EffFoot2State D_00828648;
extern int _vt$11EffGeneric1;
extern int _vt$9EffLight3;

struct EffEntityView {
    char m_pad0[0x94];
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual int isInactive();
};

struct EffActorView : public EffEntityView {
    char m_pad98[0x84];
    int m_i3r_root;
    int hasRoot() {
        if (m_i3r_root != 0 && X_I3rRoot__CheckIdString(m_i3r_root) != 0) {
            ror_assert(D_002F2720, 0xF8, D_002F2730);
        }
        return m_i3r_root != 0;
    }
};

struct EffPcHolder {
    char m_pad[20];
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10();
    virtual EffActorView *getActor();
};

struct EffSceneView {
    char m_pad0[0x2920];
    char m_actors[128][0x4D0];
    char m_pad29120[0x5C294];
    int m_curdog;
    EffActorView *getCurDog() {
        if (m_curdog < 0) {
            ror_assert(D_002F2700, 0x2C4, D_002F2710);
        }
        return (EffActorView *)m_actors[m_curdog];
    }
};

class EffCamView {
public:
    EffMat4 m_mat;
    char m_pad40[0x54];
    virtual void vfunc0();
    virtual void transform();
};

class Eff0Render {
public:
    unsigned short m_flags;             // +0x00
    char m_pad02[0x1A];
    int m_unk1C;                        // +0x1C
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(EffRenderParam *);
};

class EffLight2Render : public Eff0Render {
public:
    char m_pad24[0x0C];
    EffVec4A8 m_pos;                    // +0x30
    char m_pad40[0x28];
    float m_unk68;                      // +0x68
    float m_dist;                       // +0x6C
};

extern "C" int init__8EffFoot1P7Eff0Arg(EffFoot1 *self, EffFoot1Arg *arg1)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)arg1) == 0) {
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        if (arg1->m_p0[i] <= arg1->m_p1[i]) {
            self->m_center[i] = arg1->m_p0[i];
            self->m_size[i] = arg1->m_p1[i];
        } else {
            self->m_center[i] = arg1->m_p1[i];
            self->m_size[i] = arg1->m_p0[i];
        }
        self->m_size[i] -= self->m_center[i];
        self->m_center[i] += self->m_size[i] * 0.5f;
    }
    self->m_unk3C = arg1->m_unk28;
    self->m_unk40 = arg1->m_unk2C;
    self->m_unk44 = arg1->m_unk30;
    self->m_unk48 = arg1->m_unk34;
    return 1;
}

extern "C" int liveExec__8EffFoot1(EffFoot1 *self)
{
    EffPcHolder *pc = (EffPcHolder *)(&D_00298E08->m_pc);
    EffActorView *pcActor = pc->getActor();
    EffActorView *dog = ((EffSceneView *)D_00298E08)->getCurDog();
    if (pcActor != 0) {
        if (pcActor->hasRoot() && pcActor->isInactive() == 0) {
            func_001730D4(self, pcActor);
        }
    }
    if (dog->hasRoot() && dog->isInactive() == 0) {
        func_001730D4(self, dog);
    }
    return 1;
}

extern "C" void func_001730D4(EffFoot1 *self, void *actor)
{
    EffFoot1CheckArg chk;
    chk.m_actor = actor;
    chk.m_cx = self->m_center[0];
    chk.m_cy = self->m_center[1];
    chk.m_cz = self->m_center[2];
    chk.m_r1 = self->m_size[0];
    chk.m_hy = self->m_size[1];
    chk.m_unk1C = self->m_size[2];
    chk.m_r2 = 100.0f;
    chk.m_flags = 0;
    if (func_001702E4(&chk) != 0) {
        EffFoot1SpawnParam param;
        param.m_kind = 0x1E;
        param.m_unk1C = self->m_unk3C;
        param.m_unk20 = self->m_unk40;
        param.m_unk24 = self->m_unk44;
        param.m_unk28 = self->m_unk48;
        param.m_unk08 = 0;
        func_001703C0(&chk);
        for (int i = 0; i < 4; i++) {
            if (chk.m_flags & (1 << i)) {
                param.m_pos[0] = chk.m_pts[i][0];
                param.m_pos[1] = chk.m_pts[i][1];
                param.m_pos[2] = chk.m_pts[i][2];
                func_00176CC8((EffMan *)(D_00298E08->m_eff_man), (Eff0Arg *)&param);
            }
        }
    }
}

extern "C" int init__12EffFoot1PrimP7Eff0Arg(EffFoot1Prim *self, EffFoot1PrimArg *arg1)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)arg1) == 0) {
        return 0;
    }
    self->m_pos.x = arg1->m_x;
    self->m_pos.y = arg1->m_y;
    self->m_pos.z = arg1->m_z;
    self->m_pos.w = 1.0f;
    self->m_unk40 = arg1->m_unk1C;
    self->m_mode = arg1->m_unk20;
    self->m_unk4C = arg1->m_unk24;
    self->m_unk50 = arg1->m_unk28;
    self->m_frame = 0;
    return 1;
}

extern "C" int liveExec__12EffFoot1Prim(EffFoot1Prim *self)
{
    switch (self->m_mode) {
    case 0:
        return func_00173380(self);
    case 1:
        return func_00173610();
    case 2:
        return func_00173620();
    }
    return 0;
}

extern "C" unsigned long long *renderMain__12EffFoot1PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffFoot1Prim *self, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    switch (self->m_mode) {
    case 0:
        return func_001733CC(self, arg1, arg2, arg3);
    case 1:
        return func_00173618(self, arg1, arg2, arg3);
    case 2:
        return func_00173628(self, arg1, arg2, arg3);
    }
    return arg3;
}

extern "C" void updateZDepth__12EffFoot1Prim(EffFoot1Prim *self)
{
    self->m_zDepth = func_0016FF18(&D_00298E08->m_soundTransform, &self->m_pos);
}

extern "C" int func_00173380(EffFoot1Prim *self)
{
    int ret = 1;
    int frame = self->m_frame + 1;
    self->m_frame = frame;
    if (!((((float)frame * -0.049999997951090336f) + 1.0f) > 0.0f)) {
        ret = 0;
    }
    return ret;
}

// NON_MATCHING: 35/145 differ, 1 reloc differs, 23 edits
#ifdef NON_MATCHING
#define ASSERT_FILE D_002F2720
#include "mag/magscene.h"
#undef ASSERT_FILE

extern "C" unsigned long long *func_001733CC(EffFoot1Prim *self, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    EffVec4A8 v;
    EffMat4 mat;
    EffVec4A8 scale;
    unsigned long long *s0 = func_0021B5A0(func_0021B550(arg3, 0x42, 0x44), (const I3dRenderStage *)arg1->m_unk08);
    s0 = func_0021B4F8(s0, func_0021B260(arg2, self->m_unk40));
    int q = arg1->m_unk08;
    v = D_002F2760;
    unsigned long long *s4 = func_0021E488(func_0021E5A0(s0, (I3dRenderStage *)q, 1), &v.x);
    float f = (float)self->m_frame;
    DogEntityEx *cam = &((MagScene *)D_00298E08)->m_soundTransform;
    cam->transform();
    EffVec4A8 color;
    EffVec4A8 colorTemp;
    register long long pair PS2_REG("$2") = *(long long *)&cam->m_mat[0][0];
    register const EffVec4A8 *scaleSource PS2_REG("$3") = &D_002F2770;
    register float fade PS2_REG("$f1") = -0.05f;
    *(long long *)&mat.m[0][0] = pair;
    fade = f * fade;
    register float one PS2_REG("$f3") = 1.0f;
    pair = *(long long *)&cam->m_mat[0][2];
    register float alpha PS2_REG("$f0") = self->m_unk50;
    *(long long *)&mat.m[0][2] = pair;
    fade += one;
    register float half PS2_REG("$f2") = 0.5f;
    pair = *(long long *)&cam->m_mat[1][0];
    register long long scaleHigh PS2_REG("$9") = *(const long long *)&scaleSource->z;
    register long long scaleLow PS2_REG("$8") = *(const long long *)&scaleSource->x;
    *(long long *)&mat.m[1][0] = pair;
    fade *= alpha;
    register float fifteen PS2_REG("$f0") = 15.0f;
    pair = *(long long *)&cam->m_mat[1][2];
    register long long posHigh PS2_REG("$7") = *(long long *)&self->m_pos.z;
    f += fifteen;
    register long long posLow PS2_REG("$3") = *(long long *)&self->m_pos.x;
    *(long long *)&mat.m[1][2] = pair;
    register float distance PS2_REG("$f12") = 20.0f;
    pair = *(long long *)&cam->m_mat[2][0];
    *(long long *)&mat.m[2][0] = pair;
    pair = *(long long *)&cam->m_mat[2][2];
    *(long long *)&mat.m[2][2] = pair;
    pair = *(long long *)&cam->m_mat[3][0];
    *(long long *)&mat.m[3][0] = pair;
    pair = *(long long *)&cam->m_mat[3][2];
    colorTemp.w = fade;
    colorTemp.x = one;
    colorTemp.y = one;
    colorTemp.z = one;
    *(long long *)&v.x = posLow;
    *(long long *)&mat.m[3][2] = pair;
    register long long colorHigh PS2_REG("$3") = *(long long *)&colorTemp.z;
    register long long colorLow PS2_REG("$2") = *(long long *)&colorTemp.x;
    *(long long *)&color.z = colorHigh;
    *(long long *)&color.x = colorLow;
    *(long long *)&v.z = posHigh;
    *(long long *)&scale.x = scaleLow;
    *(long long *)&scale.z = scaleHigh;
    register float vY PS2_REG("$f0") = v.y;
    register float sizeFactor PS2_REG("$f1") = self->m_unk4C;
    register float size PS2_REG("$f20") = f * sizeFactor;
    half = size * half;
    scale.y = size;
    scale.x = size;
    v.y = vY - half;
    func_0016FF78(&v.x, &v.x, mat.m[3], distance);
    func_00237A40(mat.m, mat.m, &scale.x);
    *(EffVec4A8 *)mat.m[3] = v;
    effApplyAmbient(&color.x);
    return func_0021E688(func_0021E690(func_0021E428(s4, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", func_001733CC);
#endif

extern "C" int func_00173610()
{
    return 0;
}

extern "C" unsigned long long *func_00173618(EffFoot1Prim *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
    return arg3;
}

extern "C" int func_00173620()
{
    return 0;
}

extern "C" unsigned long long *func_00173628(EffFoot1Prim *arg0, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
    return arg3;
}

extern "C" int init__8EffFoot2P7Eff0Arg(void *self, void *arg1)
{
    if (init__4Eff0P7Eff0Arg((Eff0 *)self, (Eff0Arg *)arg1) == 0) {
        return 0;
    }
    D_00828648.m_unk00 = 0;
    D_00828648.m_unk04 = 0;
    D_00828648.m_unk08 = 10.0f;
    D_00828618.m_unk00 = 0x10;
    D_00828618.m_unk04 = 0;
    D_00828618.m_unk08 = 10.0f;
    return 1;
}

extern "C" int liveExec__8EffFoot2(void *self)
{
    if (D_00828648.m_unk04 > 0) {
        EffPcHolder *pc = (EffPcHolder *)(&D_00298E08->m_pc);
        EffActorView *a = pc->getActor();
        if (a != 0) {
            if (a->hasRoot() && a->isInactive() == 0) {
                func_00173840(self, (DogActor *)a, &D_00828648);
            }
        }
    }
    if (D_00828618.m_unk04 > 0) {
        EffActorView *dog = ((EffSceneView *)D_00298E08)->getCurDog();
        if (dog->hasRoot() && dog->isInactive() == 0) {
            func_00173840(self, (DogActor *)dog, &D_00828618);
        }
    }
    return 1;
}

// D_002F2698..D_002F26E8: the end of unk/EffFire1's .rodata now (config/splits_manual.tsv)

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2700);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2710);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2720);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2730);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2760);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2770);

extern "C" void func_00173840(void *self, DogActor *actor, EffFoot2State *state)
{
    float f = func_0010DA4C__8DogActor(actor);
    if (f >= 0.0f) {
        int bits = func_0010BCC8__8DogActoriff(actor, -1, f, f + 1.0f);
        if (bits & 0x10000000) {
            func_00173948(self, actor, "Bip01 L Toe0", state);
        }
        if (bits & 0x20000000) {
            func_00173948(self, actor, "Bip01 R Toe0", state);
        }
        if (bits & 0x04000000) {
            func_00173948(self, actor, "Bip01 L Finger0", state);
        }
        if (bits & 0x08000000) {
            func_00173948(self, actor, "Bip01 R Finger0", state);
        }
    }
}

#define ASSERT_FILE D_002F2720
#include "unk/EffMan.h"
#include "sdk/stdio.h"
#undef ASSERT_FILE
extern "C" void func_00173948(void *, DogActor *actor, const char *name, EffFoot2State *state)
{
    EffVec3 pos;
    pos.x = actor->m_pos.m_x;
    pos.y = actor->m_pos.m_y;
    pos.z = actor->m_pos.m_z;
    DogVector vec(0.0f, 0.0f, 0.0f, 1.0f);
    actor->vfunc18(vec, actor->getNodeIndexByName(name));
    EffFoot2PrimArg param;
    param.m_kind = 0x20;
    param.m_unk10 = state->m_unk00;
    param.m_pos.x = vec.m_x;
    param.m_pos.y = pos.y;
    param.m_pos.z = vec.m_z;
    param.m_unk20 = actor->m_rot.m_y;
    param.m_unk24 = state->m_unk08;
    param.m_delay = 0;
    func_00176CC8((EffMan *)D_00298E08->m_eff_man, &param);
    --state->m_unk04;
}

extern "C" int init__12EffFoot2PrimP7Eff0Arg(EffFoot2Prim *self, EffFoot2PrimArg *arg1)
{
    if (init__4Eff0P7Eff0Arg(self, arg1) == 0) {
        return 0;
    }
    self->m_flags |= 0x10;
    self->m_unk24 = arg1->m_unk10;
    self->m_pos = arg1->m_pos;
    self->m_w = 1.0f;
    self->m_pos.y += -2.0f;
    self->m_unk40 = arg1->m_unk20;
    self->m_unk44 = arg1->m_unk24;
    self->m_frame = 0;
    return 1;
}

extern "C" int liveExec__12EffFoot2Prim(EffFoot2Prim *self)
{
    if ((self->m_flags & 2) && (self->m_frame < 0xA5)) {
        self->m_frame = 0xA5;
    }
    int frame = self->m_frame + 1;
    self->m_frame = frame;
    return frame < 0xB4;
}

extern "C" unsigned long long *renderMain__12EffFoot2PrimPQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffFoot2Prim *self, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    EffMat4 mat;
    EffVec4A8 color = D_002F27E0;
    EffVec4A8 vec;
    unsigned long long *s2 = func_0021B550(func_0021B5A0(arg3, (const I3dRenderStage *)arg1->m_unk08), 0x42, 0x44);
    s2 = func_0021B550(func_0021B4F8(s2, func_0021B260(arg2, 0)), 0x47, 0x51001);
    float f20;
    if (self->m_unk24 & 0x10) {
        vec.w = 1.0f;
        f20 = 1.0f;
        vec.y = 0.75f;
    } else {
        vec.y = 0.0f;
        vec.w = 0.75f;
        f20 = 3.0f;
    }
    int idx = (self->m_unk24 & 0x10) << 4;
    vec.x = (float)idx * 0.015625f;
    vec.z = (float)(idx + 0x10) * 0.015625f;
    s2 = func_0021E488(func_0021E5A0(s2, (I3dRenderStage *)arg1->m_unk08, 1), &vec.x);
    vec.x = vec.z = vec.w = 0.0f;
    vec.y = 1.0f;
    func_0016FDA0(&mat, &vec);
    func_00237830(mat.m, mat.m, self->m_unk40);
    vec.x = self->m_unk44;
    vec.w = 1.0f;
    vec.z = 1.0f;
    vec.y = self->m_unk44 * f20;
    func_00237A40(mat.m, mat.m, &vec.x);
    *(EffVec4A8 *)mat.m[3] = *(EffVec4A8 *)&self->m_pos;
    float dist = func_0016FF18(&D_00298E08->m_soundTransform, &self->m_pos);
    effApplyAmbient(&color.x);
    func_0016AE00((EffVec3 *)&color, dist);
    int frame = self->m_frame;
    if (frame < 15) {
        color.w = (float)frame / 15.0f;
    } else if (frame < 165) {
        color.w = 1.0f;
    } else {
        color.w = (float)(180 - frame) / 15.0f;
    }
    return func_0021B550(func_0021E688(func_0021E690(func_0021E428(s2, mat.m), (const u_long128 *)mat.m[3], (const u_long128 *)&color)), 0x47, 0x5000D);
}

EffGeneric1::EffGeneric1()
{
    __4Eff0(this);
    m_zDepth = 0.0f;
    m_buf24 = 0;
    m_unk28 = 0;
    m_buf2C = 0;
    m_unk30 = 0;
    m_unk34 = 0;
    m_buf38 = 0;
    m_data = 0;
    m_vtbl = &_vt$11EffGeneric1;
}

extern "C" void EffGeneric1_dtor(EffGeneric1 *self, int flags) asm("_$_11EffGeneric1");
extern "C" void EffGeneric1_dtor(EffGeneric1 *self, int flags)
{
    self->m_vtbl = &_vt$11EffGeneric1;
    if (self->m_buf24 != 0) {
        D_006E9800.free(self->m_buf24);
        self->m_buf24 = 0;
    }
    if (self->m_buf2C != 0) {
        D_006E9800.free(self->m_buf2C);
        self->m_buf2C = 0;
        self->m_unk30 = 0;
        self->m_unk34 = 0;
    }
    if (self->m_buf38 != 0) {
        D_006E9800.free(self->m_buf38);
        self->m_buf38 = 0;
    }
    if (self->m_uvList != 0) {
        D_006E9800.free(self->m_uvList);
        self->m_uvList = 0;
    }
    if (self->m_data != 0) {
        D_006E9800.free(self->m_data);
        self->m_data = 0;
    }
    X__$_4Eff0(self, 0);
    if (flags & 1) {
        return X___builtin_delete(self);
    }
}

// The following vector is 16-aligned in the original read-only data.
extern "C" const EffVec4A8 D_002F27E0 __attribute__((section(".rodata"), aligned(16))) = {1.0f, 1.0f, 1.0f, 1.0f};

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F27F0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2800);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2810);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2820);

// NON_MATCHING: 284/320 differ, 43 relocs differ (size 0x500, game 0x4FC), 12 edits
#ifdef NON_MATCHING
extern "C" int strcasecmp(const char *, const char *);
extern "C" int func_0022B350(tag_I3rRoot_s *);
extern "C" int EffGeneric1__vfunc_02(EffGeneric1 *selfArg, EffGeneric1Arg *arg)
{
    register EffGeneric1 *self PS2_REG("$17") = selfArg;
    int result = init__4Eff0P7Eff0Arg(self, arg);
    if (result != 0) {
        BedPfh pfh;
        DogTexInfo *tex = (DogTexInfo *)(&D_00298E08->m_tex_info);
        pfh.setTop(((EffGeneric1Res *)arg->m_parent)->m_pfhTop);

        int count = pfh.getFileSize(0);
        self->m_buf24 = (char *)D_006E9800.alloc(count, -1);
        tag_I3rRoot_s *fileRoot = (tag_I3rRoot_s *)pfh.getFileTop(0);
        func_0022B350(fileRoot);
        memcpy(self->m_buf24, pfh.getFileTop(0), count);
        func_0022B330((tag_I3rRoot_s *)self->m_buf24);

        EffGeneric1Res *res = (EffGeneric1Res *)arg->m_parent;
        if (res->m_unk54 > 0) {
            self->m_unk28 = res->m_unk30[res->m_unk50];
        }
        func_0021A5B0((tag_I3rRoot_s *)self->m_buf24, tex->m_tex_info, tex->m_num_tex);

        EffGeneric1Res *trackRes = (EffGeneric1Res *)arg->m_parent;
        int index = trackRes->m_unk54 + trackRes->m_unk50 + trackRes->m_unk58;
        if (strcasecmp(pfh.getName(index), "eff") == 0) {
            count = pfh.getFileSize(index);
            self->m_data = (EffGenericData *)D_006E9800.alloc(count, -1);
            BedPfh *pack = &pfh;
            memcpy(self->m_data, pack->getFileTop(index), count);
        } else {
            self->m_data = (EffGenericData *)D_006E9800.alloc(0x10, -1);
            memset(self->m_data, 0, 0x10);
            self->m_data->m_flags = 7;
        }

        if (self->m_unk28 != 0) {
            self->m_buf38 = func_0016FFEC(self->m_buf24, (void *)self->m_unk28);
            self->m_maxFrame = (unsigned short)(func_0022E958((void *)self->m_unk28) * 60.0f);
        } else {
            self->m_maxFrame = self->m_data->m_maxFrame;
        }
        self->m_curFrame = 0;

        if (self->m_unk28 != 0) {
            count = func_0022B370((tag_I3rRoot_s *)self->m_buf24);
            char *buf = (char *)D_006E9800.alloc(count * 0xB0, -1);
            self->m_buf2C = buf;
            EffMat4 *mats = (EffMat4 *)(buf + count * 0x30);
            self->m_unk30 = mats;
            self->m_unk34 = mats + count;
            func_0021A700((tag_I3rRoot_s *)self->m_buf24, self->m_unk30);
        } else if (self->m_data->m_flags & 4) {
            count = func_0022B370((tag_I3rRoot_s *)self->m_buf24);
            EffMat4 *mats = (EffMat4 *)D_006E9800.alloc(count * sizeof(EffMat4) * 2, -1);
            self->m_buf2C = mats;
            self->m_unk34 = mats + count;
            self->m_unk30 = mats;
            func_0021A700((tag_I3rRoot_s *)self->m_buf24, self->m_unk30);
        }

        count = func_0022AEC0(((EffGenericI3rRoot *)self->m_buf24)->m_itemData);
        if (count > 0) {
            self->m_uvList = (EffVec4 *)D_006E9800.alloc(count * sizeof(EffVec4), -1);
            for (int n = 0; n < count; n++) {
                self->m_uvList[n].x = self->m_uvList[n].y = 0.0f;
                self->m_uvList[n].z = self->m_uvList[n].w = 1.0f;
            }
        } else {
            self->m_uvList = 0;
        }

        self->m_pos = arg->m_pos;
        self->m_posW = 1.0f;
        self->m_rot = arg->m_rot;
        self->m_rotW = 0;
        self->m_scale = arg->m_scale;
        self->m_scaleW = 1.0f;
        self->m_color = arg->m_color;
        result = 1;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", EffGeneric1__vfunc_02);
#endif

extern "C" int liveExec__11EffGeneric1(EffGeneric1 *self)
{
    float ipart;
    self->m_curFrame++;
    if (self->m_curFrame > self->m_maxFrame) {
        self->m_curFrame = self->m_curFrame - self->m_maxFrame - 1;
    }
    char *p = (char *)self->m_data + 0x10;
    for (int i = 0; i < self->m_data->m_chunkCount; i++) {
        EffGenericChunk *c = (EffGenericChunk *)p;
        if (c->m_type == 4) {
            c->m_u += c->m_du / 60.0f;
            c->m_v += c->m_dv / 60.0f;
            c->m_u = X_modff(c->m_u, &ipart);
            c->m_v = X_modff(c->m_v, &ipart);
        }
        p += c->m_size;
    }
    return 1;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2870);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2880);

struct tag_I3mPosture_s;
extern const EffVec4A8 D_002F2870;
extern const EffVec4A8 D_002F2880;
extern "C" void func_001749FC(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void func_00174A60(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void func_00174AD8(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void func_00174B3C(EffGeneric1 *, EffGenericTrack *, float *);
extern "C" void func_00174BB0(EffGeneric1 *, EffGenericChunk *);
extern "C" void func_00174BD8(EffGeneric1 *, EffUvTrack *);
extern "C" void func_00174C44(EffGeneric1 *, EffGenericChunk *);
extern "C" void func_0022E960(void *, tag_I3mPosture_s *, int, float);
extern "C" void func_0022F7A0(tag_I3mPosture_s *, void *, short *);
extern "C" void func_0021A760(void *, const void *, const void *);
extern "C" int func_0022B0D0(void *);
extern "C" void func_00237340(float (*)[4]);
extern "C" void func_00237438(float *, const float *, const float *);
extern "C" void func_002373A8(void *, void *, void *);
int i3dCallLocked(void *, void *, void *, void *, void *);
extern "C" void renderPreMain__11EffGeneric1PQ24Eff011RENDERPARAM(EffGeneric1 *self, EffRenderParam *param)
{
    int i = 0;
    char *chunk = reinterpret_cast<char *>(self->m_data + 1);
    EffVec4A8 pos;
    EffVec4A8 rot;
    EffVec4A8 scale;
    EffVec4A8 col;
    EffMat4 mat;
    void *savedUser[16];
    EffGenericMatUser user;
    EffGenericMatUser tmp;

    memset(&pos, 0, sizeof(pos));
    pos.w = 1.0f;
    memset(&rot, 0, sizeof(rot));
    scale = D_002F2870;
    col = D_002F2880;

    if (self->m_data->m_chunkCount != 0) {
        do {
            EffGenericChunk *c = (EffGenericChunk *)chunk;
            switch (c->m_type) {
            case 0:
                func_001749FC(self, (EffGenericTrack *)c, &pos.x);
                break;
            case 1:
                func_00174A60(self, (EffGenericTrack *)c, &rot.x);
                break;
            case 2:
                func_00174AD8(self, (EffGenericTrack *)c, &scale.x);
                break;
            case 3:
                func_00174B3C(self, (EffGenericTrack *)c, &col.x);
                break;
            case 4:
                func_00174BB0(self, c);
                break;
            case 5:
                func_00174BD8(self, (EffUvTrack *)c);
                break;
            case 6:
                func_00174C44(self, c);
                break;
            }
            i++;
            chunk += c->m_size;
        } while (i < (int)self->m_data->m_chunkCount);
    }

    if (self->m_unk28 != 0) {
        func_0022E960((void *)self->m_unk28, (tag_I3mPosture_s *)self->m_buf2C, 0x111, (float)self->m_curFrame / 60.0f);
        func_0022F7A0((tag_I3mPosture_s *)self->m_buf2C, self->m_unk30, (short *)self->m_buf38);
        func_0021A760(self->m_buf24, self->m_unk34, self->m_unk30);
    } else if (self->m_data->m_flags & 4) {
        func_0021A760(self->m_buf24, self->m_unk34, self->m_unk30);
    }

    char *item = (char *)((EffGenericI3rRoot *)self->m_buf24)->m_itemData;
    int count = func_0022B0D0(item);
    func_00237340(mat.m);
    func_002373D8(&rot.x, &self->m_rot.x, &rot.x);
    func_002378B0(mat.m, mat.m, &rot.x);
    func_00237438(&scale.x, &self->m_scale.x, &scale.x);
    func_00237A40(mat.m, mat.m, &scale.x);
    func_002373D8(mat.m[3], &self->m_pos.x, &pos.x);
    mat.m[3][3] = 1.0f;

    if (self->m_data->m_flags & 4) {
        EffMat4 *m = (EffMat4 *)self->m_unk34;
        EffCamView *cam = (EffCamView *)(&D_00298E08->m_soundTransform);
        cam->transform();
        for (i = 0; i < count; i++, m++) {
            func_002373A8(&pos, &mat, m->m[3]);
            *m = cam->m_mat;
            func_00237A40((float (*)[4])m, (float (*)[4])m, &scale.x);
            *(EffVec4A8 *)m->m[3] = pos;
        }
        func_00237340(mat.m);
    }

    memset(&tmp, 0, 0x10);
    tmp.m_color[0] = self->m_color.x * col.x;
    tmp.m_color[1] = self->m_color.y * col.y;
    tmp.m_color[2] = self->m_color.z * col.z;
    tmp.m_color[3] = self->m_color.w * col.w;
    tmp.m_unk20 = 1000.0f;
    tmp.m_unk24 = 1;
    tmp.m_unk25 = 1;
    user = tmp;

    for (i = 1; i < count; i++) {
        void **p = func_0022AC08(func_0022B0E8(item, i));
        savedUser[i] = *p;
        *p = &user;
    }

    i3dCallLocked((void *)param->m_unk08, self->m_buf24, self->m_unk34, &mat, 0);

    for (i = 1; i < count; i++) {
        *func_0022AC08(func_0022B0E8(item, i)) = savedUser[i];
    }
}

extern "C" void func_001749FC(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    float v = func_00174D14(self, track);
    if (track->m_mask & 1) {
        out[0] = v;
    }
    if (track->m_mask & 2) {
        out[1] = v;
    }
    if (track->m_mask & 4) {
        out[2] = v;
    }
}

extern "C" void func_00174A60(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    if (!(self->m_data->m_flags & 4)) {
        float v = func_00174D14(self, track);
        if (track->m_mask & 1) {
            out[0] = v;
        }
        if (track->m_mask & 2) {
            out[1] = v;
        }
        if (track->m_mask & 4) {
            out[2] = v;
        }
    }
}

extern "C" void func_00174AD8(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    float v = func_00174D14(self, track);
    if (track->m_mask & 1) {
        out[0] = v;
    }
    if (track->m_mask & 2) {
        out[1] = v;
    }
    if (track->m_mask & 4) {
        out[2] = v;
    }
}

extern "C" void func_00174B3C(EffGeneric1 *self, EffGenericTrack *track, float *out)
{
    float v = func_00174D14(self, track);
    if (track->m_mask & 1) {
        out[0] = v;
    }
    if (track->m_mask & 2) {
        out[1] = v;
    }
    if (track->m_mask & 4) {
        out[2] = v;
    }
    if (track->m_mask & 8) {
        out[3] = v;
    }
}

extern "C" void func_00174BB0(EffGeneric1 *self, EffGenericChunk *chunk)
{
    func_00174C4C(self, chunk->m_tag, chunk->m_u, chunk->m_v);
}

extern "C" void func_00174BD8(EffGeneric1 *self, EffUvTrack *track)
{
    unsigned short num = track->m_numKeys;
    int i = num - 1;
    EffUvKey *k = (EffUvKey *)((char *)track + (num * 0x10) + 0x18);
    if (i >= 0) {
        for (;;) {
            if (self->m_curFrame >= k->m_frame) {
                break;
            }
            i--;
            if (i < 0) {
                return;
            }
            k--;
        }
        if (i >= 0) {
            func_00174C4C(self, track->m_tag, k->m_u, k->m_v);
        }
    }
}

extern "C" void func_00174C44(EffGeneric1 *, EffGenericChunk *)
{
}

extern "C" void func_00174C4C(EffGeneric1 *self, float *tag, float u, float v)
{
    int idx;
    EffRetSub **p = (EffRetSub **)func_001700B0(self->m_buf24 + 0x10, (const char *)tag, &idx);
    if (p != 0) {
        EffVec4 *item = &self->m_uvList[idx];
        item->x = u;
        item->y = v;
        int n = func_0022AAB8(p);
        for (idx = 0; idx < n; idx++) {
            X_func_0021AB30(X_func_0022AAD0(p, idx), item);
        }
        (*p)->m_count++;
    }
}

#ifdef NON_MATCHING
extern "C" float func_00174D14(EffGeneric1 *self, EffGenericTrack *track)
{
    int i;
    EffGenericKey *p = track->m_keys;
    for (i = 0; i < track->m_numKeys; i++, p++) {
        if (self->m_curFrame < p->m_frame) {
            break;
        }
    }
    if (i > 0) {
        if (i == track->m_numKeys) {
            return (p - 1)->m_value;
        }
        if (((unsigned short)(p->m_flags & 1)) != 0) {
            EffGenericKey *prev = p - 1;
            return prev->m_value + ((p->m_value - prev->m_value) * (float)(self->m_curFrame - prev->m_frame)) / (float)(p->m_frame - prev->m_frame);
        }
        return (p - 1)->m_value;
    }
    return 0.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", func_00174D14);
#endif

extern "C" int init__9EffLight1P7Eff0Arg(EffLight1 *self, EffLight1Arg *arg1)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)arg1) == 0) {
        return 0;
    }
    self->m_pos = arg1->m_pos;
    self->m_w = 1.0f;
    self->m_size = arg1->m_size;
    self->m_color = arg1->m_color;
    self->m_unk60 = arg1->m_unk34;
    self->m_frame = 0;
    int flags = self->m_flags;
    if (arg1->m_flag) {
        flags |= 0x8000;
    }
    self->m_fade = 0;
    self->m_zDepth = 1.1754945259845955e-38f;
    self->m_flags = flags;
    return 1;
}

extern "C" int liveExec__9EffLight1(EffLight1 *self)
{
    self->m_frame++;
    return 1;
}

// NON_MATCHING: 153/158 differ, 15 relocs differ (size 0x278, game 0x27C), 19 edits
#ifdef NON_MATCHING
extern "C" unsigned long long *EffLight1__vfunc_08(EffLight1 *self, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    register unsigned long long *s3 PS2_REG("$19") = arg3;
    register unsigned long long *ret PS2_REG("$2") = s3;
    if ((self->m_flags & 0xC) == 4) {
        return ret;
    }
    s3 = func_0021B5A0(func_0021B550((unsigned long long *)s3, 0x42, 0x48), (const I3dRenderStage *)arg1->m_unk08);
    s3 = func_0021B4F8((unsigned long long *)s3, func_0021B260(arg2, 0));
    int q = arg1->m_unk08;
    EffVec4A8 vec = D_002F28C0;
    s3 = func_0021E488(func_0021E5A0((unsigned long long *)s3, (I3dRenderStage *)q, 1), &vec.x);
    DogEntityEx *cam = &((MagScene *)D_00298E08)->m_soundTransform;
    cam->transform();
    EffMat4 mat = *(EffMat4 *)cam->m_mat;
    EffVec4A8 scale;
    EffVec4A8 color;
    register float one PS2_REG("$f0") = 1.0f;
    register float x PS2_REG("$f2") = self->m_size.x;
    register float y PS2_REG("$f1") = self->m_size.y;
    register unsigned int flags PS2_REG("$7") = self->m_flags;
    register long long colorLow PS2_REG("$5") = *(long long *)&self->m_color.x;
    register int doFade PS2_REG("$6") = flags & 8;
    register long long colorHigh PS2_REG("$4") = *(long long *)&self->m_color.z;
    color.x = x;
    color.y = y;
    color.z = color.w = one;
    register long long scaleHigh PS2_REG("$3") = *(long long *)&color.z;
    register long long scaleLow PS2_REG("$2") = *(long long *)&color.x;
    *(long long *)&scale.z = scaleHigh;
    *(long long *)&scale.x = scaleLow;
    *(long long *)&color.x = colorLow;
    *(long long *)&color.z = colorHigh;
    if (doFade) {
        color.w = (float)self->m_fade / 5.0f;
    }
    color.w *= (float)((((unsigned int)self->m_frame / 3) & 1) * 8 + 0x40) * 0.0078125f;
    if (flags & 0x8000) {
        func_0016AE00((EffVec3 *)&color, func_0016FF18(&((MagScene *)D_00298E08)->m_soundTransform, &self->m_pos));
    }
    func_0016FF78((float *)&vec, (const float *)&self->m_pos, mat.m[3], self->m_unk60);
    func_00237A40(mat.m, mat.m, &scale.x);
    return func_0021E688(func_0021E690(func_0021E428((unsigned long long *)s3, mat.m), (const u_long128 *)&vec, (const u_long128 *)&color));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", EffLight1__vfunc_08);
#endif

extern "C" void liveActivateExec__9EffLight1(EffLight1 *self)
{
    int fade = self->m_fade;
    unsigned short flags = self->m_flags;
    int dec = fade - 1;
    int inc = fade + 1;
    if (flags & 4) {
        self->m_fade = inc;
        if (inc >= 5) {
            self->m_flags = flags & 0xFFF7;
        }
    } else {
        self->m_fade = dec;
        if (dec <= 0) {
            self->m_flags = flags & 0xFFF7;
        }
    }
}

extern "C" int init__9EffLight2P7Eff0Arg(EffLight2 *self, EffLight2Arg *arg1)
{
    if (init__4Eff0P7Eff0Arg(self, (Eff0Arg *)arg1) == 0) {
        return 0;
    }
    self->m_pos = arg1->m_pos;
    self->m_w = 1.0f;
    self->m_unk40 = arg1->m_unk1C;
    self->m_unk44 = arg1->m_unk20;
    self->m_unk4C = 1.0f;
    self->m_unk48 = 1.0f;
    self->m_color = arg1->m_color;
    self->m_alpha = self->m_color.w;
    unsigned int flags = self->m_flags;
    self->m_unk64 = arg1->m_unk38;
    self->m_unk68 = arg1->m_unk3C;
    self->m_unk70 = arg1->m_unk34;
    if (arg1->m_flag) {
        flags |= 0x8000;
    }
    self->m_zDepth = 1.1754945259845955e-38f;
    self->m_frame = 0;
    self->m_flags = flags;
    self->m_fade = 0;
    return 1;
}

extern "C" int liveExec__9EffLight2(EffLight2 *self)
{
    self->m_frame++;
    return 1;
}

extern "C" void render__9EffLight2PQ24Eff011RENDERPARAM(EffLight2Render *self, EffRenderParam *arg1)
{
    if ((self->m_unk1C < 0) && ((self->m_flags & 0xC) != 4)) {
        EffCamView *cam = (EffCamView *)(&D_00298E08->m_soundTransform);
        cam->transform();
        EffMat4 mat = cam->m_mat;
        EffVec4A8 vec;
        func_00237408((float *)&vec, (const float *)&self->m_pos, mat.m[3]);
        float dist = effVecLength3(&vec.x);
        self->m_dist = dist;
        if (!(self->m_unk68 <= dist)) {
            arg1->m_unk08 = arg1->m_unk04;
            self->v6(arg1);
        }
    }
}

extern "C" unsigned long long *renderMain__9EffLight2PQ24Eff011RENDERPARAMPC20tag_I3dPacketEntry_sP17tag_I3dUnion128_t(EffLight2 *self, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    unsigned long long *s3 = func_0021B5A0(func_0021B550(arg3, 0x42, 0x48), (const I3dRenderStage *)arg1->m_unk08);
    s3 = func_0021B4F8(s3, func_0021B260(arg2, self->m_unk70));
    int q = arg1->m_unk08;
    EffVec4A8 vec = D_002F28C0;
    s3 = func_0021E488(func_0021E5A0(s3, (I3dRenderStage *)q, 1), &vec.x);
    EffCamView *cam = (EffCamView *)(&D_00298E08->m_soundTransform);
    cam->transform();
    EffMat4 mat = cam->m_mat;
    func_00237A40(mat.m, mat.m, &self->m_unk40);
    vec = *(EffVec4A8 *)&self->m_color;
    float alpha = ((float)(((unsigned int)self->m_frame >> 2) & 1) * 0.024999998975545168f + 0.5f) * self->m_alpha;
    if (!(self->m_dist <= self->m_unk64)) {
        alpha *= 1.0f - func_0026CB30((self->m_dist - self->m_unk64) / (self->m_unk68 - self->m_unk64), 2.0f);
    }
    vec.w = alpha;
    if (self->m_flags & 0x8000) {
        func_0016AE00((EffVec3 *)&vec, func_0016FF18(&D_00298E08->m_soundTransform, &self->m_pos));
    }
    if (self->m_flags & 8) {
        vec.w = (vec.w * (float)self->m_fade) / 5.0f;
    }
    return func_0021E688(func_0021E690(func_0021E428(s3, mat.m), (const u_long128 *)&self->m_pos, (const u_long128 *)&vec));
}

extern "C" void liveActivateExec__9EffLight2(EffLight2 *self)
{
    int fade = self->m_fade;
    unsigned short flags = self->m_flags;
    int dec = fade - 1;
    int inc = fade + 1;
    if (flags & 4) {
        self->m_fade = inc;
        if (inc >= 5) {
            self->m_flags = flags & 0xFFF7;
        }
    } else {
        self->m_fade = dec;
        if (dec <= 0) {
            self->m_flags = flags & 0xFFF7;
        }
    }
}

extern "C" void func_0017562C(EffLight3 *);
struct EffLight3Ctor_17562C : EffLight3 {
    EffLight3Ctor_17562C() asm("func_0017562C");
};

EffLight3Ctor_17562C::EffLight3Ctor_17562C()
{
    __4Eff0(this);
    m_vtbl = &_vt$9EffLight3;
    m_unk390 = -1;
}

extern "C" void EffLight3_dtor(EffLight3 *self, int flags) asm("_$_9EffLight3");
extern "C" void EffLight3_dtor(EffLight3 *self, int flags)
{
    self->m_vtbl = &_vt$9EffLight3;
    if (self->m_unk390 != -1) {
        self->m_f365 = self->m_f364 = 1;
        self->m_f360 = self->m_f340[0] = self->m_f340[1] = self->m_f340[2] = self->m_f340[3] = 0.0f;
        self->m_f350[0] = self->m_f350[1] = self->m_f350[2] = self->m_f350[3] = 1.0f;
        func_0017653C((char *)self);
        self->applyAmbient(1.0f);
        void *pool = (void *)(&D_00298E08->m_light_pool);
        for (int i = 0; i < 6; i++) {
            for (int j = 0; self->m_entries[i][j][1] != -1; j++) {
                X_freeID__12DogLightPoolii(pool, i, self->m_entries[i][j][1]);
            }
        }
    }
    X__$_4Eff0(self, 0);
    if (flags & 1) {
        return X___builtin_delete(self);
    }
}

// NON_MATCHING: 139/368 differ, 20 relocs differ, 50 edits
#ifdef NON_MATCHING
extern "C" int EffLight3__vfunc_02(EffLight3 *self, EffLight3Arg *arg)
{
    if (!init__4Eff0P7Eff0Arg(self, arg)) {
        return 0;
    }

    self->m_unk390 = arg->m_unk10;
    self->m_f360 = self->m_f340[0] = self->m_f340[1] = self->m_f340[2] = self->m_f340[3] = 0.0f;
    self->m_f350[0] = self->m_f350[1] = self->m_f350[2] = self->m_f350[3] = 1.0f;
    self->m_f365 = self->m_f364 = 1;

    DogLightPool *pool = (DogLightPool *)(&D_00298E08->m_light_pool);
    *(DogLightAmbient *)self->m_ambColor = *getAmbient(pool, 0);
    memset(self->m_entries, -1, sizeof(self->m_entries));

    if (self->m_unk390 == 0) {
        func_00176430(self, 1);
        func_00176430(self, 2);
        func_00176430(self, 3);

        copyLights(self, pool, 1);
        copyLights(self, pool, 2);
        copyLights(self, pool, 3);

        self->m_unk380 = 0.9f;
        self->m_unk384 = 0.3f;
    } else {
        self->m_unk380 = 1.0f;
        self->m_unk384 = 2.0f;
    }

    self->m_unk388 = 0x58;
    self->m_unk38C = 0x5A;
    self->m_unk37C = 0;
    self->m_unk378 = 0;
    ((Eff0Render *)self)->v4();
    self->m_unk388 = 0x10;
    self->m_unk38C = self->m_unk388 + (effRand() * 0x78) / 255;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", EffLight3__vfunc_02);
#endif

INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", EffLight3__vfunc_05);

// Lights of type `group` in light set 1 (the set that func_0013FE64's mask 2
// adds to): record each one's index and a newly allocated light ID.
extern "C" void func_00176430(EffLight3 *self, int group)
{
    unsigned int mask =
        ((DogLightPool *)D_00298E08->m_light_pool)->m_set[1][group];
    int cnt = 0;
    for (int i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            self->m_entries[group][cnt][0] = i;
            self->m_entries[group][cnt][1] = D_00298E08->func_0013FE64(group, 2);
            cnt++;
        }
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28B0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28C0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28D0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F28E8);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2910);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2930);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2958);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2978);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F29A0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F29C0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F29E0);

extern "C" int func_001764FC(int arg0, int arg1)
{
    (void)arg0;
    int tbl[4] = { 0x0D, 3, 11, 7 };
    return tbl[arg1];
}

struct EffSceneObj_17653C {
    char pad0[0x11C];
    char *f11C;
};
extern "C" int X_17653C_22B3D8(char *, char *) asm("func_0022B3D8");
extern "C" void func_0017653C(char *arg0)
{
    char buf[0x20];
    EffSceneObj_17653C *p = (EffSceneObj_17653C *)((D_00298E08->m_unk29540 + 0x10));
    if (p != 0) {
        char *obj = p->f11C;
        if (obj != 0) {
            char *sub = obj + 0x10;
            for (int i = 0; ; i++) {
                sprintf(buf, "light3_%02d", i);
                int idx = X_17653C_22B3D8(obj, buf);
                if (idx < 0) {
                    break;
                }
                *func_0022AC08(func_0022B0E8(sub, idx)) = arg0 + 0x340;
            }
        }
    }
}

void EffLight3::applyAmbient(float theScale)
{
    DogLightAmbient *amb = getAmbient((DogLightPool *)(&D_00298E08->m_light_pool), 0);
    amb->m_color[0] = m_ambColor[0] * theScale;
    amb->m_color[1] = m_ambColor[1] * theScale;
    amb->m_color[2] = m_ambColor[2] * theScale;
}

extern "C" int init__12EffFindItem1P7Eff0Arg(EffFindItem1 *self, EffFindItem1Arg *arg1)
{
    int ret = init__4Eff0P7Eff0Arg(self, (Eff0Arg *)arg1);
    if (ret != 0) {
        ret = 1;
        self->m_pos.x = arg1->m_x;
        self->m_pos.y = arg1->m_y;
        self->m_pos.z = arg1->m_z;
        self->m_pos.w = 1.0f;
        self->m_zBias = arg1->m_zBias;
        self->m_phase = 0;
    }
    return ret;
}

extern "C" int liveExec__12EffFindItem1(EffFindItem1 *self)
{
    self->m_phase = (unsigned char)((int)(self->m_phase + 1) % 45);
    return 1;
}

extern "C" void render__12EffFindItem1PQ24Eff011RENDERPARAM(EffFindItem1 *self)
{
    if (self->m_phase < 0xFU) {
        X_render__4Eff0PQ24Eff011RENDERPARAM();
    }
}

// NON_MATCHING: 2/166 differ, 4 edits
#ifdef NON_MATCHING
struct EffFindItemTable {
    int m_values[8];
};

extern const EffFindItemTable D_002F2A18;
extern const EffFindItemTable D_002F2A38;

extern "C" unsigned long long *EffFindItem1__vfunc_08(EffFindItem1 *self, EffRenderParam *arg1, I3dRenderNode *arg2, unsigned long long *arg3)
{
    register unsigned long long *startPacket PS2_REG("$19") = arg3;
    register int i PS2_REG("$16");
    const EffFindItemTable tbl1 = D_002F2A18;
    const EffFindItemTable tbl2 = D_002F2A38;
    register EffFindItem1 *effect PS2_REG("$20") = self;
    for (i = 0; tbl2.m_values[i] != -1; i++) {
        if ((unsigned int)tbl1.m_values[i] >= effect->m_phase) {
            break;
        }
    }
    unsigned long long *s3 = func_0021B5A0(func_0021B550((unsigned long long *)startPacket, 0x42, 0x48), (const I3dRenderStage *)arg1->m_unk08);
    register const int *selected PS2_REG("$2") = &tbl2.m_values[i];
    s3 = func_0021B4F8((unsigned long long *)s3, func_0021B260(arg2, *selected));
    int q = arg1->m_unk08;
    EffVec4A8 vec = D_002F28C0;
    s3 = func_0021E488(func_0021E5A0((unsigned long long *)s3, (I3dRenderStage *)q, 1), &vec.x);
    DogEntityEx *cam = &((MagScene *)D_00298E08)->m_soundTransform;
    cam->transform();
    EffMat4 mat;
    EffVec4A8 scale;
    register long long firstPair PS2_REG("$3") = *(long long *)&cam->m_mat[0][0];
    register float bias PS2_REG("$f12") = effect->m_zBias;
    register const EffVec4A8 *scaleSource PS2_REG("$2") = &D_002F2A60;
    *(long long *)&mat.m[0][0] = firstPair;
    firstPair = *(long long *)&cam->m_mat[0][2];
    register EffVec4A8 *out PS2_REG("$4") = &vec;
    register long long scaleLow PS2_REG("$7") = *(const long long *)&scaleSource->x;
    register long long scaleHigh PS2_REG("$8") = *(const long long *)&scaleSource->z;
    *(long long *)&mat.m[0][2] = firstPair;
    register long long pair PS2_REG("$2") = *(long long *)&cam->m_mat[1][0];
    *(long long *)&mat.m[1][0] = pair;
    pair = *(long long *)&cam->m_mat[1][2];
    *(long long *)&mat.m[1][2] = pair;
    pair = *(long long *)&cam->m_mat[2][0];
    *(long long *)&mat.m[2][0] = pair;
    pair = *(long long *)&cam->m_mat[2][2];
    *(long long *)&mat.m[2][2] = pair;
    pair = *(long long *)&cam->m_mat[3][0];
    *(long long *)&mat.m[3][0] = pair;
    pair = *(long long *)&cam->m_mat[3][2];
    *(long long *)&scale.x = scaleLow;
    *(long long *)&mat.m[3][2] = pair;
    *(long long *)&scale.z = scaleHigh;
    func_0016FF78((float *)out, (const float *)&effect->m_pos, mat.m[3], bias);
    func_00237A40(mat.m, mat.m, &scale.x);
    EffVec4A8 color = D_002F2A70;
    return func_0021E688(func_0021E690(func_0021E428((unsigned long long *)s3, mat.m), (const u_long128 *)&vec, (const u_long128 *)&color));
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/EffLight2", EffFindItem1__vfunc_08);
#endif

extern "C" void updateZDepth__12EffFindItem1(EffFindItem1 *self)
{
    self->m_zDepth = func_0016FF18(&D_00298E08->m_soundTransform, &self->m_pos) - self->m_zBias;
}

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A18);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A38);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A60);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A70);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A80);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2A90);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2AA0);

INCLUDE_RODATA("asm/nonmatchings/unk/EffLight2", D_002F2AB0);
