#ifndef UNK_TSKENEMYMOVEPARAM_H
#define UNK_TSKENEMYMOVEPARAM_H

#include "ror.h"

class TskEnemyMove;

struct TskEnemyMoveParam {
    unsigned int m_oid;                 // +0x00
    int *m_donePtr;                     // +0x04
    int m_moveKind;                        // +0x08
    float m_speedScale;                 // +0x0C
    float m_walkSpeed;                  // +0x10
    float m_nearSpeed;                      // +0x14
    float m_sideDist;                      // +0x18
    float m_sideAngle;                      // +0x1C
    int m_moveMode;                     // +0x20
    int m_useAltMtn;                        // +0x24
    int m_targetOid;                    // +0x28
    float m_destX;                      // +0x2C
    float m_destY;                      // +0x30
    float m_destZ;                      // +0x34
    float m_unk38;                      // +0x38
    float m_stopAngle;                  // +0x3C
    int m_unk40;                        // +0x40
    int m_pausePeriod;                        // +0x44
    int m_repathPeriod;                        // +0x48
    int m_actPeriod;                        // +0x4C
    int m_actMtn;                        // +0x50
    int m_sndType;                      // +0x54
    float m_nearDist;                      // +0x58
    float m_stopMargin;                 // +0x5C
}; // size 0x60
STATIC_ASSERT(sizeof(TskEnemyMoveParam) == 0x60, TskEnemyMoveParam_size);

// Starts a move (unk/TskEnemyMove.cpp).
extern "C" void enemyMoveInit(TskEnemyMove *theTask, TskEnemyMoveParam *theParam);

#endif // UNK_TSKENEMYMOVEPARAM_H
