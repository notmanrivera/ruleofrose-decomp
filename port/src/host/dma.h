// Between the DMA (dma.cpp) and what takes what it sends (gif.cpp).
#ifndef ROR_DMA_H
#define ROR_DMA_H

#include "stage.h"

#include <stdint.h>

namespace ror {

// ---- dma.cpp
const uint32_t *guest(uint32_t addr);       // what an address in a tag is, or null
// How the pieces of a chain are copied (--chain). All bring the same; which is the quickest only a PS Vita can say.
struct ChainWay {
    const char *name;
    uint32_t lines;                         // of the cache, asked for before they are copied; 0: some pieces ahead, each tag looked at from all sides
    bool to;                                // the place that they go to is asked for, too
};
enum { CHAIN_WAYS = 6, CHAIN_TRY = -1 };    // -1: by turns, and the log compares them
extern const ChainWay g_chain_ways[CHAIN_WAYS];
// `refs`: `job` also says where its pieces by reference come from. Its pictures it always has.
void read_chain(Job &job, int channel, uint32_t tag, bool tte, int way = 0, bool refs = true);

// ---- gif.cpp
Job chain_job();                            // an empty one, for read_chain
void chain_send(int channel, Job &&job, bool refs = true);     // 1 VIF1, 2 GIF

}  // namespace ror

#endif
