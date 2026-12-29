// The IPU turns a decoded picture into RGB (its CSC command).
// C, reconstructed from the game's machine code.
#include "mpeglocal.h"

// The IPU's CSC command takes at most this many macroblocks.
#define CSC_BLOCKS 0x3FF
#define CSC_QWC (CSC_BLOCKS * 0x40)
#define CSC_BYTES (CSC_QWC * 0x10)

// A picture that needs several commands: _ch3dmaCSC gives the next one.
typedef struct {
    volatile int m_done;            // +0x00
    int m_error;                    // +0x04
    int m_blocks;                   // +0x08
    unsigned int m_to;              // +0x0C
    int m_parts;                    // +0x10
} CscEnv;                           // 0x14

// A picture that needs several transfers: _ch4dma gives the next one.
typedef struct {
    unsigned int m_qwc;             // +0x00
    unsigned int m_from;            // +0x04
} Ch4Env;                           // 0x08

static int _ch3dmaCSC(int channel, void *arg);
static int _ch4dma(int channel, void *arg);

static __inline__ void _waitIpu(void) {
    while (IPU_BUSY()) {
    }
}

static __inline__ void _doCSC(sceMpegSys *sys, unsigned char *to, int blocks) {
    sceMpegCbData data;

    int qwc = blocks * 0x40;

    _waitIpu();
    SET_D3(0x100, PHYSICAL(to), qwc)
    _ipuCommand(sys, blocks | 0x70000000);
    data.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(sys->m_mpeg, &data);
    while (*D3_CHCR >> 8 & 1) {
    }
    _waitIpu();
}

static void _doCSC2(sceMpegSys *sys, unsigned char *to, int blocks) {
    sceMpegCbData data;
    CscEnv env;
    int handler;
    int on;
    volatile unsigned int *madr;
    volatile unsigned int *qwc;
    volatile unsigned int *chcr;

    env.m_parts = blocks / CSC_BLOCKS + 1;
    env.m_blocks = blocks;
    env.m_to = PHYSICAL(to + CSC_BYTES);
    env.m_error = 0;
    env.m_done = 0;
    _waitIpu();
    handler = AddDmacHandler2(3, _ch3dmaCSC, 0, &env);
    *D_STAT = 8;
    EnableDmac(3);
    on = DIntr();
    madr = D3_MADR;
    qwc = D3_QWC;
    chcr = D3_CHCR;
    *madr = PHYSICAL(to);
    *qwc = CSC_QWC;
    *chcr = 0x100;
    if (on) {
        EIntr();
    }
    *IPU_CMD = 0x70000000 | CSC_BLOCKS;
    data.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(sys->m_mpeg, &data);
    while (env.m_done < env.m_parts) {
    }
    if (env.m_error) {
        _sceMpegError(sys, "CSC handler error\n");
    }
    _waitIpu();
    DisableDmac(3);
    RemoveDmacHandler(3, handler);
}

void _sceMpegCscStoreRefImage(sceMpegSys *sys, RefImage *image) {
    sceMpegCbData data;
    Ch4Env env;
    int blocks = image->m_mbWidth * image->m_mbHeight;
    int handler;

    data.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(sys->m_mpeg, &data);
    if (*IPU_CTRL & 0x4000) {
        *IPU_CTRL = 0x40000000;
    }
    _waitIpu();
    _ipuCommand(sys, 0);
    _waitIpu();
    FlushCache(0);
    env.m_qwc = blocks * 0x18;
    env.m_from = PHYSICAL(image->m_data);
    if (env.m_qwc > 0xFFFF) {
        handler = AddDmacHandler2(4, _ch4dma, 0, &env);
        *D_STAT = 0x10;
        EnableDmac(4);
        SET_D4(0x101, env.m_from, 0xFFFF)
        env.m_from = PHYSICAL(env.m_from + 0xFFFF0);
        env.m_qwc -= 0xFFFF;
        if (blocks <= CSC_BLOCKS) {
            _doCSC(sys, sys->m_image, blocks);
        } else {
            _doCSC2(sys, sys->m_image, blocks);
        }
        DisableDmac(4);
        RemoveDmacHandler(4, handler);
    } else {
        SET_D4(0x101, PHYSICAL(image->m_data), env.m_qwc)
        env.m_qwc = 0;
        if (blocks <= CSC_BLOCKS) {
            _doCSC(sys, sys->m_image, blocks);
        } else {
            _doCSC2(sys, sys->m_image, blocks);
        }
    }
    data.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(sys->m_mpeg, &data);
}

static int _ch3dmaCSC(int channel, void *arg) {
    CscEnv *env = (CscEnv *)arg;

    *D_STAT = 8;
    env->m_done++;
    if (*D3_QWC || *D3_CHCR & 0x100) {
        env->m_error = 1;
        ExitHandler();
        return 0;
    }
    if (env->m_done < env->m_parts - 1) {
        *D3_MADR = env->m_to;
        *D3_QWC = CSC_QWC;
        *D3_CHCR = 0x100;
        *IPU_CMD = 0x70000000 | CSC_BLOCKS;
        env->m_to = PHYSICAL(env->m_to + CSC_BYTES);
    } else if (env->m_done == env->m_parts - 1) {
        env->m_blocks -= env->m_done * CSC_BLOCKS;
        *D3_MADR = env->m_to;
        *D3_QWC = env->m_blocks * 0x40;
        *D3_CHCR = 0x100;
        *IPU_CMD = env->m_blocks | 0x70000000;
    }
    ExitHandler();
    return 0;
}

static int _ch4dma(int channel, void *arg) {
    Ch4Env *env = (Ch4Env *)arg;

    *D_STAT = 0x10;
    if (env->m_qwc == 0) {
        ExitHandler();
        return 1;
    }
    if (env->m_qwc > 0xFFFF) {
        *D4_MADR = env->m_from;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
        env->m_from = PHYSICAL(env->m_from + 0xFFFF0);
        env->m_qwc -= 0xFFFF;
    } else {
        *D4_MADR = env->m_from;
        *D4_QWC = env->m_qwc;
        *D4_CHCR = 0x101;
        env->m_qwc = 0;
    }
    ExitHandler();
    return 0;
}
