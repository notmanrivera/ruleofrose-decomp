// system/sysnowloading.h: SysNowLoading (the loading screen renderer,
// 0x204D38..0x2053F3) and the debug exception handler installer
// (0x204BF8..0x204D37).
//
// Evidence:
// - "system/sysnowloading.cpp" (D_002FF8D0) passed to BedMemory::alloc in
//   nowLoadingClearVram (line 0xF6) and nowLoadingStart (lines 0x130, 0x131).
// - "cdrom0:\\DATA\\CMNTEX\\LOADING.BIN" (D_002FF8A0) loaded by nowLoadingReadTexture.
// - Layout of SysNowLoading comes from nowLoadingReadTexture..nowLoadingEnd:
//   sceGsDBuff at +0x000 (0x230 bytes), sceGsLoadImage at +0x230 (0x60 bytes),
//   m_texBuf at +0x290, m_dmaBuf at +0x294, m_dmaChan at +0x298, m_frame at +0x29C.
#ifndef SYSTEM_SYSNOWLOADING_H
#define SYSTEM_SYSNOWLOADING_H

#include "sdk/eekernel.h"
#include "sdk/libdma.h"
#include "sdk/libgraph.h"
#include "sdk/sifdev.h"

// The packet sceGsSetDefLoadImage builds (0x60 bytes, 16-byte aligned).
typedef struct {
    unsigned char m_unk[0x60];
} sceGsLoadImage __attribute__((aligned(16)));

// EE timer 0 mode register (T0_MODE).
#define T0_MODE ((volatile unsigned int *)EE_REGISTER(0x10000010))

// DMA/GIF 128-bit packet element (ours).
struct SysNowLoadQuad {
    unsigned int m_w[4];
} __attribute__((aligned(16)));

struct SysNowLoadReg {
    u_long64 m_val;
    u_long64 m_addr;
} __attribute__((aligned(16)));

struct SysNowLoadTex64K {
    u_long64 m_d[0x2000];
};

// A script command's argument block: vmLoad (command 8) passes its
// words on to gamMakeEnemyGroup (game/gamman.cpp), which makes that many ACHRstats.
struct SysNowLoadSpawnArgs {
    int m_blockSlot;                        // +0x00: gamMakeEnemyGroup's last argument
    int m_args[5];                      // +0x04: gamMakeEnemyGroup's arg3..arg7 (emyManSetGroup's)
    int m_unk18;                        // +0x18: gamMakeEnemyGroup's arg9
    int m_rotY;                        // +0x1C: gamMakeEnemyGroup's float argument, as an int
};

// sizeof 0x2A0.
struct SysNowLoading {
    sceGsDBuff m_dbuff;             // +0x000 (0x230)
    sceGsLoadImage m_loadImage;     // +0x230 (0x60)
    void *m_texBuf;                 // +0x290: 0x100000-byte LOADING.BIN buffer
    void *m_dmaBuf;                 // +0x294: 0x4000-byte GIF/DMA packet buffer
    sceDmaChan *m_dmaChan;          // +0x298: sceDmaGetChan(2) (GIF)
    int m_frame;                    // +0x29C: frame counter
};
STATIC_ASSERT(sizeof(SysNowLoading) == 0x2A0, SysNowLoading_size);

extern "C" {

void *SetDebugHandler(int cause, void *handler);
int sceRead(int fd, void *buf, int nbyte);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm,
                         short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, void *srcaddr);
int sceGsSyncV(int mode);

}

#endif
