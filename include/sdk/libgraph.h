// Sony libgraph (SDK 3.0), reconstructed: only what the game's code uses.
// Function names come from tools/sce_symbols.py; the GS register layouts
// follow the GS manual (the SDK's field names), the rest is ours.
#ifndef SDK_LIBGRAPH_H
#define SDK_LIBGRAPH_H

#include "target.h"   // u_long64, long64

// GS registers. EE `long` is 64 bits, so every register is one u_long64 (the
// SDK's u_long: `unsigned long` on the EE, the same 8 bytes on a PC).
typedef struct {
    u_long64 EN1:1;
    u_long64 EN2:1;
    u_long64 CRTMD:3;
    u_long64 MMOD:1;
    u_long64 AMOD:1;
    u_long64 SLBG:1;
    u_long64 ALP:8;
    u_long64 p0:48;
} tGS_PMODE;

typedef struct {
    u_long64 INT:1;
    u_long64 FFMD:1;
    u_long64 DPMS:2;
    u_long64 p0:60;
} tGS_SMODE2;

typedef struct {
    u_long64 FBP:9;
    u_long64 FBW:6;
    u_long64 PSM:5;
    u_long64 p0:12;
    u_long64 DBX:11;
    u_long64 DBY:11;
    u_long64 p1:10;
} tGS_DISPFB2;

typedef struct {
    u_long64 DX:12;
    u_long64 DY:11;
    u_long64 MAGH:4;
    u_long64 MAGV:2;
    u_long64 p0:3;
    u_long64 DW:12;
    u_long64 DH:11;
    u_long64 p1:9;
} tGS_DISPLAY2;

typedef struct {
    u_long64 R:8;
    u_long64 G:8;
    u_long64 B:8;
    u_long64 p0:40;
} tGS_BGCOLOR;

typedef struct {
    u_long64 FBP:9;
    u_long64 p0:7;
    u_long64 FBW:6;
    u_long64 p1:2;
    u_long64 PSM:6;
    u_long64 p2:2;
    u_long64 FBMSK:32;
} sceGsFrame;

typedef struct {
    u_long64 ZBP:9;
    u_long64 p0:15;
    u_long64 PSM:4;
    u_long64 p1:4;
    u_long64 ZMSK:1;
    u_long64 p2:31;
} sceGsZbuf;

typedef struct {
    u_long64 R:8;
    u_long64 G:8;
    u_long64 B:8;
    u_long64 A:8;
    float Q;
} sceGsRgbaq;

typedef struct {
    u_long64 NLOOP:15;
    u_long64 EOP:1;
    u_long64 pad16:16;
    u_long64 id:14;
    u_long64 PRE:1;
    u_long64 PRIM:11;
    u_long64 FLG:2;
    u_long64 NREG:4;
    u_long64 REGS0:4;
    u_long64 REGS1:4;
    u_long64 REGS2:4;
    u_long64 REGS3:4;
    u_long64 REGS4:4;
    u_long64 REGS5:4;
    u_long64 REGS6:4;
    u_long64 REGS7:4;
    u_long64 REGS8:4;
    u_long64 REGS9:4;
    u_long64 REGS10:4;
    u_long64 REGS11:4;
    u_long64 REGS12:4;
    u_long64 REGS13:4;
    u_long64 REGS14:4;
    u_long64 REGS15:4;
} sceGifTag __attribute__((aligned(16)));

typedef struct {
    tGS_PMODE pmode;
    tGS_SMODE2 smode2;
    tGS_DISPFB2 dispfb;
    tGS_DISPLAY2 display;
    tGS_BGCOLOR bgcolor;
} sceGsDispEnv;                     // 0x28

typedef struct {
    sceGsFrame frame1;
    u_long64 frame1addr;
    sceGsZbuf zbuf1;
    long64 zbuf1addr;
    u_long64 xyoffset1;
    long64 xyoffset1addr;
    u_long64 scissor1;
    long64 scissor1addr;
    u_long64 prmodecont;
    long64 prmodecontaddr;
    u_long64 colclamp;
    long64 colclampaddr;
    u_long64 dthe;
    long64 dtheaddr;
    u_long64 test1;
    long64 test1addr;
} sceGsDrawEnv1;                    // 0x80

typedef struct {
    u_long64 testa;
    long64 testaaddr;
    u_long64 prim;
    long64 primaddr;
    sceGsRgbaq rgbaq;
    long64 rgbaqaddr;
    u_long64 xyz2a;
    long64 xyz2aaddr;
    u_long64 xyz2b;
    long64 xyz2baddr;
    u_long64 testb;
    long64 testbaddr;
} sceGsClear;                       // 0x60

typedef struct {
    sceGsDispEnv disp[2];           // +0x000
    sceGifTag giftag0;              // +0x050
    sceGsDrawEnv1 draw0;            // +0x060
    sceGsClear clear0;              // +0x0E0
    sceGifTag giftag1;              // +0x140
    sceGsDrawEnv1 draw1;            // +0x150
    sceGsClear clear1;              // +0x1D0
} sceGsDBuff;                       // 0x230
STATIC_ASSERT(sizeof(sceGsDBuff) == 0x230, sceGsDBuff_size);

// The packet sceGsSetDefStoreImage builds (0x70 bytes).
typedef struct {
    unsigned int vifcode[4];
    sceGifTag giftag;
    u_long64 bitbltbuf;
    long64 bitbltbufaddr;
    u_long64 trxpos;
    long64 trxposaddr;
    u_long64 trxreg;
    long64 trxregaddr;
    u_long64 finish;
    long64 finishaddr;
    u_long64 trxdir;
    long64 trxdiraddr;
} sceGsStoreImage __attribute__((aligned(16)));

// The packet sceGsSetDefLoadImage builds (0x60 bytes).
typedef struct {
    sceGifTag giftag0;
    u_long64 bitbltbuf;
    long64 bitbltbufaddr;
    u_long64 trxpos;
    long64 trxposaddr;
    u_long64 trxreg;
    long64 trxregaddr;
    u_long64 trxdir;
    long64 trxdiraddr;
    sceGifTag giftag1;
} sceGsLoadImage __attribute__((aligned(16)));

STATIC_ASSERT(sizeof(sceGsStoreImage) == 0x70, sceGsStoreImage_size);
STATIC_ASSERT(sizeof(sceGsLoadImage) == 0x60, sceGsLoadImage_size);

// Arguments of sceGsResetGraph / sceGsSetDefDBuff.
#define SCE_GS_NOINTERLACE 0
#define SCE_GS_INTERLACE 1
#define SCE_GS_FIELD 0
#define SCE_GS_FRAME 1
#define SCE_GS_NTSC 2
#define SCE_GS_PSMCT32 0
#define SCE_GS_PSMZ16S 0x3A
#define SCE_GS_ZGEQUAL 2

// GS privileged registers.
#define GS_CSR ((volatile unsigned long *)GS_REGISTER(0x12001000))
#define GS_PMODE ((volatile unsigned long *)GS_REGISTER(0x12000000))

// What sceGsResetGraph set.
typedef struct {
    short m_interlace;              // +0x00: 1: interlaced
    short m_outMode;                // +0x02
    short m_ffMode;                 // +0x04: 1: frame, 0: field
    short m_version;                // +0x06: the GS's revision (CSR)
    int (*m_callback)(int);         // +0x08: sceGsSyncVCallback's
    int m_handler;                  // +0x0C: and its interrupt handler
} sceGsGParam __attribute__((aligned(8)));

#ifdef __cplusplus
extern "C" {
#endif

void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsResetPath(void);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm,
                      short clear);
int sceGsSwapDBuff(sceGsDBuff *db, int id);
int sceGsSyncPath(int mode, unsigned short timeout);
sceGsGParam *sceGsGetGParam(void);
int VSync(void);
long64 VSync2(void);
void SetGsCrt(short interlace, short mode, short frame); // system calls
int GsGetIMR(void);
int GsPutIMR(int mask);
int (*sceGsSyncVCallback(int (*func)(int)))(int);
int sceGsSyncV(int mode);
short sceGszbufaddr(short psm, short w, short h);
int sceGsPutDrawEnv(sceGifTag *giftag);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefClear(sceGsClear *clear, short ztest, short x, short y, short w, short h, unsigned char r,
                     unsigned char g, unsigned char b, unsigned char a, unsigned int z);
int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm, short x,
                          short y, short w, short h);
int sceGsExecStoreImage(sceGsStoreImage *sp, void *dstaddr);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y,
                         short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, const void *srcaddr);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
void sceGsPutDispEnv(sceGsDispEnv *disp);
int sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);

#ifdef __cplusplus
}
#endif

#endif
