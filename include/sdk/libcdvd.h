// Sony libcdvd (SDK 3.0), reconstructed: only what the game's code uses.
#ifndef SDK_LIBCDVD_H
#define SDK_LIBCDVD_H

// sceCdSync, sceCdDiskReady
#define SCECdComplete 0x02

// sceCdStatus
#define SCECdStatShellOpen 0x01

// sceCdGetDiskType
#define SCECdDETCT 0x01
#define SCECdPS2DVD 0x14
#define SCECdDVDV 0xFE

// sceCdMmode
#define SCECdCD 1
#define SCECdDVD 2

// sceCdGetError
#define SCECdErNO 0x00
#define SCECdErOPENS 0x11
#define SCECdErNODISC 0x12
#define SCECdErTRMOPN 0x31

typedef struct {
    unsigned char trycount;         // +0x00
    unsigned char spindlctrl;       // +0x01
    unsigned char datapattern;      // +0x02
    unsigned char pad;              // +0x03
} sceCdRMode;

typedef struct {
    unsigned int lsn;               // +0x00
    unsigned int size;              // +0x04
    char name[16];                  // +0x08
    unsigned char date[8];          // +0x18
    unsigned int flag;              // +0x20
} sceCdlFILE;                       // 0x24

typedef struct {
    unsigned char stat;             // +0x00
    unsigned char second;           // +0x01: all in BCD
    unsigned char minute;           // +0x02
    unsigned char hour;             // +0x03
    unsigned char pad;              // +0x04
    unsigned char day;              // +0x05
    unsigned char month;            // +0x06
    unsigned char year;             // +0x07
} sceCdCLOCK;

#ifdef __cplusplus
extern "C" {
#endif

int sceCdInit(int init_mode);
int sceCdSync(int mode);
int sceCdStatus(void);
int sceCdDiskReady(int mode);
int sceCdGetDiskType(void);
int sceCdGetError(void);
int sceCdMmode(int media);
int sceCdRead(unsigned int lsn, unsigned int sectors, void *buffer, sceCdRMode *mode);
int sceCdReadClock(sceCdCLOCK *clock);
int sceCdReadDvdDualInfo(int *on_dual, unsigned int *layer1_start);
int sceCdLayerSearchFile(sceCdlFILE *file, const char *name, int layer);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
void (*sceCdCallback(void (*callback)(int)))(int);
void (*sceCdPOffCallback(void (*callback)(void *), void *arg))(void *);
int sceCdInitEeCB(int priority, void *stack, int stack_size);
int sceCdChgSys(int media);
int sceCdTrayReq(int request, unsigned int *traycount);

#ifdef __cplusplus
}
#endif

#endif
