// unk/TskEnemyMove.h: TskEnemyMove (enemy pathfinding/movement task, inherits CmnITask)
// and TskEnemyAct (shared enemy attack/damage task layout used by 0x001FD424..0x002005B8).
//
// Evidence:
// - Vtable _vt$12TskEnemyMove (0x002E5040): CmnITask slots 1..5 plus virtual dtor at slot 6.
// - Inline linkonce methods (asm/inline/*12TskEnemyMove*.s): ActiveMove, set_rot_y,
//   set_random, get_dest_and_start_rot.
// - Layout recovered from func_002006B0..enemyMoveGetTargetPos and tools/layouts.py.
#ifndef UNK_TSKENEMYMOVE_H
#define UNK_TSKENEMYMOVE_H

#include "unk/TskEnemyMoveParam.h"
#include "ror.h"

#ifdef TARGET_PS2
#pragma interface
#endif

#include "sdk/math.h"
#include "sdk/string.h"
#include "task/cmnitask.h"
#include "dog/dogactor.h"
#include "mag/magsystem.h"
#include "mag/magscene.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "emy/emy.h"
#include "snd/sndman.h"
#include "unk/WrdSrv.h"
#include "unk/TskMsgMan.h"
#include "unk/TskEnemyMoveClass.h"
#include "snd/rxmpeg.h"

// Shared layout of the enemy attack/damage task callbacks (0x001FD424..0x002005B8).
// Dispatched via TskAttack / TskDamage m_func PTMF slot (+0x04).
class TskEnemyAct : public CmnITask {
public:
    int (TskEnemyAct::*m_func)();       // +0x04 (8 bytes)
    int m_flags;                        // +0x0C
    unsigned int m_oid;                 // +0x10
    int m_chrID;                        // +0x14
    ACHRstat *m_obj;                    // +0x18
    int m_timer;                        // +0x1C
    int m_step;                         // +0x20
    int m_mtnNo;                        // +0x24
    int m_unk28;                        // +0x28
    int m_unk2C;                        // +0x2C
    int m_unk30;                        // +0x30
    unsigned int m_targetOid;           // +0x34
    int m_unk38;                        // +0x38
    int m_atkKind;                        // +0x3C
    float m_hitRange;                      // +0x40
    int m_hitStart;                        // +0x44
    int m_hitEnd;                        // +0x48
    int m_itemOid;                        // +0x4C
    DogActor *m_actor;                  // +0x50
    union {
        int m_boneIdx;                    // +0x54 (node index in enemyBloodAtNode)
        float m_throwAngle;                 // +0x54 (angle in attackThrow)
    };
    float m_sprayPos[4];                   // +0x58..+0x67 ([0] speed in 1FD9BC; matrix row 3 in 1FF25C)
    float m_sprayDir[4];                   // +0x68..+0x77 (matrix row 2 in 1FF25C)
    int m_unk78[2];                     // +0x78..+0x7F
}; // size 0x80

STATIC_ASSERT(sizeof(TskEnemyAct) == 0x80, TskEnemyAct_size);
STATIC_ASSERT(sizeof(TskEnemyMoveParam) == 0x60, TskEnemyMoveParam_size);

// Globals used across unk/TskEnemyMove.
extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];
extern GamTaskMan g_gamTaskMan;
extern float g_enemyMoveStartPos[];

// C++ helper (utl/utlmisc).
void vecTurnY(float *vec, float angle);

extern "C" {

// Math / utility helpers.
int utlRandRange(int minVal, int maxVal);
float utlRandFloat(float minVal, float maxVal);
float atan2f(float x, float z);

// MagScene / Effect helpers.
void sceneChangeMotion(MagScene *, int, int, int, int, int, float);

// EmyManager / enemy helpers.
int emyManGetKind(EmyManager *, unsigned int);
int emyManGetPainSound(EmyManager *, unsigned int, int);
void emyManSetSlotVal(EmyManager *, unsigned int, int);
int emyManCountSlotVal(EmyManager *);

// SctMap / SctLayer navigation.
int sctLayerSearchPath(SctLayer *, SctPathReq *);

// SndMan.
int sndSeGetState(SndMan *, int);

// GamMan / ObjStat / ACHRstat / GamUnqMan.
int gamGetValue(GamMan *, unsigned int, int, void *);   // unk/001D1BEC.h
float gamGetRadius(GamMan *, unsigned int, int);
float gamGetRadius2(GamMan *, unsigned int, int);
int gamFindHit(GamMan *, float *, unsigned int, int, int, void *);
SctCell *gamFindSectorAt(GamMan *, float *, int);
void achrSetValue(ACHRstat *, int, void *);

// Task / motion / attack / damage helpers.
void movePhysicCtor(void *, unsigned int, void *);
int objIsNearNode(unsigned int, unsigned int, const char *, float);
void taskAddFrameFunc(int, int);
// damageHit (the hit event) is declared in emy/emy.h.
int damageFinish(TskEnemyAct *);

// Functions in unk/TskEnemyMove.cpp.
int attackBody(TskEnemyAct *);
int attackWeapon(TskEnemyAct *);
int attackThrow(TskEnemyAct *);
int damagePickFallBack(TskEnemyAct *);
int damagePickFallForward(TskEnemyAct *);
int damageReact0(TskEnemyAct *);
void enemyDropWeapon(ACHRstat *, unsigned int, int, unsigned short, int);
void enemyLoseLimb(TskEnemyAct *, ACHRstat *, int);
void enemyBloodAtNode(TskEnemyAct *);
int damageReact1(TskEnemyAct *);
int attackClaw(TskEnemyAct *);
int attackVomit(TskEnemyAct *);
int attackVomit2(TskEnemyAct *);
int damageReact9(TskEnemyAct *);
int damageReact2(TskEnemyAct *);
int attackWeapon2(TskEnemyAct *);
int damageReact7(TskEnemyAct *);
int damageReact8(TskEnemyAct *);
int damageReact10(TskEnemyAct *);
int damageReact5(TskEnemyAct *);
int damageReact6(TskEnemyAct *);
int enemyMoveStart(TskEnemyMove *, float *);
int enemyMovePickEvent(TskEnemyMove *);
void enemyMoveStep(TskEnemyMove *, float *);
int enemyMoveNextPoint(TskEnemyMove *, float *);
void enemyMoveWalk(TskEnemyMove *, float *);
void enemyMoveMakePath(TskEnemyMove *);
unsigned int enemyMovePickWalk(TskEnemyMove *, float *);
int enemyMoveLookAhead(TskEnemyMove *, float *, float, float);
int enemyMoveCheckAhead(TskEnemyMove *, float *);
int enemyMovePlayBump(TskEnemyMove *, float *);
int enemyMoveTravel(TskEnemyMove *, float);
int enemyMoveTravelAround(TskEnemyMove *);
void enemyMoveTurn(TskEnemyMove *, float);
void enemyMovePickSide(TskEnemyMove *, float *, float);
int enemyMoveIsBlocked(TskEnemyMove *, float *, float *, int);
void enemyMoveTickVoice(TskEnemyMove *, float *);
void enemyMoveGetTargetPos(TskEnemyMove *, unsigned int, float *);

} // extern "C"

int emyPlaySound(unsigned int theOid, int theSound);   // unk/Eff0.cpp

inline int TskEnemyMove::set_random(int v)
{
    return utlRandRange(v * 80, v * 120) / 100;
}

inline void TskEnemyMove::set_rot_y(float y)
{
    m_actor->m_rot.m_y = y;
    m_actor->normalizeRot();
    m_actor->m_dirty = 1;
    m_actor->setBaseRotY(y);
    m_actor->setRotOffset(0.0f, 0.0f, 0.0f);
}

inline void TskEnemyMove::get_dest_and_start_rot(float *pos, float &destRot, float &startRot)
{
    destRot = atan2f(m_work.m_pathPts[m_work.m_pathIdx][0] - pos[0], m_work.m_pathPts[m_work.m_pathIdx][2] - pos[2]);
    startRot = m_actor->getCurRotY();
}

#endif
