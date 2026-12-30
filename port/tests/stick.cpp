// The left stick (src/host/stick.h): a finger that trembles at the rim must not
// make her change between running and walking, and half way she must still walk.
#include "../src/host/stick.h"

#include <stdio.h>

#include <initializer_list>

using namespace ror;

// A PS Vita's axis, -1 to 1, through SDL's curve and to the game's byte.
static uint8_t vita(float at)
{
    const float t = fminf(fabsf(at), 1.0f), y = t * t * (3 - 2 * t) * 32767;
    return (uint8_t)(((int)(at < 0 ? -y : y) + 32768) >> 8);
}
static float length(const uint8_t *s) { return hypotf(stick_game(s[0]), stick_game(s[1])); }

int main()
{
    int bad = 0, before = 0, after = 0, walks = 0, worst = 0;
    unsigned seed = 1;
    auto tremble = [&] { return (int)((seed = seed * 1103515245 + 12345) >> 16 & 0x7FFF) / 16383.5f * 0.015f - 0.015f; };
    for (int degrees = 0; degrees < 360; degrees += 5) {
        const float a = degrees * 0.0174532925f;
        for (const float push : {1.0f, 0.5f}) {
            Stick stick;
            int ran = -1, run = -1;
            for (int n = 0; n < 300; n++) {
                uint8_t s[2] = {vita(push * cosf(a) + tremble()), vita(push * sinf(a) + tremble())};
                const float was = atan2f(stick_game(s[1]), stick_game(s[0]));
                const int raw = length(s) > 0.97f;
                before += push == 1.0f && ran >= 0 && raw != ran;
                ran = raw;
                stick.steady(s);
                const int now = length(s) > 0.97f;
                after += run >= 0 && now != run;
                run = now;
                if (push == 1.0f) {
                    float off = fabsf(remainderf(atan2f(stick_game(s[1]), stick_game(s[0])) - was, 6.2831853f));
                    worst = off * 57.29578f > worst ? (int)(off * 57.29578f + 0.5f) : worst;
                }
            }
            if (push == 1.0f && !run)
                bad++, printf("stick: %d degrees, pushed to the rim: she walks\n", degrees);
            walks += push == 0.5f && run;
        }
    }
    uint8_t rest[2] = {0x80, 0x80};
    Stick stick;
    stick.steady(rest);
    bad += rest[0] != 0x80 || rest[1] != 0x80;
    for (int v = 0; v < 256; v++)       // the way there and back
        bad += fabsf(stick_game(stick_byte(stick_game((uint8_t)v))) - stick_game((uint8_t)v)) > 0.006f;
    printf("stick: changes between running and walking at the rim: %d as it comes, %d steadied; half way she runs in %d of 72; "
           "the direction is off by %d degrees at most\n", before, after, walks, worst);
    bad += after || walks || worst > 5 || !before;
    puts(bad ? "stick: WRONG" : "stick: OK");
    return bad != 0;
}
