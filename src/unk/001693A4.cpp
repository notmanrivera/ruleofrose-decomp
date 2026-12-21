#include "include_asm.h"
#include "sdk/math.h"
#include "sdk/stddef.h"
#include "emy/emy.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "mag/magsystem.h"
#include "dog/dogactor.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"
#include "game/gamsnd.h"
#include "snd/sndman.h"
#include "mag/magscene.h"
#include "snd/rxmpeg.h"

struct SndMan;
struct EmyOutView;
struct SctCell;
extern "C" float func_001D4A3C(GamMan *, unsigned int, int *);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" int func_001CBE38(GamMan *, unsigned int oid) throw(); // nothrow here: see ASM_NOTHROW in ror.h
extern "C" int func_0022B3D8(void *, const char *) throw();
extern char D_002F1E10[];
extern char D_002F1E20[];
extern char D_002F1E30[];
extern char D_002F1E38[];
extern DogActor D_006FE6A0[];
extern MagScene D_006FBD80;

static inline DogActor *getSceneActor(MagScene *theScene, int theIdx)
{
    return &theScene->m_actor[theIdx];
}

// DogModel::getNodeIndexByName (dog/dogmodel.h) as the game inlined it here,
// with this file's copies of its assert strings (D_002F1E10..D_002F1E30).
static inline int getActorNodeIndex(DogActor *theActor, const char *p)
{
    if (!theActor->m_i3r_root) ror_assert(D_002F1E10, 0x131, D_002F1E20);
    if (!p) ror_assert(D_002F1E10, 0x131, D_002F1E30);
    return func_0022B3D8(theActor->m_i3r_root, p);
}
extern const char *D_00298DE8[];
extern "C" void func_001DB520(FCHRstat *, int, void *);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
extern "C" EmyMain *func_001636A4(EmyManager *, int);
extern "C" SctCell *func_001D7F48(GamMan *, float *, int);
extern "C" int func_001D81C4(GamMan *, int, int, int, int, int, int);   // game/gamstat.h
extern "C" void func_001D859C(GamTrg0 *, int);
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int func_0010423C(int theMin, int theMax);
extern "C" int func_00180CA8(SndMan *, int);
extern "C" int func_001D8778(GamTrg0 *, int);

extern int D_002F1DF0[];
extern "C" int func_001693A4(EmyOut *arg0)
{
    unsigned short n;
    func_001DA228((ACHRstat *)arg0->m_objStat, 0x5A, &n);
    if (n >= 6)
        n = 0;
    return D_002F1DF0[n];
}

extern "C" int func_001693EC(EmyOut *arg0, int arg1, int arg2, int arg3)
{
    int handle;
    int wait;
    int state;

    handle = arg0->m_voiceHandle;
    if (handle < 0) {
        wait = arg0->m_voiceWait - 1;
        arg0->m_voiceWait = wait;
        if (wait < 0) {
            arg0->m_voiceWait = func_0010423C(arg1, arg2);
            arg0->m_voiceHandle = func_001694CC(arg0, arg3);
            return 1;
        }
        goto done;
    }
    state = func_00180CA8(&D_007B2580, handle);
    if (state == -1) {
        arg0->m_voiceHandle = state;
    }
done:
    return 0;
}


void EmyOut::stopVoice()
{
    func_00180EA8(&D_007B2580, m_voiceHandle);
    m_voiceHandle = -1;
    m_voiceWait = func_0010423C(8, 0x18);
}


void EmyOut::setVoiceWait(int theWait)
{
    m_voiceWait = theWait;
}


extern "C" int func_001694CC(EmyOut *arg0, int arg1)
{
    EffVec4 pos;
    func_00166B74((EmyOut *)((EmyOutView *)arg0), &pos.x);
    EmyMain *owner = arg0->m_owner;
    pos.w = 0.0f;
    int oid = func_001665B8(owner, arg1);
    return func_001E4EBC(D_007812C0.getGamSnd(), oid, 0, &pos, 0);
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
            func_001D859C((GamTrg0 *)m_nodes[i], 3);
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
        func_001D859C((GamTrg0 *)*p, 3);
    *p = 0;
    m_count -= 1;
}

extern "C" int func_0016968C(EmyBrain *arg0, int arg1)
{
    int r = 0;
    int n = arg0->m_state;

    if (n == 0)
        return r;
    int v = (int)arg0->getNode(n);
    if (v == 0) {
        arg0->m_state = 0;
        return v;
    }
    v = func_001D8778((GamTrg0 *)v, arg1);
    if (v != 0)
        arg0->m_state = v;
    return v;
}

extern "C" int func_001696FC(EmyBrain *arg0, int arg1)
{
    int n = arg0->m_state;
    if (n == 0)
        return 0;
    int v = (int)arg0->getNode(n);
    if (v == 0) {
        arg0->m_state = 0;
        return v;
    }
    return func_001D8778((GamTrg0 *)v, arg1);
}

extern "C" int func_0016976C(const float *arg0, const float *arg1)
{
    SctCell *p0 = func_001D7F48(&D_007812C0, (float *)arg0, 0);
    SctCell *p1 = func_001D7F48(&D_007812C0, (float *)arg1, 0);
    if (p1 != 0 && p0 != 0) {
        int a = p0->m_id;
        int b = p1->m_id;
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

extern "C" int func_00169810(unsigned int arg0, unsigned int arg1)
{
    if (func_001D046C(&D_007812C0, arg1) != 0) {
        int idx1 = func_001CBE38(&D_007812C0, arg1);
        FCHRstat *obj = (FCHRstat *)D_007812C0.getObjStat(arg1);
        if (obj != 0 && func_001D1720(&D_007812C0, arg1, 0x04000000) == 0) {
            float vec[4];
            vec[0] = vec[1] = vec[2] = vec[3] = 0.0f;
            func_001DB520(obj, 5, vec);
            func_001DB520(obj, 6, vec);
            int idx0 = func_001CBE38(&D_007812C0, arg0);
            const char *bone = "p_hn_r";
            DogActor *actor0 = getSceneActor(&D_006FBD80, idx0);
            int node = getActorNodeIndex(actor0, bone);
            attachActor__9MagSystemiii(&D_006E9840, idx1, idx0, node);
            func_001D10D0(&D_007812C0, arg1, 0x04000000);
            func_00133144(&D_006FBD80, idx1, 2, 0, 0, arg1, 0.016666694f);
            EmyMain *emy = func_001636A4(&D_007B2140, arg0);
            if (func_001CBEDC(&D_007812C0, arg1) == 0xA2E) {
                emy->m_stateModes[0] = 0xA;
                emy->m_stateModes[2] = 0xB;
                emy->m_stateModes[11] = 0xE;
                emy->m_stateModes[12] = 0xF;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

float emyVecLength3(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

extern "C" void func_00169A68(float *arg0, float *arg1)
{
    sceVu0FVECTOR diff;
    sceVu0SubVector(diff, arg0, arg1);
    emyVecLength3(diff);
}

extern "C" int func_00169A98(const float *arg0, const float *arg1, float fparg0)
{
    int ret = 0;
    float dx = arg0[0] - arg1[0];
    if (dx < 0.0f) {
        dx = -dx;
    }
    float dz = arg0[2] - arg1[2];
    if (dz < 0.0f) {
        dz = -dz;
    }
    if (dx < fparg0 && dz < fparg0) {
        fparg0 *= fparg0;
        if ((dx * dx + dz * dz) < fparg0) {
            ret = 1;
        }
    }
    return ret;
}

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

// NON_MATCHING: 8/250 differ, 28 edits
#ifdef NON_MATCHING
#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
#include "unk/00106658.h"
extern "C" float func_0026CB00(float, float);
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

extern "C" int func_00169BAC(float farg0, float farg1, int arg2, unsigned int arg3, ACHRstat *arg4)
{
    const char *bone = D_002F1E38;
    UtlVector pos2;
    UtlVector pos1;
    int id;
    float mat[4][4];
    int ret = 0;
    int idx = func_001CBE38(&D_007812C0, arg3);
    MagScene *scene = &D_006FBD80;
    DogActor *actor = getSceneActor(scene, idx);
    int node = getActorNodeIndex(actor, bone);
    float yaw;
    float rot;
    float ang;

    actor->vfunc17(mat, node);
    register float coord PS2_REG("$f0") = mat[3][0];
    pos1.x = coord;
    pos1.z = mat[3][2];
    coord = mat[3][1];
    pos1.y = coord;
    func_001DA228(arg4, 1, &id);
    idx = func_001CBE38(&D_007812C0, id);
    actor = getSceneActor(scene, idx);
    node = getActorNodeIndex(actor, bone);
    actor->vfunc17(mat, node);
    const UtlVector &target = pos1;
    UtlVector *pPos2 = &pos2;
    register float x PS2_REG("$f2") = mat[3][0];
    register float y PS2_REG("$f1") = mat[3][1];
    pPos2->x = x;
    pos2.y = y;
    register const float *hitTarget PS2_REG("$5") = &target.x;
    pos2.z = mat[3][2];
    register const float *hitPos PS2_REG("$4") = &pPos2->x;
    if (func_00169A98(hitPos, hitTarget, farg0) != 0) {
        if (arg2 == 0) {
            ret = 1;
        } else {
            register float tx PS2_REG("$f0") = target.x;
            float sx = pPos2->x;
            float tz = target.z;
            float sz = pPos2->z;
            register float dx PS2_REG("$f12") = tx - sx;
            register float dz PS2_REG("$f13") = tz - sz;
            yaw = func_0026CB00(dx, dz);
            rot = getSceneActor(scene, func_001CBE38(&D_007812C0, id))->func_0010A650();
            ang = ABS_F(wrap_angle(yaw - rot));
            if (ang < farg1) {
                ret = 1;
            }
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001693A4", func_00169BAC);
#endif

// NON_MATCHING: 76/145 differ, 11 relocs differ (size 0x244, game 0x248), 20 edits
#ifdef NON_MATCHING
extern "C" int func_00169F94(unsigned int arg0, int arg1, unsigned int arg2, float fparg0)
{
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    if (arg1 >= 9) {
        return 0;
    }
    MagScene *scene = &D_006FBD80;
    const char *bone = D_002F1E38;
    int idx = func_001CBE38(&D_007812C0, arg2);
    DogActor *actor = getSceneActor(scene, idx);
    int node = getActorNodeIndex(actor, bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    fparg0 += func_001D4A3C(&D_007812C0, arg2, 0);
    for (int i = 0; i < arg1; i++) {
        const char *name = D_00298DE8[i];
        float *pPos = pos1;
        DogActor *actor0 = getSceneActor(scene, func_001CBE38(&D_007812C0, arg0));
        int node0 = getActorNodeIndex(actor0, name);
        actor0->vfunc17(mat, node0);
        pPos[0] = mat[3][0];
        pos1[1] = mat[3][1];
        pos1[2] = mat[3][2];
        if (func_00169B0C(pPos, pos2, fparg0) != 0) {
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
    DogActor *actor = &D_006FE6A0[idx];
    int node = getActorNodeIndex(actor, bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    fparg0 += func_001D4A3C(&D_007812C0, arg2, 0);
    for (int i = 0; i < arg1; i++) {
        const char *name = D_00298DE8[i];
        int idx0 = func_001CBE38(&D_007812C0, arg0);
        unsigned int actorBase = idx0 * sizeof(DogActor) + (unsigned int)&D_006FBD80;
        actorBase += offsetof(MagScene, m_actor);
        DogActor *actor0 = (DogActor *)actorBase;
        int node0 = getActorNodeIndex(actor0, name);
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
    DogActor *actor = &D_006FE6A0[idx];
    int node = getActorNodeIndex(actor, bone);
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
        DogActor *actor = &D_006FE6A0[idx];
        int node = getActorNodeIndex(actor, bone);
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
    DogActor *actor = &D_006FE6A0[idx];
    int node = getActorNodeIndex(actor, bone);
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
    DogActor *actor = &D_006FE6A0[idx];
    int node = getActorNodeIndex(actor, bone);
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
