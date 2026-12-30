// Between the DMA (dma.cpp) and what takes what it sends (gif.cpp).
#ifndef ROR_DMA_H
#define ROR_DMA_H

#include "stage.h"

#include <stdint.h>

namespace ror {

// ---- dma.cpp
const uint32_t *guest(uint32_t addr);       // what an address in a tag is, or null
void read_chain(Job &job, int channel, uint32_t tag, bool tte);

// ---- gif.cpp
Job chain_job();                            // an empty one, for read_chain
void chain_send(int channel, Job &&job);    // 1 VIF1, 2 GIF

}  // namespace ror

#endif
