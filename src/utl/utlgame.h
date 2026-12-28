// utl/utlgame.h: what other files use from utl/utlgame.cpp.
#ifndef UTL_UTLGAME_H
#define UTL_UTLGAME_H

class ObjStat;
struct EffVec4;
class DogVector;

extern "C" {
// The position in *theOut and the handle of the first object that has one of
// theList's keys: its id, with the key in the upper word; 0 when none has.
unsigned long long func_00102B6C(float *theOut, int *theList, int theNum);
ObjStat *func_00102D54(int uid);                // the object with this UID, or 0
int func_00103240(int *uid, int max, int key);
int func_001033F0(unsigned short uid);       // fills uid with the objects for key
// Plays sound theN: at thePos when given, else faded in over theFade frames
// when theFade > 0, else plainly (returns nothing useful).
int func_001026B0(int theN, int theFade, EffVec4 *thePos);
// Plays sound theOID at *thePos, or without a position when thePos is 0
// (returns nothing useful).
int func_0010254C(int theOID, EffVec4 *thePos);
// GamMan gamShowItemObject on D_007812C0 with theA.
void func_00103428(int theA);
// Object theOid's position into *theOut (func_001D05F4).
void func_00102AB8(DogVector *theOut, int theOid);
}

#endif
