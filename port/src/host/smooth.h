// The picture between two of the game's, for `--improve smooth`: the game
// goes on 30 times a second and every picture it draws is drawn twice, first
// with each vertex half way from where the picture before had it.
#ifndef ROR_SMOOTH_H
#define ROR_SMOOTH_H

#include "stage.h"

namespace ror {

struct Frame {                      // all that the game sent for a picture
    std::vector<uint32_t> data;
    std::vector<Packet> packets;
};
// Makes `mid`, `now`'s data half way back to `was`. False when nothing moved, or
// when the two have too little in common (a cut to another camera).
bool smooth_between(const Frame &was, const Frame &now, std::vector<uint32_t> &mid);
void smooth_restart_threads();      // see gfx_restart_threads

}  // namespace ror

#endif
