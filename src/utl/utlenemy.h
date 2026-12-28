// utl/utlenemy.h: the enemy list that utl/utlgame.cpp's utlListEnemiesNear fills
// and utlPickNearestEnemy picks from (Pc targeting and Brown's controls use it).
// Names are ours.
#ifndef UTL_UTLENEMY_H
#define UTL_UTLENEMY_H

#include "dog/dogentity.h"

struct UtlEnemyInfo {
    DogVector m_pos;                // +0x00: the spine node's position (vfunc18)
    DogVector m_model_pos;          // +0x10: the model's position
    int m_obj_id;                   // +0x20 (named by an assert in mag/maglifepcmode)
    int m_uid;                      // +0x24
    int m_chrID;                    // +0x28
    float m_radius;                  // +0x2C
    float m_dist;                   // +0x30
    float m_ang;                    // +0x34
    int m_unk38;                    // +0x38
    int m_flg;                      // +0x3C
};
STATIC_ASSERT(sizeof(UtlEnemyInfo) == 0x40, UtlEnemyInfo_size);

struct UtlEnemyInfoBuf {
    enum { MAX_INFO = 0x20 };
    UtlEnemyInfo m_info[MAX_INFO];
    int m_count;
};

// A list cleared when it is made, as Brown's controls and the PC's attack
// mode declare theirs.
struct UtlEnemyList : UtlEnemyInfoBuf {
    UtlEnemyList() { m_count = 0; }
};

extern "C" {
// The index in theInfo of the enemy closest to straight ahead within theR
// radians, or -1.
int utlPickNearestEnemy(UtlEnemyInfoBuf &theInfo, float theR);
// Fills theOut with every enemy (theFlg filters); returns how many.
int utlListEnemies(UtlEnemyInfoBuf *theOut, int theFlg);
// Fills theOut with the enemies around thePos (theAng the facing, theDist
// the range); returns how many.
int utlListEnemiesNear(UtlEnemyInfoBuf *theOut, const DogVector *thePos, float theAng,
                  int theMode, int theFlg, float theDist);
// Fills theOut (MAX_INFO entries) with the positions and ids of the objects
// in GamMan's AVF list, skipping those with flag 0x20 when theFlg; returns
// how many. Only m_pos, m_obj_id and m_uid are written.
int utlListItems(UtlEnemyInfo *theOut, int theFlg);
}

#endif
