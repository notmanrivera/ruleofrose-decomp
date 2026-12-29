#include "ror.h"
#include "include_asm.h"
#include "emy/emy.h"
#include "game/gamsnd.h"
extern const char D_002E5728[];
extern const char D_002E5878[];
extern int D_007A329C;
extern int D_007A32CC;
extern const char D_002E5738[];
extern const char D_002E57A8[];
#undef ASSERT_FILE
#define ASSERT_FILE D_002E5728
extern const char D_002E5728[];
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "dog/dogentity.h"
#include "utl/utlfind.h"
struct Vec4_2DC0 {
    float x, y, z, w;
    Vec4_2DC0() { x = y = z = 0.0f; w = 1.0f; }
} __attribute__((aligned(16)));
extern char s_utlDoorStateOneArg;
extern char s_utlDoorStateTwoArg;
extern "C" int gamQueryDoor(GamMan *, int, int, void *, void *);
extern "C" float vecDist__FPCfT0(const float *, const float *);
static inline void wrapAngle_2DC0(float *theAng)
{
    if (*theAng < -3.141593f) {
        *theAng += 6.283186f;
    } else if (*theAng >= 3.141593f) {
        *theAng -= 6.283186f;
    }
}
#include "dog/dogactor.h"
extern DogActor D_006FE6A0[];    // unk/001D1BEC.h (whose mag/ chain moves utlGetBodyPos)
extern "C" int i3rRootGetNodeIndexByName(void *theRoot, const char *theName);
extern const char D_002E57C8[];
extern const char D_002E57D8[];
extern const char D_002E57E8[];
extern const char D_002E57F8[];
extern const char D_002E5800[];
// DogModel::getNodeIndexByName (dog/dogmodel.h:305), with this file's copies
// of its assert strings.
static inline int getNodeIndexByName_3510(DogActor *self, const char *nodeName)
{
    if (!self->m_i3r_root) ror_assert(D_002E57D8, 0x131, D_002E57E8);
    if (!nodeName) ror_assert(D_002E57D8, 0x131, D_002E57F8);
    return i3rRootGetNodeIndexByName(self->m_i3r_root, nodeName);
}
extern const char D_002E5808[];
extern const char D_002E5830[];
#include "utl/utlenemy.h"
extern const char D_002E57B8[];
#include "utl/utlgame.h"
extern "C" int gamGetValue(GamMan *, unsigned int, int, void *);   // unk/001D1BEC.h
static inline GamUnqMan *gamSub22220() { GamMan *gamMan = &g_gamMan; return gamMan->getUnqMan(); }
#include "game/gamflags.h"
struct TblSound {
    int m_oid;
    int m_alias;
    int m_tag;
    const char *m_name;
};
extern TblSound tbl_sound[];
extern "C" int utlPlaySound(int theN, int theFade, EffVec4 *thePos);   // utl/utlgame.h
extern "C" int utlGetSoundId(unsigned int theN);
static inline char *getSnd(GamMan *gamMan) { return (char *)gamMan->m_snd; }
extern "C" void taskAddFrameFunc(int theOID, int theFade);
extern "C" int utlRandRange(int theMin, int theMax);
extern "C" unsigned long long utlFindFchr(float *theOut, int theA);
extern "C" unsigned long long utlFindAVFchr(float *theOut, unsigned int theA);

extern "C" int utlGetModelNo(unsigned short theA)
{
    int modelNo;

    unqGetValue((GamUnqMan *)(gamSub22220()), theA, 0xF, &modelNo);
    return (unsigned short)modelNo;
}

extern "C" const char *utlGetSoundName(int theN)
{
  int alias = tbl_sound[theN].m_alias;
  int sndNo = theN;
  if (alias >= 0)
  {
    sndNo = alias;
    (tbl_sound[sndNo].m_tag == sndNo) ? ((void) 0) : (ror_assert(D_002E5728, 325, D_002E5738));
  }
  return tbl_sound[sndNo].m_name;
}


extern "C" int utlPlaySe(int theOID, EffVec4 *thePos)
{
    if (thePos) {
        gamSndPlaySeAt((GamSndMan *)(getSnd(&g_gamMan)), theOID, 1, thePos, 0);
    } else {
        gamSndPlaySeAt((GamSndMan *)(getSnd(&g_gamMan)), theOID, 1, 0, 0);
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}


INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5728);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5738);

extern "C" int utlGetSoundId(unsigned int theN)
{
  if (theN >= 200)
  {
    return 0;
  }
  {
    (tbl_sound[theN].m_tag == theN) ? ((void) 0) : (ror_assert(D_002E5728, 356, "tbl_sound[theN].m_tag == theN"));
    unsigned int sndNo = theN;
    if (tbl_sound[theN].m_alias >= 0)
    {
      sndNo = tbl_sound[theN].m_alias;
      if (((!tbl_sound) && (!tbl_sound)) && (!tbl_sound))
      {
      }
      (tbl_sound[sndNo].m_tag == sndNo) ? ((void) 0) : (ror_assert(D_002E5728, 379, D_002E5738));
    }
    int oid = tbl_sound[sndNo].m_oid;
    if (tbl_sound)
    {
      (oid != 0) ? ((void) 0) : (ror_assert(D_002E5728, 388, "oid != 0"));
      return oid;
    }
    else
    {
      (oid != 0) ? ((void) 0) : (ror_assert(D_002E5728, 388, "oid != 0"));
      return oid;
    }
  }
}


// Returns nothing although it is an int: the calls are not sibling calls.
extern "C" int utlPlaySound(int theN, int theFade, EffVec4 *thePos)
{
    int oid = utlGetSoundId(theN);
    if (oid) {
        if (thePos) {
            gamSndPlaySeAt((GamSndMan *)(getSnd(&g_gamMan)), oid, 1, thePos, 0);
        } else if (theFade > 0) {
            taskAddFrameFunc(oid, theFade);
        } else {
            gamSndPlaySeAt((GamSndMan *)(getSnd(&g_gamMan)), oid, 1, 0, 0);
        }
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}


extern "C" void utlPlaySoundOnce(int theN)
{
    int oid = utlGetSoundId(theN);

    if (oid == 0) return;
    if (gamSndSeMessage((GamSndMan *)(getSnd(&g_gamMan)), oid, 0x16, 0) != 0) return;
    {
        gamSndPlaySeAt((GamSndMan *)(getSnd(&g_gamMan)), oid, 1, 0, 0);
    }
}


extern "C" int utlStopSound(int theN)
{
    int oid = utlGetSoundId(theN);

    if (oid && gamSndSeMessage((GamSndMan *)(getSnd(&g_gamMan)), oid, 0x16, 0) != 0) {
        gamSndSeMessage((GamSndMan *)(getSnd(&g_gamMan)), oid, 1, 0);
    }
#ifdef AVOID_UB
    return 0;                       // the original returns nothing here
#endif
}


extern "C" int utlPlaySoundChance(int theN, int theLimit, int theMax)
{
    if (utlRandRange(0, theMax) < theLimit) {
        utlPlaySound(theN, 0, 0);
        return 1;
    }
    return 0;
}


extern "C" void utlPlaySound2(int theA, int theB)
{
    if (utlRandRange(0, 200) < 100) {
        utlPlaySound(theA, 0, 0);
        return;
    }
    utlPlaySound(theB, 0, 0);
}


extern "C" void utlPlaySound3(int theA, int theB, int theC)
{
    int roll = utlRandRange(0, 300);
    if (roll < 100) {
        utlPlaySound(theA, 0, 0);
        return;
    }
    if (roll < 200) {
        utlPlaySound(theB, 0, 0);
        return;
    }
    utlPlaySound(theC, 0, 0);
}


extern "C" void utlPlaySound4(int theA, int theB, int theC, int theD)
{
    int roll = utlRandRange(0, 400);
    if (roll < 100) {
        utlPlaySound(theA, 0, 0);
        return;
    }
    if (roll < 200) {
        utlPlaySound(theB, 0, 0);
        return;
    }
    if (roll < 300) {
        utlPlaySound(theC, 0, 0);
        return;
    }
    utlPlaySound(theD, 0, 0);
}


extern "C" void utlGetPos(DogVector *theOut, int theA)
{
    gamGetPos(&g_gamMan, theA, (float *)theOut);
}


extern "C" int utlIsEnemyInDamage(int theOID)
{
#line 575
    ASSERT_S(theOID != 0, D_002E57A8);
    return emyManIsInDamage(&g_emyManager, theOID);
}


extern "C" int utlCanBeBitten(int theOID)
{
#line 584
    ASSERT_S(theOID != 0, D_002E57A8);
    return emyManCanBeBitten(&g_emyManager, theOID);
}


extern "C" unsigned long long utlFindAny(float *theOut, int *theList, int theNum)
{
    for (int i = 0; i < theNum; i++) {
        unsigned long long foundObj = utlFindFchr(theOut, theList[i]);
        if (foundObj) {
            return foundObj;
        }
        foundObj = utlFindAVFchr(theOut, theList[i]);
        if (foundObj) {
            return foundObj;
        }
    }
    return 0;
}


// The handle is the object's id with its key in the upper word. The two
// casts differ: written the same, gcse would share the shift.
extern "C" unsigned long long utlFindAVFchr(float *theOut, unsigned int theA)
{
    unsigned long long foundObj = 0;
    int found = 0;
    Vec4_2DC0 pos;
    GamList<ObjStat *> *list = g_gamMan.getAVFchrListPtr();

    for (GamList<ObjStat *>::iterator it = list->begin(); it != list->end(); it++) {
        if (theA == (*it)->getUID()) {
            if (utlCheckUidFlag2(theA) != 0) {
                fchrGetPos(*it, &pos.x);
                foundObj = (unsigned int)(*it)->getOID() | ((unsigned long long)(int)theA << 32);
                found = 1;
            } else {
                fchrGetPos(*it, theOut);
                return (unsigned int)(*it)->getOID() | ((unsigned long long)theA << 32);
            }
        }
    }
    if (found) {
        *(u_long128 *)theOut = *(u_long128 *)&pos;
        return foundObj;
    }
    return 0;
}

extern "C" ObjStat *utlFindVFchr(int theUid)
{
    GamList<ObjStat *> *list = g_gamMan.getVFchrListPtr();

    for (GamList<ObjStat *>::iterator it = list->begin(); it != list->end(); it++) {
        ObjStat *obj = *it;
        if (theUid == obj->getUID()) {
            return obj;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E57A8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E57B8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E57C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E57D8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E57E8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E57F8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5800);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5808);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5830);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5878);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", s_utlDoorStateOneArg);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", s_utlDoorStateTwoArg);

extern "C" int utlFindDoor(UtlFindInfo *theOut, int theA, int theB, const float *thePos)
{
    // the space key: rodata 0x2E588C (splat put it in this function's .s)
    static const int D_002E588C = ' ';
    float best = 1000000.0f;
    GamList<FCHRstat *>::iterator end = g_gamMan.getFchrListPtr()->end();
    GamList<FCHRstat *>::iterator it = g_gamMan.getFchrListPtr()->begin();

    for (; it != end; it++) {
        if ((((unsigned int)(*it)->getOID() >> 0x17) & 0x1F) != 9) {
            continue;
        }
        int kind;
        int ids[2];

        fchrGetValue(*it, 0x41, &kind);
        gamQueryDoor(&g_gamMan, kind, 0xC, ids, 0);
        if (!((theA == ids[0] && theB == ids[1]) ||
              (theA == ids[1] && theB == ids[0]))) {
            continue;
        }
        Vec4_2DC0 pos;
        float *posPtr = &pos.x;
        fchrGetPos(*it, posPtr);
        float dist = vecDist__FPCfT0(posPtr, thePos);
        if (dist >= best) {
            continue;
        }
        best = dist;
        *(u_long128 *)&theOut->m_pos = *(u_long128 *)posPtr;
        float rot[4];
        (*it)->getRotParam(rot);
        theOut->m_ang = rot[1];
        wrapAngle_2DC0(&theOut->m_ang);
        theOut->m_oid = ids[0];
        theOut->m_uid = ids[1];
        theOut->m_obj = *it;
        if (gamQueryDoor(&g_gamMan, kind, 2, &s_utlDoorStateOneArg, 0)) {
            theOut->m_state = 1;
        } else if (gamQueryDoor(&g_gamMan, kind, 2, &s_utlDoorStateTwoArg, 0)) {
            theOut->m_state = 2;
        } else if (gamQueryDoor(&g_gamMan, kind, 2, (void *)&D_002E588C, 0)) {
            theOut->m_state = 3;
            theOut->m_ang += 3.141593f;
            while (theOut->m_ang < -3.141593f) {
                theOut->m_ang += 6.283186f;
            }
            while (theOut->m_ang >= 3.141593f) {
                theOut->m_ang -= 6.283186f;
            }
        } else {
            theOut->m_state = 0;
        }
    }
    return best < 1000000.0f;
}

extern "C" unsigned long long utlFindFchr(float *theOut, int theA)
{
    GamList<FCHRstat *> *list = g_gamMan.getFchrListPtr();

    for (GamList<FCHRstat *>::iterator it = list->begin(); it != list->end(); it++) {
        if (theA == (*it)->getUID()) {
            if (utlCheckUidFlag2(theA) == 0) {
                fchrGetPos(*it, theOut);
                return (unsigned int)(*it)->getOID() | ((unsigned long long)theA << 32);
            }
        }
    }
    return 0;
}

extern "C" int utlGetItemSmells(int *theOut, int theMax, int theA)
{
    short smellVal;
    int id = theA & 0xFFFF;
#line 797
    ASSERT_S(theMax >= 4, D_002E57B8);

    unqGetValue((GamUnqMan *)(gamSub22220()), id, 0x10, &smellVal);
    theOut[0] = smellVal;
    unqGetValue((GamUnqMan *)(gamSub22220()), id, 0x11, &smellVal);
    theOut[1] = smellVal;
    unqGetValue((GamUnqMan *)(gamSub22220()), id, 0x12, &smellVal);
    theOut[2] = smellVal;

    if ((theA >> 9) != 6) {
        theOut[3] = theA;
        return 4;
    }
    theOut[3] = -1;
    return 3;
}

extern "C" void utlTakeItem(int theA)
{
    GamMan *gamMan = &g_gamMan;
    int itemId = 0;

    gamGetValue(gamMan, theA, 2, &itemId);
    gamAddItem(gamMan, (unsigned short)itemId, 0);
    gamRemoveObject(gamMan, theA);
}

extern "C" int utlGetItemClass(unsigned int oid)
{
    int objType = (oid >> 0x17) & 0x1F;

    if (objType == 5) {
        return 1;
    }
    return objType == 6 ? 2 : 0;
}

extern "C" void utlSetUidFlag2(unsigned short theA)
{
    unqSetFlag(gamSub22220(), theA, 2);
}

extern "C" int utlCheckUidFlag2(int theA)
{
    register int result PS2_REG("$2") = unqCheckFlag(gamSub22220(), (unsigned short)theA, 2);
    return result;
}

extern "C" void utlShowItemObject(int theA)
{
    gamShowItemObject(&g_gamMan, theA);
}

extern "C" int utlExists(int oid)
{
    return gamExists(&g_gamMan, oid);
}

extern "C" int func_0010346C()
{
    if (g_magGameBits->m_flags & 4) {
        return 1;
    }
    return 0;
}

extern "C" int utlIsVibrationEnabled()
{
    int state = 0;

    gamQuery(&g_gamMan, 0x12, &state);
    return state != 0;
}

extern "C" int utlGetMapNo()
{
    int mapNo;

    gamQuery(&g_gamMan, 5, &mapNo);
    return mapNo;
}

extern "C" short utlGetChrID(int theA)
{
    return gamGetChrID(&g_gamMan, theA);
}

extern "C" float utlGetBodyPos(void *theOut, int theId, int theFlag)
{
    int id = (short)gamGetChrID(&g_gamMan, theId);
    float radius = 0.0f;
    if ((unsigned int)id < 0x80U) {
        DogActor *actor = &D_006FE6A0[id];
        int nodeIdx = getNodeIndexByName_3510(actor, D_002E57C8);
#line 931
        ASSERT_S(nodeIdx >= 0, D_002E5800);
        actor->vfunc18(*(DogVector *)theOut, nodeIdx);
        if (theFlag) {
            radius = emyManGetBodyRadius(&g_emyManager, theId);
        } else {
            radius = emyManGetAimRadius(&g_emyManager, theId);
        }
    }
    return radius;
}

extern "C" int utlPickNearestEnemy(UtlEnemyInfoBuf &theInfo, float theR)
{
#line 967
    ASSERT_S(-3.141593039035797f <= theR && theR < 3.141593039035797f, D_002E5808);
#line 968
    ASSERT_S(0 <= theInfo.m_count && theInfo.m_count <= UtlEnemyInfoBuf::MAX_INFO, D_002E5830);

    int count = theInfo.m_count;
    if (count <= 0) {
        return -1;
    }
    if (count == 1) {
        return 0;
    }

    float minDist = 1e10f;
    int best = -1;
    int i = 0;
    if (count > 0) {
        UtlEnemyInfo *info = theInfo.m_info;
        do {
            float ang = info->m_ang;
            if (ang < -theR || theR < ang) {
            } else {
                float dist = info->m_dist;
                if (dist < minDist) {
                    minDist = dist;
                    best = i;
                }
            }
            i++;
            info++;
        } while (i < count);
    }
    return best;
}

// Included here and not at the top: the mag/ chain it pulls in moves
// utlGetBodyPos's register allocation.
#include "mag/magscene.h"
extern MagScene D_006FBD80;

extern "C" float vecDistYaw__FPCfPfT0(const float *, float *, const float *);
static inline int nodeIndexByName_376C(DogActor *self, const char *nodeName)
{
    if (!self->m_i3r_root) ror_assert(D_002E57D8, 0x131, D_002E57E8);
    if (!nodeName) ror_assert(D_002E57D8, 0x131, D_002E57F8);
    return i3rRootGetNodeIndexByName(self->m_i3r_root, nodeName);
}

extern "C" int utlListEnemiesNear(UtlEnemyInfoBuf *theOut, const DogVector *thePos, float theAng,
                             int theMode, int theFlg, float theDist)
{
    GamList<ACHRstat *> *list = g_gamMan.getAchrListPtr();
    int count = 0;

    theOut->m_count = 0;
    GamList<ACHRstat *>::iterator end = list->end();
    GamList<ACHRstat *>::iterator it = list->begin();
    if (it != end) {
        for (; it != end; it++) {
            int oid = (*it)->getOID();
            if ((((unsigned int)oid >> 0x17) & 0x1F) == 2) {
                unsigned int flg = (*it)->getFlg();
                if (theFlg) {
                    if (flg & 0x2000) {
                        continue;
                    }
                } else if (flg & 0x400) {
                    continue;
                }
                theOut->m_info[count].m_flg = flg;
                unsigned int uid = (*it)->getUID();
                theOut->m_info[count].m_obj_id = oid;
                theOut->m_info[count].m_uid = uid;
                int chrID = (*it)->getChrID();
                theOut->m_info[count].m_chrID = chrID;
                if ((unsigned int)chrID < 0x80U) {
                    DogActor *actor = D_006FBD80.getActor(chrID);
                    theOut->m_info[count].m_model_pos = actor->m_pos;
                    int node = nodeIndexByName_376C(actor, D_002E57C8);
                    if (node >= 0) {
                        actor->vfunc18(theOut->m_info[count].m_pos, node);
                    } else {
                        theOut->m_info[count].m_pos = actor->m_pos;
                    }
                    if (theMode == 0) {
                        theOut->m_info[count].m_radius = 0.0f;
                    } else if (theMode == 1) {
                        theOut->m_info[count].m_radius = emyManGetBodyRadius(&g_emyManager, oid);
                    } else {
                        theOut->m_info[count].m_radius = emyManGetAimRadius(&g_emyManager, oid);
                    }
                }
                theOut->m_info[count].m_dist = vecDistYaw__FPCfPfT0(&thePos->m_x, &theOut->m_info[count].m_ang, &theOut->m_info[count].m_pos.m_x);
                theOut->m_info[count].m_ang -= theAng;
                wrapAngle_2DC0(&theOut->m_info[count].m_ang);
                if (theDist > 0.0f && theOut->m_info[count].m_dist <= theDist) {
                    count++;
                }
                if (count >= UtlEnemyInfoBuf::MAX_INFO) {
                    break;
                }
            }
        }
    }
    theOut->m_count = count;
    return count;
}

extern "C" int utlListEnemies(UtlEnemyInfoBuf *theOut, int theFlg)
{
    GamList<ACHRstat *> *list = g_gamMan.getAchrListPtr();
    int count = 0;

    theOut->m_count = 0;
    GamList<ACHRstat *>::iterator end = list->end();
    GamList<ACHRstat *>::iterator it = list->begin();
    if (it != end) {
        for (; it != end; it++) {
            int oid = (*it)->getOID();
            if ((((unsigned int)oid >> 0x17) & 0x1F) == 2) {
                unsigned int flg = (*it)->getFlg();
                if (theFlg) {
                    if (flg & 0x2000) {
                        continue;
                    }
                } else if (flg & 0x400) {
                    continue;
                }
                theOut->m_info[count].m_flg = flg;
                unsigned int uid = (*it)->getUID();
                theOut->m_info[count].m_obj_id = oid;
                theOut->m_info[count].m_uid = uid;
                int chrID = (*it)->getChrID();
                theOut->m_info[count].m_chrID = chrID;
                if ((unsigned int)chrID < 0x80U) {
                    DogActor *actor = D_006FBD80.getActor(chrID);
                    theOut->m_info[count].m_model_pos = actor->m_pos;
                    int node = nodeIndexByName_376C(actor, D_002E57C8);
                    if (node >= 0) {
                        actor->vfunc18(theOut->m_info[count].m_pos, node);
                    } else {
                        theOut->m_info[count].m_pos = actor->m_pos;
                    }
                    theOut->m_info[count].m_radius = emyManGetBodyRadius(&g_emyManager, oid);
                }
                count++;
                if (count >= UtlEnemyInfoBuf::MAX_INFO) {
                    break;
                }
            }
        }
    }
    theOut->m_count = count;
    return count;
}

// The ids, at m_obj_id, are reached through a pointer of their own.
struct UtlEnemySub { int m_obj_id; int m_uid; };
extern "C" int utlListItems(UtlEnemyInfo *theOut, int theFlg)
{
    int count = 0;
    GamList<ObjStat *> *list = g_gamMan.getAVFchrListPtr();
    GamList<ObjStat *>::iterator end = list->end();
    GamList<ObjStat *>::iterator it = list->begin();
    if (it != end) {
        UtlEnemySub *sub = (UtlEnemySub *)&theOut->m_obj_id;
        UtlEnemyInfo *info = theOut;
        for (; it != end; it++) {
            if (theFlg && (*it)->checkFlg(0x20)) {
                continue;
            }
            sub->m_uid = (*it)->getUID();
            sub->m_obj_id = (*it)->getOID();
            fchrGetPos(*it, &info->m_pos.m_x);
            count++;
            info++;
            sub = (UtlEnemySub *)((char *)sub + sizeof(UtlEnemyInfo));
            if (count >= 0x20) {
                break;
            }
        }
    }
    return count;
}

extern "C" int utlBeginMenu()
{
    GamMan *gamMan = &g_gamMan;

    if (gamMan->gamIsMenuOpen()) {
        return 0;
    }
    gamControlOff(gamMan, 0x100000);
    gamMan->m_sysFlg |= 0x400;
    return 1;
}

extern "C" int utlGetPcEquipChrID()
{
    int chrId;

    chrId = D_007A32CC;
    if (chrId >= 0x80) {
        ror_assert(D_002E5728, 0x4D9, D_002E5878);
    }
    return chrId;
}


extern "C" int utlGetPcChrID()
{
    int chrId;

    chrId = D_007A329C;
    if (chrId >= 0x80) {
        ror_assert(D_002E5728, 0x4E3, D_002E5878);
    }
    return chrId;
}


INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5890);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E58A0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E58B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E58B8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E58C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E58E0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E58F8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5910);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5928);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5940);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5958);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5968);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5978);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5988);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5998);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E59A8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E59B8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E59C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E59D8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E59F0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A00);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A18);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A30);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A48);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A60);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A70);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A80);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5A90);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5AA0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5AB0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5AC0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5AD0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5AE0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5AF0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B00);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B10);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B28);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B40);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B58);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B68);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B78);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5B88);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5BA0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5BB8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5BD0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5BE8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C00);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C10);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C20);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C38);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C48);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C58);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C68);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C78);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5C88);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5CA0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5CB8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5CD0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5CE0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5CF0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D00);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D10);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D20);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D38);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D48);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D50);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D60);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D78);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5D88);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5DA0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5DB8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5DD0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5DE8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E00);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E18);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E30);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E48);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E60);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E78);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5E90);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5EA8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5EC0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5ED8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5EF0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F08);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F20);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F38);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F50);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F68);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F80);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5F98);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5FB0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5FC8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5FE0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E5FF8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6010);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6028);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6040);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6058);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6068);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6078);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6088);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6098);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E60B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E60C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E60E0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E60F8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6110);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6120);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6130);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6140);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6150);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6168);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6180);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6198);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E61B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E61C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E61D8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E61F0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6208);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6220);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6238);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6250);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6268);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6280);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6298);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E62A8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E62B8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E62C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E62E0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E62F0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6308);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6318);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6328);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6338);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6350);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6368);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6378);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6388);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6398);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E63A8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E63C0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E63D8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E63F0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6408);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6420);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6438);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6450);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6468);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6480);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6498);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E64B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E64C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E64E8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6508);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6528);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6540);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6558);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6578);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6598);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E65B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E65C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E65E8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6608);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6620);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6638);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6650);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6668);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6680);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6698);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E66B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E66C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E66E0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E66F8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6710);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6728);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6740);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6760);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6780);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E67A0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E67B8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E67D0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E67F0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6810);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6828);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6840);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6860);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6880);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6898);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E68B0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E68C8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E68E0);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E68F8);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6910);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6918);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6928);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6930);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6940);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6950);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", D_002E6960);

INCLUDE_RODATA("asm/nonmatchings/utl/utlgame", tbl_sound);
