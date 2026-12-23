#ifndef UTL_GAMEMATH_H
#define UTL_GAMEMATH_H

// Header inlines of the game, seen inlined in game/gamman and unk/TskMsgMan;
// their names are ours.

// Brings an angle back into -pi..pi.
static inline float wrapPi(float a)
{
    if (a < -3.14159265358979323846) a += 6.28318530717958647692;
    if (a > 3.14159265358979323846) a -= 6.28318530717958647692;
    return a;
}

// Copies a vector member by member; the SDK's lq/sq copy is vu0CopyVector
// (sdk/vu0copy.h).
static inline void copyVec4(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

#endif
