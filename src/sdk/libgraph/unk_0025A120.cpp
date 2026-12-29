#include "sdk/libgraph.h"
#include "sdk/eeregs.h"
#include "sdk/stdio.h"

int sceGsExecLoadImage(sceGsLoadImage *lp, const void *srcaddr) {
    unsigned int count = 0;

    while (*D2_CHCR & CHCR_STR) {
        if (count++ > 0x1000000) {
            scePrintf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = 6;
    SET_DMA_ADDRESS(D2_MADR, lp);
    *D2_CHCR = 0x101;
    while (*D2_CHCR & CHCR_STR) {
        if (count++ > 0x1000000) {
            scePrintf("sceGsExecLoadImage: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    *D2_QWC = lp->giftag1.NLOOP;
    SET_DMA_ADDRESS(D2_MADR, srcaddr);
    *D2_CHCR = 0x101;
    return 0;
}
