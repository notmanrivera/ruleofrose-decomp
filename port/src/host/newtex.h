#pragma once
#include <stdint.h>

#include <vector>

namespace ror {
// --improve textures: larger pictures in place of the game's, from the user's
// own folder (--textures DIR, by default `textures`): NAME.png, where NAME is
// what new_name() makes of the game's picture. Each may be 2, 4 or 8 times as
// large; alpha is the PS2's (128 is solid). --dump-textures DIR writes the
// game's, with those names. They are the game's: do not publish them.
// The same alpha all over (`alpha`; else -1) does not count: many of the game's
// say 0 and are drawn without it.
uint64_t new_name(const std::vector<uint32_t> &pixels, int w, int h, int &alpha);
void new_dump(uint64_t name, const std::vector<uint32_t> &pixels, int w, int h);
bool new_wanted();                  // --dump-textures, or the option with a folder
bool new_exists(uint64_t name);     // asks for it to be read, by another thread
enum NewState { NEW_WAIT, NEW_READY, NEW_NONE };
NewState new_take(uint64_t name, int w, int h, int alpha, std::vector<uint32_t> &pixels, int &times);     // READY: once. Without a window it waits.
}
