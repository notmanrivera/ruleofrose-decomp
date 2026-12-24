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

#ifdef __cplusplus
extern "C" {
#endif

int sceDbcInit(void);
int sceDbcEnd(void);
int sceDbcReceiveData(int socket, sceDbcHdr hdr, int *rsize, void *rdata);
int sceDbcSendData2(int socket, sceDbcHdr hdr, void *p1, void *p2);

#ifdef __cplusplus
}
#endif

#endif
