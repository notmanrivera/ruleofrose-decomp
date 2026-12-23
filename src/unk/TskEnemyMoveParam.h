#ifndef UNK_TSKENEMYMOVEPARAM_H
#define UNK_TSKENEMYMOVEPARAM_H

#include "ror.h"

class TskEnemyMove;

struct TskEnemyMoveParam {
    unsigned int m_oid;                 // +0x00
    int *m_donePtr;                     // +0x04
    int m_unk08;                        // +0x08
    float m_speedScale;                 // +0x0C
    float m_walkSpeed;                  // +0x10
    float m_unk14;                      // +0x14
    float m_unk18;                      // +0x18
    float m_unk1C;                      // +0x1C
    int m_moveMode;                     // +0x20
    int m_unk24;                        // +0x24
    int m_targetOid;                    // +0x28
    float m_unk2C;                      // +0x2C
    float m_unk30;                      // +0x30
    float m_unk34;                      // +0x34
    float m_unk38;                      // +0x38
    float m_stopAngle;                  // +0x3C
    int m_unk40;                        // +0x40
    int m_unk44;                        // +0x44
    int m_unk48;                        // +0x48
    int m_unk4C;                        // +0x4C
    int m_unk50;                        // +0x50
    int m_sndType;                      // +0x54
    float m_unk58;                      // +0x58
    float m_stopMargin;                 // +0x5C
}; // size 0x60
STATIC_ASSERT(sizeof(TskEnemyMoveParam) == 0x60, TskEnemyMoveParam_size);

// Starts a move (unk/TskEnemyMove.cpp).
extern "C" void func_00200700(TskEnemyMove *theTask, TskEnemyMoveParam *theParam);

#endif // UNK_TSKENEMYMOVEPARAM_H
