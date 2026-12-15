#include "include_asm.h"
#include "sdk/math.h"
#include "sdk/stddef.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "sdk/string.h"
extern "C" float func_001D4A3C(void *, unsigned int, int);
extern "C" int func_00169A98(const float *, const float *, float);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" void func_001D05F4(void *, unsigned int, float *);
extern "C" int func_001CBE38(void *, unsigned int) throw();
extern "C" int func_0022B3D8(void *, const char *) throw();
extern char D_002F1E10[];
extern char D_002F1E20[];
extern char D_002F1E30[];
extern char D_002F1E38[];
struct DogEntityStub_16A594 {
    char pad00[0x94];
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void vfunc17(float (*theOut)[4], int theNode);
}; // DogEntityStub_16A594
struct DogActorStub_16A594 : public DogEntityStub_16A594 {
    char pad98[0x11C - 0x98];
    void *m_i3r_root;
    char pad120[0x4D0 - 0x120];
    int getNodeIndexByName(const char *p) {
        if (!m_i3r_root) ror_assert(D_002F1E10, 0x131, D_002F1E20);
        if (!p) ror_assert(D_002F1E10, 0x131, D_002F1E30);
        return func_0022B3D8(m_i3r_root, p);
    } // getNodeIndexByName
}; // DogActorStub_16A594
extern DogActorStub_16A594 D_006FE6A0[];
struct MagSceneStub_169F94 {
    unsigned char m_pad00[0x2920];
    DogActorStub_16A594 m_actors[128];
};
extern MagSceneStub_169F94 D_006FBD80;
extern const char *D_00298DE8[];
extern "C" int func_00169B0C(const float *, const float *, float);
extern int D_007B2140;
extern "C" int func_001D046C(void *, unsigned int);
extern "C" void func_001DB520(void *, int, float *);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
extern "C" void func_00133144(void *, int, int, int, int, unsigned int, float);
extern "C" EmyMain *func_001636A4(void *, unsigned int);
extern "C" unsigned short func_001CBEDC(GamMan *, unsigned int);
extern "C" int *func_001D7F48(void *, float *, int);
extern "C" int func_001D81C4(void *, int, int, int, int, int, int);
extern "C" void func_001D859C(void *, int);
extern "C" int X_func_0025B890(...) asm("sceVu0SubVector");
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int func_0010423C(...);
extern "C" int func_001694CC(EmyOut *, int);
extern "C" int func_00180CA8(...);
extern "C" int func_00180EA8(...);
extern "C" void func_00166B74(int, int);
extern "C" int func_001665B8(int, int);
extern "C" int func_001E4EBC(int, int, int, int, int);
extern "C" int func_001D8778(...);
extern int D_007B2580;

extern "C" void func_001DA228(ACHRstat *, int, void *);
extern int D_002F1DF0[];
extern "C" int func_001693A4(int arg0)
{
    unsigned short n;
    func_001DA228((ACHRstat *)*(int *)(arg0 + 8), 0x5A, (int *)&n);
    if (n >= 6)
        n = 0;
    return D_002F1DF0[n];
}

extern "C" int func_001693EC(int arg0, int arg1, int arg2, int arg3)
{
    int temp_v0;
    int temp_v0_2;
    int temp_v0_3;

    temp_v0 = (*(int *)(int *)((char *)(arg0) + 0x2C));
    if (temp_v0 < 0) {
        temp_v0_2 = (*(int *)(int *)((char *)(arg0) + 0x30)) - 1;
        (*(int *)(int *)((char *)(arg0) + 0x30)) = temp_v0_2;
        if (temp_v0_2 < 0) {
            (*(int *)(int *)((char *)(arg0) + 0x30)) = func_0010423C(arg1, arg2);
            (*(int *)(int *)((char *)(arg0) + 0x2C)) = func_001694CC((EmyOut *)arg0, arg3);
            return 1;
        }
        goto block_5;
    }
    temp_v0_3 = func_00180CA8((int)&D_007B2580, temp_v0);
    if (temp_v0_3 == -1) {
        (*(int *)(int *)((char *)(arg0) + 0x2C)) = temp_v0_3;
    }
block_5:
    return 0;
}


void EmyOut::stopVoice()
{
    func_00180EA8((int)&D_007B2580, m_voiceHandle);
    m_voiceHandle = -1;
    m_voiceWait = func_0010423C(8, 0x18);
}


void EmyOut::setVoiceWait(int theWait)
{
    m_voiceWait = theWait;
}


static inline char *getSnd(void *g) { return (char *)g + 0x18E00; }
extern "C" int func_001694CC(EmyOut *arg0, int arg1)
{
    struct { int w[4]; } stack;
    func_00166B74((int)arg0, (int)&stack);
    int v = (int)arg0->m_owner;
    stack.w[3] = 0;
    int oid = func_001665B8(v, arg1);
    return func_001E4EBC((int)getSnd(&D_007812C0), oid, 0, (int)&stack, 0);
}

EmyBrain::EmyBrain(int theState)
{
    m_count = 0;
    memset(m_nodes, 0, sizeof(m_nodes));
    m_state = theState;
}


EmyBrain::~EmyBrain()
{
    for (int i = 0; i < 0x28; i++) {
        if (m_nodes[i] != 0) {
            func_001D859C(m_nodes[i], 3);
        }
    }
}

void *EmyBrain::getNode(int theRow)
{
    return m_nodes[theRow];
}

void EmyBrain::setNode(int theRow, void *theNode)
{
    m_nodes[theRow] = theNode;
    m_count += 1;
}

void EmyBrain::removeNode(int theRow)
{
    // The address goes through an int, as the game does (base, then row).
    int nodes = (int)m_nodes;
    void **p = (void **)nodes + theRow;
    if (*p != 0)
        func_001D859C(*p, 3);
    *p = 0;
    m_count -= 1;
}

extern "C" int func_0016968C(int arg0, int arg1)
{
    int r = 0;
    int n = *(int *)(arg0 + 0xA4);

    if (n == 0)
        return r;
    int v = (int)((EmyBrain *)arg0)->getNode(n);
    if (v == 0) {
        *(int *)(arg0 + 0xA4) = 0;
        return v;
    }
    v = func_001D8778(v, arg1);
    if (v != 0)
        *(int *)(arg0 + 0xA4) = v;
    return v;
}

extern "C" int func_001696FC(int arg0, int arg1)
{
    int n = *(int *)(arg0 + 0xA4);
    if (n == 0)
        return 0;
    int v = (int)((EmyBrain *)arg0)->getNode(n);
    if (v == 0) {
        *(int *)(arg0 + 0xA4) = 0;
        return v;
    }
    return func_001D8778(v, arg1);
}

extern "C" int func_0016976C(int arg0, int arg1)
{
    int *p0 = func_001D7F48(&D_007812C0, (float *)arg0, 0);
    int *p1 = func_001D7F48(&D_007812C0, (float *)arg1, 0);
    if (p1 != 0 && p0 != 0) {
        int a = *p0;
        int b = *p1;
        if (a == b) {
            return 1;
        }
        if (func_001D81C4(&D_007812C0, a, b, 0, 0, 0, 0) != 0) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1DF0);

// NON_MATCHING: 2/129 differ, 2 edits
#ifdef NON_MATCHING
extern "C" int func_00169810(unsigned int arg0, unsigned int arg1)
{
    if (func_001D046C(&D_007812C0, arg1) != 0) {
        int idx1 = func_001CBE38(&D_007812C0, arg1);
        void *obj = D_007812C0.getObjStat(arg1);
        if (obj != 0 && func_001D1720(&D_007812C0, arg1, 0x04000000) == 0) {
            float vec[4];
            vec[0] = vec[1] = vec[2] = vec[3] = 0.0f;
            func_001DB520(obj, 5, vec);
            func_001DB520(obj, 6, vec);
            int idx0 = func_001CBE38(&D_007812C0, arg0);
            const char *bone = "p_hn_r";
            unsigned int actorAddr = idx0 * sizeof(DogActorStub_16A594) + (unsigned int)&D_006FBD80;
            actorAddr += offsetof(MagSceneStub_169F94, m_actors);
            DogActorStub_16A594 *actor0 = (DogActorStub_16A594 *)actorAddr;
            int node = actor0->getNodeIndexByName(bone);
            attachActor__9MagSystemiii(&D_006E9840, idx1, idx0, node);
            func_001D10D0(&D_007812C0, arg1, 0x04000000);
            func_00133144(&D_006FBD80, idx1, 2, 0, 0, arg1, 0.016666694f);
            EmyMain *emy = func_001636A4(&D_007B2140, arg0);
            if (func_001CBEDC(&D_007812C0, arg1) == 0xA2E) {
                ((int *)emy->m_padEC)[0] = 0xA;
                ((int *)emy->m_padEC)[2] = 0xB;
                ((int *)emy->m_padEC)[11] = 0xE;
                ((int *)emy->m_padEC)[12] = 0xF;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001693A4", func_00169810);
#endif

float emyVecLength3(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

extern "C" void func_00169A68(int arg0, int arg1)
{
    struct { char pad0[16]; } stack;
    X_func_0025B890((int)&stack, arg0, arg1);
    emyVecLength3((float *)&stack);
}

INCLUDE_ASM("asm/nonmatchings/unk/001693A4", func_00169A98);

extern "C" int func_00169B0C(const float *arg0, const float *arg1, float fparg0)
{
    int ret = 0;
    float dx = arg0[0] - arg1[0];
    if (dx < 0.0f) {
        dx = -dx;
    }
    float dy = arg0[1] - arg1[1];
    if (dy < 0.0f) {
        dy = -dy;
    }
    float dz = arg0[2] - arg1[2];
    if (dz < 0.0f) {
        dz = -dz;
    }
    if (dx < fparg0 && dz < fparg0) {
        fparg0 *= fparg0;
        if ((dx * dx + dz * dz) < fparg0 && dy < 100.0f) {
            ret = 1;
        }
    }
    return ret;
}

// NON_MATCHING: 0x00169BAC func_00169BAC                             0x3e4  147/249 differ, 26 relocs differ (size 0x3E4, game 0x3E8), 26 edits
#ifdef NON_MATCHING
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
extern "C" float func_0026CB00(float, float);
extern "C" float func_0010A650__8DogActor(void *);
static inline float wrap_angle(float a)
{
    if (a < -3.14159265358979323846) {
        a += 2.0 * 3.14159265358979323846;
    }
    if (a > 3.14159265358979323846) {
        a -= 2.0 * 3.14159265358979323846;
    }
    return a;
}

static inline DogActorStub_16A594 *dogActorAt(void *base, int idx)
{
    return (DogActorStub_16A594 *)(((char *)base + idx * 0x4D0) + 0x2920);
}

extern "C" int func_00169BAC(float farg0, float farg1, int arg2, unsigned int arg3, ACHRstat *arg4)
{
    const char *bone = D_002F1E38;
    float pos2[4];
    float pos1[4];
    int id;
    float mat[4][4];
    int ret = 0;
    int idx = func_001CBE38(&D_007812C0, arg3);
    DogActorStub_16A594 *actor = dogActorAt(&D_006FBD80, idx);
    int node = actor->getNodeIndexByName(bone);
    float yaw;
    float rot;
    float ang;

    actor->vfunc17(mat, node);
    pos1[0] = mat[3][0];
    pos1[2] = mat[3][2];
    pos1[1] = mat[3][1];
    func_001DA228(arg4, 1, &id);
    idx = func_001CBE38(&D_007812C0, id);
    actor = dogActorAt(&D_006FBD80, idx);
    node = actor->getNodeIndexByName(bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    if (func_00169A98(pos2, pos1, farg0) == 0) {
        return ret;
    }
    if (arg2 == 0) {
        ret = 1;
    } else {
        yaw = func_0026CB00(pos1[0] - pos2[0], pos1[2] - pos2[2]);
        rot = func_0010A650__8DogActor(dogActorAt(&D_006FBD80, func_001CBE38(&D_007812C0, id)));
        ang = ABS_F(wrap_angle(yaw - rot));
        if (ang < farg1) {
            ret = 1;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001693A4", func_00169BAC);
#endif

// NON_MATCHING: 128/142 differ, 23 relocs differ (size 0x238, game 0x248), 33 edits
#ifdef NON_MATCHING
extern "C" int func_00169F94(unsigned int arg0, int arg1, unsigned int arg2, float fparg0)
{
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    if (arg1 >= 9) {
        return 0;
    }
    const char *bone = D_002F1E38;
    int idx = func_001CBE38(&D_007812C0, arg2);
    DogActorStub_16A594 *actor = &D_006FE6A0[idx];
    int node = actor->getNodeIndexByName(bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    fparg0 += func_001D4A3C(&D_007812C0, arg2, 0);
    for (int i = 0; i < arg1; i++) {
        const char *name = D_00298DE8[i];
        int idx0 = func_001CBE38(&D_007812C0, arg0);
        int off = idx0 * (int)sizeof(DogActorStub_16A594);
        DogActorStub_16A594 *actor0 = &D_006FBD80.m_actors[0];
        actor0 = (DogActorStub_16A594 *)((char *)actor0 + off);
        int node0 = actor0->getNodeIndexByName(name);
        actor0->vfunc17(mat, node0);
        pos1[0] = mat[3][0];
        pos1[1] = mat[3][1];
        pos1[2] = mat[3][2];
        if (func_00169B0C(pos1, pos2, fparg0) != 0) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001693A4", func_00169F94);
#endif

// NON_MATCHING: 128/142 differ, 23 relocs differ (size 0x238, game 0x248), 33 edits
#ifdef NON_MATCHING
extern "C" int func_0016A1DC(unsigned int arg0, int arg1, unsigned int arg2, float fparg0)
{
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    if (arg1 >= 9) {
        return 0;
    }
    const char *bone = D_002F1E38;
    int idx = func_001CBE38(&D_007812C0, arg2);
    DogActorStub_16A594 *actor = &D_006FE6A0[idx];
    int node = actor->getNodeIndexByName(bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    fparg0 += func_001D4A3C(&D_007812C0, arg2, 0);
    for (int i = 0; i < arg1; i++) {
        const char *name = D_00298DE8[i];
        int idx0 = func_001CBE38(&D_007812C0, arg0);
        unsigned int actorBase = idx0 * sizeof(DogActorStub_16A594) + (unsigned int)&D_006FBD80;
        actorBase += offsetof(MagSceneStub_169F94, m_actors);
        DogActorStub_16A594 *actor0 = (DogActorStub_16A594 *)actorBase;
        int node0 = actor0->getNodeIndexByName(name);
        actor0->vfunc17(mat, node0);
        pos1[0] = mat[3][0];
        pos1[1] = mat[3][1];
        pos1[2] = mat[3][2];
        if (func_00169A98(pos1, pos2, fparg0) != 0) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001693A4", func_0016A1DC);
#endif

extern "C" int func_0016A424(float (*arg0)[3], int arg1, unsigned int arg2, float fparg0)
{
    if (arg1 >= 9) {
        return 0;
    }
    const char *bone = D_002F1E38;
    int idx = func_001CBE38(&D_007812C0, arg2);
    DogActorStub_16A594 *actor = &D_006FE6A0[idx];
    int node = actor->getNodeIndexByName(bone);
    float pos[4];
    float mat[4][4];
    actor->vfunc17(mat, node);
    pos[0] = mat[3][0];
    pos[1] = mat[3][1];
    pos[2] = mat[3][2];
    fparg0 += func_001D4A3C(&D_007812C0, arg2, 0);
    for (int i = 0; i < arg1; i++) {
        if (func_00169A98(arg0[i], pos, fparg0) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" void func_0016A594(unsigned int arg0, float *arg1)
{
    int type = (arg0 >> 28) & 3;
    func_001D05F4(&D_007812C0, arg0, arg1);
    if (type == 1) {
        const char *bone = D_002F1E38;
        int idx = func_001CBE38(&D_007812C0, arg0);
        DogActorStub_16A594 *actor = &D_006FE6A0[idx];
        int node = actor->getNodeIndexByName(bone);
        float pos[4];
        float mat[4][4];
        actor->vfunc17(mat, node);
        pos[0] = mat[3][0];
        pos[1] = mat[3][1];
        pos[2] = mat[3][2];
        arg1[0] = pos[0];
        arg1[2] = pos[2];
    }
}

extern "C" void func_0016A6B4(float *arg0)
{
    int oid = D_007812C0.m_pc ? D_007812C0.m_pc->m_oid : 0;
    const char *bone = D_002F1E38;
    int idx = func_001CBE38(&D_007812C0, oid);
    DogActorStub_16A594 *actor = &D_006FE6A0[idx];
    int node = actor->getNodeIndexByName(bone);
    float mat[4][4];
    actor->vfunc17(mat, node);
    arg0[1] = 0.0f;
    arg0[0] = mat[3][0];
    arg0[2] = mat[3][2];
}

struct PcStub_16A7AC { char pad00[0x100]; int m_oid; };
struct GamManStub_16A7AC { char pad00[0x22094]; PcStub_16A7AC *m_dog; int getOid() { return m_dog ? m_dog->m_oid : 0; } };
extern "C" void func_0016A7AC(float *arg0)
{
    int oid = ((GamManStub_16A7AC *)&D_007812C0)->getOid();
    const char *bone = D_002F1E38;
    int idx = func_001CBE38(&D_007812C0, oid);
    DogActorStub_16A594 *actor = &D_006FE6A0[idx];
    int node = actor->getNodeIndexByName(bone);
    float mat[4][4];
    actor->vfunc17(mat, node);
    arg0[1] = 0.0f;
    arg0[0] = mat[3][0];
    arg0[2] = mat[3][2];
}

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E10);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E20);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E30);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E38);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E48);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E50);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E58);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E60);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E68);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E70);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E78);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E80);
