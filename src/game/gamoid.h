#ifndef GAME_GAMOID_H
#define GAME_GAMOID_H

#include "game/gamman.h"
#include "game/gamtrg.h"

// The two characters' object ids, 0 when absent: inlines of the game, names ours.
static inline int getPCOid(GamMan *g) { ACHRstat *pc = g->getPCPtr(); return pc ? pc->m_oid : 0; }
static inline int getDogOid(GamMan *g) { ACHRstat *dog = g->getDogPtr(); return dog ? dog->m_oid : 0; }

#endif
