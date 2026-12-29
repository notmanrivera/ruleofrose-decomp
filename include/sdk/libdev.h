// Sony libdev (SDK 3.0), reconstructed from the game's machine code. Function
// names come from tools/sce_symbols.py; the members have the VIF registers' names.
#ifndef SDK_LIBDEV_H
#define SDK_LIBDEV_H

#include "target.h"

typedef struct {
    unsigned int row[4];            // +0x00
    unsigned int col[4];            // +0x10
    unsigned int mask;              // +0x20
    unsigned int code;              // +0x24
    unsigned int stat;              // +0x28
    unsigned short itop;            // +0x2C
    unsigned short itops;           // +0x2E
    unsigned short mark;            // +0x30
    unsigned short num;             // +0x32
    unsigned char error;            // +0x34
    unsigned char cl;               // +0x35
    unsigned char wl;               // +0x36
    unsigned char mode;             // +0x37
} sceDevVif0Cnd;                    // 0x38

typedef struct {
    unsigned int row[4];            // +0x00
    unsigned int col[4];            // +0x10
    unsigned int mask;              // +0x20
    unsigned int code;              // +0x24
    unsigned int stat;              // +0x28
    unsigned short itop;            // +0x2C
    unsigned short itops;           // +0x2E
    unsigned short base;            // +0x30
    unsigned short ofst;            // +0x32
    unsigned short top;             // +0x34
    unsigned short tops;            // +0x36
    unsigned short mark;            // +0x38
    unsigned short num;             // +0x3A
    unsigned char error;            // +0x3C
    unsigned char cl;               // +0x3D
    unsigned char wl;               // +0x3E
    unsigned char mode;             // +0x3F
} sceDevVif1Cnd;                    // 0x40

#ifdef __cplusplus
extern "C" {
#endif

void sceDevVif0Reset(void);
int sceDevVif0Pause(int mode);
int sceDevVif0Continue(void);
int sceDevVif0PutErr(int interrupt, int mismatch, int code);
unsigned int sceDevVif0GetErr(void);
int sceDevVif0Sync(void);
int sceDevVif0GetCnd(sceDevVif0Cnd *cnd);
int sceDevVif0PutFifo(u_long128 *data, int count);
void sceDevVif1Reset(void);
int sceDevVif1Pause(int mode);
int sceDevVif1Continue(void);
int sceDevVif1PutErr(int interrupt, int mismatch, int code);
unsigned int sceDevVif1GetErr(void);
int sceDevVif1Sync(void);
int sceDevVif1GetCnd(sceDevVif1Cnd *cnd);
int sceDevVif1PutFifo(u_long128 *data, int count);
int sceDevVif1GetFifo(u_long128 *data, int count);
int sceDevVu0Reset(void);
int sceDevVu1Reset(void);

#ifdef __cplusplus
}
#endif

#endif
