#include "sdk/libgraph.h"
#include "sdk/eeregs.h"
#include "sdk/stdio.h"

int sceGsPutDrawEnv(sceGifTag *giftag) {
    unsigned int count = 0;

    while (*D2_CHCR & CHCR_STR) {
        if (count++ > 0x1000000) {
            scePrintf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = giftag->NLOOP + 1;
    SET_DMA_ADDRESS(D2_MADR, giftag);
    *D2_CHCR = 0x101;
    return 0;
}
