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
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" int gamGetChrID(GamMan *, unsigned int oid) throw(); // nothrow here: see ASM_NOTHROW in ror.h
extern "C" int i3rRootGetNodeIndexByName(void *, const char *) throw();
extern char D_002F1E10[];
extern char D_002F1E20[];
extern char D_002F1E30[];
extern char D_002F1E38[];

static inline DogActor *getSceneActor(MagScene *theScene, int theIdx)
{
    return &theScene->m_actor[theIdx];
}

// DogModel::getNodeIndexByName (dog/dogmodel.h) as the game inlined it here,
// with this file's copies of its assert strings (D_002F1E10..D_002F1E30).
static inline int getActorNodeIndex(DogActor *theActor, const char *nodeName)
{
    if (!theActor->m_i3r_root) ror_assert(D_002F1E10, 0x131, D_002F1E20);
    if (!nodeName) ror_assert(D_002F1E10, 0x131, D_002F1E30);
    return i3rRootGetNodeIndexByName(theActor->m_i3r_root, nodeName);
}
extern const char *s_emyWeaponHitNodes[];
extern "C" void fchrSetValue(FCHRstat *, int, void *);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
extern "C" EmyMain *emyManFind(EmyManager *, int);
extern "C" SctCell *gamFindSectorAt(GamMan *, float *, int);
extern "C" int gamGetPathLength(GamMan *, int, int, int, int, int, int);   // game/gamstat.h
extern "C" void valueTableDtor(GamValueTable *, int);
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern "C" int utlRandRange(int theMin, int theMax);
extern "C" int sndSeGetState(SndMan *, int);
extern "C" int valueTableGet(GamValueTable *, int);

extern int D_002F1DF0[];
extern "C" int func_001693A4(EmyOut *view)
{
    unsigned short voiceKind;
    achrGetValue((ACHRstat *)view->m_objStat, 0x5A, &voiceKind);
    if (voiceKind >= 6)
        voiceKind = 0;
    return D_002F1DF0[voiceKind];
}

extern "C" int emyTickVoice(EmyOut *view, int minWait, int maxWait, int soundId)
{
    int handle;
    int wait;
    int state;

    handle = view->m_voiceHandle;
    if (handle < 0) {
        wait = view->m_voiceWait - 1;
        view->m_voiceWait = wait;
        if (wait < 0) {
            view->m_voiceWait = utlRandRange(minWait, maxWait);
            view->m_voiceHandle = emyOutPlaySound(view, soundId);
            return 1;
        }
        goto done;
    }
    state = sndSeGetState(&g_sndMan, handle);
    if (state == -1) {
        view->m_voiceHandle = state;
    }
done:
    return 0;
}


void EmyOut::stopVoice()
{
    sndSeStop(&g_sndMan, m_voiceHandle);
    m_voiceHandle = -1;
    m_voiceWait = utlRandRange(8, 0x18);
}


void EmyOut::setVoiceWait(int theWait)
{
    m_voiceWait = theWait;
}


extern "C" int emyOutPlaySound(EmyOut *view, int soundKind)
{
    EffVec4 pos;
    emyOutGetPos((EmyOut *)((EmyOutView *)view), &pos.x);
    EmyMain *owner = view->m_owner;
    pos.w = 0.0f;
    int oid = emyGetSoundNo(owner, soundKind);
    return gamSndPlaySeAt(g_gamMan.getGamSnd(), oid, 0, &pos, 0);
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
            valueTableDtor((GamValueTable *)m_nodes[i], 3);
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
    void **nodeSlot = (void **)nodes + theRow;
    if (*nodeSlot != 0)
        valueTableDtor((GamValueTable *)*nodeSlot, 3);
    *nodeSlot = 0;
    m_count -= 1;
}

extern "C" int brainTake(EmyBrain *brain, int key)
{
    int zeroRet = 0;
    int stateId = brain->m_state;

    if (stateId == 0)
        return zeroRet;
    int nodePtr = (int)brain->getNode(stateId);
    if (nodePtr == 0) {
        brain->m_state = 0;
        return nodePtr;
    }
    nodePtr = valueTableGet((GamValueTable *)nodePtr, key);
    if (nodePtr != 0)
        brain->m_state = nodePtr;
    return nodePtr;
}

extern "C" int brainPeek(EmyBrain *brain, int key)
{
    int stateId = brain->m_state;
    if (stateId == 0)
        return 0;
    int nodePtr = (int)brain->getNode(stateId);
    if (nodePtr == 0) {
        brain->m_state = 0;
        return nodePtr;
    }
    return valueTableGet((GamValueTable *)nodePtr, key);
}

extern "C" int emyHasPath(const float *fromPos, const float *toPos)
{
    SctCell *fromCell = gamFindSectorAt(&g_gamMan, (float *)fromPos, 0);
    SctCell *toCell = gamFindSectorAt(&g_gamMan, (float *)toPos, 0);
    if (toCell != 0 && fromCell != 0) {
        int fromId = fromCell->m_id;
        int toId = toCell->m_id;
        if (fromId == toId) {
            return 1;
        }
        if (gamGetPathLength(&g_gamMan, fromId, toId, 0, 0, 0, 0) != 0) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1DF0);

extern "C" int emyHoldItem(unsigned int holderOid, unsigned int itemOid)
{
    if (gamExists(&g_gamMan, itemOid) != 0) {
        int idx1 = gamGetChrID(&g_gamMan, itemOid);
        FCHRstat *obj = (FCHRstat *)g_gamMan.getObjStat(itemOid);
        if (obj != 0 && gamCheckObjFlag(&g_gamMan, itemOid, 0x04000000) == 0) {
            float vec[4];
            vec[0] = vec[1] = vec[2] = vec[3] = 0.0f;
            fchrSetValue(obj, 5, vec);
            fchrSetValue(obj, 6, vec);
            int idx0 = gamGetChrID(&g_gamMan, holderOid);
            const char *bone = "p_hn_r";
            DogActor *actor0 = getSceneActor(&g_magSystem.m_scene, idx0);
            int node = getActorNodeIndex(actor0, bone);
            attachActor__9MagSystemiii(&g_magSystem, idx1, idx0, node);
            gamSetObjFlag(&g_gamMan, itemOid, 0x04000000);
            scenePlayMotion(&g_magSystem.m_scene, idx1, 2, 0, 0, itemOid, 0.016666694f);
            EmyMain *emy = emyManFind(&g_emyManager, holderOid);
            if (gamGetUid(&g_gamMan, itemOid) == 0xA2E) {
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

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E10);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E20);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E30);

INCLUDE_RODATA("asm/nonmatchings/unk/001693A4", D_002F1E38);

float emyVecLength3(float *vec)
{
    return sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
}

extern "C" void emyDistance(float *lhs, float *rhs)
{
    sceVu0FVECTOR diff;
    sceVu0SubVector(diff, lhs, rhs);
    emyVecLength3(diff);
}

extern "C" int isNearXZ(const float *posA, const float *posB, float fparg0)
{
    int nearFlag = 0;
    float diffX = posA[0] - posB[0];
    if (diffX < 0.0f) {
        diffX = -diffX;
    }
    float diffZ = posA[2] - posB[2];
    if (diffZ < 0.0f) {
        diffZ = -diffZ;
    }
    if (diffX < fparg0 && diffZ < fparg0) {
        fparg0 *= fparg0;
        if ((diffX * diffX + diffZ * diffZ) < fparg0) {
            nearFlag = 1;
        }
    }
    return nearFlag;
}

extern "C" int isNearXZHeight(const float *posA, const float *posB, float fparg0)
{
    int nearFlag = 0;
    float diffX = posA[0] - posB[0];
    if (diffX < 0.0f) {
        diffX = -diffX;
    }
    float diffY = posA[1] - posB[1];
    if (diffY < 0.0f) {
        diffY = -diffY;
    }
    float diffZ = posA[2] - posB[2];
    if (diffZ < 0.0f) {
        diffZ = -diffZ;
    }
    if (diffX < fparg0 && diffZ < fparg0) {
        fparg0 *= fparg0;
        if ((diffX * diffX + diffZ * diffZ) < fparg0 && diffY < 100.0f) {
            nearFlag = 1;
        }
    }
    return nearFlag;
}

#define ABS_F(x) ((x) < 0.0f ? -(x) : (x))
#include "unk/00106658.h"
extern "C" float atan2f(float, float);
static inline float wrap_angle(float angle)
{
    if (angle < -3.14159265358979323846) {
        angle += 2.0 * 3.14159265358979323846;
    }
    if (angle > 3.14159265358979323846) {
        angle -= 2.0 * 3.14159265358979323846;
    }
    return angle;
}

extern "C" int emyIsNearAhead(float farg0, float farg1, int checkAngle, unsigned int targetOid, ACHRstat *stat)
{
    const char *bone = D_002F1E38;
    UtlVector pos2;
    UtlVector pos1;
    const UtlVector &target = pos1;
    int ownerOid;
    float mat[4][4];
    int isNear = 0;
    int idx = gamGetChrID(&g_gamMan, targetOid);
    MagScene *scene = &g_magSystem.m_scene;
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
    achrGetValue(stat, 1, &ownerOid);
    idx = gamGetChrID(&g_gamMan, ownerOid);
    actor = getSceneActor(scene, idx);
    node = getActorNodeIndex(actor, bone);
    actor->vfunc17(mat, node);
    UtlVector *pPos2 = &pos2;
    register float x PS2_REG("$f2") = mat[3][0];
    register float y PS2_REG("$f1") = mat[3][1];
    pPos2->x = x;
    pos2.y = y;
    register const float *hitTarget PS2_REG("$5") = &target.x;
    pos2.z = mat[3][2];
    register const float *hitPos PS2_REG("$4") = &pPos2->x;
    if (isNearXZ(hitPos, hitTarget, farg0) != 0) {
        if (checkAngle == 0) {
            isNear = 1;
        } else {
            register float targetX PS2_REG("$f0") = target.x;
            float srcX = pPos2->x;
            float targetZ = target.z;
            float srcZ = pPos2->z;
            register float deltaX PS2_REG("$f12") = targetX - srcX;
            register float deltaZ PS2_REG("$f13") = targetZ - srcZ;
            yaw = atan2f(deltaX, deltaZ);
            rot = getSceneActor(scene, gamGetChrID(&g_gamMan, ownerOid))->getCurRotY();
            ang = ABS_F(wrap_angle(yaw - rot));
            if (ang < farg1) {
                isNear = 1;
            }
        }
    }
    return isNear;
}

extern "C" int emyWeaponHits(unsigned int attackerOid, int nodeCount, unsigned int targetOid, float fparg0)
{
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    if (nodeCount >= 9) {
        return 0;
    }
    const char *bone = D_002F1E38;
    int idx = gamGetChrID(&g_gamMan, targetOid);
    DogActor *actor = g_magSystem.m_scene.getActor(idx);
    int node = getActorNodeIndex(actor, bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    fparg0 += gamGetRadius(&g_gamMan, targetOid, 0);
    for (int i = 0; i < nodeCount; i++) {
        const char *name = s_emyWeaponHitNodes[i];
        float *pPos = pos1;
        DogActor *actor0 = g_magSystem.m_scene.getActor(gamGetChrID(&g_gamMan, attackerOid));
        int node0 = getActorNodeIndex(actor0, name);
        actor0->vfunc17(mat, node0);
        pPos[0] = mat[3][0];
        pos1[1] = mat[3][1];
        pos1[2] = mat[3][2];
        if (isNearXZHeight(pPos, pos2, fparg0) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int emyWeaponHitsXZ(unsigned int attackerOid, int nodeCount, unsigned int targetOid, float fparg0)
{
    float pos2[4];
    float pos1[4];
    float mat[4][4];
    if (nodeCount >= 9) {
        return 0;
    }
    const char *bone = D_002F1E38;
    int idx = gamGetChrID(&g_gamMan, targetOid);
    DogActor *actor = g_magSystem.m_scene.getActor(idx);
    int node = getActorNodeIndex(actor, bone);
    actor->vfunc17(mat, node);
    pos2[0] = mat[3][0];
    pos2[1] = mat[3][1];
    pos2[2] = mat[3][2];
    fparg0 += gamGetRadius(&g_gamMan, targetOid, 0);
    for (int i = 0; i < nodeCount; i++) {
        const char *name = s_emyWeaponHitNodes[i];
        float *pPos = pos1;
        DogActor *actor0 = g_magSystem.m_scene.getActor(gamGetChrID(&g_gamMan, attackerOid));
        int node0 = getActorNodeIndex(actor0, name);
        actor0->vfunc17(mat, node0);
        pPos[0] = mat[3][0];
        pos1[1] = mat[3][1];
        pos1[2] = mat[3][2];
        if (isNearXZ(pPos, pos2, fparg0) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int emyPointsHit(float (*points)[3], int pointCount, unsigned int targetOid, float fparg0)
{
    if (pointCount >= 9) {
        return 0;
    }
    const char *bone = D_002F1E38;
    int idx = gamGetChrID(&g_gamMan, targetOid);
    DogActor *actor = &g_magSystem.m_scene.m_actor[idx];
    int node = getActorNodeIndex(actor, bone);
    float pos[4];
    float mat[4][4];
    actor->vfunc17(mat, node);
    pos[0] = mat[3][0];
    pos[1] = mat[3][1];
    pos[2] = mat[3][2];
    fparg0 += gamGetRadius(&g_gamMan, targetOid, 0);
    for (int i = 0; i < pointCount; i++) {
        if (isNearXZ(points[i], pos, fparg0) != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" void gamGetBodyPos(unsigned int oid, float *outPos)
{
    int type = (oid >> 28) & 3;
    gamGetPos(&g_gamMan, oid, outPos);
    if (type == 1) {
        const char *bone = D_002F1E38;
        int idx = gamGetChrID(&g_gamMan, oid);
        DogActor *actor = &g_magSystem.m_scene.m_actor[idx];
        int node = getActorNodeIndex(actor, bone);
        float pos[4];
        float mat[4][4];
        actor->vfunc17(mat, node);
        pos[0] = mat[3][0];
        pos[1] = mat[3][1];
        pos[2] = mat[3][2];
        outPos[0] = pos[0];
        outPos[2] = pos[2];
    }
}

extern "C" void gamGetPcBodyPos(float *outPos)
{
    int oid = g_gamMan.m_pc ? g_gamMan.m_pc->m_oid : 0;
    const char *bone = D_002F1E38;
    int idx = gamGetChrID(&g_gamMan, oid);
    DogActor *actor = &g_magSystem.m_scene.m_actor[idx];
    int node = getActorNodeIndex(actor, bone);
    float mat[4][4];
    actor->vfunc17(mat, node);
    outPos[1] = 0.0f;
    outPos[0] = mat[3][0];
    outPos[2] = mat[3][2];
}

extern "C" void gamGetDogBodyPos(float *outPos)
{
    ACHRstat *dog = g_gamMan.getDogPtr();
    int oid = dog ? dog->getOID() : 0;
    const char *bone = D_002F1E38;
    int idx = gamGetChrID(&g_gamMan, oid);
    DogActor *actor = &g_magSystem.m_scene.m_actor[idx];
    int node = getActorNodeIndex(actor, bone);
    float mat[4][4];
    actor->vfunc17(mat, node);
    outPos[1] = 0.0f;
    outPos[0] = mat[3][0];
    outPos[2] = mat[3][2];
}
