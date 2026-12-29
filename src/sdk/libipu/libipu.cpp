// The IPU's DMA. C, reconstructed from the game's machine code.
#include "ipulocal.h"

static void setD3_CHCR(unsigned int value) {
    SET_CHCR(D3_CHCR, value)
}

static void setD4_CHCR(unsigned int value) {
    SET_CHCR(D4_CHCR, value)
}

void sceIpuStopDMA(sceIpuDmaEnv *env) {
    setD4_CHCR(1);
    env->m_d4madr = *D4_MADR;
    env->m_d4tadr = *D4_TADR;
    env->m_d4qwc = *D4_QWC;
    env->m_d4chcr = *D4_CHCR;
    while (*IPU_CTRL & 0xF0) {
    }
    setD3_CHCR(0);
    env->m_d3madr = *D3_MADR;
    env->m_d3qwc = *D3_QWC;
    env->m_d3chcr = *D3_CHCR;
    env->m_ipubp = *IPU_BP;
    env->m_ipuctrl = *IPU_CTRL;
}

// The IPU has taken more than it has used: the transfer goes back to there.
void sceIpuRestartDMA(sceIpuDmaEnv *env) {
    int bp = env->m_ipubp & 0x7F;
    int ahead = ((env->m_ipubp >> 16) & 3) + ((env->m_ipubp >> 8) & 0xF);
    int madr = env->m_d4madr - ahead * 16;
    int qwc = env->m_d4qwc + ahead;

    if (env->m_d3madr && env->m_d3qwc) {
        *D3_MADR = env->m_d3madr;
        *D3_QWC = env->m_d3qwc;
        setD3_CHCR(env->m_d3chcr | CHCR_STR);
    }
    WAIT_IPU()
    *IPU_CMD = bp;
    WAIT_IPU()
    if (madr && qwc) {
        *D4_MADR = madr;
        *D4_TADR = env->m_d4tadr;
        *D4_QWC = qwc;
        setD4_CHCR(env->m_d4chcr | CHCR_STR);
    }
}

int sceIpuSync(int mode, int timeout) {
    int busy = 0;

    switch (mode) {
    case 0:
        WAIT_IPU()
        busy = 0;
        break;
    case 1:
        busy = (unsigned int)*IPU_CTRL >> 31;
        break;
    }
    return busy;
}
