// emy/emy.h: shared base classes for the enemy family (EmyMain, EmyOut,
// EmyManager).
//
// Evidence:
// - RTTI hierarchy (notes/class_hierarchy.txt):
//   * EmyMain [7] -> BdlMain, BdsMain, ClrMain [8], DwfMain, FshMain,
//     GotMain, GrgMain, HfmMain [8], MrtMain, NorMain [8], PigMain.
//   * EmyOut [5] -> ~85 *Out* enemy state classes.
//   * CmnITask [7] -> EmyManager.
// - Layouts confirmed from emy/emy_main.cpp (emyMainCtor EmyMain ctor,
//   __10EmyManager/emyManClear EmyManager ctor/reset), unk/EmyOut.cpp
//   (__6EmyOutiPvP7EmyMain EmyOut ctor, _$_6EmyOut dtor), unk/NorMain.cpp, and
//   tools/layouts.py.
// - Confirmed R22 open question: offsets +0x00..+0x48 are direct EmyMain
//   fields initialized in emyMainCtor (the ACHRstat/ObjStat pointer is
//   stored at EmyMain +0x20, EmyBrain at +0x1C, active EmyOut at +0x44).
#ifndef EMY_EMY_H
#define EMY_EMY_H

#include "ror.h"

struct EmyOut;

// An enemy's state transition table: the fifth argument of every enemy
// controller's constructor (const _tagEnemyTransition *, from the mangled
// __7HfmMainUiUsP8ACHRstatPC14_tagEnemyParamPC19_tagEnemyTransitionPf and its
// siblings), kept in EmyMain::m_stateTable. The type name is the game's;
// the field names are ours. m_table holds m_count entries per state row.
struct _tagEnemyTransition {
    unsigned char m_unk00;              // +0x00
    unsigned char m_count;              // +0x01: entries per row
    unsigned char m_pad02[0xA];         // +0x02
    signed char *m_table;               // +0x0C
};

// 8-byte g++ 2.96 pointer-to-member-function slot (EmyMain +0x1DC).
struct EmyMemFn {
    short m_delta;                      // +0x00
    short m_index;                      // +0x02 (< 0 for non-virtual)
    int m_pfn;                          // +0x04 (fn ptr or vtable offset)
};

// An entry of a g++ 2.96 vtable, for calls written out by hand. Entry 0 is
// the table's head and entry 1 the destructor. The PC port's tables
// (port/tools/gen_link.py) have 4-byte entries, no head and two entries for
// the destructor, so the numbers are the same (1: the deleting one).
struct EmyVtblEntry {
#ifndef TARGET_PC
    short m_delta;                      // +0x00
    short m_index;                      // +0x02
#else
    static const int m_delta = 0;
#endif
    int m_pfn;                          // PS2: +0x04
};

// Enemy state brain pointed to by EmyMain::m_brain (+0x1C): one transition
// node per state row. EmyMain::createBrain (emyMakeBrain) news 0xA8 bytes
// and constructs it with the initial state; the EmyMain dtor deletes it.
// Method names: Duet 2026-12 (unk/001693A4.cpp).
struct EmyBrain {
    int m_count;                        // +0x00: rows that have a node
    void *m_nodes[0x28];                // +0x04..+0xA3: node per state row
    int m_state;                        // +0xA4: current state row

    EmyBrain(int theState);
    ~EmyBrain();
    void *getNode(int theRow);
    void setNode(int theRow, void *theNode);
    void removeNode(int theRow);
};
STATIC_ASSERT(sizeof(EmyBrain) == 0xA8, EmyBrain_size);

class TskEnemyMove;                     // unk/TskEnemyMove.h
class TskEnemyTurn;                     // unk/TskEnemyTurn.h

// A sound an enemy holds (unk/EmyOut.cpp emySetSound..emyForgetSounds):
// stopped through GamSndMan by m_unk00, with a different call when
// m_unk0C is 3 or more.
struct EmySndSlot {
    int m_sndId;                        // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    int m_sndKind;                        // +0x0C
    int m_unk10;                        // +0x10
    int m_unk14;                        // +0x14
    int m_unk18;                        // +0x18
}; // size 0x1C

struct EmyGroupMember {
    int m_groupNo;
    int m_entryStat;
    unsigned short m_entryDelay;
    unsigned short m_sinkTime;
    int m_deadNo;
};

// Base enemy controller (size 0x204, vtable at +0x200).
// Derived *Main classes place their own fields starting at +0x204.
struct EmyMain {
#ifndef TARGET_PS2
    void *m_vtbl;                       // where a PC compiler reads it
#endif
    int m_id;                           // PS2: +0x00: enemy id (matched by EmyManager)
    unsigned short m_kind;             // PS2: +0x04
    unsigned char m_variant;            // PS2: +0x06
    unsigned char m_voiceIdx;              // PS2: +0x07
    int m_active;                        // PS2: +0x08
    int m_canDamage;                        // PS2: +0x0C
    int m_noBite;                        // PS2: +0x10
    int m_wasHit;                       // PS2: +0x14
    int m_hitSide;                      // PS2: +0x18
    EmyBrain *m_brain;                  // PS2: +0x1C
    void *m_objStat;                    // PS2: +0x20: the enemy's ACHRstat
    int m_nextState;                    // PS2: +0x24 (-1 = none)
    int m_thinkEnable;                  // PS2: +0x28
    int m_actionDone;                        // PS2: +0x2C
    int m_flags30;                      // PS2: +0x30
    int m_stareDelay;                        // PS2: +0x34
    int m_stareCooldown;                        // PS2: +0x38
    int m_curState;                     // PS2: +0x3C
    int m_stateChanged;                 // PS2: +0x40
    EmyOut *m_curOut;                   // PS2: +0x44
    EmyOut *m_outs[0x28];               // PS2: +0x48..+0xE7
    const _tagEnemyTransition *m_stateTable; // PS2: +0xE8: the constructor's transition table
    union {
        int m_stateModes[15];           // PS2: +0xEC..+0x127
        unsigned char m_padEC[0x3C];
    };
    unsigned char m_stateFlags[0x28];   // PS2: +0x128..+0x14F
    int m_hitPose;                       // PS2: +0x150
    EmySndSlot m_sndSlots[4];           // PS2: +0x154..+0x1C3 (zeroed in ctor)
    float m_motSpeed;                     // PS2: +0x1C4
    union {
        EmyGroupMember m_groupMember;   // PS2: +0x1C8
        struct {
            int m_groupNo;              // PS2: +0x1C8
            int m_entryStat;            // PS2: +0x1CC
            unsigned short m_entryDelay; // PS2: +0x1D0
            unsigned short m_sinkTime;  // PS2: +0x1D2
            int m_deadNo;               // PS2: +0x1D4
        };
    };
    int m_maxHp;                        // PS2: +0x1D8 (low ushort = max HP)
    EmyMemFn m_callback;                // PS2: +0x1DC..+0x1E3
    int m_flag400Timer;                       // PS2: +0x1E4
    int m_funcCount;                    // PS2: +0x1E8: func_count adds 1
    int m_unk1EC;                       // PS2: +0x1EC
    TskEnemyMove *m_moveTask;           // PS2: +0x1F0
    int m_moveTaskID;                       // PS2: +0x1F4
    TskEnemyTurn *m_turnTask;           // PS2: +0x1F8
    int m_turnTaskID;                       // PS2: +0x1FC
#ifdef TARGET_PS2
    void *m_vtbl;                       // +0x200 (_vt$7EmyMain / derived)
#endif

    // Names: Duet 2026-12 (unk/EmyOut.cpp).
    int isPlayerOrDogNear();
    int isHpBelowQuarter();
    int isHpBelowHalf();
    void setGroup(int theGroup);
    void setThinkEnable(int theOn);
    void pause(int theOn);
    int selectByVariant(int *theTable);
    int isFlag30Bit0();

    ~EmyMain();                         // _$_7EmyMain (emy/emy_main.cpp)
};
STATIC_ASSERT(sizeof(EmyMain) == 0x204, EmyMain_size);

// EmyMain and EmyOut keep their vptrs as plain fields (m_vtbl at +0x200 and
// +0x34), so callers cast an enemy controller or state object to these
// views to make a virtual call. The slots are the ones the hand-written
// vtables below describe: a controller's +0x10 runs after every state
// change and its +0x18 is getType; a state's +0x10, +0x18 and +0x20 are
// enter, exec (returns the next state) and exit. Names but getType, enter,
// exec and exit are ours.
struct EmyMainVCall {
    unsigned char m_pad[0x200];
#ifdef TARGET_PC
    virtual void vfunc0();              // the PC's complete destructor
#endif
    virtual void vfunc1();              // +0x08
    virtual int stateChanged();         // +0x10
    virtual int getType();              // +0x18
};
struct EmyOutVCall {
    unsigned char m_pad[0x34];
#ifdef TARGET_PC
    virtual void vfunc0();              // the PC's complete destructor
#endif
    virtual void vfunc1();              // +0x08
    virtual void enter();               // +0x10
    virtual int exec();                 // +0x18
    virtual void exit();                // +0x20
};

// The hand-written g++ 2.96 vtables the enemy state machines call through
// (EmyOut::m_vtbl, EmyMain::m_vtbl): 8-byte entries after an 8-byte head.
// A state object's are enter (+0x10), exec (+0x18, returns the next state)
// and exit (+0x20), the names its *Out classes give those functions; the
// controller's +0x18 is getType (see EmyMainVCall) and +0x10 is called after
// every state change.
struct EmyOutVtbl {
    EmyVtblEntry m_head;  // PS2: +0x00
    EmyVtblEntry m_vfunc1;  // PS2: +0x08
    EmyVtblEntry m_enter;  // PS2: +0x10
    EmyVtblEntry m_exec;  // PS2: +0x18
    EmyVtblEntry m_exit;  // PS2: +0x20
};
struct EmyMainVtbl {
    EmyVtblEntry m_head;  // PS2: +0x00
    EmyVtblEntry m_vfunc1;  // PS2: +0x08
    EmyVtblEntry m_vfunc2;  // PS2: +0x10
    EmyVtblEntry m_getType;  // PS2: +0x18
};

// Base enemy state/output handler (size 0x38, vtable at +0x34).
struct EmyOut {
#ifndef TARGET_PS2
    void *m_vtbl;                       // where a PC compiler reads it
#endif
    int m_id;                           // PS2: +0x00
    int m_step;                         // PS2: +0x04
    int m_objStat;                      // PS2: +0x08
    EmyMain *m_owner;                   // PS2: +0x0C
    int m_targetKind;                        // PS2: +0x10
    int m_targetOid;                        // PS2: +0x14
    int m_poseHeld;                        // PS2: +0x18
    int m_poseQueued;                        // PS2: +0x1C
    int m_unk20;                        // PS2: +0x20
    int m_moveResult;                        // PS2: +0x24
    int m_turnResult;                        // PS2: +0x28
    int m_voiceHandle;                  // PS2: +0x2C
    int m_voiceWait;                    // PS2: +0x30
#ifdef TARGET_PS2
    void *m_vtbl;                       // +0x34 (_vt$6EmyOut / derived)
#endif

    void stopVoice();
    void setVoiceWait(int theWait);
    ~EmyOut();                          // _$_6EmyOut (unk/EmyOut.cpp)
};
STATIC_ASSERT(sizeof(EmyOut) == 0x38, EmyOut_size);

// EmyOut::EmyOut(int, void *, EmyMain *) (name: Duet 2026-12). Each *Main
// ctor news its state objects, calls this, then stores the subclass vtable
// (an inlined `new XxxOut(this)`); it stays a function under the ctor's
// mangled name until the *Out classes are C++ classes with vtables.
extern "C" int __6EmyOutiPvP7EmyMain(EmyOut *self, int theId, void *theObjStat, EmyMain *theOwner);

// Length of a 3-vector (unk/001693A4.cpp; name: Duet 2026-12).
float emyVecLength3(float *theVec);

// Helpers shared by the enemy files, defined in unk/001693A4.cpp.
struct ACHRstat;
extern "C" int func_001693A4(EmyOut *theOut);
extern "C" int emyTickVoice(EmyOut *theOut, int theWaitMin, int theWaitMax, int theVoice);
extern "C" int emyOutPlaySound(EmyOut *theOut, int theVoice);
extern "C" int brainTake(EmyBrain *theBrain, int theInput);
extern "C" int brainPeek(EmyBrain *theBrain, int theInput);
extern "C" int emyHasPath(const float *thePos1, const float *thePos2);
extern "C" int emyHoldItem(unsigned int theOid, unsigned int theObjOid);
extern "C" void emyDistance(float *theA, float *theB);
extern "C" int isNearXZ(const float *thePos1, const float *thePos2, float theDist);
extern "C" int isNearXZHeight(const float *thePos1, const float *thePos2, float theDist);
extern "C" int emyIsNearAhead(float theDist, float theAngle, int theCheckAngle, unsigned int theOid, ACHRstat *theStat);
extern "C" int emyWeaponHits(unsigned int theOid, int theNum, unsigned int theTargetOid, float theDist);
extern "C" int emyWeaponHitsXZ(unsigned int theOid, int theNum, unsigned int theTargetOid, float theDist);
extern "C" int emyPointsHit(float (*thePoints)[3], int theNum, unsigned int theTargetOid, float theDist);
extern "C" void gamGetBodyPos(unsigned int theOid, float *theOut);
extern "C" void gamGetPcBodyPos(float *theOut);
extern "C" void gamGetDogBodyPos(float *theOut);

// EmyOut helpers defined in unk/00166AD0.cpp (which reads the object
// through its own EmyOutView).
extern "C" void emyOutGetPos(EmyOut *theOut, float *);
extern "C" void emyOutGetTargetPos(EmyOut *theOut, float *);
extern "C" void emyPickTarget(EmyOut *theOut, int);
extern "C" void emyOutPickNearer(EmyOut *theOut, int);
extern "C" void emyOutMoveTo(EmyOut *theOut, int theTarget, float);
extern "C" void emyOutMoveToPos(EmyOut *theOut, float *, float);
extern "C" void emyOutTurnTo(EmyOut *theOut, int, float);
extern "C" int emyOutIsFacing(EmyOut *theOut, float, unsigned int);
extern "C" int func_0016768C(EmyOut *theOut, unsigned int);
extern "C" int emyOutPickWalk(EmyOut *theOut, int *, int *);
extern "C" int emyOutCheckReach(EmyOut *theOut, unsigned int, int, float, float);
extern "C" int emyOutGetWay(EmyOut *theOut, float *, float *);
extern "C" int emyOutIsInReach(EmyOut *theOut, float *, int, float, float, float);
extern "C" void emyOutGetPosAhead(EmyOut *theOut, float *, float);
extern "C" void emyOutPlayMotionRate(EmyOut *theOut, int, int, float);
extern "C" void emyOutStandByLegs(EmyOut *theOut);
extern "C" void emyOutWalkByLegs(EmyOut *theOut);
extern "C" void emyOutHoldPose(EmyOut *theOut);
extern "C" void emyOutLeavePose(EmyOut *theOut);
extern "C" void emyPlayMotionWithItem(EmyOut *theOut, int, int);
extern "C" void emyOutPlayByKind(EmyOut *theOut, int, int);
extern "C" void emyPlayStandWithItem(EmyOut *theOut);
extern "C" int emyOutIsMotionDone(EmyOut *theOut);
extern "C" void emyOutNoteFall(EmyOut *theOut);
extern "C" int emyOutSlideToTarget(EmyOut *theOut, int *, int *, int *, int);
extern "C" void emyOutPutAtTarget(EmyOut *theOut, int *, int *);

// unk/TskMoveTypeGen.cpp: replaces the actor theOid's rotation task with a new one
// (theAngle; nothing when 0). The enemies pass a fourth int it does not read.
extern "C" void objTurnByMotion(unsigned int theOid, int theA, int theB, int theUnused, float theAngle, float theF1, float theF2);

// unk/TskDamage.cpp: a hit event of kind theKind (0xB: an attack, sorted by
// theTarget's object type) from theOwner on theTarget, theA and theB its
// values; thePos is not read.
extern "C" void damageHit(unsigned int theKind, unsigned int theOwner, int theA, void *thePos, int theB, unsigned int theTarget, int theC);

// EmyMain helpers defined in unk/EmyOut.cpp. The enemy controllers' vtables
// point at one-line wrappers that pass their own object straight through.
extern "C" int emyIsNearPc(EmyMain *theMain);
// emyWaitEntry steps the enemy's appear/vanish state (m_entryStat), handing
// thePos to its object (ACHRstat kind 5) and facing it theAngle; EmyManager
// passes its group's values. theUnused is not read.
extern "C" int emyWaitEntry(EmyMain *theMain, int theUnused, const float *thePos, float theAngle);
extern "C" void emyHoldPose(EmyMain *theMain);
extern "C" void emyLeavePose(EmyMain *theMain);
extern "C" void emyClearPoseQueued(EmyMain *theMain);
extern "C" void emyGetPos(EmyMain *theMain, float *thePos);
extern "C" void emySetSound(EmyMain *theMain, int, int, int);
extern "C" void emyAddSound(EmyMain *theMain, int, int, int);
extern "C" void emyStopSound(EmyMain *theMain, int);
extern "C" void emyStopSounds(EmyMain *theMain);
extern "C" void emyForgetSounds(EmyMain *theMain, int);
extern "C" int func_001656B4(EmyMain *theMain);
extern "C" int emyCanBeBitten(EmyMain *theMain);
extern "C" int emyIsInPcArea(EmyMain *theMain);
extern "C" int emyCheckStare(EmyMain *theMain);
extern "C" int emyIsPcState1(EmyMain *theMain);
extern "C" int emyIsPcAimingAhead(EmyMain *theMain);
extern "C" int emyIsPcState2(EmyMain *theMain);
extern "C" int emyIsPcState7(EmyMain *theMain);
extern "C" int emyIsPcHeld(EmyMain *theMain);
extern "C" int emyIsPcState4(EmyMain *theMain);
extern "C" void emySetFlags30(EmyMain *theMain, int theFlag);
extern "C" void emyMakeWeapon(EmyMain *theMain);
extern "C" void emySetActive(EmyMain *theMain, int);
extern "C" int func_0016640C(EmyMain *theMain);
extern "C" void emyRunCallback(EmyMain *theMain);
extern "C" void emyDropWeapon(EmyMain *theMain);
extern "C" void emyTickFlag400(EmyMain *theMain);
extern "C" int emyGetSoundNo(EmyMain *theMain, int);
extern "C" void *emyGetMoveParam(EmyMain *theMain);

struct EmyOut3C : public EmyOut {
    int m_itemOid;                        // +0x38
    int m_targetId;                        // +0x3C
};

// Per-group scheduling entry in EmyManager (+0x148, 8 entries, stride 0x3C).
struct EmyGroup {
    int m_maxOut;                       // +0x00 (+0x148 for group 0)
    int m_delay;                        // +0x04 (+0x14C)
    int m_unk08;                        // +0x08 (+0x150)
    int m_unk0C;                        // +0x0C (+0x154)
    float m_pos[3];                     // +0x10..+0x1B (+0x158..+0x160)
    float m_unk1C;                      // +0x1C (+0x164)
    float m_rotY;                       // +0x20 (+0x168)
    int m_on;                           // +0x24 (+0x16C for group 0)
    int m_entering;                     // +0x28 (+0x170 for group 0)
    int m_started;                      // +0x2C
    int m_outNum;                       // +0x30 (+0x178 for group 0)
    int m_returnNo;                     // +0x34
    int m_deadNum;                      // +0x38 (+0x180 for group 0)
};
STATIC_ASSERT(sizeof(EmyGroup) == 0x3C, EmyGroup_size);

// Global enemy manager task (inherits CmnITask, vtable at +0x00).
struct EmyManager {
    void *m_vtbl;                       // +0x00 (_vt$10EmyManager)
    EmyMain *m_emy[0x40];               // +0x04..+0x103
    int m_kindLimits[0x0C];                 // +0x104..+0x133
    unsigned char m_flag134;            // +0x134
    unsigned char m_flag135;            // +0x135
    unsigned char m_pad136[2];          // +0x136..+0x137
    int m_emyOid1;                      // +0x138: the two object ids emyManSetGrabber sets
    int m_emyOid2;                      // +0x13C: (flags m_flag134 / 135); emyManGetGrabbers copies them to GamMan
    int m_unk140;                       // +0x140
    int m_oidSerial;                       // +0x144
    EmyGroup m_groups[8];               // +0x148..+0x327 (0x1E0 bytes)
    unsigned char m_pad328[8];          // +0x328..+0x32F
    int m_slotVal[0x40];                // +0x330..+0x42F (0x100 bytes)
};
STATIC_ASSERT(sizeof(EmyManager) == 0x430, EmyManager_size);
extern "C" void dtor_10EmyManager(EmyManager *self, int theFlags) asm("_$_10EmyManager");

// EmyManager's per-enemy accessors (emy/emy_main.cpp): each looks enemy id up
// with emyManFind and does nothing (or returns 0) when it is not there.
extern "C" {
void emyManSetFlags30(EmyManager *self, int id, int arg2);
void emyManSetActive(EmyManager *self, int id, int arg2);
int func_0016373C(EmyManager *self, int id);
int emyManCanBeBitten(EmyManager *self, int id);
int emyManCanDamage(EmyManager *self, int id);
float emyManGetBodyRadius(EmyManager *self, int id);
float emyManGetAimRadius(EmyManager *self, int id);
float emyManGetAimWeight(EmyManager *self, int id);
int emyManIsInDamage(EmyManager *self, int id);
void emyManClearFlag400(EmyManager *self, int id);
int emyManHasHitPose(EmyManager *self, int id);
void emyManSetNoBite(EmyManager *self, int id, int val);
int emyManWasHit(EmyManager *self, int id);
int emyManSetHfmHold(EmyManager *self, int id, int val);
void emyManSetHitSide(EmyManager *self, int id);
void emyManClearHitSide(EmyManager *self, int id);
int emyManGetMaxHp(EmyManager *self, int id);
int emyManGetSectaNo(EmyManager *self, int id);
void emyManPause(EmyManager *self, int id, int arg2);
void emyManStopMove(EmyManager *self, int id);
void emyManStartFlag400(EmyManager *self, int id);
void emyManCutHoldTimer(EmyManager *self, int id, int arg2);
int emyManGetHfmHold(EmyManager *self, int id);
int emyManGetNorGrabSide(EmyManager *self, int id);
int emyManGetHfmRideSide(EmyManager *self, int id);
int emyManIsClrHide(EmyManager *self, int id);
void emyManDropWeapon(EmyManager *self, int id);
}

extern "C" void emyManSetFlags30(EmyManager *self, int id, int arg2);

extern "C" void emyManSetActive(EmyManager *self, int id, int arg2);

extern "C" int func_0016373C(EmyManager *self, int id);

extern "C" int emyManCanBeBitten(EmyManager *self, int id);

extern "C" int emyManCanDamage(EmyManager *self, int id);

extern "C" float emyManGetBodyRadius(EmyManager *self, int id);

extern "C" float emyManGetAimRadius(EmyManager *self, int id);

extern "C" float emyManGetAimWeight(EmyManager *self, int id);

extern "C" int emyManIsInDamage(EmyManager *self, int id);

extern "C" void emyManClearFlag400(EmyManager *self, int id);

extern "C" int emyManHasHitPose(EmyManager *self, int id);

extern "C" void emyManSetNoBite(EmyManager *self, int id, int val);

extern "C" int emyManWasHit(EmyManager *self, int id);

extern "C" int emyManSetHfmHold(EmyManager *self, int id, int val);

extern "C" void emyManSetHitSide(EmyManager *self, int id);

extern "C" void emyManClearHitSide(EmyManager *self, int id);

extern "C" int emyManGetMaxHp(EmyManager *self, int id);

extern "C" int emyManGetSectaNo(EmyManager *self, int id);

extern "C" void emyManPause(EmyManager *self, int id, int arg2);

extern "C" void emyManStopMove(EmyManager *self, int id);

extern "C" void emyManStartFlag400(EmyManager *self, int id);

extern "C" void emyManCutHoldTimer(EmyManager *self, int id, int arg2);

extern "C" int emyManGetHfmHold(EmyManager *self, int id);

extern "C" int emyManGetNorGrabSide(EmyManager *self, int id);

extern "C" int emyManGetHfmRideSide(EmyManager *self, int id);

extern "C" int emyManIsClrHide(EmyManager *self, int id);

extern "C" void emyManDropWeapon(EmyManager *self, int id);

// Adds one to group theGroup's m_itemOid and takes one from its m_unk30;
// returns m_itemOid's old value (emy/emy_main.cpp).
extern "C" int emyManTakeGroupNo(EmyManager *self, int theGroup);

// Enemy-specific calls EmyManager makes on an enemy it looked up by id
// (emy/emy_main.cpp): HfmMain's +0x234 counter minus theDelta, floored at 0
// (unk/HfmMain.cpp), and GrgMain's reset of its object's flags
// (unk/GrgMain.cpp).
struct HfmMain;
struct GrgMain;
extern "C" void hfmCutHoldTimer(HfmMain *self, int theDelta);
extern "C" void grgStart(GrgMain *self);

#endif // EMY_EMY_H
