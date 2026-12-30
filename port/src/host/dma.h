// Between the DMA (dma.cpp) and what takes what it sends (gif.cpp).
#ifndef ROR_DMA_H
#define ROR_DMA_H

#include "stage.h"

#include <stdint.h>

namespace ror {

// ---- dma.cpp
const uint32_t *guest(uint32_t addr);       // what an address in a tag is, or null
// `way`: --chain. 0 copies as it always did, to compare with; 3, the best of six on a PS Vita, has kept its number. Both bring the same.
// `refs`: `job` also says where its pieces by reference come from. Its pictures it always has.
void read_chain(Job &job, int channel, uint32_t tag, bool tte, int way, bool refs = true);

// ---- gif.cpp
Job chain_job();                            // an empty one, for read_chain
void chain_send(int channel, Job &&job, bool refs = true);     // 1 VIF1, 2 GIF

}  // namespace ror

#endif
