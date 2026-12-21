// utl/utlgame.h: what decompiled code uses from utl/utlgame.cpp, still asm.
#ifndef UTL_UTLGAME_H
#define UTL_UTLGAME_H

class ObjStat;
struct EffVec4;
class DogVector;

extern "C" {
int func_00102B6C(int x, int *uid, int num);
ObjStat *func_00102D54(int uid);                // the object with this UID, or 0
int func_00103240(int *uid, int max, int key);
int func_001033F0(unsigned short uid);       // fills uid with the objects for key
// Plays sound theN: at thePos when given, else faded in over theFade frames
// when theFade > 0, else plainly.
void func_001026B0(int theN, int theFade, EffVec4 *thePos);
// Plays sound theOID at *thePos, or without a position when thePos is 0
// (returns nothing useful).
int func_0010254C(int theOID, EffVec4 *thePos);
// GamMan func_001C8E1C on D_007812C0 with theA.
void func_00103428(int theA);
// Object theOid's position into *theOut (func_001D05F4).
void func_00102AB8(DogVector *theOut, int theOid);
}

#endif
