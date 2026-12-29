// Sony libdbc (SDK 3.0), reconstructed: only what the game's code uses.
// Function names come from tools/sce_symbols.py; the rest is ours.
#ifndef SDK_LIBDBC_H
#define SDK_LIBDBC_H

#include "target.h"

typedef struct {
    u_long64 field0 : 14;
    u_long64 field1 : 2;
    u_long64 field2 : 8;
    u_long64 field3 : 8;
} sceDbcHdr;

// A header, and the word that the functions take.
typedef union {
    sceDbcHdr bits;
    int value;
} sceDbcHdrValue;

typedef struct {
    int option;                     // +0x00
    int type;                       // +0x04: 1, a pad
    int port;                       // +0x08
    int slot;                       // +0x0C
    int number;                     // +0x10
    unsigned char name[16];         // +0x14
} sceDbcSocketParam;                // 0x24

#ifdef __cplusplus
extern "C" {
#endif

int sceDbcGetModVersion(void);
int sceDbcInit(void);
int sceDbcEnd(void);
int sceDbcGetIopDmabuff(void);
int sceDbcSetWorkAddr(void *work);
int sceDbcCreateSocket(sceDbcSocketParam *param, void *dma0, void *dma1);
int sceDbcDeleteSocket(int socket);
int sceDbcGetDepNumber(int socket);
int sceDbcGetConnection(int socket);
int sceDbcInitSocket(int socket);
int sceDbcResetSocket(int socket);
int sceDbcGetDeviceStatus(int socket);
int func_0026AA00(sceDbcSocketParam *param);
int sceDbcSRData(int socket, int hdr, int *size, unsigned char *data, int *rsize, unsigned char *rdata);
int sceDbcSendData(int socket, int hdr, int *size, unsigned char *data);
int sceDbcSendData2(int socket, int hdr, int *size, unsigned char *data);
int sceDbcSendData3(int socket, int hdr, int *size, unsigned char *data, void (*end_func)(void *));
int sceDbcReceiveData(int socket, int hdr, int *rsize, void *rdata);

#ifdef __cplusplus
}
#endif

#endif
