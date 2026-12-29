// What the files of libcdvd share: the RPC clients, their buffers and the
// state kept in cdvd000.cpp. Sony's names are lost, except those of the
// functions; the variables are named for what the code does with them.
#ifndef SDK_LIBCDVD_CDVDLOCAL_H
#define SDK_LIBCDVD_CDVDLOCAL_H

#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"

// The same memory without the data cache: what the IOP has just written.
#define UNCACHED(type, p) ((type *)((unsigned int)(p) | 0x20000000))

// Waits before trying a bind again.
#define BIND_DELAY(n) \
    n = 0x100000; \
    while (n--) { \
    }

// What the IOP tells the end of a read: the unaligned ends of the buffer.
typedef struct {
    int m_headSize;                 // +0x00
    int m_tailSize;                 // +0x04
    unsigned char *m_head;          // +0x08
    unsigned char *m_tail;          // +0x0C
    unsigned char m_headData[0x40]; // +0x10
    unsigned char m_tailData[0x40]; // +0x50
} CdReadEnds;                       // 0x90

typedef struct {
    unsigned int m_lsn;             // +0x00
    unsigned int m_sectors;         // +0x04
    void *m_buffer;                 // +0x08
    sceCdRMode m_mode;              // +0x0C
    CdReadEnds *m_ends;             // +0x10
    int *m_position;                // +0x14
} CdReadArgs;                       // 0x18

// Padded: only the first bytes are used, the IOP reads whole blocks.
typedef union {
    CdReadArgs m_args;
    unsigned char m_space[0x1000];
} CdReadArgsBuffer;

extern int g_cdDebug;
extern volatile int g_cdNcmdSema;
extern volatile int g_cdScmdSema;
extern volatile int g_cdCallbackBusy;
extern volatile int g_cdReadFlags;           // 1: do not ask if the drive is ready, 2: do not write the cache back
extern volatile int g_cdCallbackCode;
extern int g_cdNcmdResult[0x20];
extern CdReadArgsBuffer g_cdReadArgs;
extern sceSifClientData g_cdNcmdClient;
extern int g_cdScmdResult[0x110];
extern int g_cdScmdArgs[0x110];
extern int g_cdReadyResult[0x40];
extern sceSifClientData g_cdScmdClient;

// The command of sceCdMmode and the sizes of what it sends and receives.
extern int g_cdMmodeCommand;
extern int g_cdMmodeSendSize;
extern int g_cdMmodeReceiveSize;

int _sceCd_ncmd_prechk(int command);
int _sceCd_scmd_prechk(int command);
void _sceCd_cd_read_intr(void *ends);
int sceCdNcmdDiskReady(void);
int sceCdSyncS(int mode);
int sceCdDiskReady_old(int mode);
int sceCdGetDiskType2(void);

#endif
