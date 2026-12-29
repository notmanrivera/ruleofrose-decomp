// mag/maglifebwn.h: Brown (the dog) life & controller family:
//   MagLifeControlChara -> MagLifeBwn (size 0xD3C, embeds 10 MagLifeBwnMode* sub-objects at +0xCF0..+0xD3B)
//   MagLife             -> MagLifeBwnCtrl (controller, holds MagLifeBwn *m_bwn at +0x70)
//   MagLifeBwnMode      -> Null, One, Wait, Sit, Fuse, Move, Path, Turn, Wall, Rotate
//   MagLifeBwnCtrlMode  -> Null, Wait, Follow, Stay, Find, FindEnd, Move, MoveEnd,
//                          Rot, RotEnd, Damage, Bark, SitOut, Hug, Wound
//
// Evidence:
// - RTTI hierarchy in notes/class_hierarchy.txt and mag/maglife.h.
// - MagLifeBwn ctor __10MagLifeBwn in unk/MagLifeBwnModeSit.cpp initializes all 10
//   MagLifeBwnMode* vptrs at +0xCF0..+0xD30.
// - Mode structs keep explicit void *m_vtbl (no C++ virtuals) so embedding them
//   does not emit duplicate RTTI strings into .rodata; MagLifeBwn and MagLifeBwnCtrl
//   declare out-of-line key virtuals (vfunc16 / vfunc09) for the same reason.
#ifndef MAG_MAGLIFEBWN_H
#define MAG_MAGLIFEBWN_H

#include "mag/maglife.h"
#include "utl/utlfind.h"
#include "unk/WrdSrv.h"

struct SctCell;
class BedPad;

struct MagBwnVec4 {
    float x, y, z, w;
}; // size 0x10

struct MagLifeBwnMode {
    void *m_vtbl;                       // +0x00
}; // size 0x04

struct MagLifeBwnModeNull : public MagLifeBwnMode {};   // size 0x04
struct MagLifeBwnModeOne : public MagLifeBwnMode {};    // size 0x04

struct MagLifeBwnModeWait : public MagLifeBwnMode {
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
}; // size 0x0C

struct MagLifeBwnModeSit : public MagLifeBwnMode {};    // size 0x04
struct MagLifeBwnModeFuse : public MagLifeBwnMode {};   // size 0x04

struct MagLifeBwnModeMove : public MagLifeBwnMode {
    int m_motion;                       // +0x04
    int m_state;                        // +0x08
}; // size 0x0C

struct MagLifeBwnModePath : public MagLifeBwnMode {
    int m_motion;                        // +0x04
    int m_stepState;                        // +0x08
    int m_state;                        // +0x0C
}; // size 0x10

struct MagLifeBwnModeTurn : public MagLifeBwnMode {};   // size 0x04
struct MagLifeBwnModeWall : public MagLifeBwnMode {};   // size 0x04

struct MagLifeBwnModeRotate : public MagLifeBwnMode {
    float m_target_rot;                 // +0x04 (named by assert in bwnRotatePickMotion)
    float m_diff_rot;                   // +0x08
}; // size 0x0C

class MagLifeBwn : public MagLifeControlChara {
public:
    int m_nextMode[4];                  // +0x080..+0x08F (zeroed as u_long128 in ctor)
    MagBwnVec4 m_targetPos;             // +0x090..+0x09F
    float m_pathPoints[0x7F][4];     // +0x0A0..+0x88F
    float m_cellWidths[0x7F];               // +0x890..+0xA8B
    SctCell *m_endCells[4];             // +0xA8C..+0xA9B
    SctCellPath m_search_path;          // +0xA9C..+0xC9B (an assert names it)
    float m_goalDist;                     // +0xC9C
    int m_num_search_line;              // +0xCA0 (asserts name it)
    int m_pathReachesGoal;              // +0xCA4
    unsigned int m_pathPos;             // +0xCA8
    int m_stuckTime;                    // +0xCAC
    int m_turnActive;                       // +0xCB0
    float m_aimYaw;                     // +0xCB4
    int m_hurtLevel;                    // +0xCB8
    int m_prevHurtLevel;                // +0xCBC
    int m_modeDone;                     // +0xCC0
    int m_moveResult;                       // +0xCC4
    int m_padCC8[2];                    // +0xCC8..+0xCCF
    int m_recoverStep;                       // +0xCD0
    int m_sitMode;                      // +0xCD4: 0 or 2 from the controllers (name: low confidence)
    int m_isDirty;                      // +0xCD8: set when sit mode or target pos changes. Not "m_dirty": on main 63c098ca that name changed matched code in mnuSelectLanguage.cpp and TskMtnMove.cpp
    int m_subMotionIdx;                 // +0xCDC
    float m_subMotionRatio;             // +0xCE0
    int m_paused;                       // +0xCE4 (not drawn either)
    int m_pausedMotionNo;               // +0xCE8
    MagLifeBwnMode *m_mode;             // +0xCEC
    MagLifeBwnModeNull m_modeNull;      // +0xCF0
    MagLifeBwnModeOne m_modeOne;        // +0xCF4
    MagLifeBwnModeWait m_modeWait;      // +0xCF8
    MagLifeBwnModeSit m_modeSit;        // +0xD04
    MagLifeBwnModeFuse m_modeFuse;      // +0xD08
    MagLifeBwnModeMove m_modeMove;      // +0xD0C
    MagLifeBwnModePath m_modePath;      // +0xD18
    MagLifeBwnModeTurn m_modeTurn;      // +0xD28
    MagLifeBwnModeWall m_modeWall;      // +0xD2C
    MagLifeBwnModeRotate m_modeRotate;  // +0xD30

    MagLifeBwn();
    virtual void vfunc16(int theMode, int theA, int theB) asm("MagLifeBwn__vfunc_16");
    void setSitMode(int theMode);       // 0x00125A20
    void setTargetPos(MagBwnVec4 *thePos); // 0x00125A3C
}; // size 0xD3C

struct MagLifeBwnCtrlMode {
    void *m_vtbl;                       // +0x00
}; // size 0x04

struct MagLifeBwnCtrlModeNull : public MagLifeBwnCtrlMode {};     // size 0x04
struct MagLifeBwnCtrlModeWait : public MagLifeBwnCtrlMode {};     // size 0x04

struct MagLifeBwnCtrlModeFollow : public MagLifeBwnCtrlMode {
    int m_state;                        // +0x04
}; // size 0x08

struct MagLifeBwnCtrlModeStay : public MagLifeBwnCtrlMode {};     // size 0x04

struct MagLifeBwnCtrlModeFind : public MagLifeBwnCtrlMode {
    unsigned char m_pad04[0xC];         // +0x04..+0x0F
    MagBwnVec4 m_doorPos;               // +0x10..+0x1F: the door to go through (name: ours)
    float m_doorYaw;                      // +0x20: its angle
    short m_doorState;                      // +0x24
    signed char m_doorSide;                // +0x26
    signed char m_approachSide;                // +0x27
    unsigned char m_pad28[0x8];         // +0x28..+0x2F
}; // size 0x30

struct MagLifeBwnCtrlModeFindEnd : public MagLifeBwnCtrlMode {};  // size 0x04
struct MagLifeBwnCtrlModeMove : public MagLifeBwnCtrlMode {};     // size 0x04
struct MagLifeBwnCtrlModeMoveEnd : public MagLifeBwnCtrlMode {};  // size 0x04
struct MagLifeBwnCtrlModeRot : public MagLifeBwnCtrlMode {};      // size 0x04
struct MagLifeBwnCtrlModeRotEnd : public MagLifeBwnCtrlMode {};   // size 0x04

struct MagLifeBwnCtrlModeDamage : public MagLifeBwnCtrlMode {
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
}; // size 0x0C

struct MagLifeBwnCtrlModeHug : public MagLifeBwnCtrlMode {
    int m_step;                        // +0x04
}; // size 0x08

struct MagLifeBwnCtrlModeWound : public MagLifeBwnCtrlMode {};    // size 0x04

struct MagLifeBwnCtrlModeBark : public MagLifeBwnCtrlMode {
    unsigned char m_pad04[0xC];         // +0x04..+0x0F
    MagBwnVec4 m_movePos;               // +0x10..+0x1F: where it goes to bite
    float m_biteRange;                      // +0x20: how far from the enemy it bites
    int m_biteTargetOid;                        // +0x24: the bite target's object id (m_bite_target_oid in an assert)
    int m_biteTargetUid;                        // +0x28: its uid
    unsigned char m_pad2C[0x4];         // +0x2C..+0x2F
}; // size 0x30

// What Brown was sent to do (MagLifeBwnCtrl::m_mission). setMission's assert
// names the first and the last; the names of 1 and 2 are ours, after the modes
// that set them (3 is never set).
enum MagBwnMission {
    MISSION_NONE = 0,
    MISSION_FIND = 1,
    MISSION_STAY = 2,
    MISSION_HUG = 4
};

class MagLifeBwnCtrl : public MagLife {
public:
    MagBwnVec4 m_targetPos;             // +0x030..+0x03F
    float m_targetRot;                  // +0x040
    int m_unk44;                        // +0x044
    UtlFind m_find;                     // +0x048..+0x05F
    int m_followMode;                        // +0x060
    int m_foundOid;                     // +0x064
    int m_foundUid;                     // +0x068
    int m_level;                        // +0x06C
    MagLifeBwn *m_bwn;                  // +0x070
    MagLifeControlChara *m_pc;          // +0x074 (an assert names it)
    int m_mission;                      // +0x078: MagBwnMission
    int m_findResult;                   // +0x07C
    int m_done;                         // +0x080
    int m_modeTime;                     // +0x084
    MagLifeBwnCtrlMode *m_mode;         // +0x088
    MagLifeBwnCtrlModeNull m_modeNull;       // +0x08C
    MagLifeBwnCtrlModeWait m_modeWait;       // +0x090
    MagLifeBwnCtrlModeFollow m_modeFollow;   // +0x094
    MagLifeBwnCtrlModeStay m_modeStay;       // +0x09C
    MagLifeBwnCtrlModeFind m_modeFind;       // +0x0A0
    MagLifeBwnCtrlModeFindEnd m_modeFindEnd; // +0x0D0
    MagLifeBwnCtrlModeMove m_modeMove;       // +0x0D4
    MagLifeBwnCtrlModeMoveEnd m_modeMoveEnd; // +0x0D8
    MagLifeBwnCtrlModeRot m_modeRot;         // +0x0DC
    MagLifeBwnCtrlModeRotEnd m_modeRotEnd;   // +0x0E0
    MagLifeBwnCtrlModeDamage m_modeDamage;   // +0x0E4
    MagLifeBwnCtrlModeBark m_modeBark;       // +0x0F0..+0x11F
    MagLifeBwnCtrlModeHug m_modeHug;         // +0x120..+0x127
    MagLifeBwnCtrlModeWound m_modeWound;     // +0x128..+0x12B

    virtual void vfunc09(BedPad *) asm("MagLifeBwnCtrl__vfunc_09");

    // Inline in the game's mag/maglifebwnctrl.h; its assert always holds, but
    // the strings stay in the files that use it. The line is not known.
    void setMission(int m)
    {
        (m >= MISSION_NONE && m <= MISSION_HUG)
            ? (void)0
            : ror_assert("mag/maglifebwnctrl.h", __LINE__, "m >= MISSION_NONE && m <= MISSION_HUG");
        m_mission = m;
    }
}; // size 0x12C

typedef char MagLifeBwn_size_check[sizeof(MagLifeBwn) == 0xD3C ? 1 : -1];
typedef char MagLifeBwnCtrl_size_check[sizeof(MagLifeBwnCtrl) == 0x12C ? 1 : -1];

// MagLifeBwn's helpers in mag/maglifebwn.cpp, used by its modes.
extern "C" int bwnSetMode(MagLifeBwn *self, int theMode, int theA, int theB);
extern "C" int bwnMoveByMotion(MagLifeBwn *self);
extern "C" void bwnUpdateLimp(MagLifeBwn *self);
extern "C" void bwnStopLimp(MagLifeBwn *self);
extern "C" int bwnTurnToAim(MagLifeBwn *self);
// MagLifeBwnCtrl's helpers in mag/maglifebwnctrl.cpp that the PC's modes use.
extern "C" void bwnCtrlHug(MagLifeBwnCtrl *self, int theStep);
extern "C" int bwnCtrlCanHug(MagLifeBwnCtrl *self, int theStep);
extern "C" void bwnCtrlGetBwnPos(MagLifeBwnCtrl *self, DogVector *theOut);

// MagLifeBwnCtrl's calls (mag/maglifebwnctrl.cpp) that MagLifeWindowDebug and
// HfmMain forward to.
extern "C" void bwnCtrlDamage(MagLifeBwnCtrl *self, int theArg, int theAmount);
extern "C" int bwnCtrlIsInDamage(MagLifeBwnCtrl *self);
extern "C" int bwnCtrlIsBiting(MagLifeBwnCtrl *self, int theArg);
extern "C" void bwnCtrlUnbite(MagLifeBwnCtrl *self, int theArg);
extern "C" void bwnCtrlSetFind(MagLifeBwnCtrl *self, int theA, int theB, int theC);
extern "C" void bwnCtrlSetPos(MagLifeBwnCtrl *self, MagBwnVec4 *theVec);
extern "C" void bwnCtrlSetRot(MagLifeBwnCtrl *self, MagBwnVec4 *theVec);
extern "C" void bwnCtrlGetPos(MagLifeBwnCtrl *self, MagBwnVec4 *theOut);
extern "C" void bwnCtrlGetRot(MagLifeBwnCtrl *self, MagBwnVec4 *theOut);
extern "C" void bwnCtrlSetLevel(MagLifeBwnCtrl *self, int theLevel);
// Does nothing; the scene (mag/magscene2.cpp) and the debug window call it.
extern "C" void func_0012AB18(MagLifeBwnCtrl *self);

#endif
