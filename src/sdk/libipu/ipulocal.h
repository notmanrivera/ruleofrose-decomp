// The IPU's registers and its two DMA channels, for the files of libipu.
#ifndef SDK_LIBIPU_IPULOCAL_H
#define SDK_LIBIPU_IPULOCAL_H

#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libipu.h"

#define D3_CHCR EE_REG32(0x1000B000)
#define D3_MADR EE_REG32(0x1000B010)
#define D3_QWC EE_REG32(0x1000B020)
#define D4_CHCR EE_REG32(0x1000B400)
#define D4_MADR EE_REG32(0x1000B410)
#define D4_QWC EE_REG32(0x1000B420)
#define D4_TADR EE_REG32(0x1000B430)

#define IPU_CMD EE_REG32(0x10002000)
#define IPU_CTRL ((volatile int *)EE_REGISTER(0x10002010))
#define IPU_BP EE_REG32(0x10002020)
#define IPU_IN_FIFO ((volatile u_long128 *)EE_REGISTER(0x10007010))

// Bit 31 of the control register: a command is running.
#define WAIT_IPU() \
    while (*IPU_CTRL < 0) { \
    }

// Writes a channel's control with the DMA controller held.
#define SET_CHCR(chcr, value) \
    { \
        int on = DIntr(); \
        *D_ENABLEW = *D_ENABLER | 0x10000; \
        *(chcr) = value; \
        *D_ENABLEW = *D_ENABLER & ~0x10000; \
        if (on) { \
            EIntr(); \
        } \
    }

#endif
