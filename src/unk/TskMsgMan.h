// unk/TskMsgMan.h: CmnITask and the 17 Tsk* task classes whose methods live in
// unk/TskMoveTypeGen.cpp and unk/TskMsgMan.cpp.
//
// Evidence:
// - Inheritance and vtable layout: notes/class_hierarchy.txt and
//   asm/data/vtbl/_vt_*Tsk*.data.s. CmnITask has 5 virtual slots (1..5):
//   get_task_type (get_task_type__8CmnITask), pause (pause__8CmnITaskb),
//   init, exec (exec__11PLScenePlayiiPv), term. CmnITask has no virtual
//   destructor (TskTest has only 6 vtable slots [0..5] and taskDelete
//   calls __builtin_delete directly); each subclass here adds virtual ~Class()
//   at slot 6.
// - Inline methods: linkonce copies in asm/inline/ (0x0028A694,
//   0x00290198-0x002907D4).
// - Member offsets and types: accesses in those files' asm and
//   tools/layouts.py. Exact original member names: m_window_no (printf in
//   taskMsgCtor), m_colScaleDist (set_col_scale_dist__11TskSeqEventf),
//   m_step (ret_step__8TskMovie). Other names are ours.
// - Pointer members typed by their uses in those two files (task 25):
//   m_mtnTask (TskMoveTypeRound, TskChrRot) is the TskMtnMove whose m_unk6C
//   they set, m_taskSlot (TskMoveSecta) points at ACHRstat::m_actionTaskID,
//   TskChrRot::m_achr's m_mtnTaskID gives m_mtnTask, TskFrameFunc::m_mnuSub
//   is the MnuSelect its type-8 step drives.
// - Object sizes: __builtin_new call sites across asm/ (all multiples of 0x40).
#ifndef UNK_TSKMSGMAN_H
#define UNK_TSKMSGMAN_H

#include "task/cmnitask.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "msg/msgman.h"

class TskMtnMove;
class DogActor;
class ACHRstat;
struct MnuSelect;

#ifdef TARGET_PS2
#pragma interface
#endif

struct TskPathWaypoint {
    unsigned char m_unk00[0x10];
    float m_x;
    float m_unk14;
    float m_z;
};

// sizeof 0xC0 (__builtin_new in unk/GrgMain, unk/MrtMain, unk/TskMsgMan)
class TskMoveTypeGen : public CmnITask {
public:
    ObjStat *m_obj;                     // +0x04
    unsigned int m_oid;                 // +0x08
    int m_chrID;                        // +0x0C
    unsigned int m_curTargetOid;        // +0x10: the object it is heading for now (from m_targetOid)
    float m_speed;                      // +0x14: distance per step (m_cnt = distance / m_speed)
    float m_moveDist;                      // +0x18
    int m_type;                         // +0x1C
    TskVec4 m_targetPos;                // +0x20
    TskVec4 m_pos;                      // +0x30
    TskVec4 m_rot;                      // +0x40
    TskVec4 m_vel;                      // +0x50
    int m_cnt;                          // +0x60
    int m_halfCnt;                      // +0x64
    int m_fixedCnt;                     // +0x68: the step count that types 4 and 12 use
    unsigned int m_targetOid;           // +0x6C: the object to move to (gamGetPos gives its position)
    int m_mtn;                          // +0x70: the walk motion (ACHRstat property 0x1100; chrPlayMotion)
    float m_mtnSpeed;                   // +0x74: its frame step (property 0x1103 times 1/60)
    float m_rotSpeed;                   // +0x78: turn rate (property 0x1104; objTurnTo)
    int (TskMoveTypeGen::*m_func)();    // +0x7C
    int m_mtnTask;                        // +0x84
    unsigned char m_pad88[0x8];
    TskVec4 m_lastPos;                  // +0x90: the last position that passed the hit test (moveGenStepHit)
    float m_baseSpeed;                  // +0xA0: the set-up's speed, copied to m_speed
    int m_stepCount;                        // +0xA4
    unsigned int m_flg;                 // +0xA8
    int m_turnMtnPos;                   // +0xAC: the turn motion for a turn of 0 or more (property 0x1101)
    int m_turnMtnNeg;                   // +0xB0: the turn motion for a negative turn (property 0x1102)
    float m_turnThreshold;                      // +0xB4: how near straight behind a target must be to play a turn motion (property 0x1105, ACHRstat::m_backTurnAngle)
    unsigned char m_padB8[0x8];

    TskMoveTypeGen() {}
    TskMoveTypeGen(unsigned int theOid, int theType, int theTarget, int theMtn, float theA, float theB) asm("moveGenCtor");
    virtual int get_task_type() { return 8; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMoveTypeGen();
};
STATIC_ASSERT(sizeof(TskMoveTypeGen) == 0xC0, TskMoveTypeGen_size);

// sizeof 0x80 (__builtin_new)
class TskMoveTypeRound : public CmnITask {
public:
    ObjStat *m_obj;                     // +0x04
    unsigned int m_oid;                 // +0x08
    int m_chrID;                        // +0x0C
    unsigned int m_targetOid;           // +0x10
    int m_targetChrID;                  // +0x14
    int m_flg;                          // +0x18: 1 blocked, 2 m_dir just flipped (cleared on a 60-frame tick), 4 a timed hold
    float m_radius;                     // +0x1C: the distance it keeps from the target (within 10)
    int m_unk20;                        // +0x20
    float m_dir;                        // +0x24: 1 or -1, which way round
    float m_speed;                      // +0x28: distance per step
    int m_mode;                         // +0x2C
    TskVec4 m_targetPos;                // +0x30
    TskVec4 m_pos;                      // +0x40
    TskVec4 m_rot;                      // +0x50
    int (TskMoveTypeRound::*m_func)();  // +0x60
    TskMtnMove *m_mtnTask;              // +0x68: the actor's motion task (its yaw is set here)
    unsigned char m_pad6C[0x4];
    TskVec4 m_prevPos;                  // +0x70

    TskMoveTypeRound() {}
    TskMoveTypeRound(int theOid, int theMode, int theTarget, int theMtn, float theRadius, float theSpeed, float theMtnSpeed) asm("moveRoundCtor");
    virtual int get_task_type() { return 9; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMoveTypeRound();
};
STATIC_ASSERT(sizeof(TskMoveTypeRound) == 0x80, TskMoveTypeRound_size);

// sizeof 0xC0 (__builtin_new)
class TskMovePointPath : public CmnITask {
public:
    ObjStat *m_obj;                     // +0x04
    unsigned int m_oid;                 // +0x08
    int m_pathTop;                      // +0x0C: the path (first x, z pair)
    float *m_points;                    // +0x10
    int m_chrID;                        // +0x14
    int m_pointNum;                     // +0x18
    int m_pointIdx;                     // +0x1C
    int m_cnt;                          // +0x20: steps left to the current point
    unsigned char m_pad24[0x8];
    float m_speed;                      // +0x2C: distance per step
    int m_type;                         // +0x30: 0..3 step at m_speed, 4..7 let mtnStepsForWay count the steps; the low two bits pick m_func
    unsigned char m_pad34[0xC];
    TskVec4 m_pos;                      // +0x40
    TskVec4 m_rot;                      // +0x50
    TskVec4 m_vel;                      // +0x60
    int (TskMovePointPath::*m_func)();  // +0x70
    int m_mtnTask;                        // +0x78
    int m_mtn;                          // +0x7C: the walk motion (chrPlayMotion)
    float m_mtnSpeed;                   // +0x80: its frame step
    unsigned char m_pad84[0x3C];

    // Path steps for m_func (names: Duet 2026-12); 1 = path done.
    int nextPointOnce();
    int nextPointLoop();
    int nextPointRandomN();
    int nextPointRandom();

    TskMovePointPath() {}
    TskMovePointPath(int theOid, unsigned int theType, int theNum, int thePath, float theSpeed, int theMtn, float theMtnSpeed) asm("movePathCtor");
    virtual int get_task_type() { return 0xA; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMovePointPath();
};
STATIC_ASSERT(sizeof(TskMovePointPath) == 0xC0, TskMovePointPath_size);

// sizeof 0x2C0 (__builtin_new)
class TskMoveSectaFindPath : public CmnITask {
public:
    ObjStat *m_obj;                         // +0x004
    unsigned int m_oid;                     // +0x008
    int m_chrID;                            // +0x00C
    TskPathWaypoint *m_waypoints[0x7F];       // +0x010
    int m_waypointNum;                      // +0x20C: waypoints in m_waypoints; exec() ends after the last
    unsigned char m_pad210[0x8];
    int m_waypointIdx;                      // +0x218: the waypoint walked to (moveSectaStart turns toward it)
    int m_cnt;                              // +0x21C
    int m_halfCnt;                          // +0x220
    int m_startSecta;                           // +0x224
    int m_endSecta;                           // +0x228
    unsigned char m_pad22C[0x4];
    TskVec4 m_speedVec;                       // +0x230
    TskVec4 m_targetPos;                    // +0x240
    TskVec4 m_pos;                          // +0x250
    TskVec4 m_rot;                          // +0x260
    TskVec4 m_vel;                          // +0x270
    TskVec4 m_prevPos;                      // +0x280
    int *m_parentState;                          // +0x290
    int m_mtnTask;                           // +0x294
    int m_turnMode;                           // +0x298
    int m_mtn;                              // +0x29C: the walk motion (ACHRstat property 0x1100)
    float m_mtnSpeed;                       // +0x2A0: its frame step (property 0x1103)
    float m_rotSpeed;                       // +0x2A4: turn rate (property 0x1104)
    int m_rotFlg;                           // +0x2A8
    int m_turnMtnPos;                       // +0x2AC: the turn motion for a turn of 0 or more (property 0x1101)
    int m_turnMtnNeg;                       // +0x2B0: the turn motion for a negative turn (property 0x1102)
    float m_turnThreshold;                         // +0x2B4: how near straight behind a target must be to play a turn motion (property 0x1105)
    int (TskMoveSectaFindPath::*m_func)();  // +0x2B8

    TskMoveSectaFindPath() {}
    TskMoveSectaFindPath(unsigned int theOid, int theSecta, int *theFlg, int theMtn, int theTurn, int theE, float theSpeed, float theMtnSpeed) asm("moveSectaPathCtor");
    virtual int get_task_type() { return 0xB; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMoveSectaFindPath();
};
STATIC_ASSERT(sizeof(TskMoveSectaFindPath) == 0x2C0, TskMoveSectaFindPath_size);

// sizeof 0x80 (__builtin_new)
class TskMoveSecta : public CmnITask {
public:
    ObjStat *m_obj;                     // +0x04
    unsigned int m_oid;                 // +0x08
    int m_state;                        // +0x0C
    int *m_taskSlot;                    // +0x10: &ACHRstat::m_actionTaskID, the task ID term() stops
    int m_chrID;                        // +0x14
    int m_target;                        // +0x18
    int m_sectaPtr;                        // +0x1C
    unsigned char m_pad20[0xC];
    float m_speed;                      // +0x2C
    int m_type;                         // +0x30: the set-up's mode (0..11); picks the path task it starts
    unsigned char m_pad34[0x4];
    int m_count;                        // +0x38
    int m_remain;                        // +0x3C
    int m_mtn;                        // +0x40
    float m_mtnSpeed;                      // +0x44
    unsigned char m_pad48[0x38];

    TskMoveSecta() {}
    TskMoveSecta(int theOid, int theType, int theNum, int theTarget, float theSpeed, int theMtn, float theMtnSpeed) asm("moveSectaCtor");
    virtual int get_task_type() { return 0xC; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMoveSecta();
};
STATIC_ASSERT(sizeof(TskMoveSecta) == 0x80, TskMoveSecta_size);

// sizeof 0x40
class TskMoveAdj : public CmnITask {
public:
    unsigned char m_pad04[0xC];
    TskVec4 m_pos;                      // +0x10
    int m_chrID;                        // +0x20
    float m_unk24;                      // +0x24
    float *m_offsetVec;                     // +0x28
    int m_interpolation;                // +0x2C: the actor's m_interpolation, read each frame
    int m_cnt;                          // +0x30: frames left; the height runs from m_offsetVec[2] down
    int m_unk34;                        // +0x34
    unsigned char m_pad38[0x8];

    virtual int get_task_type() { return 0xD; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMoveAdj();
};

// sizeof 0x40
class TskRotAdj : public CmnITask {
public:
    int m_chrID;                        // +0x04
    float m_turn;                       // +0x08: the whole turn, in -pi..pi
    float m_turnStep;                   // +0x0C: the turn per frame (the given turn / m_frameNum)
    int m_frameLeft;                    // +0x10: frames left
    int m_frameNum;                     // +0x14: frames for the whole turn
    unsigned char m_pad18[0x8];
    TskVec4 m_rot;                      // +0x20
    unsigned char m_pad30[0x10];

    virtual int get_task_type() { return 0xE; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskRotAdj();
};

// sizeof 0x80 (__builtin_new)
class TskMovePhysic : public CmnITask {
public:
    unsigned char m_pad04[0x4];
    ObjStat *m_obj;                     // +0x08
    unsigned int m_oid;                 // +0x0C
    int m_chrID;                        // +0x10
    unsigned char m_pad14[0xC];
    TskVec4 m_pos;                      // +0x20
    TskVec4 m_vel;                      // +0x30
    TskVec4 m_acc;                      // +0x40
    unsigned char m_pad50[0x8];
    int m_unk58;                        // +0x58
    int m_flg;                          // +0x5C
    float m_lastStep;                   // +0x60: the last horizontal step (kept when the next is under 16)
    int m_frame;                        // +0x64: frames since the start; the time is m_frame / 30
    unsigned char m_pad68[0x8];
    int (TskMovePhysic::*m_func)();     // +0x70
    unsigned char m_pad78[0x8];

    TskMovePhysic(unsigned int, void *) asm("movePhysicCtor");
    virtual int get_task_type() { return 0; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMovePhysic();
};
STATIC_ASSERT(sizeof(TskMovePhysic) == 0x80, TskMovePhysic_size);

// sizeof 0xC0 (__builtin_new)
class TskAvoidMove : public CmnITask {
public:
    ObjStat *m_obj;                     // +0x04
    unsigned char m_pad08[0x4];
    unsigned int m_oid;                 // +0x0C
    unsigned int m_avoidOid;            // +0x10: the object it steps around (the set-ups' arg1)
    int m_chrID;                        // +0x14
    unsigned char m_pad18[0x8];
    TskVec4 m_pos;                      // +0x20
    TskVec4 m_vel;                      // +0x30: one step
    TskVec4 m_probe;                    // +0x40: m_vel * 1.25, the point tested ahead
    int m_stepNum;                      // +0x50: steps to take
    unsigned char m_pad54[0x4];
    int m_unk58;                        // +0x58
    unsigned char m_pad5C[0x4];
    int m_step;                         // +0x60: steps taken
    int m_moveCnt;                      // +0x64: frames in a row it could move (avoidStepAway ends at 10)
    int m_timeLimit;                    // +0x68
    int m_setupSteps;                   // +0x6C: the step count avoidMoveCtor hands the set-ups
    int m_time;                         // +0x70: frames since m_vel last grew (by 1.25 after m_timeLimit)
    float m_yaw;                        // +0x74: the heading
    float m_speed;                      // +0x78: distance per step
    int (TskAvoidMove::*m_func)();      // +0x7C
    unsigned char m_pad84[0x3C];

    TskAvoidMove() {}
    TskAvoidMove(unsigned int theOid, GamStatOut *theHit, int theSteps, int theTime, float *theDir, int theAvoid) asm("avoidMoveCtor");
    virtual int get_task_type() { return 0; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskAvoidMove();
};
STATIC_ASSERT(sizeof(TskAvoidMove) == 0xC0, TskAvoidMove_size);

// sizeof 0x80 (__builtin_new)
class TskChrRot : public CmnITask {
public:
    unsigned char m_pad04[0xC];
    TskVec4 m_rot;                      // +0x10
    unsigned int m_oid;                 // +0x20
    int m_chrID;                        // +0x24
    unsigned char m_pad28[0x8];
    float m_targetYaw;                      // +0x30
    float m_yawStep;                      // +0x34
    int m_step;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_stopIdle;                        // +0x40
    int m_mtn;                          // +0x44: the turn motion (property 0x1101, 0x1102 for a negative turn; -1: none)
    float m_mtnSpeed;                   // +0x48: its frame step
    TskMtnMove *m_mtnTask;              // +0x4C: the actor's motion task (ACHRstat::m_mtnTaskID)
    DogActor *m_actor;                  // +0x50
    ACHRstat *m_achr;                   // +0x54
    int (TskChrRot::*m_func)();         // +0x58
    unsigned char m_pad60[0x20];

    TskChrRot() {}
    TskChrRot(unsigned int theOid, int theNum, int theMtn, float theAngle, float theYaw, float theMtnSpeed, int theArg, int theUnused) asm("chrRotCtor");
    virtual int get_task_type() { return 0xE; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskChrRot();
};
STATIC_ASSERT(sizeof(TskChrRot) == 0x80, TskChrRot_size);

// sizeof 0x80 (__builtin_new)
class TskFrameFunc : public CmnITask {
public:
    int m_type;                         // +0x04
    int (TskFrameFunc::*m_func)();      // +0x08
    int m_step;                         // +0x10
    int m_cnt;                          // +0x14
    MnuSelect *m_mnuSub;                // +0x18: type 8 only; term() closes it
    unsigned char m_pad1C[0x4];
    union {
        int i[17];
        unsigned int u[17];
        unsigned short us[34];
        float f[17];
        MagFogParam fog[2];             // type 12: the fog at the start and at the end
    } m_param;                          // +0x20..+0x67 (the fog aligns it to 8)
    unsigned char m_pad68[0x18];

    // What m_func runs for each m_type (15 and 16 share one).
    int execType2() asm("frameFuncKeyHole1In");
    int execType3() asm("frameFuncKeyHole1Out");
    int execType4() asm("frameFuncKeyHole2In");
    int execType5() asm("frameFuncKeyHole2Out");
    int execType6() asm("msgManRunFadeSystemMsg");
    int execType7() asm("frameFuncOpenDoor");
    int execType8() asm("frameFuncSelect");
    int execType9() asm("frameFuncEndItemUse");
    int execType10() asm("frameFuncResetPcRot");
    int execType11() asm("frameFuncScriptJump");
    int execType12() asm("frameFuncFadeFog");
    int execType14() asm("frameFuncDeath");
    int execType15() asm("frameFuncPicture");
    int execType17() asm("msgManClearPauseSysFlag");
    int execType18() asm("func_001F3D90");
    int execType19() asm("frameFuncGetItem");
    int execType21() asm("msgManRunPcInspectMsg");
    int execType22() asm("msgManClearMenuHoldFlags");

    virtual int get_task_type() { return 7; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskFrameFunc();
};
STATIC_ASSERT(sizeof(TskFrameFunc) == 0x80, TskFrameFunc_size);

// sizeof 0x40 (__builtin_new in unk/TskCamera)
class TskGenFrameFunc : public CmnITask {
public:
    unsigned char m_pad04[0x4];
    int (TskGenFrameFunc::*m_func)();   // +0x08
    int m_param;                        // +0x10
    unsigned char m_pad14[0x2C];

    TskGenFrameFunc(int theMode, void *theParam, int theUnused);
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term() {}
    virtual ~TskGenFrameFunc();
};
STATIC_ASSERT(sizeof(TskGenFrameFunc) == 0x40, TskGenFrameFunc_size);

// sizeof 0x80 (__builtin_new)
class TskSysFunc : public CmnITask {
public:
    int m_type;                         // +0x04
    int (TskSysFunc::*m_func)();        // +0x08
    int m_step;                         // +0x10
    int m_cnt;                          // +0x14
    int m_mesParam;                     // +0x18: stored in S2dMes +0x93C when the step starts
    int m_startLevel;                   // +0x1C: S2dMes +0x94C at the start (30)
    int m_endLevel;                     // +0x20: S2dMes +0x94C at the end (15)
    int m_waitCnt;                      // +0x24: frames between the two (27)
    unsigned char m_pad28[0x58];

    virtual int get_task_type() { return 0x17; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskSysFunc();
};
STATIC_ASSERT(sizeof(TskSysFunc) == 0x80, TskSysFunc_size);

// sizeof 0x80 (__builtin_new in system/sysnowloading, unk/TskMsgMan)
class TskMovie : public CmnITask {
public:
    int m_unk04;                        // +0x04
    int m_step;                         // +0x08: ret_step
    int m_cnt;                          // +0x0C: frames to wait in the current step
    char m_fileName[0x40];              // +0x10
    int m_savedVolL;                    // +0x50: the master volume the movie replaces, left (GamSndMan; restored at the end)
    int m_savedVolR;                    // +0x54: the same, right
    unsigned char m_pad58[0x28];

    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMovie();

    int ret_step() { return m_step; }
};
STATIC_ASSERT(sizeof(TskMovie) == 0x80, TskMovie_size);

// sizeof 0x80 (__builtin_new)
class TskSeqEvent : public CmnITask {
public:
    struct Params {
        int m_frameMax;                 // +0x00
        float m_colScaleDist;           // +0x04
        int m_unk08[2];                 // +0x08
        tagColParam m_col;              // +0x10: gamStartCollisionGrow fills it; type 0 reads
                                        // only the two above
    };

    int (TskSeqEvent::*m_func)();       // +0x04
    int m_type;                         // +0x0C
    unsigned char m_pad10[0xC];
    ObjStat *m_obj;                     // +0x1C
    int m_frameMax;                     // +0x20
    unsigned char m_pad24[0x18];
    int m_frameCnt;                     // +0x3C
    unsigned char m_pad40[0x8];
    float m_colScaleDist;               // +0x48: set_col_scale_dist
    float m_unk4C;                      // +0x4C
    unsigned char m_pad50[0x30];

    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskSeqEvent() {}

    void set_col_scale_dist(float theDist) { m_colScaleDist = theDist; }
};
STATIC_ASSERT(sizeof(TskSeqEvent) == 0x80, TskSeqEvent_size);

// sizeof 0x9C0 (__builtin_new in game/gamman)
class TskMsgMan : public CmnITask {
public:
    char m_text[0x200];                 // +0x004
    int m_mode;                         // +0x204
    int m_unk208;                       // +0x208
    unsigned char m_pad20C[0x4];
    int m_time;                         // +0x210
    int m_window_no;                    // +0x214: original name (printf in ctor)
    unsigned char m_pad218[0x4];
    int m_cnt;                          // +0x21C
    const char *m_msgPtr;               // +0x220
    MsgWin m_sub[2];                    // +0x224..+0x99B
    GamMsgRect m_rect;                  // +0x99C..+0x9BB
    unsigned char m_pad9BC[0x4];

    virtual int get_task_type() { return 0x10; }
    virtual void pause(bool);
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMsgMan();
};
STATIC_ASSERT(sizeof(TskMsgMan) == 0x9C0, TskMsgMan_size);

// sizeof 0x40 (__builtin_new in system/sysnowloading)
class TskAttach : public CmnITask {
public:
    unsigned int m_oid;                 // +0x04
    int m_chrID;                        // +0x08
    const char *m_nodeName;             // +0x0C
    int m_attachID;                     // +0x10
    unsigned char m_pad14[0x2C];

    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskAttach();
};
STATIC_ASSERT(sizeof(TskAttach) == 0x40, TskAttach_size);

extern "C" void objTurnBy(unsigned int, float, int);
extern "C" void objTurnToIn(unsigned int, float, int);

// TskMsgMan's constructor: "#C" + theText, a scene window for theRect
// (shown at once when theShow != 0), m_mode = theMode, m_time = theTime;
// theUnused is never read. Returns scePrintf's result.
extern "C" int taskMsgCtor(TskMsgMan *self, const char *theText, int theUnused, GamMsgRect *theRect, int theShow, int theMode, int theTime);

// The position of object theOid's model node theNode (e.g. "Bip01 Spine1")
// into theOut; 0 when theOid has no actor or the node is not found.
extern "C" int objGetNodePos(unsigned int theOid, float *theOut, const char *theNode);

#endif
