// utl/utlfind.h: what Brown's "find" mode looks for (MagLifeBwnCtrl).
// Names are ours.
#ifndef UTL_UTLFIND_H
#define UTL_UTLFIND_H

#include "dog/dogentity.h"

class ObjStat;
class FCHRstat;

// Up to 4 objects to find, by UID (ObjStat::getUID).
struct UtlFind {
    int m_uid[4];       // +0x00: -1 when unused
    int m_num;          // +0x10
    int m_noWeakPenalty;        // +0x14: when 0, objects utlCheckUidFlag2 accepts smell 10 times weaker
};

int utlFindGetArea(ObjStat *theHandle);
int utlFindGetUID(ObjStat *theHandle);
int utlFindGetOID(ObjStat *theHandle);
void utlFindGetPos(ObjStat *theHandle, float *thePos);
void utlFindClear(UtlFind *theFind);
int utlFindIsSet(UtlFind *theFind);
void utlFindSet(UtlFind *theFind, int theKey, int theFlag);
unsigned long long utlFindIsTarget(UtlFind *theFind, int theOut);
ObjStat *utlFindFirst(UtlFind *theFind);
ObjStat *utlFindNearest(UtlFind *theFind, float *thePos, int theArea);

// One object utlFindDoor found (utl/utlgame.cpp).
struct UtlFindInfo {
    DogVector m_pos;                    // +0x00
    int m_oid;                          // +0x10
    int m_uid;                          // +0x14
    float m_ang;                        // +0x18
    FCHRstat *m_obj;                    // +0x1C
    int m_state;                        // +0x20
};

extern "C" int utlFindDoor(UtlFindInfo *theOut, int theA, int theB, const float *thePos);

#endif
