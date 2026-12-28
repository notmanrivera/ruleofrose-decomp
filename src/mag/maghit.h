#ifndef MAG_MAGHIT_H
#define MAG_MAGHIT_H

// A header inline of the game, seen inlined in unk/TskMsgMan and
// system/sysnowloading; its name is ours.

#include "dog/dogmodel.h"
#include "mag/magsystem.h"
#include "unk/TskMsgMan.h"
#include "utl/gamemath.h"

extern "C" float sceneCollideSegment(MagScene *, DogModelHit *, DogVector *, DogVector *, int);

// Where the way from a towards b meets the map, 0..1 of it.
static inline float hitMap(DogModelHit *hit, float *a, float *b)
{
    TskVec4 from, to;
    copyVec4(from.f, a);
    copyVec4(to.f, b);
    return sceneCollideSegment(g_magSystem.getScene(), hit, (DogVector *)&from, (DogVector *)&to, 0);
}

#endif
