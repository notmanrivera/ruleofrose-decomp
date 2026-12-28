// unk/TskEnemyMoveClass.h: the TskEnemyMove task class (vtable
// _vt$12TskEnemyMove) and its work area, moved out of unk/TskEnemyMove.h so
// that EmyMain's users can call its methods (EmyMain::pause, the *Out
// states' stop()) without that header's globals and function declarations.
// The inline methods it declares are defined in unk/TskEnemyMove.h.
#ifndef UNK_TSKENEMYMOVECLASS_H
#define UNK_TSKENEMYMOVECLASS_H

#include "ror.h"

#ifdef TARGET_PS2
#pragma interface
#endif

#include "task/cmnitask.h"
#include "unk/WrdSrv.h"

class DogActor;

struct TskEnemyMoveWork {
    int m_moveState;                    // +0x000 (+0x02C)
    int *m_donePtr;                     // +0x004 (+0x030)
    int m_initMove;                        // +0x008 (+0x034)
    int m_targetOid;                    // +0x00C (+0x038)
    float m_destX;                      // +0x010 (+0x03C)
    float m_destY;                      // +0x014 (+0x040)
    float m_destZ;                      // +0x018 (+0x044)
    float m_unk48;                      // +0x01C (+0x048)
    float m_mtnSpeed;                   // +0x020 (+0x04C)
    float m_walkSpeed;                  // +0x024 (+0x050)
    float m_farSpeed;                      // +0x028 (+0x054)
    float m_nearSpeed;                      // +0x02C (+0x058)
    int m_curMtn;                       // +0x030 (+0x05C)
    int m_unk60;                        // +0x034 (+0x060)
    int m_walkMtn;                        // +0x038 (+0x064)
    int m_altWalk;                        // +0x03C (+0x068)
    int m_unk6C;                        // +0x040 (+0x06C)
    int m_useAltMtn;                        // +0x044 (+0x070)
    int m_pathCount;                    // +0x048 (+0x074)
    float m_targetPos[4];               // +0x04C (+0x078..+0x087)
    SctCellPath m_cellPath;             // +0x05C (+0x088..+0x287)
    float m_pathPts[127][4];            // +0x25C (+0x288..+0xA77)
    int m_pathNum;                      // +0xA4C (+0xA78)
    int m_pathIdx;                      // +0xA50 (+0xA7C)
}; // size 0xA54

class TskEnemyMove : public CmnITask {
public:
    int m_active;                       // +0x004
    unsigned int m_oid;                 // +0x008
    int m_chrID;                        // +0x00C
    int m_moveKind;                        // +0x010
    int m_sectaId;                      // +0x014
    SctCell *m_hitTbl[4];               // +0x018..+0x027
    DogActor *m_actor;                  // +0x028
    TskEnemyMoveWork m_work;            // +0x02C..+0xA7F
    int m_turnDir;                      // +0xA80
    float m_stopAngle;                  // +0xA84
    float m_selfRadius;                 // +0xA88
    float m_stopDist;                   // +0xA8C
    float m_sideDist;                     // +0xA90
    float m_sideAngle;                     // +0xA94
    int m_pausePeriod;                       // +0xA98
    int m_pauseTimer;                       // +0xA9C
    int m_repathPeriod;                       // +0xAA0
    int m_repathTimer;                       // +0xAA4
    int m_actPeriod;                       // +0xAA8
    int m_actTimer;                       // +0xAAC
    int m_actMtn;                       // +0xAB0
    float m_nearDist;                     // +0xAB4
    int m_sndHandle;                    // +0xAB8
    int m_sndTimer;                     // +0xABC
    int m_sndType;                      // +0xAC0
    int m_paused;                       // +0xAC4
    int m_unkAC8[2];                    // +0xAC8: emySetParam news 0xAD0 bytes

    TskEnemyMove();
    virtual int get_task_type() { return 0x14; }
    virtual void pause(bool);
    virtual void init();
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskEnemyMove();

    void ActiveMove() { m_active = 1; }
    void stop();
    void suspend();
    void resume();
    inline int set_random(int v);
    inline void set_rot_y(float y);
    inline void get_dest_and_start_rot(float *pos, float &destRot, float &startRot);
}; // size 0xAD0

STATIC_ASSERT(sizeof(TskEnemyMove) == 0xAD0, TskEnemyMove_size);

#endif
