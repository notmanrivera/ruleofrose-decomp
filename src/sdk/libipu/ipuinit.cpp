// Gives the IPU MPEG's default quantisation matrices and a palette. C, reconstructed from the
// game's machine code.
#include "ipulocal.h"

char g_ipuVersion[16] __attribute__((aligned(16))) = "PsIIlibipu  3000";

// What the FIFO takes at once.
typedef union {
    unsigned int m_words[4];
    volatile u_long128 m_quad;
} IpuWords;                         // 0x10

// The intra matrix (ISO 11172-2, in zigzag order), then a flat one for the others.
static IpuWords s_quantiser[5] = {
    {{0x13101008, 0x16161310, 0x16161616, 0x1B1A181A}},
    {{0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222}},
    {{0x1B1B1D1D, 0x20201D1D, 0x26252222, 0x22232325}},
    {{0x28262623, 0x30302828, 0x38382E2E, 0x5345453A}},
    {{0x10101010, 0x10101010, 0x10101010, 0x10101010}},
};
static IpuWords s_palette[2] = {
    {{0x04210000, 0x03E00842, 0x14A51084, 0x1CE718C6}},
    {{0x2529001F, 0x7C00294A, 0x35AD318C, 0x39CE7FFF}},
};

static void setD4_CHCR(unsigned int value) {
    SET_CHCR(D4_CHCR, value)
}

void sceIpuInit(void) {
    setD4_CHCR(1);
    *IPU_CTRL = 0x40000000;
    WAIT_IPU()
    *IPU_CMD = 0;
    WAIT_IPU()
    *IPU_IN_FIFO = s_quantiser[0].m_quad;
    *IPU_IN_FIFO = s_quantiser[1].m_quad;
    *IPU_IN_FIFO = s_quantiser[2].m_quad;
    *IPU_IN_FIFO = s_quantiser[3].m_quad;
    *IPU_IN_FIFO = s_quantiser[4].m_quad;
    *IPU_IN_FIFO = s_quantiser[4].m_quad;
    *IPU_IN_FIFO = s_quantiser[4].m_quad;
    *IPU_IN_FIFO = s_quantiser[4].m_quad;
    *IPU_CMD = 0x50000000;
    WAIT_IPU()
    *IPU_CMD = 0x58000000;
    WAIT_IPU()
    *IPU_IN_FIFO = s_palette[0].m_quad;
    *IPU_IN_FIFO = s_palette[1].m_quad;
    *IPU_CMD = 0x60000000;
    WAIT_IPU()
    *IPU_CMD = 0x90000000;
    WAIT_IPU()
    *IPU_CTRL = 0x40000000;
    WAIT_IPU()
    *IPU_CMD = 0;
    WAIT_IPU()
}
