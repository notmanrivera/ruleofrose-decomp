// Sony SIF RPC and DMA (SDK 3.0, libkernl), reconstructed: only what the game's
// code uses. The layouts are those of Arc the Lad's debug information
// (notes/research/R25-rx-types.md).
#ifndef SDK_SIFRPC_H
#define SDK_SIFRPC_H

typedef struct {
    void *paddr;                    // +0x00
    unsigned int pid;               // +0x04
    int tid;                        // +0x08
    unsigned int mode;              // +0x0C
} sceSifRpcData;

typedef struct {
    sceSifRpcData rpcd;             // +0x00
    unsigned int command;           // +0x10
    void *buff;                     // +0x14
    void *cbuff;                    // +0x18
    void (*func)(void *);           // +0x1C
    void *para;                     // +0x20
    void *serve;                    // +0x24
} sceSifClientData;

typedef struct {
    sceSifRpcData rpcd;             // +0x00
    void *src;                      // +0x10
    void *dest;                     // +0x14
    int size;                       // +0x18
} sceSifReceiveData;

typedef struct {
    unsigned int data;              // +0x00
    unsigned int addr;              // +0x04
    unsigned int size;              // +0x08
    unsigned int mode;              // +0x0C
} sceSifDmaData;

#define SIF_RPCM_NOWAIT 1

#ifdef __cplusplus
extern "C" {
#endif

int sceSifBindRpc(sceSifClientData *client, unsigned int request, unsigned int mode);
int sceSifCallRpc(sceSifClientData *client, unsigned int command, unsigned int mode, void *send, int send_size,
                  void *receive, int receive_size, void (*end_func)(void *), void *end_param);
int sceSifCheckStatRpc(sceSifClientData *client);
int sceSifGetOtherData(sceSifReceiveData *receive, void *src, void *dest, int size, unsigned int mode);
unsigned int sceSifSetDma(sceSifDmaData *data, int count);
int sceSifDmaStat(unsigned int id);
void sceSifInitRpc(unsigned int mode);
void sceSifExitCmd(void);
void sceSifAddCmdHandler(int command, void (*handler)(void *, void *), void *data);
void sceSifRemoveCmdHandler(int command);
void sceSifWriteBackDCache(void *start, int size);
int sceSifLoadModule(const char *filename, int args, const char *argp);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);

#ifdef __cplusplus
}
#endif

#endif
