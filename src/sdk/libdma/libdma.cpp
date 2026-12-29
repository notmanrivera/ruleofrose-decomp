// The DMA controller's library. C, reconstructed from the game's machine code.
#include "sdk/libdma.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/stdio.h"

#define TIMEOUT 0x1000000

// A channel's CHCR as a number, read again every time.
#define CHCR(d) (*(volatile unsigned int *)&(d)->chcr)

char g_dmaVersion[16] __attribute__((aligned(16))) = "PsIIlibdma  3000";
static sceDmaChan *g_dmaChannels[10] = {
    (sceDmaChan *)0x10008000, (sceDmaChan *)0x10009000, (sceDmaChan *)0x1000A000,
    (sceDmaChan *)0x1000B000, (sceDmaChan *)0x1000B400, (sceDmaChan *)0x1000C000,
    (sceDmaChan *)0x1000C400, (sceDmaChan *)0x1000C800, (sceDmaChan *)0x1000D000,
    (sceDmaChan *)0x1000D400,
};
static sceDmaEnv g_dmaEnv;

static void WaitDma(sceDmaChan *d) {
    int timeout = TIMEOUT;

    while (CHCR(d) & CHCR_STR) {
        if (--timeout < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

static void WatchDma(sceDmaChan *d, void *address, int count) {
    int timeout = count ? count : TIMEOUT;

    while (d->madr < address) {
        if (--timeout < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

// The scratchpad's address as the DMA controller wants it.
static void *CheckAddress(unsigned int address) {
    if ((address >> 28) == 7) {
        address &= 0x0FFFFFFF;
        address |= 0x80000000;
    }
    return (void *)address;
}

static void memclr(char *p, int size) {
    while (size-- != 0) {
        *p++ = 0;
    }
}

sceDmaChan *sceDmaGetChan(int id) {
    if ((unsigned int)id < 10) {
        return g_dmaChannels[id];
    }
    return 0;
}

int sceDmaReset(int mode) {
    // The channels to clear: not those of the IOP (5 to 7).
    static const int clear[10] = {1, 1, 1, 1, 1, 0, 0, 0, 1, 1};
    sceDmaEnv env;
    int i;
    int enabled = *D_CTRL & 1;

    for (i = 0; i < 10; i++) {
        if (clear[i]) {
            sceDmaChan *d = g_dmaChannels[i];

            d->sadr = 0;
            CHCR(d) = 0;
            d->tadr = 0;
            d->madr = 0;
            d->asr1 = 0;
            d->asr0 = 0;
        }
    }
    *D_STAT = 0xFF1F;
    *D_STAT = *D_STAT & 0xFF1F0000;
    memclr((char *)&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1) {
        *D_CTRL = *D_CTRL | 1;
    }
    return enabled;
}

int sceDmaPutEnv(sceDmaEnv *env) {
    static const unsigned char stallSource[10] = {0, 0, 0, 3, 0, 1, 0, 0, 2, 0};
    static const unsigned char stallDrain[10] = {0, 1, 2, 0, 0, 0, 3};
    static const unsigned char fifoDrain[10] = {0, 2, 3};
    unsigned int ctrl = *D_CTRL;
    unsigned int pcr = *D_PCR;
    unsigned int sqwc = *D_SQWC;
    unsigned int rbor = *D_RBOR;
    unsigned int rbsr = *D_RBSR;

    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcycle >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (stallSource[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (stallDrain[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (fifoDrain[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->m_unk04 << 16) | env->m_unk06;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (unsigned int)env->rbor;
    rbsr = env->rbsr;
    *D_CTRL = ctrl;
    *D_PCR = pcr;
    *D_SQWC = sqwc;
    *D_RBOR = rbor;
    *D_RBSR = rbsr;
    g_dmaEnv = *env;
    return 0;
}

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env) {
    *env = g_dmaEnv;
    return env;
}

unsigned int sceDmaPutStallAddr(void *address) {
    unsigned int old = *D_STADR;

    *D_STADR = (unsigned int)address;
    return old;
}

void sceDmaSend(sceDmaChan *d, void *tag) {
    tag = CheckAddress((unsigned int)tag);
    WaitDma(d);
    if (d->tadr != (void *)-1) {
        d->tadr = tag;
    }
    d->qwc = 0;
    d->chcr.MOD = 1;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

void sceDmaSendN(sceDmaChan *d, void *address, int size) {
    address = CheckAddress((unsigned int)address);
    WaitDma(d);
    if (d->madr != (void *)-1) {
        d->madr = address;
    }
    d->qwc = size;
    d->chcr.MOD = 0;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

void sceDmaSendI(sceDmaChan *d, void *address, int size) {
    address = CheckAddress((unsigned int)address);
    WaitDma(d);
    if (d->madr != (void *)-1) {
        d->madr = address;
    }
    d->qwc = size;
    d->chcr.MOD = 2;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

void sceDmaRecv(sceDmaChan *d) {
    WaitDma(d);
    d->qwc = 0;
    d->chcr.MOD = 1;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

void sceDmaRecvN(sceDmaChan *d, void *address, int size) {
    address = CheckAddress((unsigned int)address);
    WaitDma(d);
    if (d->madr != (void *)-1) {
        d->madr = address;
    }
    d->qwc = size;
    d->chcr.MOD = 0;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

void sceDmaRecvI(sceDmaChan *d, void *address, int size) {
    address = CheckAddress((unsigned int)address);
    WaitDma(d);
    if (d->madr != (void *)-1) {
        d->madr = address;
    }
    d->qwc = size;
    d->chcr.MOD = 2;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

int sceDmaSync(sceDmaChan *d, int mode, int timeout) {
    if (mode == 1) {
        return d->chcr.STR;
    }
    WaitDma(d);
    return 0;
}

int sceDmaWatch(sceDmaChan *d, void *address, int mode, int timeout) {
    if (mode == 1) {
        return d->madr < address;
    }
    WatchDma(d, address, timeout);
    return 0;
}

// Stops a channel; D_ENABLEW holds the whole controller while it does.
int sceDmaPause(sceDmaChan *d) {
    int enabled = DIntr();
    unsigned int hold = *D_ENABLER;
    unsigned int ctrl;
    unsigned int chcr;

    if (!(hold & 0x10000)) {
        *D_ENABLEW = hold | 0x10000;
    }
    ctrl = *D_CTRL;
    chcr = CHCR(d);
    CHCR(d) = chcr & ~CHCR_STR;
    *D_ENABLEW = hold;
    if (enabled) {
        EIntr();
    }
    return chcr;
}

int sceDmaRestart(sceDmaChan *d, int chcr) {
    unsigned int old = CHCR(d);

    CHCR(d) = chcr;
    return (old >> 8) & 1;
}
