// The left stick, made as steady as the game needs it. She runs only from 0.97
// of a stick's length on (pcReadMoveStick), and each change between running and
// walking starts a motion again. A DualShock 2 goes past that at its rim, in a
// diagonal too. Newer pads are round: a PS Vita's in a diagonal, through SDL's
// curve, comes to 0.97 to 1.02, so a finger that trembles made her stop and start.
#ifndef ROR_STICK_H
#define ROR_STICK_H

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

namespace ror {

// What BedPad makes of one axis (src/bed/bedpad.cpp), and the byte that gives it.
inline float stick_game(uint8_t at)
{
    return at < 0x60 ? (at - 96.0f) / 96.0f : at > 0xA0 ? (at - 160.0f) / 95.0f : 0.0f;
}
inline uint8_t stick_byte(float game)
{
    return (uint8_t)(game < 0 ? 96.5f + 96.0f * game : game > 0 ? 160.5f + 95.0f * game : 128.0f);
}

class Stick {
public:
    void steady(uint8_t xy[2])
    {
        // It trembles by a few steps at rest in one place: the game takes each for a new direction.
        if (abs(xy[0] - m_at[0]) > STILL || abs(xy[1] - m_at[1]) > STILL) {
            m_at[0] = xy[0];
            m_at[1] = xy[1];
        }
        const float x = stick_game(m_at[0]), y = stick_game(m_at[1]), length = sqrtf(x * x + y * y);
        // Near its rim it is all the way there, and stays so until it is clearly back.
        m_full = length >= (m_full ? 0.72f : 0.82f);
        const float by = m_full ? 1.0f / length : 1.0f;
        xy[0] = m_full ? stick_byte(x * by) : m_at[0];
        xy[1] = m_full ? stick_byte(y * by) : m_at[1];
    }

private:
    enum { STILL = 3 };
    uint8_t m_at[2] = {0x80, 0x80};
    bool m_full = false;
};

}  // namespace ror

#endif
