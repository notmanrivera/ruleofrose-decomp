#include "include_asm.h"
#include "sdk/libgraph.h"
#include "sdk/eeregs.h"
#include "sdk/stdio.h"

// C .data/.bss: all of it is here; only the function is still asm.
static unsigned int g_maskPath3[4] __attribute__((aligned(16))) = {0x06000000}; // VIF code: path 3 open again

#define TIMEOUT 0x1000000

// NON_MATCHING: registers: blocks/rest swapped, the return value taken early.
#ifdef NON_MATCHING
int sceGsExecStoreImage(sceGsStoreImage *sp, void *dstaddr) {
    int extra = 0, bytes = 0, blocks = 0, rest = 0;
    unsigned int count = 0;
    int height2 = 0;
    int i, size, imr, sent;
    int width = sp->trxreg & 0xFFF;
    int height = (sp->trxreg >> 32) & 0xFFF;
    int psm = (sp->bitbltbuf >> 24) & 0x3F;
    u_long128 buffer[1];

// What the DMA moves in blocks of eight quadwords, the quadwords left and the
// bytes of the last one; the GS sends whole rows, so the rest is thrown away.
#define SPLIT(quadwords, total) \
    { \
        int count16 = quadwords; \
        bytes = size & 0xF; \
        blocks = count16 & 0xFFFFFFF8; \
        rest = count16 & 7; \
        if (bytes == 0) { \
            height2 = height; \
            extra = 0; \
        } else { \
            sent = total; \
            extra = sent - blocks - rest - 1; \
        } \
    }

    switch (psm) {
    case 0:
    case 48:
        size = width * height * 4;
        SPLIT(size >> 4, (height2 = (height + 3) & 0xFFFFFFFC, width * height2 >> 2))
        break;
    case 1:
    case 49:
        size = width * height * 3;
        SPLIT(size >> 4, (height2 = (height + 15) & 0xFFFFFFF0, width * height2 * 3 >> 4))
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        size = width * height * 2;
        SPLIT(size >> 4, (height2 = (height + 7) & 0xFFFFFFF8, width * height2 >> 3))
        break;
    case 19:
    case 27:
        size = width * height;
        SPLIT(size >> 4, (height2 = (height + 7) & 0xFFFFFFF8, width * height2 >> 4))
        break;
    case 20:
    case 36:
    case 44:
        size = width * height;
        SPLIT(size >> 5; size = size >> 1, (height2 = (height + 7) & 0xFFFFFFF8, width * height2 >> 5))
        break;
    }
    if (bytes) {
        *(u_long64 *)((unsigned int)&sp->trxreg | 0x20000000) = (u_long64)(int)(sp->trxreg & 0xFFF) | ((u_long64)height2 << 32);
    }
    while (*D1_CHCR & CHCR_STR) {
        if (count++ > TIMEOUT) {
            scePrintf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
            return -1;
        }
    }
    imr = GsPutIMR(GsGetIMR() | 0x200);
    *GS_CSR_REG = 2;
    *D1_QWC = 7;
    SET_DMA_ADDRESS(D1_MADR, sp)
    *D1_CHCR = 0x101;
    while (*D1_CHCR & CHCR_STR) {
        if (count++ > TIMEOUT) {
            scePrintf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
            return -1;
        }
    }
    while (!(*GS_CSR_REG & 2)) {
        if (count++ > TIMEOUT) {
            scePrintf("sceGsExecStoreImage: GS does not terminate\r\n");
            *VIF1_FIFO = *(u_long128 *)g_maskPath3;
            return -1;
        }
    }
    *VIF1_STAT = 0x800000;
    *GS_BUSDIR = 1;
    if (blocks) {
        *D1_QWC = blocks;
        SET_DMA_ADDRESS(D1_MADR, dstaddr)
        *D1_CHCR = 0x100;
        while (*D1_CHCR & CHCR_STR) {
            if (count++ > TIMEOUT) {
                scePrintf("sceGsExecStoreImage: DMA Ch.1 (GS->MEM) does not terminate\r\n");
                *GS_CSR_REG = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
    }

#define WAIT_FIFO() \
    while (!(*VIF1_STAT & 0x1F000000)) { \
        if (count++ > TIMEOUT) { \
            scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n"); \
            *GS_CSR_REG = 0x100; \
            *GS_BUSDIR = 0; \
            *GIF_CTRL = 1; \
            *VIF1_FBRST = 1; \
            return -1; \
        } \
    }

    for (i = 0; i < rest; i++) {
        WAIT_FIFO()
        ((u_long128 *)dstaddr)[blocks + i] = *VIF1_FIFO;
    }
    if (bytes) {
        WAIT_FIFO()
        buffer[0] = *VIF1_FIFO;
        for (i = 0; i < bytes; i++) {
            ((unsigned char *)&((u_long128 *)dstaddr)[blocks + rest])[i] = ((unsigned char *)buffer)[i];
        }
        for (i = 0; i < extra; i++) {
            WAIT_FIFO()
            buffer[0] = *VIF1_FIFO;
        }
    }
    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    GsPutIMR(imr);
    *GS_CSR_REG = 2;
    *VIF1_FIFO = *(u_long128 *)g_maskPath3;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libgraph/graph018", sceGsExecStoreImage);
#endif
