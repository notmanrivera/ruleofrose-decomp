#ifndef UTL_WRAPPI_H
#define UTL_WRAPPI_H

// Brings an angle back into -pi..pi: a header inline of the game (its name is
// ours), seen inlined in game/gamman and unk/TskMsgMan.
static inline float wrapPi(float a)
{
    if (a < -3.14159265358979323846) a += 6.28318530717958647692;
    if (a > 3.14159265358979323846) a -= 6.28318530717958647692;
    return a;
}

#endif
