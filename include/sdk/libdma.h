// Sony libdma (SDK 3.0), reconstructed: only what the game's code uses.
// Function names come from tools/sce_symbols.py; the channel layout is the
// EE's DMA channel registers.
#ifndef SDK_LIBDMA_H
#define SDK_LIBDMA_H

typedef struct {
    unsigned DIR:1;
    unsigned p0:1;
    unsigned MOD:2;
    unsigned ASP:2;
    unsigned TTE:1;
    unsigned TIE:1;
    unsigned STR:1;
    unsigned p1:7;
    unsigned TAG:16;
} tD_CHCR;

// A channel's registers (D1_CHCR at 0x10009000...): CHCR first.
typedef struct {
    tD_CHCR chcr;                   // +0x00
    unsigned int p0[3];
    void *volatile madr;            // +0x10
    unsigned int p1[3];
    volatile unsigned int qwc;      // +0x20
    unsigned int p2[3];
    void *volatile tadr;            // +0x30
    unsigned int p3[3];
    void *volatile asr0;            // +0x40
    unsigned int p4[3];
    void *volatile asr1;            // +0x50
    unsigned int p5[3];
    unsigned int p6[8];
    void *volatile sadr;            // +0x80
} sceDmaChan;

// How the channels share the bus (sceDmaPutEnv).
typedef struct {
    unsigned char sts;              // +0x00: the channel that raises the stall address
    unsigned char std;              // +0x01: the channel that stalls at it
    unsigned char mfd;              // +0x02: the channel that drains the memory FIFO
    unsigned char rcycle;           // +0x03: cycles left to the CPU, 1-6 (0: none)
    unsigned short m_unk04;         // +0x04: D_PCR's high half
    unsigned short m_unk06;         // +0x06: D_PCR's low half
    unsigned short sqwc;            // +0x08
    unsigned short tqwc;            // +0x0A
    void *rbor;                     // +0x0C
    unsigned int rbsr;              // +0x10
} sceDmaEnv;

#define SCE_DMA_VIF1 1

#ifdef __cplusplus
extern "C" {
#endif

sceDmaChan *sceDmaGetChan(int id);
int sceDmaReset(int mode);
void sceDmaSend(sceDmaChan *d, void *tag);
int sceDmaSync(sceDmaChan *d, int mode, int timeout);
int sceDmaPutEnv(sceDmaEnv *env);
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);
unsigned int sceDmaPutStallAddr(void *address);
void sceDmaSendN(sceDmaChan *d, void *address, int size);
void sceDmaSendI(sceDmaChan *d, void *address, int size);
void sceDmaRecv(sceDmaChan *d);
void sceDmaRecvN(sceDmaChan *d, void *address, int size);
void sceDmaRecvI(sceDmaChan *d, void *address, int size);
int sceDmaWatch(sceDmaChan *d, void *address, int mode, int timeout);
int sceDmaPause(sceDmaChan *d);
int sceDmaRestart(sceDmaChan *d, int chcr);

#ifdef __cplusplus
}
#endif

#endif
