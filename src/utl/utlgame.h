// utl/utlgame.h: what other files use from utl/utlgame.cpp.
#ifndef UTL_UTLGAME_H
#define UTL_UTLGAME_H

class ObjStat;
struct EffVec4;
class DogVector;

extern "C" {
// The position in *theOut and the handle of the first object that has one of
// theList's keys: its id, with the key in the upper word; 0 when none has.
unsigned long long utlFindAny(float *theOut, int *theList, int theNum);
ObjStat *utlFindVFchr(int uid);                // the object with this UID, or 0
int utlGetItemSmells(int *uid, int max, int key);
int utlCheckUidFlag2(unsigned short uid);       // fills uid with the objects for key
// Plays sound theN: at thePos when given, else faded in over theFade frames
// when theFade > 0, else plainly (returns nothing useful).
int utlPlaySound(int theN, int theFade, EffVec4 *thePos);
// Plays sound theOID at *thePos, or without a position when thePos is 0
// (returns nothing useful).
int utlPlaySe(int theOID, EffVec4 *thePos);
// GamMan gamShowItemObject on D_007812C0 with theA.
void utlShowItemObject(int theA);
// Object theOid's position into *theOut (gamGetPos).
void utlGetPos(DogVector *theOut, int theOid);
}

#endif
