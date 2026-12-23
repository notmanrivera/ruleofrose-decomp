#ifndef UNK_TSKENEMYTURN_H
#define UNK_TSKENEMYTURN_H

#include "task/cmnitask.h"

#ifdef TARGET_PS2
#pragma interface
#endif

class DogActor;

class TskEnemyTurn : public CmnITask {
public:
    int m_active;                       // +0x04
    int m_oid;                          // +0x08
    int m_chrID;                        // +0x0C
    DogActor *m_actor;                  // +0x10
    int *m_donePtr;                     // +0x14
    int m_targetOid;                    // +0x18
    float m_mtnSpeed;                   // +0x1C
    int m_curMtn;                       // +0x20
    int m_turnDir;                      // +0x24
    float m_stopAngle;                  // +0x28
    float m_targetPos[3];               // +0x2C..+0x37
    int m_unk38;                        // +0x38
    int m_sndHandle;                    // +0x3C
    int m_sndTimer;                     // +0x40
    int m_sndType;                      // +0x44
    int m_paused;                       // +0x48
    int m_unk4C[5];                     // +0x4C: func_00164508 news 0x60 bytes

    TskEnemyTurn();
    // Names: Duet 2026-12 (EmyMain::pause calls them on the turn task).
    void suspend();
    void resume();
    virtual int get_task_type() { return 0x15; }
    virtual void pause(bool);
    virtual void init();
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskEnemyTurn();
};

// What a turn is started with.
struct TskEnemyTurnParam {
    int m_oid;                          // +0x00
    int m_targetOid;                    // +0x04
    int *m_donePtr;                     // +0x08
    int m_sndType;                      // +0x0C
    float m_speed;                      // +0x10
    float m_stopAngle;                  // +0x14
};
STATIC_ASSERT(sizeof(TskEnemyTurnParam) == 0x18, TskEnemyTurnParam_size);

// Starts a turn.
extern "C" void func_0020350C(TskEnemyTurn *theTask, TskEnemyTurnParam *theParam);

#endif
