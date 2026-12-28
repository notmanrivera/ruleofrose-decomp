// The test of the moved memory: the part for the DMA (gif.cpp). The functions
// are gif.cpp's own, so the file is included.
#include "../src/host/gif.cpp"

#include "guest.h"

namespace ror {
volatile long g_vsyncs;
bool smooth_between(Frame &, Frame &, std::vector<uint32_t> &) { return false; }
void smooth_restart_threads() {}
}

using namespace ror;

const uint32_t *gif_guest(uint32_t addr) { return guest(addr); }

void vif1_chain(uint32_t tag)
{
    memset(g_vu1_mem, 0, sizeof g_vu1_mem);
    dma_chain(1, tag, false);
    wait_all();
}

const uint32_t *vu1_word(uint32_t quadword) { return (const uint32_t *)(g_vu1_mem + 16 * quadword); }
