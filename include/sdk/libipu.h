// Sony libipu (SDK 3.0), reconstructed from the game's machine code.
// Function names come from tools/sce_symbols.py; the types are ours.
#ifndef SDK_LIBIPU_H
#define SDK_LIBIPU_H

// What sceIpuStopDMA keeps for sceIpuRestartDMA.
typedef struct {
    unsigned int m_d4madr;          // +0x00
    unsigned int m_d4tadr;          // +0x04
    unsigned int m_d4qwc;           // +0x08
    unsigned int m_d4chcr;          // +0x0C
    unsigned int m_d3madr;          // +0x10
    unsigned int m_d3qwc;           // +0x14
    unsigned int m_d3chcr;          // +0x18
    unsigned int m_ipubp;           // +0x1C
    unsigned int m_ipuctrl;         // +0x20
} sceIpuDmaEnv;                     // 0x24

#ifdef __cplusplus
extern "C" {
#endif

void sceIpuInit(void);
void sceIpuStopDMA(sceIpuDmaEnv *env);
void sceIpuRestartDMA(sceIpuDmaEnv *env);
int sceIpuSync(int mode, int timeout);

#ifdef __cplusplus
}
#endif

#endif
