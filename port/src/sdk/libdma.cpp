// libdma: the game sends GIF/VIF packets by DMA. gif.cpp takes a whole
// transfer at once, inside sceDmaSend. sceDmaGetChan returns the channel's registers where the port has them,
// so code that reads or writes them directly keeps working.
#include "../host/runtime.h"
#include "../host/spent.h"
#include "../host/stub_runtime.h"

using namespace ror;

extern "C" {

// D0_CHCR (VIF0) at 0x10008000, then one channel every 0x400 up to 0x1000D400.
void *sceDmaGetChan(int id)
{
    ROR_SDK("libdma");
    static const unsigned int base[] = {0x10008000, 0x10009000, 0x1000A000, 0x1000B000,
                                        0x1000B400, 0x1000C000, 0x1000C400, 0x1000C800,
                                        0x1000D000, 0x1000D400};
    if (id < 0 || id >= 10)
        return 0;
    return hardware_at(base[id]);
}

int sceDmaReset(int)
{
    ROR_SDK("libdma");
    return 0;
}

void sceDmaSend(void *channel, void *tag)
{
    ROR_SDK("libdma");
    const Spend time(SPENT_SEND);
    const unsigned int regs = ee_register((unsigned int)(uintptr_t)channel);
    const bool tte = *(const volatile unsigned int *)channel >> 6 & 1;
    if (regs == 0x10009000 || regs == 0x1000A000)
        dma_chain(regs == 0x10009000 ? 1 : 2, (unsigned int)(uintptr_t)tag, tte);
}

// Every transfer finished at once: 0 is "done".
int sceDmaSync(void *, int, int)
{
    ROR_SDK("libdma");
    dma_waited();
    return 0;
}

}  // extern "C"
